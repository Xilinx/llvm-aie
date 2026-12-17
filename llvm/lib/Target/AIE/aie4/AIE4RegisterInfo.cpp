//===---- AIE4RegisterInfo.cpp - AIE4 Register Information-*---- C++-*-===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2025-2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//
//
// This file contains the AIE4 implementation of the TargetRegisterInfo
// class.
//
//===----------------------------------------------------------------------===//

#include "AIE4RegisterInfo.h"
#include "AIE4RegisterBankInfo.h"
#include "AIE4Subtarget.h"
#include "MCTargetDesc/aie4/AIE4MCTargetDesc.h"
#include "Utils/AIELoopUtils.h"
#include "aie4/AIE4FrameLowering.h"
#include "llvm/CodeGen/LiveIntervals.h"
#include "llvm/CodeGen/MachineFrameInfo.h"
#include "llvm/CodeGen/MachineFunction.h"
#include "llvm/CodeGen/MachineInstrBuilder.h"
#include "llvm/CodeGen/RegisterScavenging.h"
#include "llvm/CodeGen/TargetFrameLowering.h"
#include "llvm/CodeGen/TargetRegisterInfo.h"
#include "llvm/IR/CallingConv.h"
#include "llvm/Support/ErrorHandling.h"

#define GET_REGINFO_TARGET_DESC
#include "AIE4GenRegisterInfo.inc"

using namespace llvm;

#define DEBUG_TYPE "aie-reg-info"

extern cl::opt<bool> SimplifyCRSRRegs;

AIE4RegisterInfo::AIE4RegisterInfo(unsigned HwMode)
    : AIE4GenRegisterInfo(AIE4::sp, /*DwarfFlavour*/ 0, /*EHFlavor*/ 0,
                          /*PC*/ 0, HwMode) {}
const MCPhysReg *
AIE4RegisterInfo::getCalleeSavedRegs(const MachineFunction *MF) const {
  return CSR_AIE4_SaveList;
}

extern llvm::cl::opt<unsigned> ReservedGPRs;

// TODO: Add other remaining reserved registers.
BitVector AIE4RegisterInfo::getReservedRegs(const MachineFunction &MF) const {
  const TargetFrameLowering *TFI = getFrameLowering(MF);
  BitVector Reserved(getNumRegs());

  // Use markSuperRegs to ensure any register aliases are also reserved

  // SP is only accessible by special instructions.  Without this the
  // instruction verifier complains because SP is always implicitly defined
  // and never killed by the instruction allocator.
  markSuperRegs(Reserved, AIE4::sp);

  // Won't ever appear, but reserved.
  markSuperRegs(Reserved, AIE4::pc);

  if (TFI->hasFP(MF))
    markSuperRegs(Reserved, AIE4::p7);

  // LR is also always implicitly defined.
  markSuperRegs(Reserved, AIE4::lr);

  // Mark the hardware loop related register as reserved,
  // otherwise they are considered dead
  markSuperRegs(Reserved, AIE4::lc);
  markSuperRegs(Reserved, AIE4::ls);
  markSuperRegs(Reserved, AIE4::le);
  // CORE_ID is reserved.
  markSuperRegs(Reserved, AIE4::CORE_ID);

  // NB: lfe is intentionally not reserved here. It backs the mFifoExtra
  // register class and must stay allocatable (see AIE4RegisterInfo.td).

  // Seed for stochastic rounding
  markSuperRegs(Reserved, AIE4::lfsr_tile);

  // Matrix Registers
  markSuperRegs(Reserved, AIE4::f_za);
  markSuperRegs(Reserved, AIE4::f_zb);
  markSuperRegs(Reserved, AIE4::mxf_za);
  markSuperRegs(Reserved, AIE4::mxf_zb);
  markSuperRegs(Reserved, AIE4::mxi_za);
  markSuperRegs(Reserved, AIE4::mxi_zb);
  markSuperRegs(Reserved, AIE4::zega);
  markSuperRegs(Reserved, AIE4::q_za);
  markSuperRegs(Reserved, AIE4::q_zb);
  markSuperRegs(Reserved, AIE4::qf_za);
  markSuperRegs(Reserved, AIE4::qf_zb);
  markSuperRegs(Reserved, AIE4::na);
  markSuperRegs(Reserved, AIE4::nb);
  markSuperRegs(Reserved, AIE4::za);
  markSuperRegs(Reserved, AIE4::zb);
  markSuperRegs(Reserved, AIE4::zea);
  markSuperRegs(Reserved, AIE4::zeb);
  markSuperRegs(Reserved, AIE4::zga);
  markSuperRegs(Reserved, AIE4::zgb);
  markSuperRegs(Reserved, AIE4::zsa);
  markSuperRegs(Reserved, AIE4::zsb);
  markSuperRegs(Reserved, AIE4::zta);
  markSuperRegs(Reserved, AIE4::ztb);

  // Sparsity Registers
  markSuperRegs(Reserved, AIE4::zqa);
  markSuperRegs(Reserved, AIE4::zqb);

  // Reserve pe2_ads register which is used implicitly by part-word store
  // instructions to hold the store address between the read and
  // the post-modify writeback.
  markSuperRegs(Reserved, AIE4::pe2_ads);

  // Reserve control and status registers
  for (auto &Reg : AIE4::mCRxRegClass) {
    markSuperRegs(Reserved, Reg);
  }
  for (auto &Reg : AIE4::mSRmRegClass) {
    // srFifo*_wd are allocated as the sub_srwd lane of the FIFO load-state
    // composite (plfr0/plfr1).
    if (Reg == AIE4::srFifoa_wd || Reg == AIE4::srFifob_wd)
      continue;
    markSuperRegs(Reserved, Reg);
  }

  // If requested, reserve GPRs to artificially increase the register pressure.
  // We reserve them "from the end" because the first GPRs are typically used
  // by the calling convention.
  unsigned CurrentReservedGPRs = 0;
  for (auto &Reg : reverse(AIE4::eRRegClass)) {
    if (CurrentReservedGPRs == ReservedGPRs)
      break;
    ++CurrentReservedGPRs;
    markSuperRegs(Reserved, Reg);
  }

  assert(checkAllSuperRegsMarked(Reserved));
  return Reserved;
}

bool AIE4RegisterInfo::isSimplifiableReservedReg(MCRegister PhysReg) const {
  // The instructions that set a sticky flag OR into it: they do not overwrite
  // the value of an earlier write.
  return SimplifyCRSRRegs && !isReservedStickyReg(PhysReg) &&
         (AIE4::mCRxRegClass.contains(PhysReg) ||
          AIE4::mSRmRegClass.contains(PhysReg));
}

