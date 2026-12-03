//===----------------------- AIE4FrameLowering.cpp ----------------------===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2025-2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//
//
// This file contains the AIE4 implementation of TargetFrameLowering class.
//
//===----------------------------------------------------------------------===//

#include "AIE4FrameLowering.h"
#include "AIE4Subtarget.h"
#include "MCTargetDesc/aie4/AIE4MCTargetDesc.h"
#include "aie4/AIE4RegisterInfo.h"
#include "llvm/CodeGen/MachineFrameInfo.h"
#include "llvm/CodeGen/RegisterScavenging.h"

#define DEBUG_TYPE "aie-frame-lowering"

using namespace llvm;

void AIE4FrameLowering::adjustReg(MachineBasicBlock &MBB,
                                  MachineBasicBlock::iterator MBBI,
                                  const DebugLoc &DL, unsigned Reg,
                                  int64_t StackPtrIncr,
                                  MachineInstr::MIFlag Flag) const {
  MachineRegisterInfo &MRI = MBB.getParent()->getRegInfo();
  auto *TII = static_cast<const AIE4InstrInfo *>(STI.getInstrInfo());

  if (StackPtrIncr == 0)
    return;

  assert(AIE4::ePRegClass.contains(Reg) && "Reg is not in eP");

  // Note that we assume stack is 128-bytes aligned.
  assert(StackPtrIncr % 128 == 0);
  // We only move the stack 128-bytes at a time;
  if (isInt<4 + 6>(StackPtrIncr)) {
    BuildMI(MBB, MBBI, DL, TII->get(AIE4::PADD_imm_pseudo))
        .addDef(Reg)
        .addUse(Reg)
        .addImm(StackPtrIncr)
        .setMIFlag(Flag);
  } else {
    Register ModReg = MRI.createVirtualRegister(&AIE4::eMRegClass);
    BuildMI(MBB, MBBI, DL, TII->get(AIE4::MOVXM_lng_cg), ModReg)
        .addImm(StackPtrIncr)
        .setMIFlag(Flag);
    BuildMI(MBB, MBBI, DL, TII->get(AIE4::PADD_mod_pseudo))
        .addDef(Reg)
        .addUse(Reg)
        .addUse(ModReg)
        .setMIFlag(Flag);
  }
}

// Modify the stack pointer by Val.
void AIE4FrameLowering::adjustSPReg(MachineBasicBlock &MBB,
                                    MachineBasicBlock::iterator MBBI,
                                    const DebugLoc &DL, int64_t StackPtrIncr,
                                    MachineInstr::MIFlag Flag) const {
  auto *TII = static_cast<const AIE4InstrInfo *>(STI.getInstrInfo());

  if (StackPtrIncr == 0)
    return;
  // Note that we assume stack is 128-byte aligned.
  assert(StackPtrIncr % 128 ==
         0); // We only move the stack 128-bytes at a time.
  // Use a sp_imm instruction if we can. However, it encodes an 19 bit number
  // with 6LBs being zero.
  if (isInt<13 + 6>(StackPtrIncr)) {
    // +- 2^18 bits for PADDB
    BuildMI(MBB, MBBI, DL, TII->get(AIE4::PADDXM_pstm_sp_imm))
        .addImm(StackPtrIncr)
        .setMIFlag(Flag);
  } else {
    LLVM_DEBUG(dbgs() << "Adjust Stack by " << StackPtrIncr << " bytes\n.");
    report_fatal_error(
        "adjustSPReg cannot yet handle adjustments > +-2^18 bytes");
  }
}
void AIE4FrameLowering::determineCalleeSaves(MachineFunction &MF,
                                             BitVector &SavedRegs,
                                             RegScavenger *RS) const {
  TargetFrameLowering::determineCalleeSaves(MF, SavedRegs, RS);

  // Optimize L register callee-saves using shared implementation.
  optimizeLRegCalleeSaves(MF, SavedRegs, AIE4::eLRegClass, AIE4::sub_l_even,
                          AIE4::sub_l_odd);

  // If there is a frame pointer (dynamic stack allocation), p7 will be used
  // as a frame pointer. The register allocator will not be able to see the
  // redefinition of p7 as the prologue and the epilogue are emitted after the
  // register allocation. Thus, we make sure to spill p7 at the beginning of
  // the function body and restore it at the end by adding it in SavedRegs.
  const Register FPReg = STI.getRegisterInfo()->getFrameRegister(MF);
  if (hasFP(MF))
    SavedRegs.set(FPReg);
}

// Although the register scavenger can often find a spare register, an
// emergency spill slot might be needed to guarantee success.
void AIE4FrameLowering::processFunctionBeforeFrameFinalized(
    MachineFunction &MF, RegScavenger *RS) const {
  const TargetRegisterInfo *RegInfo = MF.getSubtarget().getRegisterInfo();
  MachineFrameInfo &MFI = MF.getFrameInfo();
  const TargetRegisterClass *RC1 = &AIE4::ePRegClass;
  const TargetRegisterClass *RC2 = &AIE4::eDJRegClass;
  if (!isInt<12>(MFI.estimateStackSize(MF))) {
    // For an estimate stack size greater than isInt<12>, consevativly we
    // allocate emergency spill slots in the stack.
    int RegScavPtr = MFI.CreateStackObject(RegInfo->getSpillSize(*RC1),
                                           RegInfo->getSpillAlign(*RC1), false);
    int RegScavDj = MFI.CreateStackObject(RegInfo->getSpillSize(*RC2),
                                          RegInfo->getSpillAlign(*RC2), false);
    RS->addScavengingFrameIndex(RegScavPtr);
    RS->addScavengingFrameIndex(RegScavDj);
  }
}
