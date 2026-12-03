//===-- AIE4AsmBackend.h - AIE4 Assembler Backend
//----------------------===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2025-2026 Advanced Micro Devices, Inc. or its affiliates
//
//===---------------------------------------------------------------------===//

#ifndef LLVM_LIB_TARGET_AIE_MCTARGETDESC_AIE4ASMBACKEND_H
#define LLVM_LIB_TARGET_AIE_MCTARGETDESC_AIE4ASMBACKEND_H

#include "MCTargetDesc/AIEBaseAsmBackend.h"
#include "MCTargetDesc/aie4/AIE4MCFixupKinds.h"
#include "MCTargetDesc/aie4/AIE4MCTargetDesc.h"
#include "llvm/MC/MCSubtargetInfo.h"

namespace llvm {
class raw_ostream;

class AIE4AsmBackend : public AIEBaseAsmBackend {
public:
  AIE4AsmBackend(const MCSubtargetInfo &STI, uint8_t OSABI,
                 const MCTargetOptions &Options)
      : AIEBaseAsmBackend(STI, OSABI, Options) {}
  ~AIE4AsmBackend() {}

  MCFixupKindInfo getFixupKindInfo(MCFixupKind Kind) const override;

  void applyFixup(const MCFragment &, const MCFixup &Fixup,
                  const MCValue &Target, uint8_t *Data, uint64_t Value,
                  bool IsResolved) override;

  bool writeNopData(raw_ostream &OS, uint64_t Count,
                    const MCSubtargetInfo *STI) const override;
};
} // namespace llvm

#endif // LLVM_LIB_TARGET_AIE_MCTARGETDESC_AIE4ASMBACKEND_H
