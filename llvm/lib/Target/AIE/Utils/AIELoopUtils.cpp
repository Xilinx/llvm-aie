//===- AIELoopUtils.cpp ---------------------------------------------------===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2024-2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//
#include "AIELoopUtils.h"
#include "AIEBaseInstrInfo.h"
#include "AIEMachineFunctionInfo.h"
#include "llvm/CodeGen/MachineBasicBlock.h"
#include "llvm/IR/Constants.h"
#include "llvm/IR/Metadata.h"
#include "llvm/Support/Casting.h"
#include "llvm/Support/ErrorHandling.h"
#include "llvm/Transforms/Utils/LoopUtils.h"
#include "llvm/Transforms/Utils/UnrollLoop.h"
#include <optional>

#define DEBUG_TYPE "aielooputils"

namespace llvm {
cl::opt<int> LoopMinTripCount(
    "aie-loop-min-tripcount",
    cl::desc("Minimum number of loop iterations (warning: applies to all loop"
             " pipelining candidates)"),
    cl::init(-1), cl::Hidden);
} // namespace llvm

namespace llvm::AIELoopUtils {

/// When false, only loops with llvm.loop.hint.aie-force-prepipeliner are
/// considered by the pre-RA MachinePipeliner. Default true preserves today's
/// schedules. Does not override -enable-pipeliner=false or
/// -aie-force-postpipeliner.
static cl::opt<bool> EnableAIEPrePipeliner(
    "aie-enable-prepipeliner", cl::Hidden, cl::init(true),
    cl::desc("Enable the pre-RA MachinePipeliner for AIE loops; when false, "
             "only loops with llvm.loop.hint.aie-force-prepipeliner are "
             "pipelined"));

static cl::opt<bool> PreSchedFollowsSkipPipeliner(
    "aie-presched-follows-skip-pipeliner", cl::init(true),
    cl::desc("Don't run the prescheduler if the pipeliner is skipped"));

IterationCountRange parseIterationCountRange(const MDNode &Metadata) {
  if (getMetadataKey(Metadata) != LLVMLoopIterCount ||
      (Metadata.getNumOperands() != 2 && Metadata.getNumOperands() != 3))
    return {};

  const auto *MinValue =
      mdconst::dyn_extract<ConstantInt>(Metadata.getOperand(1));
  if (!MinValue)
    return {};

  std::optional<int64_t> Max;
  if (Metadata.getNumOperands() == 3) {
    const auto *MaxValue =
        mdconst::dyn_extract<ConstantInt>(Metadata.getOperand(2));
    if (!MaxValue)
      return {};
    Max = MaxValue->getSExtValue();
  }
  return IterationCountRange{MinValue->getSExtValue(), Max};
}

const MDNode *getLoopID(const MachineBasicBlock &LoopBlock) {
  const BasicBlock *BBLK = LoopBlock.getBasicBlock();
  if (!BBLK)
    return nullptr;

  const Instruction *TI = BBLK->getTerminator();
  if (!TI)
    return nullptr;

  const MDNode *LoopID = TI->getMetadata(LLVMContext::MD_loop);
  return LoopID;
}

IterationCountRange getIterationCountRange(const MachineBasicBlock &LoopBlock) {
  if (!isSingleMBBLoop(&LoopBlock))
    return {};

  auto Metadata = getLoopMetadata(getLoopID(LoopBlock), LLVMLoopIterCount);
  const IterationCountRange Declared =
      Metadata ? parseIterationCountRange(**Metadata) : IterationCountRange();

  if (LoopMinTripCount <= Declared.getMin().value_or(0))
    return Declared;

  // Past the declared maximum the override stops raising a minimum and starts
  // contradicting the bound that other queries derive from the same metadata.
  // Nothing here can tell which of the two numbers is the false one, so refuse
  // to pick: every answer built on either would be unsound.
  if (Declared.getMax() && LoopMinTripCount > *Declared.getMax())
    report_fatal_error("-aie-loop-min-tripcount=" + Twine(LoopMinTripCount) +
                           " contradicts the iteration count metadata of " +
                           Twine(LoopBlock.getFullName()) +
                           ", which declares at most " +
                           Twine(*Declared.getMax()) + " iterations",
                       /*GenCrashDiag=*/false);

  return IterationCountRange(LoopMinTripCount, Declared.getMax());
}

std::optional<int64_t>
getIterationUpperBound(const MachineBasicBlock &LoopBlock) {
  // TODO: a pipelined kernel runs NS-1 times fewer than the metadata declares,
  // so subtracting the stage count would tighten this. The declared maximum is
  // a correct upper bound either way.
  return getIterationCountRange(LoopBlock).getPositiveMax();
}

std::optional<int64_t> getExactTripCount(const MachineBasicBlock &LoopBlock,
                                         const AIEBaseInstrInfo &TII) {
  const std::optional<int64_t> Declared =
      getIterationCountRange(LoopBlock).getExact();
  if (!Declared || *Declared <= 0)
    return std::nullopt;

  const std::optional<unsigned> StageCount = getSWPStageCount(LoopBlock, TII);
  if (!StageCount)
    return Declared;

  const int64_t Peeled = static_cast<int64_t>(*StageCount) - 1;
  if (*Declared <= Peeled)
    return std::nullopt;
  return *Declared - Peeled;
}

std::optional<int64_t> getMinTripCount(const MachineBasicBlock &LoopBlock) {
  return getIterationCountRange(LoopBlock).getMin();
}

bool hasIIPragma(const MachineBasicBlock &LoopBlock) {
  return getLoopMetadata(getLoopID(LoopBlock),
                         "llvm.loop.pipeline.initiationinterval")
      .has_value();
}

bool isOuterLoopPipelined(const MachineBasicBlock &LoopLatch) {
  // This metadata should be inserted by outerloop pipeliner.
  // We just check the availability. No other pass is expected
  // to insert this metadata.
  return getLoopMetadata(getLoopID(LoopLatch), OuterLoopPipelinedKey)
      .has_value();
}

bool isLoopVersioned(const MachineBasicBlock &LoopBlock) {
  // Positive value required, matching the IR side's reading of the request
  // hint it is derived from.
  std::optional<int64_t> Marker =
      getLoopHintInt(LoopBlock, LoopVersionedHintKey);
  return Marker && *Marker > 0;
}

bool isPrePipelinerForced(const MachineBasicBlock &LoopBlock) {
  return getLoopHintBool(LoopBlock, ForcePrePipelinerHintKey).value_or(false);
}

bool isPreSchedulerDisabled(const MachineBasicBlock &LoopBlock) {
  return getLoopHintBool(LoopBlock, DisablePreSchedulerHintKey).value_or(false);
}

std::optional<bool> getPipelinerDisabled(const MachineBasicBlock &LoopBlock) {
  if (getLoopMetadata(getLoopID(LoopBlock), "llvm.loop.pipeline.disable"))
    return true;
  return std::nullopt;
}

bool isPrePipeliningAllowed(const MachineBasicBlock &LoopBlock) {
  // pipeline(disable) and -aie-force-postpipeliner win over force-prepipeliner.
  if (getPipelinerDisabled(LoopBlock))
    return false;
  if (!LoopBlock.getParent()->getSubtarget().enableMachinePipeliner())
    return false;
  if (!EnableAIEPrePipeliner && !isPrePipelinerForced(LoopBlock))
    return false;
  return true;
}

bool shouldSkipPreScheduling(const MachineBasicBlock &MBB) {
  if (!isSingleMBBLoop(&MBB))
    return false;
  if (isPreSchedulerDisabled(MBB))
    return true;
  return PreSchedFollowsSkipPipeliner && !isPrePipeliningAllowed(MBB);
}

MachineBasicBlock *
getDedicatedFallThroughPreheader(const MachineBasicBlock &LoopBlock) {
  MachineBasicBlock *Candidate = nullptr;
  for (auto *P : LoopBlock.predecessors()) {
    if (P == &LoopBlock) {
      continue;
    }
    if (Candidate) {
      // This would be the second preheader
      return nullptr;
    }
    Candidate = P;
  }

  // Dedicated and fallthrough
  if (Candidate->succ_size() != 1 ||
      Candidate->getFirstTerminator() != Candidate->end() ||
      !Candidate->isLayoutSuccessor(&LoopBlock)) {
    return nullptr;
  }

  return Candidate;
}

MachineBasicBlock *getGuardBlock(const MachineBasicBlock &Preheader) {
  if (Preheader.pred_size() != 1)
    return nullptr;
  MachineBasicBlock *Guard = *Preheader.pred_begin();
  return Guard->succ_size() == 2 ? Guard : nullptr;
}

MachineInstr *findVersionThreshold(MachineBasicBlock &GuardBlock,
                                   const AIEBaseInstrInfo &TII) {
  MachineInstr *ThresholdMI = nullptr;
  for (MachineInstr &MI : GuardBlock.instrs()) {
    if (!TII.isLoopVersionThresholdDef(MI))
      continue;
    if (ThresholdMI) {
      LLVM_DEBUG(dbgs() << "AIE loop versioning: multiple threshold pseudos in "
                        << printMBBReference(GuardBlock) << "\n");
      assert(false && "at most one threshold pseudo per guard block");
      return nullptr;
    }
    ThresholdMI = &MI;
  }
  return ThresholdMI;
}

SmallVector<const MachineBasicBlock *, 4>
getSingleBlockLoopMBBs(const MachineFunction &MF) {
  SmallVector<const MachineBasicBlock *, 4> LoopMBBs;
  for (const MachineBasicBlock &MBB : MF) {

    if (isSingleMBBLoop(&MBB)) {
      LoopMBBs.push_back(&MBB);
      LLVM_DEBUG(dbgs() << "Found Single Block Loop: " << MBB.getFullName()
                        << "\n");
    }
  }
  return LoopMBBs;
}

SmallVector<MachineBasicBlock *, 4>
getSingleBlockLoopMBBs(MachineFunction &MF) {
  // Delegate to the const overload so the LLVM_DEBUG output (and any future
  // logic) stays in one place. The returned MBB pointers refer to MBBs in
  // the non-const \p MF, so dropping const on each pointer is safe.
  SmallVector<MachineBasicBlock *, 4> LoopMBBs;
  for (const MachineBasicBlock *MBB :
       getSingleBlockLoopMBBs(static_cast<const MachineFunction &>(MF)))
    LoopMBBs.push_back(const_cast<MachineBasicBlock *>(MBB));
  return LoopMBBs;
}

bool isSingleMBBLoop(const MachineBasicBlock *MBB) {
  int NumLoopEdges = 0;
  int NumExitEdges = 0;
  for (auto *S : MBB->successors())
    if (S == MBB)
      NumLoopEdges++;
    else
      NumExitEdges++;
  return NumLoopEdges == 1 && NumExitEdges == 1;
}

MachineBasicBlock *getLoopPredecessor(const MachineBasicBlock &EpilogueMBB) {
  MachineBasicBlock *LoopPred = nullptr;
  if (EpilogueMBB.pred_size() == 1) {
    // if we have only one, it must be the loop
    LoopPred = *EpilogueMBB.predecessors().begin();
  } else {
    // Otherwise, the loop is the fallthrough predecessor by construction
    for (auto *Pred : EpilogueMBB.predecessors()) {
      if (Pred->isLayoutSuccessor(&EpilogueMBB)) {
        LoopPred = Pred;
        break;
      }
    }
  }

  assert((!LoopPred || (isSingleMBBLoop(LoopPred))) &&
         "Layout predecessor is not a loop");
  return LoopPred;
}

std::optional<StringRef> getMetadataKey(const MDNode &MD) {
  if (MD.getNumOperands() == 0)
    return std::nullopt;
  if (const auto *S = dyn_cast<MDString>(MD.getOperand(0)))
    return S->getString();
  return std::nullopt;
}

std::optional<int64_t> getMetadataIntValue(const MDNode &MD) {
  if (MD.getNumOperands() < 2)
    return std::nullopt;
  if (const auto *CI = mdconst::dyn_extract<ConstantInt>(MD.getOperand(1)))
    return CI->getSExtValue();
  return std::nullopt;
}

std::optional<StringRef> getMetadataStringValue(const MDNode &MD) {
  if (MD.getNumOperands() < 2)
    return std::nullopt;
  if (const auto *S = dyn_cast<MDString>(MD.getOperand(1)))
    return S->getString();
  return std::nullopt;
}

SmallVector<const MDNode *, 4> getLoopMetadataEntries(const MDNode *LoopID) {
  SmallVector<const MDNode *, 4> Entries;
  if (!LoopID)
    return Entries;

  // First operand should refer to the loop id itself.
  assert(LoopID->getNumOperands() > 0 && "requires at least one operand");
  assert(dyn_cast_or_null<MDNode>(LoopID->getOperand(0)) == LoopID &&
         "invalid loop id");

  for (const MDOperand &MDO : llvm::drop_begin(LoopID->operands())) {
    if (const auto *MD = dyn_cast<MDNode>(MDO))
      Entries.push_back(MD);
  }
  return Entries;
}

std::optional<const MDNode *> getLoopMetadata(const MDNode *LoopID,
                                              const StringRef Name) {
  for (const auto *MD : getLoopMetadataEntries(LoopID)) {
    if (getMetadataKey(*MD) == Name)
      return MD;
  }
  return std::nullopt;
}

std::optional<bool> getLoopHintBool(const MDNode *LoopID, StringRef Key) {
  if (const auto Val = getLoopHintInt(LoopID, Key))
    return *Val != 0;
  return std::nullopt;
}

std::optional<bool> getLoopHintBool(const MachineBasicBlock &MBB,
                                    StringRef Key) {
  return getLoopHintBool(getLoopID(MBB), Key);
}

std::optional<int64_t> getLoopHintInt(const MDNode *LoopID, StringRef Key) {
  const auto MD = getLoopMetadata(LoopID, Key);
  if (!MD)
    return std::nullopt;
  return getMetadataIntValue(**MD);
}

std::optional<int64_t> getLoopHintInt(const MachineBasicBlock &MBB,
                                      StringRef Key) {
  return getLoopHintInt(getLoopID(MBB), Key);
}

std::optional<StringRef> getLoopHintString(const MDNode *LoopID,
                                           StringRef Key) {
  const auto MD = getLoopMetadata(LoopID, Key);
  if (!MD)
    return std::nullopt;
  return getMetadataStringValue(**MD);
}

std::optional<StringRef> getLoopHintString(const MachineBasicBlock &MBB,
                                           StringRef Key) {
  return getLoopHintString(getLoopID(MBB), Key);
}

// Returns true if the loop has an unroll(full) pragma.
bool hasUnrollFullPragma(const MDNode *LoopID) {
  return getLoopMetadata(LoopID, "llvm.loop.unroll.full").has_value();
}

// Returns true if the loop has an unroll(enable) pragma. This metadata is used
// for both "#pragma unroll" and "#pragma clang loop unroll(enable)" directives.
bool hasUnrollEnablePragma(const MDNode *LoopID) {
  return getLoopMetadata(LoopID, "llvm.loop.unroll.enable").has_value();
}

// Returns true if the loop has an unroll x pragma.
bool hasUnrollCountPragma(const MDNode *LoopID) {
  return getLoopMetadata(LoopID, "llvm.loop.unroll.count").has_value();
}

bool hasUnrollPragma(const Loop *L) {

  if (const MDNode *LoopID = L->getLoopID()) {
    return hasUnrollFullPragma(LoopID) || hasUnrollEnablePragma(LoopID) ||
           hasUnrollCountPragma(LoopID);
  }

  return false;
}

std::pair<MachineBasicBlock *, MachineBasicBlock *>
findPrologueEpilogue(const MachineBasicBlock &LoopBB) {
  assert(isSingleMBBLoop(&LoopBB) && "Expected a single-MBB loop");

  // Return nullptr for the ambiguous side if the loop has multiple non-loop
  // predecessors/successors. A valid do-while style outer loop may take its
  // backedge from a different block than the one that enters it, producing
  // two non-loop predecessors. Callers that require uniqueness (e.g. the
  // pipeliner's PipelineExtractor) must check for nullptr themselves.
  MachineBasicBlock *Prologue = nullptr;
  MachineBasicBlock *Epilogue = nullptr;
  bool MultiplePrologues = false;
  bool MultipleEpilogues = false;
  for (MachineBasicBlock *P : LoopBB.predecessors()) {
    if (P == &LoopBB)
      continue;
    if (Prologue) {
      MultiplePrologues = true;
      break;
    }
    Prologue = P;
  }
  for (MachineBasicBlock *S : LoopBB.successors()) {
    if (S == &LoopBB)
      continue;
    if (Epilogue) {
      MultipleEpilogues = true;
      break;
    }
    Epilogue = S;
  }
  if (MultiplePrologues)
    Prologue = nullptr;
  if (MultipleEpilogues)
    Epilogue = nullptr;
  return {Prologue, Epilogue};
}

std::optional<unsigned> getSWPStageCount(const MachineBasicBlock &LoopBB,
                                         const AIEBaseInstrInfo &TII) {
  if (auto NS = LoopBB.getParent()
                    ->getInfo<AIEMachineFunctionInfo>()
                    ->getSWPStageCount(LoopBB))
    return NS;

  // Without the MachinePipeliner's record, e.g. on MIR input, only a ZOL tells.
  // The lowered LoopStart in the preheader holds the trip-count adjustment
  // applied by SWP. For an NS-stage pipelined loop, Adj == -(NS - 1)
  // (negative because SWP peels NS-1 iterations into the prologue). Adj == 0
  // means no SWP touched this loop. A positive Adj should never appear; if
  // multiple non-loop preds exist they must all agree.
  std::optional<unsigned> Result;
  for (const MachineBasicBlock *Pred : LoopBB.predecessors()) {
    if (Pred == &LoopBB)
      continue;
    const MachineInstr *TripCountDef = TII.findZOLTripCountDef(*Pred);
    if (!TripCountDef)
      continue;
    const int Adj = TripCountDef->getOperand(2).getImm();
    if (Adj == 0)
      continue;
    assert(Adj < 0 && "SWP trip-count adjustment must be negative");
    const unsigned NS = static_cast<unsigned>(-Adj) + 1;
    assert((!Result || *Result == NS) &&
           "Disagreeing SWP stage counts across preheaders");
    Result = NS;
  }
  return Result;
}

bool isOuterLoopSpeculative(const MachineBasicBlock &LoopLatch) {
  return getLoopMetadata(getLoopID(LoopLatch), OuterLoopSpeculativeKey)
      .has_value();
}

std::optional<OLPPeelMode>
getOuterLoopPeelMode(const MachineBasicBlock &LoopLatch) {
  auto Val = getLoopHintString(LoopLatch, OuterLoopPeelModeKey);
  if (!Val)
    return std::nullopt;
  for (OLPPeelMode Mode : {OLPPeelMode::PeelLast, OLPPeelMode::PeelFirst})
    if (*Val == peelModeString(Mode))
      return Mode;
  return std::nullopt;
}

std::optional<OuterLoopStructure>
OuterLoopStructure::tryBuildFrom(MachineBasicBlock &OuterLatch) {
  // Verify this is an OLP latch.
  if (!isOuterLoopPipelined(OuterLatch))
    return std::nullopt;

  // Helper to find the only predecessor/successor that isn't the excluded one.
  // Returns nullptr when there are several, rather than picking one of them.
  auto FindOther = [](auto &&Range,
                      MachineBasicBlock *Exclude) -> MachineBasicBlock * {
    MachineBasicBlock *Found = nullptr;
    for (MachineBasicBlock *MBB : Range) {
      if (MBB == Exclude || MBB == Found)
        continue;
      if (Found)
        return nullptr;
      Found = MBB;
    }
    return Found;
  };

  // Helper to find the first single-block loop among the given blocks.
  auto FindSingleBlockLoop = [](auto &&Range) -> MachineBasicBlock * {
    for (MachineBasicBlock *MBB : Range)
      if (isSingleMBBLoop(MBB))
        return MBB;
    return nullptr;
  };

  OuterLoopStructure OLS;
  OLS.SteadyBottom = &OuterLatch;
  OLS.Speculative = isOuterLoopSpeculative(OuterLatch);

  // -- Common steady-state discovery (shared by both peel modes) --

  // SteadyInner is the single predecessor of the latch - always a single-block
  // loop in valid OLP output.
  OLS.SteadyInner = *OuterLatch.pred_begin();
  assert(isSingleMBBLoop(OLS.SteadyInner) &&
         "OLP latch predecessor must be a single-block inner loop");

  // Find SteadyTop: predecessor of SteadyInner (not the loop back-edge).
  OLS.SteadyTop = FindOther(OLS.SteadyInner->predecessors(), OLS.SteadyInner);
  if (!OLS.SteadyTop)
    return std::nullopt;
  assert(OLS.SteadyTop->isPredecessor(&OuterLatch) &&
         "SteadyTop must have OuterLatch as back-edge predecessor");

  // For speculative loops, we're done - no peeled iteration region exists.
  // OuterPreheader is the non-back-edge predecessor of SteadyTop.
  if (OLS.Speculative) {
    OLS.OuterPreheader =
        FindOther(OLS.SteadyTop->predecessors(), OLS.SteadyBottom);
    LLVM_DEBUG(dbgs() << "Built speculative OLP structure: SteadyInner="
                      << OLS.SteadyInner->getName() << "\n");
    return OLS;
  }

  // Read the peel mode from the latch metadata. Loops pipelined before the
  // mode was recorded are peel-last; a mode this code does not know is not a
  // structure it can describe.
  const std::optional<OLPPeelMode> PeelMode = getOuterLoopPeelMode(OuterLatch);
  if (!PeelMode && getLoopHintString(OuterLatch, OuterLoopPeelModeKey))
    return std::nullopt;
  OLS.PeelMode = PeelMode.value_or(OLPPeelMode::PeelLast);

  // -- Discover peeled-iteration region and preheader per peel mode --

  // Helper to discover the peeled-iteration triple (Top, Inner, Bottom) by
  // walking backwards from the bottom block of the peeled region.
  auto DiscoverPeeledRegionBackward =
      [&](MachineBasicBlock *PeeledBottom) -> bool {
    OLS.PeeledIterBottom = PeeledBottom;

    // PeeledIterInner: the single-block-loop predecessor of PeeledIterBottom.
    OLS.PeeledIterInner = FindSingleBlockLoop(PeeledBottom->predecessors());
    if (!OLS.PeeledIterInner)
      return false;

    // PeeledIterTop: non-self predecessor of PeeledIterInner.
    OLS.PeeledIterTop =
        FindOther(OLS.PeeledIterInner->predecessors(), OLS.PeeledIterInner);
    return OLS.PeeledIterTop != nullptr;
  };

  // Helper to discover the peeled-iteration triple (Top, Inner, Bottom) by
  // walking forward from the top block of the peeled region.
  auto DiscoverPeeledRegionForward = [&](MachineBasicBlock *PeeledTop) -> bool {
    OLS.PeeledIterTop = PeeledTop;

    // PeeledIterInner: successor of PeeledIterTop that is a single-block loop.
    OLS.PeeledIterInner = FindSingleBlockLoop(PeeledTop->successors());
    if (!OLS.PeeledIterInner)
      return false;

    // PeeledIterBottom: exit successor of PeeledIterInner.
    OLS.PeeledIterBottom =
        FindOther(OLS.PeeledIterInner->successors(), OLS.PeeledIterInner);
    return OLS.PeeledIterBottom != nullptr;
  };

  if (OLS.PeelMode == OLPPeelMode::PeelFirst) {
    // Peel-first: the peeled iteration sits before the steady loop.
    // PeeledIterBottom is the non-back-edge predecessor of SteadyTop.
    MachineBasicBlock *PeeledBottom =
        FindOther(OLS.SteadyTop->predecessors(), OLS.SteadyBottom);
    if (!PeeledBottom || !DiscoverPeeledRegionBackward(PeeledBottom))
      return std::nullopt;

    // OuterPreheader: the block before the first-iteration prologue. Left
    // null rather than guessed when PeeledIterTop has several predecessors.
    if (OLS.PeeledIterTop->pred_size() == 1)
      OLS.OuterPreheader = *OLS.PeeledIterTop->pred_begin();

    // ExitBlock: the epilogue after the steady latch exit.
    OLS.ExitBlock = FindOther(OuterLatch.successors(), OLS.SteadyTop);
  } else {
    // Peel-last: the peeled iteration sits after the steady loop.
    // OuterPreheader is the non-back-edge predecessor of SteadyTop.
    OLS.OuterPreheader =
        FindOther(OLS.SteadyTop->predecessors(), OLS.SteadyBottom);

    // PeeledIterTop: non-looping successor of the outer latch.
    MachineBasicBlock *PeeledTop =
        FindOther(OuterLatch.successors(), OLS.SteadyTop);
    if (!PeeledTop || !DiscoverPeeledRegionForward(PeeledTop))
      return std::nullopt;

    // ExitBlock: successor of PeeledIterBottom.
    if (OLS.PeeledIterBottom->succ_size() == 1)
      OLS.ExitBlock = *OLS.PeeledIterBottom->succ_begin();
  }

  LLVM_DEBUG(
      dbgs() << "Built OLP structure (peel-"
             << (OLS.PeelMode == OLPPeelMode::PeelFirst ? "first" : "last")
             << "): SteadyInner=" << OLS.SteadyInner->getName()
             << " PeeledIterInner=" << OLS.PeeledIterInner->getName() << "\n");
  return OLS;
}

bool OuterLoopStructure::isSafeToRotate() const {
  // Sibling merge requires a peeled iteration region, after the steady loop.
  if (!hasPeeledIterRegion() || isFirstIterationPeeled())
    return false;

  // P must exist and have exactly one successor (ST).
  if (!OuterPreheader || OuterPreheader->succ_size() != 1)
    return false;

  // ST's predecessors must be exactly {P, SB}.
  if (SteadyTop->pred_size() != 2 ||
      !SteadyTop->isPredecessor(OuterPreheader) ||
      !SteadyTop->isPredecessor(SteadyBottom))
    return false;

  // PT's only predecessor must be SB.
  if (PeeledIterTop->pred_size() != 1 ||
      *PeeledIterTop->pred_begin() != SteadyBottom)
    return false;

  // All block pointers are guaranteed non-null at this point.
  // Check that each consecutive pair is a layout successor.
  return OuterPreheader->isLayoutSuccessor(SteadyTop) &&
         SteadyTop->isLayoutSuccessor(SteadyInner) &&
         SteadyInner->isLayoutSuccessor(SteadyBottom) &&
         SteadyBottom->isLayoutSuccessor(PeeledIterTop) &&
         PeeledIterTop->isLayoutSuccessor(PeeledIterInner) &&
         PeeledIterInner->isLayoutSuccessor(PeeledIterBottom);
}

bool OuterLoopStructure::hasMatchingInnerLoops() const {
  if (!SteadyInner || !PeeledIterInner)
    return false;

  // Check same number of instructions
  if (SteadyInner->size() != PeeledIterInner->size()) {
    LLVM_DEBUG(dbgs() << "Inner loop size mismatch: steady="
                      << SteadyInner->size()
                      << " peeled=" << PeeledIterInner->size() << "\n");
    return false;
  }

  // Check matching opcodes in order
  auto SI = SteadyInner->begin();
  auto PI = PeeledIterInner->begin();
  unsigned InstIdx = 0;

  for (; SI != SteadyInner->end(); ++SI, ++PI, ++InstIdx) {
    if (SI->getOpcode() != PI->getOpcode()) {
      LLVM_DEBUG(dbgs() << "Opcode mismatch at instruction " << InstIdx
                        << ": steady=" << SI->getOpcode()
                        << " peeled=" << PI->getOpcode() << "\n");
      return false;
    }

    // Also verify same number of operands for consistency
    if (SI->getNumOperands() != PI->getNumOperands()) {
      LLVM_DEBUG(dbgs() << "Operand count mismatch at instruction " << InstIdx
                        << "\n");
      return false;
    }
  }

  LLVM_DEBUG(dbgs() << "Inner loops match: " << SteadyInner->size()
                    << " instructions\n");
  return true;
}

} // namespace llvm::AIELoopUtils
