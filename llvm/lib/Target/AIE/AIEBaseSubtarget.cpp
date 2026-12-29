//===-- AIEBaseSubtarget.cpp - AIE Base Subtarget Information -------------===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2023-2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//
//
// This file implements the AIE base subclass of TargetSubtargetInfo.
//
//===----------------------------------------------------------------------===//

#include "AIEBaseSubtarget.h"
#include "AIE.h"
#include "AIEBaseRegisterInfo.h"
#include "AIEIndexRegisterAnalysis.h"
#include "AIEInterBlockScheduling.h"
#include "AIEMachineFunctionInfo.h"
#include "AIEMachineScheduler.h"
#include "AIEMaxLatencyFinder.h"
#include "aie1/AIE1Subtarget.h"
#include "aie2p/AIE2PSubtarget.h"
#include "aie2ps/AIE2PSSubtarget.h"
#include "aie4/AIE4Subtarget.h"
#include "llvm/Analysis/AliasAnalysis.h"
#include "llvm/CodeGen/MachineInstr.h"
#include "llvm/CodeGen/MachineRegisterInfo.h"
#include "llvm/CodeGen/MachineScheduler.h"
#include "llvm/CodeGen/ScheduleDAG.h"
#include "llvm/CodeGen/ScheduleDAGInstrs.h"
#include "llvm/CodeGen/ScheduleDAGMutation.h"
#include "llvm/Support/Debug.h"

using namespace llvm;

static cl::opt<bool> EnableStrongCopyEdges(
    "aie-strong-copy-edges", cl::Hidden, cl::init(true),
    cl::desc("Enforces edges between COPY sources and other users of those "
             "sources to limit live range overlaps"));

static cl::opt<bool> EnableFuncArgCopyEdges(
    "aie-func-arg-copy-edges", cl::Hidden, cl::init(true),
    cl::desc("Add edges between function argument copies and instructions "
             "with scarce register class defs to prevent interference"));
static cl::opt<bool> EnablePreMISchedPropagateIncomingLatencies(
    "aie-premisched-propagate-incoming-latencies", cl::Hidden, cl::init(false),
    cl::desc(
        "Move input latency of copy-like instructions to their successors"));
static cl::opt<unsigned> RegPressureInstrPreMISchedThreshold(
    "aie-premisched-reg-pressure-instr-threshold", cl::Hidden, cl::init(0),
    cl::desc("Number of region instructions below which premisched should not "
             "track register pressure"));
static cl::opt<bool> EnablePipelinerSchedPropagateIncomingLatencies(
    "aie-pipeliner-propagate-incoming-latencies", cl::Hidden, cl::init(true),
    cl::desc(
        "Move input latency of copy-like instructions to their successors"));
static cl::opt<unsigned> IfConversionCritPathLimit(
    "aie-if-conv-critical-path-limit",
    cl::desc("Specify the critical path extension we accept for if conversion"),
    cl::init(10), cl::Hidden);
// The following options are also testing options
static cl::opt<bool> EnableWAWStickyRegisters(
    "aie-pipeliner-waw-sticky-registers", cl::Hidden, cl::init(true),
    cl::desc("Apply sticky registers WAW dependency removal"));

static cl::opt<bool> EnableRelaxedAccMatrixDeps(
    "aie-relaxed-acc-matrix-deps", cl::Hidden, cl::init(true),
    cl::desc("Remove false dependencies on accumulator matrix registers "
             "when symbolic index analysis proves disjoint element access"));

static cl::opt<bool> ForcePostPipeliner(
    "aie-force-postpipeliner",
    cl::desc(
        "Force using AIE's post-pipeliner instead of the MachinePipeliner"),
    cl::init(false), cl::Hidden);
// This is a debugging/testing option.

// aie-latency-margin defines the latency that will be given to ExitSU edges.
// If it is not set explicitly, it will be derived from the worst case latency
// of the instruction at the Src of the ExitSU edge. When set, it also
// overrides the latency that keeps a producer ahead of an SWP prologue.
static cl::opt<unsigned>
    UserLatencyMargin("aie-latency-margin", cl::Hidden, cl::init(0),
                      cl::desc("Define the latency on ExitSU edges"));

#define DEBUG_TYPE "aie-subtarget"

namespace {

SDep &getInverseEdge(const SUnit &SrcSU, const SDep &E, bool Backward) {
  SDep ReversedDep = E;
  ReversedDep.setSUnit(const_cast<SUnit *>(&SrcSU));
  SmallVector<SDep, 4> &InverseEdges =
      Backward ? E.getSUnit()->Preds : E.getSUnit()->Succs;
  for (SDep &PredEdge : InverseEdges) {
    if (PredEdge == ReversedDep)
      return PredEdge;
  }
  llvm_unreachable("No corresponding edge for the other direction.");
}
SDep &getForwardEdge(const SUnit &SrcSU, const SDep &E) {
  return getInverseEdge(SrcSU, E, /*Backward=*/false);
}
SDep &getBackwardEdge(const SUnit &SrcSU, const SDep &E) {
  return getInverseEdge(SrcSU, E, /*Backward=*/true);
}

} // namespace

void AIEBaseSubtarget::overrideSchedPolicy(MachineSchedPolicy &Policy,
                                           const SchedRegion &Region) const {
  // The default policy is to avoid tracking pressure for "small regions". For
  // AIE, it is critical to estimate the pressure everywhere, especially small
  // loops. Spills are very expensive.
  Policy.ShouldTrackPressure =
      Region.NumRegionInstrs >= RegPressureInstrPreMISchedThreshold;
}

const AIEBaseSubtarget &AIEBaseSubtarget::get(const MachineFunction &MF) {
  return static_cast<const AIEBaseSubtarget &>(MF.getSubtarget());
}

std::optional<Register>
AIEBaseSubtarget::getSpillGroupOriginal(const MachineFunction &MF,
                                        Register VirtReg) const {
  // The MFI is created lazily; if for some reason the MF has not allocated one
  // (e.g. very early in pipeline), there is nothing to look up.
  const auto *MFI = MF.getInfo<AIEMachineFunctionInfo>();
  if (!MFI)
    return std::nullopt;
  return MFI->getSpillGroupOriginal(VirtReg);
}

namespace {

// Set latency and declare height/depth dirty if it changes
// return whether anything changed
bool updatePredLatency(SDep &Dep, SUnit &SuccSU, int Latency) {
  if (Latency == Dep.getSignedLatency()) {
    return false;
  }

  // Change the dependence in both directions.
  getForwardEdge(SuccSU, Dep).setSignedLatency(Latency);
  Dep.setSignedLatency(Latency);
  SuccSU.setDepthDirty();
  Dep.getSUnit()->setHeightDirty();
  return true;
}

bool updateSuccLatency(SDep &SuccEdge, SUnit &PredSU, int Latency) {
  SDep &PredEdge = getBackwardEdge(PredSU, SuccEdge);
  return updatePredLatency(PredEdge, *SuccEdge.getSUnit(), Latency);
}

// Set the latency of ordering edges between memory operations and locks/DONE.
// The initial graph will have ordering edges induced by hasSideEffects of the
// locks/DONE.
class LockDelays : public ScheduleDAGMutation {
  AAResults *AARes = nullptr;

public:
  explicit LockDelays(AAResults *AA = nullptr) : AARes(AA) {}

