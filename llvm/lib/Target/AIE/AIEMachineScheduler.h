//===- AIEMachineScheduler.h - Custom AIE MI scheduler ----------*- C++ -*-===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2023-2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//
//
// Custom AIE MI scheduler.
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIB_TARGET_AIE_AIEMACHINESCHEDULER_H
#define LLVM_LIB_TARGET_AIE_AIEMACHINESCHEDULER_H

#include "AIEHazardRecognizer.h"
#include "AIEInterBlockScheduling.h"
#include "AIEPostPipeliner.h"
#include "AIESlotStatistics.h"
#include "llvm/ADT/DenseMap.h"
#include "llvm/CodeGen/MachineBasicBlock.h"
#include "llvm/CodeGen/MachineScheduler.h"
#include "llvm/CodeGen/ScheduleDFS.h"

namespace llvm {

using BlockState = AIE::BlockState;
using BlockType = AIE::BlockType;
using Region = AIE::Region;

namespace AIE {
std::vector<AIE::MachineBundle> computeAndFinalizeBundles(SchedBoundary &Zone);
} // namespace AIE

/// A MachineSchedStrategy implementation for AIE post RA scheduling.
class AIEPostRASchedStrategy : public PostGenericScheduler {
  /// Maintain the state of interblock/loop-aware scheduling
  AIE::InterBlockScheduling InterBlock;

  /// The slot demand of the free instructions of the current region that is
  /// not scheduled yet.
  AIE::SlotDemandTracker SlotDemand;

public:
  AIEPostRASchedStrategy(const MachineSchedContext *C);

  /// Called after each region entry.
  void initialize(ScheduleDAGMI *Dag) override;

  void initPolicy(MachineBasicBlock::iterator Begin,
                  MachineBasicBlock::iterator End,
                  unsigned NumRegionInstrs) override;

  /// Decides which zone to schedule from, and pick a node from it.
  /// As a consequence, this can change the value of \p IsTopDown.
  /// This may also bump the cycle until a instruction is ready to be issued.
  SUnit *pickNodeAndCycle(bool &IsTopNode,
                          std::optional<unsigned> &BotEmissionCycle) override;

  bool isAvailableNode(SUnit &SU, SchedBoundary &Zone,
                       bool VerifyReadyCycle) override;

  /// Called after an SU is picked and its instruction re-inserted in the BB.
  /// This essentially updates the node's ReadyCycle to CurCycle, and notifies
  /// the HazardRecognizer of the newly-emitted instruction.
  void schedNode(SUnit *SU, bool IsTopNode) override;

  void enterFunction(MachineFunction *MF) override;
  void leaveFunction() override;

  void enterMBB(MachineBasicBlock *MBB) override;
  void leaveMBB() override;
  void enterRegion(MachineBasicBlock *BB, MachineBasicBlock::iterator Begin,
                   MachineBasicBlock::iterator End, unsigned RegionInstrs);
  void leaveRegion(const SUnit &ExitSU);

  /// We build the graph ourselves from the (original) semantical order
  void buildGraph(ScheduleDAGMI &DAG, AAResults *AA,
                  RegPressureTracker *RPTracker, PressureDiffs *PDiffs,
                  LiveIntervals *LIS, bool TrackLaneMasks) override;

  /// Adds a SUnit for the given fixed instruction
  /// \param IsTop Whether MI is fixed at the top or bottom of the region
  SUnit &addFixedSUnit(MachineInstr &MI, bool IsTop);

  /// Whether \p SU is fixed in a specific cycle of the given zone.
  bool isFixedSU(const SUnit &SU, bool IsTop) const;

  /// Whether \p SU is free to be scheduled anywhere in the region.
  /// (modulo dependencies and resource conflicts)
  bool isFreeSU(const SUnit &SU) const;

  /// Explicitly process regions backwards. The first scheduled region in
  /// a block connects with successors.
  bool doMBBSchedRegionsTopDown() const override { return false; }

  /// Initialize Bot scoreboard by replaying all Bundles from the
  /// successor blocks of CurBB for InterBlock scheduling
  /// Populate the Bot scoreboard from scheduled successors.
  /// Only applicable for bottom regions with known successors; all other
  /// cases are handled conservatively.
  void initializeBotScoreBoard();

  void initializeTopScoreBoard();

  /// Seed the slot demand of \p Reg and hand it to the hazard recognizers.
  void initSlotDemand(const BlockState &BS, const Region &Reg);

  MachineBasicBlock *nextBlock() override;

  // Return the current block
  MachineBasicBlock *getCurMBB() const { return CurMBB; }

  const AIE::InterBlockScheduling &getInterBlock() const { return InterBlock; }
  AIE::InterBlockScheduling &getInterBlock() { return InterBlock; }

