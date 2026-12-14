//===- AIEOuterLoopPipeliner.cpp - Outer Loop Pipeliner Pass --------------===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//
//
// Outer loop pipelining for AIE: overlaps the stage-0 chain of outer iteration
// i+1 with the inner loop + store chain of iteration i.
//
// Positions are named top / inner / bottom (the outer loop's header, inner
// loop, and latch). The top block splits into stage-0 and stage-1 instructions
// by role (the partitioning strategy lives in collectStages):
//   Stage 0 = the prefetched chain: cloned into the stage0.top preheader above
//             the steady loop and prefetched in the bottom block for the next
//             iteration.
//   Stage 1 = the rest of the top: kept in the steady top and re-cloned into
//             the last-iteration top. May be empty, in which case the whole top
//             is stage 0.
//
// Peel-first mode partitions the bottom block instead (collectFirstIterStages):
//   Stage 0 = what the next iteration needs (pointer updates, latch control):
//             stays in the bottom block.
//   Stage 1 = the users of the inner-loop results (stores and their address
//             computations): deferred to the start of the next iteration's top.
//
// Original CFG:
//
//   [preheader]
//       |
//   [top]  <------------------\  <- stage 0 + stage 1 (+ set.loop.iterations)
//       |                      |
//   [inner.*]                  |  <- inner loop
//       |                      |
//   [bottom]  ----------------/   <- stage 1 + latch
//       |  (exit branch)
//   [exit]
//
// Produced CFG (peel-last mode, default):
//
//   [preheader]
//       |
//   [stage0.top]                             <- stage 0 (preheader copy)
//       |
//   [steady.stage1.top]  <---------------\   <- stage 1 (+ set.loop.iterations)
//       |                                 |
//   [steady.stage1.inner.*]              |   <- steady-state inner loop
//       |                                 |
//   [steady.stage1.bottom.and.stage0.top]-/  <- stage 1 + next-iter stage 0
//       |  (exit branch)
//   [lastiter.stage1.top]                    <- stage 1 (+ set.loop.iterations)
//       |
//   [lastiter.stage1.inner.*]                <- inner loop clone
//       |
//   [lastiter.stage1.bottom]                 <- stage 1
//       |
//   [exit]
//
// Produced CFG (peel-first mode):
//
//   [preheader]
//       |
//   [firstiter.stage0.top]                        <- full top (loads + addr)
//       |
//   [firstiter.stage0.inner.*]                    <- full inner loop
//       |
//   [firstiter.stage0.bottom]                     <- stage 0 only (ptr-updates)
//       |
//   [steady.stage1.bottom.and.stage0.top] <---\   <- stage 1 + stage 0
//       |                                      |
//   [steady.stage0.inner.*]                   |   <- inner loop
//       |                                      |
//   [steady.stage0.bottom]  ------------------/   <- stage 0 (ptr-updates)
//       |  (exit branch)
//   [lastiter.stage1.bottom]                      <- stage 1 (epilogue)
//       |
//   [exit]
//
//===----------------------------------------------------------------------===//

#include "AIE.h"
#include "AIEOuterLoopPipelinerConfig.h"
#include "Utils/AIEIRUtils.h"
#include "Utils/AIELoopOptionOverrides.h"
#include "Utils/AIELoopUtils.h"
#include "llvm/ADT/ArrayRef.h"
#include "llvm/ADT/STLExtras.h"
#include "llvm/ADT/SetVector.h"
#include "llvm/ADT/SmallVector.h"
#include "llvm/ADT/Twine.h"
#include "llvm/Analysis/DependenceAnalysis.h"
#include "llvm/Analysis/LoopInfo.h"
#include "llvm/Analysis/ScalarEvolution.h"
#include "llvm/IR/BasicBlock.h"
#include "llvm/IR/Constants.h"
#include "llvm/IR/Dominators.h"
#include "llvm/IR/IRBuilder.h"
#include "llvm/IR/Instructions.h"
#include "llvm/IR/IntrinsicInst.h"
#include "llvm/IR/Intrinsics.h"
#include "llvm/IR/Metadata.h"
#include "llvm/IR/ValueHandle.h"
#include "llvm/InitializePasses.h"
#include "llvm/Pass.h"
#include "llvm/Support/Debug.h"
#include "llvm/Support/ErrorHandling.h"
#include "llvm/Transforms/Utils/BasicBlockUtils.h"
#include "llvm/Transforms/Utils/Cloning.h"
#include "llvm/Transforms/Utils/Local.h"
#include "llvm/Transforms/Utils/LoopUtils.h"
#include "llvm/Transforms/Utils/ValueMapper.h"

#include <memory>
#include <optional>

using namespace llvm;

#define DEBUG_TYPE "aie-outer-loop-pipeliner"

// Not static: the hardware-loop cost model reads it too, so that a loop this
// pass is going to rotate is not turned into a hardware loop first.
cl::opt<bool> EnableOuterLoopPipelining(
    "aie-enable-outer-loop-pipelining",
    cl::desc("Enable outer loop pipelining for long-latency loops"),
    cl::init(false), cl::Hidden);

static cl::opt<unsigned> OuterLoopPipeliningMinTripCount(
    "aie-outer-loop-pipelining-min-trip-count",
    cl::desc("Minimum trip count required for outer loop pipelining"),
    cl::init(2), cl::Hidden);

// External flag name keeps the legacy "split-prologue" spelling for test
// stability; the in-tree symbol and prose use the stage-0/stage-1 vocabulary.
static cl::opt<bool> SplitStages(
    "aie-outer-loop-pipelining-split-prologue",
    cl::desc("Split the top block into stage-0 and stage-1 using "
             "different strategies to reach more compact schedules"),
    cl::init(true), cl::Hidden);

static cl::opt<bool> SpeculativeLastIteration(
    "aie-outer-loop-pipelining-speculative",
    cl::desc("Use speculative loads on the last iteration instead of creating "
             "a last iteration region. Avoids code duplication and register "
             "pressure at the cost of unused loads on the final iteration."),
    cl::init(false), cl::Hidden);

static cl::opt<bool> HardwareLoopInput(
    "aie-olp-hw-loop-input",
    cl::desc("Pipeline outer loops that are already JNZD hardware loops"),
    cl::init(true), cl::Hidden);

static cl::opt<bool> LeanStage0Mode(
    "aie-outer-loop-pipelining-lean-stage0",
    cl::desc("Limit stage 0 to loads, address computations, and target "
             "intrinsics selected for lean stage 0"),
    cl::init(false), cl::Hidden);

/// Pipelining algorithm: which iteration gets peeled out of the steady loop.
enum class PipeliningMode {
  // Stage-0 seeds the inner loop (prefetch loads); peel the last iteration
  // (stores-only exiting block) — default.
  PeelLast,
  // Stage-1 (the stores of the inner-loop results) is deferred to the next
  // iteration's top; peel the first iteration (without its stage-1).
  PeelFirst,
};

static cl::opt<PipeliningMode> PipeliningModeOpt(
    "aie-outer-loop-pipelining-mode",
    cl::desc("Select the outer-loop pipelining algorithm"),
    cl::values(clEnumValN(PipeliningMode::PeelLast, "last",
                          "Peel the last iteration (default)"),
               clEnumValN(PipeliningMode::PeelFirst, "first",
                          "Peel the first iteration, falling back to peel-last "
                          "where that does not apply; peel-first ignores the "
                          "split-prologue, speculative and lean-stage0 "
                          "options")),
    cl::init(PipeliningMode::PeelLast), cl::Hidden);

static cl::opt<bool> PeelFirstStage1Recurrences(
    "aie-olp-peel-first-stage1-recurrences",
    cl::desc("Peel-first: keep outer header PHI recurrences used only by "
             "stage-1 (e.g. store pointers) entirely in stage-1, shifted one "
             "iteration behind"),
    cl::init(true), cl::Hidden);

namespace llvm {
cl::opt<OuterLoopType> OuterLoopTypeOpt(
    "aie-outer-loop-type",
    cl::desc("Outer loop type selection after pipelining"),
    cl::values(clEnumValN(OuterLoopType::Soft, "soft",
                          "Use software loop (no JNZD conversion)"),
               clEnumValN(OuterLoopType::HW, "hw",
                          "Use hardware loop (JNZD conversion)"),
               clEnumValN(OuterLoopType::Auto, "auto",
                          "Auto-select based on pointer pressure")),
    cl::init(OuterLoopType::Auto), cl::Hidden);
} // namespace llvm

static cl::opt<unsigned> OuterLoopPointerThreshold(
    "aie-outer-loop-pointer-threshold",
    cl::desc("Pointer pressure threshold for auto mode: if the estimated "
             "pointer pressure "
             ">= threshold, use soft loop; otherwise use hw loop"),
    cl::init(6), cl::Hidden);

/// Effective outer-loop-pipelining configuration for one loop. Command-line
/// options and !llvm.loop.hint metadata are resolved once when this is built.
struct OLPOpts {
  bool Enabled;
  unsigned MinTripCount;
  bool SplitStagesEnabled;
  bool UseLeanStage0;
  bool EnableSpeculativeLastIteration;
  PipeliningMode Mode;
  OuterLoopType LoopType;

  explicit OLPOpts(const AIE::LoopOptionOverrides &Overrides)
      : Enabled(Overrides.get(EnableOuterLoopPipelining)),
        MinTripCount(Overrides.get(OuterLoopPipeliningMinTripCount)),
        SplitStagesEnabled(Overrides.get(SplitStages)),
        UseLeanStage0(Overrides.get(LeanStage0Mode)),
        EnableSpeculativeLastIteration(Overrides.get(SpeculativeLastIteration)),
        Mode(Overrides.get(PipeliningModeOpt)),
        LoopType(Overrides.get(OuterLoopTypeOpt)) {}

  /// Determine whether to use hardware loop based on loop type and pointer
  /// pressure. In auto mode, use hw loop if pointers < threshold.
  bool shouldUseHardwareLoop(unsigned NumPointerPHIs) const {
    switch (LoopType) {
    case OuterLoopType::Soft:
      return false;
    case OuterLoopType::HW:
      return true;
    case OuterLoopType::Auto:
      return NumPointerPHIs < OuterLoopPointerThreshold;
    }
    llvm_unreachable("Unknown OuterLoopType");
  }
};

using SplitStrategy = bool (*)(const Instruction *);

static bool produces2048BitVector(const Instruction *I) {
  if (!isa<CallInst>(I))
    return false;
  auto *VT = dyn_cast<FixedVectorType>(I->getType());
  return VT && VT->getPrimitiveSizeInBits() == 2048;
}

// TODO: add more split strategies.
static constexpr SplitStrategy SplitStrategies[] = {produces2048BitVector};

// Returns true if any split strategy marks this instruction as the point where
// stage 1 begins (e.g. a wide-vector producer; see produces2048BitVector).
static bool isStage1SplitPoint(const Instruction *I) {
  for (SplitStrategy Strategy : SplitStrategies) {
    if (Strategy(I))
      return true;
  }
  return false;
}

// How reroutePhiIncomings treats OldPred's existing incoming entry.
enum class PhiEdge {
  Repoint,   // overwrite OldPred's entry to point at NewPred
  AppendNew, // keep OldPred's entry and add a parallel one for NewPred
};

// Reroute each PHI incoming in BB from OldPred to NewPred, value MapVal(old).
// AppendNew adds a parallel incoming (OldPred still live); Repoint overwrites.
static void reroutePhiIncomings(
    BasicBlock *BB, BasicBlock *OldPred, BasicBlock *NewPred, PhiEdge Edge,
    function_ref<Value *(Value *)> MapVal = [](Value *V) { return V; }) {
  for (PHINode &PHI : BB->phis()) {
    int Idx = PHI.getBasicBlockIndex(OldPred);
    if (Idx < 0)
      continue;
    Value *NewVal = MapVal(PHI.getIncomingValue(Idx));
    if (Edge == PhiEdge::AppendNew) {
      PHI.addIncoming(NewVal, NewPred);
    } else {
      PHI.setIncomingValue(Idx, NewVal);
      PHI.setIncomingBlock(Idx, NewPred);
    }
  }
}

namespace {

// Source value -> replacement (clone, or a header PHI's resolved incoming),
// consumed by RemapInstruction. Blocks and instructions share one table.
using RemapTable = ValueToValueMapTy;

// A single-entry/single-exit run of basic blocks in program order, queried and
// iterated through one interface that extends to multi-block regions.
class BlockRegion {
  SmallVector<BasicBlock *, 4> Blocks;

  // No edge enters a non-entry block and none leaves a non-exit block: the run
  // is single-entry/single-exit. Vacuously true for a single-block region.
  [[maybe_unused]] bool isSingleEntrySingleExit() const;

public:
  void assign(ArrayRef<BasicBlock *> BBs);

  size_t size() const { return Blocks.size(); }

  BasicBlock *entry() const {
    return Blocks.empty() ? nullptr : Blocks.front();
  }
  BasicBlock *back() const { return Blocks.empty() ? nullptr : Blocks.back(); }

  bool contains(const BasicBlock *BB) const {
    return llvm::is_contained(Blocks, BB);
  }
  bool contains(const Instruction *I) const { return contains(I->getParent()); }

  ArrayRef<BasicBlock *> blocks() const { return Blocks; }

  // Visit every instruction of the region in program order, block by block.
  // Works identically whether the region is one block or several.
  void forEachInstruction(function_ref<void(Instruction *)> Visit) const;
};

struct LatchConditionInfo {
  ICmpInst *Cmp = nullptr;
  Value *Limit = nullptr;
  unsigned LimitIdx = 0;
  int64_t Step = 0;
  BinaryOperator *Counter = nullptr;
  PHINode *IV = nullptr;

  // Set by tryCreateFromHardwareLoop, instead of Limit/Step/Counter/IV.
  IntrinsicInst *LoopStart = nullptr;
  IntrinsicInst *LoopDecInReg = nullptr;
  PHINode *JNZDCounterPhiNode = nullptr;

  // A unit-downcounting latch (step -1), convertible to
  // @llvm.loop.decrement.reg.
  bool isDowncounting() const { return Step == -1; }

  bool isHardwareLoop() const { return LoopDecInReg != nullptr; }

  // The instructions that compute the latch condition.
  bool isLatchControl(const Instruction *I) const {
    return I == Counter || I == Cmp || I == LoopDecInReg;
  }

  // Match a counting latch: Cmp compares Counter = add IV, Step (Step a
  // non-zero constant, IV a header PHI) against Limit, a loop-invariant value
  // on either side (operand LimitIdx).
  static std::optional<LatchConditionInfo>
  tryCreateFromSoftwareLoop(const Loop *L, ICmpInst *Cmp,
                            const BasicBlock *Header);

  // Match a JNZD latch: Cmp is icmp ne (LoopDecInReg, 0), with LoopDecInReg =
  // loop.decrement.reg(JNZDCounterPhiNode, 1), and JNZDCounterPhiNode a header
  // PHI seeded from LoopStart (start.loop.iterations) outside the loop.
  static std::optional<LatchConditionInfo>
  tryCreateFromHardwareLoop(const Loop *L, ICmpInst *Cmp,
                            const BasicBlock *Header);
};

class LoopStructure {
protected:
  BasicBlock *InnerExit = nullptr;

  SmallVector<BasicBlock *, 4> InnerLoopBlocks;

  MDNode *OuterLoopID = nullptr;

  // The top region in program order; its entry is the top block.
  BlockRegion TopRegion;

  // The bottom region in program order; its exit is the bottom block. In a
  // supported loop it is that single block (analyzeLoopStructure requires the
  // inner exit to be the latch), so getBottom() and bottomRegion() name the
  // same block. Code that walks the block itself uses getBottom(); code that
  // also walks the top region uses the region.
  BlockRegion BottomRegion;

  std::optional<LatchConditionInfo> OuterLoopCondition;

  // Returns true if I is in the top region.
  bool isInTop(const Instruction *I) const { return TopRegion.contains(I); }

public:
  LoopStructure() = default;
  virtual ~LoopStructure() = default;

  BasicBlock *getTop() const { return TopRegion.entry(); }
  BasicBlock *getBottom() const { return BottomRegion.back(); }

  // LoopInfo lists a loop's header first, and cloning preserves block order.
  BasicBlock *getInnerHeader() const { return InnerLoopBlocks.front(); }
  // The single inner-loop predecessor of the inner header (single-latch form).
  BasicBlock *getInnerLatch() const;
  BasicBlock *getInnerExit() const { return InnerExit; }
  ArrayRef<BasicBlock *> getInnerBlocks() const { return InnerLoopBlocks; }
  MDNode *getOuterLoopID() const { return OuterLoopID; }

  // The LS blocks in program order: top, inner-loop blocks, bottom.
  SmallVector<BasicBlock *, 8> blocksInProgramOrder() const;

  const BlockRegion &topRegion() const { return TopRegion; }
  const BlockRegion &bottomRegion() const { return BottomRegion; }

  const LatchConditionInfo &latchCondition() const {
    assert(OuterLoopCondition && "loop structure has no latch condition");
    return *OuterLoopCondition;
  }
  void clearLatchCondition() { OuterLoopCondition.reset(); }

  // Returns true if I is in the bottom region.
  bool isInBottom(const Instruction *I) const {
    return BottomRegion.contains(I);
  }

  // The outer loop preheader. The original derives it from LoopInfo; a clone
  // returns its stored preheader.
  virtual BasicBlock *getPreheader() const = 0;

  // Returns the bottom-block terminator as a BranchInst.
  BranchInst *getLatchBranch() const {
    return cast<BranchInst>(getBottom()->getTerminator());
  }

  // The bottom successor that leaves the loop (the non-top edge).
  BasicBlock *getExitBlock() const;
};

// The original loop, built from LoopInfo. Owns the LoopInfo loops and the
// stage-0 / stage-1 instruction lists.
class OrigLoopStructure : public LoopStructure {
  Loop *OuterLoop = nullptr;
  Loop *InnerLoop = nullptr;

  // The stage-0 / stage-1 split of the top-block instructions, in program
  // order.
  SmallVector<Instruction *, 16> Stage0Insts;
  SmallVector<Instruction *, 16> Stage1Insts;