bool AIE4RegisterInfo::hasPhysRegProperty(MCRegister PhysReg,
                                          PhysRegProperty Prop) const {
  if (Prop == PhysRegProperty::ReadByCallee)
    return AIE4::mCRxRegClass.contains(PhysReg);
  return AIEBaseRegisterInfo::hasPhysRegProperty(PhysReg, Prop);
}

const uint32_t *AIE4RegisterInfo::getNoPreservedMask() const {
  return CSR_NoRegs_RegMask;
}

// Fully expand a spill/reload pseudo (\p MI) into native instructions
static void expandSpillWithOffset(MachineBasicBlock &MBB,
                                  MachineBasicBlock::iterator InsertPt,
                                  const DebugLoc &DL, const AIE4InstrInfo *TII,
                                  const TargetRegisterInfo &TRI,
                                  MachineInstr &MI, unsigned OffsetOperandNum,
                                  int64_t Offset, bool Encodable,
                                  Align SubRegOffsetAlign, Register SPRegPhys) {
  if (Encodable) {
    MI.getOperand(OffsetOperandNum).ChangeToImmediate(Offset);
    TII->expandSpillPseudo(MI, TRI, SubRegOffsetAlign);
  } else {
    MachineFunction &MF = *MBB.getParent();
    Register SPReg =
        MF.getRegInfo().createVirtualRegister(&AIE4::eP_as_32BitRegClass);
    BuildMI(MBB, InsertPt, DL, TII->get(TII->getMvSclOpcode()), SPReg)
        .addReg(SPRegPhys);
    TII->expandSpillPseudo(MI, TRI, SubRegOffsetAlign, SPReg, Offset);
  }
}