  AIEAlternateDescriptors &getSelectedAltDescs() {
    return InterBlock.getSelectedAltDescs();
  }

protected:
  /// Apply a set of heuristics to a new candidate for PostRA scheduling.
  ///
  /// \param Cand provides the policy and current best candidate.
  /// \param TryCand refers to the next SUnit candidate, otherwise
  /// uninitialized.
  /// \return \c true if TryCand is better than Cand (Reason is
  /// NOT NoCand)
  bool tryCandidate(SchedCandidate &Cand, SchedCandidate &TryCand) override;

  /// Returns the current zone to be used for scheduling.
  /// The zone may be switched at any moment when scheduling a region, e.g.
  ///  - Scheduling from Top might give better results
  ///  - Scheduling from Bot might be required to schedule a node exactly
  ///    5 cycles before the end of the region.
  /// See \p pickNode()
  SchedBoundary &getSchedZone() { return IsTopDown ? Top : Bot; }

  /// Maximum (absolute) distance between the current cycle and the emission
  /// cycle of instructions to be scheduled.
  int getMaxDeltaCycles(const SchedBoundary &Zone) const;

  /// Return the next "fixed" instruction to place down.
  SUnit *getNextUnscheduledFixedInstr(const SchedBoundary &Zone) const;

  /// SU numbers for fixed instructions.
  /// "top" fixed SUnits belong in [FirstTopFixedSU,FirstBotFixedSU)
  /// "bot" fixed SUnits belong in [FirstBotFixedSU,LastBotFixedSU]
  std::optional<unsigned> FirstTopFixedSU;
  std::optional<unsigned> FirstBotFixedSU;
  std::optional<unsigned> LastBotFixedSU;

  /// Keeps track of the current zone used for scheduling. See getSchedZone().
  bool IsTopDown = true;

  /// When true, the delay slot instruction was allowed to be scheduled in the
  /// top-down phase (because top-fixed bundles are present).  After scheduling,
  /// fixupDelaySlotPosition() will reposition it correctly.
  bool PersistentTopDown = false;

  MachineBasicBlock *CurMBB = nullptr;
  MachineBasicBlock::iterator RegionBegin = nullptr;
  MachineBasicBlock::iterator RegionEnd = nullptr;

  /// Minimum number of cycles to be scheduled bottom-up in the current region.
  unsigned RegionBottomUpCycles = 0;

  /// The minimum number of cycles that should be scheduled in top-down
  /// direction in the current region. This is related to the quantity of top
  /// fixed bundles.
  unsigned RegionTopDownCycles = 0;

  /// Materialize "multi-opcode" instructions into the option that was selected
  /// at schedule time. See AIEHazardRecognizer::getSelectedAltOpcode().
  void materializeMultiOpcodeInstrs();

  /// Returns true if, when "concatenated", the Top and Bot zone have resource
  /// conflicts or timing issues.
  bool checkInterZoneConflicts(
      const std::vector<AIE::MachineBundle> &BotBundles) const;

  /// Identify and fix issues in the scheduling region by inserting NOPs.
  /// In particular, this makes sure no instructions are in flight when leaving
  /// the region, and that the Top and Bot zones can be safely "concatenated".
  /// See checkInterZoneConflicts().
  void handleRegionConflicts(const SUnit &ExitSU,
                             std::vector<AIE::MachineBundle> &TopBundles,
                             const std::vector<AIE::MachineBundle> &BotBundles);

  // After scheduling a block, fill in nops, apply bundling, etc.
  void commitBlockSchedule(MachineBasicBlock *BB);

  /// After top-down scheduling of a region that contains a delay slot
  /// instruction, fix up its position in the bundle sequence so that exactly
  /// NumDelaySlots bundles follow it.
  ///
  /// If the branch ended up too early (too many bundles after it), we try to
  /// move it down toward the end, checking for resource hazards at each step.
  /// If moving is not possible, we fall back to appending empty (NOP) bundles
  /// at the end.  If the branch ended up too late (too few bundles after it),
  /// we simply append the missing empty bundles.
  void fixupDelaySlotPosition(std::vector<AIE::MachineBundle> &TopBundles,
                              std::vector<AIE::MachineBundle> &BotBundles,
                              MachineInstr *BranchMI, unsigned NumDelaySlots);

  // This function returns true when it is impossible to continue with top-down
  // without entering an infinite loop because the only remaining instructions
  // cannot be scheduled in the top zone.
  bool mustSwitchToBottomUp();

  // Verify whether a Scheduling Unit (SU) can be scheduled in a particular
  // zone.
  bool doesNotProgressInZone(const SchedBoundary &Zone, const SUnit &SU) const;