  // Stage1Insts as a set, for the membership queries of peel-first; filled
  // by collectFirstIterStages().
  SmallPtrSet<const Instruction *, 32> Stage1Lookup;

  // Peel-first: outer header PHIs whose whole recurrence (all PHI users and
  // the back-edge chain) is stage-1, e.g. output pointers used only by the
  // deferred stores. The steady PHI is shifted one iteration behind instead of
  // being carried through a .prev PHI. Filled by collectFirstIterStages().
  SmallSetVector<PHINode *, 4> Stage1Recurrences;

  explicit OrigLoopStructure(Loop *L) : OuterLoop(L) {}

  // Populate the inner-loop fields and top/bottom regions from
  // OuterLoop; returns false unless the loop is a supported pipelining
  // candidate.
  bool analyzeLoopStructure();

  // Every outer-loop block belongs to the top, the inner loop, or the
  // single-block bottom; false on any other (unsupported) shape.
  bool allOuterBlocksAccountedFor() const;

  // Validate the linear single-block top (top block == inner preheader)
  // and populate the top region; false for any other shape.
  bool discoverTopRegion();

  /// \return true if latch exit condition are valid and the loop bound can be
  /// adjusted: either a counting latch (Step != 0) or a JNZD hardware-loop
  /// latch, whose trip count lives in start.loop.iterations.
  bool canAdjustLoopBound();

  // True if every incoming block is inside the top region (cloned with
  // it), as opposed to a loop-carried PHI resolved to a concrete value when
  // cloning.
  bool isRegionInternalPhi(const PHINode *PHI) const;

  // True if I lives in the top and is a plain instruction or a
  // region-internal PHI; loop-carried PHIs are excluded.
  // When IncludeBottom is true, non-terminator bottom-block instructions are
  // also accepted (used for peel-first stage-1 collection).
  bool isPipelineableValue(const Instruction *I,
                           bool IncludeBottom = false) const;

  // A pipelineable value also clonable into the prefetch/last-iteration sites;
  // excludes terminators and hardware-loop setup.
  // When IncludeBottom is true, bottom-block instructions are also accepted
  // (used for peel-first stage collection).
  bool isPipelineCandidate(const Instruction *I,
                           bool IncludeBottom = false) const;

  // Returns true if the inner loop is a hardware (JNZD) loop, i.e. its latch is
  // controlled by an @llvm.loop.decrement intrinsic.
  bool isInnerLoopHardwareLoop() const;

  // Returns the top-block loads.
  SmallVector<LoadInst *, 16> collectTopLoads() const;

  // Returns the bottom-block stores.
  SmallVector<StoreInst *, 16> collectBottomStores() const;

  // Returns the pipelineable closure of Seeds: users if TraverseUsers,
  // otherwise operands.
  SmallPtrSet<Instruction *, 32>
  collectClosure(ArrayRef<Instruction *> Seeds, bool TraverseUsers,
                 bool IncludeBottom = false) const;

  // The stage-1 set: the split points (IsSplitPoint, reachable from the
  // top-block loads) and their top-block descendants. Empty if none is found.
  SmallPtrSet<Instruction *, 32>
  collectStage1Cone(function_ref<bool(const Instruction *)> IsSplitPoint) const;

  // Seed helpers for different collection modes (backward closure seeding).
  void seedFromInnerLoop(SmallVectorImpl<Instruction *> &Seeds);
  void seedFromLoads(SmallVectorImpl<Instruction *> &Seeds,
                     const AIEOLPTargetConfig &Config);

  // Append the pipeline candidates of Region to the stage lists in program
  // order: to Stage1Insts if IsStage1 holds, otherwise to Stage0Insts. Stage-1
  // candidates are dropped unless PopulateStage1. IncludeBottom is passed to
  // isPipelineCandidate.
  void
  appendStagesInProgramOrder(const BlockRegion &Region,
                             function_ref<bool(const Instruction *)> IsStage1,
                             bool IncludeBottom = false,
                             bool PopulateStage1 = true);

  // Unified stage-0 collection via backward closure from seeds.
  // PopulateStage1 controls whether remaining candidates go to Stage1Insts.
  void collectStage0(
      function_ref<void(SmallVectorImpl<Instruction *> &)> SeedCollector,
      bool PopulateStage1);

  // Promote \p PtrUpdateInst and the pointer-update chain under it into
  // \p ToPromote when that chain is rooted at a stage-0 value.
  // \p AllowOuterPhiBase is for an inner-loop start step: its base may be an
  // outer header PHI rather than a stage-0 instruction. Outer backedge updates
  // do not use that root, or the loop-carried stride would be pipelined too.
  void considerPointerUpdate(Instruction *PtrUpdateInst, bool AllowOuterPhiBase,
                             const AIEOLPTargetConfig &Config,
                             const SmallPtrSetImpl<Instruction *> &Stage0Set,
                             SmallPtrSetImpl<Instruction *> &ToPromote) const;

  // Peel-first: the bottom-block instructions that stay in stage-0, the values
  // the next iteration needs and everything they are computed from. The
  // back-edge values of \p Stage1Recs are not roots: those recurrences carry
  // their own back-edge value in stage-1.
  SmallPtrSet<Instruction *, 32>
  computeStage0Pinned(const SmallSetVector<PHINode *, 4> &Stage1Recs) const;

  // The back-edge value of the header PHI \p PHI if it is a non-PHI
  // bottom-block instruction, otherwise nullptr.
  Instruction *getBottomBackEdge(const PHINode &PHI) const;

  // Peel-first: true if \p PHI may become a stage-1 recurrence: it is not the
  // latch counter, it has a bottom back-edge value, and all its users are
  // non-PHI bottom-block instructions.
  bool isStage1RecurrenceCandidate(const PHINode &PHI) const;

  // Peel-first: true if the back-edge value and all users of \p PHI are in
  // \p Stage1Set.
  bool
  isRecurrenceInStage1(const PHINode &PHI,
                       const SmallPtrSetImpl<Instruction *> &Stage1Set) const;

  // Peel-first: the stage-1 set, grown from the users of the inner-loop
  // results outside Stage0Pinned. Sets IsClosed to false if it reaches a
  // bottom-block instruction that cannot move.
  SmallPtrSet<Instruction *, 32>
  growStage1Set(const SmallPtrSetImpl<Instruction *> &Stage0Pinned,
                bool &IsClosed, ArrayRef<Instruction *> ExtraSeeds = {}) const;

  // Peel-first: the stage-1 set when the recurrences in \p Stage1Recs are not
  // pinned to stage-0. Grown from the inner-loop results plus the users of
  // each recurrence that stage-1 already reads, so a store pointer pulls its
  // own update into stage-1.
  SmallPtrSet<Instruction *, 32>
  growStage1SetWith(const SmallSetVector<PHINode *, 4> &Stage1Recs,
                    bool &IsClosed) const;

  // Peel-first: the header PHIs whose recurrence lands entirely in stage-1,
  // with the resulting \p Stage1Set. Falls back to no recurrence when stage-1
  // cannot be closed with them.
  SmallSetVector<PHINode *, 4>
  selectStage1Recurrences(SmallPtrSet<Instruction *, 32> &Stage1Set,
                          bool &IsClosed) const;

public:
  // Peel-first: partition the bottom-block pipeline candidates into stage-1
  // (the consumers of the inner-loop results, deferred to the next iteration)
  // and stage-0 (everything else, including all values the next iteration
  // needs), populating Stage1Insts and Stage0Insts in program order. Leaves
  // both empty if stage-1 cannot be separated from the rest.
  void collectFirstIterStages();

  // Build and validate the LS for L; nullptr if L is not a supported candidate.
  static std::unique_ptr<OrigLoopStructure> tryBuildFrom(Loop *L);

  Loop *getOuterLoop() const { return OuterLoop; }

  Loop *getInnerLoop() const { return InnerLoop; }

  BasicBlock *getPreheader() const override {
    return OuterLoop->getLoopPreheader();
  }

  ArrayRef<Instruction *> stage0Insts() const { return Stage0Insts; }
  ArrayRef<Instruction *> stage1Insts() const { return Stage1Insts; }
  void clearStages() {
    Stage0Insts.clear();
    Stage1Insts.clear();
    Stage1Lookup.clear();
    Stage1Recurrences.clear();
  }

  // True if rotating pays off: hardware inner loop, outer trip count (from SE)
  // meets MinTripCount, and the bottom has stores.
  bool isProfitableToRotate(ScalarEvolution &SE, unsigned MinTripCount) const;

  // Count the number of base pointer PHI nodes in the outer loop header.
  // These represent distinct pointer streams that evolve across iterations.
  unsigned countBasePointerPHIs() const;

  // Returns true if it is safe to reorder the top-block loads before the
  // bottom-block stores (rejects volatile/atomic memory ops).
  bool isSafeToReorderMemoryOps() const;

  // Split the top-block pipeline candidates into the stage-1 split-point cone
  // and the stage-0 remainder (the load/address chain).
  void collectStages(function_ref<bool(const Instruction *)> IsSplitPoint);

  // Stage 0 contains each top-block load, its backward address-computation
  // chain, and its sole direct target-selected intrinsic user with the user's
  // required operand chains. All other pipeline candidates form stage 1.
  void collectLeanStage0(const AIEOLPTargetConfig &Config);

  // Extend stage-0 with pointer update instructions (GEPs and add.2d/add.3d
  // intrinsics) in the top block that derive from stage-0 values and feed
  // outer loop PHI backedges. These should be pipelined along with the loads
  // they enable.
  void collectDerivedPointerUpdates(const AIEOLPTargetConfig &Config);

  // Returns true if I is in the stage-1 (displaced) set. Peel-first only:
  // valid after collectFirstIterStages().
  bool isInStage1(const Instruction *I) const;

  // Peel-first: the header PHIs whose recurrence runs entirely in stage-1.
  // Valid after collectFirstIterStages().
  ArrayRef<PHINode *> stage1Recurrences() const {
    return Stage1Recurrences.getArrayRef();
  }
  bool isStage1Recurrence(PHINode *PHI) const {
    return Stage1Recurrences.contains(PHI);
  }

  // Delete this (now unreachable) LS's blocks.
  void removeFromCFG() const;
};

// Which copy of the loop a CloneLoopStructure is; selects its block names.
enum class CloneRole {
  PeelLastSteady,  // The steady loop of peel-last mode.
  PeelFirstSteady, // The steady loop of peel-first mode.
  FirstIteration,  // The peeled first iteration of peel-first mode.
};

// Block name suffixes of a clone, after <name>.: the stage each position
// holds. A peel-last steady bottom also prefetches the next iteration's
// stage-0; a peel-first steady top also runs the previous iteration's deferred
// stage-1. The inner suffix is followed by the original inner block's name.
struct CloneRoleNames {
  StringRef Top, Inner, Bottom;
};

static CloneRoleNames roleNames(CloneRole Role) {
  switch (Role) {
  case CloneRole::PeelLastSteady:
    return {"stage1.top", "stage1.inner.", "stage1.bottom.and.stage0.top"};
  case CloneRole::PeelFirstSteady:
    return {"stage1.bottom.and.stage0.top", "stage0.inner.", "stage0.bottom"};
  case CloneRole::FirstIteration:
    return {"stage0.top", "stage0.inner.", "stage0.bottom"};
  }
  llvm_unreachable("Unknown CloneRole");
}

// A steady-state or last-iteration clone. Owns its source->clone CloneMap and a
// stored outer preheader.
class CloneLoopStructure : public LoopStructure {
  BasicBlock *OuterPreheader = nullptr;

  // Each source value mapped to its clone in this LS.
  RemapTable CloneMap;

public:
  // Deep-clone Src into "<name>.<Suffix>" IR; internal references are remapped,
  // edges leaving the LS stay at Src's externals for the caller to rewire.
  // Role selects the block names.
  CloneLoopStructure(const LoopStructure &Src, const Twine &Suffix,
                     CloneRole Role = CloneRole::PeelLastSteady);

  // Create the empty last-iteration blocks spliced before Src's exit and record
  // the Src->lastiter block mappings; the caller fills the bodies. Src is the
  // structural source (the original loop), so the last iteration is a clone of
  // the original body.
  explicit CloneLoopStructure(const LoopStructure &Src);

  // Clone of V in this LS, or V itself if it has none (invariants/args pass
  // through). Direction is source->clone, matching RemapInstruction.
  Value *cloneOf(Value *V) const {
    auto It = CloneMap.find(V);
    return It != CloneMap.end() ? static_cast<Value *>(It->second) : V;
  }
  // Clone of instruction I in this LS, where that clone is an instruction.
  Instruction *cloneInst(Instruction *I) const {
    return cast<Instruction>(cloneOf(I));
  }
  // Clone of block BB in this LS. BB must have been cloned into this LS.
  BasicBlock *clonedBlock(BasicBlock *BB) const {
    return cast<BasicBlock>(cloneOf(BB));
  }
  RemapTable &cloneMap() { return CloneMap; }
  const RemapTable &cloneMap() const { return CloneMap; }

  // Repoint Src's recorded clone to NewClone. Used when a clone is superseded,
  // e.g. a stage-0 clone replaced by a pipelined header PHI, so the map keeps
  // naming the value that actually represents Src in this loop.
  void retargetClone(Value *Src, Value *NewClone) { CloneMap[Src] = NewClone; }

  // The value Src carries into the final (peeled) iteration: if Src's clone is
  // a header PHI of this loop, the value on its back edge (the prefetched /
  // next-iteration value); otherwise the clone itself.
  Value *lastIterInputFor(Value *Src) const;

  BasicBlock *getPreheader() const override { return OuterPreheader; }

  // Record a preheader the header PHIs already reference (its branch is rewired
  // by the caller). Use installPreheader to splice in a fresh block instead.
  void recordExistingPreheader(BasicBlock *BB);

  // Splice a fresh block in as this LS's preheader, repointing the header PHIs'
  // edge from the current preheader to NewPreheader.
  void installPreheader(BasicBlock *NewPreheader);

  // Retarget the cached latch condition's pointers from the source LS to this
  // clone, so adjustLoopBound / getDowncountingInfo operate on the clone.
  void remapBoundThroughCloneMap();

  // Adjust the outer loop trip count from N to N-1.
  void adjustLoopBound() const;

  // Repair loop metadata (trip count changed): decrement itercount.range, drop
  // the consumed enable hint, and append the success marker.
  void updateLoopMetadata(AIELoopUtils::OLPPeelMode Mode =
                              AIELoopUtils::OLPPeelMode::PeelLast) const;

  // Mark this loop as speculatively outer-loop pipelined without adjusting its
  // iteration-count metadata. Speculative mode is always peel-last.
  void markSpeculativePipelining() const;
};

class AIEOuterLoopPipeliner : public FunctionPass {
public:
  static char ID;
  explicit AIEOuterLoopPipeliner(
      std::unique_ptr<const AIEOLPTargetConfig> Config = nullptr)
      : FunctionPass(ID),
        TargetConfig(Config ? std::move(Config)
                            : std::make_unique<AIEOLPTargetConfig>()) {}
  bool runOnFunction(Function &F) override;
  void getAnalysisUsage(AnalysisUsage &AU) const override;
  StringRef getPassName() const override { return "AIE Outer Loop Pipeliner"; }

private:
  LoopInfo *LI = nullptr;
  DominatorTree *DT = nullptr;
  ScalarEvolution *SE = nullptr;
  const std::unique_ptr<const AIEOLPTargetConfig> TargetConfig;

  bool runOnLoop(Loop *L);
  // Run every pipelining precondition as a flat early-return guard and
  // transform L iff all pass. True if L was pipelined.
  bool tryPipelineLoop(Loop *L, const OLPOpts &Opts);
  // Seed Map with each outer-header PHI's incoming value on the FromEdge edge,
  // collapsing loop-carried PHIs to the values seen entering via that edge.
  void seedHeaderPhiEdge(RemapTable &Map, const LoopStructure &LS,
                         BasicBlock *FromEdge) const;
  bool performTransformation(OrigLoopStructure &OrigLS, const OLPOpts &Opts);
  // Pipeline OrigLS in peel-first mode. Returns false, with the IR unchanged
  // apart from LCSSA formation, if peel-first does not apply.
  bool performPeelFirst(OrigLoopStructure &OrigLS, const OLPOpts &Opts);

  // Swap a freshly cloned steady-state LS in for the original by rewiring its
  // preheader, leaving the original unreachable and ready for deletion.
  void swapInClonedLS(const OrigLoopStructure &OrigLS,
                      CloneLoopStructure &SteadyLS) const;

  // Clone OrigLS's stage-0 chain into a new stage-0 top block before the steady
  // loop and adopt it as the steady preheader (entry pointer values).
  void cloneStage0IntoPreheader(const OrigLoopStructure &OrigLS,
                                CloneLoopStructure &SteadyLS,
                                RemapTable &PreheaderVMap);

  // Clone OrigLS's stage-0 chain into the bottom block using next-iteration
  // pointer values, so the loads prefetch for the next iteration.
  void cloneStage0IntoBottom(const OrigLoopStructure &OrigLS,
                             const CloneLoopStructure &SteadyLS,
                             RemapTable &BottomVMap);

  // For each steady stage-0 instruction, merge its preheader (entry-edge) and
  // bottom (back-edge) clones via a header PHI, erase the instruction, and
  // retarget SteadyLS's clone map so the slot now resolves to the merged PHI.
  void createPipelinedPHIs(const OrigLoopStructure &OrigLS,
                           CloneLoopStructure &SteadyLS,
                           const RemapTable &PreheaderVMap,
                           const RemapTable &BottomVMap);

  // Create the last-iteration region (top + inner-loop clone + stores-only
  // bottom) and redirect the steady latch exit into it.
  void peelLastIteration(const OrigLoopStructure &OrigLS,
                         const CloneLoopStructure &SteadyLS);

