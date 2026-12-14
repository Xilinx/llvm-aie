//===-- AIE4AsmBackend.cpp - AIE2ps Assembler Backend -------------------===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2025-2026 Advanced Micro Devices, Inc. or its affiliates
//
//===---------------------------------------------------------------------===//

#include "AIE4AsmBackend.h"
#include "MCTargetDesc/AIEMCFixupKinds.h"
#include "llvm/MC/AIERelocationPatch.h"
#include "llvm/MC/MCAssembler.h"
#include "llvm/MC/MCObjectStreamer.h"
#include "llvm/Support/Endian.h"
#include "llvm/Support/ErrorHandling.h"

using namespace llvm;
using namespace llvm::support::endian;

// Include AIE4 fixup field information from generated file
#define AIE4_CUSTOM_FIXUP_KINDS
#define GET_MCFIXUPKINDS_IMPLEM
#include "FixupInfo/AIE4FixupInfo.inc"

MCFixupKindInfo AIE4AsmBackend::getFixupKindInfo(MCFixupKind Kind) const {
  // If the kind is a base LLVM Fixup
  if (!AIEMCFixupKinds::isTargetFixup(Kind))
    return MCAsmBackend::getFixupKindInfo(Kind);

  // For AIE4 fixups, we return TargetSize=0 and TargetOffset=0, relying
  // on applyFixup() to handle precise bit-field patching using TableGen data.
  // For unresolved fixups (external symbols), applyFixup() will skip them
  // and the linker will handle the patching.

  // PC-relativeness is recorded on the MCFixup itself, see
  // AIE4MCFixupKinds::isPCRelFixup.
  return {"", 0, 0, 0};
}

void AIE4AsmBackend::applyFixup(const MCFragment &Fragment,
                                const MCFixup &Fixup, const MCValue &Target,
                                uint8_t *Data, uint64_t Value,
                                bool IsResolved) {

  MCFixupKind Kind = Fixup.getKind();

  // For non-target fixups (FK_Data_*), use parent implementation
  if (!AIEMCFixupKinds::isTargetFixup(Kind)) {
    return AIEBaseAsmBackend::applyFixup(Fragment, Fixup, Target, Data, Value,
                                         IsResolved);
  }

  maybeAddReloc(Fragment, Fixup, Target, Value, IsResolved);

  // For unresolved fixups (external symbols), let the linker handle them.
  if (!IsResolved)
    return;

  // For resolved fixups with zero value, no encoding change is needed.
  if (!Value)
    return;

  auto FieldsIt = AIE4FixupFieldsInfos.find(Kind);
  if (FieldsIt == AIE4FixupFieldsInfos.end()) {
    return;
  }

  auto FormatSize = AIE4FixupFormatSize.find(Kind);
  if (FormatSize == AIE4FixupFormatSize.end()) {
    return;
  }

  const SmallVector<FixupField> &Fields = FieldsIt->second;
  unsigned InstrSize = FormatSize->second;

  // Data points at the fixup, so the fragment size comes from the fragment.
  assert(Fixup.getOffset() + InstrSize <= Fragment.getSize() &&
         "Invalid fixup offset!");

  // Multi-field fixups exist only for absolute relocations, which have
  // IsResolved=false and are handled by the linker. At the assembler stage,
  // we only handle PC-relative fixups (all single-field).
  if (Fields.size() != 1)
    llvm_unreachable("AIE4 assembler should only see single-field fixups");

  const FixupField &Field = Fields[0];
  unsigned MSBPos = Field.Offset;  // Big-endian bit position of MSB.
  unsigned FieldSize = Field.Size; // Size in bits.

  AIE::patchNBytes(InstrSize, Data, Value, FieldSize - 1, 0, MSBPos);
}

bool AIE4AsmBackend::writeNopData(raw_ostream &OS, uint64_t Count,
                                  const MCSubtargetInfo *STI) const {

  // We fill with maximal packets of nops.
  // These correspond to the NOPnn instructions

  // First check instruction granularity
  const unsigned MinNopLen = 2;
  if (Count % MinNopLen != 0)
    return false;

  // Define supported NOP sizes and their encodings
  static const struct {
    unsigned Size;
    const char *Bytes;
  } NopTable[] = {
      {32, "\x7e\x00\x00\x0a\x01\x00\x00\x03\x18\x00\x00\x00\xeb\xd2\xc1\x97"
           "\x01\x7e\x7a\x03\0\0\0\0\0\0\0\0\0\0\0\0"},
      {20, "\x7e\x00\x00\x0a\x01\x00\x00\x03\x18\x00\x00\x00\xeb\xd2\xc1\x97"
           "\x01\x7e\x7a\x03"},
      {18, "\x8d\x42\x00\x00\xbe\x0c\x60\x5d\x3a\x00\x03\x18\x00\x00\x00\x7e"
           "\x7a\x03"},
      {16, "\x09\x58\x97\x0e\x00\x5f\x06\x00\x03\x18\x00\x00\x00\x7e\x7a\x03"},
      {14, "\x55\x00\x0a\x01\x00\x60\x5d\x3a\xc0\x97\x01\x7e\x7a\x03"},
      {12, "\x01\x3f\xbd\x01\xeb\xd2\x01\x00\x40\x21\x00\x00"},
      {10, "\x88\x42\x00\x00\xc0\x97\x01\x7e\x7a\x03"},
      {8, "\x04\x0a\x01\x00\x00\x7e\x7a\x03"},
      {6, "\xd0\x4f\x6f\xe0\xcb\x00"},
      {4, "\x3c\x7e\x7a\x03"},
      {2, "\x0c\x00"},
  };
  for (const auto &Entry : NopTable) {
    while (Count >= Entry.Size) {
      OS.write(Entry.Bytes, Entry.Size);
      Count -= Entry.Size;
    }
  }
  assert(Count == 0 && "Unhandled NOP padding size");
  return true;
}