bool AIE4RegisterInfo::eliminateFrameIndex(MachineBasicBlock::iterator II,
                                           int SPAdj, unsigned FIOperandNum,
                                           RegScavenger *RS) const {
  assert(SPAdj == 0 && "Unexpected non-zero SPAdj value");
  MachineInstr &MI = *II;
  MachineFunction &MF = *MI.getMF();
  const AIE4InstrInfo *TII = MF.getSubtarget<AIE4Subtarget>().getInstrInfo();
  const AIE4FrameLowering *TFI = getFrameLowering(MF);
  DebugLoc DL = MI.getDebugLoc();

  MachineBasicBlock &MBB = *MI.getParent();
  MachineRegisterInfo &MRI = MBB.getParent()->getRegInfo();
  const TargetRegisterInfo &TRI = *MRI.getTargetRegisterInfo();
  // Assume that we have a frame index operand, followed by an immediate offset.
  int FrameIndex = MI.getOperand(FIOperandNum).getIndex();

  Register FrameReg;

  // Select the base pointer (BP) and calculate the actual offset from BP
  // to the beginning of the object at index FI.
  int Offset = TFI->getFrameIndexReference(MF, FrameIndex, FrameReg).getFixed();

  int ObjSize = MF.getFrameInfo().getObjectSize(FrameIndex);
  int ObjectOffset = MF.getFrameInfo().getObjectOffset(FrameIndex);
  int StackSize = MF.getFrameInfo().getStackSize();
  int OffsetAdjustment = MF.getFrameInfo().getOffsetAdjustment();
  int LocalFrameSize = MF.getFrameInfo().getLocalFrameSize();

  LLVM_DEBUG(dbgs() << "eliminateFrameIndex in Function : " << MF.getName()
                    << "\n");
  LLVM_DEBUG(dbgs() << "FrameInfo:\n");
  LLVM_DEBUG(MF.getFrameInfo().print(MF, dbgs()));

  LLVM_DEBUG(dbgs() << "Parent Instruction : " << MI << "\n");
  LLVM_DEBUG(dbgs() << "FrameIndex         : " << FrameIndex << "\n");
  LLVM_DEBUG(dbgs() << "ObjSize            : " << ObjSize << "\n");
  LLVM_DEBUG(dbgs() << "FrameOffset        : " << Offset << "\n");
  LLVM_DEBUG(dbgs() << "ObjectOffset       : " << ObjectOffset << "\n");
  LLVM_DEBUG(dbgs() << "OffsetAdj          : " << OffsetAdjustment << "\n");
  LLVM_DEBUG(dbgs() << "StackSize          : " << StackSize << "\n");
  LLVM_DEBUG(dbgs() << "LocalFrameSize     : " << LocalFrameSize << "\n");

  unsigned Opc = MI.getOpcode();
  switch (Opc) {
  case AIE4::VLDA_128_dmv_lda_w_spill:
  case AIE4::VST_128_spill:
    MI.getOperand(FIOperandNum).ChangeToImmediate(Offset);
    return false;
  case AIE4::LDA_R_SPILL:
  case AIE4::ST_R_SPILL:
  case AIE4::LDA_D_SPILL:
  case AIE4::ST_D_SPILL:
  case AIE4::LDA_DS_SPILL:
  case AIE4::ST_DS_SPILL: {

    // When a pseudo instruction expands to multiple instructions, this case
    // looks for the smallest encodable offset that can be used.
    // The stack grows upward so if Offset is in range, the offsets of its
    // sub-register spills should also be fine.
    expandSpillWithOffset(MBB, II, DL, TII, TRI, MI, FIOperandNum, Offset,
                          isEncodableAsNegativeInt<9, 4>(Offset),
                          /*SubRegOffsetAlign=*/Align(4),
                          getStackPointerRegister());
    return true;
  }
  case AIE4::ST_L_SPILL:
  case AIE4::LDA_L_SPILL: {
    expandSpillWithOffset(MBB, II, DL, TII, TRI, MI, FIOperandNum, Offset,
                          isEncodableAsNegativeInt<9, 8>(Offset),
                          /*SubRegOffsetAlign=*/Align(8),
                          getStackPointerRegister());
    return true;
  }
  case AIE4::VLDA_W_SPILL:
  case AIE4::VST_W_SPILL: {
    // Native W spill instruction encodes offset as c15n_step32 (9-bit, step 32,
    // range 0 to -16384). Fall back to indexed [Preg, DJreg] addressing for
    // offsets outside this range.
    if (isEncodableAsNegativeInt<9, 32>(Offset)) {
      MI.getOperand(FIOperandNum).ChangeToImmediate(Offset);
      TII->expandSpillPseudo(MI, TRI, /*SubRegOffsetAlign=*/Align(4));
    } else {
      Register SPReg =
          MF.getRegInfo().createVirtualRegister(&AIE4::eP_as_32BitRegClass);
      BuildMI(MBB, II, DL, TII->get(TII->getMvSclOpcode()), SPReg)
          .addReg(getStackPointerRegister());
      TII->expandSpillPseudo(MI, TRI, /*SubRegOffsetAlign=*/Align(4), SPReg,
                             Offset);
    }
    return true;
  }
  case AIE4::VLDA_X_SPILL:
  case AIE4::VST_X_SPILL: {
    // Native X spill instruction encodes offset as c16n_step64 (9-bit, step 64,
    // range 0 to -32768). Fall back to indexed [Preg, DJreg] addressing for
    // offsets outside this range.
    if (isEncodableAsNegativeInt<9, 64>(Offset)) {
      MI.getOperand(FIOperandNum).ChangeToImmediate(Offset);
      TII->expandSpillPseudo(MI, TRI, /*SubRegOffsetAlign=*/Align(4));
    } else {
      Register SPReg =
          MF.getRegInfo().createVirtualRegister(&AIE4::eP_as_32BitRegClass);
      BuildMI(MBB, II, DL, TII->get(TII->getMvSclOpcode()), SPReg)
          .addReg(getStackPointerRegister());
      TII->expandSpillPseudo(MI, TRI, /*SubRegOffsetAlign=*/Align(4), SPReg,
                             Offset);
    }
    return true;
  }
  case AIE4::VST_DM_SPILL:
  case AIE4::VST_CM_SPILL:
  case AIE4::VST_Y_SPILL:
  case AIE4::VLDA_DM_SPILL:
  case AIE4::VLDA_CM_SPILL:
  case AIE4::VLDA_Y_SPILL: {
    // Native Y/CM spill instructions encode offset as c17n_step128 (9-bit,
    // step 128, range 0 to -65536). DM spills expand to two CM spills at
    // Offset and Offset+128; if Offset is encodable, Offset+128 is too.
    // Fall back to indexed [Preg, DJreg] addressing for large offsets.
    if (isEncodableAsNegativeInt<9, 128>(Offset)) {
      MI.getOperand(FIOperandNum).ChangeToImmediate(Offset);
      TII->expandSpillPseudo(MI, TRI, /*SubRegOffsetAlign=*/Align(4));
    } else {
      Register SPReg =
          MF.getRegInfo().createVirtualRegister(&AIE4::eP_as_32BitRegClass);
      BuildMI(MBB, II, DL, TII->get(TII->getMvSclOpcode()), SPReg)
          .addReg(getStackPointerRegister());
      TII->expandSpillPseudo(MI, TRI, /*SubRegOffsetAlign=*/Align(4), SPReg,
                             Offset);
    }
    return true;
  }
  case AIE4::VLDA_1024_COMPOSED_REG_SPILL:
  case AIE4::VST_1024_COMPOSED_REG_SPILL:
    // Expansion is deferred to expandPostRAPseudo, which dispatches to the
    // correct native instruction based on the actual physical register.
    MI.getOperand(FIOperandNum).ChangeToImmediate(Offset);
    return false;
  case AIE4::VLDA_ACC65536_SPILL:
  case AIE4::VST_ACC65536_SPILL:
  case AIE4::VLDA_ACC32768_SPILL:
  case AIE4::VST_ACC32768_SPILL: {
    MI.getOperand(FIOperandNum).ChangeToImmediate(Offset);
    TII->expandAccMatrixSpillPseudo(MI, TRI);
    return true;
  }
  case AIE4::VLDA_MXI_Y_SPILL:
  case AIE4::VST_MXI_Y_SPILL:
  case AIE4::VLDA_MXI_X_SPILL:
  case AIE4::VST_MXI_X_SPILL:
  case AIE4::VLDA_MXI_W_SPILL:
  case AIE4::VST_MXI_W_SPILL: {
    // The native mx spill instruction encodes its offset as c16n_step64 (9-bit,
    // step 64, range 0 to -32768) and has no indexed [Preg, DJreg] form, so
    // there is no fallback for offsets outside that range. Sub-register spills
    // are emitted at increasing offsets, which are closer to zero and hence
    // also encodable.
    if (!isEncodableAsNegativeInt<9, 64>(Offset))
      report_fatal_error("MXI spill slot offset is out of range and AIE4 has "
                         "no indexed mx spill instruction");
    MI.getOperand(FIOperandNum).ChangeToImmediate(Offset);
    TII->expandSpillPseudo(MI, TRI, /*SubRegOffsetAlign=*/Align(64));
    return true;
  }
  case AIE4::VST_PLFR_SPILL:
  case AIE4::VLDA_PLFR_SPILL: {
    // The ePSRFLdF composite is laid out in the spill slot as:
    //   [sub_fifo lo (1024b)] [sub_fifo hi (1024b)] [sub_avail] [sub_ptr]
    //   [sub_srwd]
    // The FIFO data is spilled/reloaded as two 1024-bit halves through the Y
    // path and the two scalar halves through the scalar (R) path. Bouncing the
    // FIFO through the 2048-bit DM path instead would need a matrix slot, and
    // no slot is ever free while both accumulator arrays are live. Each
    // sub-spill is emitted with its own stack offset and then fully expanded
    // into native instructions, just like a standalone spill pseudo.
    // sub_srwd (srFifo*_wd) can only be moved to and from a GPR. The store
    // bounces it through its $wd_tmp def; the reload bounces it through the
    // composite's own sub_avail before sub_avail itself is reloaded.
    //
    // Operand layouts:
    //   VST_PLFR_SPILL  $wd_tmp(def), $lo(use), $hi(use), $avail(use),
    //                   $ptr(use), <FI>, implicit $plfr(use)
    //   VLDA_PLFR_SPILL $lo(def), $hi(def), $plfr(full def), <FI>
    // For the store the FIFO halves have already been bounced into the Y
    // operands. For the reload the scalar halves are sub-registers of the
    // composite $plfr def, and the FIFO halves are loaded into the Y scratches
    // and then bounced into $plfr's sub_fifo halves with copies.
    const bool IsStore = (Opc == AIE4::VST_PLFR_SPILL);
    const unsigned HalfSize = TRI.getSpillSize(AIE4::VEC1024RegClass);
    const unsigned ScalarSize = TRI.getSpillSize(AIE4::eRRegClass);
    const Register SPPhys = getStackPointerRegister();
    const MachineMemOperand *OrigMMO =
        MI.memoperands_empty() ? nullptr : *MI.memoperands_begin();

    const unsigned FirstOp = IsStore ? 1 : 0;
    const Register LoBounce = MI.getOperand(FirstOp).getReg();
    const Register HiBounce = MI.getOperand(FirstOp + 1).getReg();
    Register Plfr, FifoLoPhys, FifoHiPhys, AvailReg, PtrReg;
    if (IsStore) {
      AvailReg = MI.getOperand(3).getReg();
      PtrReg = MI.getOperand(4).getReg();
      Plfr = getMatchingSuperReg(AvailReg, AIE4::sub_avail,
                                 &AIE4::ePSRFLdFRegClass);
    } else {
      Plfr = MI.getOperand(2).getReg();
      FifoLoPhys = TRI.getSubReg(Plfr, AIE4::sub_lo_fifo);
      FifoHiPhys = TRI.getSubReg(Plfr, AIE4::sub_hi_fifo);
      AvailReg = TRI.getSubReg(Plfr, AIE4::sub_avail);
      PtrReg = TRI.getSubReg(Plfr, AIE4::sub_ptr);
    }
    assert(Plfr && "Expected the spilled ePSRFLdF composite");
    const Register SrwdReg = TRI.getSubReg(Plfr, AIE4::sub_srwd);

    auto SubMMO = [&](int ByteOff, int Size) -> MachineMemOperand * {
      return OrigMMO ? MF.getMachineMemOperand(OrigMMO, ByteOff, Size)
                     : nullptr;
    };

    // Build one sub-spill pseudo for a given physical register at byte offset
    // ByteOff within the slot. Expansion to native instructions is deferred
    // until the original PLFR pseudo has been erased, so that the liveness
    // analysis used by expandSpillPseudo (to drop dead reloads) does not see
    // the original pseudo's defs sitting between a reload and its uses.
    struct PendingSub {
      MachineInstr *MI;
      int64_t Offset;
      bool Encodable;
    };
    SmallVector<PendingSub, 5> PendingSubs;
    auto BuildSub = [&](unsigned Opcode, Register Reg, int ByteOff, int Size,
                        bool Encodable) {
      const int64_t SubOff = Offset + ByteOff;
      MachineInstrBuilder MIB = BuildMI(MBB, II, DL, TII->get(Opcode));
      if (IsStore)
        MIB.addReg(Reg);
      else
        MIB.addReg(Reg, RegState::Define);
      MIB.addImm(SubOff);
      if (MachineMemOperand *MMO = SubMMO(ByteOff, Size))
        MIB.addMemOperand(MMO);
      PendingSubs.push_back({MIB.getInstr(), SubOff, Encodable});
    };

    const unsigned FifoOpc = IsStore ? AIE4::VST_Y_SPILL : AIE4::VLDA_Y_SPILL;
    const unsigned ScalarOpc = IsStore ? AIE4::ST_R_SPILL : AIE4::LDA_R_SPILL;
    const unsigned FifoSize = 2 * HalfSize;
    const unsigned SrwdOff = FifoSize + 2 * ScalarSize;
    const bool SrwdEncodable = isEncodableAsNegativeInt<9, 4>(Offset + SrwdOff);

    BuildSub(FifoOpc, LoBounce, /*ByteOff=*/0, HalfSize,
             isEncodableAsNegativeInt<9, 128>(Offset));
    BuildSub(FifoOpc, HiBounce, /*ByteOff=*/HalfSize, HalfSize,
             isEncodableAsNegativeInt<9, 128>(Offset + HalfSize));
    if (!IsStore) {
      // Reload sub_srwd first, through sub_avail which is reloaded next.
      BuildSub(ScalarOpc, AvailReg, SrwdOff, ScalarSize, SrwdEncodable);
      BuildMI(MBB, II, DL, TII->get(AIE4::MOV_alu_mv_mv_mv_sc_r), SrwdReg)
          .addReg(AvailReg, RegState::Kill);
    } else {
      // Store sub_srwd before the stores of sub_avail and sub_ptr may kill
      // them: the lane may be undefined, and the implicit use of the
      // composite only keeps the read legal while part of it is live.
      const Register WdTmp = MI.getOperand(0).getReg();
      BuildMI(MBB, II, DL, TII->get(AIE4::MOV_alu_mv_mv_mv_r_sc), WdTmp)
          .addReg(SrwdReg)
          .addReg(Plfr, RegState::Implicit);
      BuildSub(ScalarOpc, WdTmp, SrwdOff, ScalarSize, SrwdEncodable);
    }
    BuildSub(ScalarOpc, AvailReg, /*ByteOff=*/FifoSize, ScalarSize,
             isEncodableAsNegativeInt<9, 4>(Offset + FifoSize));
    BuildSub(ScalarOpc, PtrReg, /*ByteOff=*/FifoSize + ScalarSize, ScalarSize,
             isEncodableAsNegativeInt<9, 4>(Offset + FifoSize + ScalarSize));

    // For the reload, bounce the loaded FIFO data from the Y scratches into the
    // composite's sub_fifo physical registers.
    if (!IsStore) {
      BuildMI(MBB, II, DL, TII->get(AIE4::COPY), FifoLoPhys)
          .addReg(LoBounce, getKillRegState(true));
      BuildMI(MBB, II, DL, TII->get(AIE4::COPY), FifoHiPhys)
          .addReg(HiBounce, getKillRegState(true));
    }

    // Erase the original pseudo before expanding so liveness is accurate, then
    // lower each sub-spill into native instructions. Each sub-spill pseudo
    // carries its resolved offset as an immediate in operand 1.
    MI.eraseFromParent();
    for (const PendingSub &Sub : PendingSubs)
      expandSpillWithOffset(MBB, Sub.MI, DL, TII, TRI, *Sub.MI,
                            /*OffsetOperandNum=*/1, Sub.Offset, Sub.Encodable,
                            /*SubRegOffsetAlign=*/Align(4), SPPhys);
    return true;
  }
  case AIE4::PseudoFI: {
    // DstReg = FI;
    // Replace with DstReg = FrameReg, DstReg += Offset;

    Register DstReg = II->getOperand(0).getReg();
    BuildMI(MBB, II, DL, TII->get(AIE4::MOV_alu_mv_mv_mv_scl), DstReg)
        .addReg(FrameReg);
    // Offset can only be a multiple of 64 for PADD imm.
    // Check for 10 bits (in which 6 LSBs are always zeros)
    // for PADD pseudo to expand to PADD A or B.
    if ((Offset % 64 == 0) && isInt<4 + 6>(Offset)) {
      BuildMI(MBB, II, DL, TII->get(AIE4::PADD_imm_pseudo), DstReg)
          .addReg(DstReg)
          .addImm(Offset);
    } else {
      Register ScratchReg =
          MF.getRegInfo().createVirtualRegister(&AIE4::eM_as_32BitRegClass);
      if (isIntN(11, Offset)) {
        BuildMI(MBB, II, DL, TII->get(AIE4::MOV_PD_imm11_pseudo), ScratchReg)
            .addImm(Offset);
      } else {
        BuildMI(MBB, II, DL, TII->get(AIE4::MOVXM_lng_cg), ScratchReg)
            .addImm(Offset);
      }
      BuildMI(MBB, II, DL, TII->get(AIE4::PADD_mod_pseudo), DstReg)
          .addReg(DstReg)
          .addReg(ScratchReg);
    }
    II->eraseFromParent();
    return true;
  }

  default:
    break;
  }
  return false;
}