  void apply(ScheduleDAGInstrs *DAG) override {
    const auto *TII = static_cast<const AIEBaseInstrInfo *>(DAG->TII);

    // Iterate over all the predecessors and successors of Lock instructions
    // to increase the edge latency.
    // Note that scalar streams are kept away from locks using
    // a reserved FuncUnit instead.  See AIE2Schedule.td
    // DONE is included here to enforce backward latencies (memory → DONE);
    // it should never appear as a predecessor of memory instructions.
    for (auto &SU : DAG->SUnits) {
      MachineInstr *MI = SU.getInstr();
      if (!MI || !(TII->isLock(MI->getOpcode()) ||
                   TII->getDoneLatency(MI->getOpcode()))) {
        continue;
      }
      auto OrdersWithMemOp = [&](const MachineInstr &LockOrDone,
                                 const MachineInstr &Mem) {
        if (!TII->isLock(LockOrDone.getOpcode()))
          return true;
        return TII->mayLockOrderWithMemOp(LockOrDone, Mem, AARes);
      };
      for (auto &PredEdge : SU.Preds) {
        MachineInstr *LdSt = PredEdge.getSUnit()->getInstr();
        if (PredEdge.getKind() != SDep::Order || !LdSt->mayLoadOrStore()) {
          continue;
        }
        if (!OrdersWithMemOp(*MI, *LdSt))
          continue;

        // Ensure the memory operation retires before the core stalls. The same
        // per-(memop, lock) delay backs the cross-block exit edge in
        // MaxLatencyFinder, so spacing is identical across an MBB border.
        std::optional<int> Delay = TII->getLockStallDelay(*MI, *LdSt);
        if (!Delay)
          continue;
        updatePredLatency(PredEdge, SU, *Delay);
      }
      // The inter-block DDG has no single MBB; it splices a predecessor
      // region (pre-boundary) with a successor region (post-boundary). Two
      // nodes are in the same region iff they sit on the same side of that
      // boundary. A plain single-region scheduler DAG has a real MBB and no
      // boundary, so its nodes are always same-region.
      const auto *InterBlockDAG =
          DAG->getBB() ? nullptr : static_cast<AIE::InterBlockEdges *>(DAG);
      for (auto &SuccEdge : SU.Succs) {
        MachineInstr *LdSt = SuccEdge.getSUnit()->getInstr();
        if (SuccEdge.getKind() != SDep::Order || !LdSt->mayLoadOrStore()) {
          continue;
        }
        const bool SameRegion =
            !InterBlockDAG ||
            InterBlockDAG->isPostBoundaryNode(&SU) ==
                InterBlockDAG->isPostBoundaryNode(SuccEdge.getSUnit());
        const bool DoneWithSameRegionLdSt =
            TII->getDoneLatency(MI->getOpcode()) && SameRegion;
        assert(!DoneWithSameRegionLdSt &&
               "DONE with a memory successor is not supported");
        // A DONE in a different region than its memory successor needs no
        // resume edge: the DONE -> region-end spacing is already provided by
        // the region-end exit edge, and the resume window is lock-only.
        if (TII->getDoneLatency(MI->getOpcode()))
          continue;
        if (!OrdersWithMemOp(*MI, *LdSt))
          continue;
        // Ensure the memory operation happens after the core resumes. The same
        // per-(lock, memop) delay backs the cross-block exit edge in
        // MaxLatencyFinder, so spacing is identical across an MBB border.
        std::optional<int> Delay = TII->getLockResumeDelay(*MI, *LdSt);
        if (!Delay)
          continue;
        updateSuccLatency(SuccEdge, SU, *Delay);
      }
    }
  }
};

#undef DEBUG_TYPE
#define DEBUG_TYPE "machine-scheduler"

class BiasDepth : public ScheduleDAGMutation {
  void apply(ScheduleDAGInstrs *DAG) override {
    auto *Sched = static_cast<AIEScheduleDAGMI *>(DAG)->getSchedImpl();
    const AIE::BlockState &BS =
        Sched->getInterBlock().getBlockState(DAG->getBB());

    // It's important to iterate in topological order over SUnits, because
    // all its successors will be marked as having a "dirty" depth.
    for (SUnit &SU : DAG->SUnits) {
      if (auto *It = BS.FixPoint.PerMIExtraDepth.find(SU.getInstr());
          It != BS.FixPoint.PerMIExtraDepth.end()) {
        unsigned NewDepth = std::max(0, int(SU.getDepth()) + It->second);
        SU.setDepthToAtLeast(NewDepth);
      }
    }
  };
};

/// Prevents the pre-scheduler from moving COPY instructions of function
/// argument physical registers past instructions that define virtual registers
/// in small (scarce) register classes overlapping with those physical
/// registers. Without this, the scheduler could create live range interferences
/// that the register allocator cannot resolve.
class FuncArgCopyEdges : public ScheduleDAGMutation {
  /// Return true if \p SU defines a virtual register in a small register class
  /// (at most 2 registers) that overlaps with \p PhysReg.
  static bool conflictsWithPhysReg(const MachineRegisterInfo &MRI,
                                   const TargetRegisterInfo *TRI,
                                   MCPhysReg PhysReg, const SUnit &SU) {
    return any_of(SU.getInstr()->defs(),
                  [&MRI, TRI, PhysReg](const MachineOperand &DefMO) {
                    if (!DefMO.isReg() || DefMO.getReg().isPhysical())
                      return false;
                    const TargetRegisterClass *RC =
                        MRI.getRegClass(DefMO.getReg());
                    // We target small register classes (at most 2 registers)
                    // that overlap with PhysReg. This covers singleton classes
                    // and composite classes like ePSRFLdF where p0 is a
                    // subregister of plfr0.
                    if (RC->getNumRegs() > 2)
                      return false;
                    for (MCPhysReg ClassReg : *RC) {
                      if (TRI->regsOverlap(ClassReg, PhysReg))
                        return true;
                    }
                    return false;
                  });
  }