  // Clone I into Dest before InsertPt, record orig->clone in VMap, and return
  // the clone. A non-empty Suffix renames non-void clones to "<orig><Suffix>".
  static Instruction *cloneInstInto(Instruction &I, BasicBlock &Dest,
                                    BasicBlock::iterator InsertPt,
                                    RemapTable &VMap, const Twine &Suffix);
  // Clone Insts (in order) into DstBB before InsertPt, then remap operands of
  // all the clones through VMap. Returns the clones, parallel to Insts.
  static SmallVector<Instruction *, 16>
  cloneAndRemapInsts(ArrayRef<Instruction *> Insts, BasicBlock &DstBB,
                     BasicBlock::iterator InsertPt, RemapTable &VMap,
                     const Twine &Suffix);
  // Second-pass remap of freshly inserted clones, once all are in place.
  static void remapClones(ArrayRef<Instruction *> Clones, RemapTable &VMap);

  // Translate each instruction of the original LS to its clone via VMap;
  // unmapped entries (e.g. loop-invariant operands) pass through unchanged.
  static SmallVector<Instruction *, 16>
  remapToClone(ArrayRef<Instruction *> Insts, const RemapTable &VMap);

  // Step helpers of peelLastIteration, in call order. The last iteration is
  // cloned structurally from OrigLS (orig->lastiter map); its live-in values
  // come from SteadyLS via seedLastIterInputs / lastIterInputFor.

  // Seed Map so each stage-0 slot and loop-carried header PHI of OrigLS
  // resolves to the value SteadyLS carries into the last iteration (its
  // prefetch / next-iteration value).
  void seedLastIterInputs(RemapTable &Map, const OrigLoopStructure &OrigLS,
                          const CloneLoopStructure &SteadyLS) const;

  // Clone the hardware-loop setup (set.loop.iterations) from Src's top into the
  // last-iteration top.
  void cloneHardwareLoopSetupInto(CloneLoopStructure &LastIterLS,
                                  const LoopStructure &Src) const;

  // Fill the last-iteration inner-loop block clones with remapped OrigLS
  // instruction bodies and wire the top into the inner header.
  void cloneInnerLoopIntoLastIter(const OrigLoopStructure &OrigLS,
                                  CloneLoopStructure &LastIterLS) const;

  // Fill the last-iteration bottom with the pristine original stores and
  // pointer updates only (no prefetch loads), cloned directly from OrigLS.
  void populateLastIterBottom(const OrigLoopStructure &OrigLS,
                              CloneLoopStructure &LastIterLS) const;

  // Splice the last-iteration into the CFG: last-iteration bottom -> original
  // exit, repoint the exit's bottom-predecessor PHIs to it, redirect the
  // steady bottom exit to the last-iteration top.
  void wireLastIterIntoCFG(const OrigLoopStructure &OrigLS,
                           const CloneLoopStructure &SteadyLS,
                           const CloneLoopStructure &LastIterLS) const;

  // Repoint exit PHIs and remap exit live-outs away from the soon-to-be-deleted
  // original loop to its replacement clone.
  void remapExitForReplacement(const OrigLoopStructure &OrigLS,
                               const CloneLoopStructure &ReplacementLS) const;

  // The bottom instructions forming PHI's next-iteration pointer-update
  // chain, or nullopt if it cannot be safely lifted.
  std::optional<SmallPtrSet<Instruction *, 16>>
  collectLiftableBottomChain(const OrigLoopStructure &OrigLS,
                             PHINode &PHI) const;

  // Lift the bottom pointer-update chains (add.2d/add.3d and descendants) to
  // the top-block end so top-block cloning naturally covers them. True if
  // moved.
  bool liftBottomPointerUpdatesToTop(const OrigLoopStructure &OrigLS);

  // Convert the steady loop to a JNZD hardware loop: start.loop.iterations in
  // the preheader, a counter PHI in the header, loop.decrement.reg in the
  // latch. Requires latchCondition().isDowncounting().
  void convertOuterLoopToHardwareLoop(CloneLoopStructure &SteadyLS);

  // --- Peel-first step helpers ---

  // Turn FirstIterLS, a clone of OrigLS, into the first-iteration prologue
  // (full top + inner + stage-0-only bottom) and wire it before the steady
  // loop.
  void peelFirstIteration(const OrigLoopStructure &OrigLS,
                          CloneLoopStructure &SteadyLS,
                          CloneLoopStructure &FirstIterLS);

  // Clone the bottom-block stage-1 instructions (stores + inner-result users)
  // into the beginning of the steady top, reading the previous iteration's
  // values through merge PHIs. Erases stage-1 clones from steady.stage0.bottom.
  void cloneStage1IntoTop(const OrigLoopStructure &OrigLS,
                          CloneLoopStructure &SteadyLS,
                          const CloneLoopStructure &FirstIterLS,
                          ArrayRef<Instruction *> Stage1Inputs);

  // Create the single-block epilogue (lastiter.stage1.bottom) after the steady
  // loop exit, containing the last steady iteration's stage-1 instructions.
  void createStage1Epilogue(const OrigLoopStructure &OrigLS,
                            const CloneLoopStructure &SteadyLS,
                            ArrayRef<Instruction *> Stage1Inputs);
};

} // end anonymous namespace

char AIEOuterLoopPipeliner::ID = 0;
char &llvm::AIEOuterLoopPipelinerID = AIEOuterLoopPipeliner::ID;

INITIALIZE_PASS_BEGIN(AIEOuterLoopPipeliner, DEBUG_TYPE,
                      "AIE Outer Loop Pipeliner", false, false)
INITIALIZE_PASS_DEPENDENCY(LoopInfoWrapperPass)
INITIALIZE_PASS_DEPENDENCY(DominatorTreeWrapperPass)
INITIALIZE_PASS_DEPENDENCY(ScalarEvolutionWrapperPass)
INITIALIZE_PASS_END(AIEOuterLoopPipeliner, DEBUG_TYPE,
                    "AIE Outer Loop Pipeliner", false, false)

llvm::FunctionPass *llvm::createAIEOuterLoopPipelinerPass(
    std::unique_ptr<const AIEOLPTargetConfig> Config) {
  return new AIEOuterLoopPipeliner(std::move(Config));
}

void AIEOuterLoopPipeliner::getAnalysisUsage(AnalysisUsage &AU) const {
  AU.addRequired<LoopInfoWrapperPass>();
  AU.addRequired<DominatorTreeWrapperPass>();
  AU.addRequired<ScalarEvolutionWrapperPass>();
  FunctionPass::getAnalysisUsage(AU);
}

/// Remove dead PHIs and simplify trivial PHIs in all blocks of a function.
static void simplifyTrivialPHIsInFunction(Function &F) {
  // Erasing a PHI can leave one it used dead or trivial in turn, and that one
  // may sit earlier in block order, so run to a fixpoint instead of once.
  bool Changed = true;
  while (Changed) {
    Changed = false;
    for (BasicBlock &BB : F) {
      for (PHINode &PN : make_early_inc_range(BB.phis())) {
        if (PN.use_empty()) {
          PN.eraseFromParent();
          Changed = true;
          continue;
        }
        if (Value *V = PN.hasConstantValue()) {
          PN.replaceAllUsesWith(V);
          PN.eraseFromParent();
          Changed = true;
        }
      }
    }
  }
}

bool AIEOuterLoopPipeliner::runOnFunction(Function &F) {
  if (skipFunction(F))
    return false;

  LI = &getAnalysis<LoopInfoWrapperPass>().getLoopInfo();
  DT = &getAnalysis<DominatorTreeWrapperPass>().getDomTree();
  SE = &getAnalysis<ScalarEvolutionWrapperPass>().getSE();
  LLVM_DEBUG(dbgs() << "AIEOuterLoopPipeliner: " << F.getName() << "\n");

  bool Changed = false;
  SmallVector<Loop *, 4> TopLevelLoops(LI->begin(), LI->end());
  for (Loop *L : TopLevelLoops)
    Changed |= runOnLoop(L);

  // Simplify all trivial PHIs in the function
  if (Changed)
    simplifyTrivialPHIsInFunction(F);

  return Changed;
}

bool AIEOuterLoopPipeliner::runOnLoop(Loop *L) {
  LLVM_DEBUG(dbgs() << "  Considering: ";
             L->getHeader()->printAsOperand(dbgs(), false); dbgs() << "\n");
  // Build per-loop option overrides from !llvm.loop.hint.* metadata.
  AIE::LoopOptionOverrides Overrides(L->getLoopID());
  OLPOpts Opts(Overrides);

  if (tryPipelineLoop(L, Opts))
    return true;

  // Untransformed: recurse into subloops, e.g. a nested middle loop is the only
  // one annotated for pipelining.
  bool Changed = false;
  for (Loop *SubLoop : L->getSubLoops())
    Changed |= runOnLoop(SubLoop);
  return Changed;
}

bool AIEOuterLoopPipeliner::tryPipelineLoop(Loop *L, const OLPOpts &Opts) {
  if (!Opts.Enabled) {
    LLVM_DEBUG(dbgs() << "    Not pipelining: not enabled (flag/metadata)\n");
    return false;
  }

  std::unique_ptr<OrigLoopStructure> LS = OrigLoopStructure::tryBuildFrom(L);
  if (!LS) {
    LLVM_DEBUG(dbgs() << "    Not pipelining: unsupported loop structure\n");
    return false;
  }
  if (!LS->isProfitableToRotate(*SE, Opts.MinTripCount)) {
    LLVM_DEBUG(dbgs() << "    Not pipelining: not profitable to rotate\n");
    return false;
  }

  if (!LS->isSafeToReorderMemoryOps()) {
    LLVM_DEBUG(dbgs() << "    Not pipelining: unsafe to reorder memory ops\n");
    return false;
  }

  LLVM_DEBUG(dbgs() << "  Applying outer loop pipelining on ";
             LS->getTop()->printAsOperand(dbgs(), false); dbgs() << "\n");
  return performTransformation(*LS, Opts);
}

bool OrigLoopStructure::analyzeLoopStructure() {
  // Early validation before populating the inner-loop fields.
  if (OuterLoop->getSubLoops().size() != 1) {
    LLVM_DEBUG(dbgs() << "    Not exactly one subloop\n");
    return false;
  }
  if (!OuterLoop->getLoopLatch()) {
    LLVM_DEBUG(dbgs() << "    No single bottom block\n");
    return false;
  }

  // Validate inner loop components before deriving fields from them.
  InnerLoop = OuterLoop->getSubLoops()[0];
  if (!InnerLoop->getLoopPreheader() || !InnerLoop->getExitBlock() ||
      !InnerLoop->getLoopLatch()) {
    LLVM_DEBUG(dbgs() << "    Inner loop missing preheader/exit/latch\n");
    return false;
  }

  // Populate the top/bottom regions and the derived-field backing state.
  InnerExit = InnerLoop->getExitBlock();
  InnerLoopBlocks.assign(InnerLoop->block_begin(), InnerLoop->block_end());
  OuterLoopID = OuterLoop->getLoopID();
  TopRegion.assign({OuterLoop->getHeader()});
  BottomRegion.assign({OuterLoop->getLoopLatch()});

  // The bottom must be a single block: inner exit == bottom block.
  if (getInnerExit() != getBottom()) {
    LLVM_DEBUG(dbgs() << "    Inner exit != bottom block\n");
    return false;
  }

  if (!discoverTopRegion())
    return false;

  if (!allOuterBlocksAccountedFor())
    return false;

  LLVM_DEBUG(dbgs() << "    top region: " << topRegion().size()
                    << " block(s); stores in bottom block\n");

  if (!canAdjustLoopBound()) {
    LLVM_DEBUG(dbgs() << "    Cannot adjust loop bound\n");
    return false;
  }
  return true;
}

bool OrigLoopStructure::discoverTopRegion() {
  // The derived getTop() assumes the linear single-block top
  // (top block == inner preheader); validate that against LoopInfo here.
  if (InnerLoop->getLoopPreheader() != getTop()) {
    LLVM_DEBUG(dbgs() << "    Inner preheader != top block\n");
    return false;
  }
  TopRegion.assign({getTop()});
  return true;
}

bool OrigLoopStructure::allOuterBlocksAccountedFor() const {
  for (BasicBlock *BB : OuterLoop->blocks()) {
    const bool Accounted = getInnerLoop()->contains(BB) || BB == getBottom() ||
                           topRegion().contains(BB);
    if (Accounted)
      continue;
    LLVM_DEBUG(dbgs() << "    Unexpected outer-loop block: " << BB->getName()
                      << "\n");
    return false;
  }
  return true;
}

bool OrigLoopStructure::isInnerLoopHardwareLoop() const {
  auto *BI = dyn_cast<BranchInst>(getInnerLatch()->getTerminator());
  if (!BI || !BI->isConditional())
    return false;
  auto *Cond = dyn_cast<Instruction>(BI->getCondition());
  return Cond && AIEIRUtils::isHardwareLoopDecrement(Cond);
}

SmallVector<LoadInst *, 16> OrigLoopStructure::collectTopLoads() const {
  // Loads live in the single top block.
  SmallVector<LoadInst *, 16> Loads;
  for (Instruction &I : *getTop())
    if (auto *L = dyn_cast<LoadInst>(&I))
      Loads.push_back(L);
  return Loads;
}

SmallVector<StoreInst *, 16> OrigLoopStructure::collectBottomStores() const {
  // Stores live in the single bottom block.
  SmallVector<StoreInst *, 16> Stores;
  for (Instruction &I : *getBottom())
    if (auto *S = dyn_cast<StoreInst>(&I))
      Stores.push_back(S);
  return Stores;
}

void AIEOuterLoopPipeliner::seedHeaderPhiEdge(RemapTable &Map,
                                              const LoopStructure &LS,
                                              BasicBlock *FromEdge) const {
  for (PHINode &PHI : LS.getTop()->phis()) {
    int Idx = PHI.getBasicBlockIndex(FromEdge);
    if (Idx >= 0)
      Map[&PHI] = PHI.getIncomingValue(Idx);
  }
}

unsigned OrigLoopStructure::countBasePointerPHIs() const {
  unsigned Count = 0;
  for (const PHINode &PHI : getTop()->phis()) {
    if (PHI.getType()->isPointerTy())
      ++Count;
  }
  return Count;
}

bool OrigLoopStructure::isProfitableToRotate(ScalarEvolution &SE,
                                             unsigned MinTripCount) const {
  if (!isInnerLoopHardwareLoop()) {
    LLVM_DEBUG(dbgs() << "    Inner loop is not a hardware loop\n");
    return false;
  }
  std::optional<int64_t> MinTC = llvm::getMinTripCount(getOuterLoop(), &SE);
  const bool TripCountTooLow = !MinTC || *MinTC < (int64_t)MinTripCount;
  if (TripCountTooLow) {
    LLVM_DEBUG(dbgs() << "    Trip count too low\n");
    return false;
  }

  return true;
}

// A volatile or atomic memory op can never be reordered.
template <typename MemInstT>
static bool anyVolatileOrAtomic(ArrayRef<MemInstT *> MemOps) {
  return llvm::any_of(MemOps, [](const MemInstT *M) {
    return M->isVolatile() || M->isAtomic();
  });
}

// Whether any of Insts has side effects. Reading memory is not a side effect.
static bool hasSideEffects(ArrayRef<Instruction *> Insts) {
  return llvm::any_of(
      Insts, [](const Instruction *I) { return I->mayHaveSideEffects(); });
}

// Whether I accesses memory, reads included, or has other side effects.
static bool accessesMemoryOrHasSideEffects(const Instruction &I) {
  return I.mayReadOrWriteMemory() || I.mayHaveSideEffects();
}

bool OrigLoopStructure::isSafeToReorderMemoryOps() const {
  // TODO(outer-loop-pipeliner): add alias/dependence analysis for load/store
  // reordering; for now only reject never-reorderable volatile/atomic ops.
  if (anyVolatileOrAtomic<LoadInst>(collectTopLoads())) {
    LLVM_DEBUG(dbgs() << "    Unsafe: volatile/atomic top-block load\n");
    return false;
  }
  if (anyVolatileOrAtomic<StoreInst>(collectBottomStores())) {
    LLVM_DEBUG(dbgs() << "    Unsafe: volatile/atomic bottom-block store\n");
    return false;
  }
  return true;
}

SmallPtrSet<Instruction *, 32>
OrigLoopStructure::collectClosure(ArrayRef<Instruction *> Seeds,
                                  bool TraverseUsers,
                                  bool IncludeBottom) const {
  SmallPtrSet<Instruction *, 32> Closure;
  SmallVector<Instruction *, 32> Worklist;
  auto Enqueue = [&](Instruction *I) {
    if (!I)
      return;
    if (!isPipelineableValue(I, IncludeBottom))
      return;
    if (Closure.insert(I).second)
      Worklist.push_back(I);
  };
  for (Instruction *I : Seeds)
    Enqueue(I);

  while (!Worklist.empty()) {
    Instruction *I = Worklist.pop_back_val();
    if (TraverseUsers) {
      for (User *U : I->users())
        Enqueue(dyn_cast<Instruction>(U));
      continue;
    }

    for (Value *Op : I->operands())
      Enqueue(dyn_cast<Instruction>(Op));
  }
  return Closure;
}

SmallPtrSet<Instruction *, 32> OrigLoopStructure::collectStage1Cone(
    function_ref<bool(const Instruction *)> IsSplitPoint) const {
  // Forward closure from the top-block loads: the candidates a stage-1 split
  // point (e.g. a wide-vector producer; see isStage1SplitPoint) is found among.
  SmallVector<Instruction *, 16> TopLoads;
  topRegion().forEachInstruction([&](Instruction *I) {
    if (isa<LoadInst>(I))
      TopLoads.push_back(I);
  });
  const SmallPtrSet<Instruction *, 32> ReachableFromLoad =
      collectClosure(TopLoads, /*TraverseUsers=*/true);

  // Seed the cone with those split points, then take their forward closure (all
  // descendants within the top).
  SmallVector<Instruction *, 16> SplitPoints;
  for (Instruction *I : ReachableFromLoad)
    if (IsSplitPoint(I))
      SplitPoints.push_back(I);
  return collectClosure(SplitPoints, /*TraverseUsers=*/true);
}

