//===- AIEDataDependenceHelper.h - Inter-block DAG --------------*- C++ -*-===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2024-2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//
//
// Class providing an inter-block dependence graph
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIB_TARGET_AIE_AIEDATADEPENDENCEHELPER_H
#define LLVM_LIB_TARGET_AIE_AIEDATADEPENDENCEHELPER_H

#include "AIEBaseAliasAnalysis.h"
#include "AIEInstrEvents.h"
#include "llvm/ADT/STLFunctionalExtras.h"
#include "llvm/ADT/SmallVector.h"
#include "llvm/CodeGen/MachineScheduler.h"
#include "llvm/CodeGen/ScheduleDAGInstrs.h"
#include "llvm/MC/LaneBitmask.h"
#include "llvm/MC/MCRegisterInfo.h"
#include <algorithm>
#include <map>
#include <optional>

namespace llvm {

struct AIEBaseInstrInfo;
class InstrItineraryData;
class raw_ostream;
struct AIEBaseInstrInfo;

namespace AIE {

/// Class to derive actual helpers from. It is a placeholder for the future
/// stand-alone DDG class, it just implements the unrelated schedule() as
/// a dummy
/// It copies the Mutations mechanism from ScheduleDAGMI; this represents a
/// change of perspective on DAGMutations: They are target-dependent ways to
/// modify the dependence graph, not target-dependent ways to tweak the
/// scheduler.

class DataDependenceHelper : public ScheduleDAGInstrs {
  // The state of one buildEdges() call. Helpers are kept alive long after
  // edge construction, so this state lives on the stack of buildEdges().
  class BuildState;
  // The memory access maps of the walk of buildEdges().
  class ChainMaps;

  /// Ordered list of DAG postprocessing steps.
  std::vector<std::unique_ptr<ScheduleDAGMutation>> Mutations;
  const MachineSchedContext &Context;

  // The AIE instruction info and itineraries of the function.
  const AIEBaseInstrInfo *AIETII;
  const InstrItineraryData *Itins;

  // When non-zero, the DAG contains two virtual copies of the loop body with
  // PipeliningNInstr instructions each. mayAlias() uses this to detect
  // loop-carried dependences via aliasAcrossVirtualUnrolls().
  unsigned PipeliningNInstr = 0;
  // When true, all memory accesses in the current region are proved
  // non-aliasing and load/store chain dependencies can be suppressed.
  // Store/store dependencies are still subject to the regular alias check.
  bool SafeToIgnoreMemDeps = false;
  // When true, singly defined virtual registers get no output or anti
  // dependences.
  bool AbandonSingleDefDeps = false;
  // When true, all instructions must have complete schedule data and the
  // latencies are exact, as required for a final schedule. When false,
  // instructions without schedule data, such as generic opcodes, get
  // optimistic latencies.
  bool ExactLatencies;

  void schedule() override {};

  // Copies of ScheduleDAGInstrs register-dependency builders, now instance
  // methods so their call sites are visible in this class for future
  // latency centralization.
  void addPhysRegDataDeps(const BuildState &S, SUnit *SU, unsigned OperIdx);
  void addPhysRegDeps(const BuildState &S, SUnit *SU, unsigned OperIdx);
  void addVRegDefDeps(const BuildState &S, SUnit *SU, unsigned OperIdx);
  void addVRegUseDeps(const BuildState &S, SUnit *SU, unsigned OperIdx);
  bool handleRegEvents(const BuildState &S, SUnit *SU);

  // Add Dep between two nodes of the DAG that buildEdges() works on, using
  // their events from S.
  bool addNodeDep(const BuildState &S, SUnit *Src, int SrcOpIdx, SUnit *Dst,
                  int DstOpIdx, SDep Dep);
  // Compute the latency of Dep from the events of its ends and add it to Dst.
  // DstEvents is null for an exit node without instruction. ExitSU is the
  // exit node of the DAG, if any.
  bool addEventDep(SUnit *Src, const InstrEvents &SrcEvents, int SrcOpIdx,
                   SUnit *Dst, const InstrEvents *DstEvents, int DstOpIdx,
                   SDep Dep, const SUnit *ExitSU);

