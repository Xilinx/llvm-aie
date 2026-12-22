//===- AIEOLPWARSolver.cpp - WAR dependency solver for OLP ------*- C++ -*-===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//

#include "AIEOLPWARSolver.h"
#include "AIEBaseInstrInfo.h"
#include "AIEBaseSubtarget.h"
#include "AIEDataDependenceHelper.h"
#include "AIEInterBlockScheduling.h"
#include "AIERegDefUseTracker.h"
#include "Utils/AIELoopOptionOverrides.h"
#include "llvm/ADT/SmallPtrSet.h"
#include "llvm/CodeGen/LiveRegUnits.h"
#include "llvm/CodeGen/MachineBasicBlock.h"
#include "llvm/CodeGen/MachineInstr.h"
#include "llvm/CodeGen/MachineRegisterInfo.h"
#include "llvm/CodeGen/TargetRegisterInfo.h"
#include "llvm/Support/Debug.h"

#define DEBUG_TYPE "aie-olp-war-solver"

using namespace llvm;
using Side = AIE::InterBlockEdges::Side;
using Part = AIE::InterBlockEdges::Part;

// Per-loop opt-in: only runs on an OLP structure whose outer loop carries this
// hint (see AIE::LoopOptionOverrides).
static cl::opt<bool> EnableOLPWARSolver(
    "aie-enable-olp-war-solver", cl::Hidden, cl::init(false),
    cl::desc("Rename the last-iteration def of recurrences in OLP epilogues "
             "to break WAR dependences in the inner loop exit"));

