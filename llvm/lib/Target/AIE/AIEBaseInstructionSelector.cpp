//===- AIEBaseInstructionSelector.cpp ------------------------------------===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2024-2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//
/// \file
/// This file implements the targeting of the InstructionSelector class for
/// AIEngine.
//===----------------------------------------------------------------------===//

#include "AIEBaseInstructionSelector.h"
#include "AIEControlRegisterValues.h"
#include "llvm/ADT/DenseSet.h"
#include "llvm/ADT/bit.h"
#include "llvm/Analysis/TargetTransformInfo.h"
#include "llvm/CodeGen/GlobalISel/GenericMachineInstrs.h"
#include "llvm/CodeGen/TargetOpcodes.h"
#include "llvm/IR/DebugInfoMetadata.h"
#include "llvm/IR/Intrinsics.h"
#include "llvm/MC/MCContext.h"
#include "llvm/Support/CommandLine.h"
#include "llvm/Support/MathExtras.h"

using namespace llvm;

#define DEBUG_TYPE "aiebase-isel"

static cl::opt<bool> AbsorbAddrTruncatingMask(
    "aie-isel-absorb-addr-truncating-mask", cl::init(true), cl::Hidden,
    cl::desc("While selecting memory accesses, use the unmasked pointer when "
             "the mask only clears address bits that the selected instruction "
             "ignores"));

AIEBaseInstructionSelector::AIEBaseInstructionSelector(
    const AIEBaseSubtarget &STI, const AIEBaseRegisterBankInfo &RBI)
    : InstructionSelector(), TII(*STI.getInstrInfo()),
      TRI(*static_cast<const AIEBaseRegisterInfo *>(STI.getRegisterInfo())),
      RBI(RBI) {}

void AIEBaseInstructionSelector::setupMF(MachineFunction &MF,
                                         GISelValueTracking *VT,
                                         CodeGenCoverage *CoverageInfo,
                                         ProfileSummaryInfo *PSI,
                                         BlockFrequencyInfo *BFI) {
  InstructionSelector::setupMF(MF, VT, CoverageInfo, PSI, BFI);
  MIB.setMF(MF);
  auto [Accessed, Written] = getCtrlRegsUsedByFunction(MF);
  CtrlRegsAccessedByFunction = std::move(Accessed);
  CtrlRegsWrittenByFunction = std::move(Written);
  WritesAssumedCtrlRegs =
      any_of(CtrlRegsWrittenByFunction.set_bits(), [&](unsigned Reg) {
        return TRI.getAssumedCtrlRegValue(MCRegister(Reg)).has_value();
      });
  CtrlRegsSetForInstr.clear();
}

void AIEBaseInstructionSelector::renderFrameIndex(MachineInstrBuilder &MIB,
                                                  const MachineInstr &MI,
                                                  int OpIdx) const {
  MIB.addFrameIndex((MI.getOperand(1).getIndex()));
}

void AIEBaseInstructionSelector::renderNegateImm(MachineInstrBuilder &MIB,
                                                 const MachineInstr &MI,
                                                 int OpIdx) const {
  assert(MI.getOpcode() == TargetOpcode::G_CONSTANT && OpIdx == -1 &&
         "Expected G_CONSTANT");
  MIB.addImm(-MI.getOperand(1).getCImm()->getSExtValue());
}

bool AIEBaseInstructionSelector::selectCopy(MachineInstr &I,
                                            MachineRegisterInfo &MRI) {

  Register DstReg = I.getOperand(0).getReg();
  if (DstReg.isPhysical())
    return true;

  const TargetRegisterClass *RC = nullptr;
  const RegClassOrRegBank &RCB = MRI.getRegClassOrRegBank(DstReg);
  if (const RegisterBank *RB = RCB.dyn_cast<const RegisterBank *>())
    RC = &TRI.getMinClassForRegBank(*RB, MRI.getType(DstReg));
  if (auto *TRC = RCB.dyn_cast<const TargetRegisterClass *>())
    RC = TRC;
  assert(RC != nullptr && "RC cannot be null");

  // No need to constrain SrcReg. It will get constrained when
  // we hit another of its uses or its defs.
  // Copies do not have constraints.
  if (!RBI.constrainGenericRegister(DstReg, *RC, MRI)) {
    LLVM_DEBUG(dbgs() << "Failed to constrain " << TII.getName(I.getOpcode())
                      << " operand\n");
    return false;
  }

  return true;
}

bool AIEBaseInstructionSelector::selectAddrInsn(MachineIRBuilder &MIB,
                                                MachineInstr &I,
                                                MachineRegisterInfo &MRI) {

  Register PtrOutReg = I.getOperand(0).getReg();
  Register CountOut1Reg = I.getOperand(1).getReg();

  auto IntrinsicID = cast<GIntrinsic>(I).getIntrinsicID();
  if (IntrinsicID == TII.getAddrIntrinsic2D()) {
    Register PtrInReg = I.getOperand(3).getReg();
    Register OffsetReg = I.getOperand(4).getReg();
    Register IncrReg = I.getOperand(5).getReg();
    Register SizeReg = I.getOperand(6).getReg();
    Register CountIn1Reg = I.getOperand(7).getReg();

    if (!RBI.constrainGenericRegister(CountOut1Reg, *TRI.getAddrCountRegClass(),
                                      MRI))
      return false;

    Register DReg =
        createDRegSequence(OffsetReg, IncrReg, SizeReg, CountIn1Reg, MRI);

    MachineInstrBuilder MI =
        MIB.buildInstr(TII.getPtrAdd2DOpcode(), {PtrOutReg, CountOut1Reg}, {})
            .addReg(PtrInReg)
            .addReg(DReg);

    I.eraseFromParent();
    return constrainSelectedInstRegOperands(*MI, TII, TRI, RBI);
  } else if (IntrinsicID == TII.getAddrIntrinsic3D()) {

    Register CountOut2Reg = I.getOperand(2).getReg();
    Register PtrInReg = I.getOperand(4).getReg();
    Register OffsetReg = I.getOperand(5).getReg();
    Register Incr1Reg = I.getOperand(6).getReg();
    Register Incr2Reg = I.getOperand(7).getReg();
    Register Size1Reg = I.getOperand(8).getReg();
    Register CountIn1Reg = I.getOperand(9).getReg();
    Register Size2Reg = I.getOperand(10).getReg();
    Register CountIn2Reg = I.getOperand(11).getReg();

    if (!RBI.constrainGenericRegister(CountOut1Reg, *TRI.getAddrCountRegClass(),
                                      MRI) ||
        !RBI.constrainGenericRegister(CountOut2Reg, *TRI.getAddrCountRegClass(),
                                      MRI))
      return false;

    Register DReg =
        createDSRegSequence(OffsetReg, Incr1Reg, Incr2Reg, Size1Reg,
                            CountIn1Reg, Size2Reg, CountIn2Reg, MRI);

    MachineInstrBuilder MI =
        MIB.buildInstr(TII.getPtrAdd3DOpcode(),
                       {PtrOutReg, CountOut1Reg, CountOut2Reg}, {})
            .addReg(PtrInReg)
            .addReg(DReg);
    I.eraseFromParent();
    return constrainSelectedInstRegOperands(*MI, TII, TRI, RBI);
  } else
    llvm_unreachable("Unexpected addressing intrinsic id");
}

bool AIEBaseInstructionSelector::selectSetLoopIterations(
    MachineInstr &I, MachineRegisterInfo &MRI, MachineIRBuilder &MIB) {
  auto ZOLSupport = TII.getZOLSupport();
  assert(ZOLSupport);
  auto LS = MIB.buildInstr(ZOLSupport->LoopStartOpcode, {}, {I.getOperand(1)})
                .addImm(0);
  I.eraseFromParent();
  return constrainSelectedInstRegOperands(*LS, TII, TRI, RBI);
}

bool AIEBaseInstructionSelector::selectLoopVersionThreshold(
    MachineInstr &I, MachineRegisterInfo &MRI, MachineIRBuilder &MIB) {
  auto Opcode = TII.getLoopVersionThresholdOpcode();
  assert(Opcode && "Loop versioning not supported on this subtarget");

  const Register DstReg = I.getOperand(0).getReg();
  const int64_t Threshold = I.getOperand(2).getImm();
  auto Mov = MIB.buildInstr(*Opcode, {DstReg}, {}).addImm(Threshold);
  I.eraseFromParent();
  return constrainSelectedInstRegOperands(*Mov, TII, TRI, RBI);
}

// Try to match BRCOND(Intrinsic::loop_decrement)
bool AIEBaseInstructionSelector::selectBrCondLoopDecrement(
    MachineInstr &BrCond, MachineRegisterInfo &MRI) {

  assert(BrCond.getOpcode() == TargetOpcode::G_BRCOND);
  auto ZOLSupport = TII.getZOLSupport();
  if (!ZOLSupport) {
    return false;
  }
  MachineOperand &MO = BrCond.getOperand(0);
  Register CondReg = MO.getReg();

  // Check if the condition is a LoopDecrement
  auto *LoopDec = getDefIgnoringCopies(CondReg, MRI);
  if (!LoopDec ||
      LoopDec->getOpcode() != TargetOpcode::G_INTRINSIC_W_SIDE_EFFECTS) {
    return false;
  }
  auto *LoopDecIntrinsic = cast<GIntrinsic>(LoopDec);
  if (LoopDecIntrinsic->getIntrinsicID() == Intrinsic::loop_decrement) {
    MachineBasicBlock *DestMBB = BrCond.getOperand(1).getMBB();
    MCContext &Context = BrCond.getParent()->getParent()->getContext();
    MCSymbol *EndLabel = Context.createNamedTempSymbol("_LEnd");
    MIB.buildInstr(ZOLSupport->LoopEndOpcode).addSym(EndLabel).addMBB(DestMBB);
    makeDeadMI(*LoopDec, MRI);
    BrCond.eraseFromParent();
    return true;
  }
  return false;
}

// Try to match BRCOND(Intrinsic::loop_decrement)
bool AIEBaseInstructionSelector::selectBrCondLoopDecrementReg(
    MachineInstr &BrCond, MachineRegisterInfo &MRI) {

  assert(BrCond.getOpcode() == TargetOpcode::G_BRCOND && "Not a G_BRCOND");

  auto JNZDSupport = TII.getJNZDSupport();
  if (!JNZDSupport) {
    LLVM_DEBUG(dbgs() << "JNZD loop selection not supported\n");
    return false;
  }

  Register CondReg = BrCond.getOperand(0).getReg();
  const unsigned CondRB = RBI.getRegBank(CondReg, MRI, TRI)->getID();

  // The condition needs to reside in GPRs
  if (CondRB != TRI.getGPRRegBankID())
    return false;

  auto *Cond = getDefIgnoringCopies(CondReg, MRI);

  assert(Cond && "Conditional branch without a condition!?");

  struct JNZDArgs {
    Register NewLC;
    Register PrevLC;
    MachineInstr *IntrinInst;
  };
  // This checks for the following pattern:
  // bb.loop.body:
  //  %newLC:gprregbank(s32) = llvm.loop.decrement.reg, %prevLC(s32), 1
  //  %cond:gprregbank(s32) = G_ICMP intpred(ne), %newLC(s32), 0
  //  G_BRCOND %4(s32), %bb.loop.body
  auto IsJNZDPattern =
      [](const MachineInstr &MI,
         const MachineRegisterInfo &MRI) -> std::optional<JNZDArgs> {
    if (MI.getOpcode() != TargetOpcode::G_ICMP)
      return std::nullopt;

    const auto &PredOp = MI.getOperand(1);
    const auto Pred = static_cast<CmpInst::Predicate>(PredOp.getPredicate());

    if (Pred != CmpInst::ICMP_NE)
      return std::nullopt;

    auto CmpRHS =
        getIConstantVRegValWithLookThrough(MI.getOperand(3).getReg(), MRI);
    if (!CmpRHS || CmpRHS->Value != 0)
      return std::nullopt;

    auto *CmpLHS = MRI.getVRegDef(MI.getOperand(2).getReg());
    if (CmpLHS->getOpcode() != TargetOpcode::G_INTRINSIC_W_SIDE_EFFECTS)
      return std::nullopt;

    const unsigned IntrinID = cast<GIntrinsic>(*CmpLHS).getIntrinsicID();
    if (IntrinID != Intrinsic::loop_decrement_reg)
      return std::nullopt;

    JNZDArgs Args;
    Args.NewLC = CmpLHS->getOperand(0).getReg();
    Args.PrevLC = CmpLHS->getOperand(2).getReg();
    Args.IntrinInst = CmpLHS;
    return Args;
  };

  if (auto Args = IsJNZDPattern(*Cond, MRI)) {
    MachineBasicBlock *DestMBB = BrCond.getOperand(1).getMBB();
    // The PC-relative form branches to DestMBB directly, so it needs neither
    // the pointer register nor the move that materializes the address.
    const bool UsePCRelTarget = TII.shouldUseJNZDPCRelTarget(*BrCond.getMF());

    Register BlockAddrReg;
    if (!UsePCRelTarget) {
      BlockAddrReg =
          MRI.createVirtualRegister(JNZDSupport->PointerRegisterClass);
      MIB.buildInstr(JNZDSupport->MovBlockAddrOpcode, {BlockAddrReg}, {})
          .addMBB(DestMBB);
    }
    // Stop branch folding from deleting DestMBB when it is empty. Deleting it
    // would leave the address in BlockAddrReg pointing to a deleted block. It
    // would also move the back edge to the header of an inner loop, merging
    // both loops into one without a unique latch, which the hardware loop
    // lowering rejects.
    // TODO: The PC-relative form has no block address to keep valid. Its
    // merged loops could instead be supported by the hardware loop lowering,
    // which would then not need DestMBB to be kept.
    DestMBB->setMachineBlockAddressTaken();
    auto LoopDec = MIB.buildInstr(JNZDSupport->LoopDecOpcode, {Args->NewLC},
                                  {Args->PrevLC});
    const unsigned JNZOpcode = UsePCRelTarget ? *JNZDSupport->LoopJNZPCRelOpcode
                                              : JNZDSupport->LoopJNZOpcode;
    auto JNZ = MIB.buildInstr(JNZOpcode, {}, {LoopDec->getOperand(0).getReg()});
    if (UsePCRelTarget)
      JNZ.addMBB(DestMBB);
    else
      JNZ.addReg(BlockAddrReg);

    BrCond.eraseFromParent();
    makeDeadMI(*Args->IntrinInst, MRI);
    return constrainSelectedInstRegOperands(*LoopDec, TII, TRI, RBI);
  }

  return false;
}