  void apply(ScheduleDAGInstrs *DAG) override {
    const MachineRegisterInfo &MRI = DAG->MRI;
    const TargetRegisterInfo *TRI = MRI.getTargetRegisterInfo();
    MachineBasicBlock *MBB = DAG->getBB();

    // First pass: collect COPYs of live-in physical registers (func args).
    // There are typically very few of these (one per pointer/scalar argument).
    SmallVector<std::pair<SUnit *, MCPhysReg>> FuncArgCopies;
    SmallPtrSet<SUnit *, 8> FuncArgCopySUs;
    for (SUnit &SU : DAG->SUnits) {
      const MachineInstr &MI = *SU.getInstr();
      if (!MI.isCopy())
        continue;
      const MachineOperand &SrcMO = MI.getOperand(1);
      if (!SrcMO.isReg() || !SrcMO.getReg().isPhysical())
        continue;
      MCPhysReg PhysReg = SrcMO.getReg().asMCReg();
      if (!MBB->isLiveIn(PhysReg))
        continue;
      FuncArgCopies.emplace_back(&SU, PhysReg);
      FuncArgCopySUs.insert(&SU);
    }

    if (FuncArgCopies.empty())
      return;

    // Second pass: for each non-COPY SUnit, check if it has a def conflicting
    // with any of the collected function argument registers. This is O(N * K)
    // where K is the number of func-arg COPYs (typically very small).
    // We skip other func-arg COPYs: two COPYs of function arguments into
    // overlapping small register classes (e.g. ePS = {p0, p1}) would create
    // edges in both directions, forming a cycle.
    for (SUnit &SU : DAG->SUnits) {
      if (FuncArgCopySUs.contains(&SU))
        continue;
      for (auto &[CopySU, PhysReg] : FuncArgCopies) {
        if (!conflictsWithPhysReg(MRI, TRI, PhysReg, SU))
          continue;
        assert(DAG->canAddEdge(&SU, CopySU) &&
               "Unexpected cycle: func-arg COPY must be schedulable before "
               "the conflicting instruction");
        LLVM_DEBUG(dbgs() << "FuncArgCopyEdges: Adding edge from COPY of "
                          << printReg(PhysReg, TRI) << " to "
                          << *SU.getInstr());
        SDep Dep(CopySU, SDep::Artificial);
        Dep.setLatency(0);
        SU.addPred(Dep, /*Required=*/true);
      }
    }
  }
};

class RegionEndEdges : public ScheduleDAGMutation {
  void removeExitSUPreds(ScheduleDAGInstrs *DAG) {
    SUnit &ExitSU = DAG->ExitSU;
    SmallVector<SDep, 8> ToRemove;
    for (const SDep &Pred : ExitSU.Preds) {
      // Pin edges and the EntrySU edge from RegionStartEdges stay.
      if (Pred.isPin() || Pred.getSUnit() == &DAG->EntrySU)
        continue;
      ToRemove.push_back(Pred);
    }
    for (const SDep &Pred : ToRemove)
      ExitSU.removePred(Pred);
  }
  void apply(ScheduleDAGInstrs *DAG) override {
    AIE::MaxLatencyFinder MaxLatency(DAG);
    MachineBasicBlock *PrologueMBB = DAG->getBB();
    unsigned int ZOLBundlesCount = 0;

    // DDG mutations have no scheduler and no prologue, and every SUnit is free.
    AIEPostRASchedStrategy *Scheduler = nullptr;
    if (PrologueMBB)
      Scheduler = static_cast<AIEScheduleDAGMI *>(DAG)->getSchedImpl();

    auto IsFree = [Scheduler](const SUnit &SU) {
      return !Scheduler || Scheduler->isFreeSU(SU);
    };

    // Default edges to ExitSU are conservative, and can't be shrunk.
    // Remove and recompute them. Pin edges stay. TopFixed has no ExitSU edge
    // yet; the add-loop attaches remaining latency.
    removeExitSUPreds(DAG);

    const auto *TII = static_cast<const AIEBaseInstrInfo *>(DAG->TII);
    bool UserSetLatencyMargin = UserLatencyMargin.getNumOccurrences() > 0;

    for (SUnit &SU : DAG->SUnits) {
      const bool TopFixed =
          Scheduler && Scheduler->isFixedSU(SU, /*IsTop=*/true);
      if (!IsFree(SU) && !TopFixed)
        continue; // BotFixed position pins

      // A TopFixed ExitSU edge carries only remaining successor latency.
      if (TopFixed) {
        auto RemainingLatency = [&](MachineInstr &MI) {
          if (!MI.isBundle())
            return MaxLatency(MI);
          unsigned BundleLatency = 0;
          for (MachineInstr &BundledMI : bundled_instrs(MI))
            BundleLatency = std::max(BundleLatency, MaxLatency(BundledMI));
          return BundleLatency;
        };
        SDep ExitDep(&SU, SDep::Artificial);
        ExitDep.setLatency(RemainingLatency(*SU.getInstr()));
        DAG->ExitSU.addPred(ExitDep, /*Required=*/true);
        continue;
      }

      MachineInstr &MI = *SU.getInstr();

      SDep ExitDep(&SU, SDep::Artificial);

      unsigned DelaySlots = TII->getNumDelaySlots(MI);
      unsigned EdgeLatency = !DelaySlots && UserSetLatencyMargin
                                 ? UserLatencyMargin
                                 : MaxLatency(MI);
      // Extend the edge latency if MI requires delay slots. This makes sure
      // there are at least getNumDelaySlots() cycles between MI and ExitSU.
      // An SWP prologue consumer of MI can require more.
      if (DelaySlots)
        EdgeLatency = std::max(EdgeLatency, DelaySlots + 1);

      // "Implicit" latency for special instructions.
      const unsigned ImplicitLatency = TII->getImplicitLatency(MI);
      EdgeLatency = std::max(EdgeLatency, ImplicitLatency);

      // Between writing ZOL Registers (lc, le, ls) and the end of the loop,
      // there must be a minimum distance. This is ultimately padded out by the
      // alignment pass using bundle elongation, but this needs to have enough
      // bundles to work on. We allocate the necessary bundles here by pushing
      // the end of the region far enough away.
      if (TII->isZeroOverheadLoopSetupInstr(MI)) {
        auto ZOLSupport = TII->getZOLSupport();
        assert(ZOLSupport);
        if (PrologueMBB && PrologueMBB->succ_size() == 1) {
          // if we have only one MBB, it must be the loop.
          MachineBasicBlock *LoopSucc = *PrologueMBB->successors().begin();
          // Exclude the LoopEnd bundle since it must reside in its own
          // standalone region to ensure it points to a 128-bit aligned
          // instruction.
          ZOLBundlesCount = TII->getZOLBundlesCount(*LoopSucc) - 1;
        }
        if (ZOLBundlesCount < ZOLSupport->LoopSetupDistance)
          EdgeLatency = std::max(EdgeLatency, ZOLSupport->LoopSetupDistance -
                                                  ZOLBundlesCount);
      }

      ExitDep.setLatency(EdgeLatency);
      DAG->ExitSU.addPred(ExitDep, /*Required=*/true);
    }

    // Note: the DAG does not use bi-directional edges, there are two distinct
    // edges for connecting a predecessor-successor pair.
    // The backward edge gets (Latency - 1) because we want instructions
    // to be able to issue in the same cycle as ExitSU (cycle #0 in bottom-up
    // scheduling).
    // Pin edges keep their latency: subtracting 1 from a BotFixed link of 1
    // would make it 0. Every other ExitSU predecessor was added above.
    for (SDep &PredEdge : DAG->ExitSU.Preds) {
      if (PredEdge.isPin() || PredEdge.getSUnit() == &DAG->EntrySU)
        continue;
      unsigned BackwardLatency =
          PredEdge.getLatency() ? PredEdge.getLatency() - 1 : 0;
      PredEdge.setLatency(BackwardLatency);
    }
    DAG->ExitSU.setDepthDirty();
  };

public:
  RegionEndEdges() {}
};

/// EntrySU latencies for free SUnits from TopFixed post-depths and pipelined
/// loop pre-depths on the predecessor's PerSuccEdges entry. Symmetric to
/// RegionEndEdges at the start of the region. Fixed SUnits are skipped.
/// Only successors of a post-pipelined loop: one-stage SWP has no TopInsert,
/// so PreDepths alone still drive EntrySU. Skip loop-aware / non-SWP preds.
class RegionStartEdges : public ScheduleDAGMutation {
  void apply(ScheduleDAGInstrs *DAG) override {
    MachineBasicBlock *BB = DAG->getBB();
    if (!BB)
      return;

    auto *Scheduler = static_cast<AIEScheduleDAGMI *>(DAG)->getSchedImpl();
    AIE::InterBlockScheduling &IB = Scheduler->getInterBlock();

    // Dedicated successors of a pipelined loop have one predecessor. Loop
    // bundles (and epilogue clones, when present) live on that edge.
    const auto PredEdgeList = IB.getPerPredEdges(BB);
    if (PredEdgeList.empty())
      return;
    AIE::InterBlockEdges *PredEdges = PredEdgeList.front();
    const AIE::BlockState &LoopBS = IB.getBlockState(PredEdges->getPred());
    if (!LoopBS.isPipelined())
      return;

    for (SUnit &SU : DAG->SUnits) {
      if (!Scheduler->isFreeSU(SU))
        continue;
      MachineInstr &MI = *SU.getInstr();
      const SUnit *EdgeSU = PredEdges->getPostBoundaryNode(&MI);
      if (!EdgeSU)
        continue;
      int MaxDepth = AIE::computeMinEntryLatency(*EdgeSU, *PredEdges);
      if (MaxDepth <= 0)
        continue;

      LLVM_DEBUG(dbgs() << "RegionStartEdges: SU(" << SU.NodeNum
                        << ") EntrySU latency " << MaxDepth << ": " << MI);
      SDep Dep(&DAG->EntrySU, SDep::Artificial);
      Dep.setLatency(MaxDepth);
      SU.addPred(Dep, /*Required=*/true);
    }

    addEntryToExitEdge(DAG, IB.getBlockState(BB), LoopBS, *PredEdges);
  }