  // Set the latency of Dep: the base latency, replaced by the signed operand
  // latency of the itineraries where those describe both operands.
  void setLatency(const SUnit &Src, const InstrEvents &SrcEvents, int SrcOpIdx,
                  const SUnit &Dst, const InstrEvents *DstEvents, int DstOpIdx,
                  SDep &Dep) const;
  // Latency of a def that the itineraries do not describe. This is similar to
  // TargetInstrInfo::defaultDefLatency, but uses the actual AIE load latency.
  int defaultDefLatency(const MachineInstr &DefMI) const;
  // Latency of a data dependence that the itineraries do not describe.
  int fallbackDataLatency(const MachineInstr &DefMI) const;
  // Latency of a data dependence from operand DefOpIdx of Def to operand
  // UseOpIdx of Use.
  int computeDataLatency(const InstrEvents &Def, unsigned DefOpIdx,
                         const InstrEvents &Use, unsigned UseOpIdx) const;
  // Latency of a data dependence from operand DefOpIdx of DefMI to an unknown
  // user.
  int computeUnknownUseLatency(const MachineInstr &DefMI,
                               unsigned DefOpIdx) const;
  // True if both operands are described by the instruction descriptors, so
  // that the itineraries may hold their cycles.
  bool hasStaticOperands(const InstrEvents &Src, unsigned SrcOpIdx,
                         const InstrEvents &Dst, unsigned DstOpIdx) const;
  // True if the edge from the physical register operand SrcOpIdx of Src has
  // no latency because one of its operands was added dynamically.
  bool isImplicitPseudoEdge(const InstrEvents &Src, int SrcOpIdx,
                            const InstrEvents *Dst, int DstOpIdx) const;

  // Compute the dependence events of MI, bound to SU if not null.
  InstrEvents buildEvents(const MachineInstr &MI, SUnit *SU) const;
  // Append the memory and barrier events of MI to Events, and the underlying
  // objects of its memory event to Objects.
  void appendMemoryEvents(const MachineInstr &MI,
                          SmallVectorImpl<Event> &Events,
                          UnderlyingObjectsVector &Objects) const;

  // Pair rules of addPairEdges(), one per pair of event kinds. Src precedes
  // Dst in program order, and both are bound to their nodes.
  void addRegPairEdge(const InstrEvents &Src, const RegEvent &SrcReg,
                      const InstrEvents &Dst, const RegEvent &DstReg,
                      bool TrackLaneMasks);
  void addPhysRegPairEdge(const InstrEvents &Src, const RegEvent &SrcReg,
                          const InstrEvents &Dst, const RegEvent &DstReg);
  void addVRegPairEdge(const InstrEvents &Src, const RegEvent &SrcReg,
                       const InstrEvents &Dst, const RegEvent &DstReg,
                       bool TrackLaneMasks);
  void addMemPairEdge(const InstrEvents &Src, const MemEvent &SrcMem,
                      const InstrEvents &Dst, const MemEvent &DstMem);

  // Check that every edge that the walk of buildEdges() added between two
  // nodes of Target is also derived by addPairEdges() from their events,
  // with at least the same latency.
  void verifyPairEdges(const ScheduleDAGInstrs &Target, bool TrackLaneMasks);

  // Model the uses of the region's exit instruction as uses by ExitSU.
  void addExitInstrUseDeps(const BuildState &S);

  // Treat the registers that are live into the successor blocks as used by
  // ExitSU.
  void addSuccessorLiveInDeps(const BuildState &S);

  // Add dependencies from the instructions in the region to the scheduling
  // barrier at its end. Instructions that define registers used by the exit
  // instruction, or live into a successor, must be scheduled early enough for
  // their latency to be hidden by the exit.
  void addSchedBarrierDeps(const BuildState &S);

  // Add a chain edge between SUa and SUb if mayAlias() does not deny it.
  void addChainDependency(SUnit *SUa, SUnit *SUb, unsigned Latency = 0);
  // Add chain dependencies from all SUs in SUs to SU.
  void addChainDependencies(SUnit *SU, SUList &SUs, unsigned Latency);
  // Add chain dependencies from all SUs in Val2SUsMap to SU.
  void addChainDependencies(SUnit *SU, Value2SUsMap &Val2SUsMap);
  // Add chain dependencies from all SUs mapped to V in Val2SUsMap to SU.
  void addChainDependencies(SUnit *SU, Value2SUsMap &Val2SUsMap, ValueType V);
  void addBarrierDeps(Value2SUsMap &Map);

