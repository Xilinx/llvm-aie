//===---- AIE4MCCodeEmitter.cpp - Convert AIE4 code to machine code ---===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2025 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//
//
// This file implements the AIE4MCCodeEmitter class.
//
//===----------------------------------------------------------------------===//

#include "AIEBaseMCCodeEmitter.h"
#include "AIEMCFormats.h"
#include "MCTargetDesc/aie4/AIE4MCFixupKinds.h"
#include "MCTargetDesc/aie4/AIE4MCTargetDesc.h"

using namespace llvm;

namespace {

namespace {
const AIE4MCFormats AIE4Formats;
} // namespace
class AIE4MCCodeEmitter : public AIEBaseMCCodeEmitter {
  AIE4MCCodeEmitter(const AIE4MCCodeEmitter &) = delete;
  void operator=(const AIE4MCCodeEmitter &) = delete;

public:
  AIE4MCCodeEmitter(MCContext &Ctx, MCInstrInfo const &MCII)
      : AIEBaseMCCodeEmitter(Ctx, MCII, createAIE4MCFixupKinds(), AIE4Formats) {
  }

  ~AIE4MCCodeEmitter() override {}
  void getBinaryCodeForInstr(const MCInst &MI, SmallVectorImpl<MCFixup> &Fixups,
                             APInt &Inst, APInt &Scratch,
                             const MCSubtargetInfo &STI) const override;
#include "AIE4MCCodeEmitterGen.h"
};

#include "AIE4MCCodeEmitterGen.inc"

} // end anonymous namespace

MCCodeEmitter *llvm::createAIE4MCCodeEmitter(const MCInstrInfo &MCII,
                                             MCContext &Ctx) {
  return new AIE4MCCodeEmitter(Ctx, MCII);
}

#include "AIE4GenMCCodeEmitter.inc"