void OrigLoopStructure::seedFromInnerLoop(
    SmallVectorImpl<Instruction *> &Seeds) {
  auto Seed = [&](Value *V) {
    if (auto *I = dyn_cast<Instruction>(V))
      Seeds.push_back(I);
  };
  // Seed from values used inside the inner loop.
  for (BasicBlock *BB : getInnerLoop()->blocks())
    for (Instruction &I : *BB)
      for (Value *Op : I.operands())
        Seed(Op);
  // Seed from initial values of inner header PHIs (from the preheader).
  for (PHINode &PHI : getInnerHeader()->phis())
    for (unsigned I = 0; I < PHI.getNumIncomingValues(); ++I)
      if (PHI.getIncomingBlock(I) == getTop())
        Seed(PHI.getIncomingValue(I));
}

void OrigLoopStructure::seedFromLoads(SmallVectorImpl<Instruction *> &Seeds,
                                      const AIEOLPTargetConfig &Config) {
  topRegion().forEachInstruction([&](Instruction *I) {
    // Target load intrinsics seed the chain the way a plain load does.
    if (Config.isLeanStage0LoadIntrinsic(*I)) {
      Seeds.push_back(I);
      return;
    }

    if (!isa<LoadInst>(I))
      return;
    Seeds.push_back(I);
    // Also include single-user loads' lean-stage0 intrinsic users.
    if (I->hasOneUser()) {
      auto *User = cast<Instruction>(*I->user_begin());
      if (Config.isLeanStage0Intrinsic(*User))
        Seeds.push_back(User);
    }
  });
}

void OrigLoopStructure::appendStagesInProgramOrder(
    const BlockRegion &Region, function_ref<bool(const Instruction *)> IsStage1,
    bool IncludeBottom, bool PopulateStage1) {
  Region.forEachInstruction([&](Instruction *I) {
    if (!isPipelineCandidate(I, IncludeBottom))
      return;
    if (!IsStage1(I))
      Stage0Insts.push_back(I);
    else if (PopulateStage1)
      Stage1Insts.push_back(I);
  });
}

void OrigLoopStructure::collectStage0(
    function_ref<void(SmallVectorImpl<Instruction *> &)> SeedCollector,
    bool PopulateStage1) {
  SmallVector<Instruction *, 16> Seeds;
  SeedCollector(Seeds);

  const SmallPtrSet<Instruction *, 32> Stage0Set =
      collectClosure(Seeds, /*TraverseUsers=*/false);

  // Emit stage-0 and (optionally) stage-1 candidates in region program order.
  appendStagesInProgramOrder(
      topRegion(), [&](const Instruction *I) { return !Stage0Set.count(I); },
      /*IncludeBottom=*/false, PopulateStage1);

  LLVM_DEBUG(dbgs() << "    Stages: " << stage0Insts().size() << " stage-0, "
                    << stage1Insts().size() << " stage-1 instructions\n");
}

void OrigLoopStructure::considerPointerUpdate(
    Instruction *PtrUpdateInst, bool AllowOuterPhiBase,
    const AIEOLPTargetConfig &Config,
    const SmallPtrSetImpl<Instruction *> &Stage0Set,
    SmallPtrSetImpl<Instruction *> &ToPromote) const {
  // The pointer operand of a GEP or add.2d/add.3d, or nullptr otherwise.
  auto GetPointerBase = [&](Instruction *I) -> Value * {
    if (auto *GEP = dyn_cast<GetElementPtrInst>(I))
      return GEP->getPointerOperand();
    if (auto *II = dyn_cast<IntrinsicInst>(I)) {
      if (Config.isSafePointerIncrementIntrinsic(II->getIntrinsicID()))
        return II->getArgOperand(0); // First argument is the input pointer
    }
    return nullptr;
  };

  auto IsPointerUpdate = [&](Instruction *I) -> bool {
    return GetPointerBase(I) != nullptr;
  };

  if (!PtrUpdateInst || !isInTop(PtrUpdateInst) ||
      !IsPointerUpdate(PtrUpdateInst) || Stage0Set.count(PtrUpdateInst))
    return;

  SmallVector<Instruction *, 4> PtrUpdateChain;
  Instruction *Current = PtrUpdateInst;
  bool Promote = false;
  while (Current) {
    PtrUpdateChain.push_back(Current);
    auto *BaseInst = dyn_cast<Instruction>(GetPointerBase(Current));
    if (!BaseInst) {
      Current = nullptr;
      continue;
    }
    const bool OuterPhiBase =
        AllowOuterPhiBase && isa<PHINode>(BaseInst) && isInTop(BaseInst);
    if (Stage0Set.count(BaseInst) || OuterPhiBase) {
      Promote = true;
      break;
    }
    // Keep walking while the base is itself a pointer update in the top.
    if (isInTop(BaseInst) && IsPointerUpdate(BaseInst))
      Current = BaseInst;
    else
      Current = nullptr;
  }
  if (!Promote)
    return;
  for (Instruction *I : PtrUpdateChain)
    if (!Stage0Set.count(I))
      ToPromote.insert(I);
}

void OrigLoopStructure::collectDerivedPointerUpdates(
    const AIEOLPTargetConfig &Config) {
  // Build a set of current stage-0 instructions for fast lookup.
  SmallPtrSet<Instruction *, 32> Stage0Set(Stage0Insts.begin(),
                                           Stage0Insts.end());

  // Track instructions to move from stage-1 to stage-0.
  SmallPtrSet<Instruction *, 8> ToPromote;

  // Consider pointer updates arriving on the edge from Pred into Block.
  auto ConsiderIncoming = [&](BasicBlock *Block, BasicBlock *Pred,
                              bool AllowOuterPhiBase) {
    for (PHINode &PHI : Block->phis()) {
      int Idx = PHI.getBasicBlockIndex(Pred);
      if (Idx < 0)
        continue;
      if (auto *I = dyn_cast<Instruction>(PHI.getIncomingValue(Idx)))
        considerPointerUpdate(I, AllowOuterPhiBase, Config, Stage0Set,
                              ToPromote);
    }
  };

  // Outer-header backedge updates whose base is already in stage 0.
  ConsiderIncoming(getTop(), getBottom(), /*AllowOuterPhiBase=*/false);

  // Inner-loop start steps. They sit in the header with no load beside them,
  // so the address combiner leaves them as standalone padds. The inner header
  // reads them through the stage-0 merge PHI instead.
  ConsiderIncoming(getInnerHeader(), getTop(), /*AllowOuterPhiBase=*/true);

  if (ToPromote.empty())
    return;

  // Move promoted instructions from Stage1Insts to Stage0Insts, preserving
  // program order: rebuild both lists.
  Stage0Insts.clear();
  Stage1Insts.clear();
  appendStagesInProgramOrder(topRegion(), [&](const Instruction *I) {
    return !Stage0Set.count(I) && !ToPromote.count(I);
  });

  LLVM_DEBUG(dbgs() << "    After collectDerivedPointerUpdates: "
                    << stage0Insts().size() << " stage-0, "
                    << stage1Insts().size() << " stage-1 instructions\n");
}

void OrigLoopStructure::collectStages(
    function_ref<bool(const Instruction *)> IsSplitPoint) {
  // Stage 1 is the split-point cone. With no split point every candidate
  // backward-reachable from the inner loop is stage 0.
  const SmallPtrSet<Instruction *, 32> Stage1Set =
      collectStage1Cone(IsSplitPoint);
  if (Stage1Set.empty()) {
    // Fallback: the fallback only follows SSA def-use edges from the inner
    // loop. Do not pipeline when the top contains an effectful candidate: its
    // consumer may be connected through target state rather than SSA, so moving
    // its operands without moving the operation would be incorrect.
    if (llvm::any_of(*getTop(), [this](Instruction &I) {
          return isPipelineCandidate(&I) && I.mayHaveSideEffects();
        }))
      return;

    collectStage0([this](auto &S) { seedFromInnerLoop(S); },
                  /*PopulateStage1=*/true);
    return;
  }

  // Stage 0 is every other pipeline candidate (the load/address chain).
  appendStagesInProgramOrder(
      topRegion(), [&](const Instruction *I) { return Stage1Set.count(I); });

  LLVM_DEBUG(dbgs() << "    Stages: " << stage0Insts().size() << " stage-0, "
                    << stage1Insts().size() << " stage-1 instructions\n");
}

void OrigLoopStructure::collectLeanStage0(const AIEOLPTargetConfig &Config) {
  collectStage0([this, &Config](auto &S) { seedFromLoads(S, Config); },
                /*PopulateStage1=*/true);
}

SmallPtrSet<Instruction *, 32> OrigLoopStructure::computeStage0Pinned(
    const SmallSetVector<PHINode *, 4> &Stage1Recs) const {
  // Values the next iteration needs from this bottom block stay in stage-0
  // with everything they are computed from: the header PHIs' back-edge values
  // and the latch counter and compare. Stage-1 reads them through its input
  // PHIs.
  const LatchConditionInfo &Bound = latchCondition();
  SmallVector<Instruction *, 8> Stage0Roots;
  for (PHINode &PHI : getTop()->phis()) {
    if (Stage1Recs.contains(&PHI))
      continue;
    if (auto *I =
            dyn_cast<Instruction>(PHI.getIncomingValueForBlock(getBottom()));
        I && isInBottom(I))
      Stage0Roots.push_back(I);
  }
  for (Instruction *I :
       {cast_or_null<Instruction>(Bound.Counter), cast<Instruction>(Bound.Cmp),
        cast_or_null<Instruction>(Bound.LoopDecInReg)})
    if (I && isInBottom(I))
      Stage0Roots.push_back(I);
  return collectClosure(Stage0Roots, /*TraverseUsers=*/false,
                        /*IncludeBottom=*/true);
}

Instruction *OrigLoopStructure::getBottomBackEdge(const PHINode &PHI) const {
  const int Idx = PHI.getBasicBlockIndex(getBottom());
  if (Idx < 0)
    return nullptr;
  auto *BackEdge = dyn_cast<Instruction>(PHI.getIncomingValue(Idx));
  if (!BackEdge || !isInBottom(BackEdge) || isa<PHINode>(BackEdge))
    return nullptr;
  return BackEdge;
}

bool OrigLoopStructure::isStage1RecurrenceCandidate(const PHINode &PHI) const {
  const LatchConditionInfo &Bound = latchCondition();
  if (&PHI == Bound.IV || &PHI == Bound.JNZDCounterPhiNode ||
      !getBottomBackEdge(PHI) || PHI.use_empty())
    return false;
  // Only non-PHI bottom-block users: the steady top would see the shifted
  // (previous-iteration) value.
  return all_of(PHI.users(), [&](const User *U) {
    auto *UI = cast<Instruction>(U);
    return isInBottom(UI) && !isa<PHINode>(UI);
  });
}

bool OrigLoopStructure::isRecurrenceInStage1(
    const PHINode &PHI, const SmallPtrSetImpl<Instruction *> &Stage1Set) const {
  return Stage1Set.contains(getBottomBackEdge(PHI)) &&
         all_of(PHI.users(), [&](const User *U) {
           return Stage1Set.contains(cast<Instruction>(U));
         });
}

SmallPtrSet<Instruction *, 32> OrigLoopStructure::growStage1Set(
    const SmallPtrSetImpl<Instruction *> &Stage0Pinned, bool &IsClosed,
    ArrayRef<Instruction *> ExtraSeeds) const {
  // Stage-1 starts from the bottom-block instructions computed from the
  // inner-loop results (LCSSA PHIs), possibly through stage-0 values, and is
  // closed under bottom-block users and operands outside stage-0: the stores,
  // their address computations, and anything else computed from what they
  // store. Being closed under users means that no instruction left in the
  // bottom block reads a stage-1 value. ExtraSeeds are added to the start set
  // (the users of stage-1 recurrence PHIs).
  SmallVector<Instruction *, 32> Worklist;
  SmallPtrSet<Instruction *, 32> FromInnerResults;
  for (PHINode &PHI : getBottom()->phis())
    Worklist.push_back(&PHI);
  while (!Worklist.empty()) {
    Instruction *I = Worklist.pop_back_val();
    for (User *U : I->users()) {
      auto *UI = cast<Instruction>(U);
      if (isInBottom(UI) && !isa<PHINode>(UI) &&
          FromInnerResults.insert(UI).second)
        Worklist.push_back(UI);
    }
  }

  SmallPtrSet<Instruction *, 32> Stage1Set;
  IsClosed = true;
  auto Enqueue = [&](Value *V) {
    auto *I = dyn_cast<Instruction>(V);
    if (!I || !isInBottom(I) || isa<PHINode>(I) || Stage0Pinned.contains(I))
      return;
    if (!isPipelineCandidate(I, /*IncludeBottom=*/true)) {
      IsClosed = false;
      return;
    }
    if (Stage1Set.insert(I).second)
      Worklist.push_back(I);
  };
  for (Instruction *I : FromInnerResults)
    Enqueue(I);
  for (Instruction *I : ExtraSeeds)
    Enqueue(I);
  while (!Worklist.empty()) {
    Instruction *I = Worklist.pop_back_val();
    for (User *U : I->users())
      Enqueue(U);
    for (Value *Op : I->operands())
      Enqueue(Op);
  }
  return Stage1Set;
}

SmallPtrSet<Instruction *, 32> OrigLoopStructure::growStage1SetWith(
    const SmallSetVector<PHINode *, 4> &Stage1Recs, bool &IsClosed) const {
  const SmallPtrSet<Instruction *, 32> Stage0Pinned =
      computeStage0Pinned(Stage1Recs);
  SmallPtrSet<Instruction *, 32> Stage1Set =
      growStage1Set(Stage0Pinned, IsClosed);
  if (!IsClosed)
    return Stage1Set;

  SmallVector<Instruction *, 8> RecurrenceUsers;
  for (PHINode *PHI : Stage1Recs) {
    const bool ReadByStage1 = any_of(PHI->users(), [&](User *U) {
      return Stage1Set.contains(cast<Instruction>(U));
    });
    if (ReadByStage1)
      for (User *U : PHI->users())
        RecurrenceUsers.push_back(cast<Instruction>(U));
  }
  if (RecurrenceUsers.empty())
    return Stage1Set;
  return growStage1Set(Stage0Pinned, IsClosed, RecurrenceUsers);
}

SmallSetVector<PHINode *, 4> OrigLoopStructure::selectStage1Recurrences(
    SmallPtrSet<Instruction *, 32> &Stage1Set, bool &IsClosed) const {
  SmallSetVector<PHINode *, 4> Stage1Recs;
  if (PeelFirstStage1Recurrences)
    for (PHINode &PHI : getTop()->phis())
      if (isStage1RecurrenceCandidate(PHI))
        Stage1Recs.insert(&PHI);

  // Drop the candidates whose recurrence does not land fully in stage-1 until
  // the set is stable. Each round only removes candidates, so this terminates.
  while (true) {
    Stage1Set = growStage1SetWith(Stage1Recs, IsClosed);
    if (!IsClosed && !Stage1Recs.empty()) {
      // Retry with every back-edge value pinned to stage-0.
      Stage1Recs.clear();
      continue;
    }
    if (!Stage1Recs.remove_if([&](PHINode *PHI) {
          return !isRecurrenceInStage1(*PHI, Stage1Set);
        }))
      return Stage1Recs;
  }
}

void OrigLoopStructure::collectFirstIterStages() {
  SmallPtrSet<Instruction *, 32> Stage1Set;
  bool IsClosed = true;
  Stage1Recurrences = selectStage1Recurrences(Stage1Set, IsClosed);
  if (!IsClosed) {
    LLVM_DEBUG(dbgs() << "    Peel-first: stage-1 reaches a bottom-block "
                         "instruction that cannot move\n");
    return;
  }

  // Emit stage-1 (consumers, deferred to the next iteration) and stage-0
  // (ptr-updates, stationary) candidates from the bottom region in program
  // order. As in peel-last, stage-0 is the part of an iteration that runs
  // first and stage-1 the part that runs later.
  appendStagesInProgramOrder(
      bottomRegion(),
      [&](const Instruction *I) { return Stage1Set.contains(I); },
      /*IncludeBottom=*/true);
  Stage1Lookup.insert(Stage1Insts.begin(), Stage1Insts.end());

  LLVM_DEBUG({
    dbgs() << "    Peel-first: " << stage1Insts().size()
           << " stage-1 (consumers), " << stage0Insts().size()
           << " stage-0 (ptr-updates) in bottom\n";
    for (Instruction *I : stage1Insts())
      dbgs() << "      [stage-1/deferred] " << *I << "\n";
    for (Instruction *I : stage0Insts())
      dbgs() << "      [stage-0/stationary] " << *I << "\n";
    for (PHINode *PHI : stage1Recurrences())
      dbgs() << "      [stage-1/recurrence] " << *PHI << "\n";
  });
}

SmallVector<Instruction *, 16>
AIEOuterLoopPipeliner::remapToClone(ArrayRef<Instruction *> Insts,
                                    const RemapTable &VMap) {
  SmallVector<Instruction *, 16> Out;
  for (Instruction *I : Insts) {
    auto It = VMap.find(I);
    Out.push_back(It != VMap.end()
                      ? cast<Instruction>(static_cast<Value *>(It->second))
                      : I);
  }
  return Out;
}

void AIEOuterLoopPipeliner::cloneStage0IntoPreheader(
    const OrigLoopStructure &OrigLS, CloneLoopStructure &SteadyLS,
    RemapTable &PreheaderVMap) {
  Function *F = SteadyLS.getTop()->getParent();
  BasicBlock *Preheader = SteadyLS.getPreheader();

  // Seed PreheaderVMap with the entry (preheader) values of the top block PHIs
  // so the entry clone's loads use the entry pointers.
  seedHeaderPhiEdge(PreheaderVMap, SteadyLS, Preheader);

  BasicBlock *Stage0Top =
      BasicBlock::Create(F->getContext(), "stage0.top", F, SteadyLS.getTop());
  PreheaderVMap[SteadyLS.getTop()] = Stage0Top;
  cloneAndRemapInsts(remapToClone(OrigLS.stage0Insts(), SteadyLS.cloneMap()),
                     *Stage0Top, Stage0Top->end(), PreheaderVMap, ".top");

  BranchInst::Create(SteadyLS.getTop(), Stage0Top);
  Preheader->getTerminator()->replaceSuccessorWith(SteadyLS.getTop(),
                                                   Stage0Top);

  // The stage-0 top block is now the preheader for the steady LS.
  SteadyLS.installPreheader(Stage0Top);
  LLVM_DEBUG(dbgs() << "    Created stage-0 top block: " << Stage0Top->getName()
                    << "\n");
}