Register AIE4RegisterInfo::getFrameRegister(const MachineFunction &MF) const {
  const AIE4FrameLowering *TFI = getFrameLowering(MF);
  // There is no explicit frame pointer register.
  // Note that this needs to remain consistent with code in AIEFrameLowering.
  return TFI->hasFP(MF) ? AIE4::p7 : AIE4::sp;
}

Register AIE4RegisterInfo::getStackPointerRegister() const { return AIE4::sp; }

const TargetRegisterClass &
AIE4RegisterInfo::getMinClassForRegBank(const RegisterBank &RB, LLT Ty) const {
  switch (RB.getID()) {
  case AIE4::GPRRegBankID:
    return Ty.getSizeInBits() <= 32 ? AIE4::eRRegClass : AIE4::eLRegClass;
  case AIE4::PTRRegBankID:
    return AIE4::ePRegClass;
  case AIE4::MODRegBankID:
    return AIE4::mDmRegClass;
  case AIE4::IDXRegBankID:
    return AIE4::eIRegClass;
  case AIE4::VRegBankID: {
    switch (Ty.getSizeInBits()) {
    case 128:
      return AIE4::VEC128RegClass;
    case 256:
      return AIE4::VEC256RegClass;
    case 512:
      return AIE4::VEC512RegClass;
    case 1024:
      return AIE4::VEC1024RegClass;
    case 264:
      return AIE4::mMXF_WsmRegClass;
    case 288:
      return AIE4::mMXI_WsaRegClass;
    case 528:
      return AIE4::mMXF_XsmRegClass;
    case 576:
      return AIE4::mMXI_XsmRegClass;
    case 1056:
      return AIE4::mMXF_YsmRegClass;
    case 1152:
      return AIE4::mMXI_YsmRegClass;
    default:
      llvm_unreachable("Unsupported register size.");
    }
  }
  case AIE4::AccRegBankID: {
    switch (Ty.getSizeInBits()) {
    case 512:
      return AIE4::ACC512RegClass;
    case 1024:
      return AIE4::ACC1024RegClass;
    case 2048:
      return AIE4::ACC2048RegClass;
    case 32768:
      return AIE4::ACC32768RegClass;
    case 65536:
      return AIE4::ACC65536RegClass;
    default:
      llvm_unreachable("Unsupported register size.");
    }
  }
  case AIE4::FifoRegBankID: {
    switch (Ty.getSizeInBits()) {
    case 1024:
      return AIE4::FIFO1024RegClass;
    case 2048:
      return AIE4::FIFO2048RegClass;
    default:
      llvm_unreachable("Unsupported register size.");
    }
  }
  }
  llvm_unreachable("Unexpected register bank.");
}

