//=== AIE4RegisterInfo.h -AIE4 Register Information Impl ------*- C++*-===//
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

#ifndef LLVM_LIB_TARGET_AIE4_AIE4REGISTERINFO_H
#define LLVM_LIB_TARGET_AIE4_AIE4REGISTERINFO_H

#include "AIEBaseRegisterInfo.h"
#include "llvm/CodeGen/MachineOperand.h"
#include "llvm/CodeGen/TargetRegisterInfo.h"

#define GET_REGINFO_HEADER
#include "AIE4GenRegisterInfo.inc"

namespace llvm {

class RegisterBank;

struct AIE4RegisterInfo : public AIE4GenRegisterInfo {

  AIE4RegisterInfo(unsigned HwMode);
  const MCPhysReg *getCalleeSavedRegs(const MachineFunction *MF) const override;
  BitVector getReservedRegs(const MachineFunction &MF) const override;
  bool eliminateFrameIndex(MachineBasicBlock::iterator MI, int SPAdj,
                           unsigned FIOperandNum,
                           RegScavenger *RS = nullptr) const override;

  Register getFrameRegister(const MachineFunction &MF) const override;
  Register getStackPointerRegister() const override;
  const TargetRegisterClass *
  getLargestLegalSuperClass(const TargetRegisterClass *RC,
                            const MachineFunction &MF) const override;
  /// Given a register bank and operand type, return the smallest register class
  /// that can hold a value on that bank.
  const TargetRegisterClass &getMinClassForRegBank(const RegisterBank &RB,
                                                   LLT Ty) const override;
  const std::set<int> &getSubRegSplit(int RegClassId) const override;
  bool isTypeLegalForClass(const TargetRegisterClass &RC, LLT T) const override;
  const uint32_t *getCallPreservedMask(const MachineFunction &MF,
                                       CallingConv::ID /*CC*/) const override;
  bool isFifoPhysReg(const Register Reg) const override;
  bool isFifoRegClass(const TargetRegisterClass &RC) const override;
  const TargetRegisterClass *getConstrainedRegClassForOperand(
      const MachineOperand &MO, const MachineRegisterInfo &MRI) const override;

  const TargetRegisterClass *
  getGPRRegClass(const MachineFunction &MF) const override;

  unsigned getGPRRegBankID() const override;
  unsigned getMODRegBankID() const override;
  unsigned getPTRRegBankID() const override;
  unsigned getIDXRegBankID() const override;

  void getTargetSubRegs(std::vector<unsigned> &, unsigned Size,
                        const RegisterBank &RB) const override;

  unsigned matchControlRegisterBitwidth(Register CtrlReg,
                                        unsigned SrcConstVal) const override;
  std::optional<MCRegister> getControlRegister(unsigned Idx) const override;
  bool isControlRegister(MCRegister PhysReg) const override;
  bool isStatusRegister(MCRegister PhysReg) const override;
  std::optional<MCRegister> getStatusRegister(unsigned Idx) const override;
  unsigned matchStatusRegisterBitwidth(Register StatusReg,
                                       unsigned SrcConstVal) const override;

  const TargetRegisterClass *get2DIteratorRegClass() const override {
    return &AIE4::eDRegClass;
  }

  const TargetRegisterClass *get3DIteratorRegClass() const override {
    return &AIE4::eDSRegClass;
  }

  const TargetRegisterClass *getAddrCountRegClass() const override {
    return &AIE4::eDCRegClass;
  }
  bool requiresRegisterScavenging(const MachineFunction &MF) const override {
    return true;
  }

  bool requiresFrameIndexScavenging(const MachineFunction &MF) const override {
    return true;
  }
  unsigned getVectorRegBankID() const override;
  bool isReservedStickyReg(MCRegister PhysReg) const override;

  bool isVecOrAccRegClass(const TargetRegisterClass &RC) const override;

  bool isSimplifiableReservedReg(MCRegister PhysReg) const override;

  bool hasPhysRegProperty(MCRegister PhysReg,
                          PhysRegProperty Prop) const override;

  const uint32_t *getNoPreservedMask() const override;

  Register getUnpackSignCtrlReg() const override;
  Register getPackSignCtrlReg() const override;
  Register getPackSizeCtrlReg() const override;
  Register getSRSSignCtrlReg() const override;
  Register getSRSModeCtrlReg() const override;
  std::optional<int64_t> getAssumedCtrlRegValue(MCRegister Reg) const override;

  bool shouldCoalesce(MachineInstr *MI, const TargetRegisterClass *SrcRC,
                      unsigned SubReg, const TargetRegisterClass *DstRC,
                      unsigned DstSubReg, const TargetRegisterClass *NewRC,
                      LiveIntervals &LIS) const override;
  bool shouldRewriteCopySrc(const TargetRegisterClass *DefRC,
                            unsigned DefSubReg,
                            const TargetRegisterClass *SrcRC,
                            unsigned SrcSubReg) const override;

  bool shouldRetainAllPhysRegDeps(MCRegister Reg) const override;
};
} // namespace llvm

#endif