Instruction *AIEOuterLoopPipeliner::cloneInstInto(Instruction &I,
                                                  BasicBlock &Dest,
                                                  BasicBlock::iterator InsertPt,
                                                  RemapTable &VMap,
                                                  const Twine &Suffix) {
  Instruction *Clone = I.clone();
  SmallString<32> SuffixStorage;
  StringRef SuffixStr = Suffix.toStringRef(SuffixStorage);
  if (!SuffixStr.empty() && !Clone->getType()->isVoidTy())
    Clone->setName(I.getName() + SuffixStr);
  Clone->insertBefore(Dest, InsertPt);
  VMap[&I] = Clone;
  return Clone;
}

void AIEOuterLoopPipeliner::remapClones(ArrayRef<Instruction *> Clones,
                                        RemapTable &VMap) {
  for (Instruction *CloneI : Clones)
    RemapInstruction(CloneI, VMap,
                     RF_NoModuleLevelChanges | RF_IgnoreMissingLocals);
}

SmallVector<Instruction *, 16> AIEOuterLoopPipeliner::cloneAndRemapInsts(
    ArrayRef<Instruction *> Insts, BasicBlock &DstBB,
    BasicBlock::iterator InsertPt, RemapTable &VMap, const Twine &Suffix) {
  SmallVector<Instruction *, 16> Clones;
  for (Instruction *I : Insts)
    Clones.push_back(cloneInstInto(*I, DstBB, InsertPt, VMap, Suffix));
  remapClones(Clones, VMap);
  return Clones;
}

CloneLoopStructure::CloneLoopStructure(const LoopStructure &Src,
                                       const Twine &Suffix, CloneRole Role) {
  Function *F = Src.getTop()->getParent();

  // Blocks in program order; CloneBasicBlock seeds CloneMap (src->clone).
  SmallVector<BasicBlock *, 8> OrigBlocks = Src.blocksInProgramOrder();

  SmallString<32> SuffixStorage;
  StringRef SuffixStr = Suffix.toStringRef(SuffixStorage);
  SmallVector<BasicBlock *, 8> CloneBlocks;
  for (BasicBlock *BB : OrigBlocks) {
    BasicBlock *CB = CloneBasicBlock(BB, CloneMap, "." + SuffixStr, F);
    // Move the clone before its original so it inherits the program-order slot
    // once the original LS is deleted.
    CB->moveBefore(BB);
    CloneMap[BB] = CB;
    CloneBlocks.push_back(CB);
  }

  // Remap within-LS references; edges leaving the LS stay pointed at the
  // originals for the caller to rewire (they are absent from CloneMap).
  remapInstructionsInBlocks(CloneBlocks, CloneMap);

  InnerExit = clonedBlock(Src.getInnerExit());
  for (BasicBlock *BB : Src.getInnerBlocks())
    InnerLoopBlocks.push_back(clonedBlock(BB));
  OuterLoopID = Src.getOuterLoopID();

  // Mirror the regions onto the clones so membership queries work on the clone.
  SmallVector<BasicBlock *, 4> CloneTopBlocks;
  for (BasicBlock *BB : Src.topRegion().blocks())
    CloneTopBlocks.push_back(clonedBlock(BB));
  TopRegion.assign(CloneTopBlocks);
  BottomRegion.assign({clonedBlock(Src.getBottom())});

  // Copy the cached latch condition; its pointers still reference the source LS
  // until remapBoundThroughCloneMap retargets them to this clone.
  OuterLoopCondition = Src.latchCondition();

  const CloneRoleNames Names = roleNames(Role);
  getTop()->setName(SuffixStr + "." + Names.Top);
  getBottom()->setName(SuffixStr + "." + Names.Bottom);
  for (auto [Orig, Clone] : zip(Src.getInnerBlocks(), getInnerBlocks()))
    Clone->setName(SuffixStr + "." + Names.Inner + Orig->getName());
}

CloneLoopStructure::CloneLoopStructure(const LoopStructure &Src) {
  OuterLoopID = Src.getOuterLoopID();
  Function *F = Src.getTop()->getParent();
  LLVMContext &Ctx = F->getContext();

  // The last-iteration LS is spliced just before the source loop's exit
  // successor; all its blocks are created before that block.
  BasicBlock *Exit = Src.getExitBlock();

  // The last-iteration top is also its inner preheader; inner-loop PHIs
  // incoming from the source top now come from it.
  BasicBlock *LastIterTop =
      BasicBlock::Create(Ctx, "lastiter.stage1.top", F, Exit);
  CloneMap[Src.getTop()] = LastIterTop;

  // One empty clone per inner-loop block, named lastiter.stage1.inner.<orig>,
  // recorded in CloneMap so the body cloners can resolve each block to its
  // clone.
  for (BasicBlock *BB : Src.getInnerBlocks()) {
    BasicBlock *Clone = BasicBlock::Create(
        Ctx, "lastiter.stage1.inner." + BB->getName(), F, Exit);
    CloneMap[BB] = Clone;
    InnerLoopBlocks.push_back(Clone);
  }

  // The last-iteration bottom is also the inner exit, so the cloned inner loop
  // and stores resolve their exits to it. It carries no stage-0 prefetch.
  BasicBlock *LastIterBottom =
      BasicBlock::Create(Ctx, "lastiter.stage1.bottom", F, Exit);
  CloneMap[Src.getBottom()] = LastIterBottom;
  if (Src.getInnerExit() == Src.getBottom())
    CloneMap[Src.getInnerExit()] = LastIterBottom;

  InnerExit = LastIterBottom;
  TopRegion.assign({LastIterTop});
  BottomRegion.assign({LastIterBottom});
}

void AIEOuterLoopPipeliner::swapInClonedLS(const OrigLoopStructure &OrigLS,
                                           CloneLoopStructure &SteadyLS) const {
  BasicBlock *Preheader = OrigLS.getPreheader();

  // Redirecting leaves the original LS unreachable, so capture the preheader on
  // the clone now — LoopInfo can no longer recover it afterwards.
  Preheader->getTerminator()->replaceSuccessorWith(OrigLS.getTop(),
                                                   SteadyLS.getTop());
  SteadyLS.recordExistingPreheader(Preheader);

  // The steady latch remains connected to the exit until the last iteration
  // takes ownership of the exit-PHI incoming edge.
}

Value *CloneLoopStructure::lastIterInputFor(Value *Src) const {
  Value *Clone = cloneOf(Src);
  // A header PHI of this loop carries the next-iteration value on its back
  // edge; that is what the peeled final iteration consumes.
  if (auto *PHI = dyn_cast<PHINode>(Clone); PHI && PHI->getParent() == getTop())
    return PHI->getIncomingValueForBlock(getBottom());
  return Clone;
}

void CloneLoopStructure::remapBoundThroughCloneMap() {
  auto Map = [&](Value *V) -> Value * { return V ? cloneOf(V) : V; };
  LatchConditionInfo &B = *OuterLoopCondition;
  B.Cmp = cast<ICmpInst>(Map(B.Cmp));
  B.Limit = Map(B.Limit);
  B.Counter = cast_or_null<BinaryOperator>(Map(B.Counter));
  B.IV = cast_or_null<PHINode>(Map(B.IV));
  // LoopStart sits outside the loop and is shared with the source, unmapped.
  B.LoopDecInReg = cast_or_null<IntrinsicInst>(Map(B.LoopDecInReg));
  B.JNZDCounterPhiNode = cast_or_null<PHINode>(Map(B.JNZDCounterPhiNode));
}

bool OrigLoopStructure::isInStage1(const Instruction *I) const {
  assert(Stage1Lookup.size() == Stage1Insts.size() &&
         "stage-1 lookup set is out of date");
  return Stage1Lookup.contains(I);
}

void OrigLoopStructure::removeFromCFG() const {
  SmallVector<BasicBlock *, 8> Dead = blocksInProgramOrder();

  // Remove external PHI incoming edges before deleting unreachable blocks.
  SmallPtrSet<BasicBlock *, 8> DeadSet(Dead.begin(), Dead.end());
  for (BasicBlock *BB : Dead) {
    for (BasicBlock *Succ : successors(BB)) {
      if (DeadSet.contains(Succ))
        continue;
      for (PHINode &PN : make_early_inc_range(Succ->phis()))
        while (PN.getBasicBlockIndex(BB) >= 0)
          PN.removeIncomingValue(BB, /*DeletePHIIfEmpty=*/false);
    }
    BB->getTerminator()->eraseFromParent();
    new UnreachableInst(BB->getContext(), BB);
  }

  // Every use that survives must have been remapped to a clone:
  // DeleteDeadBlocks turns whatever is left into poison. Check in every build,
  // since release builds would otherwise miscompile silently.
  for (BasicBlock *BB : Dead)
    for (Instruction &I : *BB)
      for (User *U : I.users()) {
        auto *UI = dyn_cast<Instruction>(U);
        if (UI && !DeadSet.contains(UI->getParent()))
          reportFatalInternalError(
              "AIE outer loop pipeliner: surviving use of an original-loop "
              "value would become poison");
      }

  DeleteDeadBlocks(Dead);
}

void AIEOuterLoopPipeliner::cloneStage0IntoBottom(
    const OrigLoopStructure &OrigLS, const CloneLoopStructure &SteadyLS,
    RemapTable &BottomVMap) {
  // Seed BottomVMap with the next-iteration (latch incoming) values of the
  // outer header PHIs so the cloned loads prefetch the next iteration's
  // pointers.
  seedHeaderPhiEdge(BottomVMap, SteadyLS, SteadyLS.getBottom());

  SmallVector<Instruction *, 16> Stage0Insts =
      remapToClone(OrigLS.stage0Insts(), SteadyLS.cloneMap());
  Instruction *LatchTerm = SteadyLS.getBottom()->getTerminator();
  cloneAndRemapInsts(Stage0Insts, *SteadyLS.getBottom(),
                     LatchTerm->getIterator(), BottomVMap, ".bottom");
  LLVM_DEBUG(dbgs() << "    Cloned stage-0 into bottom block\n");
}

// What eraseClones requires of the clones it erases.
enum class CloneErasePolicy {
  // Every clone is dead once the others are erased: each user is one of the
  // clones. Any other user would read a deleted value, so it is a fatal error.
  RequireDead,
  // Erase only the clones that have no users left; keep the others.
  KeepIfUsed,
};

// Erase Clones in reverse program order, so that users go before the values
// they read.
static void eraseClones(ArrayRef<Instruction *> Clones,
                        CloneErasePolicy Policy) {
  if (Policy == CloneErasePolicy::RequireDead) {
    SmallPtrSet<Instruction *, 16> Erased(Clones.begin(), Clones.end());
    for (Instruction *I : Clones)
      for (User *U : I->users())
        if (!Erased.contains(cast<Instruction>(U)))
          reportFatalInternalError("AIE outer loop pipeliner: an erased "
                                   "stage-1 instruction still has a user");
  }
  for (Instruction *I : reverse(Clones))
    if (Policy == CloneErasePolicy::RequireDead || I->use_empty())
      I->eraseFromParent();
}

// Create a PHI before InsertPt that merges EntryVal, incoming from EntryBB, and
// BackVal, incoming from the back edge BackBB.
static PHINode *createMergePHI(Type *Ty, const Twine &Name,
                               BasicBlock::iterator InsertPt, Value *EntryVal,
                               BasicBlock *EntryBB, Value *BackVal,
                               BasicBlock *BackBB) {
  PHINode *PHI = PHINode::Create(Ty, 2, Name);
  PHI->insertBefore(InsertPt);
  PHI->addIncoming(EntryVal, EntryBB);
  PHI->addIncoming(BackVal, BackBB);
  return PHI;
}

void AIEOuterLoopPipeliner::createPipelinedPHIs(const OrigLoopStructure &OrigLS,
                                                CloneLoopStructure &SteadyLS,
                                                const RemapTable &PreheaderVMap,
                                                const RemapTable &BottomVMap) {
  BasicBlock *Preheader = SteadyLS.getPreheader();
  Instruction *InsertPt = &*SteadyLS.getTop()->getFirstInsertionPt();

  // Walk OrigLS stage-0 and its steady clones together: the merged PHI replaces
  // the steady clone, and SteadyLS's map is retargeted Orig -> PHI so the slot
  // resolves to the merged PHI afterwards (e.g. for lastIterInputFor).
  SmallVector<Instruction *, 16> SteadyClones;
  SmallVector<PHINode *, 4> AggregatePHIs;
  for (Instruction *OrigI : OrigLS.stage0Insts()) {
    Instruction *I = SteadyLS.cloneInst(OrigI);
    SteadyClones.push_back(I);
    // Void-typed instructions produce no value to merge; each path runs its
    // own clone.
    if (I->getType()->isVoidTy())
      continue;
    auto PreheaderIt = PreheaderVMap.find(I);
    auto BottomIt = BottomVMap.find(I);
    // Both cloners add every stage-0 entry, so every non-void inst is in both.
    assert(
        PreheaderIt != PreheaderVMap.end() && BottomIt != BottomVMap.end() &&
        "Stage-0 instruction must be in both the preheader and bottom VMaps");
    PHINode *PHI = createMergePHI(
        I->getType(), I->getName() + ".phi", InsertPt->getIterator(),
        PreheaderIt->second, Preheader, BottomIt->second, SteadyLS.getBottom());

    // The inner-loop and intra-top uses now read the merge PHI; the preheader /
    // bottom clones keep using their own mapped values.
    I->replaceAllUsesWith(PHI);
    SteadyLS.retargetClone(OrigI, PHI);
    if (PHI->getType()->isAggregateType())
      AggregatePHIs.push_back(PHI);
  }

  // Erase the now-dead steady stage-0 clones. The merge PHIs took over the
  // uses of the non-void clones, and the void ones run on the preheader and
  // bottom paths instead, so a clone that is still used is only kept as a
  // safeguard.
  eraseClones(SteadyClones, CloneErasePolicy::KeepIfUsed);

  // getUnderlyingObject looks through an extractvalue only when the aggregate
  // is the producing intrinsic call, not a PHI of such calls. Give each field
  // read from an aggregate merge PHI its own merge PHI of per-path extracts,
  // so a pointer field stays traceable to its base. The aggregate PHI stays:
  // the clone map resolves the stage-0 slot to it.
  for (PHINode *PHI : AggregatePHIs) {
    for (User *U : make_early_inc_range(PHI->users())) {
      auto *EV = dyn_cast<ExtractValueInst>(U);
      if (!EV)
        continue;
      auto ExtractOnEdge = [&](BasicBlock *Pred, StringRef Suffix) -> Value * {
        return ExtractValueInst::Create(
            PHI->getIncomingValueForBlock(Pred), EV->getIndices(),
            EV->getName() + Suffix, Pred->getTerminator()->getIterator());
      };
      Value *TopField = ExtractOnEdge(Preheader, ".top");
      Value *BottomField = ExtractOnEdge(SteadyLS.getBottom(), ".bottom");
      PHINode *FieldPHI =
          createMergePHI(EV->getType(), EV->getName() + ".phi",
                         PHI->getParent()->getFirstNonPHIIt(), TopField,
                         Preheader, BottomField, SteadyLS.getBottom());
      EV->replaceAllUsesWith(FieldPHI);
      EV->eraseFromParent();
    }
  }
}

void AIEOuterLoopPipeliner::peelLastIteration(
    const OrigLoopStructure &OrigLS, const CloneLoopStructure &SteadyLS) {
  // Build the empty last-iteration LS as a structural clone of OrigLS; it owns
  // its orig->lastiter clone map.
  CloneLoopStructure LastIterLS(OrigLS);
  RemapTable &LastIterMap = LastIterLS.cloneMap();

  // Seed the live-ins: stage-0 slots and loop-carried PHIs enter the last
  // iteration as the values SteadyLS prefetched / carried on its back edge.
  seedLastIterInputs(LastIterMap, OrigLS, SteadyLS);

  // Fill the top (hardware-loop setup + stage-1) before the inner loop, so its
  // PHIs referencing stage-1 results resolve.
  cloneHardwareLoopSetupInto(LastIterLS, OrigLS);
  cloneAndRemapInsts(OrigLS.stage1Insts(), *LastIterLS.getTop(),
                     LastIterLS.getTop()->end(), LastIterMap, ".lastiter");
  cloneInnerLoopIntoLastIter(OrigLS, LastIterLS);
  populateLastIterBottom(OrigLS, LastIterLS);
  wireLastIterIntoCFG(OrigLS, SteadyLS, LastIterLS);

  LLVM_DEBUG(dbgs() << "    Created last-iteration: "
                    << LastIterLS.getTop()->getName() << " -> "
                    << LastIterLS.getBottom()->getName() << "\n");
}

void AIEOuterLoopPipeliner::seedLastIterInputs(
    RemapTable &Map, const OrigLoopStructure &OrigLS,
    const CloneLoopStructure &SteadyLS) const {
  // Each stage-0 slot enters as its steady prefetch value.
  for (Instruction *I : OrigLS.stage0Insts())
    if (!I->getType()->isVoidTy())
      Map[I] = SteadyLS.lastIterInputFor(I);

  // Each loop-carried header PHI enters as its steady next-iteration value.
  // The JNZD conversion erases the steady IV when it and its counter only feed
  // each other (eraseOldCounterCycle), leaving a null clone; nothing in the
  // last iteration reads that IV.
  for (PHINode &PHI : OrigLS.getTop()->phis())
    if (SteadyLS.cloneOf(&PHI))
      Map[&PHI] = SteadyLS.lastIterInputFor(&PHI);
}