bool AIE4RegisterInfo::isTypeLegalForClass(const TargetRegisterClass &RC,
                                           LLT T) const {
  //  Note: With the current TableGen backend, isTypeLegalForClass will never
  //  return true when LLT is a LLT::pointer type. In most cases, that is fine,
  //  because the MachineVerifier will use getMinimalPhysRegClass() as a
  //  fallback mechanism to derive type information (e.g. the register size).
  //
  //  However, this function will be needed as long as there will be classes
  //  with both GPR and PTR types. When that happens, TableGen can create
  //  subclasses with the pointer registers contained in the mixed classes. The
  //  problem is that those classes will have the properties of the mixed class,
  //  i.e. they will represent 32-bit registers. This means that if a pointer
  //  register is part of a mixed PTR/GPR class, its size will be considered as
  //  32 bits. (Thus making the Machine verifier shout.) One way around the
  //  problem is to specifically mention that LLT::pointer types are legal on
  //  pointer classes. That way, the fallback mechanism using
  //  getMinimalPhysRegClass() isn't used.
  //
  //  TLDR: for pointer registers which are part of mixed PTR/GPR classes, there
  //  needs to be specific handling here of the legal register classes. The same
  //  is also applicable for modifiers in compound register classes.

  // PTR/MOD registers obviously support pointers
  if (T.isPointer() && T.getSizeInBits() == 20 &&
      (RC.getID() == AIE4::ePRegClassID || RC.getID() == AIE4::mDmRegClassID ||
       RC.getID() == AIE4::eSpecial20RegClassID))
    return true;

  // Scalars of 20 bits fit in PTRs
  if (T == LLT::scalar(20)) {
    // 20-bit scalars cannot be allowed on 32-bit reg classes, otherwise llvm
    // will consider that a PTR reg copied as a scalar is 32 bits.
    // FIXME: We should not mix PTRs and GPRs in reg classes.
    if ((RC.getID() == AIE4::ePRegClassID) ||
        (RC.getID() == AIE4::mDmRegClassID))
      return true;
    return false;
  }

  return TargetRegisterInfo::isTypeLegalForClass(RC, T);
}

const uint32_t *
AIE4RegisterInfo::getCallPreservedMask(const MachineFunction &MF,
                                       CallingConv::ID CC) const {
  switch (CC) {
  case CallingConv::AIE_PreserveAll_Vec:
    return CSR_AIE4_Vec_RegMask;
  default:
    return CSR_AIE4_RegMask;
  }
}

bool AIE4RegisterInfo::isFifoPhysReg(const Register Reg) const {
  if (Reg.isPhysical() && (AIE4::FIFO2048RegClass.contains(Reg) ||
                           AIE4::FIFO1024RegClass.contains(Reg)))
    return true;
  return false;
}

const TargetRegisterClass *AIE4RegisterInfo::getConstrainedRegClassForOperand(
    const MachineOperand &MO, const MachineRegisterInfo &MRI) const {
  // AIE has classes with mixed types, which aren't properly handled in llvm.
  // Here, we go back to safety by using the RegisterBank assignment to pick
  // a valid subclass.
  if (const RegisterBank *RB = MRI.getRegBankOrNull(MO.getReg())) {
    // Note that after selecting the target instruction, the class below will
    // typically be constrained further by constrainSelectedInstRegOperands(),
    // which eventually calls MachineRegisterInfo::constrainRegClass().
    // The latter will pick the largest class which covers both the currently
    // assigned RC, and the RC below.
    //
    // E.g.     G_STORE %1:ep(p0), %0:ptrregbank(p0)
    // becomes  G_STORE %1:ep_as_32bit(p0), %0:ptrregbank(p0)
    // because  ep_as_32bit is the largest common subclass of ep and mSclSt_aie.
    return &getMinClassForRegBank(*RB, MRI.getType(MO.getReg()));
  }

  return nullptr;
}