  /// Largest latency an instruction inherits from an edge out of a predecessor
  /// block, keyed by instruction. Always strictly positive. Cleared for every
  /// region, but only populated for the top region, by
  /// computeIncomingInterBlockLatencies().
  DenseMap<const MachineInstr *, int> IncomingInterBlockLatency;

  /// Populate IncomingInterBlockLatency for the current region.
  ///
  /// A node whose operands are all produced outside the region has depth 0,
  /// so the bottom-zone heuristics rank it as pure slack and schedule it last,
  /// which pushes it to the top of the block. That placement is not free: the
  /// predecessor then has to pad the producer's latency with NOPs. Recording
  /// the incoming latency lets getInterBlockDepth() rank such a node by the
  /// whole chain instead of truncating it at the block boundary.
  ///
  /// The latencies themselves come from
  /// InterBlockScheduling::getIncomingLatencies(). Here they are restricted to
  /// the nodes of the region that have no predecessor of their own, since any
  /// other node already carries the incoming chain in its depth.
  void computeIncomingInterBlockLatencies();

  /// Depth of \p SU extended with the part of its dependence chain that lies
  /// in a predecessor block. Equal to SU.getDepth() for every node that has a
  /// predecessor inside the region.
  int getInterBlockDepth(const SUnit &SU) const;

private:
  /// This flag is set for the first processed region of a basic block. We force
  /// this to be the bottom one, i.e. the one which connects to successor
  /// blocks whose entry state we're going to propagate
  bool IsBottomRegion = false;
};

/// A MachineSchedStrategy implementation for AIE pre-RA scheduling.
class AIEPreRASchedStrategy : public GenericScheduler {
public:
  AIEPreRASchedStrategy(const MachineSchedContext *C) : GenericScheduler(C) {}

  void buildGraph(ScheduleDAGMI &DAG, AAResults *AA,
                  RegPressureTracker *RPTracker = nullptr,
                  PressureDiffs *PDiffs = nullptr, LiveIntervals *LIS = nullptr,
                  bool TrackLaneMasks = false) override;

  void initialize(ScheduleDAGMI *DAG) override;

  // We override to be able to skip the prescheduler for specific blocks
  MachineBasicBlock *nextBlock() override;

  void enterRegion(MachineBasicBlock *BB, MachineBasicBlock::iterator Begin,
                   MachineBasicBlock::iterator End, unsigned RegionInstrs);
  void leaveRegion(const SUnit &ExitSU);

  bool isAvailableNode(SUnit &SU, SchedBoundary &Zone,
                       bool VerifyReadyCycle) override;

  AIEAlternateDescriptors &getSelectedAltDescs() { return SelectedAltDescs; }

protected:
  /// Whether \p DelayedSU can be safely delayed without forming a cycle
  /// of SUs delaying each other indefinitely.
  bool canBeDelayed(const SUnit &DelayedSU, const SUnit &Delayer) const;

  /// Apply a set of heuristics to a new candidate for scheduling.
  ///
  /// \param Cand provides the policy and current best candidate.
  /// \param TryCand refers to the next SUnit candidate, otherwise
  /// uninitialized.
  /// \return \c true if TryCand is better than Cand (Reason is
  /// NOT NoCand)
  bool tryCandidate(SchedCandidate &Cand, SchedCandidate &TryCand,
                    SchedBoundary *Zone) const override;

private:
  MachineBasicBlock *CurMBB = nullptr;
  MachineBasicBlock::iterator RegionBegin = nullptr;
  MachineBasicBlock::iterator RegionEnd = nullptr;

  /// Keeps track of SUs that have been delayed, waiting on another
  /// pressure-reducing SU to be scheduled first.
  /// SUDelayerMap[0] = 2 means that SU(0) is waiting on SU(2).
  std::vector<unsigned> SUDelayerMap;

  std::vector<unsigned> PSetThresholds;

  /// Pressure sets whose limit the region exceeds in its original order.
  /// Sets whose threshold collapses to 0 and sets that the target asks to
  /// ignore (TargetRegisterInfo::getIgnoreRegPressureSets) are left out.
  BitVector ExcessPSets;

  // Subtree heuristic: in a region exceeding a register limit, finish the DFS
  // subtrees of the DAG (e.g. independent reduction chains) one at a time, in
  // an order that ends the live ranges of excess registers early.