void AIEOuterLoopPipeliner::cloneHardwareLoopSetupInto(
    CloneLoopStructure &LastIterLS, const LoopStructure &Src) const {
  SmallVector<Instruction *, 4> SetupInsts;
  for (Instruction &I : *Src.getTop()) {
    if (I.isTerminator())
      break;
    if (AIEIRUtils::isHardwareLoopSetup(&I))
      SetupInsts.push_back(&I);
  }
  BasicBlock *Dest = LastIterLS.getTop();
  cloneAndRemapInsts(SetupInsts, *Dest, Dest->end(), LastIterLS.cloneMap(),
                     /*Suffix=*/"");
}

void AIEOuterLoopPipeliner::cloneInnerLoopIntoLastIter(
    const OrigLoopStructure &OrigLS, CloneLoopStructure &LastIterLS) const {
  RemapTable &LastIterMap = LastIterLS.cloneMap();
  // Clone every inner-loop body into its skeleton clone first, so all
  // cross-block references exist before any remap runs.
  SmallVector<Instruction *, 32> Clones;
  for (BasicBlock *Orig : OrigLS.getInnerBlocks()) {
    auto *Clone = cast<BasicBlock>(LastIterMap[Orig]);
    for (Instruction &Inst : *Orig)
      Clones.push_back(
          cloneInstInto(Inst, *Clone, Clone->end(), LastIterMap, ".lastiter"));
  }
  remapClones(Clones, LastIterMap);

  BranchInst::Create(LastIterLS.getInnerHeader(), LastIterLS.getTop());
}

void AIEOuterLoopPipeliner::populateLastIterBottom(
    const OrigLoopStructure &OrigLS, CloneLoopStructure &LastIterLS) const {
  // Clone the pristine original latch. Accumulated values are read after the
  // loop and must be cloned.
  const LatchConditionInfo &Bound = OrigLS.latchCondition();

  // The outer back-edge control (counter add or loop.decrement.reg, plus the
  // exit icmp) is dead in the non-looping last iteration; correct behavior is
  // to always elide it. (For a JNZD hardware loop the steady counter/limit are
  // also already erased, so it MUST be elided.)

  BasicBlock *OrigBottom = OrigLS.getBottom();
  const auto IsInLoop = [&OrigLS](const Instruction *I) {
    return OrigLS.topRegion().contains(I) ||
           OrigLS.bottomRegion().contains(I) ||
           is_contained(OrigLS.getInnerBlocks(), I->getParent());
  };

  const auto OutlivesPeel = [&](const Instruction *U) {
    return !IsInLoop(U) || U->getParent() == OrigBottom;
  };

  SmallVector<Instruction *, 16> OrigBottomInsts;
  for (Instruction &I : *OrigBottom) {
    if (I.isTerminator())
      break;
    if (isa<LoadInst>(&I) && none_of(I.users(), [&](const User *U) {
          const auto *UI = dyn_cast<Instruction>(U);
          return UI && OutlivesPeel(UI);
        }))
      continue;
    if (Bound.isLatchControl(&I))
      continue;
    OrigBottomInsts.push_back(&I);
  }
  BasicBlock *LastIterBottom = LastIterLS.getBottom();
  cloneAndRemapInsts(OrigBottomInsts, *LastIterBottom, LastIterBottom->end(),
                     LastIterLS.cloneMap(), ".lastiter");
}

void AIEOuterLoopPipeliner::wireLastIterIntoCFG(
    const OrigLoopStructure &OrigLS, const CloneLoopStructure &SteadyLS,
    const CloneLoopStructure &LastIterLS) const {
  BasicBlock *OrigExit = OrigLS.getExitBlock();
  BasicBlock *LastIterBottom = LastIterLS.getBottom();
  BranchInst::Create(OrigExit, LastIterBottom);

  remapExitForReplacement(OrigLS, LastIterLS);

  SteadyLS.getLatchBranch()->replaceSuccessorWith(OrigExit,
                                                  LastIterLS.getTop());
}

void AIEOuterLoopPipeliner::remapExitForReplacement(
    const OrigLoopStructure &OrigLS,
    const CloneLoopStructure &ReplacementLS) const {
  BasicBlock *OrigExit = OrigLS.getExitBlock();
  reroutePhiIncomings(OrigExit, OrigLS.getBottom(), ReplacementLS.getBottom(),
                      PhiEdge::Repoint,
                      [&](Value *V) { return ReplacementLS.cloneOf(V); });
}

bool BlockRegion::isSingleEntrySingleExit() const {
  for (BasicBlock *BB : Blocks) {
    if (BB != Blocks.front())
      for (BasicBlock *Pred : predecessors(BB))
        if (!contains(Pred))
          return false;
    if (BB != Blocks.back())
      for (BasicBlock *Succ : successors(BB))
        if (!contains(Succ))
          return false;
  }
  return true;
}

void BlockRegion::assign(ArrayRef<BasicBlock *> BBs) {
  Blocks.assign(BBs.begin(), BBs.end());
  assert(isSingleEntrySingleExit() && "BlockRegion must be single-entry "
                                      "single-exit");
}

void BlockRegion::forEachInstruction(
    function_ref<void(Instruction *)> Visit) const {
  for (BasicBlock *BB : Blocks)
    for (Instruction &I : *BB)
      Visit(&I);
}

std::unique_ptr<OrigLoopStructure> OrigLoopStructure::tryBuildFrom(Loop *L) {
  // Private constructor: a validated LS is only reachable through here.
  auto LS = std::unique_ptr<OrigLoopStructure>(new OrigLoopStructure(L));
  if (!LS->analyzeLoopStructure())
    return nullptr;
  return LS;
}

bool OrigLoopStructure::isRegionInternalPhi(const PHINode *PHI) const {
  for (const BasicBlock *IB : PHI->blocks())
    if (!TopRegion.contains(IB))
      return false;
  return true;
}

bool OrigLoopStructure::isPipelineableValue(const Instruction *I,
                                            bool IncludeBottom) const {
  if (isInTop(I)) {
    if (const auto *PHI = dyn_cast<PHINode>(I))
      return isRegionInternalPhi(PHI);
    return true;
  }
  if (IncludeBottom && isInBottom(I) && !I->isTerminator() && !isa<PHINode>(I))
    return true;
  return false;
}

bool OrigLoopStructure::isPipelineCandidate(const Instruction *I,
                                            bool IncludeBottom) const {
  if (I->isTerminator() || AIEIRUtils::isHardwareLoopSetup(I))
    return false;
  return isPipelineableValue(I, IncludeBottom);
}

BasicBlock *LoopStructure::getInnerLatch() const {
  for (BasicBlock *Pred : predecessors(getInnerHeader()))
    if (is_contained(InnerLoopBlocks, Pred))
      return Pred;
  return nullptr;
}

SmallVector<BasicBlock *, 8> LoopStructure::blocksInProgramOrder() const {
  SmallVector<BasicBlock *, 8> Blocks;
  Blocks.push_back(getTop());
  Blocks.append(getInnerBlocks().begin(), getInnerBlocks().end());
  // OuterLatch == InnerExit (validated in analyzeLoopStructure), so it is not
  // in InnerBlocks; append it once.
  Blocks.push_back(getBottom());
  return Blocks;
}

BasicBlock *LoopStructure::getExitBlock() const {
  BranchInst *LatchBr = getLatchBranch();
  assert(LatchBr->isConditional() && "Bottom block must be conditional");
  for (BasicBlock *Succ : LatchBr->successors())
    if (Succ != getTop())
      return Succ;
  llvm_unreachable("Bottom block must have an exit successor");
}

void CloneLoopStructure::recordExistingPreheader(BasicBlock *BB) {
  assert(llvm::all_of(
             getTop()->phis(),
             [&](PHINode &PHI) { return PHI.getBasicBlockIndex(BB) >= 0; }) &&
         "header PHIs must already reference the recorded preheader");
  OuterPreheader = BB;
}

void CloneLoopStructure::installPreheader(BasicBlock *NewPreheader) {
  BasicBlock *OldPreheader = getPreheader();
  reroutePhiIncomings(getTop(), OldPreheader, NewPreheader, PhiEdge::Repoint);
  OuterPreheader = NewPreheader;
}

// The `add Counter, C` (with constant C) that defines Counter, or nullptr.
static BinaryOperator *getConstantStepAdd(Value *Counter) {
  auto *Add = dyn_cast<BinaryOperator>(Counter);
  const bool IsConstantStepAdd = Add && Add->getOpcode() == Instruction::Add &&
                                 isa<ConstantInt>(Add->getOperand(1));
  return IsConstantStepAdd ? Add : nullptr;
}

// The induction step the predicate implies for a unit-stride loop, or nullopt
// for EQ/NE (ambiguous without a visible constant step).
static std::optional<int64_t> stepFromPredicate(ICmpInst::Predicate Pred) {
  if (Pred == ICmpInst::ICMP_SLT || Pred == ICmpInst::ICMP_ULT)
    return 1;
  if (Pred == ICmpInst::ICMP_SGT || Pred == ICmpInst::ICMP_UGT)
    return -1;
  return std::nullopt;
}

// The counting PHI in Header that feeds Add, or nullptr.
static PHINode *findCountingPhi(BinaryOperator *Add, const BasicBlock *Header) {
  for (Value *Op : Add->operands()) {
    auto *PHI = dyn_cast<PHINode>(Op);
    if (PHI && PHI->getParent() == Header)
      return PHI;
  }
  return nullptr;
}

bool OrigLoopStructure::canAdjustLoopBound() {
  auto *BI = dyn_cast<BranchInst>(getBottom()->getTerminator());
  if (!BI || !BI->isConditional())
    return false;
  auto *Cmp = dyn_cast<ICmpInst>(BI->getCondition());
  if (!Cmp)
    return false;

  if (HardwareLoopInput)
    OuterLoopCondition = LatchConditionInfo::tryCreateFromHardwareLoop(
        getOuterLoop(), Cmp, getTop());
  if (!OuterLoopCondition)
    OuterLoopCondition = LatchConditionInfo::tryCreateFromSoftwareLoop(
        getOuterLoop(), Cmp, getTop());
  LLVM_DEBUG(if (OuterLoopCondition) dbgs()
             << "    Latch: "
             << (OuterLoopCondition->isHardwareLoop() ? "hardware" : "software")
             << " loop\n");
  return OuterLoopCondition.has_value();
}

std::optional<LatchConditionInfo>
LatchConditionInfo::tryCreateFromHardwareLoop(const Loop *L, ICmpInst *Cmp,
                                              const BasicBlock *Header) {
  const BasicBlock *Preheader = L->getLoopPreheader();
  const BasicBlock *Latch = L->getLoopLatch();
  if (!Preheader || !Latch)
    return std::nullopt;

  auto *Zero = dyn_cast<ConstantInt>(Cmp->getOperand(1));
  if (Cmp->getPredicate() != ICmpInst::ICMP_NE || !Zero || !Zero->isZero())
    return std::nullopt;

  auto *DecInRegInst = dyn_cast<IntrinsicInst>(Cmp->getOperand(0));
  if (!DecInRegInst ||
      DecInRegInst->getIntrinsicID() != Intrinsic::loop_decrement_reg)
    return std::nullopt;
  assert(cast<ConstantInt>(DecInRegInst->getArgOperand(1))->isOne() &&
         "AIE JNZD decrements by one");

  auto *CtrPhiInst = dyn_cast<PHINode>(DecInRegInst->getArgOperand(0));
  if (!CtrPhiInst)
    return std::nullopt;
  assert(CtrPhiInst->getParent() == Header &&
         "HardwareLoops places the counter PHI in the header");
  assert(CtrPhiInst->getNumIncomingValues() == 2 &&
         "Header with a preheader and one latch has two predecessors");

  // The only users allowed are the counter PHI and Cmp for the decrement, and
  // the latch branch for Cmp. Peeling shifts the count by one and drops both
  // from the last iteration, so any other user would read a wrong count or
  // dangle. Rare in practice: HardwareLoops emits a decrement and test with no
  // other users.
  // TODO: Rewrite other users to the shifted count instead of rejecting.
  if (!DecInRegInst->hasNUses(2) || !Cmp->hasOneUse())
    return std::nullopt;

  if (CtrPhiInst->getIncomingValueForBlock(Latch) != DecInRegInst)
    return std::nullopt;

  auto *LoopStart =
      dyn_cast<IntrinsicInst>(CtrPhiInst->getIncomingValueForBlock(Preheader));
  if (!LoopStart ||
      LoopStart->getIntrinsicID() != Intrinsic::start_loop_iterations)
    return std::nullopt;

  LatchConditionInfo Info;
  Info.Cmp = Cmp;
  Info.LoopStart = LoopStart;
  Info.LoopDecInReg = DecInRegInst;
  Info.JNZDCounterPhiNode = CtrPhiInst;
  return Info;
}

std::optional<LatchConditionInfo>
LatchConditionInfo::tryCreateFromSoftwareLoop(const Loop *L, ICmpInst *Cmp,
                                              const BasicBlock *Header) {
  // Split Cmp's operands into its loop-invariant limit (with operand index)
  // and the remaining counter operand.
  Value *Limit = nullptr;
  unsigned LimitIdx = 0;
  Value *Counter = nullptr;
  for (unsigned I = 0; I < 2; ++I) {
    Value *Op = Cmp->getOperand(I);
    if (L->isLoopInvariant(Op)) {
      Limit = Op;
      LimitIdx = I;
      Counter = Cmp->getOperand(1 - I);
      break;
    }
  }
  if (!Limit)
    return std::nullopt;

  // The step comes from the counting add's constant; a zero/absent constant
  // falls back to the predicate's unit stride.
  BinaryOperator *CounterAdd = getConstantStepAdd(Counter);
  int64_t Step =
      CounterAdd ? cast<ConstantInt>(CounterAdd->getOperand(1))->getSExtValue()
                 : 0;
  if (Step == 0) {
    std::optional<int64_t> PredStep = stepFromPredicate(Cmp->getPredicate());
    if (!PredStep) {
      LLVM_DEBUG(dbgs() << "    Cannot adjust loop bound: EQ/NE with no "
                           "visible constant step\n");
      return std::nullopt;
    }
    Step = *PredStep;
  }

  // A plain-PHI counter has no add to identify IV from, so its step is
  // unverifiable and JNZD conversion is impossible; reject it.
  if (!CounterAdd) {
    LLVM_DEBUG(dbgs() << "    Cannot adjust loop bound: counter is not an add "
                         "instruction\n");
    return std::nullopt;
  }

  PHINode *IV = findCountingPhi(CounterAdd, Header);
  if (!IV) {
    LLVM_DEBUG(dbgs() << "    Cannot adjust loop bound: counting PHI not "
                         "found in top block\n");
    return std::nullopt;
  }

  LatchConditionInfo Info;
  Info.Cmp = Cmp;
  Info.Limit = Limit;
  Info.LimitIdx = LimitIdx;
  Info.Step = Step;
  Info.Counter = CounterAdd;
  Info.IV = IV;
  return Info;
}

// Peel one iteration by running the steady loop N-1 times. A counting latch
// gets NewLimit = Limit - Step, which covers increment (Step > 0) and
// decrement (Step < 0) loops of any constant step magnitude. A hardware loop
// has no limit, so its start.loop.iterations trip count becomes N - 1.
void CloneLoopStructure::adjustLoopBound() const {
  const LatchConditionInfo &B = latchCondition();
  if (B.isHardwareLoop()) {
    IRBuilder<> Builder(B.LoopStart);
    Value *TripCount = B.LoopStart->getArgOperand(0);
    Value *NewTripCount = Builder.CreateSub(
        TripCount, ConstantInt::get(TripCount->getType(), 1), "outer.trip.adj");
    B.LoopStart->setArgOperand(0, NewTripCount);
    LLVM_DEBUG(dbgs() << "    Adjusted hardware-loop trip count: N -> N-1\n");
    return;
  }
  IRBuilder<> Builder(getPreheader()->getTerminator());
  Value *NewLimit = Builder.CreateSub(
      B.Limit, ConstantInt::getSigned(B.Limit->getType(), B.Step),
      "outer.trip.adj");
  B.Cmp->setOperand(B.LimitIdx, NewLimit);
  LLVM_DEBUG(dbgs() << "    Adjusted loop bound: N -> N-1 (step=" << B.Step
                    << ")\n");
}

// Copy Source's hint entries dropping the consumed enable hint, append the
// pipeliner success marker and either the speculative or the peel-mode marker,
// and self-reference operand 0 as a loop ID requires.
static MDNode *rebuildPipelinedLoopID(
    LLVMContext &Ctx, MDNode *Source, bool IsSpeculative = false,
    AIELoopUtils::OLPPeelMode Mode = AIELoopUtils::OLPPeelMode::PeelLast) {
  const std::string EnableHintKey =
      (AIE::LoopOptionOverrides::Prefix + EnableOuterLoopPipelining.ArgStr)
          .str();

  SmallVector<Metadata *, 8> MDs;
  for (unsigned I = 1, E = Source->getNumOperands(); I < E; ++I) {
    MDNode *Entry = cast<MDNode>(Source->getOperand(I));
    auto Key = AIELoopUtils::getMetadataKey(*Entry);
    // Drop the consumed enable hint.
    if (Key && *Key == EnableHintKey)
      continue;
    MDs.push_back(Entry);
  }

  // Append the success marker: !{!"<OuterLoopPipelinedKey>", i64 1}
  MDNode *SuccessEntry = MDNode::get(
      Ctx,
      {MDString::get(Ctx, AIELoopUtils::OuterLoopPipelinedKey),
       ConstantAsMetadata::get(ConstantInt::get(Type::getInt64Ty(Ctx), 1))});
  MDs.push_back(SuccessEntry);

  if (IsSpeculative) {
    MDNode *SpeculativeEntry = MDNode::get(
        Ctx,
        {MDString::get(Ctx, AIELoopUtils::OuterLoopSpeculativeKey),
         ConstantAsMetadata::get(ConstantInt::get(Type::getInt64Ty(Ctx), 1))});
    MDs.push_back(SpeculativeEntry);
  }

  // Append the peel-mode marker: !{!"<PeelModeKey>", !"first"} or !"last".
  // A speculative loop peels no iteration, so it gets none.
  if (!IsSpeculative) {
    MDNode *ModeEntry = MDNode::get(
        Ctx, {MDString::get(Ctx, AIELoopUtils::OuterLoopPeelModeKey),
              MDString::get(Ctx, AIELoopUtils::peelModeString(Mode))});
    MDs.push_back(ModeEntry);
  }

  // Loop IDs require operand 0 to refer to the node itself; reserve that slot
  // before uniquing so replaceOperandWith does not clobber the first hint
  // entry.
  MDs.insert(MDs.begin(), nullptr);
  MDNode *FinalLoopID = MDNode::getDistinct(Ctx, MDs);
  FinalLoopID->replaceOperandWith(0, FinalLoopID);
  return FinalLoopID;
}

