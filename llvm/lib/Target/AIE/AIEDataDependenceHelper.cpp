//===- AIEDataDependenceHelper.cpp - Inter-block DAG --------------------- ===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2024-2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//

#include "AIEDataDependenceHelper.h"
#include "AIEBaseInstrInfo.h"
#include "AIEBaseSubtarget.h"
#include "llvm/ADT/STLExtras.h"
#include "llvm/ADT/iterator_range.h"
#include "llvm/CodeGen/MachineFrameInfo.h"
#include "llvm/CodeGen/MachineInstr.h"
#include "llvm/CodeGen/MachineRegisterInfo.h"
#include "llvm/CodeGen/ScheduleDAGInstrs.h"
#include "llvm/CodeGen/TargetInstrInfo.h"
#include "llvm/CodeGen/TargetSubtargetInfo.h"
#include "llvm/MC/MCInstrItineraries.h"
#include "llvm/Support/Debug.h"
#include "llvm/Support/raw_ostream.h"
#include <algorithm>

#define DEBUG_TYPE "aie-datadependencehelper"

namespace llvm::AIE {

// This option facilitates experimenting and unit tests
static cl::opt<bool>
    MemDeps("aie-dep-helper-memdeps", cl::Hidden, cl::init(true),
            cl::desc("Allow memory dependences in DataDependenceHelper "));

static cl::opt<bool> VerifyPairEdges(
    "aie-dep-helper-verify-pair-edges", cl::Hidden, cl::init(false),
    cl::desc("Check that the edges built by DataDependenceHelper are also "
             "derived pairwise from the instruction events"));

DataDependenceHelper::DataDependenceHelper(const MachineSchedContext &Context,
                                           bool AddMutators,
                                           bool ExactLatencies)
    : ScheduleDAGInstrs(*Context.MF, Context.MLI), Context(Context),
      AIETII(static_cast<const AIEBaseSubtarget &>(Context.MF->getSubtarget())
                 .getInstrInfo()),
      Itins(Context.MF->getSubtarget().getInstrItineraryData()),
      ExactLatencies(ExactLatencies) {
  assert(Itins && !Itins->isEmpty() &&
         "AIE always has complete itinerary data");
  if (!AddMutators)
    return;

  auto &Subtarget = Context.MF->getSubtarget();
  auto TT = Subtarget.getTargetTriple();
  for (auto &M :
       AIEBaseSubtarget::getDDGMutationsImpl(TT, ExactLatencies, Context.AA)) {
    Mutations.emplace_back(std::move(M));
  }
}

class DataDependenceHelper::BuildState {
  SUnit *ExitSU;
  bool TrackLaneMasks;
  // The events of the SUnits of the DAG, indexed by NodeNum, and of the
  // instruction of its exit node, if any.
  std::vector<InstrEvents> NodeEvents;
  std::optional<InstrEvents> ExitEvents;

public:
  BuildState(const DataDependenceHelper &DDH, ScheduleDAGInstrs &Target,
             bool TrackLanes);