bool AIEBaseInstructionSelector::selectG_BRCOND(MachineInstr &I,
                                                MachineRegisterInfo &MRI) {
  // Try matching JNZD loop end
  if (selectBrCondLoopDecrementReg(I, MRI)) {
    return true;
  }
  // Try matching ZOL loop end
  if (selectBrCondLoopDecrement(I, MRI)) {
    return true;
  }
  // resort to TableGen'ed selection patterns
  return selectImpl(I, *CoverageInfo);
}

bool AIEBaseInstructionSelector::selectG_IMPLICIT_DEF(
    MachineInstr &I, MachineRegisterInfo &MRI) {
  I.setDesc(TII.get(TargetOpcode::IMPLICIT_DEF));
  // Make sure no input operands are passed to IMPLICIT_DEF
  while (I.getNumOperands() > 1)
    I.removeOperand(1);
  const Register DstReg = I.getOperand(0).getReg();
  const RegClassOrRegBank &RegClassOrBank = MRI.getRegClassOrRegBank(DstReg);
  const TargetRegisterClass *DstRC =
      RegClassOrBank.dyn_cast<const TargetRegisterClass *>();
  if (!DstRC) {
    const RegisterBank &RB = *cast<const RegisterBank *>(RegClassOrBank);
    DstRC = &TRI.getMinClassForRegBank(RB, MRI.getType(DstReg));
  }
  return RBI.constrainGenericRegister(DstReg, *DstRC, MRI);
}

bool AIEBaseInstructionSelector::selectG_PHI(MachineInstr &I,
                                             MachineRegisterInfo &MRI) {
  const Register DstReg = I.getOperand(0).getReg();
  const RegClassOrRegBank &RegClassOrBank = MRI.getRegClassOrRegBank(DstReg);
  const TargetRegisterClass *DstRC =
      RegClassOrBank.dyn_cast<const TargetRegisterClass *>();
  if (!DstRC) {
    const RegisterBank &RB = *cast<const RegisterBank *>(RegClassOrBank);
    DstRC = &TRI.getMinClassForRegBank(RB, MRI.getType(DstReg));
  }
  I.setDesc(TII.get(TargetOpcode::PHI));
  return RBI.constrainGenericRegister(DstReg, *DstRC, MRI);
}

void AIEBaseInstructionSelector::writeCtrlRegisterAround(
    MachineIRBuilder &MIB, MachineInstr &I, MachineInstr &EndI,
    MachineRegisterInfo &MRI, Register CRReg,
    std::variant<int64_t, Register> Val) {
  const Register *ValueReg = std::get_if<Register>(&Val);
  std::optional<int64_t> Imm;
  if (!ValueReg)
    Imm = std::get<int64_t>(Val);
  else if (const auto C = getIConstantVRegValWithLookThrough(*ValueReg, MRI))
    Imm = C->Value.getZExtValue();
  const std::optional<int64_t> Assumed = TRI.getAssumedCtrlRegValue(CRReg);
  if (Imm && Imm == Assumed && !CtrlRegsWrittenByFunction.test(CRReg.id()))
    return;
  if (WritesAssumedCtrlRegs)
    for (const MachineInstr &MI :
         make_range(I.getIterator(), std::next(EndI.getIterator())))
      CtrlRegsSetForInstr.insert({&MI, CRReg.id()});
  MachineBasicBlock &MBB = MIB.getMBB();
  const MachineBasicBlock::iterator InsertPt = MIB.getInsertPt();
  const unsigned Opcode = TII.getMvSclMultiSlotPseudoOpcode();
  MIB.setInstr(I);
  const Register Saved = saveCtrlRegister(MIB, CRReg, MRI);
  if (!ValueReg) {
    setCtrlRegister(MIB, CRReg, *Imm);
  } else if (Imm) {
    MIB.buildInstr(Opcode, {CRReg}, {}).addImm(*Imm);
  } else {
    auto Copy =
        MIB.buildInstr(TargetOpcode::COPY, {CRReg}, {}).addReg(*ValueReg);
    if (!selectCopy(*Copy, MRI))
      llvm_unreachable("Failed to set a control register");
  }
  MIB.setInsertPt(*EndI.getParent(), std::next(EndI.getIterator()));
  if (Saved) {
    if (!buildSetCtrlRegister(MIB, CRReg, Saved, MRI))
      llvm_unreachable("Failed to restore a control register");
  } else if (Assumed) {
    MIB.buildInstr(Opcode, {CRReg}, {}).addImm(*Assumed);
  }
  MIB.setInsertPt(MBB, InsertPt);
}

/// \return the value that the move \p Opcode writes to give \p Val to a
/// register that keeps its \p Width low bits, if the move encodes one: \p Val
/// itself or its sign extension from \p Width bits.
static std::optional<int64_t> getMoveImmediate(const AIEBaseInstrInfo &TII,
                                               unsigned Opcode, uint64_t Val,
                                               unsigned Width) {
  for (const int64_t Imm : {int64_t(Val), SignExtend64(Val, Width)})
    if (TII.getMoveImmOperand(Opcode, Imm))
      return Imm;
  return std::nullopt;
}

MachineInstrBuilder
AIEBaseInstructionSelector::setCtrlRegister(MachineIRBuilder &MIB,
                                            Register CRReg, int64_t Val) {
  return setCtrlRegister(MIB, CRReg, Val, TII.getMvSclMultiSlotPseudoOpcode());
}

MachineInstrBuilder AIEBaseInstructionSelector::setCtrlRegister(
    MachineIRBuilder &MIB, Register CRReg, int64_t Val, unsigned Opcode) {
  const std::optional<int64_t> Imm = TII.getMoveImmOperand(Opcode, Val);
  assert(Imm && "Unencodable immediate");
  return MIB.buildInstr(Opcode, {CRReg}, {}).addImm(*Imm);
}

Register AIEBaseInstructionSelector::saveCtrlRegister(
    MachineIRBuilder &MIB, Register CRReg, MachineRegisterInfo &MRI) {
  if (!CtrlRegsAccessedByFunction.test(CRReg.id()))
    return Register();
  const Register Saved =
      MRI.createVirtualRegister(TRI.getGPRRegClass(MIB.getMF()));
  MIB.buildCopy(Saved, CRReg);
  return Saved;
}

void AIEBaseInstructionSelector::restoreCtrlRegister(MachineInstr &I,
                                                     Register CRReg,
                                                     Register Saved,
                                                     MachineRegisterInfo &MRI) {
  if (!Saved)
    return;
  MachineIRBuilder RestoreMIB(*I.getParent(), std::next(I.getIterator()));
  if (!buildSetCtrlRegister(RestoreMIB, CRReg, Saved, MRI))
    llvm_unreachable("Failed to restore a control register");
}

void AIEBaseInstructionSelector::setRestoreCtrlRegister(
    MachineIRBuilder &MIB, MachineInstr &I, MachineRegisterInfo &MRI,
    Register CRReg, int64_t Val) {
  writeCtrlRegisterAround(MIB, I, I, MRI, CRReg, Val);
}

void AIEBaseInstructionSelector::setRestoreCtrlRegister(
    MachineIRBuilder &MIB, MachineInstr &I, MachineRegisterInfo &MRI,
    Register CRReg, Register Val) {
  writeCtrlRegisterAround(MIB, I, I, MRI, CRReg, Val);
}

void AIEBaseInstructionSelector::setRestoreCtrlRegister(
    MachineIRBuilder &MIB, MachineInstr &I, MachineInstr &EndI,
    MachineRegisterInfo &MRI, Register CRReg, Register Val) {
  writeCtrlRegisterAround(MIB, I, EndI, MRI, CRReg, Val);
}

void AIEBaseInstructionSelector::setAssumedCtrlRegs(
    ArrayRef<MachineInstr *> Instrs, MachineRegisterInfo &MRI) {
  for (MachineInstr *MI : Instrs)
    for (const MachineOperand &MO : MI->implicit_operands()) {
      if (!MO.isReg() || !MO.isUse())
        continue;
      const MCRegister Reg = MO.getReg().asMCReg();
      if (!CtrlRegsWrittenByFunction.test(Reg.id()) ||
          CtrlRegsSetForInstr.contains({MI, Reg.id()}))
        continue;
      if (const std::optional<int64_t> Val = TRI.getAssumedCtrlRegValue(Reg))
        setRestoreCtrlRegister(MIB, *MI, MRI, Reg, *Val);
    }
  CtrlRegsSetForInstr.clear();
}

void AIEBaseInstructionSelector::setCtrlRegsAcrossCall(
    MachineInstr &I, MachineRegisterInfo &MRI) {
  if (!WritesAssumedCtrlRegs)
    return;
  MIB.setInstrAndDebugLoc(I);
  for (const unsigned Reg : CtrlRegsWrittenByFunction.set_bits()) {
    const std::optional<int64_t> Val =
        TRI.getAssumedCtrlRegValue(MCRegister(Reg));
    if (!Val)
      continue;
    if (!I.isReturn()) {
      setRestoreCtrlRegister(MIB, I, MRI, MCRegister(Reg), *Val);
      continue;
    }
    MIB.setInstr(I);
    setCtrlRegister(MIB, MCRegister(Reg), *Val);
  }
}

AssumedCtrlRegKeeper::AssumedCtrlRegKeeper(AIEBaseInstructionSelector &ISel,
                                           MachineInstr &I,
                                           MachineRegisterInfo &MRI)
    : ISel(ISel), MRI(MRI) {
  if (!ISel.writesAssumedCtrlRegs() || !I.isPreISelOpcode())
    return;
  assert(ISel.AllObservers && "Expected InstructionSelect's observers");
  Created.insert(&I);
  Installer.emplace(*ISel.AllObservers, *this);
}

AssumedCtrlRegKeeper::~AssumedCtrlRegKeeper() {
  if (Installer)
    ISel.setAssumedCtrlRegs(Created.takeVector(), MRI);
}

MachineInstrBuilder AIEBaseInstructionSelector::setStatusRegister(
    MachineIRBuilder &MIB, Register StatusReg, unsigned Val) {
  auto Opcode = TII.getSetStatusRegisterOpcode();
  return MIB.buildInstr(Opcode, {StatusReg}, {}).addImm(Val);
}

void AIEBaseInstructionSelector::carryCtrlRegs(MachineInstr &Reader,
                                               MachineInstr &Dest,
                                               const MCInstrDesc &FusedDesc,
                                               MachineRegisterInfo &MRI) {
  const TargetRegisterClass *RC = TRI.getGPRRegClass(*Dest.getMF());
  auto copyAt = [&](MachineInstr &MI, MCRegister Reg) {
    const Register Copy = MRI.createVirtualRegister(RC);
    BuildMI(*MI.getParent(), MI, MI.getDebugLoc(), TII.get(TargetOpcode::COPY),
            Copy)
        .addReg(Reg);
    return Copy;
  };
  auto write = [&](MCRegister Reg, Register Value) {
    MachineInstr *Write = buildSetCtrlRegister(MIB, Reg, Value, MRI);
    assert(Write && "Failed to write a carried control register");
    return Write;
  };
  MIB.setInstr(Dest);
  SmallVector<std::pair<MCRegister, Register>, 4> Restores;
  for (const CarriedCtrlReg &C : getCtrlRegsToCarry(Reader, Dest, FusedDesc)) {
    const Register AtReader = C.AtReader ? C.AtReader : copyAt(Reader, C.Reg);
    Restores.push_back({C.Reg, C.AtDest ? C.AtDest : copyAt(Dest, C.Reg)});
    write(C.Reg, AtReader);
  }
  MachineInstr *FirstRestore = nullptr;
  for (const auto &[Reg, Value] : Restores) {
    MachineInstr *Restore = write(Reg, Value);
    if (!FirstRestore)
      FirstRestore = Restore;
  }
  if (FirstRestore)
    MIB.setInstr(*FirstRestore);
}

