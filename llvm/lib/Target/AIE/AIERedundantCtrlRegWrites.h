//===- AIERedundantCtrlRegWrites.h - Redundant ctrl reg writes --*- C++ -*-===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIB_TARGET_AIE_AIEREDUNDANTCTRLREGWRITES_H
#define LLVM_LIB_TARGET_AIE_AIEREDUNDANTCTRLREGWRITES_H

namespace llvm {

class MachineFunction;

/// Remove the selected writes of simplifiable reserved registers that write
/// the value the register already holds, and the copies out of such a
/// register when a virtual register already holds its value, in each block.
bool removeRedundantCtrlRegWrites(MachineFunction &MF);

} // namespace llvm

#endif // LLVM_LIB_TARGET_AIE_AIEREDUNDANTCTRLREGWRITES_H