  // Prepare the register and memory tracking state for building the edges
  // of Target.
  void beginBuild(const ScheduleDAGInstrs &Target);
  // Clear the tracking state of beginBuild() once the edges of Target are
  // built.
  void endBuild(const BuildState &S, ScheduleDAGInstrs &Target);
  // Walk the non-fixed nodes of Target with NodeNum in
  // [BeginNodeNum, EndNodeNum) bottom-up and add the edges among them and to
  // the exit node.
  void buildRangeEdges(const BuildState &S, ScheduleDAGInstrs &Target,
                       unsigned BeginNodeNum, unsigned EndNodeNum);
  // Add the edges from SU to the nodes after it that the walk has visited.
  void addNodeEdges(const BuildState &S, ChainMaps &Chains, SUnit *SU);
  // Model the live-out latency of SU when it has no successor in the region.
  void addExitLatencyDep(const BuildState &S, SUnit *SU, bool HasVRegDef);
  // Make SU, a global memory object, the new barrier chain.
  void addGlobalMemoryObjectDeps(ChainMaps &Chains, SUnit *SU);
  // Add the chain dependences of a store or load SU accessing Objs, which
  // are only valid if ObjsFound.
  void addStoreChainDeps(ChainMaps &Chains, SUnit *SU, bool ObjsFound,
                         ArrayRef<UnderlyingObject> Objs);
  void addLoadChainDeps(ChainMaps &Chains, SUnit *SU, bool ObjsFound,
                        ArrayRef<UnderlyingObject> Objs);

protected:
  // Memory disambiguation that applies the configuration of this helper on
  // top of the alias analysis wrapper of ScheduleDAGInstrs.
  virtual bool mayAlias(SUnit *SUa, SUnit *SUb, bool TBAA);

  /// True when the cycle of \p SU is set externally, e.g. by the pipeliner.
  /// The walk of buildEdges() skips fixed nodes, as pruning by transitivity
  /// assumes an order of the nodes that fixed cycles need not follow. Their
  /// edges are added by addFixedNodeEdges().
  virtual bool isFixedNode(const SUnit &SU) const { return false; }

  /// Add the edges of the fixed nodes, before the walk of buildEdges() adds
  /// those between the other nodes. \p NodeEvents holds the events of all
  /// nodes, indexed by NodeNum.
  virtual void addFixedNodeEdges(ArrayRef<InstrEvents> NodeEvents) {}

public:
  // Compute the latency of Dep according to the configuration of this helper
  // and add it to Dst. This merges the computation of the base latency and
  // the AIE-specific adjustment, without going through TargetSchedModel or
  // the virtual TargetSubtargetInfo::adjustSchedDependency dispatch.
  // Returns true if the dependence was added. Callers that track event state
  // can use a false return to learn that the edge was found unnecessary.
  bool addDep(SUnit *Src, int SrcOpIdx, SUnit *Dst, int DstOpIdx, SDep Dep);

  // Set the number of instructions per virtual-unroll copy. Must be called
  // before buildEdges() when the DAG is built in pipelining mode (two copies
  // of the loop body). Zero (default) disables the virtual-unroll alias check.
  void setPipeliningNInstr(unsigned N) { PipeliningNInstr = N; }
  void setSafeToIgnoreMemDeps(bool V) { SafeToIgnoreMemDeps = V; }
  void setAbandonSingleDefDeps(bool V) { AbandonSingleDefDeps = V; }
  bool hasExactLatencies() const { return ExactLatencies; }

  // Compute the instruction latency of MI from the AIE itineraries, without
  // going through TargetSchedModel.
  int computeLatency(const MachineInstr *MI) const;

  // Compute the dependence events of MI, not bound to a node.
  InstrEvents computeEvents(const MachineInstr &MI) const;
  // Compute the dependence events of the instruction of SU, bound to SU.
  InstrEvents computeEvents(SUnit &SU) const;

  // Selects the pairs of register events of addPairEdges() that get an edge.
  using RegPairFilter =
      function_ref<bool(const RegEvent &SrcReg, const RegEvent &DstReg)>;

  // Add all edges between the nodes of Src and Dst that follow from their
  // events, Src preceding Dst in program order. Both must be bound to their
  // nodes. Unlike buildEdges(), this does not omit edges that are implied
  // through other instructions, unless Filter rejects the pair of register
  // events. Lane masks of virtual registers are compared only when
  // TrackLaneMasks is set. Memory edges use the alias analysis of the last
  // buildEdges() call, if any.
  void addPairEdges(const InstrEvents &Src, const InstrEvents &Dst,
                    bool TrackLaneMasks = false,
                    RegPairFilter Filter = nullptr);