  /// Latency of the edge from \p SU to the ExitSU of \p IBEdges.
  static int getLatencyToExitSU(const SUnit &SU,
                                const AIE::InterBlockEdges &IBEdges) {
    // RegionEndEdges adds exactly one edge from each SUnit to ExitSU.
    const auto *EdgeToExit = llvm::find_if(SU.Succs, [&](const SDep &Edge) {
      return Edge.getSUnit() == &IBEdges.ExitSU;
    });
    assert(EdgeToExit != SU.Succs.end() && "SUnit without an edge to ExitSU");
    return EdgeToExit->getSignedLatency();
  }

  /// The free-SU edges in apply() only cover consumers inside this region. A
  /// consumer behind this block is only protected if the region spans the
  /// latency that crosses the boundary into the cross-BB DDG's ExitSU:
  /// EntrySU -> ExitSU.
  static void addEntryToExitEdge(ScheduleDAGInstrs *DAG,
                                 const AIE::BlockState &BS,
                                 const AIE::BlockState &LoopBS,
                                 const AIE::InterBlockEdges &IBEdges) {
    assert(LoopBS.isPipelined() &&
           "Only reached for successors of a pipelined loop");
    if (&BS.getCurrentRegion() != &BS.getTop())
      return;

    // A pre-boundary node at depth D (-1 is the last bundle) with latency L to
    // the DDG's ExitSU needs D + L cycles of this region.
    int Latency = 0;
    for (const SDep &ExitingEdge : IBEdges.ExitSU.Preds) {
      const SUnit *ExitingSU = ExitingEdge.getSUnit();
      // Filter out edges that do not cross the BB boundary
      if (!IBEdges.isPredecessorNode(ExitingSU))
        continue;
      const std::optional<int> Depth =
          IBEdges.getPreDepths().getDistance(ExitingSU);
      // The predecessor is a pipelined loop, so its side only holds the loop
      // tail and BottomInsert clones, and buildGraph records a depth for both.
      assert(Depth && "Pre-boundary node of a pipelined loop has no depth");
      const int LatencyToExit = getLatencyToExitSU(*ExitingSU, IBEdges);
      LLVM_DEBUG(dbgs() << "RegionStartEdges: depth " << *Depth
                        << " ExitSU latency " << LatencyToExit << ": "
                        << *ExitingSU->getInstr());
      Latency = std::max(Latency, *Depth + LatencyToExit);
    }
    if (Latency <= 0)
      return;

    LLVM_DEBUG(dbgs() << "RegionStartEdges: EntrySU -> ExitSU latency "
                      << Latency << "\n");
    SDep Dep(&DAG->EntrySU, SDep::Artificial);
    Dep.setLatency(Latency);
    DAG->ExitSU.addPred(Dep, /*Required=*/true);
  }

public:
  RegionStartEdges() {}
};

/// This Mutator is responsible for emitting "fixed" SUnits at the top or bottom
/// of the region. These special SUnits require a specific cycle and cannot be
/// placed freely by the scheduler.
///
/// Here, these special SUnits get created from Region::top_fixed_instrs() or
/// Region::bot_fixed_instrs() and are chained from EntrySU / to ExitSU so the
/// scheduler places them at their fixed depth or height. That chain is
/// position only. Free vs TopFixed EntrySU spacing is RegionStartEdges.
/// ExitSU latency for free instructions and TopFixed is RegionEndEdges.
class EmitFixedSUnits : public ScheduleDAGMutation {
private:
  void createFixedSUDAGNodes(ScheduleDAGInstrs *DAG,
                             AIEPostRASchedStrategy *Scheduler,
                             const Region &CurRegion) {
    // First, create SUnits for all "fixed" instructions
    // Those will be chained from/to the EntrySU/ExitSU to ensure they are
    // placed in the correct cycle. The scheduler will enforce that these fixed
    // SUnits get placed exactly at their depth (for the Top zone) or height
    // (for the Bot zone).
    SUnit *Pred = &DAG->EntrySU;
    // We iterate over BUNDLEs or standalone instructions.
    for (MachineInstr &MI : CurRegion.top_fixed_instrs()) {
      SUnit &FixedSU = Scheduler->addFixedSUnit(MI, /*IsTop=*/true);
      SDep Dep(Pred, SDep::Pin);
      Dep.setLatency(Pred == &DAG->EntrySU ? 0 : 1);
      FixedSU.addPred(Dep);
      Pred = &FixedSU;
    }

    SUnit *Succ = &DAG->ExitSU;
    for (MachineInstr &MI : reverse(CurRegion.bot_fixed_instrs())) {
      SUnit &FixedSU = Scheduler->addFixedSUnit(MI, /*IsTop=*/false);
      SDep Dep(&FixedSU, SDep::Pin);
      Dep.setLatency(Succ == &DAG->ExitSU ? 0 : 1);
      Succ->addPred(Dep);
      Succ = &FixedSU;
    }
    DAG->makeMaps();
  }

public:
  EmitFixedSUnits() {}

