//===-- AIE4SISelLowering.h - AIE4 IR Lowering Interface -------*- C++ -*-==//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2025-2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//
//
// This file defines the AIE4-specific interfaces used to lower IR to MIR.
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIB_TARGET_AIE_AIE4ISELLOWERING_H
#define LLVM_LIB_TARGET_AIE_AIE4ISELLOWERING_H

#include "AIEBaseISelLowering.h"

namespace llvm {

class AIE4TargetLowering : public AIEBaseTargetLowering {
public:
  explicit AIE4TargetLowering(const TargetMachine &TM,
                              const AIEBaseSubtarget &STI);
  MVT getRegisterTypeForCallingConvAssignment(LLVMContext &Context,
                                              CallingConv::ID CC,
                                              EVT VT) const override;
  MVT getRegisterTypeForCallingConv(LLVMContext &Context, CallingConv::ID CC,
                                    EVT VT) const override;
  unsigned getNumRegistersForCallingConv(LLVMContext &Context,
                                         CallingConv::ID CC,
                                         EVT VT) const override;
  TargetLoweringBase::LegalizeTypeAction
  getPreferredVectorAction(MVT VT) const override;
  bool getTgtMemIntrinsic(IntrinsicInfo &Info, const CallBase &I,
                          MachineFunction &MF,
                          unsigned Intrinsic) const override;

  std::pair<unsigned, const TargetRegisterClass *>
  getRegForInlineAsmConstraint(const TargetRegisterInfo *TRI,
                               StringRef Constraint, MVT VT) const override;
};

} // namespace llvm

#endif // LLVM_LIB_TARGET_AIE_AIE4ISELLOWERING_H