/// Mark undef the debug uses of \p Reg, whose value a fold takes away, and of
/// the copies and bitcasts of it.
static void undefDebugUsesOfFoldedValue(Register Reg,
                                        MachineRegisterInfo &MRI) {
  SmallVector<Register, 4> Worklist = {Reg};
  while (!Worklist.empty()) {
    const Register Value = Worklist.pop_back_val();
    MRI.markUsesInDebugValueAsUndef(Value);
    for (const MachineInstr &Use : MRI.use_nodbg_instructions(Value))
      if ((Use.isCopy() || Use.getOpcode() == TargetOpcode::G_BITCAST) &&
          Use.getOperand(0).getReg().isVirtual())
        Worklist.push_back(Use.getOperand(0).getReg());
  }
}

void AIEBaseInstructionSelector::fixDebugUsesOfFoldedLoad(
    MachineInstr &LoadOp, MachineInstr &Dest, bool Delayed,
    MachineRegisterInfo &MRI) {
  if (Delayed) {
    SmallVector<MachineInstr *, 4> DebugUses;
    DenseSet<DebugVariable> LaterVariables;
    for (MachineInstr &MI : reverse(
             make_range(std::next(LoadOp.getIterator()), Dest.getIterator()))) {
      if (!MI.isDebugValue())
        continue;
      const DebugVariable Variable(MI.getDebugVariable(),
                                   MI.getDebugExpression(),
                                   MI.getDebugLoc()->getInlinedAt());
      const bool Reassigned = !LaterVariables.insert(Variable).second;
      if (none_of(drop_begin(LoadOp.defs()), [&](const MachineOperand &Def) {
            return MI.readsRegister(Def.getReg(), /*TRI=*/nullptr);
          }))
        continue;
      if (Reassigned)
        MI.setDebugValueUndef();
      else
        DebugUses.push_back(&MI);
    }
    assert(all_of(drop_begin(LoadOp.defs()),
                  [&](const MachineOperand &Def) {
                    return any_of(make_range(std::next(LoadOp.getIterator()),
                                             Dest.getIterator()),
                                  [&](const MachineInstr &MI) {
                                    return MI.definesRegister(Def.getReg(),
                                                              /*TRI=*/nullptr);
                                  });
                  }) &&
           "Expected the fused instruction to define the pointers before Dest");
    for (MachineInstr *MI : reverse(DebugUses))
      MI->moveBefore(&Dest);
  }
  undefDebugUsesOfFoldedValue(LoadOp.getOperand(0).getReg(), MRI);
}

void AIEBaseInstructionSelector::addSplitMemOperands(
    MachineInstr &I, MachineInstrBuilder &Higher, MachineInstrBuilder &Lower,
    unsigned Offset, unsigned SplitFactor) {
  const MachineMemOperand *MMO =
      I.memoperands().size() == 1 ? *(I.memoperands().begin()) : nullptr;
  if (MMO) {
    llvm::LLT OrgType = MMO->getType();
    unsigned SplitElemCount = OrgType.getNumElements() / SplitFactor;
    unsigned ScalarSize = OrgType.getScalarType().getScalarSizeInBits();
    LLT PartType = LLT::fixed_vector(SplitElemCount, ScalarSize);
    assert(PartType.getSizeInBits() <= TII.getMaxLoadStoreSize() &&
           "Split memory access piece exceeds getMaxLoadStoreSize()");
    Higher.addMemOperand(MF->getMachineMemOperand(
        MMO, Offset + ((SplitElemCount * ScalarSize) / 8), PartType));
    Lower.addMemOperand(MF->getMachineMemOperand(MMO, Offset + 0, PartType));
  }
}

AddressingModeInfo AIEBaseInstructionSelector::createAddressModeInfo(
    MachineInstr &MemI, MachineOperand &SrcDstOp, MachineOperand &PtrOp,
    std::optional<Register> OffsetReg, MachineRegisterInfo &MRI) {
  std::optional<ValueAndVReg> OffsetVVReg = {};
  std::optional<APInt> ImmediateOffset = {};
  if (OffsetReg &&
      mi_match(*OffsetReg, MRI, llvm::MIPatternMatch::m_GCst(OffsetVVReg))) {
    LLVM_DEBUG(dbgs() << "Found an immediate offset: "
                      << OffsetVVReg->Value.getSExtValue() << "\n");
    ImmediateOffset = OffsetVVReg->Value;
  }

  return {MemI, SrcDstOp, PtrOp, OffsetReg, ImmediateOffset};
}

Register AIEBaseInstructionSelector::getUnmaskedBase(Register PtrReg,
                                                     unsigned Opcode,
                                                     int64_t Offset,
                                                     unsigned NumAccessBytes) {
  const MachineRegisterInfo &MRI = MF->getRegInfo();

  // An access at Offset from Q = P & ~(M - 1) touches the same bytes when made
  // at Offset from P if the instruction ignores the bits that the mask clears
  // anyway, and Offset is a multiple of M. That keeps P + Offset in the same
  // M-block as Q + Offset.
  const std::optional<MaskedPointer> Masked =
      matchAbsorbableMaskedPointer(PtrReg, MRI, TII, Opcode, NumAccessBytes);
  if (!Masked)
    return PtrReg;
  if ((static_cast<uint64_t>(Offset) & (Masked->MaskAlign.value() - 1)) != 0)
    return PtrReg;
  // Earlier selected users may have constrained either register to a register
  // class, so compare the banks the registers map to.
  if (RBI.getRegBank(Masked->Base, MRI, TRI) !=
      RBI.getRegBank(PtrReg, MRI, TRI))
    return PtrReg;
  return Masked->Base;
}

Register
AIEBaseInstructionSelector::getUnmaskedPtrAdd(Register PtrReg, unsigned Opcode,
                                              int64_t ByteOffset,
                                              unsigned NumAccessBytes) {
  MachineRegisterInfo &MRI = MF->getRegInfo();
  MachineInstr *Def = MRI.getVRegDef(PtrReg);
  if (!Def || Def->getOpcode() != TargetOpcode::G_PTR_ADD)
    return PtrReg;
  const Register OffsetReg = Def->getOperand(2).getReg();
  const auto Cst = getIConstantVRegValWithLookThrough(OffsetReg, MRI);
  if (!Cst)
    return PtrReg;

  // An access at ByteOffset from Q + C is an access at C + ByteOffset from Q.
  const Register Q = Def->getOperand(1).getReg();
  const Register Base = getUnmaskedBase(
      Q, Opcode, Cst->Value.getSExtValue() + ByteOffset, NumAccessBytes);
  if (Base == Q)
    return PtrReg;

  // Rebase the addition on the unmasked pointer. The original addition is left
  // to dead code elimination if this was its last use.
  const Register NewPtr = MRI.cloneVirtualRegister(PtrReg);
  MachineIRBuilder B(*Def);
  MachineInstr &NewAdd = *B.buildPtrAdd(NewPtr, Base, OffsetReg);
  if (!selectImpl(NewAdd, *CoverageInfo)) {
    NewAdd.eraseFromParent();
    return PtrReg;
  }
  return NewPtr;
}

Register AIEBaseInstructionSelector::getAccessPointer(
    Register PtrReg, unsigned Opcode, std::optional<int64_t> ByteOffset,
    std::optional<unsigned> NumAccessBytes) {
  // Only absorb if the offset and size of this access are known.
  if (!AbsorbAddrTruncatingMask || !ByteOffset || !NumAccessBytes ||
      !PtrReg.isVirtual())
    return PtrReg;

  // The mask is left to dead code elimination if this was its last use.
  const Register Unmasked =
      getUnmaskedBase(PtrReg, Opcode, *ByteOffset, *NumAccessBytes);
  if (Unmasked != PtrReg)
    return Unmasked;
  return getUnmaskedPtrAdd(PtrReg, Opcode, *ByteOffset, *NumAccessBytes);
}

void AIEBaseInstructionSelector::addAddressingMode(MachineInstrBuilder &MIB,
                                                   AddressingModeInfo &AMInfo,
                                                   bool FitsImmediateRange,
                                                   bool RenderFrameIndex,
                                                   MachineRegisterInfo &MRI) {
  addAddressingMode(MIB, AMInfo, FitsImmediateRange, RenderFrameIndex, MRI,
                    getMemAccessBytes(AMInfo.MemI));
}

void AIEBaseInstructionSelector::addAddressingMode(
    MachineInstrBuilder &MIB, AddressingModeInfo &AMInfo,
    bool FitsImmediateRange, bool RenderFrameIndex, MachineRegisterInfo &MRI,
    std::optional<unsigned> NumAccessBytes) {
  using namespace TargetOpcode;

  MachineInstr *PtrDef = MRI.getVRegDef(AMInfo.PtrOp.getReg());
  // Determine the constant byte offset at which the access happens relative to
  // the pointer operand, if it is known. Only offset-indexed forms apply their
  // immediate before the access, for the others it is a post-increment.
  std::optional<int64_t> ByteOffset;
  if (!AMInfo.OffsetReg)
    ByteOffset = 0;
  else if (AMInfo.ImmediateOffset &&
           TII.isGenericOffsetMemOpcode(AMInfo.MemI.getOpcode()))
    ByteOffset = AMInfo.ImmediateOffset->getSExtValue();
  const Register PtrReg = getAccessPointer(
      AMInfo.PtrOp.getReg(), MIB->getOpcode(), ByteOffset, NumAccessBytes);
  // Only render frame index if we are dealing with an instruction that supports
  // it (we get that information in RenderFrameIndex from the callee) and if the
  // AMInfo does not have an offset or modifier register, which indicates that
  // the instruction is neither pre-increment nor post-increment
  if (RenderFrameIndex && !AMInfo.OffsetReg &&
      PtrDef->getOpcode() == G_FRAME_INDEX) {
    renderFrameIndex(MIB, *PtrDef, 1);
  } else if (FitsImmediateRange && AMInfo.ImmediateOffset) {
    MIB.addUse(PtrReg);
    MIB.addImm(AMInfo.ImmediateOffset->getSExtValue());
  } else if (AMInfo.OffsetReg) {
    MIB.addUse(PtrReg);
    MIB.addUse(*AMInfo.OffsetReg);
  } else {
    MIB.addUse(PtrReg);
  }
}

/// Create a REG_SEQUENCE instruction using the registers in \p Regs.
static MachineInstr &createTuple(Register DstReg, ArrayRef<Register> SrcRegs,
                                 ArrayRef<unsigned> SubRegs,
                                 MachineIRBuilder &MIB) {
  assert(SrcRegs.size() == SubRegs.size());
  auto RegSequence = MIB.buildInstr(TargetOpcode::REG_SEQUENCE, {DstReg}, {});
  for (unsigned I = 0, E = SrcRegs.size(); I < E; ++I) {
    RegSequence.addUse(SrcRegs[I]);
    RegSequence.addImm(SubRegs[I]);
  }
  return *RegSequence;
}

bool AIEBaseInstructionSelector::selectLRegSequence(MachineIRBuilder &MIB,
                                                    MachineInstr &I,
                                                    MachineRegisterInfo &MRI) {
  assert(I.getNumOperands() == 3);
  Register DstReg = I.getOperand(0).getReg();
  Register SrcReg1 = I.getOperand(1).getReg();
  Register SrcReg2 = I.getOperand(2).getReg();
  const RegisterBank &DstRB = *RBI.getRegBank(DstReg, MRI, TRI);
  const RegisterBank &Src1RB = *RBI.getRegBank(SrcReg1, MRI, TRI);
  const RegisterBank &Src2RB = *RBI.getRegBank(SrcReg2, MRI, TRI);
  const MachineFunction &MF = *I.getParent()->getParent();
  auto GPRRegBankID =
      RBI.getRegBankFromRegClass(*(TRI.getGPRRegClass(MF)), LLT()).getID();
  if (DstRB.getID() != GPRRegBankID || Src1RB.getID() != GPRRegBankID ||
      Src2RB.getID() != GPRRegBankID)
    return false;
  std::vector<unsigned> SubRegs;
  TRI.getTargetSubRegs(SubRegs, 32, DstRB);
  createTuple(DstReg, {SrcReg1, SrcReg2}, SubRegs, MIB);
  const RegisterBank &GPRBank =
      RBI.getRegBankFromRegClass(*(TRI.getGPRRegClass(MF)), LLT());
  for (MachineOperand &Op : I.operands()) {
    LLT Type = MRI.getType(Op.getReg());
    const TargetRegisterClass &RC = TRI.getMinClassForRegBank(GPRBank, Type);
    if (!RBI.constrainGenericRegister(Op.getReg(), RC, MRI))
      return false;
  }
  I.eraseFromParent();
  return true;
}

