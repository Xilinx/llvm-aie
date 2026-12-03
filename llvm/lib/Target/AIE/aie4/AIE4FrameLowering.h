//===--------------------- AIE4FrameLowering.h ----------------*- C++ -*-===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2025 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//
//
// This class implements AIE4-specific bits of TargetFrameLowering class.
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIB_TARGET_AIE_AIE4FRAMELOWERING_H
#define LLVM_LIB_TARGET_AIE_AIE4FRAMELOWERING_H

#include "AIEBaseFrameLowering.h"

namespace llvm {
class AIE4Subtarget;

class AIE4FrameLowering : public AIEBaseFrameLowering {
public:
  explicit AIE4FrameLowering(const AIEBaseSubtarget &STI)
      : AIEBaseFrameLowering(STI,
                             /*StackAlignment=*/Align(128)) {}

private:
  void adjustReg(MachineBasicBlock &MBB, MachineBasicBlock::iterator MBBI,
                 const DebugLoc &DL, unsigned Reg, int64_t Val,
                 MachineInstr::MIFlag Flag) const override;
  void adjustSPReg(MachineBasicBlock &MBB, MachineBasicBlock::iterator MBBI,
                   const DebugLoc &DL, int64_t Val,
                   MachineInstr::MIFlag Flag) const override;
  void determineCalleeSaves(MachineFunction &MF, BitVector &SavedRegs,
                            RegScavenger *RS = nullptr) const override;
  void processFunctionBeforeFrameFinalized(MachineFunction &MF,
                                           RegScavenger *RS) const override;
};
} // namespace llvm
#endif // LLVM_LIB_TARGET_AIE_AIE4FRAMELOWERING_H