  // Selects the register events of addRegionPairEdges() that get an edge,
  // given the events of the nodes they belong to.
  using RegionPairFilter =
      function_ref<bool(const InstrEvents &Src, const RegEvent &SrcReg,
                        const InstrEvents &Dst, const RegEvent &DstReg)>;

  // Fully connect two regions: add the edges of addPairEdges() from every
  // node of Src to every node of Dst, Src preceding Dst in program order. All
  // events must be bound to their nodes. Filter, if set, selects the pairs of
  // register events that get an edge.
  void addRegionPairEdges(ArrayRef<InstrEvents> Src, ArrayRef<InstrEvents> Dst,
                          bool TrackLaneMasks = false,
                          RegionPairFilter Filter = nullptr);

  // Signed latency of a dependence of the given Kind from operand SrcOpIdx of
  // the instruction of Src to operand DstOpIdx of the instruction of Dst, as
  // described by the itineraries. The result can be negative, e.g. for
  // anti-dependences. Returns std::nullopt when the itineraries do not
  // describe the operands.
  std::optional<int> getSignedOperandLatency(const InstrEvents &Src,
                                             unsigned SrcOpIdx,
                                             const InstrEvents &Dst,
                                             unsigned DstOpIdx,
                                             SDep::Kind Kind) const;

  // Build all dependency edges for Target. Uses *this for AIE context (AA from
  // Context, scheduling model, and alias analysis flags).
  // The no-arg version calls buildEdges(*this).
  void buildEdges(ScheduleDAGInstrs &Target, bool TrackLaneMasks = false);
  void buildEdges();
  // Build the dependency edges among the nodes of Target with NodeNum in
  // [BeginNodeNum, EndNodeNum), and from those nodes to the exit node of
  // Target. Fixed nodes in the range are skipped, and their edges are not
  // added.
  void buildEdges(ScheduleDAGInstrs &Target, unsigned BeginNodeNum,
                  unsigned EndNodeNum, bool TrackLaneMasks = false);

  DataDependenceHelper(const MachineSchedContext &Context, bool AddMutators,
                       bool ExactLatencies = true);

  // Compute the maximum depth of all nodes. The depth is the earliest cycle
  // in which an instruction can run when considering all latencies leading
  // up to it.
  int maxDepth() const;

  // Dump a graphviz representation of the graph to OS.
  // IncludeBoundaries controls whether edges to the artificial boundary node
  // are printed.
  void dumpDot(raw_ostream &OS, bool IncludeBoundaries) const;
};

/// This class generates all edges between nodes in two flow-adjacent regions.
/// The nodes are added in forward flow order, marking the boundary at the
/// appropriate point. Since the same MachineInstruction may be present in the
/// predecessor and the successor in case of a self-edge, we keep separate maps
/// of pre- and post- boundary nodes. They disambiguate the pre- and
/// post-boundary SUnits, identified by their NodeNum.
///
/// When SafeToIgnoreMemDeps is set, memory-alias edges that cross the
/// pre/post boundary are suppressed via a mayAlias() override, except
/// between two stores.
///
/// The class also stores signed cycle distances from the CFG boundary
/// (keyed by SUnit NodeNum):
///
///   PreDepths — distance of each pre-boundary node, negated: the last
///               predecessor cycle is -1.
///   PostDepths — distance of each post-boundary node: successor cycle 0 is
///               the first cycle after the boundary.
///
/// Both sides share one cycle axis through the boundary. PreDepth grows
/// upward through the predecessor and is stored negative, so the boundary
/// stays at 0. PostDepth grows downward through the successor. depth + latency
/// and latency - depth then work on either side.
///
///   ^
///   | PreDepth   -3  -2  -1
/// ----- Boundary
///   | PostDepth   0   1   2
///   v
///
/// Each side is further cut into TopFixed, Free and BotFixed by its FreeRange:
/// the NodeNums of its first free node (Begin) and of its first BotFixed node
/// (End). Any range may be empty. An unset marker leaves the free range open
/// at that end, so a side without markers is all free.
///
///   | TopFixed   epilogue clones of a one-region predecessor, no depth
/// ----- PreFree.Begin
///   | Free       predecessor bottom-region instructions
/// ----- PreFree.End
///   | BotFixed   prologue clones or the loop tail, PreDepth -3 -2 -1
/// ----- Boundary
///   | TopFixed   epilogue clones, PostDepth 0 1 2
/// ----- PostFree.Begin
///   | Free       successor top-region instructions
/// ----- PostFree.End
///   | BotFixed   prologue clones of a one-region successor, no depth
///
/// Each side is a BoundaryDistances object: a vector of those signed
/// distances, indexed by NodeNum relative to the start of that side (0 for
/// pre-boundary, Boundary for post-boundary), plus a region maximum. Call
/// allocateDepths() once all nodes are added so the vectors are sized to each
/// side. An absent entry means that node has no stored distance. Recording an
/// instruction that is not in the matching pre/post index is ignored for the
/// vector but still updates the region maximum. The no-instruction overload
/// exists for empty bundles (NOPs). Negative distances are allowed.
///
/// In practice, SUnits and their dependences are invariant after first
/// construction. PostDepth is variant, and lazily re-evaluated by algorithms
/// working on the predecessor block. The distances may change each time the
/// successor block is scheduled.
class InterBlockEdges : public DataDependenceHelper {
  /// MachineInstr to SUnit NodeNum. The same instruction may appear on both
  /// sides of the boundary, so predecessor and successor keep separate maps.
  using IndexMap = std::map<MachineInstr *, unsigned>;

public:
  /// Per-node signed cycle distances from the CFG boundary for one side,
  /// indexed by NodeNum - Base, plus the maximum distance recorded for that
  /// region. \p Nodes maps a MachineInstr to its SUnit NodeNum.
  class BoundaryDistances {
    const IndexMap &Nodes;
    /// First SUnit NodeNum of this side (0 pre-boundary, Boundary post).
    unsigned Base = 0;
    SmallVector<std::optional<int>, 8> Distances;
    int RegionMax = 0;