static void createSubRegCopies(ArrayRef<Register> DstRegs, Register SrcReg,
                               ArrayRef<unsigned> SubRegs,
                               MachineIRBuilder &MIB) {
  assert(DstRegs.size() == SubRegs.size());
  for (size_t Idx = 0; Idx != DstRegs.size(); ++Idx) {
    Register DstReg = DstRegs[Idx];
    unsigned SubReg = SubRegs[Idx];
    MIB.buildInstr(TargetOpcode::COPY, {DstReg}, {})
        .addReg(SrcReg, /*flags=*/0, SubReg);
  }
}

bool AIEBaseInstructionSelector::selectG_UNMERGE_VALUES(
    MachineIRBuilder &MIB, MachineInstr &I, MachineRegisterInfo &MRI) {
  assert(I.getNumOperands() == 3);
  const Register DstReg1 = I.getOperand(0).getReg();
  const Register DstReg2 = I.getOperand(1).getReg();
  const Register SrcReg = I.getOperand(2).getReg();

  const LLT Dst1Ty = MRI.getType(DstReg1);
  const RegisterBank &Dst1RB = *RBI.getRegBank(DstReg1, MRI, TRI);
  auto Size = Dst1Ty.getSizeInBits();
  std::vector<unsigned> SubRegs;
  TRI.getTargetSubRegs(SubRegs, Size, Dst1RB);
  assert(SubRegs.size() == 2 &&
         "Expected SrcReg to decompose into two sub-registers");
  createSubRegCopies({DstReg1, DstReg2}, SrcReg, {SubRegs[0], SubRegs[1]}, MIB);

  for (MachineOperand &Op : I.operands()) {
    LLT Type = MRI.getType(Op.getReg());
    const TargetRegisterClass &RC = TRI.getMinClassForRegBank(Dst1RB, Type);
    if (!RBI.constrainGenericRegister(Op.getReg(), RC, MRI))
      return false;
  }

  I.eraseFromParent();
  return true;
}

bool AIEBaseInstructionSelector::selectG_PTR_ADD(MachineIRBuilder &MIB,
                                                 MachineInstr &I,
                                                 MachineRegisterInfo &MRI) {
  Register DstReg = I.getOperand(0).getReg();
  Register Src1Reg = I.getOperand(1).getReg();
  Register Src2Reg = I.getOperand(2).getReg();

  const RegisterBank *DstRB = RBI.getRegBank(DstReg, MRI, TRI);
  const RegisterBank *Src1RB = RBI.getRegBank(Src1Reg, MRI, TRI);
  const RegisterBank *Src2RB = RBI.getRegBank(Src2Reg, MRI, TRI);

  // Pointer addition on GPRs is a simple ADD, and requires all operands in GPRs
  const unsigned TargetGPRRegBank = TRI.getGPRRegBankID();
  if (DstRB->getID() == TargetGPRRegBank) {
    if (Src1RB->getID() != TargetGPRRegBank ||
        Src1RB->getID() != Src2RB->getID())
      return false;

    // FIXME: Constants on the RHS could be folded into the ADD instruction by
    // relying on the TableGen patterns for G_ADD on GPRRegbank
    MachineInstr &MI =
        *MIB.buildInstr(TII.getAddSclOpcode(), {DstReg}, {Src1Reg, Src2Reg});
    I.eraseFromParent();
    return constrainSelectedInstRegOperands(MI, TII, TRI, RBI);
  }

  // Standard PTR bank case handled through patterns.
  return selectImpl(I, *CoverageInfo);
}

bool AIEBaseInstructionSelector::selectGetSS(MachineInstr &I,
                                             MachineRegisterInfo &MRI,
                                             MachineIRBuilder &MIB) {
  Register ValReg = I.getOperand(0).getReg();
  Register StatusReg = I.getOperand(1).getReg();
  // In this case of G_INTRINSIC operand 2 is target intrinsic

  unsigned OpCode = TII.getOpCode(I);
  MachineInstrBuilder MI = MIB.buildInstr(OpCode, {ValReg}, {});

  auto CopyInstr = MIB.buildInstr(TargetOpcode::COPY, {StatusReg},
                                  {Register(TII.getSSStatusReg())});
  if (!selectCopy(*CopyInstr, MRI)) {
    return false;
  }

  I.eraseFromParent();
  return constrainSelectedInstRegOperands(*MI, TII, TRI, RBI);
}

bool AIEBaseInstructionSelector::selectPutMSB(MachineInstr &I,
                                              MachineRegisterInfo &MRI,
                                              MachineIRBuilder &MIB) {
  // In this case of G_INTRINSIC operand 0 is target intrinsic
  Register ValReg = I.getOperand(1).getReg();
  Register TLastReg = I.getOperand(2).getReg();
  auto TLastVal = getIConstantVRegValWithLookThrough(TLastReg, MRI);
  unsigned OpCode = TII.getOpCode(I);
  if (TLastVal) {
    unsigned ConstTLastVal = TLastVal->Value.getZExtValue();
    OpCode = TII.getMoveToMSOpcode(I, ConstTLastVal);
  }
  MachineInstrBuilder MI = MIB.buildInstr(OpCode, {}, {ValReg});
  if (!TLastVal) {
    MI.addReg(TLastReg);
  }

  I.eraseFromParent();
  return constrainSelectedInstRegOperands(*MI, TII, TRI, RBI);
}

bool AIEBaseInstructionSelector::selectPutMSNB(MachineInstr &I,
                                               MachineRegisterInfo &MRI,
                                               MachineIRBuilder &MIB) {
  Register StatusReg = I.getOperand(0).getReg();
  // In this case of G_INTRINSIC operand 1 is target intrinsic
  Register ValReg = I.getOperand(2).getReg();
  Register TLastReg = I.getOperand(3).getReg();
  auto TLastVal = getIConstantVRegValWithLookThrough(TLastReg, MRI);
  unsigned OpCode = TII.getOpCode(I);
  if (TLastVal) {
    unsigned ConstTLastVal = TLastVal->Value.getZExtValue();
    OpCode = TII.getMoveToMSOpcode(I, ConstTLastVal);
  }
  MachineInstrBuilder MI = MIB.buildInstr(OpCode, {}, {ValReg});
  if (!TLastVal) {
    MI.addReg(TLastReg);
  }

  auto CopyInstr = MIB.buildInstr(TargetOpcode::COPY, {StatusReg},
                                  {Register(TII.getMSStatusReg())});
  if (!selectCopy(*CopyInstr, MRI)) {
    return false;
  }

  I.eraseFromParent();
  return constrainSelectedInstRegOperands(*MI, TII, TRI, RBI);
}

bool AIEBaseInstructionSelector::selectVMAXDIFF_LT(MachineInstr &I,
                                                   MachineRegisterInfo &MRI,
                                                   MachineIRBuilder &MIB) {

  Register DstReg = I.getOperand(0).getReg();
  Register CmpReg = I.getOperand(1).getReg();
  // In this case of G_INTRINSIC operand 2 is target intrinsic
  Register Src1Reg = I.getOperand(3).getReg();
  Register Src2Reg = I.getOperand(4).getReg();
  Register SignReg = I.getOperand(5).getReg();

  if (auto SignVal = getIConstantVRegSExtVal(SignReg, MRI)) {
    // Handle constant sign through instruction patterns
    return selectImpl(I, *CoverageInfo);
  }

  unsigned OpCode = TII.getOpCode(I);
  MachineInstrBuilder MI = MIB.buildInstr(OpCode, {DstReg, CmpReg}, {})
                               .addReg(Src1Reg)
                               .addReg(Src2Reg);

  setRestoreCtrlRegister(MIB, *MI, MRI, TII.getVaddSignControlRegister(),
                         SignReg);

  I.eraseFromParent();
  return constrainSelectedInstRegOperands(*MI, TII, TRI, RBI);
}

bool AIEBaseInstructionSelector::selectVABS_GTZ(MachineInstr &I,
                                                MachineRegisterInfo &MRI,
                                                MachineIRBuilder &MIB) {

  Register DstReg = I.getOperand(0).getReg();
  Register CmpReg = I.getOperand(1).getReg();
  // In this case of G_INTRINSIC operand 2 is target intrinsic
  Register SrcReg = I.getOperand(3).getReg();
  Register SignReg = I.getOperand(4).getReg();

  if (auto SignVal = getIConstantVRegSExtVal(SignReg, MRI)) {
    // Handle constant sign through instruction patterns
    return selectImpl(I, *CoverageInfo);
  }

  unsigned OpCode = TII.getOpCode(I);
  MachineInstrBuilder MI =
      MIB.buildInstr(OpCode, {DstReg, CmpReg}, {}).addReg(SrcReg);

  setRestoreCtrlRegister(MIB, *MI, MRI, TII.getVaddSignControlRegister(),
                         SignReg);

  I.eraseFromParent();
  return constrainSelectedInstRegOperands(*MI, TII, TRI, RBI);
}

bool AIEBaseInstructionSelector::selectVSUB_LTGE(MachineInstr &I,
                                                 MachineRegisterInfo &MRI,
                                                 MachineIRBuilder &MIB) {

  Register DstReg = I.getOperand(0).getReg();
  Register CmpReg = I.getOperand(1).getReg();
  // In this case of G_INTRINSIC operand 2 is target intrinsic
  Register Src1Reg = I.getOperand(3).getReg();
  Register Src2Reg = I.getOperand(4).getReg();
  Register SignReg = I.getOperand(5).getReg();

  if (auto SignVal = getIConstantVRegSExtVal(SignReg, MRI)) {
    // Handle constant sign through instruction patterns
    return selectImpl(I, *CoverageInfo);
  }

  unsigned OpCode = TII.getOpCode(I);
  MachineInstrBuilder MI = MIB.buildInstr(OpCode, {DstReg, CmpReg}, {})
                               .addReg(Src1Reg)
                               .addReg(Src2Reg);

  setRestoreCtrlRegister(MIB, *MI, MRI, TII.getVaddSignControlRegister(),
                         SignReg);

  I.eraseFromParent();
  return constrainSelectedInstRegOperands(*MI, TII, TRI, RBI);
}

bool AIEBaseInstructionSelector::selectVCompare(MachineInstr &I,
                                                MachineRegisterInfo &MRI,
                                                MachineIRBuilder &MIB) {

  Register CmpReg = I.getOperand(0).getReg();
  // In this case of G_INTRINSIC operand 1 is target intrinsic
  Register Src1Reg = I.getOperand(2).getReg();
  Register Src2Reg = I.getOperand(3).getReg();
  Register SignReg = I.getOperand(4).getReg();

  // Handle constant sign through instruction patterns
  if (selectImpl(I, *CoverageInfo)) {
    return true;
  }

  unsigned OpCode = TII.getOpCode(I);
  MachineInstrBuilder MI =
      MIB.buildInstr(OpCode, {CmpReg}, {}).addReg(Src1Reg).addReg(Src2Reg);

  setRestoreCtrlRegister(MIB, *MI, MRI, TII.getVaddSignControlRegister(),
                         SignReg);

  I.eraseFromParent();
  return constrainSelectedInstRegOperands(*MI, TII, TRI, RBI);
}

bool AIEBaseInstructionSelector::selectVSUB_MIN_MAX(MachineInstr &I,
                                                    MachineRegisterInfo &MRI,
                                                    MachineIRBuilder &MIB) {

  Register DstReg = I.getOperand(0).getReg();
  Register CmpReg = I.getOperand(1).getReg();
  // In this case of G_INTRINSIC operand 2 is target intrinsic
  Register Src1Reg = I.getOperand(3).getReg();
  Register Src2Reg = I.getOperand(4).getReg();
  Register SignReg = I.getOperand(5).getReg();

  if (auto SignVal = getIConstantVRegValWithLookThrough(SignReg, MRI)) {
    // Handle constant sign through instruction patterns
    return selectImpl(I, *CoverageInfo);
  }

  unsigned OpCode = TII.getOpCode(I);
  MachineInstrBuilder MI = MIB.buildInstr(OpCode, {DstReg, CmpReg}, {})
                               .addReg(Src1Reg)
                               .addReg(Src2Reg);

  setRestoreCtrlRegister(MIB, *MI, MRI, TII.getVaddSignControlRegister(),
                         SignReg);

  I.eraseFromParent();
  return constrainSelectedInstRegOperands(*MI, TII, TRI, RBI);
}

void AIEBaseInstructionSelector::buildUnpack(MachineInstr &I,
                                             MachineRegisterInfo &MRI,
                                             MachineIRBuilder &MIB,
                                             MachineInstrBuilder &MI) {
  Register DstReg = I.getOperand(0).getReg();
  // In this case of G_INTRINSIC operand 1 is target intrinsic
  Register SrcReg = I.getOperand(2).getReg();
  Register SignReg = I.getOperand(3).getReg();

  unsigned OpCode = TII.getOpCode(I);
  MI = MIB.buildInstr(OpCode, {DstReg}, {}).addReg(SrcReg);
  auto Sign = getIConstantVRegValWithLookThrough(SignReg, MRI);
  if (!Sign)
    setRestoreCtrlRegister(MIB, *MI, MRI, TII.getUnpackSignCReg(), SignReg);
}