  void apply(ScheduleDAGInstrs *DAG) override {
    AIEPostRASchedStrategy *Scheduler =
        static_cast<AIEScheduleDAGMI *>(DAG)->getSchedImpl();
    const Region &CurRegion = Scheduler->getInterBlock()
                                  .getBlockState(DAG->getBB())
                                  .getCurrentRegion();
    createFixedSUDAGNodes(DAG, Scheduler, CurRegion);
  }
};

/// Collect all "weak" edges in a separate vector. This allows modifying
/// \p SU.Preds without invalidating iterators.
SmallVector<SDep, 4> getWeakPreds(SUnit &SU) {
  SmallVector<SDep, 4> WeakPreds;
  copy_if(SU.Preds, std::back_inserter(WeakPreds),
          [](SDep &PredEdge) { return PredEdge.isWeak(); });
  return WeakPreds;
}

/// Pre-RA MachineScheduler will add "weak" edges to try and limit the number of
/// COPY instructions that actually materialize into MOVs. Here we turn those
/// into "strong" edges to help with register pressure.
///
/// E.g. in
/// I0: %2:ep_as_32bit = COPY %0
/// I1: %2:ep_as_32bit = PADD_imm_pseudo %2, 64
/// I2: $wl0 = VLDA_dmw_lda_w_ag_idx_imm %0, 0
/// I3: $wh0 = VLDA_dmw_lda_w_ag_idx_imm %0, 32
///
/// We enforce the I2->I0 and I3->I0 edges, esssentially forcing the PADD to
/// come after the two users of the COPY source %0 and reducing register
/// pressure on pointers.
class EnforceCopyEdges : public ScheduleDAGMutation {
  void apply(ScheduleDAGInstrs *DAG) override {
    for (MachineInstr &MI : *DAG) {
      SUnit *SU = DAG->getSUnit(&MI);
      if (!SU || !MI.isCopy())
        continue;
      for (SDep &PredEdge : getWeakPreds(*SU)) {
        // Note: We are now forcing the whole dependence tree of MI to come
        // after PredEdge.getSUnit(), this might increase the overall latency.
        // See indirect-copy-dep-incr-latency.mir
        if (DAG->canAddEdge(SU, PredEdge.getSUnit())) {
          SDep StrongPred(PredEdge.getSUnit(), SDep::Artificial);
          SU->addPred(StrongPred);
        }
      }
    }
  }
};

class PropagateIncomingLatencies : public ScheduleDAGMutation {
  bool OnlyCopyLike;
  bool OnlyLocalSources;

public:
  PropagateIncomingLatencies(bool OnlyCopyLike = true,
                             bool OnlyLocalSources = true)
      : OnlyCopyLike(OnlyCopyLike), OnlyLocalSources(OnlyLocalSources) {}
  void apply(ScheduleDAGInstrs *DAG) override {
    auto IsData = [](const SDep &D) { return D.getKind() == SDep::Data; };
    for (SUnit &SU : DAG->SUnits) {
      MachineInstr &MI = *SU.getInstr();

      // Only look at COPY and REG_SEQUENCE if requested
      if (OnlyCopyLike && !MI.isCopy() &&
          MI.getOpcode() != TargetOpcode::REG_SEQUENCE)
        continue;

      // Do not extend live ranges of phys regs
      if (any_of(MI.defs(), [](const MachineOperand &MO) {
            return MO.isReg() && MO.getReg().isPhysical();
          }))
        continue;

      // Avoid pushing a REG_SEQUENCE close to its sources if it is likely to
      // generate a hoistable COPY after regalloc. Keeping that COPY close to
      // its consumers instead will facilitate MachineLICM.
      // Indeed, that typically means that only the lanes corresponding to
      // internal sources will be loop-carried. The external lane will come
      // directly from the pre-header, and the corresponding COPY can then be
      // hoisted by MachineLICM.
      const MachineBasicBlock &MBB = *MI.getParent();
      const MachineRegisterInfo &MRI = DAG->MRI;
      auto MayProduceHoistableCopy = [&MBB, &MRI](const MachineInstr &MI) {
        if (!MI.isRegSequence() || !MRI.isSSA())
          return false;
        const auto NumExternal =
            count_if(MI.uses(), [&MBB, &MRI](const MachineOperand &MO) {
              return MO.isReg() && MO.getReg().isVirtual() &&
                     MRI.getVRegDef(MO.getReg())->getParent() != &MBB;
            });
        const auto NumInternal = MI.getNumOperands() - 1 - (2 * NumExternal);
        return NumExternal == 1 && NumInternal >= 1;
      };

      // Whether to propagate latency from predecessors to successors (true),
      // or from successors to predecessors (false).
      const bool MoveLatToSuccessors =
          !OnlyLocalSources || !MayProduceHoistableCopy(MI);

      // Find the common latency for all predecessors (or successors) that
      // can be "moved" to successors (or predecessors).
      const SDep *MinLatencyDep = nullptr;
      ArrayRef<SDep> SuccsOrPreds = MoveLatToSuccessors ? SU.Preds : SU.Succs;
      for (const SDep &Edge : make_filter_range(SuccsOrPreds, IsData)) {
        if (!MinLatencyDep || Edge.getLatency() < MinLatencyDep->getLatency())
          MinLatencyDep = &Edge;
      }
      if (!MinLatencyDep)
        continue;

      int AmountToShiftToSuccessors = MoveLatToSuccessors
                                          ? int(MinLatencyDep->getLatency())
                                          : -int(MinLatencyDep->getLatency());
      for (SDep &PredEdge : make_filter_range(SU.Preds, IsData)) {
        updatePredLatency(PredEdge, SU,
                          int(PredEdge.getLatency()) -
                              AmountToShiftToSuccessors);
      }
      for (SDep &SuccEdge : make_filter_range(SU.Succs, IsData)) {
        updateSuccLatency(SuccEdge, SU,
                          int(SuccEdge.getLatency()) +
                              AmountToShiftToSuccessors);
      }
    }
  }
};

/// Fix memory dependencies. Based on their type, LLVM gives them a latency of
/// 0 or 1 cycle by default. This isn't always correct for AIE, so one needs to
/// fix the latencies to preserve the ordering.
/// E.g. in AIE2: VST.SRS stores in E7, while VLDA reads in E5.
class MemoryEdges : public ScheduleDAGMutation {
  bool ExactLatencies = true;
  void apply(ScheduleDAGInstrs *DAG) override {
    const auto *TII = static_cast<const AIEBaseInstrInfo *>(DAG->TII);
    // Run over all instructions that may load or store, and correct the
    // latencies for all their memory dependencies.
    for (SUnit &SU : DAG->SUnits) {
      MachineInstr &MI = *SU.getInstr();
      if (!MI.mayLoadOrStore()) {
        continue;
      }

      for (auto &PredEdge : SU.Preds) {
        MachineInstr &SrcMI = *PredEdge.getSUnit()->getInstr();

        // Ignore non-memory dependencies. Locks or other instructions with side
        // effects aren't handled with MemInstrItinData itineraries.
        if (!PredEdge.isNormalMemoryOrBarrier() || !SrcMI.mayLoadOrStore()) {
          continue;
        }

        // Ignore Load-Load (RAR) dependencies.
        // TODO: Those should probably be removed altogether.
        if (!SrcMI.mayStore() && !MI.mayStore()) {
          continue;
        }

        // Get the correct latency from the Sched model.
        std::optional<int> MemLat = TII->getMemoryLatency(
            SrcMI.getDesc().getSchedClass(), MI.getDesc().getSchedClass());
        int Latency = 1;
        if (MemLat.has_value()) {
          Latency = *MemLat;
        } else if (ExactLatencies) {
          LLVM_DEBUG(llvm::dbgs()
                     << "Error: no memory latency info for dependency\n  from: "
                     << SrcMI << "    to: " << MI);
          report_fatal_error("Missing memory latency info.");
        }
        updatePredLatency(PredEdge, SU, Latency);
      }
    }
  }

public:
  MemoryEdges(bool ExactLatencies) : ExactLatencies(ExactLatencies) {};
};

void dumpDependencies(ScheduleDAGInstrs *DAG, SDep::Kind depType,
                      const char *DepName) {
  const TargetRegisterInfo *TRI = DAG->MF.getSubtarget().getRegisterInfo();
  dbgs() << (DAG->MF).getName() << " " << DepName << " dependencies\n";
  for (SUnit &SU : DAG->SUnits) {
    for (const SDep &Dep : SU.Succs) {
      if (Dep.getKind() != depType)
        continue;
      dbgs() << "SU(" << SU.NodeNum << ")->SU(" << Dep.getSUnit()->NodeNum
             << ") ";
      Dep.dump();
      dbgs() << " " << printReg(Dep.getReg(), TRI) << "\n";
    }
  }
}

// Collect all edges in a separate vector. This allows modifying SU.Preds
// without invalidating iterators.
static SmallVector<SDep, 4> getPreds(SUnit &SU) {
  SmallVector<SDep, 4> Preds;
  copy(SU.Preds, std::back_inserter(Preds));
  return Preds;
}

/// Prevent WAW dependencies on physical register writes. Instructions that
/// write a register have very limited scheduler freedom. That could be improved
/// by ignoring the writes that don't reach a read. Algorithm starts with the
/// live set of MBB, backtrack the DAG and update the live set. Whenever an edge
/// points to a non-live write, it is updated to the subsequent live write.
class WAWEdges : public ScheduleDAGMutation {