  // The exit node that edges are attached to.
  SUnit *getExitSU() const { return ExitSU; }
  bool trackLaneMasks() const { return TrackLaneMasks; }
  ArrayRef<InstrEvents> getNodeEvents() const { return NodeEvents; }
  // The events of SU, null for an exit node without instruction.
  const InstrEvents *getEvents(const SUnit *SU) const;
};

DataDependenceHelper::BuildState::BuildState(const DataDependenceHelper &DDH,
                                             ScheduleDAGInstrs &Target,
                                             bool TrackLanes)
    : ExitSU(&Target.ExitSU), TrackLaneMasks(TrackLanes) {
  NodeEvents.reserve(Target.SUnits.size());
  for (SUnit &SU : Target.SUnits) {
    assert(SU.NodeNum == NodeEvents.size() && "NodeNum must index SUnits");
    NodeEvents.push_back(DDH.computeEvents(SU));
  }
  if (Target.ExitSU.getInstr())
    ExitEvents.emplace(DDH.computeEvents(Target.ExitSU));
}

const InstrEvents *
DataDependenceHelper::BuildState::getEvents(const SUnit *SU) const {
  if (SU == ExitSU)
    return ExitEvents ? &*ExitEvents : nullptr;
  assert(SU->NodeNum < NodeEvents.size() && "Node without events");
  return &NodeEvents[SU->NodeNum];
}

// The memory accesses of the nodes visited so far, used to add the chain
// dependences of the next one.
class DataDependenceHelper::ChainMaps {
public:
  Value2SUsMap Stores;
  Value2SUsMap Loads{/*lat=*/1};
  Value2SUsMap NonAliasStores;
  Value2SUsMap NonAliasLoads{/*lat=*/1};
};

void DataDependenceHelper::addPhysRegDataDeps(const BuildState &S, SUnit *SU,
                                              unsigned OperIdx) {
  const MachineOperand &MO = SU->getInstr()->getOperand(OperIdx);
  assert(MO.isDef() && "expect physreg def");
  const Register Reg = MO.getReg();
  for (const MCRegUnit Unit : TRI->regunits(Reg)) {
    for (RegUnit2SUnitsMap::iterator I = Uses.find(Unit); I != Uses.end();
         ++I) {
      SUnit *UseSU = I->SU;
      if (UseSU == SU)
        continue;
      const int UseOpIdx = I->OpIdx;
      SDep Dep;
      if (UseOpIdx < 0) {
        Dep = SDep(SU, SDep::Artificial);
      } else {
        SU->hasPhysRegDefs = true;
        const Register UseReg =
            UseSU->getInstr()->getOperand(UseOpIdx).getReg();
        Dep = SDep(SU, SDep::Data, UseReg);
      }
      addNodeDep(S, SU, OperIdx, UseSU, UseOpIdx, Dep);
    }
  }
}

void DataDependenceHelper::addPhysRegDeps(const BuildState &S, SUnit *SU,
                                          unsigned OperIdx) {
  MachineInstr *MI = SU->getInstr();
  MachineOperand &MO = MI->getOperand(OperIdx);
  const Register Reg = MO.getReg();
  if (MRI.isConstantPhysReg(Reg))
    return;

  const SDep::Kind Kind = MO.isUse() ? SDep::Anti : SDep::Output;
  for (const MCRegUnit Unit : TRI->regunits(Reg)) {
    for (RegUnit2SUnitsMap::iterator I = Defs.find(Unit); I != Defs.end();
         ++I) {
      SUnit *DefSU = I->SU;
      if (DefSU == S.getExitSU())
        continue;
      MachineInstr *DefInstr = DefSU->getInstr();
      MachineOperand &DefMO = DefInstr->getOperand(I->OpIdx);
      if (DefSU != SU &&
          (Kind != SDep::Output || !MO.isDead() || !DefMO.isDead())) {
        SDep Dep(SU, Kind, DefMO.getReg());
        addNodeDep(S, SU, OperIdx, DefSU, I->OpIdx, Dep);
      }
    }
  }

  if (MO.isUse()) {
    SU->hasPhysRegUses = true;
    for (const MCRegUnit Unit : TRI->regunits(Reg))
      Uses.insert(PhysRegSUOper(SU, OperIdx, Unit));
    if (RemoveKillFlags)
      MO.setIsKill(false);
  } else {
    addPhysRegDataDeps(S, SU, OperIdx);
    // Clear previous uses and defs of this register and its subregisters.
    // Targets can ask to keep all pairwise edges on a register, e.g. so a
    // mutation can drop one without losing the transitively pruned ones.
    if (!TRI->shouldRetainAllPhysRegDeps(Reg)) {
      for (const MCRegUnit Unit : TRI->regunits(Reg)) {
        Uses.eraseAll(Unit);
        if (!MO.isDead())
          Defs.eraseAll(Unit);
      }
    }
    if (MO.isDead() && SU->isCall) {
      for (const MCRegUnit Unit : TRI->regunits(Reg)) {
        RegUnit2SUnitsMap::RangePair P = Defs.equal_range(Unit);
        RegUnit2SUnitsMap::iterator B = P.first;
        RegUnit2SUnitsMap::iterator It = P.second;
        for (bool isBegin = It == B; !isBegin;) {
          isBegin = (--It) == B;
          if (!It->SU->isCall)
            break;
          It = Defs.erase(It);
        }
      }
    }
    for (const MCRegUnit Unit : TRI->regunits(Reg))
      Defs.insert(PhysRegSUOper(SU, OperIdx, Unit));
  }
}

void DataDependenceHelper::addVRegDefDeps(const BuildState &S, SUnit *SU,
                                          unsigned OperIdx) {
  MachineInstr *MI = SU->getInstr();
  MachineOperand &MO = MI->getOperand(OperIdx);
  const Register Reg = MO.getReg();

  LaneBitmask DefLaneMask;
  LaneBitmask KillLaneMask;
  if (S.trackLaneMasks()) {
    const bool IsKill = MO.getSubReg() == 0 || MO.isUndef();
    DefLaneMask = getLaneMaskForMO(MO);
    KillLaneMask = IsKill ? LaneBitmask::getAll() : DefLaneMask;
    if (MO.getSubReg() != 0 && MO.isUndef()) {
      for (const MachineOperand &OtherMO :
           llvm::drop_begin(MI->operands(), OperIdx + 1))
        if (OtherMO.isReg() && OtherMO.isDef() && OtherMO.getReg() == Reg)
          KillLaneMask &= ~getLaneMaskForMO(OtherMO);
    }
    MO.setIsUndef(false);
  } else {
    DefLaneMask = LaneBitmask::getAll();
    KillLaneMask = LaneBitmask::getAll();
  }

  if (MO.isDead()) {
    assert(deadDefHasNoUse(MO) && "Dead defs should have no uses");
  } else {
    for (VReg2SUnitOperIdxMultiMap::iterator I = CurrentVRegUses.find(Reg),
                                             E = CurrentVRegUses.end();
         I != E;) {
      LaneBitmask LaneMask = I->LaneMask;
      if ((LaneMask & KillLaneMask).none()) {
        ++I;
        continue;
      }
      if ((LaneMask & DefLaneMask).any()) {
        SUnit *UseSU = I->SU;
        SDep Dep(SU, SDep::Data, Reg);
        addNodeDep(S, SU, OperIdx, UseSU, I->OperandIndex, Dep);
      }
      LaneMask &= ~KillLaneMask;
      if (LaneMask.any()) {
        I->LaneMask = LaneMask;
        ++I;
      } else {
        I = CurrentVRegUses.erase(I);
      }
    }
  }

  if (AbandonSingleDefDeps && MRI.hasOneDef(Reg)) {
    return;
  }

  LaneBitmask LaneMask = DefLaneMask;
  for (VReg2SUnitOperIdx &V2SU :
       make_range(CurrentVRegDefs.find(Reg), CurrentVRegDefs.end())) {
    if ((V2SU.LaneMask & LaneMask).none())
      continue;
    SUnit *DefSU = V2SU.SU;
    if (DefSU == SU)
      continue;
    SDep Dep(SU, SDep::Output, Reg);
    addNodeDep(S, SU, OperIdx, DefSU, V2SU.OperandIndex, Dep);
    const LaneBitmask OverlapMask = V2SU.LaneMask & LaneMask;
    const LaneBitmask NonOverlapMask = V2SU.LaneMask & ~LaneMask;
    V2SU.SU = SU;
    V2SU.LaneMask = OverlapMask;
    V2SU.OperandIndex = OperIdx;
    if (NonOverlapMask.any())
      CurrentVRegDefs.insert(
          VReg2SUnitOperIdx(Reg, NonOverlapMask, V2SU.OperandIndex, DefSU));
  }
  if (LaneMask.any())
    CurrentVRegDefs.insert(VReg2SUnitOperIdx(Reg, LaneMask, OperIdx, SU));
}

void DataDependenceHelper::addVRegUseDeps(const BuildState &S, SUnit *SU,
                                          unsigned OperIdx) {
  const MachineInstr *MI = SU->getInstr();
  const MachineOperand &MO = MI->getOperand(OperIdx);
  const Register Reg = MO.getReg();
  const LaneBitmask LaneMask =
      S.trackLaneMasks() ? getLaneMaskForMO(MO) : LaneBitmask::getAll();
  CurrentVRegUses.insert(VReg2SUnitOperIdx(Reg, LaneMask, OperIdx, SU));
  for (VReg2SUnitOperIdx &V2SU :
       make_range(CurrentVRegDefs.find(Reg), CurrentVRegDefs.end())) {
    if ((V2SU.LaneMask & LaneMask).none())
      continue;
    if (V2SU.SU == SU)
      continue;
    SDep Dep(SU, SDep::Anti, Reg);
    addNodeDep(S, SU, OperIdx, V2SU.SU, V2SU.OperandIndex, Dep);
  }
}

void DataDependenceHelper::addExitInstrUseDeps(const BuildState &S) {
  const MachineInstr *ExitMI = S.getExitSU()->getInstr();
  if (!ExitMI)
    return;

  const MCInstrDesc &MIDesc = ExitMI->getDesc();
  for (const MachineOperand &MO : ExitMI->all_uses()) {
    const unsigned OpIdx = MO.getOperandNo();
    const Register Reg = MO.getReg();
    if (Reg.isPhysical()) {
      // The operand index is used to retrieve the operand use cycle from the
      // scheduling model. A "fake" operand, e.g. an argument register of a
      // call, may have no entry there. Pass -1 in that case, which makes
      // addPhysRegDataDeps add an artificial dependence.
      const bool IsRealUse = OpIdx < MIDesc.getNumOperands() ||
                             MIDesc.hasImplicitUseOfPhysReg(Reg);
      for (const MCRegUnit Unit : TRI->regunits(Reg))
        Uses.insert(PhysRegSUOper(S.getExitSU(), IsRealUse ? OpIdx : -1, Unit));
    } else if (Reg.isVirtual() && MO.readsReg()) {
      addVRegUseDeps(S, S.getExitSU(), OpIdx);
    }
  }
}

void DataDependenceHelper::addSuccessorLiveInDeps(const BuildState &S) {
  // A call or barrier uses only its explicit operands.
  const MachineInstr *ExitMI = S.getExitSU()->getInstr();
  if (ExitMI && (ExitMI->isCall() || ExitMI->isBarrier()))
    return;

  // For others, e.g. fallthrough or conditional branch, assume that the exit
  // uses all the registers that are live into the successor blocks.
  for (const MachineBasicBlock *Succ : BB->successors()) {
    for (const auto &LI : Succ->liveins()) {
      for (MCRegUnitMaskIterator U(LI.PhysReg, TRI); U.isValid(); ++U) {
        const auto [Unit, Mask] = *U;
        if ((Mask & LI.LaneMask).any() && !Uses.contains(Unit))
          Uses.insert(PhysRegSUOper(S.getExitSU(), -1, Unit));
      }
    }
  }
}

void DataDependenceHelper::addSchedBarrierDeps(const BuildState &S) {
  addExitInstrUseDeps(S);

  // DAG construction can run with BB = nullptr. In that mode, the region is
  // fully defined by its SUnits, ExitSU and EntrySU, and the caller does not
  // rely on BB or region iterators.
  if (!BB)
    return;
  addSuccessorLiveInDeps(S);
}

bool DataDependenceHelper::handleRegEvents(const BuildState &S, SUnit *SU) {
  MachineInstr &MI = *SU->getInstr();
  bool HasVRegDef = false;
  const unsigned N = MI.getNumOperands();
  for (unsigned OpIdx = 0; OpIdx != N; ++OpIdx) {
    const MachineOperand &MO = MI.getOperand(OpIdx);
    if (!MO.isReg() || !MO.isDef())
      continue;
    const Register Reg = MO.getReg();
    if (Reg.isPhysical()) {
      addPhysRegDeps(S, SU, OpIdx);
    } else if (Reg.isVirtual()) {
      HasVRegDef = true;
      addVRegDefDeps(S, SU, OpIdx);
    }
  }
  for (unsigned OpIdx = 0; OpIdx != N; ++OpIdx) {
    const MachineOperand &MO = MI.getOperand(OpIdx);
    if (!MO.isReg() || !MO.isUse())
      continue;
    const Register Reg = MO.getReg();
    if (Reg.isPhysical()) {
      addPhysRegDeps(S, SU, OpIdx);
    } else if (Reg.isVirtual() && MO.readsReg()) {
      addVRegUseDeps(S, SU, OpIdx);
    }
  }
  return HasVRegDef;
}

int DataDependenceHelper::defaultDefLatency(const MachineInstr &DefMI) const {
  if (DefMI.isTransient())
    return 0;
  if (DefMI.mayLoad())
    return 5;
  return 1;
}

int DataDependenceHelper::fallbackDataLatency(const MachineInstr &DefMI) const {
  assert(!ExactLatencies && "Exact latencies require complete itinerary data");
  return std::max(computeLatency(&DefMI), defaultDefLatency(DefMI));
}

int DataDependenceHelper::computeDataLatency(const InstrEvents &Def,
                                             unsigned DefOpIdx,
                                             const InstrEvents &Use,
                                             unsigned UseOpIdx) const {
  const bool Static = hasStaticOperands(Def, DefOpIdx, Use, UseOpIdx);
  const std::optional<int> Lat = AIETII->getSignedOperandLatency(
      Itins, Def.getInstr(), Def.getSchedClass(), DefOpIdx, Use.getInstr(),
      Use.getSchedClass(), UseOpIdx, SDep::Data);
  if (!Lat) {
    assert(!MF.getProperties().hasProperty(
               MachineFunctionProperties::Property::NoVRegs) &&
           "Only pre-RA instructions may lack scheduling info");
    return fallbackDataLatency(Def.getInstr());
  }
  // The latency is signed where the itineraries describe both operands.
  // Elsewhere, negative latencies are capped at 0.
  return Static ? *Lat : std::max(0, *Lat);
}

int DataDependenceHelper::computeUnknownUseLatency(const MachineInstr &DefMI,
                                                   unsigned DefOpIdx) const {
  // This uses the schedule class of the descriptor, without resolving it from
  // the register classes of the operands.
  const unsigned DefClass = DefMI.getDesc().getSchedClass();
  if (const std::optional<unsigned> Cycle =
          Itins->getOperandCycle(DefClass, DefOpIdx))
    return static_cast<int>(*Cycle);
  return fallbackDataLatency(DefMI);
}

// An operand that was added dynamically, i.e. it is not described by the
// instruction descriptor, carries no latency information.
static bool isImplicitPseudoOperand(const MachineInstr &MI, unsigned OpIdx) {
  const MCInstrDesc &Desc = MI.getDesc();
  const MachineOperand &MO = MI.getOperand(OpIdx);
  const Register Reg = MO.getReg();
  const bool Described = MO.isDef() ? Desc.hasImplicitDefOfPhysReg(Reg)
                                    : Desc.hasImplicitUseOfPhysReg(Reg);
  return OpIdx >= Desc.getNumOperands() && !Described;
}

InstrEvents DataDependenceHelper::computeEvents(const MachineInstr &MI) const {
  return buildEvents(MI, /*SU=*/nullptr);
}

InstrEvents DataDependenceHelper::computeEvents(SUnit &SU) const {
  return buildEvents(*SU.getInstr(), &SU);
}

InstrEvents DataDependenceHelper::buildEvents(const MachineInstr &MI,
                                              SUnit *SU) const {
  const MCInstrDesc &Desc = MI.getDesc();
  const unsigned NumStaticOps =
      Desc.NumOperands + Desc.NumImplicitDefs + Desc.NumImplicitUses;
  SmallVector<Event, 4> Events;
  for (const MachineOperand &MO : MI.operands()) {
    if (!MO.isReg() || !MO.getReg().isValid())
      continue;
    const unsigned OpIdx = MO.getOperandNo();
    Events.emplace_back(std::in_place_type<RegEvent>, MO.getReg(), OpIdx,
                        MO.isDef(), MO.isDead(), MO.readsReg(),
                        OpIdx < NumStaticOps,
                        isImplicitPseudoOperand(MI, OpIdx));
  }
  UnderlyingObjectsVector Objects;
  appendMemoryEvents(MI, Events, Objects);
  const unsigned SchedClass = AIETII->getSchedClass(Desc, MI.operands(), MRI);
  return InstrEvents(MI, SU, SchedClass, std::move(Events), std::move(Objects));
}

void DataDependenceHelper::appendMemoryEvents(
    const MachineInstr &MI, SmallVectorImpl<Event> &Events,
    UnderlyingObjectsVector &Objects) const {
  // A global memory object is ordered as a whole, so its accesses need no
  // events of their own.
  if (AIETII->isGlobalMemoryObject(&MI)) {
    Events.emplace_back(std::in_place_type<BarrierEvent>);
    return;
  }
  const bool IsStore = MI.mayStore();
  if (!IsStore && !(MI.mayLoad() && !MI.isDereferenceableInvariantLoad()))
    return;
  const bool ObjectsKnown = getUnderlyingObjectsForInstr(
      &MI, MF.getFrameInfo(), Objects, MF.getDataLayout());
  Events.emplace_back(std::in_place_type<MemEvent>, IsStore, ObjectsKnown);
}

bool DataDependenceHelper::isImplicitPseudoEdge(const InstrEvents &Src,
                                                int SrcOpIdx,
                                                const InstrEvents *Dst,
                                                int DstOpIdx) const {
  const RegEvent &SrcEvent = Src.getRegEvent(SrcOpIdx);
  if (!SrcEvent.Reg.isPhysical())
    return false;
  if (SrcEvent.IsImplicitPseudo)
    return true;
  return DstOpIdx >= 0 && Dst->getRegEvent(DstOpIdx).IsImplicitPseudo;
}

void DataDependenceHelper::setLatency(const SUnit &Src,
                                      const InstrEvents &SrcEvents,
                                      int SrcOpIdx, const SUnit &Dst,
                                      const InstrEvents *DstEvents,
                                      int DstOpIdx, SDep &Dep) const {
  // Artificial edges go to a physical register use without use operand. Their
  // latency is that of the def, and they are not needed for correctness.
  const bool Pseudo =
      isImplicitPseudoEdge(SrcEvents, SrcOpIdx, DstEvents, DstOpIdx);
  if (Dep.isArtificial()) {
    Dep.setSignedLatency(
        Pseudo ? 0 : computeUnknownUseLatency(SrcEvents.getInstr(), SrcOpIdx));
    return;
  }
  assert(DstEvents && SrcOpIdx >= 0 && DstOpIdx >= 0);

  const SDep::Kind Kind = Dep.getKind();
  if (Kind == SDep::Data && !Pseudo) {
    Dep.setSignedLatency(
        computeDataLatency(SrcEvents, SrcOpIdx, *DstEvents, DstOpIdx));
    return;
  }

  // Pseudo data edges and output edges start at a zero latency, anti edges at
  // the default latency of their kind. The signed operand latency of the
  // itineraries replaces it where those describe both operands.
  if (Kind == SDep::Data || Kind == SDep::Output)
    Dep.setSignedLatency(0);

  // WAW dependences on virtual registers keep a zero latency in pre-RA
  // scheduling. In post-RA scheduling (exact latencies), a virtual register of
  // the post-pipeliner's virtual modes stands for one physical register: the
  // later write must land after the earlier one, as for physical registers.
  // An instruction and its copy in the next iteration write II cycles apart;
  // that edge keeps a zero latency.
  if (Kind == SDep::Output && Dep.getReg().isVirtual() &&
      (!ExactLatencies ||
       (PipeliningNInstr > 0 &&
        Src.NodeNum % PipeliningNInstr == Dst.NodeNum % PipeliningNInstr)))
    return;

  if (const std::optional<int> Lat = getSignedOperandLatency(
          SrcEvents, SrcOpIdx, *DstEvents, DstOpIdx, Kind))
    Dep.setSignedLatency(*Lat);
}

bool DataDependenceHelper::hasStaticOperands(const InstrEvents &Src,
                                             unsigned SrcOpIdx,
                                             const InstrEvents &Dst,
                                             unsigned DstOpIdx) const {
  if (Src.getRegEvent(SrcOpIdx).IsStatic && Dst.getRegEvent(DstOpIdx).IsStatic)
    return true;
  LLVM_DEBUG(llvm::dbgs() << "Warning!: No latency for dynamic op #" << SrcOpIdx
                          << " in " << Src.getInstr() << "Or op #" << DstOpIdx
                          << " in " << Dst.getInstr() << "\n");
  return false;
}

std::optional<int> DataDependenceHelper::getSignedOperandLatency(
    const InstrEvents &Src, unsigned SrcOpIdx, const InstrEvents &Dst,
    unsigned DstOpIdx, SDep::Kind Kind) const {
  // Itineraries do not describe implicit operands that were added dynamically,
  // i.e. those that are not part of the static MCInstrDesc.
  if (!hasStaticOperands(Src, SrcOpIdx, Dst, DstOpIdx))
    return std::nullopt;

  return AIETII->getSignedOperandLatency(
      Itins, Src.getInstr(), Src.getSchedClass(), SrcOpIdx, Dst.getInstr(),
      Dst.getSchedClass(), DstOpIdx, Kind);
}

bool DataDependenceHelper::addDep(SUnit *Src, int SrcOpIdx, SUnit *Dst,
                                  int DstOpIdx, SDep Dep) {
  const InstrEvents SrcEvents = computeEvents(*Src->getInstr());
  std::optional<InstrEvents> DstEvents;
  if (const MachineInstr *DstMI = Dst->getInstr())
    DstEvents.emplace(computeEvents(*DstMI));
  return addEventDep(Src, SrcEvents, SrcOpIdx, Dst,
                     DstEvents ? &*DstEvents : nullptr, DstOpIdx, Dep,
                     /*ExitSU=*/nullptr);
}

bool DataDependenceHelper::addNodeDep(const BuildState &S, SUnit *Src,
                                      int SrcOpIdx, SUnit *Dst, int DstOpIdx,
                                      SDep Dep) {
  const InstrEvents *SrcEvents = S.getEvents(Src);
  assert(SrcEvents && "The source of a dependence has an instruction");
  return addEventDep(Src, *SrcEvents, SrcOpIdx, Dst, S.getEvents(Dst), DstOpIdx,
                     Dep, S.getExitSU());
}

bool DataDependenceHelper::addEventDep(SUnit *Src, const InstrEvents &SrcEvents,
                                       int SrcOpIdx, SUnit *Dst,
                                       const InstrEvents *DstEvents,
                                       int DstOpIdx, SDep Dep,
                                       const SUnit *ExitSU) {
  // Edges to ExitSU carry no latency when latencies are exact, as
  // RegionEndEdges sets those afterwards.
  if (ExactLatencies && Dst == ExitSU) {
    Dep.setSignedLatency(0);
    Dst->addPred(Dep);
    return true;
  }

  setLatency(*Src, SrcEvents, SrcOpIdx, *Dst, DstEvents, DstOpIdx, Dep);
  Dst->addPred(Dep);
  return true;
}

int DataDependenceHelper::computeLatency(const MachineInstr *MI) const {
  return static_cast<int>(AIETII->getInstrLatency(Itins, *MI));
}

void DataDependenceHelper::addPairEdges(const InstrEvents &Src,
                                        const InstrEvents &Dst,
                                        bool TrackLaneMasks,
                                        RegPairFilter Filter) {
  assert(Src.getNode() && Dst.getNode() &&
         "Pair edges need events that are bound to nodes");
  assert(Src.getNode() != Dst.getNode() && "No edges from a node to itself");
  const auto AddBarrier = [&]() {
    Dst.getNode()->addPredBarrier(Src.getNode());
  };
  const auto Rules = makeVisitor(
      [&](const RegEvent &S, const RegEvent &D) {
        if (!Filter || Filter(S, D))
          addRegPairEdge(Src, S, Dst, D, TrackLaneMasks);
      },
      [&](const MemEvent &S, const MemEvent &D) {
        addMemPairEdge(Src, S, Dst, D);
      },
      [&](const BarrierEvent &, const BarrierEvent &) { AddBarrier(); },
      [&](const BarrierEvent &, const MemEvent &) { AddBarrier(); },
      [&](const MemEvent &, const BarrierEvent &) { AddBarrier(); },
      [](const auto &, const auto &) {});
  for (const Event &S : Src.getEvents())
    for (const Event &D : Dst.getEvents())
      std::visit(Rules, S, D);
}

void DataDependenceHelper::addRegionPairEdges(ArrayRef<InstrEvents> Src,
                                              ArrayRef<InstrEvents> Dst,
                                              bool TrackLaneMasks,
                                              RegionPairFilter Filter) {
  for (const InstrEvents &SrcEvents : Src) {
    for (const InstrEvents &DstEvents : Dst) {
      const auto PairFilter = [&](const RegEvent &SrcReg,
                                  const RegEvent &DstReg) {
        return !Filter || Filter(SrcEvents, SrcReg, DstEvents, DstReg);
      };
      addPairEdges(SrcEvents, DstEvents, TrackLaneMasks, PairFilter);
    }
  }
}

void DataDependenceHelper::addRegPairEdge(const InstrEvents &Src,
                                          const RegEvent &SrcReg,
                                          const InstrEvents &Dst,
                                          const RegEvent &DstReg,
                                          bool TrackLaneMasks) {
  if (!SrcReg.IsDef && !DstReg.IsDef)
    return;
  if (SrcReg.Reg.isPhysical() && DstReg.Reg.isPhysical())
    addPhysRegPairEdge(Src, SrcReg, Dst, DstReg);
  else if (SrcReg.Reg.isVirtual() && DstReg.Reg.isVirtual())
    addVRegPairEdge(Src, SrcReg, Dst, DstReg, TrackLaneMasks);
}

// The kind of a register dependence from an access to a later one, at least
// one of which is a def.
static SDep::Kind getRegDepKind(const RegEvent &Src, const RegEvent &Dst) {
  if (Src.IsDef && Dst.IsDef)
    return SDep::Output;
  return Src.IsDef ? SDep::Data : SDep::Anti;
}

void DataDependenceHelper::addPhysRegPairEdge(const InstrEvents &Src,
                                              const RegEvent &SrcReg,
                                              const InstrEvents &Dst,
                                              const RegEvent &DstReg) {
  if (!TRI->regsOverlap(SrcReg.Reg, DstReg.Reg) ||
      MRI.isConstantPhysReg(SrcReg.Reg) || MRI.isConstantPhysReg(DstReg.Reg))
    return;
  const SDep::Kind Kind = getRegDepKind(SrcReg, DstReg);
  // Two dead writes need no order.
  if (Kind == SDep::Output && SrcReg.IsDead && DstReg.IsDead)
    return;
  SUnit *const SrcSU = Src.getNode();
  if (Kind == SDep::Data)
    SrcSU->hasPhysRegDefs = true;
  addEventDep(SrcSU, Src, SrcReg.OpIdx, Dst.getNode(), &Dst, DstReg.OpIdx,
              SDep(SrcSU, Kind, DstReg.Reg), /*ExitSU=*/nullptr);
}

void DataDependenceHelper::addVRegPairEdge(const InstrEvents &Src,
                                           const RegEvent &SrcReg,
                                           const InstrEvents &Dst,
                                           const RegEvent &DstReg,
                                           bool TrackLaneMasks) {
  const Register Reg = SrcReg.Reg;
  if (Reg != DstReg.Reg)
    return;
  // Only uses that read the register are ordered with defs.
  if ((!SrcReg.IsDef && !SrcReg.ReadsReg) ||
      (!DstReg.IsDef && !DstReg.ReadsReg))
    return;
  if (TrackLaneMasks) {
    const LaneBitmask SrcLanes =
        getLaneMaskForMO(Src.getInstr().getOperand(SrcReg.OpIdx));
    const LaneBitmask DstLanes =
        getLaneMaskForMO(Dst.getInstr().getOperand(DstReg.OpIdx));
    if ((SrcLanes & DstLanes).none())
      return;
  }
  const SDep::Kind Kind = getRegDepKind(SrcReg, DstReg);
  // A dead def has no readers. Singly defined registers may be configured to
  // need no ordering of their def with other accesses than its readers.
  if (Kind == SDep::Data && SrcReg.IsDead)
    return;
  if (Kind != SDep::Data && AbandonSingleDefDeps && MRI.hasOneDef(Reg))
    return;
  SUnit *const SrcSU = Src.getNode();
  addEventDep(SrcSU, Src, SrcReg.OpIdx, Dst.getNode(), &Dst, DstReg.OpIdx,
              SDep(SrcSU, Kind, Reg), /*ExitSU=*/nullptr);
}

// True if the memory accesses of A and B may touch a common underlying
// object. Unknown objects may be any object. Known objects are compared by
// value and by whether they may alias other objects.
static bool mayShareObject(const InstrEvents &A, const MemEvent &AMem,
                           const InstrEvents &B, const MemEvent &BMem) {
  if (!AMem.ObjectsKnown || !BMem.ObjectsKnown)
    return true;
  for (const UnderlyingObject &AObj : A.getUnderlyingObjects())
    for (const UnderlyingObject &BObj : B.getUnderlyingObjects())
      if (AObj.getValue() == BObj.getValue() &&
          AObj.mayAlias() == BObj.mayAlias())
        return true;
  return false;
}

void DataDependenceHelper::addMemPairEdge(const InstrEvents &Src,
                                          const MemEvent &SrcMem,
                                          const InstrEvents &Dst,
                                          const MemEvent &DstMem) {
  if (!SrcMem.IsStore && !DstMem.IsStore)
    return;
  if (!mayShareObject(Src, SrcMem, Dst, DstMem))
    return;
  // A load waits one cycle for an earlier store.
  const unsigned Latency = DstMem.IsStore ? 0 : 1;
  addChainDependency(Src.getNode(), Dst.getNode(), Latency);
}

void DataDependenceHelper::buildEdges() {
  DataDependenceHelper::buildEdges(*this);
  for (auto &M : Mutations) {
    M->apply(this);
  }
}

void DataDependenceHelper::buildEdges(ScheduleDAGInstrs &Target,
                                      bool TrackLaneMasks) {
  beginBuild(Target);
  const BuildState S(*this, Target, TrackLaneMasks);
  addFixedNodeEdges(S.getNodeEvents());
  buildRangeEdges(S, Target, 0, Target.SUnits.size());
}

void DataDependenceHelper::buildEdges(ScheduleDAGInstrs &Target,
                                      unsigned BeginNodeNum,
                                      unsigned EndNodeNum,
                                      bool TrackLaneMasks) {
  beginBuild(Target);
  const BuildState S(*this, Target, TrackLaneMasks);
  buildRangeEdges(S, Target, BeginNodeNum, EndNodeNum);
}

void DataDependenceHelper::beginBuild(const ScheduleDAGInstrs &Target) {
  // AIE-specific edge-building. Operates on Target using *this for context.
  // Propagate scheduling settings from Target so helper methods can use them.
  RemoveKillFlags = Target.getRemoveKillFlags();
  // Sync BB so addSchedBarrierDeps() operates on the right region. All edges
  // to the exit are added to Target's ExitSU directly.
  BB = Target.getBB();

  // Initialize DDH's alias analysis. DDH's own addChainDependencies() uses
  // DDH's mayAlias() which in turn uses this AAForDep.
  if (auto *A = Context.AA)
    AAForDep.emplace(*A);
  BarrierChain = nullptr;

  assert(Defs.empty() && Uses.empty() &&
         "Only BuildGraph should update Defs/Uses");
  Defs.setUniverse(TRI->getNumRegUnits());
  Uses.setUniverse(TRI->getNumRegUnits());

  assert(CurrentVRegDefs.empty() && "nobody else should use CurrentVRegDefs");
  assert(CurrentVRegUses.empty() && "nobody else should use CurrentVRegUses");
  const unsigned NumVirtRegs = MRI.getNumVirtRegs();
  CurrentVRegDefs.setUniverse(NumVirtRegs);
  CurrentVRegUses.setUniverse(NumVirtRegs);
}

void DataDependenceHelper::buildRangeEdges(const BuildState &S,
                                           ScheduleDAGInstrs &Target,
                                           unsigned BeginNodeNum,
                                           unsigned EndNodeNum) {
  assert(BeginNodeNum <= EndNodeNum && EndNodeNum <= Target.SUnits.size() &&
         "Node range out of bounds");
  addSchedBarrierDeps(S);

  ChainMaps Chains;
  const MutableArrayRef<SUnit> Range =
      MutableArrayRef<SUnit>(Target.SUnits)
          .slice(BeginNodeNum, EndNodeNum - BeginNodeNum);
  for (SUnit &SU : llvm::reverse(Range))
    if (!isFixedNode(SU))
      addNodeEdges(S, Chains, &SU);

  endBuild(S, Target);
}

void DataDependenceHelper::addNodeEdges(const BuildState &S, ChainMaps &Chains,
                                        SUnit *SU) {
  MachineInstr &MI = *SU->getInstr();
  assert(!MI.isTerminator() && !MI.isPosition() &&
         "AIE does not schedule terminators or labels!");

  const bool HasVRegDef = handleRegEvents(S, SU);
  addExitLatencyDep(S, SU, HasVRegDef);

  if (AIETII->isGlobalMemoryObject(&MI)) {
    addGlobalMemoryObjectDeps(Chains, SU);
    return;
  }

  // The memory event, if any, holds the underlying objects of the access.
  const InstrEvents &Events = *S.getEvents(SU);
  const MemEvent *const Mem = Events.getMemEvent();
  if (!Mem)
    return;

  if (BarrierChain)
    BarrierChain->addPredBarrier(SU);

  const ArrayRef<UnderlyingObject> Objs = Events.getUnderlyingObjects();
  if (Mem->IsStore)
    addStoreChainDeps(Chains, SU, Mem->ObjectsKnown, Objs);
  else
    addLoadChainDeps(Chains, SU, Mem->ObjectsKnown, Objs);
}

void DataDependenceHelper::addExitLatencyDep(const BuildState &S, SUnit *SU,
                                             bool HasVRegDef) {
  // Model the live-out latency of vreg defs and loads without in-region
  // successors. Mutations such as RegionEndEdges may later replace these
  // edges with more precise ones.
  MachineInstr &MI = *SU->getInstr();
  if (SU->NumSuccs != 0 || (!HasVRegDef && !MI.mayLoad()))
    return;
  const int ExitLatency = computeLatency(&MI) - 1;
  if (ExitLatency <= 0)
    return;
  SDep Dep(SU, SDep::Artificial);
  Dep.setSignedLatency(ExitLatency);
  S.getExitSU()->addPred(Dep);
}

void DataDependenceHelper::addGlobalMemoryObjectDeps(ChainMaps &Chains,
                                                     SUnit *SU) {
  if (BarrierChain)
    BarrierChain->addPredBarrier(SU);
  BarrierChain = SU;

  LLVM_DEBUG(llvm::dbgs() << "Global memory object and new barrier chain: SU("
                          << BarrierChain->NodeNum << ").\n");

  // A barrier that does not access memory, e.g. a lock, adds no memory
  // latency: keep the maps so that aliasing accesses get their own edge.
  if (!SU->getInstr()->mayLoadOrStore()) {
    addBarrierDeps(Chains.Stores);
    addBarrierDeps(Chains.Loads);
    addBarrierDeps(Chains.NonAliasStores);
    addBarrierDeps(Chains.NonAliasLoads);
    return;
  }

  addBarrierChain(Chains.Stores);
  addBarrierChain(Chains.Loads);
  addBarrierChain(Chains.NonAliasStores);
  addBarrierChain(Chains.NonAliasLoads);
}

void DataDependenceHelper::addStoreChainDeps(ChainMaps &Chains, SUnit *SU,
                                             bool ObjsFound,
                                             ArrayRef<UnderlyingObject> Objs) {
  if (!ObjsFound) {
    addChainDependencies(SU, Chains.Stores);
    addChainDependencies(SU, Chains.NonAliasStores);
    addChainDependencies(SU, Chains.Loads);
    addChainDependencies(SU, Chains.NonAliasLoads);
    Chains.Stores.insert(SU, UnknownValue);
    return;
  }
  for (const UnderlyingObject &UnderlObj : Objs) {
    const ValueType V = UnderlObj.getValue();
    const bool ThisMayAlias = UnderlObj.mayAlias();
    addChainDependencies(
        SU, ThisMayAlias ? Chains.Stores : Chains.NonAliasStores, V);
    addChainDependencies(SU, ThisMayAlias ? Chains.Loads : Chains.NonAliasLoads,
                         V);
  }
  for (const UnderlyingObject &UnderlObj : Objs) {
    const ValueType V = UnderlObj.getValue();
    const bool ThisMayAlias = UnderlObj.mayAlias();
    (ThisMayAlias ? Chains.Stores : Chains.NonAliasStores).insert(SU, V);
  }
  addChainDependencies(SU, Chains.Loads, UnknownValue);
  addChainDependencies(SU, Chains.Stores, UnknownValue);
}

void DataDependenceHelper::addLoadChainDeps(ChainMaps &Chains, SUnit *SU,
                                            bool ObjsFound,
                                            ArrayRef<UnderlyingObject> Objs) {
  if (!ObjsFound) {
    addChainDependencies(SU, Chains.Stores);
    addChainDependencies(SU, Chains.NonAliasStores);
    Chains.Loads.insert(SU, UnknownValue);
    return;
  }
  for (const UnderlyingObject &UnderlObj : Objs) {
    const ValueType V = UnderlObj.getValue();
    const bool ThisMayAlias = UnderlObj.mayAlias();
    addChainDependencies(
        SU, ThisMayAlias ? Chains.Stores : Chains.NonAliasStores, V);
    (ThisMayAlias ? Chains.Loads : Chains.NonAliasLoads).insert(SU, V);
  }
  addChainDependencies(SU, Chains.Stores, UnknownValue);
}

void DataDependenceHelper::endBuild(const BuildState &S,
                                    ScheduleDAGInstrs &Target) {
  Defs.clear();
  Uses.clear();
  CurrentVRegDefs.clear();
  CurrentVRegUses.clear();
  if (VerifyPairEdges)
    verifyPairEdges(Target, S.trackLaneMasks());
  Target.markTopoDirty();
}

void DataDependenceHelper::verifyPairEdges(const ScheduleDAGInstrs &Target,
                                           bool TrackLaneMasks) {
  // Derive the pairwise edges on a copy of the nodes without edges.
  std::vector<SUnit> Pairwise;
  Pairwise.reserve(Target.SUnits.size());
  for (const SUnit &SU : Target.SUnits)
    Pairwise.emplace_back(SU.getInstr(), SU.NodeNum);
  std::vector<InstrEvents> PairwiseEvents;
  PairwiseEvents.reserve(Pairwise.size());
  for (SUnit &SU : Pairwise)
    PairwiseEvents.push_back(computeEvents(SU));
  for (unsigned I = 0, E = Pairwise.size(); I != E; ++I)
    for (unsigned J = I + 1; J != E; ++J)
      addPairEdges(PairwiseEvents[I], PairwiseEvents[J], TrackLaneMasks);

  for (const SUnit &SU : Target.SUnits) {
    for (const SDep &Dep : SU.Preds) {
      if (Dep.getSUnit()->isBoundaryNode())
        continue;
      SDep Mapped = Dep;
      Mapped.setSUnit(&Pairwise[Dep.getSUnit()->NodeNum]);
      const auto Found =
          find_if(Pairwise[SU.NodeNum].Preds,
                  [&](const SDep &P) { return P.overlaps(Mapped); });
      if (Found != Pairwise[SU.NodeNum].Preds.end() &&
          Found->getSignedLatency() >= Dep.getSignedLatency())
        continue;
      dbgs() << "Edge SU(" << Dep.getSUnit()->NodeNum << ") -> SU("
             << SU.NodeNum << ") latency " << Dep.getSignedLatency() << " ";
      Dep.dump(TRI);
      dbgs() << "\n  from " << *Dep.getSUnit()->getInstr() << "  to "
             << *SU.getInstr();
      if (Found != Pairwise[SU.NodeNum].Preds.end())
        dbgs() << "  pairwise latency " << Found->getSignedLatency() << "\n";
      report_fatal_error("Walk edge not derived pairwise from events");
    }
  }
}

/// Memory deps may only be ignored for load/store pairs. Store/store pairs
/// always go through the regular alias check, to preserve WAW ordering.
static bool canIgnoreMemDep(const SUnit *SUa, const SUnit *SUb) {
  return !(SUa->getInstr()->mayStore() && SUb->getInstr()->mayStore());
}

bool DataDependenceHelper::mayAlias(SUnit *SUa, SUnit *SUb, bool TBAA) {
  if (!MemDeps)
    return false;
  // All memory accesses in the region are proved non-aliasing; skip chain deps,
  // except between two stores.
  if (SafeToIgnoreMemDeps && canIgnoreMemDep(SUa, SUb))
    return false;
  // When building a pipelined schedule, the DAG contains two copies of the
  // loop body. Instructions with NodeNum >= PipeliningNInstr belong to the
  // second copy (the "next iteration"). aliasAcrossVirtualUnrolls() uses the
  // per-copy iteration index to determine whether two accesses across copies
  // can provably not alias.
  if (PipeliningNInstr > 0) {
    const unsigned IterA = SUa->NodeNum / PipeliningNInstr;
    const unsigned IterB = SUb->NodeNum / PipeliningNInstr;
    if (aliasAcrossVirtualUnrolls(SUa->getInstr(), SUb->getInstr(), IterA,
                                  IterB) == AliasResult::NoAlias)
      return false;
  }
  return ScheduleDAGInstrs::mayAlias(SUa, SUb, TBAA);
}

void DataDependenceHelper::addChainDependency(SUnit *SUa, SUnit *SUb,
                                              unsigned Latency) {
  if (!mayAlias(SUa, SUb, shouldUseTBAA()))
    return;
  SDep Dep(SUa, SDep::MayAliasMem);
  Dep.setLatency(Latency);
  SUb->addPred(Dep);
}

void DataDependenceHelper::addBarrierDeps(Value2SUsMap &Map) {
  for (auto &[_, SUs] : Map)
    for (SUnit *SU : SUs)
      SU->addPredBarrier(BarrierChain);
}

void DataDependenceHelper::addChainDependencies(SUnit *SU, SUList &SUs,
                                                unsigned Latency) {
  for (SUnit *Entry : SUs)
    addChainDependency(SU, Entry, Latency);
}

void DataDependenceHelper::addChainDependencies(SUnit *SU,
                                                Value2SUsMap &Val2SUsMap) {
  for (auto &I : Val2SUsMap)
    addChainDependencies(SU, I.second, Val2SUsMap.getTrueMemOrderLatency());
}

void DataDependenceHelper::addChainDependencies(SUnit *SU,
                                                Value2SUsMap &Val2SUsMap,
                                                ValueType V) {
  const Value2SUsMap::iterator Itr = Val2SUsMap.find(V);
  if (Itr != Val2SUsMap.end())
    addChainDependencies(SU, Itr->second, Val2SUsMap.getTrueMemOrderLatency());
}

int DataDependenceHelper::maxDepth() const {
  int MaxDepth = 0;
  for (auto &SU : SUnits) {
    MaxDepth = std::max(MaxDepth, int(SU.getDepth()));
  }
  return MaxDepth;
}

void DataDependenceHelper::dumpDot(raw_ostream &OS,
                                   bool IncludeBoundaries) const {
  OS << "digraph {\n";
  for (auto &SU : SUnits) {
    OS << format("N%d\n", SU.NodeNum);
    for (auto &Dep : SU.Succs) {
      if (!IncludeBoundaries && Dep.getSUnit()->isBoundaryNode()) {
        continue;
      }
      OS << format("N%d -> N%d [label=\"%d\"]\n", SU.NodeNum,
                   Dep.getSUnit()->NodeNum, Dep.getSignedLatency());
    }
  }
  OS << "}\n";
}

void InterBlockEdges::BoundaryDistances::allocate(unsigned BaseNodeNum,
                                                  unsigned NumNodes) {
  Base = BaseNodeNum;
  Distances.assign(NumNodes, std::nullopt);
  RegionMax = 0;
}

void InterBlockEdges::BoundaryDistances::clear() {
  RegionMax = 0;
  std::fill(Distances.begin(), Distances.end(), std::nullopt);
}

void InterBlockEdges::BoundaryDistances::reset() {
  Base = 0;
  Distances.clear();
  RegionMax = 0;
}

void InterBlockEdges::BoundaryDistances::record(MachineInstr *MI, int Dist) {
  RegionMax = std::max(RegionMax, Dist);
  const auto Found = Nodes.find(MI);
  if (Found == Nodes.end())
    return;
  assert(Found->second >= Base &&
         "NodeNum below BoundaryDistances region base");
  const unsigned Idx = Found->second - Base;
  assert(Idx < Distances.size() &&
         "BoundaryDistances not allocated for this NodeNum");
  Distances[Idx] = Dist;
}

std::optional<int>
InterBlockEdges::BoundaryDistances::getDistance(const SUnit *SU) const {
  // ExitSU and other DAG boundary nodes have NodeNums outside the allocated
  // side; treat them as unrecorded so callers can supply a default.
  if (SU->NodeNum < Base)
    return std::nullopt;
  const unsigned Idx = SU->NodeNum - Base;
  if (Idx >= Distances.size())
    return std::nullopt;
  return Distances[Idx];
}

bool InterBlockEdges::NodeRegion::isFixed() const {
  return ThePart != Part::Free;
}

bool InterBlockEdges::NodeRegion::contains(unsigned NodeNum) const {
  return Begin <= NodeNum && NodeNum < End;
}

unsigned InterBlockEdges::getRegionIndex(Side S, Part P) {
  const unsigned SideBase = S == Side::Pre ? 0 : NumPartsPerSide;
  return SideBase + static_cast<unsigned>(P);
}

std::array<InterBlockEdges::NodeRegion, InterBlockEdges::NumRegions>
InterBlockEdges::makeEmptyRegions() {
  std::array<NodeRegion, NumRegions> Empty;
  for (const Side S : {Side::Pre, Side::Post}) {
    for (const Part P : {Part::TopFixed, Part::Free, Part::BotFixed}) {
      NodeRegion &Region = Empty[getRegionIndex(S, P)];
      Region.TheSide = S;
      Region.ThePart = P;
    }
  }
  return Empty;
}

unsigned InterBlockEdges::getBoundaryNodeNum() const {
  return Regions[getRegionIndex(Side::Post, Part::TopFixed)].Begin;
}

void InterBlockEdges::addNode(Side S, MachineInstr *MI) {
  assert(!Sealed && "No nodes can be added once the regions are sealed");
  const auto Index = initSUnit(*MI);
  // Debug and pseudo-probe instructions get no node, as in the generic DAG
  // builder. Regions may contain them, e.g. DBG_VALUEs among the free
  // instructions.
  if (!Index)
    return;
  IndexMap &Nodes = S == Side::Pre ? PredMap : SuccMap;
  Nodes.emplace(MI, *Index);
}

InterBlockEdges::RegionBuilder::RegionBuilder(InterBlockEdges &Edges)
    : Edges(Edges) {
  assert(Edges.SUnits.empty() && !Edges.Sealed &&
         "Regions are built on an empty InterBlockEdges");
}

void InterBlockEdges::RegionBuilder::advanceTo(unsigned Index) {
  assert(Current <= Index && "Regions must be begun in program order");
  const unsigned NumNodes = Edges.SUnits.size();
  while (Current < Index) {
    Edges.Regions[Current].End = NumNodes;
    ++Current;
    if (Current < NumRegions)
      Edges.Regions[Current].Begin = NumNodes;
  }
}

void InterBlockEdges::RegionBuilder::beginRegion(Side S, Part P) {
  advanceTo(getRegionIndex(S, P));
  CurrentSide = S;
}

void InterBlockEdges::RegionBuilder::addNode(MachineInstr *MI) {
  Edges.addNode(CurrentSide, MI);
}

void InterBlockEdges::RegionBuilder::finish() {
  assert(!Edges.Sealed && "Regions are already sealed");
  advanceTo(NumRegions);
  Edges.Sealed = true;
  const unsigned Boundary = Edges.getBoundaryNodeNum();
  Edges.PreDepths.allocate(/*BaseNodeNum=*/0, Boundary);
  Edges.PostDepths.allocate(Boundary, Edges.SUnits.size() - Boundary);
}

bool InterBlockEdges::isFixedNode(const SUnit &SU) const {
  return getPart(SU) != Part::Free;
}

namespace {
// The free nodes that define each register unit, by NodeNum in program order.
// Defs of fixed nodes are not included: the edges between fixed nodes are not
// enforced by a scheduler, and their cycles need not follow the order of the
// regions, so they do not hide the earlier accesses.
class FreeDefIndex {
  // All defs, and the defs that are not dead, per register unit.
  DenseMap<unsigned, SmallVector<unsigned, 4>> AnyDefs;
  DenseMap<unsigned, SmallVector<unsigned, 4>> LiveDefs;

public:
  FreeDefIndex(ArrayRef<InstrEvents> NodeEvents, const InterBlockEdges &Edges,
               const TargetRegisterInfo &TRI);