void AIEBaseInstructionSelector::buildPack(MachineInstr &I,
                                           MachineRegisterInfo &MRI,
                                           MachineIRBuilder &MIB,
                                           MachineInstrBuilder &MI) {
  Register DstReg = I.getOperand(0).getReg();
  // In this case of G_INTRINSIC_W_SIDE_EFFECTS, operand 1 is target intrinsic.
  Register SrcReg = I.getOperand(2).getReg();
  Register SignReg = I.getOperand(3).getReg();

  unsigned OpCode = TII.getOpCode(I);
  MI = MIB.buildInstr(OpCode, {DstReg}, {}).addReg(SrcReg);
  auto Sign = getIConstantVRegValWithLookThrough(SignReg, MRI);
  if (!Sign)
    setRestoreCtrlRegister(MIB, *MI, MRI, TII.getPackSignCReg(), SignReg);
}

bool AIEBaseInstructionSelector::canCombineCONVStore(MachineInstr &MemOp,
                                                     MachineInstr &CombOp) {
  const std::optional<APInt> NoImmediate = {};
  return getCombinedOpcodeCONVStore(MemOp, CombOp, NoImmediate).has_value();
}

bool AIEBaseInstructionSelector::canCombinePACK(MachineInstr &MemOp,
                                                MachineInstr &CombOp) {
  return getCombinedOpcodePACK(MemOp, CombOp, /*Immediate=*/std::nullopt,
                               /*IsSigned=*/true)
      .has_value();
}

bool AIEBaseInstructionSelector::canCombineSRS(MachineInstr &MemOp,
                                               MachineInstr &CombOp) {
  return getCombinedOpcodeSRS(MemOp, CombOp, /*Immediate=*/std::nullopt,
                              /*IsSigned=*/true)
      .has_value();
}

std::optional<LoadStoreOpcodes>
AIEBaseInstructionSelector::getCombinedOpcodeCONVStore(
    const MachineInstr &MemOp, const MachineInstr &CombOp,
    const std::optional<APInt> Immediate) {
  return {};
}

std::optional<Register>
AIEBaseInstructionSelector::getConvStoreNonConstantSignReg(
    const MachineInstr &ConvOp) const {
  return std::nullopt;
}

void AIEBaseInstructionSelector::addStoreConvSourceOperands(
    MachineInstrBuilder &NewInstr, MachineInstr &ConvOp,
    MachineRegisterInfo &MRI) {
  // Default implementation: add only the source register (operand 2).
  // Operand 1 is the intrinsic ID.
  Register SrcReg = ConvOp.getOperand(2).getReg();
  NewInstr.addUse(SrcReg);
}

bool AIEBaseInstructionSelector::selectG_AIE_STORE_CONV(
    MachineInstr &StoreI, MachineRegisterInfo &MRI) {
  Register ConvResult = (StoreI.uses().begin())->getReg();
  MachineInstr *ConvOp = getFoldableDef(StoreI, ConvResult, MRI);
  if (!ConvOp)
    return false;

  // The fused VST.CONV executes at the store.
  const std::optional<APInt> NoImmediate = {};
  std::optional<LoadStoreOpcodes> LSO =
      getCombinedOpcodeCONVStore(StoreI, *ConvOp, NoImmediate);
  if (!LSO || !canDelayCtrlRegReader(*ConvOp, StoreI, TII.get(LSO->ISelOpcode)))
    return false;

  std::optional<AddressingModeInfo> AddrModeInfo =
      getOrDefineAddressingRegister(StoreI, MRI);
  if (!AddrModeInfo)
    return false;

  LSO = getCombinedOpcodeCONVStore(StoreI, *ConvOp,
                                   AddrModeInfo->ImmediateOffset);
  if (!LSO)
    return false;

  // Check if we need to program the SRS sign control register for a
  // non-constant sign parameter before emitting the fused VST.CONV.
  std::optional<Register> SignReg = getConvStoreNonConstantSignReg(*ConvOp);

  carryCtrlRegs(*ConvOp, StoreI, TII.get(LSO->ISelOpcode), MRI);
  auto NewInstr = MIB.buildInstr(LSO->ISelOpcode);

  for (auto Def : StoreI.defs())
    NewInstr.addDef(Def.getReg());

  // Operand order differs between targets
  if (storeConvSourceBeforeAddressingMode()) {
    addStoreConvSourceOperands(NewInstr, *ConvOp, MRI);
    addAddressingMode(NewInstr, *AddrModeInfo, LSO->FitsImmediateRange, false,
                      MRI);
  } else {
    addAddressingMode(NewInstr, *AddrModeInfo, LSO->FitsImmediateRange, false,
                      MRI);
    addStoreConvSourceOperands(NewInstr, *ConvOp, MRI);
  }

  NewInstr.cloneMemRefs(StoreI);

  if (SignReg)
    setRestoreCtrlRegister(MIB, *NewInstr, MRI, TRI.getSRSSignCtrlReg(),
                           *SignReg);

  makeDeadMI(*ConvOp, MRI);
  StoreI.eraseFromParent();
  return constrainSelectedInstRegOperands(*NewInstr.getInstr(), TII, TRI, RBI);
}

bool AIEBaseInstructionSelector::selectG_AIE_LOAD_CONV(
    MachineInstr &CONVI, MachineRegisterInfo &MRI) {
  Register LoadResult = CONVI.getOperand(2).getReg();
  MachineInstr *LoadOp = getFoldableDef(CONVI, LoadResult, MRI);
  if (!LoadOp)
    return false;
  const std::optional<APInt> NoImmediate = {};
  std::optional<LoadStoreOpcodes> LSO =
      getCombinedOpcodeCONVLoad(*LoadOp, CONVI, NoImmediate);
  if (!LSO)
    return false;

  MachineInstr *InsertionPoint = &CONVI;

  // We can try to advance the combined
  // instruction to the load's position.
  if (canAdvanceOp(*LoadOp, CONVI, MRI, TII.get(LSO->ISelOpcode))) {
    InsertionPoint = LoadOp;
  } else if (!canDelayMemOp(*LoadOp, CONVI, MRI, /*FoldsLoad=*/true)) {
    // Do not try to combine if one of the load's defs is used by another
    // instruction between the load and the VCONV or if there is a store
    // between the load and the VCONV.
    return false;
  }

  MIB.setInstr(*InsertionPoint);

  std::optional<AddressingModeInfo> AMInfo =
      getOrDefineAddressingRegister(*LoadOp, MRI);

  if (!AMInfo) {
    if (InsertionPoint != &CONVI)
      MIB.setInstr(CONVI);
    return false;
  }

  LSO = getCombinedOpcodeCONVLoad(AMInfo->MemI, CONVI, AMInfo->ImmediateOffset);
  assert(LSO && "Unexpected VLDA.CONV combine failure");
  carryCtrlRegs(CONVI, *InsertionPoint, TII.get(LSO->ISelOpcode), MRI);

  Register DstReg = CONVI.getOperand(0).getReg();

  auto NewInstr = MIB.buildInstr(LSO->ISelOpcode);

  NewInstr.addDef(DstReg);

  for (auto *Def = std::next(AMInfo->MemI.defs().begin());
       Def != AMInfo->MemI.defs().end(); ++Def)
    NewInstr.addDef(Def->getReg());

  addAddressingMode(NewInstr, *AMInfo, LSO->FitsImmediateRange, false, MRI);

  NewInstr.cloneMemRefs(AMInfo->MemI);

  fixDebugUsesOfFoldedLoad(*LoadOp, CONVI, InsertionPoint == &CONVI, MRI);
  CONVI.eraseFromParent();

  if (!constrainSelectedInstRegOperands(*NewInstr.getInstr(), TII, TRI, RBI))
    return false;

  LoadOp->eraseFromParent();

  return true;
}

bool AIEBaseInstructionSelector::selectVCONV(MachineInstr &I,
                                             MachineRegisterInfo &MRI) {
  // Try to match CONV combine
  if (selectG_AIE_LOAD_CONV(I, MRI))
    return true;
  // Resort to TableGen'ed selection patterns
  return selectImpl(I, *CoverageInfo);
}

bool AIEBaseInstructionSelector::selectG_AIE_LOAD_UNPACK(
    MachineInstr &UNPACKI, MachineRegisterInfo &MRI) {
  Register LoadResult = (std::next(UNPACKI.uses().begin()))->getReg();
  MachineInstr *LoadOp = getFoldableDef(UNPACKI, LoadResult, MRI);
  if (!LoadOp)
    return false;

  // The instruction defining the unpack source is not necessarily a load: the
  // source can be produced by any vector-defining instruction. Generic AIE
  // intrinsic pseudos (e.g. the SRS intrinsics) are conservatively marked
  // mayLoad but carry no memory operand. Bail out unless LoadOp is a generic
  // memory opcode.
  if (!TII.isGenericMemOpcode(LoadOp->getOpcode()))
    return false;

  Register DstReg = UNPACKI.getOperand(0).getReg();
  // In this case of G_INTRINSIC operand 1 is target intrinsic
  // In this case the operand 2 is the source register which is the loaded value
  Register SignReg = UNPACKI.getOperand(3).getReg();

  auto SignVal = getIConstantVRegValWithLookThrough(SignReg, MRI);
  bool ConstantSign = SignVal.has_value();
  const bool IsSigned = ConstantSign ? SignVal.value().Value == 0x1 : false;
  const std::optional<APInt> NoImmediate = {};
  std::optional<LoadStoreOpcodes> LSO =
      getCombinedOpcodeUNPACKLoad(*LoadOp, UNPACKI, NoImmediate, IsSigned);
  if (!LSO)
    return false;

  // Should we build the instruction at load's position?
  bool ShouldAdvanceOp = false;

  // Do not try to combine if one of the load's defs is used by another
  // instruction between the load and the VUNPACK or if there is a store
  // between the load and the VUNPACK.
  if (!canDelayMemOp(*LoadOp, UNPACKI, MRI, /*FoldsLoad=*/true)) {
    // If we cannot delay the load, we can try to advance the combined
    // instruction to the load's position.
    if (canAdvanceOp(*LoadOp, UNPACKI, MRI, TII.get(LSO->ISelOpcode)))
      ShouldAdvanceOp = true;
    else
      return false;
  }

  MIB.setInstr(ShouldAdvanceOp ? *LoadOp : UNPACKI);
  std::optional<AddressingModeInfo> AddrModeInfo =
      getOrDefineAddressingRegister(*LoadOp, MRI);
  if (!AddrModeInfo) {
    MIB.setInstr(UNPACKI);
    return false;
  }

  LSO = getCombinedOpcodeUNPACKLoad(*LoadOp, UNPACKI,
                                    AddrModeInfo->ImmediateOffset, IsSigned);

  assert(LSO && "Unexpected VLDB.UNPACK combine failure");
  carryCtrlRegs(UNPACKI, ShouldAdvanceOp ? *LoadOp : UNPACKI,
                TII.get(LSO->ISelOpcode), MRI);

  auto NewInstr = MIB.buildInstr(LSO->ISelOpcode);

  NewInstr.addDef(DstReg);

  for (auto *Def = std::next(LoadOp->defs().begin());
       Def != LoadOp->defs().end(); ++Def) {
    NewInstr.addDef(Def->getReg());
  }

  addAddressingMode(NewInstr, *AddrModeInfo, LSO->FitsImmediateRange, false,
                    MRI);

  NewInstr.cloneMemRefs(*LoadOp);

  setUnpackSizeRegister(MIB, *NewInstr, MRI,
                        cast<GIntrinsic>(UNPACKI).getIntrinsicID());

  if (!ConstantSign)
    setRestoreCtrlRegister(MIB, *NewInstr, MRI, TRI.getUnpackSignCtrlReg(),
                           SignReg);

  fixDebugUsesOfFoldedLoad(*LoadOp, UNPACKI, !ShouldAdvanceOp, MRI);
  UNPACKI.eraseFromParent();

  if (!constrainSelectedInstRegOperands(*NewInstr.getInstr(), TII, TRI, RBI))
    return false;

  LoadOp->eraseFromParent();

  return true;
}