  AIEPostRASchedStrategy *Scheduler = nullptr;
  // The output dependencies that were removed, with the later write.
  using RemovedDeps = SmallVector<std::pair<SDep, SUnit *>, 4>;

  // Updates the dependency to the instruction with last live write of the same
  // register
  void updateOutputDeps(SUnit *SU, Register Reg,
                        std::map<Register, SUnit *> &PhysRegWriters,
                        RemovedDeps &Removed, const TargetRegisterInfo *TRI) {
    for (const SDep &Dep : getPreds(*SU)) {
      if (Dep.getKind() == SDep::Output && Dep.getReg() == Reg) {
        // A write that also reads the register has no anti-dependency to SU.
        if (Dep.getSUnit()->getInstr()->readsRegister(Reg, TRI))
          continue;
        auto It = PhysRegWriters.find(Dep.getReg());
        if (It != PhysRegWriters.end()) {
          It->second->addPred(Dep);
        }
        SU->removePred(Dep);
        Removed.emplace_back(Dep, SU);
      }
    }
  }

  // A read only has an anti-dependency to the next write of the register. If
  // nothing reads that write either, only the output dependency from it keeps
  // a later write behind the read. Give the later write an anti-dependency too.
  static void copyAntiDeps(const SDep &OutputDep, SUnit &SU) {
    const Register Reg = OutputDep.getReg();
    SUnit *PrevWrite = OutputDep.getSUnit();
    if (any_of(PrevWrite->Succs, [Reg](const SDep &Dep) {
          return Dep.getKind() == SDep::Data && Dep.getReg() == Reg;
        }))
      return;
    for (SDep Dep : getPreds(*PrevWrite)) {
      if (Dep.getKind() != SDep::Anti || Dep.getReg() != Reg)
        continue;
      // An output latency has one cycle more than the difference between the
      // cycles of the writes.
      Dep.setSignedLatency(Dep.getSignedLatency() +
                           OutputDep.getSignedLatency() - 1);
      SU.addPred(Dep);
    }
  }

public:
  void setScheduler(AIEPostRASchedStrategy *Scheduler) {
    this->Scheduler = Scheduler;
  }