const TargetRegisterClass *
AIE4RegisterInfo::getGPRRegClass(const MachineFunction &MF) const {
  return &AIE4::eRRegClass;
}

unsigned AIE4RegisterInfo::getVectorRegBankID() const {
  return AIE4::VRegBankID;
}
unsigned AIE4RegisterInfo::getGPRRegBankID() const {
  return AIE4::GPRRegBankID;
}
unsigned AIE4RegisterInfo::getMODRegBankID() const {
  return AIE4::MODRegBankID;
}
unsigned AIE4RegisterInfo::getPTRRegBankID() const {
  return AIE4::PTRRegBankID;
}
unsigned AIE4RegisterInfo::getIDXRegBankID() const {
  return AIE4::IDXRegBankID;
}

void AIE4RegisterInfo::getTargetSubRegs(std::vector<unsigned> &Subregs,
                                        unsigned Size,
                                        const RegisterBank &RB) const {
  bool IsVec =
      (RB.getID() == AIE4::VRegBankID || RB.getID() == AIE4::AccRegBankID);
  if (!IsVec) {
    // TODO: support other subreg cases
    assert(Size == 32 && "Unsupported subreg type for scalar!");
    Subregs.push_back(AIE4::sub_l_even);
    Subregs.push_back(AIE4::sub_l_odd);
  } else {
    const bool IsVecRB = RB.getID() == AIE4::VRegBankID;
    switch (Size) {
    case 256:
      assert(IsVecRB && "expected vector register bank for 256 dest type!");
      Subregs.push_back(AIE4::sub_256_lo);
      Subregs.push_back(AIE4::sub_256_hi);
      break;
    case 512:
      Subregs.push_back(IsVecRB ? AIE4::sub_512_lo : AIE4::sub_512_acc_lo);
      Subregs.push_back(IsVecRB ? AIE4::sub_512_hi : AIE4::sub_512_acc_hi);
      break;
    case 1024:
      assert(!IsVecRB &&
             "expected accumulator register bank for 1024 dest type!");
      Subregs.push_back(AIE4::sub_1024_acc_lo);
      Subregs.push_back(AIE4::sub_1024_acc_hi);
      break;
    case 32768:
      assert(!IsVecRB &&
             "expected accumulator register bank for 32768 dest type!");
      Subregs.push_back(AIE4::sub_cml);
      Subregs.push_back(AIE4::sub_cmh);
      break;
    default:
      llvm_unreachable("Unsupported subreg type!");
    }
  }
}

unsigned
AIE4RegisterInfo::matchControlRegisterBitwidth(Register CtrlReg,
                                               unsigned SrcConstVal) const {
  // Modulo by width of control regs.  To constrain the max possible value in
  // the register according to register width.
  switch (CtrlReg) {
  case AIE4::crMCDEn:
  case AIE4::crSCDEn:
  case AIE4::crSRSMode:
  case AIE4::crUPSMode:
  case AIE4::crPackSize:
  case AIE4::vaddSign0:
  case AIE4::vaddSign1:
  case AIE4::unpackSign0:
  case AIE4::unpackSign1:
  case AIE4::packSign0:
  case AIE4::packSign1:
  case AIE4::upsSign0:
  case AIE4::upsSign1:
  case AIE4::srsSign0:
  case AIE4::srsSign1:
  case AIE4::crFPOrder:
    return SrcConstVal % (1 << 1);
  case AIE4::crVecSat:
  case AIE4::crUnpackSize:
  case AIE4::crFPConvSat:
  case AIE4::crSat:
  case AIE4::crF2BConvSat:
  case AIE4::crF2BConvEBS:
  case AIE4::crIntMMode:
    return SrcConstVal % (1 << 2);
  case AIE4::crVecRnd:
    return SrcConstVal % (1 << 4);
  case AIE4::crFPMMask:
  case AIE4::crF2FMask:
  case AIE4::crF2IMask:
  case AIE4::crF2BMask:
  case AIE4::crRnd:
    return SrcConstVal % (1 << 5);
  case AIE4::crFPCnvFl2FxMask:
  case AIE4::crFPCnvFx2FlMask:
  case AIE4::crFPNlfMask:
  case AIE4::crFPVMask:
    return SrcConstVal % (1 << 8);
  default:
    llvm_unreachable("Unknown control register.");
  }
}

std::optional<MCRegister>
AIE4RegisterInfo::getControlRegister(unsigned Idx) const {
  // Control Register Map. Keys based on encoding.
  // Ref. clang/lib/Headers/aie4/aie4_defines.h
  static const std::unordered_map<unsigned, MCRegister> ControlRegisterMap = {
      {23, AIE4::crVecSat},
      {24, AIE4::crVecRnd},
      {25, AIE4::crFPMMask},
      {26, AIE4::crMCDEn},
      {27, AIE4::crSCDEn},
      {28, AIE4::crF2IMask},
      {29, AIE4::crF2FMask},
      {30, AIE4::crUnpackSize},
      {31, AIE4::crSRSMode},
      {32, AIE4::crUPSMode},
      {33, AIE4::crPackSize},
      {34, AIE4::vaddSign0},
      {35, AIE4::vaddSign1},
      {36, AIE4::unpackSign0},
      {37, AIE4::unpackSign1},
      {38, AIE4::packSign0},
      {39, AIE4::packSign1},
      {40, AIE4::upsSign0},
      {41, AIE4::upsSign1},
      {42, AIE4::srsSign0},
      {43, AIE4::srsSign1},
      {44, AIE4::crFPConvSat},
      {45, AIE4::crSat},
      {46, AIE4::crRnd},
      {47, AIE4::crFPOrder},
      {48, AIE4::crFPCnvFl2FxMask},
      {49, AIE4::crFPCnvFx2FlMask},
      {50, AIE4::crFPNlfMask},
      {51, AIE4::crF2BMask},
      {52, AIE4::crFPVMask},
      {53, AIE4::crF2BConvSat},
      {54, AIE4::crF2BConvEBS},
      {55, AIE4::crIntMMode}};

  auto It = ControlRegisterMap.find(Idx);
  if (It == ControlRegisterMap.end())
    return std::nullopt;
  return It->second;
}