bool AIEBaseInstructionSelector::selectG_AIE_STORE_PACK(
    MachineInstr &StoreI, MachineRegisterInfo &MRI) {

  Register PackResult = (StoreI.uses().begin())->getReg();
  MachineInstr *PackOp = getFoldableDef(StoreI, PackResult, MRI);
  if (!PackOp || !canCombinePACK(StoreI, *PackOp))
    return false;

  // Note: Operand 1 is the ID of the intrinsic
  Register SrcReg = PackOp->getOperand(2).getReg();
  Register SignReg = PackOp->getOperand(3).getReg();

  auto SignVal = getIConstantVRegValWithLookThrough(SignReg, MRI);
  bool ConstantSign = SignVal ? true : false;
  // SignVal = 1 for signed and 0 for dynamically signed
  const bool IsSigned = ConstantSign ? SignVal.value().Value == 0x1 : false;

  // The fused VST.PACK executes at the store.
  const std::optional<APInt> NoImmediate = {};
  std::optional<LoadStoreOpcodes> LSO =
      getCombinedOpcodePACK(StoreI, *PackOp, NoImmediate, IsSigned);
  if (!LSO || !canDelayCtrlRegReader(*PackOp, StoreI, TII.get(LSO->ISelOpcode)))
    return false;

  std::optional<AddressingModeInfo> AddrModeInfo =
      getOrDefineAddressingRegister(StoreI, MRI);
  if (!AddrModeInfo)
    return false;

  unsigned MemOpLoadStoreSize = getLoadStoreSize(StoreI);
  TypeSize SrcRegSize = MRI.getType(SrcReg).getSizeInBits();
  assert(((MemOpLoadStoreSize == 256 && SrcRegSize == 512) ||
          (MemOpLoadStoreSize == 512 && SrcRegSize == 1024)) &&
         "Unexpected VST.PACK size");

  LSO = getCombinedOpcodePACK(StoreI, *PackOp, AddrModeInfo->ImmediateOffset,
                              IsSigned);

  assert(LSO && "Unexpected VST.PACK combine failure");

  carryCtrlRegs(*PackOp, StoreI, TII.get(LSO->ISelOpcode), MRI);

  // Note: the output size (I8 or I4) is not encoded as part of the instruction,
  // but it is read from the crPackSize register.
  auto NewInstr = MIB.buildInstr(LSO->ISelOpcode);

  for (auto Def : StoreI.defs())
    NewInstr.addDef(Def.getReg());

  NewInstr.addUse(SrcReg);

  addAddressingMode(NewInstr, *AddrModeInfo, LSO->FitsImmediateRange, false,
                    MRI);

  NewInstr.cloneMemRefs(StoreI);

  // Set the crPackSize before NewInstr
  // Selects the size of the Pack instructions
  // 0 – Destination is 4 bits
  // 1 – Destination is 8 bits
  Register PackSizeReg = TRI.getPackSizeCtrlReg();
  if (PackSizeReg.isValid()) {
    const bool Is8Bit =
        isPackI8Intrinsic(cast<GIntrinsic>(PackOp)->getIntrinsicID());
    setRestoreCtrlRegister(MIB, *NewInstr, MRI, PackSizeReg, Is8Bit);
  }

  Register PackSignReg = TRI.getPackSignCtrlReg();
  if (!ConstantSign && PackSignReg.isValid())
    setRestoreCtrlRegister(MIB, *NewInstr, MRI, PackSignReg, SignReg);

  StoreI.eraseFromParent();
  makeDeadMI(*PackOp, MRI);
  return constrainSelectedInstRegOperands(*NewInstr.getInstr(), TII, TRI, RBI);
}

std::optional<AddressingModeInfo>
AIEBaseInstructionSelector::getOrDefineAddressingRegister(
    MachineInstr &MemI, MachineRegisterInfo &MRI) {
  return {};
}

std::optional<LoadStoreOpcodes>
AIEBaseInstructionSelector::getCombinedOpcodeCONVLoad(
    const MachineInstr &MemOp, const MachineInstr &CombOp,
    const std::optional<APInt> Immediate) {
  return {};
}

std::optional<unsigned>
AIEBaseInstructionSelector::getNoSideEffectsOpcode(unsigned Opcode) const {
  if (Opcode == TargetOpcode::G_INTRINSIC_W_SIDE_EFFECTS)
    return TargetOpcode::G_INTRINSIC;
  return std::nullopt;
}

// Make an instruction that a fused instruction replaces, trivially dead, for
// instruction selection to erase it: drop its side effects and give its defs,
// which the fused instruction now defines, new virtual registers. The debug
// uses of a def that the fused instruction does not define become undef.
void AIEBaseInstructionSelector::makeDeadMI(MachineInstr &MI,
                                            MachineRegisterInfo &MRI) {
  if (auto NoSEOpcode = getNoSideEffectsOpcode(MI.getOpcode()))
    MI.setDesc(TII.get(*NoSEOpcode));

  for (auto *Def = MI.defs().begin(); Def != MI.defs().end(); ++Def) {
    const Register OldReg = Def->getReg();
    Def->setReg(MRI.cloneVirtualRegister(OldReg));
    if (MRI.def_empty(OldReg))
      undefDebugUsesOfFoldedValue(OldReg, MRI);
  }
  // This helper cannot make this instruction trivially dead, e.g. a volatile
  // load, and need to be erased explicitly.
  assert(isTriviallyDead(MI, MRI) && "Expected a trivially dead instruction");
}

void AIEBaseInstructionSelector::insertPtrAddForOffset(MachineRegisterInfo &MRI,
                                                       MachineInstr &MemI) {
  // The offset is not an immediate or the immediate does not fit the immediate
  // range. Instruction select PTR_ADD for the splitting of instruction. E.g.:
  // $x0 = G_AIE_OFFSET_LOAD %ptr, %offset has to be selected to
  // %new_ptr = PTR_ADD %ptr, %offset
  // $wh0 = VLDA_dmw_lda_w_ag_idx_imm %new_ptr, #32
  // $wl0 = VLDA_dmw_lda_w_ag_idx_imm %new_ptr, #0

  // This function only gets called for G_AIE_OFFSET_LOAD AND G_AIE_OFFSET_STORE
  // Both instruction have the pointer and the offset in the same operands
  assert(TII.isGenericOffsetMemOpcode(MemI.getOpcode()) &&
         "Unexpected instruction in instrPtrAddForOffset");
  const unsigned PostIncIndexedOffset =
      TII.isPostincIndexedLoadStoreOpcode(MemI.getOpcode()) ? 1 : 0;
  const unsigned PointerRegIndex = 1 + PostIncIndexedOffset;
  const unsigned OffsetRegIndex = 2 + PostIncIndexedOffset;

  Register NewPtrReg =
      MRI.cloneVirtualRegister(MemI.getOperand(PointerRegIndex).getReg());
  MachineInstrBuilder NewPtr =
      MIB.buildInstr(TargetOpcode::G_PTR_ADD)
          .addDef(NewPtrReg)
          .addReg(MemI.getOperand(PointerRegIndex).getReg())
          .addReg(MemI.getOperand(OffsetRegIndex).getReg());

  if (!selectImpl(*NewPtr.getInstr(), *CoverageInfo))
    llvm_unreachable("Unexpected failure selecting G_PTR_ADD");

  MemI.getOperand(PointerRegIndex).setReg(NewPtrReg);
}

bool AIEBaseInstructionSelector::foldJNZDTripPlusOne(MachineInstr &I,
                                                     MachineRegisterInfo &MRI) {
  MachineInstr *Add = MRI.getVRegDef(I.getOperand(2).getReg());
  if (!Add || Add->getOpcode() != TargetOpcode::G_ADD)
    return false;
  if (!Add->getOperand(1).isReg() || !Add->getOperand(2).isReg())
    return false;

  auto IsOne = [&MRI](Register Reg) {
    auto Const = getIConstantVRegValWithLookThrough(Reg, MRI);
    return Const && Const->Value == 1;
  };
  Register LHS = Add->getOperand(1).getReg();
  Register RHS = Add->getOperand(2).getReg();
  Register Backedge;
  if (IsOne(RHS))
    Backedge = LHS;
  else if (IsOne(LHS))
    Backedge = RHS;
  else
    return false;

  // Place the copy next to the backedge count so an otherwise empty preheader
  // can be removed.
  if (MachineInstr *SrcDef = MRI.getVRegDef(Backedge);
      SrcDef && SrcDef->getParent() != I.getParent()) {
    MachineBasicBlock *DefMBB = SrcDef->getParent();
    MIB.setInsertPt(*DefMBB, SrcDef->isPHI()
                                 ? DefMBB->getFirstNonPHI()
                                 : std::next(SrcDef->getIterator()));
  }
  auto Copy = MIB.buildInstr(TargetOpcode::COPY, {I.getOperand(0).getReg()},
                             {Backedge});
  I.eraseFromParent();
  return selectCopy(*Copy, MRI);
}

bool AIEBaseInstructionSelector::selectStartLoop(MachineInstr &I,
                                                 MachineRegisterInfo &MRI) {

  assert(I.getOpcode() == TargetOpcode::G_INTRINSIC_W_SIDE_EFFECTS);

  auto JNZDSupport = TII.getJNZDSupport();
  if (!JNZDSupport) {
    return false;
  }

  const Register DstReg = I.getOperand(0).getReg();
  // The first argument to start_loop_iterations is the loop trip count.
  // We need to pre-adjust that number to receive the proper backedge-taken
  // count
  if (foldJNZDTripPlusOne(I, MRI))
    return true;

  if (auto Const =
          getIConstantVRegValWithLookThrough(I.getOperand(2).getReg(), MRI)) {
    auto OpCode = TII.getConstantMovOpcode(MRI, DstReg, Const->Value);
    assert(OpCode && "Failed to get constant mov opcode during ISel");
    auto Mov = MIB.buildInstr(*OpCode, {DstReg}, {})
                   .addImm(Const->Value.getSExtValue() - 1);
    I.eraseFromParent();
    return constrainSelectedInstRegOperands(*Mov, TII, TRI, RBI);
  }

  // Not a constant trip count, decrement at runtime. Decrement next to the
  // trip count definition, so that an otherwise empty preheader can be
  // removed instead of executing the decrement on every outer iteration.
  if (MachineInstr *TCDef = MRI.getVRegDef(I.getOperand(2).getReg());
      TCDef && TCDef->getParent() != I.getParent()) {
    MachineBasicBlock *DefMBB = TCDef->getParent();
    MIB.setInsertPt(*DefMBB, TCDef->isPHI() ? DefMBB->getFirstNonPHI()
                                            : std::next(TCDef->getIterator()));
  }
  auto ADDI = MIB.buildInstr(JNZDSupport->DecTripCountOpcode, {I.getOperand(0)},
                             {I.getOperand(2)})
                  .addImm(-1);
  I.eraseFromParent();
  return constrainSelectedInstRegOperands(*ADDI, TII, TRI, RBI);
}

bool AIEBaseInstructionSelector::selectG_SEXT_INREG(
    MachineInstr &I, MachineRegisterInfo &MRI,
    const std::pair<unsigned, unsigned> &Opcodes) {
  Register DstReg = I.getOperand(0).getReg();
  Register SrcReg = I.getOperand(1).getReg();

  const RegisterBank *DstRB = RBI.getRegBank(DstReg, MRI, TRI);
  const RegisterBank *SrcRB = RBI.getRegBank(SrcReg, MRI, TRI);

  // We only support sign-extension on GPRs
  if (DstRB->getID() != SrcRB->getID() ||
      DstRB->getID() != TRI.getGPRRegBankID())
    return false;

  int64_t Imm = I.getOperand(2).getImm();
  MachineInstrBuilder MI;
  if (Imm == 8) {
    MI = MIB.buildInstr(Opcodes.first, {DstReg}, {SrcReg});
  } else if (Imm == 16) {
    MI = MIB.buildInstr(Opcodes.second, {DstReg}, {SrcReg});
  } else {
    llvm_unreachable("Cannot handle type in selectG_SEXT_INREG");
  }

  I.eraseFromParent();
  return constrainSelectedInstRegOperands(*MI, TII, TRI, RBI);
}

bool AIEBaseInstructionSelector::selectG_TRUNC(MachineInstr &I,
                                               MachineRegisterInfo &MRI,
                                               const unsigned SubRegIdx) {
  Register SrcReg = I.getOperand(1).getReg();
  LLT SrcTy = MRI.getType(SrcReg);
  unsigned SrcSize = SrcTy.getSizeInBits();
  // G_TRUNC S32 <- S64
  if (SrcSize == 64) {
    Register DstReg = I.getOperand(0).getReg();
    MachineInstrBuilder MI = MIB.buildInstr(TargetOpcode::COPY, {DstReg}, {})
                                 .addReg(SrcReg, 0, SubRegIdx);
    I.eraseFromParent();
    return selectCopy(*MI.getInstr(), MRI);
  } else if (SrcTy.isVector()) {
    assert(SrcSize >= 512 && "Invalid vector size for G_TRUNC source vector!");
    return selectImpl(I, *CoverageInfo);
  } else {
    I.setDesc(TII.get(TargetOpcode::COPY));
    return selectCopy(I, MRI);
  }
}

bool AIEBaseInstructionSelector::selectG_CONSTANT(MachineInstr &I,
                                                  MachineRegisterInfo &MRI) {
  // TODO: it isn't easy to rely on TableGen patterns, as there's poor support
  // for pointer types. If GlobalISel ever get its own pattern language with
  // pointer types properly supported, we should use it.
  const Register DstReg = I.getOperand(0).getReg();
  const LLT Ty = MRI.getType(DstReg);
  assert((Ty == LLT::pointer(0, 20) || Ty == LLT::scalar(20) ||
          Ty == LLT::scalar(32) || Ty == LLT::scalar(5)) &&
         "Only support 5, 20, 32-bit integer and 20-bit pointer constants");
  const RegisterBank &DstRB = *RBI.getRegBank(DstReg, MRI, TRI);
  assert((DstRB.getID() == TRI.getPTRRegBankID() ||
          DstRB.getID() == TRI.getMODRegBankID() ||
          DstRB.getID() == TRI.getGPRRegBankID() ||
          DstRB.getID() == TRI.getIDXRegBankID()) &&
         "Expected constants only on GPR, MOD, PTR and IDX register banks");

  APInt Imm = I.getOperand(1).getCImm()->getValue();
  auto OpCode = TII.getConstantMovOpcode(MRI, DstReg, Imm);
  assert(OpCode && "Failed to get constant mov opcode during ISel");
  MachineInstr &MI = *MIB.buildInstr(*OpCode, {DstReg}, {})
                          .addImm(Imm.getSExtValue())
                          .getInstr();

  I.eraseFromParent();
  return constrainSelectedInstRegOperands(MI, TII, TRI, RBI);
}

