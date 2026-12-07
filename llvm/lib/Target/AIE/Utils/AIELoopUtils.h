//===-- AIELoopUtils.h ----------------------------------------------------===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2024-2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//
//
// This file contains helper functions to handle loops and its metadata.
//
//===----------------------------------------------------------------------===//
#ifndef LLVM_LIB_TARGET_AIE_UTILS_AIELOOPUTILS_H
#define LLVM_LIB_TARGET_AIE_UTILS_AIELOOPUTILS_H

#include "llvm/Analysis/LoopInfo.h"
#include "llvm/CodeGen/MachineLoopInfo.h"

namespace llvm {
struct AIEBaseInstrInfo;
class MachineBasicBlock;
} // namespace llvm

namespace llvm::AIELoopUtils {

class IterationCountRange {
public:
  IterationCountRange() = default;
  IterationCountRange(std::optional<int64_t> Min, std::optional<int64_t> Max)
      : Min(Min), Max(Max) {}

  std::optional<int64_t> getMin() const { return Min; }
  std::optional<int64_t> getMax() const { return Max; }

  std::optional<int64_t> getExact() const {
    if (Min == Max)
      return Min;
    return std::nullopt;
  }

  std::optional<int64_t> getPositiveMax() const {
    return Max && *Max > 0 && (!Min || *Min <= *Max) ? Max : std::nullopt;
  }

private:
  std::optional<int64_t> Min;
  std::optional<int64_t> Max;
};

/// Parse an llvm.loop.itercount.range metadata entry. A node that is not one,
/// or that carries non-constant bounds, yields a range with neither bound set.
IterationCountRange parseIterationCountRange(const MDNode &Metadata);

/// Get the LoopID from a single block loop or nullptr
const MDNode *getLoopID(const MachineBasicBlock &LoopBlock);

/// Single source for the iteration counts of \p LoopBlock: the declared range
/// with -aie-loop-min-tripcount applied to its minimum.
///
/// Restricted to single-block loops. Prologue and epilogue blocks cloned by
/// the modulo scheduler share the kernel's underlying IR block, so they would
/// otherwise inherit counts that say nothing about the block at hand.
IterationCountRange getIterationCountRange(const MachineBasicBlock &LoopBlock);

/// Return the declared minimum iteration count of \p LoopBlock, raised to at
/// least -aie-loop-min-tripcount when the flag is larger but never reduced
/// below the declared value. Yields nothing for a block that is not a
/// single-block loop, which is where the backedge and the metadata meet.
std::optional<int64_t> getMinTripCount(const MachineBasicBlock &LoopBlock);

/// Return a positive finite upper bound on the iterations of \p LoopBlock.
std::optional<int64_t>
getIterationUpperBound(const MachineBasicBlock &LoopBlock);

/// Return how many times \p LoopBlock itself executes, when that is exactly
/// known.
std::optional<int64_t> getExactTripCount(const MachineBasicBlock &LoopBlock,
                                         const AIEBaseInstrInfo &TII);

bool hasIIPragma(const MachineBasicBlock &LoopBlock);

/// Loop-hint key the outer-loop pipeliner stamps on a loop it pipelined, and
/// that isOuterLoopPipelined() tests for. Single source for both sides.
constexpr StringLiteral OuterLoopPipelinedKey{
    "llvm.loop.hint.aie_outerloop_pipeliner_success"};

/// Loop-hint key the outer-loop pipeliner additionally stamps when its final
/// stage-0 prefetch is speculative.
constexpr StringLiteral OuterLoopSpeculativeKey{
    "llvm.loop.hint.aie_outerloop_pipeliner_speculative"};

/// Pipelining mode used by the outer-loop pipeliner.
enum class OLPPeelMode { PeelLast, PeelFirst };

/// Loop-hint key recording which pipelining mode was used.
constexpr StringLiteral OuterLoopPeelModeKey{
    "llvm.loop.hint.aie_outerloop_pipeliner_peel_mode"};

/// Returns the peel mode string for embedding in loop metadata.
inline StringRef peelModeString(OLPPeelMode Mode) {
  return Mode == OLPPeelMode::PeelFirst ? "first" : "last";
}

bool isOuterLoopPipelined(const MachineBasicBlock &LoopLatch);

/// Loop-hint key that requests AIE loop versioning. It is the user-facing hint
/// (set via pragma) and is consumed by the IR versioning pass, which strips it
/// from both copies of a loop it versions. A loop the pass declines to version
/// keeps the hint.
constexpr StringLiteral LoopVersioningHintKey =
    "llvm.loop.hint.aie-loop-versioning";

/// Loop-hint key that marks an already-versioned loop. It is set by the IR
/// versioning pass on the pipelined (high-trip-count) copy and consumed by
/// both pipeliners. Kept separate from LoopVersioningHintKey so a second run
/// of the versioning pass does not re-version an already-versioned loop.
constexpr StringLiteral LoopVersionedHintKey =
    "llvm.loop.hint.aie-loop-versioned";

/// Loop-hint key that marks the verbatim (low-trip-count) copy of a versioned
/// loop. Only the IR versioning pass reads it, so that a later run leaves the
/// fallback alone. Deliberately distinct from LoopVersionedHintKey: that one
/// lifts a pipeliner's minimum trip-count requirement, which is only
/// safe for the copy the runtime guard protects.
constexpr StringLiteral LoopVersionFallbackHintKey =
    "llvm.loop.hint.aie-loop-version-fallback";

/// True when \p LoopBlock carries LoopVersionedHintKey, marking it as the
/// pipelined (high-trip-count) copy of a versioned loop. Note this is the
/// marker, not the LoopVersioningHintKey request the IR pass consumes.
bool isLoopVersioned(const MachineBasicBlock &LoopBlock);

/// Loop-hint key that forces the pre-RA MachinePipeliner on a loop when
/// -aie-enable-prepipeliner is false. Does not override pipeline(disable) or
/// -aie-force-postpipeliner.
constexpr StringLiteral ForcePrePipelinerHintKey{
    "llvm.loop.hint.aie-force-prepipeliner"};

/// True when \p LoopBlock carries ForcePrePipelinerHintKey with a non-zero
/// integer.
bool isPrePipelinerForced(const MachineBasicBlock &LoopBlock);

/// Loop-hint key that always skips the pre-RA MachineScheduler on a
/// single-block loop, regardless of -aie-presched-follows-skip-pipeliner.
constexpr StringLiteral DisablePreSchedulerHintKey{
    "llvm.loop.hint.aie-disable-prescheduler"};

/// True when \p LoopBlock carries DisablePreSchedulerHintKey with a non-zero
/// integer.
bool isPreSchedulerDisabled(const MachineBasicBlock &LoopBlock);

/// Returns true if this is a loop latch that has a pipeliner disable pragma,
/// none otherwise.
std::optional<bool> getPipelinerDisabled(const MachineBasicBlock &LoopBlock);

/// True when the pre-RA MachinePipeliner is allowed for \p LoopBlock.
/// False when pipeline(disable) is set, -aie-force-postpipeliner is on, or
/// -aie-enable-prepipeliner is false without ForcePrePipelinerHintKey.
/// pipeline(disable) and -aie-force-postpipeliner win over the force hint.
bool isPrePipeliningAllowed(const MachineBasicBlock &LoopBlock);

/// True when the pre-RA MachineScheduler should skip \p MBB.
/// Only single-block loops are ever skipped. True for
/// DisablePreSchedulerHintKey, or when -aie-presched-follows-skip-pipeliner is
/// on and pre-pipelining is not allowed.
bool shouldSkipPreScheduling(const MachineBasicBlock &MBB);

/// Check that the single block loop represented by LoopBlock has a fallthrough
/// preheader. Return the preheader if true, nullptr otherwise
MachineBasicBlock *
getDedicatedFallThroughPreheader(const MachineBasicBlock &LoopBlock);

/// Find the block guarding \p Preheader: its single predecessor, which must
/// branch two ways. Returns nullptr if that shape does not hold, so callers
/// fail closed instead of acting on an unrelated block. For a versioned loop
/// this is the block holding the trip-count guard.
MachineBasicBlock *getGuardBlock(const MachineBasicBlock &Preheader);

/// The threshold placeholder of \p GuardBlock, or nullptr if the block does
/// not hold exactly one. A guard block holds a single placeholder: the IR
/// versioning pass emits one per versioned loop and the pseudo is
/// isNotDuplicable, so several of them mean an earlier pass merged two guards.
/// See PseudoLoopVersionThreshold for why scanning the guard block alone is
/// sufficient.
MachineInstr *findVersionThreshold(MachineBasicBlock &GuardBlock,
                                   const AIEBaseInstrInfo &TII);

// get all the Machine Basic Blocks (MBBs) that contain a Single Block Loop,
// which is defined by having 2 Successors, where one of the succesors, is the
// MBB itself.
SmallVector<const MachineBasicBlock *, 4>
getSingleBlockLoopMBBs(const MachineFunction &MF);

/// Non-const overload: returns mutable single-MBB loop blocks.
SmallVector<MachineBasicBlock *, 4> getSingleBlockLoopMBBs(MachineFunction &MF);

/// Check if this block is a single block loop.
bool isSingleMBBLoop(const MachineBasicBlock *MBB);

/// Considering that MBB has a single predecessor that is a loop
/// and also layout predecessor, return it.
/// Note: this function should be used only with single MBB loops.
MachineBasicBlock *getLoopPredecessor(const MachineBasicBlock &EpilogueMBB);

/// Extract the string key (operand 0) from a metadata entry node.
/// Returns nullopt if operand 0 is missing or not an MDString.
std::optional<StringRef> getMetadataKey(const MDNode &MD);

/// Extract an integer value (operand 1) from a metadata entry node.
/// Returns nullopt if operand 1 is missing or not a ConstantInt.
std::optional<int64_t> getMetadataIntValue(const MDNode &MD);

/// Extract a string value (operand 1) from a metadata entry node.
/// Returns nullopt if operand 1 is missing or not an MDString.
std::optional<StringRef> getMetadataStringValue(const MDNode &MD);

/// Return all valid metadata entry nodes from a loop metadata node.
/// Handles null LoopID (returns empty), validates the LoopID structure,
/// and filters out non-MDNode operands.
SmallVector<const MDNode *, 4> getLoopMetadataEntries(const MDNode *LoopID);

std::optional<const MDNode *> getLoopMetadata(const MDNode *LoopID,
                                              const StringRef Name);

/// Extract a boolean value (i64 0/1) from the named loop metadata entry.
std::optional<bool> getLoopHintBool(const MDNode *LoopID, StringRef Key);
std::optional<bool> getLoopHintBool(const MachineBasicBlock &MBB,
                                    StringRef Key);

/// Extract an integer value (i64) from the named loop metadata entry.
std::optional<int64_t> getLoopHintInt(const MDNode *LoopID, StringRef Key);
std::optional<int64_t> getLoopHintInt(const MachineBasicBlock &MBB,
                                      StringRef Key);

/// Extract a string value (MDString) from the named loop metadata entry.
std::optional<StringRef> getLoopHintString(const MDNode *LoopID, StringRef Key);
std::optional<StringRef> getLoopHintString(const MachineBasicBlock &MBB,
                                           StringRef Key);

// Returns true if the loop has an unroll(full) pragma.
bool hasUnrollFullPragma(const MDNode *LoopID);

// Returns true if the loop has an unroll(enable) pragma. This metadata is used
// for both "#pragma unroll" and "#pragma clang loop unroll(enable)" directives.
bool hasUnrollEnablePragma(const MDNode *LoopID);

// Returns true if the loop has an unroll x pragma.
bool hasUnrollCountPragma(const MDNode *LoopID);

bool hasUnrollPragma(const Loop *L);

/// For a single-MBB loop, return its unique prologue (non-loop predecessor)
/// and epilogue (non-loop successor). Either may be nullptr if the loop has
/// no non-loop predecessor or successor (e.g. entry-block loops).
/// Asserts uniqueness if a prologue or epilogue does exist.
std::pair<MachineBasicBlock *, MachineBasicBlock *>
findPrologueEpilogue(const MachineBasicBlock &LoopBB);

/// Check whether a loop block was software-pipelined by the MachinePipeliner.
/// Uses the stage count the pipeliner recorded for its kernel. Failing that,
/// for a ZOL, scans non-loop predecessors for the lowered LoopStart whose
/// trip-count adjustment encodes the stage count: Adj == -(NS - 1) for an
/// NS-stage pipelined loop. Adj == 0 means the loop was not software-pipelined.
/// \return The number of stages (NS) if pipelined, std::nullopt otherwise.
std::optional<unsigned> getSWPStageCount(const MachineBasicBlock &LoopBB,
                                         const AIEBaseInstrInfo &TII);

/// Returns true if the loop was pipelined with speculative last iteration.
/// In speculative mode, there's no separate peeled-iteration region.
bool isOuterLoopSpeculative(const MachineBasicBlock &LoopLatch);

/// Returns the peel mode recorded in the loop metadata, or nullopt if there is
/// none or it names no known mode.
std::optional<OLPPeelMode>
getOuterLoopPeelMode(const MachineBasicBlock &LoopLatch);

/// Structure representing an outer-loop-pipelined loop at MIR level.
/// Built from the outer loop latch that has the OLP success marker.
///
/// Peel-last mode (default) creates this CFG:
///
///   [OuterPreheader] -> [SteadyTop] -> [SteadyInner] -> [SteadyBottom]
///                            ^                               |
///                            |_______________________________|
///                                         |
///                                         v
///                       [PeeledIterTop] -> [PeeledIterInner]
///                            -> [PeeledIterBottom] -> [ExitBlock]
///
/// Peel-first mode creates this CFG:
///
///   [OuterPreheader] -> [PeeledIterTop] -> [PeeledIterInner]
///                            -> [PeeledIterBottom]
///                                    |
///                                    v
///                       [SteadyTop] -> [SteadyInner] -> [SteadyBottom]
///                            ^                               |
///                            |_______________________________|
///                                         |
///                                         v
///                                   [ExitBlock]
///
/// In speculative mode (peel-last only), there is no peeled iteration
/// region; only the steady-state loop is populated.
///
/// The SteadyInner and PeeledIterInner are the sibling inner loops that
/// execute the same code but may have different register allocations.
struct OuterLoopStructure {
  /// Block before the first peeled iteration.
  /// In peel-last mode this is the predecessor of SteadyTop (the stage-0
  /// preheader block). In peel-first mode this is the single predecessor of
  /// PeeledIterTop (the true entry before the first-iteration prologue), or
  /// null if PeeledIterTop has several; it is then not a predecessor of
  /// SteadyTop (see isFirstIterationPeeled()).
  MachineBasicBlock *OuterPreheader = nullptr;