bool AIE4RegisterInfo::isControlRegister(MCRegister PhysReg) const {
  return AIE4::mCRxRegClass.contains(PhysReg);
}

bool AIE4RegisterInfo::isStatusRegister(MCRegister PhysReg) const {
  return AIE4::mSRmRegClass.contains(PhysReg);
}

const std::set<int> &AIE4RegisterInfo::getSubRegSplit(int RegClassId) const {
  static const std::set<int> NoSplit = {AIE4::NoSubRegister};
  static const std::set<int> Mod2DSplit = {AIE4::sub_mod, AIE4::sub_dim_size,
                                           AIE4::sub_dim_stride,
                                           AIE4::sub_dim_count};
  static const std::set<int> Mod3DSplit = {AIE4::sub_mod,
                                           AIE4::sub_dim_size,
                                           AIE4::sub_dim_stride,
                                           AIE4::sub_dim_count,
                                           AIE4::sub_hi_dim_then_sub_mod,
                                           AIE4::sub_hi_dim_then_sub_dim_size,
                                           AIE4::sub_hi_dim_then_sub_dim_stride,
                                           AIE4::sub_hi_dim_then_sub_dim_count};
  switch (RegClassId) {
  case AIE4::eDRegClassID:
    return Mod2DSplit;
  case AIE4::eDSRegClassID:
    return Mod3DSplit;
  }
  return NoSplit;
}

std::optional<MCRegister>
AIE4RegisterInfo::getStatusRegister(unsigned Idx) const {
  // Control Register Map. Keys based on encoding.
  // Ref. clang/lib/Headers/aie4/aie4_defines.h
  // 20 and 21 were srFifoa_wd and srFifob_wd. These are allocatable lanes of
  // the FIFO load-state composite, not user-accessible registers.
  static const std::unordered_map<unsigned, MCRegister> StatusRegisterMap = {
      {0, AIE4::srCarry},       {1, AIE4::srSRS_of},
      {2, AIE4::srUPS_of},      {3, AIE4::srFPMFlags},
      {4, AIE4::srF2IFlags},    {5, AIE4::srF2FFlags},
      {6, AIE4::srSparse_of},   {7, AIE4::srFifo_of},
      {8, AIE4::srFifo_uf},     {9, AIE4::srF2BFlags},
      {10, AIE4::srFPCnvFl2Fx}, {11, AIE4::srFPCnvFx2Fl},
      {12, AIE4::srFPNlf},      {13, AIE4::srFPVFlags},
      {14, AIE4::srSS0_tlast},  {15, AIE4::srSS0_cf},
      {16, AIE4::srSS0_tkeep},  {17, AIE4::srSS1_tlast},
      {18, AIE4::srSS1_cf},     {19, AIE4::srSS1_tkeep},
      {22, AIE4::srMX6bError}};

  auto It = StatusRegisterMap.find(Idx);
  if (It == StatusRegisterMap.end())
    return std::nullopt;
  return It->second;
}

unsigned
AIE4RegisterInfo::matchStatusRegisterBitwidth(Register StatusReg,
                                              unsigned SrcConstVal) const {
  // Modulo by width of status regs. To constrain the max possible value in
  // the register according to register width.
  switch (StatusReg) {
  case AIE4::srCarry:
  case AIE4::srSRS_of:
  case AIE4::srUPS_of:
  case AIE4::srSparse_of:
  case AIE4::srFifo_of:
  case AIE4::srFifo_uf:
  case AIE4::srMX6bError:
    return SrcConstVal % (1 << 1);
  case AIE4::srFPMFlags:
  case AIE4::srF2IFlags:
  case AIE4::srF2FFlags:
  case AIE4::srF2BFlags:
    return SrcConstVal % (1 << 5);
  case AIE4::srFPCnvFl2Fx:
  case AIE4::srFPCnvFx2Fl:
  case AIE4::srFPNlf:
  case AIE4::srFPVFlags:
    return SrcConstVal % (1 << 8);
  case AIE4::srSS0_tlast:
  case AIE4::srSS0_cf:
  case AIE4::srSS0_tkeep:
  case AIE4::srSS1_tlast:
  case AIE4::srSS1_cf:
  case AIE4::srSS1_tkeep:
    return SrcConstVal;
  default:
    llvm_unreachable("Unknown status register.");
  }
}

const TargetRegisterClass *
AIE4RegisterInfo::getLargestLegalSuperClass(const TargetRegisterClass *RC,
                                            const MachineFunction &MF) const {

  if (AIE4::eRRegClass.hasSubClassEq(RC))
    return &AIE4::eRRegClass;
  // TODO: Probably incomplete
  if (AIE4::ePRegClass.hasSubClassEq(RC))
    return &AIE4::spill_eP_to_eRRegClass;
  if (AIE4::eMRegClass.hasSubClassEq(RC))
    return &AIE4::spill_eM_to_eRRegClass;
  if (AIE4::eDNRegClass.hasSubClassEq(RC))
    return &AIE4::spill_eDN_to_eRRegClass;
  if (AIE4::eDJRegClass.hasSubClassEq(RC))
    return &AIE4::spill_eDJ_to_eRRegClass;
  if (AIE4::eDCRegClass.hasSubClassEq(RC))
    return &AIE4::spill_eDC_to_eRRegClass;
  if (AIE4::eSRegClass.hasSubClassEq(RC))
    return &AIE4::spill_eS_to_eRRegClass;
  if (AIE4::eIRegClass.hasSubClassEq(RC))
    return &AIE4::spill_eI_to_eRRegClass;
  if (AIE4::ACC1024RegClass.hasSubClassEq(RC) ||
      AIE4::VEC1024RegClass.hasSubClassEq(RC))
    return &AIE4::spill_vec1024_to_compositeRegClass;

  return RC;
}

bool AIE4RegisterInfo::isReservedStickyReg(MCRegister PhysReg) const {
  switch (PhysReg) {
  case AIE4::srF2IFlags:
  case AIE4::srF2FFlags:
  case AIE4::srF2BFlags:
  case AIE4::srFPMFlags:
  case AIE4::srSS0_cf:
  case AIE4::srSS1_cf:
  case AIE4::srSparse_of:
  case AIE4::srSRS_of:
  case AIE4::srUPS_of:
  case AIE4::srFifo_of:
  case AIE4::srFifo_uf:
  case AIE4::srFPVFlags:
  case AIE4::srFPNlf:
  case AIE4::srFPCnvFx2Fl:
  case AIE4::srFPCnvFl2Fx:
  case AIE4::srMX6bError:
    return true;
  default:
    return false;
  }
}