void CloneLoopStructure::updateLoopMetadata(
    AIELoopUtils::OLPPeelMode Mode) const {
  MDNode *LoopID = getOuterLoopID();
  if (!LoopID)
    return;
  LLVMContext &Ctx = getTop()->getContext();

  // Decrement itercount.range (N -> N-1) to reflect the peeled iteration.
  MDNode *AdjustedID = updateIterCounts(
      Ctx, LoopID, /*FixMin=*/[](int64_t V) { return V - 1; },
      /*FixMax=*/[](int64_t V) { return V - 1; });
  MDNode *Source = AdjustedID ? AdjustedID : LoopID;

  // Drop the consumed enable hint and append the success marker.
  MDNode *FinalLoopID = rebuildPipelinedLoopID(Ctx, Source,
                                               /*IsSpeculative=*/false, Mode);

  // Write onto the latch terminator (what Loop::setLoopID does internally) so
  // this works on a clone with no LoopInfo Loop.
  getBottom()->getTerminator()->setMetadata(LLVMContext::MD_loop, FinalLoopID);
}

void CloneLoopStructure::markSpeculativePipelining() const {
  MDNode *LoopID = getOuterLoopID();
  if (!LoopID)
    return;

  LLVMContext &Ctx = getTop()->getContext();
  MDNode *FinalLoopID = rebuildPipelinedLoopID(Ctx, LoopID,
                                               /*IsSpeculative=*/true);
  getBottom()->getTerminator()->setMetadata(LLVMContext::MD_loop, FinalLoopID);
}

// An intrinsic other than a safe 2D/3D pointer increment, whose unknown side
// effects forbid moving it out of the bottom block.
static bool isUnsafeIntrinsicToLift(const AIEOLPTargetConfig &Config,
                                    const Instruction *I) {
  const auto *II = dyn_cast<IntrinsicInst>(I);
  return II && !Config.isSafePointerIncrementIntrinsic(II->getIntrinsicID());
}

// True if a chain instruction is used by a bottom instruction outside the
// chain (a store, the exit icmp, ...), which pins the chain to the bottom.
static bool hasExternalBottomUser(const LoopStructure &OrigLS,
                                  const SmallPtrSetImpl<Instruction *> &Chain) {
  for (Instruction *I : Chain)
    for (User *U : I->users()) {
      auto *UI = dyn_cast<Instruction>(U);
      if (UI && OrigLS.isInBottom(UI) && !Chain.contains(UI))
        return true;
    }
  return false;
}

std::optional<SmallPtrSet<Instruction *, 16>>
AIEOuterLoopPipeliner::collectLiftableBottomChain(
    const OrigLoopStructure &OrigLS, PHINode &PHI) const {
  Value *LatchVal = PHI.getIncomingValueForBlock(OrigLS.getBottom());
  auto *LatchInst = dyn_cast<Instruction>(LatchVal);
  const bool BottomDefinedBackEdge = LatchInst && OrigLS.isInBottom(LatchInst);
  if (!BottomDefinedBackEdge)
    return std::nullopt;

  // Collect the bottom operands feeding the back-edge value; bail if the
  // chain reaches an inner-loop value or an unsafe intrinsic.
  SmallPtrSet<Instruction *, 16> Chain;
  SmallVector<Instruction *, 16> Worklist;
  Chain.insert(LatchInst);
  Worklist.push_back(LatchInst);
  while (!Worklist.empty()) {
    Instruction *I = Worklist.pop_back_val();
    if (isUnsafeIntrinsicToLift(*TargetConfig, I))
      return std::nullopt;

    for (Value *Op : I->operands()) {
      auto *OpI = dyn_cast<Instruction>(Op);
      if (!OpI)
        continue;
      // A value computed in the inner loop cannot be lifted above it.
      const bool DependsOnInnerLoopValue =
          OrigLS.getInnerLoop()->contains(OpI->getParent());
      if (DependsOnInnerLoopValue)
        return std::nullopt;
      const bool ExtendsChain = OrigLS.isInBottom(OpI);
      if (!ExtendsChain)
        continue;
      const bool NewlyReached = Chain.insert(OpI).second;
      if (NewlyReached)
        Worklist.push_back(OpI);
    }
  }

  if (hasExternalBottomUser(OrigLS, Chain))
    return std::nullopt;

  LLVM_DEBUG(dbgs() << "    PHI " << PHI.getName() << ": lifting chain of "
                    << Chain.size() << " instructions\n");
  return Chain;
}

bool AIEOuterLoopPipeliner::liftBottomPointerUpdatesToTop(
    const OrigLoopStructure &OrigLS) {
  // Union the liftable chains of every PHI (each lifts independently).
  SmallPtrSet<Instruction *, 32> AllLiftable;
  for (PHINode &PHI : OrigLS.getTop()->phis())
    if (auto Chain = collectLiftableBottomChain(OrigLS, PHI))
      AllLiftable.insert(Chain->begin(), Chain->end());

  if (AllLiftable.empty())
    return false;

  // Move the liftable instructions to the top-block end in program order.
  Instruction *InsertPt = OrigLS.getTop()->getTerminator();
  SmallVector<Instruction *, 32> ToLift;
  for (Instruction &I : *OrigLS.getBottom())
    if (AllLiftable.count(&I))
      ToLift.push_back(&I);
  for (Instruction *I : ToLift)
    I->moveBefore(InsertPt->getIterator());

  LLVM_DEBUG(dbgs() << "    Lifted " << ToLift.size()
                    << " instructions from bottom block to top block\n");
  return true;
}

static SmallVector<Instruction *, 16>
collectStage1Inputs(const OrigLoopStructure &OrigLS);

// Peel-first mode: displace bottom-block stage-1 (stores + inner-result users)
// into the steady top, placing them ahead of the next iteration's loads. Peel
// the first iteration as prologue and add a single-block epilogue for the last
// steady iteration's deferred stores.
// Whether peel-first can handle the latch of OrigLS. Checked before the bottom
// block is partitioned.
static bool isPeelFirstLatchSupported(const OrigLoopStructure &OrigLS) {
  // A JNZD hardware-loop input keeps its trip count in start.loop.iterations,
  // which peeling lowers by one. Any other reader of the counter would see the
  // lowered count.
  const LatchConditionInfo &Bound = OrigLS.latchCondition();
  if (Bound.isHardwareLoop() && !Bound.JNZDCounterPhiNode->hasOneUse()) {
    LLVM_DEBUG(dbgs() << "    Peel-first: the hardware-loop counter has other "
                         "users; skipping\n");
    return false;
  }
  return true;
}

// Whether peel-first applies to OrigLS, given the partitioning of its bottom
// block by collectFirstIterStages.
static bool isPeelFirstLegal(const OrigLoopStructure &OrigLS) {
  if (OrigLS.stage1Insts().empty()) {
    LLVM_DEBUG(dbgs() << "    Peel-first: no stage-1 instructions found; "
                         "skipping\n");
    return false;
  }

  // Stage-1 of each iteration now runs after that iteration's stage-0.
  // Without alias information, that is only safe when one of them neither
  // accesses memory nor has other side effects.
  // The latch control is exempt: a hardware-loop decrement is modeled as
  // touching memory but only counts the loop.
  const LatchConditionInfo &Bound = OrigLS.latchCondition();
  const auto IsOrderSensitive = [&Bound](const Instruction *I) {
    return !Bound.isLatchControl(I) && accessesMemoryOrHasSideEffects(*I);
  };
  if (any_of(OrigLS.stage1Insts(), IsOrderSensitive) &&
      any_of(OrigLS.stage0Insts(), IsOrderSensitive)) {
    LLVM_DEBUG(dbgs() << "    Peel-first: stage-0 accesses memory or has "
                         "side effects; skipping\n");
    return false;
  }
  return true;
}

bool AIEOuterLoopPipeliner::performPeelFirst(OrigLoopStructure &OrigLS,
                                             const OLPOpts &Opts) {
  if (!isPeelFirstLatchSupported(OrigLS))
    return false;
  OrigLS.collectFirstIterStages();
  if (!isPeelFirstLegal(OrigLS))
    return false;

  const LatchConditionInfo &Bound = OrigLS.latchCondition();

  // Report the explicitly set options that only apply to peel-last mode.
  LLVM_DEBUG({
    const AIE::LoopOptionOverrides Overrides(
        OrigLS.getOuterLoop()->getLoopID());
    for (const cl::opt<bool> *Opt :
         {&SplitStages, &SpeculativeLastIteration, &LeanStage0Mode})
      if (Overrides.hasOverride(*Opt))
        dbgs() << "    Peel-first: ignoring -" << Opt->ArgStr
               << ", which only applies to peel-last mode\n";
  });

  // Clone the LS into a steady-state copy and swap it into the original's
  // CFG slot; transform steps run on the clone, leaving OrigLS pristine.
  CloneLoopStructure SteadyLS(OrigLS, "steady", CloneRole::PeelFirstSteady);
  swapInClonedLS(OrigLS, SteadyLS);
  SteadyLS.remapBoundThroughCloneMap();

  // Create the first-iteration prologue (full top + inner + stage-0-only
  // bottom) and wire it before the steady loop.
  CloneLoopStructure FirstIterLS(OrigLS, "firstiter",
                                 CloneRole::FirstIteration);
  peelFirstIteration(OrigLS, SteadyLS, FirstIterLS);

  // The steady top and the epilogue read the same stage-1 inputs.
  const SmallVector<Instruction *, 16> Stage1Inputs =
      collectStage1Inputs(OrigLS);

  // Clone stage-1 instructions into the beginning of the steady top,
  // creating merge PHIs for their inputs and erasing stage-1 from the
  // steady bottom.
  cloneStage1IntoTop(OrigLS, SteadyLS, FirstIterLS, Stage1Inputs);

  // Create the single-block epilogue after the steady exit for the last
  // steady iteration's deferred stage-1 instructions.
  createStage1Epilogue(OrigLS, SteadyLS, Stage1Inputs);

  // The first iteration falls through into the steady loop, so its latch
  // control is dead unless stage-1 reads it. A hardware-loop decrement is not
  // trivially dead, so erase it explicitly; the steady counter does not read
  // it.
  RecursivelyDeleteTriviallyDeadInstructions(FirstIterLS.cloneOf(Bound.Cmp));
  if (Bound.isHardwareLoop())
    if (auto *Dec = dyn_cast_or_null<Instruction>(
            FirstIterLS.cloneOf(Bound.LoopDecInReg));
        Dec && Dec->use_empty())
      Dec->eraseFromParent();

  // The steady IV starts at the first iteration's next value, so a counting
  // latch already runs N-1 times. A hardware-loop counter starts from
  // start.loop.iterations, whose trip count is lowered to N-1 instead.
  const bool IsInputHardwareLoop = SteadyLS.latchCondition().isHardwareLoop();
  if (IsInputHardwareLoop)
    SteadyLS.adjustLoopBound();
  SteadyLS.updateLoopMetadata(AIELoopUtils::OLPPeelMode::PeelFirst);

  // Determine whether to use hardware loop based on pointer pressure. A loop
  // that arrives as a hardware loop stays one.
  const unsigned NumPointerPHIs = OrigLS.countBasePointerPHIs();
  const bool OuterIsHardwareLoop = Opts.shouldUseHardwareLoop(NumPointerPHIs) &&
                                   SteadyLS.latchCondition().isDowncounting();
  LLVM_DEBUG(
      dbgs() << "    Pointer PHIs: " << NumPointerPHIs
             << ", threshold: " << OuterLoopPointerThreshold << ", using "
             << (IsInputHardwareLoop || OuterIsHardwareLoop ? "hw" : "soft")
             << " loop" << (IsInputHardwareLoop ? " (input)" : "") << "\n");

  if (OuterIsHardwareLoop)
    convertOuterLoopToHardwareLoop(SteadyLS);

  OrigLS.removeFromCFG();
  return true;
}

bool AIEOuterLoopPipeliner::performTransformation(OrigLoopStructure &OrigLS,
                                                  const OLPOpts &Opts) {
  /// Restore LCSSA if this property was invalidated.
  formLCSSARecursively(*OrigLS.getOuterLoop(), *DT, LI, SE);

  if (Opts.Mode == PipeliningMode::PeelFirst) {
    if (performPeelFirst(OrigLS, Opts))
      return true;
    // Peel-first declined the loop; prefetching the next iteration's loads
    // may still pay off.
    LLVM_DEBUG(dbgs() << "    Peel-first does not apply; falling back to "
                         "peel-last\n");
    OrigLS.clearStages();
  }

  liftBottomPointerUpdatesToTop(OrigLS);

  const auto IsSplitPoint = [&Opts](const Instruction *I) {
    return Opts.SplitStagesEnabled && isStage1SplitPoint(I);
  };

  if (Opts.UseLeanStage0)
    OrigLS.collectLeanStage0(*TargetConfig);
  else
    OrigLS.collectStages(IsSplitPoint);

  // Extend stage-0 with pointer updates (GEPs and add.2d/add.3d) that feed an
  // outer PHI backedge from a stage-0 base, and with inner-loop start steps
  // whose base is a stage-0 pointer or an outer pointer PHI.
  OrigLS.collectDerivedPointerUpdates(*TargetConfig);

  if (OrigLS.stage0Insts().empty()) {
    LLVM_DEBUG(dbgs() << "    Could not extract Stage 0\n");
    return false;
  }

  // Lean stage-0 speculates regardless of side effects in that stage.
  // Non-lean speculation requires a side-effect-free stage-0 chain.
  const bool Stage0IsSideEffectFree = !hasSideEffects(OrigLS.stage0Insts());
  const bool UseSpeculativeLastIteration =
      Opts.EnableSpeculativeLastIteration &&
      (Opts.UseLeanStage0 || Stage0IsSideEffectFree);

  // Clone the LS into a steady-state copy and swap it into the original's CFG
  // slot; transform steps below run on the clone, leaving OrigLS pristine.
  CloneLoopStructure SteadyLS(OrigLS, "steady");
  swapInClonedLS(OrigLS, SteadyLS);
  SteadyLS.remapBoundThroughCloneMap();

  // Clone the stage-0 chain above the steady header (entry pointer values);
  // this also adopts that block as the steady preheader.
  RemapTable PreheaderVMap;
  cloneStage0IntoPreheader(OrigLS, SteadyLS, PreheaderVMap);

  // Prefetch the stage-0 chain in the bottom block (next-iteration pointer
  // values).
  RemapTable BottomVMap;
  cloneStage0IntoBottom(OrigLS, SteadyLS, BottomVMap);

  // Merge the preheader and bottom copies into the steady header via PHIs.
  createPipelinedPHIs(OrigLS, SteadyLS, PreheaderVMap, BottomVMap);

  // Determine whether to use hardware loop based on pointer pressure.
  // A loop that arrives as a hardware loop stays one: it no longer has the
  // induction variable a soft latch would be rebuilt from.
  const bool IsInputHardwareLoop = SteadyLS.latchCondition().isHardwareLoop();
  const unsigned NumPointerPHIs = OrigLS.countBasePointerPHIs();
  const bool OuterIsHardwareLoopCandidate =
      Opts.shouldUseHardwareLoop(NumPointerPHIs) &&
      SteadyLS.latchCondition().isDowncounting();
  LLVM_DEBUG(
      dbgs() << "    Pointer PHIs: " << NumPointerPHIs
             << ", threshold: " << OuterLoopPointerThreshold << ", using "
             << (IsInputHardwareLoop || OuterIsHardwareLoopCandidate ? "hw"
                                                                     : "soft")
             << " loop" << (IsInputHardwareLoop ? " (input)" : "") << "\n");

  // Preparation: set up the latch condition for JNZD and/or peeling.
  // - Non-speculative: adjust the loop bound from N to N-1 (peel one iteration)
  // - Speculative: remap exit live-outs to SteadyLS before JNZD erases the IV
  if (!UseSpeculativeLastIteration)
    SteadyLS.adjustLoopBound();
  else
    remapExitForReplacement(OrigLS, SteadyLS);

  // Convert to a JNZD hardware loop if applicable. Must run after bound
  // adjustment (non-speculative) or exit remapping (speculative), and before
  // peeling so the counting add/icmp are erased before the peel clones them.
  if (OuterIsHardwareLoopCandidate)
    convertOuterLoopToHardwareLoop(SteadyLS);

  // Finalization: complete the transformation and update metadata.
  if (!UseSpeculativeLastIteration) {
    // Peel the last iteration into a separate region (no prefetch loads).
    peelLastIteration(OrigLS, SteadyLS);
    // Adjust itercount metadata to reflect the reduced trip count (N-1).
    SteadyLS.updateLoopMetadata();
  } else {
    // Mark the loop as speculatively pipelined (no iteration peeled).
    SteadyLS.markSpeculativePipelining();
    LLVM_DEBUG(dbgs() << "    Speculative last iteration: no last-iteration "
                         "region\n");
  }

  OrigLS.removeFromCFG();

  return true;
}

