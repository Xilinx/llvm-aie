//===--- AIE4.h -------- Top-level interface for AIE4 ---------*- C++ -*---===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2025-2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//
//
// This file contains the entry points for global functions defined in the LLVM
// AIE4 back-end.
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIB_TARGET_AIE_AIE4_H
#define LLVM_LIB_TARGET_AIE_AIE4_H

namespace llvm {
class AIE4RegisterBankInfo;
class AIE4Subtarget;
class AIE4TargetMachine;
class InstructionSelector;
class PassRegistry;
class FunctionPass;
InstructionSelector *createAIE4InstructionSelector(const AIE4TargetMachine &,
                                                   AIE4Subtarget &,
                                                   AIE4RegisterBankInfo &);
FunctionPass *createAIE4ConvertFP16ScalarOperationPass();
void initializeAIE4ConvertFP16ScalarOperationPassPass(PassRegistry &);
} // namespace llvm

#endif