namespace llvm::AIE {

OLPWARSolver::OLPWARSolver(InterBlockScheduling &IBS, const MachineFunction &MF)
    : IBS(IBS), TII(*AIEBaseSubtarget::get(MF).getInstrInfo()),
      TRI(*MF.getSubtarget().getRegisterInfo()), MRI(MF.getRegInfo()) {}

/// True if \p Dep is a register dependence on a register overlapping \p Reg.
static bool isRegDepOn(const SDep &Dep, MCRegister Reg,
                       const TargetRegisterInfo &TRI) {
  return Dep.getKind() != SDep::Order && TRI.regsOverlap(Dep.getReg(), Reg);
}

/// Map \p OpReg, which is \p OldReg or one of its sub-registers, to the
/// matching register of \p NewReg. Returns an invalid register if there is
/// none.
static MCRegister mapRegister(MCRegister OpReg, MCRegister OldReg,
                              MCRegister NewReg,
                              const TargetRegisterInfo &TRI) {
  if (OpReg == OldReg)
    return NewReg;
  const unsigned SubIdx = TRI.getSubRegIndex(OldReg, OpReg);
  return SubIdx ? TRI.getSubReg(NewReg, SubIdx) : MCRegister();
}

bool OLPWARSolver::collectReaderUses(
    const SUnit &DefSU, const SUnit &Reader, MCRegister DefReg,
    SmallVectorImpl<MachineOperand *> &Uses) const {
  // Every unit of DefReg that the reader takes must come from DefSU, so that
  // renaming its operands cannot mix the old and the new register. Earlier
  // copies of DefSU write before it, so their values do not reach the reader.
  for (const SDep &Dep : Reader.Preds)
    if (Dep.getKind() == SDep::Data && isRegDepOn(Dep, DefReg, TRI) &&
        !isCopyOfSame(*Dep.getSUnit(), DefSU))
      return false;

  for (MachineOperand &MO : Reader.getInstr()->all_uses()) {
    if (!MO.getReg() || !TRI.regsOverlap(MO.getReg(), DefReg))
      continue;
    // A tied operand cannot be renamed on its own.
    if (MO.isImplicit() || MO.isTied() ||
        TII.isInTiedRegSet(*MO.getParent(), MO.getOperandNo(),
                           /*IncludeUseOnly=*/true))
      return false;
    if (MO.getReg() != DefReg && !TRI.isSubRegister(DefReg, MO.getReg()))
      return false;
    Uses.push_back(&MO);
  }
  return true;
}

bool OLPWARSolver::isCopyOfSame(const SUnit &SU, const SUnit &Other) const {
  const MaterializationTracker &MatTracker = IBS.getMatTracker();
  return MatTracker.getUltimateOriginal(SU.getInstr()) ==
         MatTracker.getUltimateOriginal(Other.getInstr());
}

bool OLPWARSolver::otherCloneTouches(const InterBlockEdges &DDG,
                                     const SUnit &DefSU, MCRegister Reg) const {
  return any_of(DDG, [&](const SUnit &SU) {
    return DDG.is(SU, Side::Post, Part::TopFixed) && !isCopyOfSame(SU, DefSU) &&
           any_of(SU.getInstr()->operands(), [&](const MachineOperand &MO) {
             return MO.isReg() && MO.getReg().isPhysical() &&
                    TRI.regsOverlap(MO.getReg(), Reg);
           });
  });
}

bool OLPWARSolver::isProfitable(const SmallPtrSetImpl<const SUnit *> &Readers,
                                MCRegister DefReg) const {
  return any_of(Readers, [&](const SUnit *Reader) {
    return any_of(Reader->Succs, [&](const SDep &Dep) {
      return Dep.getKind() == SDep::Anti && isRegDepOn(Dep, DefReg, TRI);
    });
  });
}

std::optional<OLPWARSolver::Candidate>
OLPWARSolver::analyzeDef(const InterBlockEdges &DDG, const SUnit &DefSU,
                         MCRegister UseReg) const {
  MachineInstr &DefMI = *DefSU.getInstr();
  auto Reject = [&](const char *Reason) -> std::nullopt_t {
    LLVM_DEBUG(dbgs() << "OLPWARSolver: reject " << printReg(UseReg, &TRI)
                      << ": " << Reason << "\n");
    return std::nullopt;
  };

  // The operand that feeds UseReg must be the only def of that register in
  // the instruction, explicit and untied.
  MachineOperand *DefMO = nullptr;
  for (MachineOperand &MO : DefMI.all_defs()) {
    if (!MO.getReg() || !TRI.regsOverlap(MO.getReg(), UseReg))
      continue;
    if (DefMO)
      return Reject("several defs");
    DefMO = &MO;
  }
  if (!DefMO || DefMO->isImplicit())
    return Reject("implicit or tied def");
  const unsigned DefIdx = DefMI.getOperandNo(DefMO);
  if (DefMI.isRegTiedToUseOperand(DefIdx) ||
      TII.isInTiedRegSet(DefMI, DefIdx, /*IncludeUseOnly=*/true))
    return Reject("implicit or tied def");
  const MCRegister DefReg = DefMO->getReg().asMCReg();

  // Only the recurrence is renamed: DefMI reads all of DefReg. The epilogue
  // also holds earlier-iteration clones of DefMI, which keep writing DefReg.
  // Their writes land before this read, and the DDG orders them before the
  // redefinitions in the exit through their own edges.
  SmallDenseSet<MCRegUnit, 8> ReadUnits;
  for (const MachineOperand &MO : DefMI.all_uses()) {
    if (!MO.getReg())
      continue;
    assert(MO.getReg().isPhysical() && "Expected physical registers post-RA");
    for (MCRegUnit Unit : TRI.regunits(MO.getReg().asMCReg()))
      ReadUnits.insert(Unit);
  }
  if (!all_of(TRI.regunits(DefReg),
              [&](MCRegUnit Unit) { return ReadUnits.contains(Unit); }))
    return Reject("not a recurrence");

  // The epilogue clones have no order among each other, so the DDG has no
  // edges between them. Rename only when no clone of another instruction
  // touches DefReg.
  if (otherCloneTouches(DDG, DefSU, DefReg))
    return Reject("another epilogue clone uses the register");

  // Data successors are the readers of the value, output successors the
  // first redefinitions of each unit.
  SmallVector<MachineOperand *, 4> Uses;
  SmallPtrSet<const SUnit *, 4> Readers;
  SmallDenseSet<MCRegUnit, 8> RedefinedUnits;
  for (const SDep &Dep : DefSU.Succs) {
    if (!isRegDepOn(Dep, DefReg, TRI))
      continue;
    const SUnit *Succ = Dep.getSUnit();
    if (Dep.getKind() == SDep::Data) {
      if (!DDG.is(*Succ, Side::Post, Part::Free))
        return Reject("fixed reader");
      if (Readers.insert(Succ).second &&
          !collectReaderUses(DefSU, *Succ, DefReg, Uses))
        return Reject("reader cannot be renamed");
    } else if (Dep.getKind() == SDep::Output) {
      if (Succ->isBoundaryNode() || !DDG.is(*Succ, Side::Post))
        return Reject("redefinition outside the exit");
      for (MCRegUnit Unit : TRI.regunits(Dep.getReg().asMCReg()))
        RedefinedUnits.insert(Unit);
    }
  }
  if (Uses.empty())
    return Reject("no readers");

  // The old value must be completely redefined in the exit, so that it is
  // dead at the end of the region and no reader outside the DDG can see it.
  for (MCRegUnit Unit : TRI.regunits(DefReg))
    if (!RedefinedUnits.contains(Unit))
      return Reject("not completely redefined");

  if (!isProfitable(Readers, DefReg))
    return Reject("no WAR dependence");

  // New registers come from the class that fits the def and every use, as for
  // the live ranges that the post-pipeliner virtualizes.
  SmallVector<RegOperandInfo, 8> Operands{RegOperandInfo(DefMO)};
  for (MachineOperand *MO : Uses)
    Operands.emplace_back(MO, MO->getReg() == DefReg
                                  ? 0
                                  : TRI.getSubRegIndex(DefReg, MO->getReg()));
  const TargetRegisterClass *RC =
      computeOperandsRegisterClass(DefReg, Operands, &TII, &TRI);
  if (!RC)
    return Reject("no register class");
  return Candidate{DefMO, RC, std::move(Uses)};
}

/// Add the registers that \p BS references in its instructions and its not
/// yet emitted epilogue and prologue bundles to \p Regs.
static void accumulateBlock(const BlockState &BS, LiveRegUnits &Regs) {
  for (const MachineInstr &MI : BS.TheBlock->instrs())
    if (!MI.isDebugInstr())
      Regs.accumulate(MI);
  for (const InsertDescriptor *Insert : {&BS.TopInsert, &BS.BottomInsert})
    for (const MachineBundle &Bundle : Insert->Bundles)
      for (const MachineInstr *MI : Bundle.getInstrs())
        Regs.accumulate(*MI);
}

void OLPWARSolver::collectUnavailableRegs(const BlockState &Loop,
                                          const BlockState &Exit,
                                          LiveRegUnits &Unavailable) const {
  Unavailable.addLiveIns(*Exit.TheBlock);
  Unavailable.addLiveOuts(*Exit.TheBlock);
  accumulateBlock(Exit, Unavailable);
  accumulateBlock(Loop, Unavailable);
}

void OLPWARSolver::collectAvoidedRegs(
    const AIELoopUtils::OuterLoopStructure &OLP, LiveRegUnits &Avoided) const {
  accumulateBlock(IBS.getBlockState(OLP.SteadyTop), Avoided);
  if (OLP.hasPeeledIterRegion())
    accumulateBlock(IBS.getBlockState(OLP.PeeledIterTop), Avoided);
}

void OLPWARSolver::rename(Candidate &C, MCRegister NewReg) const {
  const MCRegister OldReg = C.Def->getReg().asMCReg();
  LLVM_DEBUG(dbgs() << "OLPWARSolver: renaming " << printReg(OldReg, &TRI)
                    << " -> " << printReg(NewReg, &TRI) << " in "
                    << *C.Def->getParent());
  C.Def->setReg(NewReg);
  for (MachineOperand *MO : C.Uses) {
    const MCRegister Mapped =
        mapRegister(MO->getReg().asMCReg(), OldReg, NewReg, TRI);
    assert(Mapped.isValid() && "The register class guarantees a sub-register");
    MO->setReg(Mapped);
    LLVM_DEBUG(dbgs() << "  use: " << *MO->getParent());
  }
  // TODO: Debug values in the exit that refer to OldReg before it is
  // redefined still describe the value that moved to NewReg.
}

MachineBasicBlock *OLPWARSolver::run(const BlockState &Loop) const {
  const auto *OLP = Loop.getOLPMembership();
  if (!OLP || Loop.TheBlock != OLP->SteadyInner)
    return nullptr;

  // The outer loop ID lives on the terminator of its latch, SteadyBottom.
  if (!AIE::LoopOptionOverrides(*OLP->SteadyBottom).get(EnableOLPWARSolver))
    return nullptr;

  // The OLP latch is the dedicated exit of the inner loop, so the epilogue and
  // the free instructions of the exit stay in one block.
  MachineBasicBlock *ExitMBB = OLP->SteadyBottom;
  assert(ExitMBB->pred_size() == 1 && Loop.TheBlock->isSuccessor(ExitMBB) &&
         "OLP latch must be the dedicated exit of the inner loop");
  const BlockState &Exit = IBS.getBlockState(ExitMBB);
  if (Exit.TopInsert.empty() || Exit.getRegions().empty())
    return nullptr;
  LLVM_DEBUG(dbgs() << "OLPWARSolver: analyzing " << printMBBReference(*ExitMBB)
                    << " in " << ExitMBB->getParent()->getName() << "\n");

  const InterBlockEdges *const ExitEdge = Loop.getPerSuccEdge(ExitMBB);
  assert(ExitEdge && "Missing loop exit edge");
  const InterBlockEdges &DDG = *ExitEdge;

  // Follow the data edges of the free instructions back into the
  // last-iteration clones of the epilogue, whose values reach the exit.
  // Candidates are collected in the program order of their first reader.
  const SmallPtrSet<const MachineInstr *, 16> LastIterClones(
      Exit.TopInsert.Clones.begin(), Exit.TopInsert.Clones.end());
  SmallVector<Candidate, 4> Candidates;
  SmallPtrSet<const MachineOperand *, 8> SeenDefs;
  for (MachineInstr *MI : Exit.getTop().getFreeInstructions()) {
    // Debug instructions have no node.
    const SUnit *SU = DDG.getNode(Side::Post, MI);
    if (!SU)
      continue;
    for (const SDep &Dep : SU->Preds) {
      if (Dep.getKind() != SDep::Data ||
          !DDG.is(*Dep.getSUnit(), Side::Post, Part::TopFixed) ||
          !LastIterClones.contains(Dep.getSUnit()->getInstr()))
        continue;
      std::optional<Candidate> C =
          analyzeDef(DDG, *Dep.getSUnit(), Dep.getReg().asMCReg());
      if (C && SeenDefs.insert(C->Def).second)
        Candidates.push_back(std::move(*C));
    }
  }
  if (Candidates.empty())
    return nullptr;

  LiveRegUnits Unavailable(TRI);
  collectUnavailableRegs(Loop, Exit, Unavailable);
  LiveRegUnits Avoided(TRI);
  collectAvoidedRegs(*OLP, Avoided);

  auto Pick = [&](const Candidate &C, bool AvoidSiblings) -> MCRegister {
    for (const MCPhysReg Reg : *C.RC)
      if (MRI.isAllocatable(Reg) && Unavailable.available(Reg) &&
          (!AvoidSiblings || Avoided.available(Reg)))
        return Reg;
    return MCRegister();
  };
  SmallVector<MCRegister, 4> NewRegs(Candidates.size());
  auto Assign = [&](unsigned Idx, MCRegister Reg) {
    NewRegs[Idx] = Reg;
    if (Reg)
      Unavailable.addReg(Reg);
  };
  // Prefer registers that SteadyTop and PeeledIterTop do not use: a new
  // dependence from the exit into them across the back edge can stop the
  // sibling loop optimizer from merging bundles. Such a dependence costs the
  // least for the value read earliest in the exit, so the later candidates
  // claim those registers first and the earlier ones fall back.
  for (unsigned Idx = Candidates.size(); Idx-- > 0;)
    Assign(Idx, Pick(Candidates[Idx], /*AvoidSiblings=*/true));
  for (unsigned Idx = 0; Idx < Candidates.size(); ++Idx)
    if (!NewRegs[Idx])
      Assign(Idx, Pick(Candidates[Idx], /*AvoidSiblings=*/false));

  bool Changed = false;
  for (auto [C, NewReg] : zip(Candidates, NewRegs)) {
    if (!NewReg) {
      LLVM_DEBUG(dbgs() << "OLPWARSolver: no free register for "
                        << printReg(C.Def->getReg(), &TRI) << "\n");
      continue;
    }
    rename(C, NewReg);
    Changed = true;
  }
  return Changed ? ExitMBB : nullptr;
}

} // namespace llvm::AIE