// The i32 JNZD trip count is the distance from the preheader IV value to the
// live latch limit. The non-speculative path updates that limit to peel one
// iteration, producing N-1; speculative mode leaves the original limit,
// producing N. Peel-first keeps the limit and starts the IV one iteration
// later, producing N-1.
static Value *computeJNZDTripCount(const CloneLoopStructure &SteadyLS,
                                   Type *I32Ty) {
  const LatchConditionInfo &Info = SteadyLS.latchCondition();
  BasicBlock *Preheader = SteadyLS.getPreheader();
  IRBuilder<> PreBuilder(Preheader->getTerminator());
  Value *InitN = Info.IV->getIncomingValueForBlock(Preheader);
  Value *Limit = Info.Cmp->getOperand(Info.LimitIdx);
  Value *TripCount = PreBuilder.CreateSub(InitN, Limit, "outer.jnzd.tc");
  if (TripCount->getType() != I32Ty)
    TripCount =
        PreBuilder.CreateZExtOrTrunc(TripCount, I32Ty, "outer.jnzd.tc.i32");
  return TripCount;
}

// Create the outer-header counter PHI seeded from start_loop_iterations in the
// preheader; its back-edge incoming is filled by rewriteLatchToDecrement.
static PHINode *createOuterCounterPHI(const CloneLoopStructure &SteadyLS,
                                      Value *TripCount, Type *I32Ty) {
  BasicBlock *Preheader = SteadyLS.getPreheader();
  IRBuilder<> PreBuilder(Preheader->getTerminator());
  Value *CtrInit = PreBuilder.CreateIntrinsic(
      Intrinsic::start_loop_iterations, {I32Ty}, {TripCount},
      /*FMFSource=*/nullptr, "outer.ctr.init");
  Instruction *InsertPt = &*SteadyLS.getTop()->getFirstInsertionPt();
  PHINode *CtrPHI =
      PHINode::Create(I32Ty, 2, "outer.ctr", InsertPt->getIterator());
  CtrPHI->addIncoming(CtrInit, Preheader);
  return CtrPHI;
}

// Replace the latch condition with loop.decrement.reg(CtrPHI) != 0, keep the
// loop-continue edge as the true successor, close CtrPHI, and DCE the old icmp.
static void rewriteLatchToDecrement(const CloneLoopStructure &SteadyLS,
                                    PHINode *CtrPHI, Type *I32Ty) {
  BranchInst *LatchBr = SteadyLS.getLatchBranch();
  IRBuilder<> LatchBuilder(LatchBr);
  Value *CtrNext =
      LatchBuilder.CreateIntrinsic(Intrinsic::loop_decrement_reg, {I32Ty},
                                   {CtrPHI, ConstantInt::get(I32Ty, 1)},
                                   /*FMFSource=*/nullptr, "outer.ctr.next");
  Value *NewCond = LatchBuilder.CreateICmpNE(
      CtrNext, ConstantInt::get(I32Ty, 0), "outer.loop.cond");

  Value *OldCond = LatchBr->getCondition();
  LatchBr->setCondition(NewCond);
  const bool TopIsTakenSuccessor =
      LatchBr->getSuccessor(0) == SteadyLS.getTop();
  if (!TopIsTakenSuccessor)
    LatchBr->swapSuccessors();
  CtrPHI->addIncoming(CtrNext, SteadyLS.getBottom());
  RecursivelyDeleteTriviallyDeadInstructions(OldCond);
}

// Break the dead counter/IV use cycle that trivial-DCE cannot: poison the IV's
// latch slot when the IV and the counter only feed each other, then DCE the
// add. The counter can outlive the IV's other users: the bottom stage-0 clones
// read the next-iteration IV through it.
static void eraseOldCounterCycle(const CloneLoopStructure &SteadyLS,
                                 const LatchConditionInfo &Info) {
  PHINode *IV = Info.IV;
  WeakVH PoisonedIV;
  if (IV->hasOneUse() && Info.Counter->hasOneUse()) {
    int LatchIdx = IV->getBasicBlockIndex(SteadyLS.getBottom());
    const bool HasLatchIncoming = LatchIdx >= 0;
    if (HasLatchIncoming) {
      IV->setIncomingValue(LatchIdx, PoisonValue::get(IV->getType()));
      PoisonedIV = IV;
    }
  }
  RecursivelyDeleteTriviallyDeadInstructions(Info.Counter);
  // The poison is only sound if nothing can read it. Check in every build,
  // since a surviving IV would feed poison into the loop silently.
  if (PoisonedIV)
    reportFatalInternalError("AIE outer loop pipeliner: the old outer IV was "
                             "poisoned but survived the counter cleanup");
}

void AIEOuterLoopPipeliner::convertOuterLoopToHardwareLoop(
    CloneLoopStructure &SteadyLS) {
  const LatchConditionInfo &Info = SteadyLS.latchCondition();
  assert(Info.isDowncounting() &&
         "JNZD conversion needs a fully validated downcounting latch");
  Type *I32Ty = Type::getInt32Ty(SteadyLS.getTop()->getContext());

  Value *TripCount = computeJNZDTripCount(SteadyLS, I32Ty);
  PHINode *CtrPHI = createOuterCounterPHI(SteadyLS, TripCount, I32Ty);
  rewriteLatchToDecrement(SteadyLS, CtrPHI, I32Ty);
  eraseOldCounterCycle(SteadyLS, Info);
  SteadyLS.clearLatchCondition();

  LLVM_DEBUG(dbgs() << "    Converted outer loop to JNZD hardware loop\n");
}

// --- Peel-first step helpers ------------------------------------------------

// The values stage-1 reads from the rest of the outer loop, in a stable order:
// inner-loop results (bottom LCSSA PHIs), then top-region values (header PHIs
// first), then bottom values outside stage-1.
static SmallVector<Instruction *, 16>
collectStage1Inputs(const OrigLoopStructure &OrigLS) {
  auto IsInput = [&](Instruction *OpI) {
    if (!OrigLS.getOuterLoop()->contains(OpI) || OrigLS.isInStage1(OpI))
      return false;
    // A stage-1 recurrence is read through its shifted steady PHI.
    auto *PHI = dyn_cast<PHINode>(OpI);
    return !PHI || !OrigLS.isStage1Recurrence(PHI);
  };
  SmallPtrSet<Instruction *, 16> Inputs;
  for (Instruction *I : OrigLS.stage1Insts())
    for (Value *Op : I->operands())
      if (auto *OpI = dyn_cast<Instruction>(Op); OpI && IsInput(OpI))
        Inputs.insert(OpI);

  SmallVector<Instruction *, 16> Ordered;
  auto Take = [&](Instruction *I) {
    if (Inputs.contains(I))
      Ordered.push_back(I);
  };
  for (PHINode &PHI : OrigLS.getBottom()->phis())
    Take(&PHI);
  OrigLS.topRegion().forEachInstruction(Take);
  for (Instruction &I : *OrigLS.getBottom())
    if (!isa<PHINode>(I))
      Take(&I);
  return Ordered;
}

void AIEOuterLoopPipeliner::peelFirstIteration(
    const OrigLoopStructure &OrigLS, CloneLoopStructure &SteadyLS,
    CloneLoopStructure &FirstIterLS) {
  // FirstIterLS is a full structural clone of the original loop body
  // (firstiter.stage0.top, firstiter.stage0.inner.*, firstiter.stage0.bottom).
  BasicBlock *FirstIterTop = FirstIterLS.getTop();
  BasicBlock *FirstIterBottom = FirstIterLS.getBottom();

  // The firstiter runs exactly once (no looping). Remove the back-edge
  // incoming from every header PHI in firstiter.top and replace the PHI with
  // its remaining, preheader, value.
  for (PHINode &PHI : make_early_inc_range(FirstIterTop->phis())) {
    int BackEdgeIdx = PHI.getBasicBlockIndex(FirstIterBottom);
    if (BackEdgeIdx >= 0)
      PHI.removeIncomingValue(BackEdgeIdx, /*DeletePHIIfEmpty=*/false);
    assert(PHI.getNumIncomingValues() == 1 &&
           "the first iteration is entered only from the preheader");
    PHI.replaceAllUsesWith(PHI.getIncomingValue(0));
    PHI.eraseFromParent();
  }

  // Strip stage-1 instructions from firstiter.bottom; they are deferred to the
  // steady top by cloneStage1IntoTop(). Stage-0 (ptr-updates and the latch
  // control) survive: the steady header PHIs start from their results, and
  // stage-1 may read them. The latch compare is left for performPeelFirst to
  // delete once it is known to be dead. LCSSA PHIs are preserved --
  // cloneStage1IntoTop() needs them to build the .inner.result.phi merge nodes.
  SmallVector<Instruction *, 16> ToErase;
  for (Instruction &OrigI : *OrigLS.getBottom()) {
    if (OrigI.isTerminator() || isa<PHINode>(&OrigI))
      continue;
    if (OrigLS.isInStage1(&OrigI))
      ToErase.push_back(FirstIterLS.cloneInst(&OrigI));
  }
  // Stage-1 is closed under its bottom-block users, so the clones may only use
  // each other.
  eraseClones(ToErase, CloneErasePolicy::RequireDead);

  // Replace the conditional latch branch with an unconditional branch to the
  // steady loop header. The firstiter always falls through.
  FirstIterBottom->getTerminator()->eraseFromParent();
  BranchInst::Create(SteadyLS.getTop(), FirstIterBottom);

  // Wire the CFG: preheader -> firstiter.top (was preheader -> steady.top).
  BasicBlock *Preheader = SteadyLS.getPreheader();
  Preheader->getTerminator()->replaceSuccessorWith(SteadyLS.getTop(),
                                                   FirstIterTop);

  // Update steady header PHIs: replace the preheader incoming edge with
  // firstiter.bottom, carrying the value the first iteration produced for the
  // next one. This includes the IV, so the steady loop runs iterations 1..N-1
  // against the unchanged loop bound. A hardware-loop counter instead keeps its
  // start.loop.iterations value, which performPeelFirst lowers to N-1. A
  // stage-1 recurrence also keeps its entry value: the first iteration's
  // stage-1 runs in the first steady top.
  const PHINode *JNZDCounter = OrigLS.latchCondition().JNZDCounterPhiNode;
  for (PHINode &OrigPHI : OrigLS.getTop()->phis()) {
    auto *SteadyPHI = cast<PHINode>(SteadyLS.cloneOf(&OrigPHI));
    int PreIdx = SteadyPHI->getBasicBlockIndex(Preheader);
    if (PreIdx < 0)
      continue;
    const bool KeepsEntryValue =
        &OrigPHI == JNZDCounter || OrigLS.isStage1Recurrence(&OrigPHI);
    if (!KeepsEntryValue) {
      Value *OrigBackEdge =
          OrigPHI.getIncomingValueForBlock(OrigLS.getBottom());
      SteadyPHI->setIncomingValue(PreIdx, FirstIterLS.cloneOf(OrigBackEdge));
    }
    SteadyPHI->setIncomingBlock(PreIdx, FirstIterBottom);
  }

  // Record the new preheader so SteadyLS.getPreheader() returns the right
  // block for downstream steps (adjustLoopBound, JNZD conversion, etc.).
  SteadyLS.recordExistingPreheader(FirstIterBottom);

  LLVM_DEBUG(dbgs() << "    Created first-iteration prologue: "
                    << FirstIterTop->getName() << " -> "
                    << FirstIterBottom->getName() << "\n");
}

void AIEOuterLoopPipeliner::cloneStage1IntoTop(
    const OrigLoopStructure &OrigLS, CloneLoopStructure &SteadyLS,
    const CloneLoopStructure &FirstIterLS,
    ArrayRef<Instruction *> Stage1Inputs) {
  BasicBlock *SteadyTop = SteadyLS.getTop();
  BasicBlock *SteadyBottom = SteadyLS.getBottom();
  BasicBlock *FirstIterBottom = FirstIterLS.getBottom();

  // Stage-1 runs one iteration late in the steady top, so every
  // value it reads from the rest of the loop must be the previous iteration's.
  // Give each such input a PHI at the top of the steady header carrying the
  // first iteration's value on entry and the steady loop's own value on the
  // back edge. Inner-loop results (bottom LCSSA PHIs) become .inner.result.phi
  // nodes; header PHIs and top or bottom values become .prev PHIs.
  RemapTable TopVMap;
  BasicBlock::iterator FirstNonPHI = SteadyTop->getFirstNonPHIIt();
  for (Instruction *Input : Stage1Inputs) {
    const bool IsInnerResult = isa<PHINode>(Input) && OrigLS.isInBottom(Input);
    PHINode *PrevPHI = createMergePHI(
        Input->getType(),
        Input->getName() + (IsInnerResult ? ".inner.result.phi" : ".prev"),
        FirstNonPHI, FirstIterLS.cloneOf(Input), FirstIterBottom,
        SteadyLS.cloneOf(Input), SteadyBottom);
    TopVMap[Input] = PrevPHI;
    LLVM_DEBUG(dbgs() << "    Created stage-1 input PHI: " << *PrevPHI << "\n");
  }

  // Stage-1 recurrences run one iteration behind: the steady header PHI holds
  // the value of the iteration whose stage-1 runs in this top.
  for (PHINode *PHI : OrigLS.stage1Recurrences())
    TopVMap[PHI] = SteadyLS.cloneOf(PHI);

  // Clone stage-1 instructions into the beginning of the steady top,
  // after the PHI nodes (including the new input PHIs) and before
  // the existing top instructions (loads, address computations, etc.).
  // The insertion point is the first non-PHI instruction.
  BasicBlock::iterator InsertPt = SteadyTop->getFirstNonPHIIt();
  SmallVector<Instruction *, 16> Clones = cloneAndRemapInsts(
      OrigLS.stage1Insts(), *SteadyTop, InsertPt, TopVMap, ".top");

  LLVM_DEBUG(dbgs() << "    Cloned " << Clones.size()
                    << " stage-1 instructions into steady top\n");

  // Close each stage-1 recurrence on the stage-1 clone of its back-edge value,
  // before the steady-bottom clone it still reads is erased.
  for (PHINode *PHI : OrigLS.stage1Recurrences()) {
    auto *SteadyPHI = cast<PHINode>(SteadyLS.cloneOf(PHI));
    Value *OrigBackEdge = PHI->getIncomingValueForBlock(OrigLS.getBottom());
    Value *TopBackEdge = TopVMap.lookup(OrigBackEdge);
    assert(TopBackEdge && "stage-1 recurrence back-edge was not cloned");
    SteadyPHI->setIncomingValue(SteadyPHI->getBasicBlockIndex(SteadyBottom),
                                TopBackEdge);
    LLVM_DEBUG(dbgs() << "    Shifted stage-1 recurrence: " << *SteadyPHI
                      << "\n");
  }

  // Erase stage-1 clones from steady.stage0.bottom. These are now
  // dead — their role is taken by the clones in the steady top.
  SmallVector<Instruction *, 16> SteadyBottomStage1;
  for (Instruction *OrigI : OrigLS.stage1Insts())
    SteadyBottomStage1.push_back(SteadyLS.cloneInst(OrigI));
  eraseClones(SteadyBottomStage1, CloneErasePolicy::RequireDead);

  LLVM_DEBUG(dbgs() << "    Erased stage-1 clones from steady bottom\n");
}

void AIEOuterLoopPipeliner::createStage1Epilogue(
    const OrigLoopStructure &OrigLS, const CloneLoopStructure &SteadyLS,
    ArrayRef<Instruction *> Stage1Inputs) {
  BasicBlock *SteadyBottom = SteadyLS.getBottom();
  BasicBlock *OrigExit = OrigLS.getExitBlock();
  Function *F = SteadyBottom->getParent();

  // Create the lastiter.stage1.bottom epilogue block, inserted between
  // the steady exit edge and the original exit block.
  BasicBlock *EpilogueBlock = BasicBlock::Create(
      F->getContext(), "lastiter.stage1.bottom", F, OrigExit);

  // Build the epilogue remap table. The epilogue runs the last steady
  // iteration's stage-1 after the loop exits, where the steady clone of each
  // stage-1 input holds that iteration's value.
  RemapTable EpilogueVMap;
  for (Instruction *Input : Stage1Inputs)
    EpilogueVMap[Input] = SteadyLS.cloneOf(Input);
  // The last iteration's value of a stage-1 recurrence is the one the last
  // steady top computed on its back edge, which cloneStage1IntoTop already
  // rewired to the stage-1 clone in the steady top.
  for (PHINode *PHI : OrigLS.stage1Recurrences()) {
    auto *SteadyPHI = cast<PHINode>(SteadyLS.cloneOf(PHI));
    auto *LastValue =
        cast<Instruction>(SteadyPHI->getIncomingValueForBlock(SteadyBottom));
    assert(LastValue->getParent() == SteadyLS.getTop() &&
           "stage-1 recurrence must be closed in the steady top");
    EpilogueVMap[PHI] = LastValue;
  }

  // Clone stage-1 instructions into the epilogue block (in program
  // order), remapping via EpilogueVMap. Stage-1 operands that are themselves
  // stage-1 resolve to their epilogue clones.
  cloneAndRemapInsts(OrigLS.stage1Insts(), *EpilogueBlock, EpilogueBlock->end(),
                     EpilogueVMap, ".epilogue");

  // Add unconditional branch: lastiter.stage1.bottom -> original exit.
  BranchInst::Create(OrigExit, EpilogueBlock);

  // Rewire CFG.
  // (a) Steady bottom exit branch: change target from original exit to the
  //     epilogue block.
  SteadyLS.getLatchBranch()->replaceSuccessorWith(OrigExit, EpilogueBlock);

  // (b) Exit-block PHIs: replace the original bottom as predecessor with
  //     the epilogue block, remapping values through the epilogue (for stage-1
  //     clones) or the steady clone (for stage-0 / other values).
  reroutePhiIncomings(OrigExit, OrigLS.getBottom(), EpilogueBlock,
                      PhiEdge::Repoint, [&](Value *V) {
                        auto It = EpilogueVMap.find(V);
                        if (It != EpilogueVMap.end())
                          return static_cast<Value *>(It->second);
                        return SteadyLS.cloneOf(V);
                      });

  LLVM_DEBUG(dbgs() << "    Created stage-1 epilogue: "
                    << EpilogueBlock->getName() << "\n");
}
