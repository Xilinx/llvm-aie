//===-------- AIE4MCTargetDesc.cpp - AIE4 Target Descriptions ---------===//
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
/// \brief This file provides AIE4 specific target descriptions.
//
//===----------------------------------------------------------------------===//

#include "AIE4MCTargetDesc.h"
#include "llvm/MC/MCDwarf.h"
#include "llvm/MC/MCInstrInfo.h"
#include "llvm/MC/MCRegisterInfo.h"
#include "llvm/MC/MCSubtargetInfo.h"
#include "llvm/MC/TargetRegistry.h"
#include "llvm/Support/ErrorHandling.h"
#include "llvm/Support/FormattedStream.h"

using namespace llvm;
#define GET_INSTRINFO_MC_DESC
#include "AIE4GenInstrInfo.inc"

#define GET_REGINFO_MC_DESC
#include "AIE4GenRegisterInfo.inc"

MCInstrInfo *llvm::createAIE4MCInstrInfo() {
  MCInstrInfo *X = new MCInstrInfo();
  InitAIE4MCInstrInfo(X);
  return X;
}

MCRegisterInfo *llvm::createAIE4MCRegisterInfo(const Triple &TT) {
  auto *X = new MCRegisterInfo();
  InitAIE4MCRegisterInfo(X, AIE4::lr);
  return X;
}