  public:
    explicit BoundaryDistances(const IndexMap &Nodes) : Nodes(Nodes) {}

    /// Size \p Distances for NodeNums in [BaseNodeNum, BaseNodeNum + NumNodes).
    void allocate(unsigned BaseNodeNum, unsigned NumNodes);

    /// Drop recorded distances but keep the allocation from allocate().
    void clear();

    /// Drop allocation as well as recorded distances.
    void reset();

    /// Record distance \p Dist for \p MI. An instruction missing from Nodes is
    /// ignored for the vector, but the region maximum is still updated: the
    /// caller has found code at this cycle (a bundle interleaved with Fixed
    /// instructions, or a BottomFixed instruction outside the first
    /// iteration). Requires a prior allocate() that covers \p MI's NodeNum.
    void record(MachineInstr *MI, int Dist);

    /// Record a cycle that is not represented by a MachineInstr, for instance
    /// an empty bundle.
    void record(int Dist) { RegionMax = std::max(RegionMax, Dist); }

    /// Recorded distance of \p SU, or \p Default if none has been recorded (for
    /// example, the instruction is beyond the conflict horizon).
    int getDistanceOr(const SUnit *SU, int Default) const {
      return getDistance(SU).value_or(Default);
    }

    /// Recorded distance of \p SU, or nullopt if none has been recorded or
    /// \p SU is outside this side (e.g. ExitSU).
    std::optional<int> getDistance(const SUnit *SU) const;

    int getRegionMax() const { return RegionMax; }
  };

private:
  // The predecessor block feeding instructions before the boundary.
  MachineBasicBlock *Pred = nullptr;
  // The successor block feeding instructions after the boundary.
  MachineBasicBlock *Succ = nullptr;
  // The boundary between Pred and Succ nodes. Boundary holds the index of
  // the first post-boundary node. This is equal to its NodeNum.
  std::optional<unsigned> Boundary;
  /// Free range of one side, [Begin, End). Nodes of that side outside it are
  /// fixed. An unset end leaves the range open there.
  struct FreeRange {
    std::optional<unsigned> Begin;
    std::optional<unsigned> End;

    bool isFixed(unsigned NodeNum) const {
      return (Begin && NodeNum < *Begin) || (End && NodeNum >= *End);
    }
    void clear() {
      Begin.reset();
      End.reset();
    }
  };

  FreeRange PreFree;
  FreeRange PostFree;

  FreeRange &currentFreeRange() { return Boundary ? PostFree : PreFree; }
  const FreeRange &freeRangeOf(const SUnit &SU) const {
    return isPredecessorNode(&SU) ? PreFree : PostFree;
  }
  // When true, memory edges crossing the boundary are suppressed.
  bool SafeToIgnoreMemDeps = false;

  IndexMap PredMap;
  IndexMap SuccMap;

  /// Signed distances of pre-boundary SUnits (last cycle is -1).
  BoundaryDistances PreDepths{PredMap};
  /// Signed distances of post-boundary SUnits (first cycle is 0).
  BoundaryDistances PostDepths{SuccMap};