bool AIEBaseInstructionSelector::selectGetCoreID(MachineInstr &I,
                                                 MachineRegisterInfo &MRI,
                                                 Register CoreID) {

  Register DstReg = I.getOperand(0).getReg();

  auto CopyInstr =
      MIB.buildInstr(TargetOpcode::COPY, {DstReg}, {}).addReg(CoreID);
  if (!selectCopy(*CopyInstr, MRI)) {
    return false;
  }

  I.eraseFromParent();
  return true;
}

bool AIEBaseInstructionSelector::selectReadTM(MachineInstr &I,
                                              MachineRegisterInfo &MRI,
                                              unsigned Opcode) {
  Register Dest = I.getOperand(0).getReg();
  Register Ptr = I.getOperand(2).getReg();

  MachineMemOperand *MMO = getTileMemOperand(
      I, MachineMemOperand::MOLoad | MachineMemOperand::MOVolatile);
  MachineInstrBuilder MI =
      MIB.buildInstr(Opcode, {Dest}, {Ptr}).addMemOperand(MMO).addImm(0x0);

  I.eraseFromParent();
  return constrainSelectedInstRegOperands(*MI, TII, TRI, RBI);
}

bool AIEBaseInstructionSelector::selectWriteTM(MachineInstr &I,
                                               MachineRegisterInfo &MRI,
                                               unsigned Opcode) {
  Register Value = I.getOperand(1).getReg();
  Register Ptr = I.getOperand(2).getReg();

  MachineMemOperand *MMO = getTileMemOperand(I, MachineMemOperand::MOStore);
  MachineInstrBuilder MI =
      MIB.buildInstr(Opcode, {}, {Value, Ptr}).addMemOperand(MMO).addImm(0x0);

  I.eraseFromParent();
  return constrainSelectedInstRegOperands(*MI, TII, TRI, RBI);
}

// Select extract 128-bit vectors
bool AIEBaseInstructionSelector::selectExtractI128(MachineInstr &I,
                                                   Register DstReg,
                                                   Register SrcReg,
                                                   MachineRegisterInfo &MRI,
                                                   MachineFunction &MF) {
  LLT DstTy = MRI.getType(DstReg);
  assert(DstTy.getSizeInBits() == 128);
  LLT SrcTy = MRI.getType(SrcReg);

  unsigned SubReg = getNoSubRegIdx();
  switch (SrcTy.getSizeInBits()) {
  case 256:
    SubReg = getNoSubRegIdx();
    break;
  case 512:
    SubReg = getSub256LoIdx();
    break;
  default:
    llvm_unreachable("Unexpected input size for extracting 128-bit vector");
  }

  // Select using a COPY to a 128-bit register.
  MachineInstr *CopyMI = MIB.buildInstr(TargetOpcode::COPY, {DstReg}, {})
                             .addReg(SrcReg, 0, SubReg);
  constrainOperandRegClass(MF, TRI, MRI, TII, RBI, *CopyMI, getVEC128RegClass(),
                           CopyMI->getOperand(0));

  I.eraseFromParent();
  return true;
}

// Build Instruction to set control register
bool AIEBaseInstructionSelector::selectSetControlRegister(
    MachineInstr &I, MachineRegisterInfo &MRI) {

  const Register IdxReg = I.getOperand(1).getReg();
  const Register SrcReg = I.getOperand(2).getReg();

  // Check if the argument is constant for register map index.
  const auto Idx = getIConstantVRegValWithLookThroughOrFail(
      IdxReg, MRI, "Expected const value for control register map index.");

  const std::optional<MCRegister> CtrlReg =
      TRI.getControlRegister(Idx.Value.getZExtValue());
  if (!CtrlReg || !buildSetCtrlRegister(MIB, *CtrlReg, SrcReg, MRI))
    return false;

  I.eraseFromParent();
  return true;
}

MachineInstr *AIEBaseInstructionSelector::buildSetCtrlRegister(
    MachineIRBuilder &MIB, MCRegister CtrlReg, Register SrcReg,
    MachineRegisterInfo &MRI) {
  // Handle const input val for control regs. A value that no move encodes is
  // copied from the register that holds it.
  if (const auto Src = getIConstantVRegValWithLookThrough(SrcReg, MRI)) {
    const unsigned SrcConstVal =
        TRI.matchControlRegisterBitwidth(CtrlReg, Src->Value.getZExtValue());
    const unsigned Width =
        llvm::popcount(TRI.matchControlRegisterBitwidth(CtrlReg, ~0u));
    for (const unsigned Opcode : TII.getMovesImmToCtrlReg(CtrlReg))
      if (const std::optional<int64_t> Imm =
              getMoveImmediate(TII, Opcode, SrcConstVal, Width)) {
        MachineInstr *MI = setCtrlRegister(MIB, CtrlReg, *Imm, Opcode);
        return constrainSelectedInstRegOperands(*MI, TII, TRI, RBI) ? MI
                                                                    : nullptr;
      }
  }

  MachineInstr *Copy =
      MIB.buildInstr(TargetOpcode::COPY, {Register(CtrlReg)}, {})
          .addReg(SrcReg);
  return selectCopy(*Copy, MRI) ? Copy : nullptr;
}

bool AIEBaseInstructionSelector::selectG_AIE_UNPAD_VECTOR(
    MachineInstr &I, Register DstReg, Register SrcReg, MachineRegisterInfo &MRI,
    MachineFunction &MF) {
  const LLT DstTy = MRI.getType(DstReg);
  if (DstTy.getSizeInBits() == 128)
    return selectExtractI128(I, DstReg, SrcReg, MRI, MF);

  assert(DstTy.getSizeInBits() == 256);
  const LLT SrcTy = MRI.getType(SrcReg);
  const unsigned SrcTySize = SrcTy.getSizeInBits();
  assert(SrcTySize == 512);

  // Select using a COPY to a 256-bit register.
  MachineInstr *CopyMI = MIB.buildInstr(TargetOpcode::COPY, {DstReg}, {})
                             .addReg(SrcReg, 0, getSub256LoIdx());
  constrainOperandRegClass(MF, TRI, MRI, TII, RBI, *CopyMI, getVEC256RegClass(),
                           CopyMI->getOperand(0));
  I.eraseFromParent();
  return true;
}

bool AIEBaseInstructionSelector::selectSetI128(MachineInstr &I,
                                               MachineOperand &DstReg,
                                               MachineOperand &SrcReg,
                                               MachineRegisterInfo &MRI,
                                               MachineFunction &MF) {
  LLT SrcTy = MRI.getType(SrcReg.getReg());
  assert(SrcTy.getSizeInBits() == 128);
  LLT DstTy = MRI.getType(DstReg.getReg());
  const unsigned DstTySize = DstTy.getSizeInBits();
  assert(DstTySize == 256 || DstTySize == 512);

  // Constrain input vector to VEC128 RC, and output to VEC256/VEC512
  const TargetRegisterClass &OutRC =
      DstTySize == 256 ? getVEC256RegClass() : getVEC512RegClass();
  constrainOperandRegClass(MF, TRI, MRI, TII, RBI, I, getVEC128RegClass(),
                           SrcReg);
  constrainOperandRegClass(MF, TRI, MRI, TII, RBI, I, OutRC, DstReg);

  if (DstTySize == 256) {
    MIB.buildInstr(TargetOpcode::COPY, {DstReg}, {SrcReg});
  } else if (DstTySize == 512) {
    auto SrcInW =
        MIB.buildInstr(TargetOpcode::COPY, {&getVEC256RegClass()}, {SrcReg});
    // Create 512-bit sources from 256-bit sources.
    MIB.buildInstr(TargetOpcode::REG_SEQUENCE, {DstReg}, {})
        .addReg(SrcInW.getReg(0))
        .addImm(getSub256LoIdx());
  } else {
    llvm_unreachable("Expected 256 or 512 bit input vector");
  }

  I.eraseFromParent();
  return true;
}

// Build Instruction to get control register
bool AIEBaseInstructionSelector::selectGetControlRegister(
    MachineInstr &I, MachineRegisterInfo &MRI) {

  const Register DstReg = I.getOperand(0).getReg();
  // In this case of G_INTRINSIC operand 1 is target intrinsic
  const Register IdxReg = I.getOperand(2).getReg();

  // Check if the argument is constant for register map index.
  const auto Idx = getIConstantVRegValWithLookThroughOrFail(
      IdxReg, MRI, "Expected const value for control register map index.");

  const std::optional<MCRegister> CtrlReg =
      TRI.getControlRegister(Idx.Value.getZExtValue());
  if (!CtrlReg)
    return false;
  const MachineFunction &MF = *I.getParent()->getParent();

  if (!RBI.constrainGenericRegister(DstReg, *TRI.getGPRRegClass(MF), MRI))
    return false;

  auto CopyInstr =
      MIB.buildInstr(TargetOpcode::COPY, {DstReg}, {}).addReg(*CtrlReg);
  if (!selectCopy(*CopyInstr, MRI))
    return false;

  I.eraseFromParent();
  return true;
}

bool AIEBaseInstructionSelector::selectG_AIE_PAD_VECTOR_UNDEF(
    MachineInstr &I, MachineOperand &DstReg, MachineOperand &SrcReg,
    MachineRegisterInfo &MRI, MachineFunction &MF) {
  const LLT SrcTy = MRI.getType(SrcReg.getReg());
  if (SrcTy.getSizeInBits() == 128)
    return selectSetI128(I, DstReg, SrcReg, MRI, MF);

  assert(SrcTy.getSizeInBits() == 256);
  const LLT DstTy = MRI.getType(DstReg.getReg());
  const unsigned DstTySize = DstTy.getSizeInBits();
  assert(DstTySize == 512);

  // Constrain input vector to VEC256 RC, and output to VEC512
  const TargetRegisterClass &OutRC = getVEC512RegClass();
  constrainOperandRegClass(MF, TRI, MRI, TII, RBI, I, getVEC256RegClass(),
                           SrcReg);
  constrainOperandRegClass(MF, TRI, MRI, TII, RBI, I, OutRC, DstReg);
  MIB.buildInstr(TargetOpcode::REG_SEQUENCE, {DstReg}, {SrcReg})
      .addImm(getSub256LoIdx());

  I.eraseFromParent();
  return true;
}

// Build Instruction to set status register
bool AIEBaseInstructionSelector::selectSetStatusRegister(
    MachineInstr &I, MachineRegisterInfo &MRI) {

  const Register IdxReg = I.getOperand(1).getReg();
  const Register SrcReg = I.getOperand(2).getReg();

  // Check if the argument is constant for register map index.
  const auto Idx = getIConstantVRegValWithLookThroughOrFail(
      IdxReg, MRI, "Expected const value for status register map index.");

  const std::optional<MCRegister> StatusReg =
      TRI.getStatusRegister(Idx.Value.getZExtValue());
  if (!StatusReg)
    return false;

  // Handle const input val for status regs.
  if (const auto Src = getIConstantVRegValWithLookThrough(SrcReg, MRI)) {
    const unsigned SrcConstVal =
        TRI.matchStatusRegisterBitwidth(*StatusReg, Src->Value.getZExtValue());

    MachineInstrBuilder MI = setStatusRegister(MIB, *StatusReg, SrcConstVal);
    I.eraseFromParent();
    return constrainSelectedInstRegOperands(*MI, TII, TRI, RBI);
  }

  auto CopyInstr =
      MIB.buildInstr(TargetOpcode::COPY, {Register(*StatusReg)}, {})
          .addReg(SrcReg);
  if (!selectCopy(*CopyInstr, MRI))
    return false;

  I.eraseFromParent();
  return true;
}

// Build Instruction to get status register
bool AIEBaseInstructionSelector::selectGetStatusRegister(
    MachineInstr &I, MachineRegisterInfo &MRI) {

  const Register DstReg = I.getOperand(0).getReg();
  // In this case of G_INTRINSIC operand 1 is target intrinsic
  const Register IdxReg = I.getOperand(2).getReg();

  // Check if the argument is constant for register map index.
  const auto Idx = getIConstantVRegValWithLookThroughOrFail(
      IdxReg, MRI, "Expected const value for status register map index.");

  const std::optional<MCRegister> StatusReg =
      TRI.getStatusRegister(Idx.Value.getZExtValue());
  if (!StatusReg)
    return false;
  const MachineFunction &MF = *I.getParent()->getParent();

  if (!RBI.constrainGenericRegister(DstReg, *TRI.getGPRRegClass(MF), MRI))
    return false;

  auto CopyInstr =
      MIB.buildInstr(TargetOpcode::COPY, {DstReg}, {}).addReg(*StatusReg);
  if (!selectCopy(*CopyInstr, MRI))
    return false;

  I.eraseFromParent();
  return true;
}