  /// First block inside the steady-state loop.
  MachineBasicBlock *SteadyTop = nullptr;
  /// The steady inner loop body.
  MachineBasicBlock *SteadyInner = nullptr;
  /// The outer loop latch (carries the OLP metadata).
  MachineBasicBlock *SteadyBottom = nullptr;

  /// First block of the peeled iteration region.
  MachineBasicBlock *PeeledIterTop = nullptr;
  /// The peeled iteration inner loop body.
  MachineBasicBlock *PeeledIterInner = nullptr;
  /// Last block of the peeled iteration region.
  MachineBasicBlock *PeeledIterBottom = nullptr;

  /// Block reached after the steady loop exits.
  /// In peel-last mode this is the successor of PeeledIterBottom.
  /// In peel-first mode this is the epilogue block after the steady latch.
  MachineBasicBlock *ExitBlock = nullptr;

  /// Peel mode used by the pipeliner.
  OLPPeelMode PeelMode = OLPPeelMode::PeelLast;

  /// True if speculative mode (no peeled iteration region).
  bool Speculative = false;

  /// Returns true if this has a peeled iteration region (non-speculative).
  bool hasPeeledIterRegion() const { return !Speculative; }

  /// Returns true when the OLP structure is safe for sibling loop merging.
  /// Requires a non-speculative layout with a peeled iteration region and
  /// validates:
  ///  - P (OuterPreheader) exists, has exactly one successor, and is not
  ///    itself a loop block.
  ///  - ST's predecessors are exactly {P, SB} (entry + back-edge).
  ///  - PT's only predecessor is SB.
  ///  - All blocks are laid out consecutively (each is the layout successor
  ///    of the previous one).
  /// Peel-first structures are not supported.
  bool isSafeToRotate() const;

  /// Returns true if the first iteration was peeled (peel-first mode).
  bool isFirstIterationPeeled() const {
    return !Speculative && PeelMode == OLPPeelMode::PeelFirst;
  }

  /// Try to build the structure from an outer loop latch that has OLP metadata.
  /// For speculative loops, only the steady-state region is populated and
  /// Speculative is set to true. Returns nullopt if the CFG doesn't match
  /// the expected OLP pattern.
  static std::optional<OuterLoopStructure>
  tryBuildFrom(MachineBasicBlock &OuterLatch);

  /// Return true if both inner loops have matching instruction structure.
  /// This is a basic check comparing instruction count and opcodes only.
  /// Does NOT verify registers or bundles - intended for use before the
  /// post-machine scheduler when these may still differ between loops.
  /// Only valid when hasPeeledIterRegion() is true.
  bool hasMatchingInnerLoops() const;
};

} // namespace llvm::AIELoopUtils

#endif
