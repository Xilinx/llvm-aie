//===- AIEInstrEvents.cpp - Dependence events of an instruction -----------===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//

#include "AIEInstrEvents.h"
#include "llvm/Support/ErrorHandling.h"

namespace llvm::AIE {

const RegEvent &InstrEvents::getRegEvent(unsigned OpIdx) const {
  for (const Event &E : Events) {
    const RegEvent *RE = std::get_if<RegEvent>(&E);
    if (RE && RE->OpIdx == OpIdx)
      return *RE;
  }
  llvm_unreachable("No register event for this operand");
}

const MemEvent *InstrEvents::getMemEvent() const {
  for (const Event &E : Events)
    if (const MemEvent *ME = std::get_if<MemEvent>(&E))
      return ME;
  return nullptr;
}

} // namespace llvm::AIE