  /// How scheduling an SU (bottom-up) opens live ranges of excess registers.
  /// Lower is better.
  enum SubtreeRank : unsigned {
    /// Does not bring an excess pressure set near its limit.
    NotCritical,
    /// Ends the live range of an excess register it defines, i.e. continues
    /// a subtree, like the next step of a reduction chain.
    ContinuesSubtree,
    /// Starts a subtree with an excess live-in that is already live:
    /// completing the subtree lets the def of that live-in end its range.
    StartsSubtreeWithLiveInput,
    /// Starts a subtree without excess live-ins.
    StartsIndependentSubtree,
    /// Starts a subtree whose excess live-ins are also read by other
    /// subtrees, so they stay live until those are scheduled too.
    StartsSubtreeWithSharedInput,
  };

  /// An excess register that a subtree reads but another subtree defines.
  struct SubtreeLiveIn {
    Register Reg;
    /// Whether nodes outside of the subtree also read Reg.
    bool IsShared;
  };

  bool UseSubtreeHeuristic = false;

  /// DFS subtrees of the current region, when UseSubtreeHeuristic is set.
  std::unique_ptr<SchedDFSResult> SubtreeDFS;

  /// Excess live-ins of each DFS subtree, indexed by subtree ID.
  std::vector<SmallVector<SubtreeLiveIn, 2>> SubtreeLiveIns;

  /// Decide whether the subtree heuristic applies to the current region, and
  /// if so, compute the DFS subtrees and their live-ins.
  void initSubtreeHeuristic();

  /// Fill SubtreeLiveIns from the DFS subtrees of the current region.
  void computeSubtreeLiveIns();

  /// Whether virtual register \p Reg contributes to an excess pressure set.
  bool isExcessReg(Register Reg) const;

  /// The excess pressure sets that scheduling \p SU brings within
  /// aie-premisched-near-critical-regs registers of their limit.
  SmallVector<unsigned, 4> getNearLimitPSets(const SUnit &SU) const;

  /// Whether scheduling \p SU brings an excess pressure set near its limit.
  bool isNearExcessLimit(const SUnit &SU) const {
    return !getNearLimitPSets(SU).empty();
  }

  /// Whether scheduling \p Node ends the live range of a register in one of
  /// \p PSets without increasing the pressure of that set.
  bool endsLiveRangeIn(const SUnit &Node, ArrayRef<unsigned> PSets) const;

  SubtreeRank getSubtreeRank(const SUnit &SU) const;

  /// Name of \p Rank, for debug output.
  static StringRef getSubtreeRankName(SubtreeRank Rank);

  /// Find a node in \p Nodes that \p SU, of subtree rank \p Rank, can wait
  /// for: one with a better rank that also raises excess pressure, or one that
  /// ends a live range in a pressure set that \p SU brings near its limit.
  const SUnit *findBetterRankedNode(const SUnit &SU, SubtreeRank Rank,
                                    ArrayRef<SUnit *> Nodes) const;

  AIEAlternateDescriptors SelectedAltDescs;
};

/// An extension to ScheduleDAGMI that provides callbacks on region entry/exit
/// to the HazardRecognizer, and forces scheduling of single-instruction
/// regions.
class AIEScheduleDAGMI final : public ScheduleDAGMI {
public:
  AIEScheduleDAGMI(MachineSchedContext *C,
                   std::unique_ptr<MachineSchedStrategy> S,
                   bool RemoveKillFlags)
      : ScheduleDAGMI(C, std::move(S), RemoveKillFlags) {
    // An empty dedicated loop exit can still need cycles for the latencies
    // that flow through it.
    ScheduleEmptyBlocks = true;
  }

  void enterRegion(MachineBasicBlock *BB, MachineBasicBlock::iterator Begin,
                   MachineBasicBlock::iterator End,
                   unsigned RegionInstrs) override;

  void exitRegion() override;

  void finalizeSchedule() override;
  void recordDbgInstrs(const Region &CurrentRegion);

  // We override the default schedule method in order to perform PostRASWP
  void schedule() override;

  // Give dag mutators access to the scheduler state
  AIEPostRASchedStrategy *getSchedImpl() const;

protected:
  void releasePred(SUnit *SU, SDep *PredEdge) override;
  void releaseSucc(SUnit *SU, SDep *SuccEdge) override;
};

/// Similar to AIEScheduleDAGMI but for ScheduleDAGMILive.
class AIEScheduleDAGMILive final : public ScheduleDAGMILive {
public:
  using ScheduleDAGMILive::ScheduleDAGMILive;

  void enterRegion(MachineBasicBlock *BB, MachineBasicBlock::iterator Begin,
                   MachineBasicBlock::iterator End,
                   unsigned RegionInstrs) override;

  void exitRegion() override;

  // Give dag mutators access to the scheduler state
  AIEPreRASchedStrategy *getSchedImpl() const;
};

} // end namespace llvm

#endif // LLVM_LIB_TARGET_AIE_AIEMACHINESCHEDULER_H