  void apply(ScheduleDAGInstrs *DAG) override {
    MachineFunction &MF = DAG->MF;
    MachineRegisterInfo &MRI = MF.getRegInfo();
    const TargetRegisterInfo *TRI = MF.getSubtarget().getRegisterInfo();
    auto *RI = static_cast<const AIEBaseRegisterInfo *>(TRI);
    LivePhysRegs LiveRegs;
    LiveRegs.init(*TRI);
    bool AddReservedRegs = true;
    if (Scheduler) {
      assert(!Scheduler->doMBBSchedRegionsTopDown());
      MachineBasicBlock *MBB = DAG->getBB();
      const BlockState &BS = Scheduler->getInterBlock().getBlockState(MBB);
      if (&BS.getCurrentRegion() == &BS.getBottom()) {
        // If the region is bottom region, liveouts of region are same as
        // liveouts of the MBB
        for (const MCPhysReg Reg : BS.LiveOuts) {
          LiveRegs.addReg(Reg);
        }
        AddReservedRegs = false;
      }
    }

    if (AddReservedRegs) {
      // Reserved registers are considered always live
      for (const MCPhysReg PhysReg : MRI.getReservedRegs().set_bits()) {
        if (RI->isSimplifiableReservedReg(PhysReg))
          LiveRegs.addReg(PhysReg);
      }
    }
    // Stores latest live write of physical register.
    std::map<Register, SUnit *> PhysRegWriters;
    RemovedDeps Removed;
    for (SUnit &SU : reverse(DAG->SUnits)) {
      MachineInstr &MI = *SU.getInstr();
      for (MIBundleOperands MO(MI); MO.isValid(); ++MO) {
        // Checks if operand is a Physical register and it is written in MI
        if (MO->isReg() && MO->isDef() &&
            RI->isSimplifiableReservedReg(MO->getReg())) {
          Register PhysReg = MO->getReg();
          if (!LiveRegs.contains(PhysReg)) {
            // The physical register isn't live, simplify WAW dependencies that
            // are internal to the region
            updateOutputDeps(&SU, PhysReg, PhysRegWriters, Removed, TRI);
          } else {
            PhysRegWriters[PhysReg] = &SU;
          }
        }
      }
      LiveRegs.stepBackward(MI);
    }
    // In program order, so that the edges pass through several unread writes.
    for (const auto &[OutputDep, SU] : reverse(Removed))
      copyAntiDeps(OutputDep, *SU);
    // The DAG across a block boundary also needs them for the dependencies that
    // stay: the DAG of the block can remove those.
    for (SUnit &SU : DAG->SUnits)
      for (const SDep &Dep : getPreds(SU))
        if (Dep.getKind() == SDep::Output &&
            RI->isSimplifiableReservedReg(Dep.getReg()))
          copyAntiDeps(Dep, SU);
    LLVM_DEBUG(dumpDependencies(DAG, SDep::Output, "WAW"));
  };
};

// Adds WAW edges for scheduling in the context of the Scheduler.
// This class extends WAWEdges to apply WAW edges using a Scheduler if available
// It overrides the apply method to retrieve the Scheduler from the DAG if a
// BasicBlock is present, otherwise, it uses nullptr.
class MachineSchedWAWEdges : public WAWEdges {
  void apply(ScheduleDAGInstrs *DAG) override {
    AIEPostRASchedStrategy *Scheduler =
        DAG->getBB() ? static_cast<AIEScheduleDAGMI *>(DAG)->getSchedImpl()
                     : nullptr;
    setScheduler(Scheduler);
    WAWEdges::apply(DAG);
  }
};

// This class extends WAWEdges to apply WAW edges without using a Scheduler.
// This is useful for scenarios where the SWP (Software Pipelining) is performed
// independently of the Scheduler.
class SWPWAWEdges : public WAWEdges {
  void apply(ScheduleDAGInstrs *DAG) override { WAWEdges::apply(DAG); }
};

class WAWStickyRegistersEdges : public ScheduleDAGMutation {
  void apply(ScheduleDAGInstrs *DAG) override {
    MachineFunction &MF = DAG->MF;
    const TargetRegisterInfo *TRI = MF.getSubtarget().getRegisterInfo();
    auto *RI = static_cast<const AIEBaseRegisterInfo *>(TRI);

    BitVector AllRegs(RI->getNumRegs());
    AllRegs.reset();
    // Here, we analyze which sticky registers are explicitly redefined
    // or read.
    for (const MachineInstr &MI : make_range(DAG->begin(), DAG->end())) {
      for (const MachineOperand &MOP : MI.operands()) {
        if (!MOP.isReg())
          continue;

        const Register Reg = MOP.getReg();
        if (!Reg.isPhysical() || !RI->isReservedStickyReg(Reg))
          continue;

        if (MOP.readsReg() || (!MOP.isImplicit() && MOP.isDef())) {
          AllRegs.set(Reg);
        }
      }
    }

    // Next part is to drop all output dependencies related to
    // registers that are not explicitly read
    for (SUnit &SU : DAG->SUnits) {
      for (const SDep &Dep : getPreds(SU)) {
        if (Dep.getKind() != SDep::Kind::Output)
          continue;

        Register Reg = Dep.getReg();
        if (!Reg.isPhysical() || !RI->isReservedStickyReg(Reg))
          continue;

        if (!AllRegs.test(Reg))
          SU.removePred(Dep);
      }
    }

    LLVM_DEBUG(dumpDependencies(DAG, SDep::Output, "WAW"));
  }
};

/// Enforce ZOL register write ordering.
/// The lc (loop count) register write must happen after ls (loop start)
/// and le (loop end) register writes.
class ZOLOrderingEdges : public ScheduleDAGMutation {
  void apply(ScheduleDAGInstrs *DAG) override {
    const auto *TII = static_cast<const AIEBaseInstrInfo *>(DAG->TII);
    auto ZOLSupport = TII->getZOLSupport();

    // Only apply if this target has the LC-after-LS/LE constraint
    if (!ZOLSupport || !ZOLSupport->LCWriteAfterLSLE)
      return;

    SUnit *LCWriteSU = nullptr;
    SmallVector<SUnit *, 2> LSLEWriteSUs;

    for (SUnit &SU : DAG->SUnits) {
      MachineInstr *MI = SU.getInstr();
      if (!MI)
        continue;

      // Check if this is the lc write instruction
      if (TII->isZOLTripCountDef(*MI)) {
        assert(!LCWriteSU && "Found multiple lc write instructions");
        LCWriteSU = &SU;
        continue;
      }

      // Check if this is an ls or le write instruction
      unsigned Opc = MI->getOpcode();
      if (Opc == ZOLSupport->SetLoopStartOpcode ||
          Opc == ZOLSupport->SetLoopEndOpcode) {
        LSLEWriteSUs.push_back(&SU);
      }
    }

    // Verify we found the expected number of ZOL setup instructions
    assert((LCWriteSU ? LSLEWriteSUs.size() == 2 : LSLEWriteSUs.empty()) &&
           "Expected exactly two ls/le writes with lc write, or none");

    // Add ordering edges: ls/le -> lc
    if (LCWriteSU) {
      for (SUnit *LSLESU : LSLEWriteSUs) {
        assert(DAG->canAddEdge(LCWriteSU, LSLESU) &&
               "Cannot add ZOL ordering edge - Loss of correctness: "
               "lc write must be scheduled after ls/le writes");
        SDep Dep(LSLESU, SDep::Artificial);
        Dep.setLatency(1);
        LCWriteSU->addPred(Dep);
        LLVM_DEBUG(dbgs() << "ZOLOrderingEdges: Added edge SU("
                          << LSLESU->NodeNum << ") -> SU(" << LCWriteSU->NodeNum
                          << ")\n");
      }
    }
  }
};

/// Remove false anti, output, and data dependencies on accumulator matrix
/// registers ($dma/$dmb on AIE4) by proving that the two instructions access
/// disjoint element indices, using the symbolic index register analysis.
///
/// For post-pipeliner DAGs (two copies of the loop body) the per-SUnit
/// iteration is recovered from NodeNum / NInstr; the analysis already keys
/// its per-MI values by the body MIs, so we look up the base MI in the
/// first copy and pass the iteration to areAccessesDisjoint.
class RelaxedAccumulatorAntiDeps : public ScheduleDAGMutation {
  void apply(ScheduleDAGInstrs *DAG) override {
    if (!DAG->getBB())
      return;
    auto *Sched = static_cast<AIEScheduleDAGMI *>(DAG)->getSchedImpl();
    if (!Sched)
      return;

    const auto &IBS = Sched->getInterBlock();
    const auto &IdxAnalysis = IBS.getIndexRegAnalysis();
    const auto &ST = DAG->MF.getSubtarget<AIEBaseSubtarget>();
    const auto *const TRI = ST.getRegisterInfo();
    const auto &TII = *ST.getInstrInfo();
    ArrayRef<MCPhysReg> IndexRegs = TII.getIndexRegisters();
    ArrayRef<MCPhysReg> AccRegs = TII.getAccumulatorMatrixRegisters();
    if (IndexRegs.empty() || AccRegs.empty())
      return;

    // Pipelined DAG detection: post-pipeliner lays out two copies of the
    // body, so NumSUs == 2 * region-size. In that mode SUnit NodeNum
    // mod NInstr recovers the body MI's index; the iteration is
    // NodeNum / NInstr.
    const auto &BS = IBS.getBlockState(DAG->getBB());
    const int NInstr = BS.getCurrentRegion().getFreeInstructions().size();
    const int NumSUs = DAG->SUnits.size();
    const bool IsPipelined = NumSUs >= 2 * NInstr;
    auto IterationDomain = IdxAnalysis.getIterationDomain(DAG->getBB());

    auto IterAndBase =
        [&](const SUnit *S) -> std::pair<int, const MachineInstr *> {
      if (!IsPipelined)
        return {0, S->getInstr()};
      // In a pipelined DAG, duplicated SUnits share the same MI.
      return {S->NodeNum / NInstr, S->getInstr()};
    };

    for (SUnit &SU : DAG->SUnits) {
      // Snapshot preds because removePred mutates SU.Preds.
      SmallVector<SDep, 4> Preds(SU.Preds.begin(), SU.Preds.end());
      for (const SDep &Dep : Preds) {
        SDep::Kind K = Dep.getKind();
        if (K != SDep::Anti && K != SDep::Output && K != SDep::Data)
          continue;
        Register Reg = Dep.getReg();
        if (!llvm::any_of(AccRegs, [&](MCPhysReg AR) {
              return TRI->regsOverlap(Reg, AR);
            }))
          continue;

        SUnit *PredSU = Dep.getSUnit();
        auto IdxRegsSU = AIE::findIndexRegs(IndexRegs, *SU.getInstr());
        auto IdxRegsPred = AIE::findIndexRegs(IndexRegs, *PredSU->getInstr());
        if (IdxRegsSU.empty() || IdxRegsPred.empty())
          continue;

        // Conservatively require every (idx, idx) pair to be provably
        // disjoint before removing the edge. Instructions with multiple
        // eI operands (e.g. MMAC with two indices) must agree on all
        // pairings.
        auto [IterSU, BaseSU] = IterAndBase(&SU);
        auto [IterPred, BasePred] = IterAndBase(PredSU);
        // Copy into plain variables so the lambda capture is C++17-legal
        // (capturing structured bindings requires C++20).
        const int ISU = IterSU;
        const int IPred = IterPred;
        const MachineInstr *BSU = BaseSU;
        const MachineInstr *BPred = BasePred;
        auto AllDisjoint = [&]() {
          for (MCRegister A : IdxRegsSU)
            for (MCRegister B : IdxRegsPred)
              if (!IdxAnalysis.areAccessesDisjoint(BSU, A, ISU, BPred, B, IPred,
                                                   IterationDomain))
                return false;
          return true;
        };
        if (!AllDisjoint())
          continue;

        LLVM_DEBUG(dbgs() << "RelaxedAccumulatorAntiDeps: removing "
                          << (K == SDep::Anti     ? "anti"
                              : K == SDep::Output ? "output"
                                                  : "data")
                          << " dep SU" << PredSU->NodeNum << " -> SU"
                          << SU.NodeNum << " on " << printReg(Reg, TRI)
                          << "\n");
        SU.removePred(Dep);
      }
    }
  }
};
} // namespace