bool AIE4RegisterInfo::isVecOrAccRegClass(const TargetRegisterClass &RC) const {
  /********* Vector classes *********/
  return (AIE4::VEC128RegClass.hasSubClassEq(&RC) ||
          AIE4::VEC256RegClass.hasSubClassEq(&RC) ||
          AIE4::VEC512RegClass.hasSubClassEq(&RC) ||
          AIE4::VEC1024RegClass.hasSubClassEq(&RC) ||
          /********* Accumulator classes *********/
          AIE4::ACC512RegClass.hasSubClassEq(&RC) ||
          AIE4::ACC1024RegClass.hasSubClassEq(&RC) ||
          AIE4::ACC2048RegClass.hasSubClassEq(&RC) ||
          AIE4::ACC16384RegClass.hasSubClassEq(&RC) ||
          AIE4::ACC32768RegClass.hasSubClassEq(&RC) ||
          AIE4::ACC65536RegClass.hasSubClassEq(&RC));
}

Register AIE4RegisterInfo::getUnpackSignCtrlReg() const {
  return AIE4::unpackSign0;
}

std::optional<int64_t>
AIE4RegisterInfo::getAssumedCtrlRegValue(MCRegister Reg) const {
  switch (Reg.id()) {
  case AIE4::srsSign0:
  case AIE4::upsSign0:
  case AIE4::packSign0:
  case AIE4::unpackSign0:
  case AIE4::vaddSign0:
  case AIE4::crFPOrder:
    return 0;
  case AIE4::srsSign1:
  case AIE4::upsSign1:
  case AIE4::packSign1:
  case AIE4::unpackSign1:
  case AIE4::vaddSign1:
  case AIE4::crMCDEn:
  case AIE4::crSCDEn:
    return 1;
  default:
    return std::nullopt;
  }
}

Register AIE4RegisterInfo::getPackSignCtrlReg() const {
  return AIE4::packSign0;
}

Register AIE4RegisterInfo::getPackSizeCtrlReg() const {
  return AIE4::crPackSize;
}

Register AIE4RegisterInfo::getSRSSignCtrlReg() const { return AIE4::srsSign0; }

Register AIE4RegisterInfo::getSRSModeCtrlReg() const { return AIE4::crSRSMode; }

bool AIE4RegisterInfo::shouldCoalesce(
    MachineInstr *MI, const TargetRegisterClass *SrcRC, unsigned SubReg,
    const TargetRegisterClass *DstRC, unsigned DstSubReg,
    const TargetRegisterClass *NewRC, LiveIntervals &LIS) const {

  // The ePSRFLdF register class represents the complete FIFO load state as a
  // composite of four sub-registers with very different sizes:
  //   sub_ptr   (20-bit pointer, e.g. p0/p1)
  //   sub_avail (32-bit availability count, e.g. r24/r25)
  //   sub_srwd  (stream word count status, srFifoa_wd/srFifob_wd)
  //   sub_fifo  (2048-bit FIFO buffer, e.g. lf0/lf1)
  //
  // When the coalescer eliminates a chain of copies tracing a pointer or count
  // value back to an early definition (e.g. an argument in the entry block),
  // it can promote the initialization of sub_ptr or sub_avail into that early
  // block.  Because the composite register is treated as a unit, this makes
  // the entire ePSRFLdF register — including the large sub_fifo — live from
  // that early definition point, even though the FIFO buffer is only needed
  // much later when the first VLD_FILL/VLD_POP instruction executes.
  //
  // The artificially extended live range forces the register allocator to hold
  // a physical FIFO load state register (plfr0 or plfr1) across code regions
  // where it is not yet needed, which can create pressure that causes
  // unnecessary spills of the 2048-bit FIFO buffer.
  //
  // Blocking coalescing into the small sub-registers (sub_ptr, sub_avail) of
  // ePSRFLdF keeps the composite register's live range starting at the site of
  // the first real FIFO operation, where multiple FIFO virtual registers in
  // disjoint control-flow regions can share the same two physical registers
  // (plfr0, plfr1) without interference and without any spilling.

  if (AIE4::ePSRFLdFRegClass.hasSubClassEq(NewRC)) {
    // Block coalescing into the small sub-registers from either direction
    if ((SubReg != AIE4::NoSubRegister && SubReg != AIE4::sub_fifo)) {
      return false;
    }
  }

  return AIEBaseRegisterInfo::shouldCoalesce(MI, SrcRC, SubReg, DstRC,
                                             DstSubReg, NewRC, LIS);
}

bool AIE4RegisterInfo::shouldRewriteCopySrc(const TargetRegisterClass *DefRC,
                                            unsigned DefSubReg,
                                            const TargetRegisterClass *SrcRC,
                                            unsigned SrcSubReg) const {
  // When the peephole optimizer walks through REG_SEQUENCE or INSERT_SUBREG
  // involving compound CM/BM registers (dma/dmb composed via sub_cml/sub_cmh,
  // cm* composed via sub_bml/sub_bmh), it resolves sub-register indices and
  // presents the candidate source with SrcSubReg=0 in the same register class.
  // Accepting such a rewrite removes the sub-register constraint that ties the
  // value to a specific bank of the compound register, giving the register
  // allocator too much freedom and causing worse allocation decisions (extra
  // spills, broken complementary pairings).
  //
  // Reject rewrites where both source and destination are plain (no sub-reg)
  // values in the accumulator register family (CM or BM). The register
  // coalescer handles same-file copy elimination natively for these classes.
  if (DefSubReg == 0 && SrcSubReg == 0) {
    auto IsAccRC = [](const TargetRegisterClass *RC) {
      return AIE4::ACC512RegClass.hasSubClassEq(RC) ||
             AIE4::ACC1024RegClass.hasSubClassEq(RC) ||
             AIE4::ACC2048RegClass.hasSubClassEq(RC) ||
             AIE4::ACC16384RegClass.hasSubClassEq(RC) ||
             AIE4::ACC32768RegClass.hasSubClassEq(RC) ||
             AIE4::ACC65536RegClass.hasSubClassEq(RC);
    };
    if (IsAccRC(DefRC) && IsAccRC(SrcRC))
      return false;
  }

  return TargetRegisterInfo::shouldRewriteCopySrc(DefRC, DefSubReg, SrcRC,
                                                  SrcSubReg);
}

bool AIE4RegisterInfo::shouldRetainAllPhysRegDeps(MCRegister Reg) const {
  // Keep all pairwise edges for accumulator matrix registers so that the
  // RelaxedAccumulatorAntiDeps mutation can safely remove individual edges
  // without losing transitively-reduced predecessors.
  return regsOverlap(Reg, AIE4::dma) || regsOverlap(Reg, AIE4::dmb);
}