  bool mayAlias(SUnit *SUa, SUnit *SUb, bool TBAA) override;

  /// Add the edges between every fixed node and every free node. Fixed nodes
  /// get no edges among themselves, as their cycles are set.
  void addFixedNodeEdges(ArrayRef<InstrEvents> NodeEvents) override;

public:
  InterBlockEdges(const MachineSchedContext &Context,
                  bool SafeToIgnoreMemDeps = false,
                  MachineBasicBlock *Pred = nullptr,
                  MachineBasicBlock *Succ = nullptr)
      : DataDependenceHelper(Context, true, true), Pred(Pred), Succ(Succ),
        SafeToIgnoreMemDeps(SafeToIgnoreMemDeps) {}

  MachineBasicBlock *getPred() const { return Pred; }
  MachineBasicBlock *getSucc() const { return Succ; }

  /// Add a MI as a Node to the DAG.
  void addNode(MachineInstr *MI);

  /// Mark the boundary between the predecessor block and the successor block.
  /// Nodes added before are part of the predecessor, nodes added after are
  /// part of the successor.
  void markBoundary();

  /// Pre-size PreDepths and PostDepths to the pre- and post-boundary NodeNum
  /// ranges. Call after every node has been added and before recording depths.
  void allocateDepths();

  /// Start and end the free range of the current side: the predecessor
  /// before markBoundary(), the successor after it. Nodes added before
  /// markFreeBegin() are TopFixed, nodes added after markFreeEnd() BotFixed.
  void markFreeBegin();
  void markFreeEnd();

  /// To iterate forward across the SUnits of the underlying DDG.
  auto begin() { return SUnits.begin(); }
  auto begin() const { return SUnits.begin(); }
  auto end() { return SUnits.end(); }
  auto end() const { return SUnits.end(); }

  /// The following two methods are used to find the cross-boundary edges,
  /// by starting from a pre-boundary node and selecting its successor edges
  /// that connect to a post-boundary node.
  /// ---
  /// Retrieve the SUnit that represents MI's instance before the
  /// boundary, null if not found.
  const SUnit *getPreBoundaryNode(MachineInstr *MI) const;

  /// Retrieve the SUnit that represents MI's instance after the
  /// boundary, null if not found.
  const SUnit *getPostBoundaryNode(MachineInstr *MI) const;

  /// Check whether SU represents an instruction before the boundary.
  bool isPredecessorNode(const SUnit *SU) const;

  /// True when SU is a BotFixed pre-boundary node: its NodeNum is at or after
  /// PreFree.End and still before the CFG boundary. These carry PreDepth.
  bool isFixedPreBoundaryNode(const SUnit *SU) const;

  /// True when SU is a TopFixed post-boundary node: at or after the CFG
  /// boundary and before PostFree.Begin. These are the successor's epilogue
  /// clones and carry PostDepth.
  bool isFixedPostBoundaryNode(const SUnit *SU) const;

  /// True when SU is a free post-boundary node: an instruction of the
  /// successor's free range, not ExitSU or another DAG boundary node.
  bool isFreePostBoundaryNode(const SUnit *SU) const;

  /// True when SU lies outside the free range of its side.
  bool isFixedNode(const SUnit &SU) const override;

  /// Check whether SU represents an instruction after the boundary.
  bool isPostBoundaryNode(const SUnit *SU) const;

  /// Pre-boundary height interface.
  /// Return the longest dependence chain that leads from each pre-boundary
  /// node to the end of the predecessor block, keyed by NodeNum. This is the
  /// mirror of PostDepths: a producer with height H has H cycles of its
  /// latency already covered by the predecessor before control reaches the
  /// successor.
  ///
  /// Chains are cut at the boundary, so a node whose only consumers are in
  /// the successor has no entry, which is equivalent to a height of zero.
  /// The values are static lower bounds derived from the DDG alone; they do
  /// not depend on the predecessor being scheduled.
  std::map<unsigned, int> computePreHeights() const;

  BoundaryDistances &getPreDepths() { return PreDepths; }
  const BoundaryDistances &getPreDepths() const { return PreDepths; }
  BoundaryDistances &getPostDepths() { return PostDepths; }
  const BoundaryDistances &getPostDepths() const { return PostDepths; }

  // Clear DAG and recorded depths.
  void clear();
};

} // namespace AIE
} // namespace llvm

#endif // LLVM_LIB_TARGET_AIE_AIEDATADEPENDENCEHELPER_H
