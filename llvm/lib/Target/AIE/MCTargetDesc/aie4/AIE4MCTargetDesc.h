//===---- AIE4MCTargetDesc.h - AIE4 Target Descriptions -*- C++ -----*-===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2025 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//
//
/// \file
/// Provides AIE4 specific target descriptions.
//
//===----------------------------------------------------------------------===//
//

#ifndef LLVM_LIB_TARGET_AIE_MCTARGETDESC_AIE4MCTARGETDESC_H
#define LLVM_LIB_TARGET_AIE_MCTARGETDESC_AIE4MCTARGETDESC_H

#include <cstdint>

namespace llvm {
class MCCodeEmitter;
class MCContext;
class MCInstrInfo;
class MCRegisterInfo;
class Triple;

MCCodeEmitter *createAIE4MCCodeEmitter(const MCInstrInfo &MCII, MCContext &Ctx);
MCInstrInfo *createAIE4MCInstrInfo();
MCRegisterInfo *createAIE4MCRegisterInfo(const Triple &TT);

} // namespace llvm

#define GET_REGINFO_ENUM
#include "AIE4GenRegisterInfo.inc"

#define GET_INSTRINFO_ENUM
#define GET_INSTRINFO_OPERAND_ENUM
#define GET_INSTRINFO_SCHED_ENUM
#include "AIE4GenInstrInfo.inc"

#define GET_SUBTARGETINFO_ENUM
#include "AIE4GenSubtargetInfo.inc"

#endif