std::vector<std::unique_ptr<ScheduleDAGMutation>>
AIEBaseSubtarget::getPostRAMutationsImpl(const Triple &TT, AAResults *AA) {
  std::vector<std::unique_ptr<ScheduleDAGMutation>> Mutations;
  Mutations.emplace_back(std::make_unique<LockDelays>(AA));
  if (!TT.isAIE1()) {
    if (EnableWAWStickyRegisters)
      Mutations.emplace_back(std::make_unique<WAWStickyRegistersEdges>());
    Mutations.emplace_back(std::make_unique<MemoryEdges>(true));
    Mutations.emplace_back(std::make_unique<MachineSchedWAWEdges>());
    Mutations.emplace_back(std::make_unique<BiasDepth>());
    Mutations.emplace_back(std::make_unique<ZOLOrderingEdges>());
    if (EnableRelaxedAccMatrixDeps)
      Mutations.emplace_back(std::make_unique<RelaxedAccumulatorAntiDeps>());
    Mutations.emplace_back(std::make_unique<EmitFixedSUnits>());
    Mutations.emplace_back(std::make_unique<RegionStartEdges>());
    Mutations.emplace_back(std::make_unique<RegionEndEdges>());
  }
  return Mutations;
}

// List the Mutations that apply to the interblock DAG construction.
std::vector<std::unique_ptr<ScheduleDAGMutation>>
AIEBaseSubtarget::getDDGMutationsImpl(const Triple &TT, bool ExactLatencies,
                                      AAResults *AA) {
  std::vector<std::unique_ptr<ScheduleDAGMutation>> Mutations;
  Mutations.emplace_back(std::make_unique<LockDelays>(AA));
  if (!TT.isAIE1()) {
    Mutations.emplace_back(std::make_unique<RegionEndEdges>());
    Mutations.emplace_back(std::make_unique<MemoryEdges>(ExactLatencies));
    Mutations.emplace_back(std::make_unique<MachineSchedWAWEdges>());
  }
  return Mutations;
}

std::vector<std::unique_ptr<ScheduleDAGMutation>>
AIEBaseSubtarget::getPreRAMutationsImpl(const Triple &TT) {
  std::vector<std::unique_ptr<ScheduleDAGMutation>> Mutations;
  if (EnablePreMISchedPropagateIncomingLatencies)
    Mutations.emplace_back(std::make_unique<PropagateIncomingLatencies>());
  if (EnableStrongCopyEdges)
    Mutations.emplace_back(std::make_unique<EnforceCopyEdges>());
  if (EnableFuncArgCopyEdges)
    Mutations.emplace_back(std::make_unique<FuncArgCopyEdges>());
  return Mutations;
}

std::vector<std::unique_ptr<ScheduleDAGMutation>>
AIEBaseSubtarget::getSMSMutationsImpl(const Triple &TT) {
  std::vector<std::unique_ptr<ScheduleDAGMutation>> Mutations;
  if (!TT.isAIE1()) {
    Mutations.emplace_back(std::make_unique<SWPWAWEdges>());
    if (EnableWAWStickyRegisters)
      Mutations.emplace_back(std::make_unique<WAWStickyRegistersEdges>());
    if (EnablePipelinerSchedPropagateIncomingLatencies)
      Mutations.emplace_back(std::make_unique<PropagateIncomingLatencies>());
  }
  return Mutations;
}

bool AIEBaseSubtarget::enableMachinePipeliner() const {
  return !ForcePostPipeliner;
}

bool AIEBaseSubtarget::enableWindowScheduler() const {
  // This pass triggers an assertion in AIEBundle.h
  // Disable the pass until the root cause has been fixed.
  return false;
}

unsigned AIEBaseSubtarget::getCriticalPathLimit() const {
  return IfConversionCritPathLimit;
}

unsigned
AIEBaseSubtarget::classifyGlobalReference(const GlobalValue *GV,
                                          const TargetMachine &TM) const {
  if (!TM.shouldAssumeDSOLocal(GV)) {
    return AIEII::MO_GLOBAL;
  }
  return AIEII::MO_None;
}

bool AIEBaseSubtarget::getFifoLoadAliasRootPtrOperand(const Triple &TT,
                                                      const CallBase *Call,
                                                      unsigned &InPtrIdx) {
  if (TT.isAIE4())
    return AIE4Subtarget::getFifoLoadAliasRootPtrOperand(Call, InPtrIdx);
  if (TT.isAIE2P())
    return AIE2PSubtarget::getFifoLoadAliasRootPtrOperand(Call, InPtrIdx);
  if (TT.isAIE2PS())
    return AIE2PSSubtarget::getFifoLoadAliasRootPtrOperand(Call, InPtrIdx);
  return false;
}