bool AIEBaseInstructionSelector::selectVUPS(
    MachineInstr &I, MachineRegisterInfo &MRI,
    std::optional<unsigned> crUPSModeVal) {
  // First try to match UPS combine
  if (selectG_AIE_LOAD_UPS(I, MRI, crUPSModeVal))
    return true;

  const Register DstReg = I.getOperand(0).getReg();
  // In this case of G_INTRINSIC_W_SIDE_EFFECTS operand 1 is target intrinsic
  const Register SrcReg = I.getOperand(2).getReg();
  const Register ShftReg = I.getOperand(3).getReg();
  const Register SignReg = I.getOperand(4).getReg();

  if (crUPSModeVal.has_value()) {
    // Selects the mode of the accumulator for UPS instructions
    // 0 – 32-bit accumulator lane
    // 1 – 64-bit accumulator lane
    setRestoreCtrlRegister(MIB, I, MRI, TII.getUPSModeControlRegister(),
                           *crUPSModeVal);
  }

  if (const auto SignVal = getIConstantVRegValWithLookThrough(SignReg, MRI)) {
    // Handle constant sign through instruction patterns
    return selectImpl(I, *CoverageInfo);
  }

  const unsigned OpCode = TII.getOpCode(I);
  MachineInstrBuilder MI =
      MIB.buildInstr(OpCode, {DstReg}, {}).addReg(SrcReg).addReg(ShftReg);

  setRestoreCtrlRegister(MIB, *MI, MRI, TII.getUPSSignControlRegister(),
                         SignReg);

  I.eraseFromParent();
  return constrainSelectedInstRegOperands(*MI, TII, TRI, RBI);
}

bool AIEBaseInstructionSelector::selectG_AIE_STORE_SRS(
    MachineInstr &StoreI, MachineRegisterInfo &MRI) {
  Register SrsResult = (StoreI.uses().begin())->getReg();
  MachineInstr *SrsOp = getFoldableDef(StoreI, SrsResult, MRI);
  if (!SrsOp || !canCombineSRS(StoreI, *SrsOp))
    return false;

  // Note: Operand 1 is the ID of the intrinsic
  Register SrcReg = SrsOp->getOperand(2).getReg();
  Register ShftReg = SrsOp->getOperand(3).getReg();
  Register SignReg = SrsOp->getOperand(4).getReg();

  auto SignVal = getIConstantVRegValWithLookThrough(SignReg, MRI);
  bool ConstantSign = SignVal.has_value();
  // SignVal = 1 for signed and 0 for unsigned
  const bool IsSigned = ConstantSign ? SignVal->Value == 0x1 : false;

  // The fused VST.SRS executes at the store.
  const std::optional<APInt> NoImmediate = {};
  std::optional<LoadStoreOpcodes> LSO =
      getCombinedOpcodeSRS(StoreI, *SrsOp, NoImmediate, IsSigned);
  if (!LSO || !canDelayCtrlRegReader(*SrsOp, StoreI, TII.get(LSO->ISelOpcode)))
    return false;

  std::optional<AddressingModeInfo> AddrModeInfo =
      getOrDefineAddressingRegister(StoreI, MRI);
  if (!AddrModeInfo)
    return false;

  LSO = getCombinedOpcodeSRS(StoreI, *SrsOp, AddrModeInfo->ImmediateOffset,
                             IsSigned);

  assert(LSO && "Unexpected VST.SRS combine failure");

  carryCtrlRegs(*SrsOp, StoreI, TII.get(LSO->ISelOpcode), MRI);

  auto NewInstr = MIB.buildInstr(LSO->ISelOpcode);

  for (auto Def : StoreI.defs())
    NewInstr.addDef(Def.getReg());

  NewInstr.addUse(SrcReg);
  NewInstr.addUse(ShftReg);

  addAddressingMode(NewInstr, *AddrModeInfo, LSO->FitsImmediateRange, false,
                    MRI);

  NewInstr.cloneMemRefs(StoreI);

  // Set SRS mode control register if needed
  std::optional<unsigned> SRSMode =
      getSRSModeForIntrinsic(cast<GIntrinsic>(SrsOp)->getIntrinsicID());
  if (SRSMode)
    setRestoreCtrlRegister(MIB, *NewInstr, MRI, TRI.getSRSModeCtrlReg(),
                           *SRSMode);

  if (!ConstantSign)
    setRestoreCtrlRegister(MIB, *NewInstr, MRI, TRI.getSRSSignCtrlReg(),
                           SignReg);

  makeDeadMI(*SrsOp, MRI);
  StoreI.eraseFromParent();
  return constrainSelectedInstRegOperands(*NewInstr.getInstr(), TII, TRI, RBI);
}

// FIFO Store selection helpers - shared implementation for AIE2P and AIE4
bool AIEBaseInstructionSelector::selectVST_FIFO_Push(MachineInstr &I,
                                                     MachineRegisterInfo &MRI) {
  const unsigned Opcode = TII.getOpCode(I);
  const Register PtrOut = I.getOperand(0).getReg();
  const Register FifoOut = I.getOperand(1).getReg();
  const Register AvailOut = I.getOperand(2).getReg();
  const Register PtrIn = I.getOperand(4).getReg();
  const Register VecIn = I.getOperand(5).getReg();
  const Register FifoIn = I.getOperand(6).getReg();
  const Register AvailIn = I.getOperand(7).getReg();

  auto MI = MIB.buildInstr(Opcode, {FifoOut, PtrOut, AvailOut},
                           {FifoIn, VecIn, PtrIn, AvailIn});
  MI.cloneMemRefs(I);
  I.eraseFromParent();
  return constrainSelectedInstRegOperands(*MI, TII, TRI, RBI);
}

bool AIEBaseInstructionSelector::selectVST_FIFO_Flush(
    MachineInstr &I, MachineRegisterInfo &MRI) {
  const unsigned Opcode = TII.getOpCode(I);
  const Register PtrOut = I.getOperand(0).getReg();
  const Register FifoOut = I.getOperand(1).getReg();
  const Register AvailOut = I.getOperand(2).getReg();
  const Register PtrIn = I.getOperand(4).getReg();
  const Register FifoIn = I.getOperand(5).getReg();
  const Register AvailIn = I.getOperand(6).getReg();

  auto MI = MIB.buildInstr(Opcode, {FifoOut, PtrOut, AvailOut},
                           {FifoIn, PtrIn, AvailIn});
  MI.cloneMemRefs(I);
  I.eraseFromParent();
  return constrainSelectedInstRegOperands(*MI, TII, TRI, RBI);
}

bool AIEBaseInstructionSelector::selectVST_FIFO_Flush1D(
    MachineInstr &I, MachineRegisterInfo &MRI) {
  const unsigned Opcode = TII.getOpCode(I);
  const Register PtrOut = I.getOperand(0).getReg();
  const Register FifoOut = I.getOperand(1).getReg();
  const Register AvailOut = I.getOperand(2).getReg();
  const Register PtrIn = I.getOperand(4).getReg();
  const Register FifoIn = I.getOperand(5).getReg();
  const Register AvailIn = I.getOperand(6).getReg();
  const Register OffsetReg = I.getOperand(7).getReg();

  auto MI = MIB.buildInstr(Opcode, {FifoOut, PtrOut, AvailOut},
                           {FifoIn, PtrIn, AvailIn, OffsetReg});
  MI.cloneMemRefs(I);
  I.eraseFromParent();
  return constrainSelectedInstRegOperands(*MI, TII, TRI, RBI);
}

bool AIEBaseInstructionSelector::selectVST_FIFO_Flush2D(
    MachineInstr &I, MachineRegisterInfo &MRI) {
  const unsigned Opcode = TII.getOpCode(I);
  const Register PtrOut = I.getOperand(0).getReg();
  const Register FifoOut = I.getOperand(1).getReg();
  const Register AvailOut = I.getOperand(2).getReg();
  const Register CountOut1Reg = I.getOperand(3).getReg();
  const Register PtrIn = I.getOperand(5).getReg();
  const Register FifoIn = I.getOperand(6).getReg();
  const Register AvailIn = I.getOperand(7).getReg();
  const Register OffsetReg = I.getOperand(8).getReg();
  const Register SizeReg = I.getOperand(9).getReg();
  const Register CountIn1Reg = I.getOperand(10).getReg();
  const Register IncrReg = I.getOperand(11).getReg();

  const Register DReg =
      createDRegSequence(OffsetReg, IncrReg, SizeReg, CountIn1Reg, MRI);

  auto MI = MIB.buildInstr(Opcode, {FifoOut, PtrOut, AvailOut, CountOut1Reg},
                           {FifoIn, PtrIn, AvailIn, DReg});
  MI.cloneMemRefs(I);
  I.eraseFromParent();
  return constrainSelectedInstRegOperands(*MI, TII, TRI, RBI);
}

bool AIEBaseInstructionSelector::selectVST_FIFO_Flush3D(
    MachineInstr &I, MachineRegisterInfo &MRI) {
  const unsigned Opcode = TII.getOpCode(I);
  const Register PtrOut = I.getOperand(0).getReg();
  const Register FifoOut = I.getOperand(1).getReg();
  const Register AvailOut = I.getOperand(2).getReg();
  const Register CountOut1Reg = I.getOperand(3).getReg();
  const Register CountOut2Reg = I.getOperand(4).getReg();
  const Register PtrIn = I.getOperand(6).getReg();
  const Register FifoIn = I.getOperand(7).getReg();
  const Register AvailIn = I.getOperand(8).getReg();
  const Register OffsetReg = I.getOperand(9).getReg();
  const Register Size1Reg = I.getOperand(10).getReg();
  const Register CountIn1Reg = I.getOperand(11).getReg();
  const Register Incr1Reg = I.getOperand(12).getReg();
  const Register Size2Reg = I.getOperand(13).getReg();
  const Register CountIn2Reg = I.getOperand(14).getReg();
  const Register Incr2Reg = I.getOperand(15).getReg();

  const Register DSReg =
      createDSRegSequence(OffsetReg, Incr1Reg, Incr2Reg, Size1Reg, CountIn1Reg,
                          Size2Reg, CountIn2Reg, MRI);

  auto MI = MIB.buildInstr(
      Opcode, {FifoOut, PtrOut, AvailOut, CountOut1Reg, CountOut2Reg},
      {FifoIn, PtrIn, AvailIn, DSReg});
  MI.cloneMemRefs(I);
  I.eraseFromParent();
  return constrainSelectedInstRegOperands(*MI, TII, TRI, RBI);
}

bool AIEBaseInstructionSelector::prepareLockPtrIntrinsic(
    MachineInstr &I, MachineMemOperand *&SavedMMO) {
  if (I.memoperands_empty())
    return false;

  const MachineMemOperand &OrigMMO = *I.memoperands()[0];
  SavedMMO = MF->getMachineMemOperand(&OrigMMO, OrigMMO.getOffset(),
                                      OrigMMO.getSize());

  unsigned IdOnlyIntrinsic =
      TII.getIdOnlyLockIntrinsic(cast<GIntrinsic>(I).getIntrinsicID());
  if (IdOnlyIntrinsic == Intrinsic::not_intrinsic)
    return false;

  const unsigned IntrOpIdx = I.getNumExplicitDefs();
  I.removeOperand(IntrOpIdx + 1);
  I.getOperand(IntrOpIdx).setIntrinsicID(IdOnlyIntrinsic);
  I.dropMemRefs(*MF);
  return true;
}

bool AIEBaseInstructionSelector::attachLockPtrMemOperand(
    MachineBasicBlock &MBB, MachineMemOperand *SavedMMO) {
  for (MachineInstr &MI : MBB) {
    if (TII.isLock(MI.getOpcode()) && MI.memoperands_empty()) {
      MI.addMemOperand(*MF, SavedMMO);
      return true;
    }
  }
  llvm_unreachable(
      "lock ptr intrinsic selected but no lock MI with empty memoperands");
}

// Ptr-coupled locks cannot be handled by a single TableGen Pat<> on *_ptr:
// - eP:$ptr in the input but not on ACQ/REL is rejected ("dead named input").
// - PatInaccessibleMem skips the mayLoad mismatch but not the dead-operand
// check.
// - ACQ/REL have mayLoad=false, so GISel patterns cannot merge the annotative
// MMO.
// Save the MMO, rewrite to the id-only intrinsic for existing Pat<> rules,
// select, then attach the saved MMO to the lock MI in C++.
bool AIEBaseInstructionSelector::selectLockPtrIntrinsic(MachineInstr &I) {
  MachineMemOperand *SavedMMO = nullptr;
  MachineBasicBlock *MBB = I.getParent();
  if (!prepareLockPtrIntrinsic(I, SavedMMO))
    return false;
  assert(SavedMMO && "expected memoperand saved from lock ptr intrinsic");
  if (!selectImpl(I, *CoverageInfo))
    return false;
  return attachLockPtrMemOperand(*MBB, SavedMMO);
}