  // True if a free node in [From, To) defines Unit. Dead defs count only if
  // IncludeDead is set.
  bool hasDef(MCRegUnit Unit, unsigned From, unsigned To,
              bool IncludeDead) const;
};
} // namespace

FreeDefIndex::FreeDefIndex(ArrayRef<InstrEvents> NodeEvents,
                           const InterBlockEdges &Edges,
                           const TargetRegisterInfo &TRI) {
  for (const InstrEvents &Events : NodeEvents) {
    const SUnit &SU = *Events.getNode();
    if (Edges.isFixedNode(SU))
      continue;
    for (const Event &E : Events.getEvents()) {
      const RegEvent *Def = std::get_if<RegEvent>(&E);
      // Defs of registers whose dependences are all retained hide nothing.
      if (!Def || !Def->IsDef || !Def->Reg.isPhysical() ||
          TRI.shouldRetainAllPhysRegDeps(Def->Reg.asMCReg()))
        continue;
      for (const MCRegUnit Unit : TRI.regunits(Def->Reg)) {
        AnyDefs[static_cast<unsigned>(Unit)].push_back(SU.NodeNum);
        if (!Def->IsDead)
          LiveDefs[static_cast<unsigned>(Unit)].push_back(SU.NodeNum);
      }
    }
  }
}

bool FreeDefIndex::hasDef(MCRegUnit Unit, unsigned From, unsigned To,
                          bool IncludeDead) const {
  const auto &Defs = IncludeDead ? AnyDefs : LiveDefs;
  const auto It = Defs.find(static_cast<unsigned>(Unit));
  if (It == Defs.end())
    return false;
  const auto *const First = lower_bound(It->second, From);
  return First != It->second.end() && *First < To;
}

// True if the access SrcReg reaches the later access DstReg: they share a
// register unit that no free node in [From, To) redefines. A value is hidden
// by any def, an access by a def that is not dead. Virtual registers are not
// pruned.
static bool reaches(const FreeDefIndex &Defs, const TargetRegisterInfo &TRI,
                    const RegEvent &SrcReg, const RegEvent &DstReg,
                    unsigned From, unsigned To) {
  if (!SrcReg.Reg.isPhysical() || !DstReg.Reg.isPhysical())
    return true;
  const bool IsValue = SrcReg.IsDef && !DstReg.IsDef;
  for (const MCRegUnit Unit : TRI.regunits(SrcReg.Reg))
    if (is_contained(TRI.regunits(DstReg.Reg), Unit) &&
        !Defs.hasDef(Unit, From, To, /*IncludeDead=*/IsValue))
      return true;
  return false;
}

// Add the edges from every node of Src to every node of the later range Dst,
// at least one of which is fixed. Register edges are limited to the accesses
// that reach each other through the free nodes in between: those that follow
// a free source or precede a free destination in its own region, and those of
// the free regions between Src and Dst.
static void addRangePairEdges(DataDependenceHelper &DDH,
                              const TargetRegisterInfo &TRI,
                              ArrayRef<InstrEvents> NodeEvents,
                              const FreeDefIndex &Defs,
                              const InterBlockEdges::NodeRegion &Src,
                              const InterBlockEdges::NodeRegion &Dst) {
  const auto Filter = [&](const InstrEvents &SrcEvents, const RegEvent &SrcReg,
                          const InstrEvents &DstEvents,
                          const RegEvent &DstReg) {
    const unsigned S = SrcEvents.getNode()->NodeNum;
    const unsigned D = DstEvents.getNode()->NodeNum;
    // The free nodes after the source and before the destination. A use of a
    // free source reads before the defs of its own node write.
    const unsigned To = Dst.isFixed() ? Dst.Begin : D;
    const bool OwnDefHides = !Src.isFixed() && !SrcReg.IsDef;
    const unsigned From = Src.isFixed() ? Src.End : (OwnDefHides ? S : S + 1);
    return reaches(Defs, TRI, SrcReg, DstReg, From, To);
  };
  DDH.addRegionPairEdges(NodeEvents.slice(Src.Begin, Src.End - Src.Begin),
                         NodeEvents.slice(Dst.Begin, Dst.End - Dst.Begin),
                         /*TrackLaneMasks=*/false, Filter);
}

void InterBlockEdges::addFixedNodeEdges(ArrayRef<InstrEvents> NodeEvents) {
  assert(Sealed && "Edges are built on sealed regions");
  assert(NodeEvents.size() == Regions.back().End &&
         "Every node belongs to a region");
  const FreeDefIndex Defs(NodeEvents, *this, *TRI);

  // Every node of the earlier region precedes every node of the later one.
  // Pairs of free regions get their edges from the walk of buildEdges().
  for (unsigned I = 0; I != NumRegions; ++I) {
    const NodeRegion &Src = Regions[I];
    for (unsigned J = I + 1; J != NumRegions; ++J) {
      const NodeRegion &Dst = Regions[J];
      if (Src.isFixed() || Dst.isFixed())
        addRangePairEdges(*this, *TRI, NodeEvents, Defs, Src, Dst);
    }
  }
}

bool InterBlockEdges::mayAlias(SUnit *SUa, SUnit *SUb, bool TBAA) {
  if (SafeToIgnoreMemDeps && canIgnoreMemDep(SUa, SUb)) {
    // Suppress memory edges that cross the pre/post boundary, except between
    // two stores.
    if (getSide(*SUa) != getSide(*SUb))
      return false;
  }
  return DataDependenceHelper::mayAlias(SUa, SUb, TBAA);
}

const InterBlockEdges::NodeRegion *
InterBlockEdges::findRegion(const SUnit &SU) const {
  assert(Sealed && "Region queries require sealed regions");
  if (SU.isBoundaryNode())
    return nullptr;
  const auto *const Found = find_if(Regions, [&](const NodeRegion &Region) {
    return Region.contains(SU.NodeNum);
  });
  assert(Found != Regions.end() && "Every node belongs to a region");
  return Found;
}

InterBlockEdges::Side InterBlockEdges::getSide(const SUnit &SU) const {
  // DAG boundary nodes are outside the regions. ExitSU stands for the code
  // after the post side.
  const NodeRegion *const Region = findRegion(SU);
  return Region ? Region->TheSide : Side::Post;
}

std::optional<InterBlockEdges::Part>
InterBlockEdges::getPart(const SUnit &SU) const {
  const NodeRegion *const Region = findRegion(SU);
  if (!Region)
    return std::nullopt;
  return Region->ThePart;
}

bool InterBlockEdges::is(const SUnit &SU, Side S, std::optional<Part> P) const {
  const NodeRegion *const Region = findRegion(SU);
  if (!Region)
    return S == Side::Post && !P;
  return Region->TheSide == S && (!P || Region->ThePart == *P);
}

const SUnit *InterBlockEdges::getNode(Side S, MachineInstr *MI) const {
  assert(Sealed && "Node queries require sealed regions");
  const IndexMap &Nodes = S == Side::Pre ? PredMap : SuccMap;
  const auto Found = Nodes.find(MI);
  if (Found == Nodes.end())
    return nullptr;
  return &SUnits.at(Found->second);
}

InterBlockEdges::BoundaryDistances &InterBlockEdges::getDepths(Side S) {
  return S == Side::Pre ? PreDepths : PostDepths;
}

const InterBlockEdges::BoundaryDistances &
InterBlockEdges::getDepths(Side S) const {
  return S == Side::Pre ? PreDepths : PostDepths;
}

std::optional<int> InterBlockEdges::getBoundaryDistance(const SUnit &SU) const {
  return getDepths(getSide(SU)).getDistance(&SU);
}

void InterBlockEdges::clear() {
  clearDAG();
  Regions = makeEmptyRegions();
  Sealed = false;
  // updatePerSuccEdges rebuilds this object in place. addNode uses emplace, so
  // a stale index would keep pointing at whatever instruction now occupies it.
  PredMap.clear();
  SuccMap.clear();
  PostDepths.reset();
  PreDepths.reset();
}

std::map<unsigned, int> InterBlockEdges::computePreHeights() const {
  std::map<unsigned, int> PreHeights;
  auto HeightOf = [&PreHeights](unsigned NodeNum) {
    const auto It = PreHeights.find(NodeNum);
    return It != PreHeights.end() ? It->second : 0;
  };

  // NodeNum is topological, so a reverse walk settles every successor before
  // the node that depends on it.
  for (const SUnit &SU : reverse(SUnits)) {
    if (getSide(SU) == Side::Post)
      continue;
    int Height = 0;
    for (const SDep &Dep : SU.Succs) {
      // Cut the chain at the boundary. ExitSU is on the post side as well.
      const SUnit &Succ = *Dep.getSUnit();
      if (getSide(Succ) == Side::Post)
        continue;
      Height =
          std::max(Height, Dep.getSignedLatency() + HeightOf(Succ.NodeNum));
    }
    if (Height > 0)
      PreHeights[SU.NodeNum] = Height;
  }
  return PreHeights;
}

} // end namespace llvm::AIE
