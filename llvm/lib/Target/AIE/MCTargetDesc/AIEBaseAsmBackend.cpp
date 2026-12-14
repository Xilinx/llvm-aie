//===-- AIEBaseAsmBackend.cpp - AIE Assembler Backend ---------------------===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2023-2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//

#include "AIEBaseAsmBackend.h"
#include "AIEMCFixupKinds.h"
#include "llvm/MC/MCAssembler.h"
#include "llvm/MC/MCFixup.h"
#include "llvm/MC/MCObjectStreamer.h"
#include "llvm/MC/MCSubtargetInfo.h"

using namespace llvm;

static uint64_t adjustFixupValue(const MCFixup &Fixup, uint64_t Value,
                                 MCContext &Ctx) {
  unsigned Kind = Fixup.getKind();

  if (AIEMCFixupKinds::isTargetFixup(MCFixupKind(Kind)))
    return Value;

  switch (Kind) {
  default:
    llvm_unreachable("Unknown fixup kind!");
  case FK_Data_1:
  case FK_Data_2:
  case FK_Data_4:
  case FK_Data_8:
    return Value;
  }
}

void AIEBaseAsmBackend::applyFixup(const MCFragment &F, const MCFixup &Fixup,
                                   const MCValue &Target,
                                   uint8_t *Data, uint64_t Value,
                                   bool IsResolved) {
  maybeAddReloc(F, Fixup, Target, Value, IsResolved);

  // For unresolved fixups (external symbols), let the linker handle them
  if (!IsResolved)
    return;

  // For resolved fixups (local branches, etc.), we need to patch the
  // instruction
  if (!Value)
    return; // Doesn't change encoding.

  MCContext &Ctx = getContext();

  // Apply any target-specific value adjustments.
  Value = adjustFixupValue(Fixup, Value, Ctx);

  MCFixupKind Kind = Fixup.getKind();

  if (!AIEMCFixupKinds::isTargetFixup(Kind)) {
    MCFixupKindInfo Info = getFixupKindInfo(Kind);
    // Shift the value into position.
    Value <<= Info.TargetOffset;
    unsigned NumBytes = alignTo(Info.TargetSize + Info.TargetOffset, 8) / 8;
    assert(Fixup.getOffset() + NumBytes <= F.getSize() &&
           "Invalid fixup offset!");
    // For each byte of the fragment that the fixup touches, mask in the
    // bits from the fixup value.
    for (unsigned i = 0; i != NumBytes; ++i) {
      Data[i] |= uint8_t((Value >> (i * 8)) & 0xff);
    }
    return;
  }

  // For AIE target fixups that reach here, they should be handled by
  // target-specific implementations (e.g., AIE4AsmBackend).
}

std::unique_ptr<MCObjectTargetWriter>
AIEBaseAsmBackend::createObjectTargetWriter() const {
  return createAIEELFObjectWriter(OSABI, STI.getTargetTriple());
}

MCFixupKindInfo AIEBaseAsmBackend::getFixupKindInfo(MCFixupKind Kind) const {
  // If the kind is a base LLVM Fixup
  if (!AIEMCFixupKinds::isTargetFixup(Kind))
    return MCAsmBackend::getFixupKindInfo(Kind);

  // Otherwise the Kind is target specific.
  // Subclasses should override this method if they have architecture-specific
  // fixup properties (e.g., AIE4AsmBackend for PC-relative fixups).
  return MCFixupKindInfo{"", 0, 0, 0};
}
