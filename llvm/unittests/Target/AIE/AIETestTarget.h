//===- AIETestTarget.h ----------------------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2024-2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//

#include "llvm/CodeGen/TargetOpcodes.h"
#include "llvm/Target/TargetMachine.h"

namespace llvm::AIE {

/// The physical registers of the test target. Each has a single register
/// unit and no sub- or super-registers, so two registers overlap only if
/// they are the same. Register 0 is NoRegister.
namespace TestRegs {
enum : unsigned { R0 = 1, R1, R2, R3, R4, R5, R6, R7, NumRegs };
} // namespace TestRegs

/// The instructions of the test target. They follow the generic opcodes. The
/// itineraries give each operand the cycle in which it is written or read:
///   PLAIN               an immediate operand, no registers, no cycles
///   ADD   Rd, Rs, Rt    Rd = Rs + Rt; writes Rd in 2, reads Rs, Rt in 1
///   LOAD  Rd, Rp        Rd = memory at Rp; writes Rd in 6, reads Rp in 1
///   STORE Rs, Rp        memory at Rp = Rs; reads Rs in 2, Rp in 1
/// A data dependence has latency (def cycle - use cycle + 1), an anti
/// dependence (use cycle - def cycle), an output dependence (first def cycle -
/// second def cycle + 1). Every instruction accesses memory in cycle 0.
/// Loads and stores without memory operand are global memory objects.
namespace TestOps {
enum : unsigned {
  PLAIN = TargetOpcode::GENERIC_OP_END + 1,
  ADD,
  LOAD,
  STORE,
  NumOpcodes
};
} // namespace TestOps

/// Create an AIE-like target that can be used for unit-tests.
TargetMachine *createAIETestTargetMachine();

} // namespace llvm::AIE
