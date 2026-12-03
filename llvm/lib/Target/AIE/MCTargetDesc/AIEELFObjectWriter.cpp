//===-- AIEELFObjectWriter.cpp - AIE ELF Writer -----------------------===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2023-2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//

#include "MCTargetDesc/AIE1MCFixupKinds.h"
#include "MCTargetDesc/AIE2MCFixupKinds.h"
#include "MCTargetDesc/AIEMCTargetDesc.h"
#include "MCTargetDesc/aie2p/AIE2PMCFixupKinds.h"
#include "MCTargetDesc/aie2ps/AIE2PSMCFixupKinds.h"
#include "MCTargetDesc/aie4/AIE4MCFixupKinds.h"
#include "llvm/MC/MCELFObjectWriter.h"
#include "llvm/MC/MCFixup.h"
#include "llvm/MC/MCObjectWriter.h"
#include "llvm/MC/MCValue.h"
#include "llvm/Support/Debug.h"
#include "llvm/Support/ErrorHandling.h"
#include "llvm/TargetParser/Triple.h"

using namespace llvm;

namespace {
class AIEELFObjectWriter : public MCELFObjectTargetWriter {
  Triple TargetTriple;

public:
  AIEELFObjectWriter(uint8_t OSABI, Triple Triple);

  ~AIEELFObjectWriter() override;

  // Return true if the given relocation must be with a symbol rather than
  // section plus offset.
  bool needsRelocateWithSymbol(const MCValue &Val,
                               unsigned Type) const override {
    // TODO: this is very conservative,
    return true;
  }

protected:
  unsigned getRelocType(const MCFixup &Fixup, const MCValue &Target,
                        bool IsPCRel) const override;
};
}

// The Target tools generate ELF files with machine type EM_AIE.
AIEELFObjectWriter::AIEELFObjectWriter(uint8_t OSABI, Triple Triple)
    : MCELFObjectTargetWriter(/*Is64Bit=*/false, OSABI, ELF::EM_AIE,
                              /*HasRelocationAddend*/ true),
      TargetTriple(Triple) {}

AIEELFObjectWriter::~AIEELFObjectWriter() {}

static unsigned getRelocTypeAIE1(const MCFixup &Fixup) {
  MCFixupKind Kind = Fixup.getKind();

  // One-to-one mapping between the fixups and the relocations as the
  // enumerations are dense (fixup_aie_i maps to R_AIE_i for all i).
  if (AIEMCFixupKinds::isTargetFixup(Kind))
    return Kind - AIE::fixup_aie_0 + ELF::R_AIE_0;

  // Conversely, the other fixups (targeting data memory words) must be handled
  // manually below:
  switch (unsigned(Kind)) {
  default:
    dbgs() << "Fixup Kind: " << Kind << "\n";
    llvm_unreachable("invalid fixup kind!");
  case llvm::FK_Data_4:
    return ELF::R_AIE_72;
  }
}

static unsigned getRelocTypeAIE2(const MCFixup &Fixup) {
  MCFixupKind Kind = Fixup.getKind();

  // One-to-one mapping between the fixups and the relocations as the
  // enumerations are dense (fixup_aie2_i maps to R_AIE_i for all i).
  if (AIEMCFixupKinds::isTargetFixup(Kind))
    return Kind - AIE2::fixup_aie2_0 + ELF::R_AIE_0;

  // Conversely, the other fixups (targeting data memory words) must be handled
  // manually below:
  switch (unsigned(Kind)) {
  default:
    dbgs() << "Fixup Kind: " << Kind << "\n";
    llvm_unreachable("invalid fixup kind!");
  case llvm::FK_Data_4:
    return ELF::R_AIE_50;
  }
}

static unsigned getRelocTypeAIE2P(const MCFixup &Fixup) {
  MCFixupKind Kind = Fixup.getKind();

  // One-to-one mapping between the fixups and the relocations as the
  // enumerations are dense (fixup_aie2p_i maps to R_AIE_i for all i).
  if (AIEMCFixupKinds::isTargetFixup(Kind))
    return Kind - AIE2P::fixup_aie2p_0 + ELF::R_AIE_0;

  // Conversely, the other fixups (targeting data memory words) must be handled
  // manually below:
  switch (unsigned(Kind)) {
  default:
    dbgs() << "Fixup Kind: " << Kind << "\n";
    llvm_unreachable("invalid fixup kind!");
  case llvm::FK_Data_4:
    return ELF::R_AIE_62;
  }
}

static unsigned getRelocTypeAIE2PS(const MCFixup &Fixup) {
  MCFixupKind Kind = Fixup.getKind();

  // One-to-one mapping between the fixups and the relocations as the
  // enumerations are dense (fixup_aie2ps_i maps to R_AIE_i for all i).
  if (AIEMCFixupKinds::isTargetFixup(Kind))
    return Kind - AIE2PS::fixup_aie2ps_0 + ELF::R_AIE_0;

  // Conversely, the other fixups (targeting data memory words) must be handled
  // manually below:
  switch (unsigned(Kind)) {
  default:
    dbgs() << "Fixup Kind: " << Kind << "\n";
    llvm_unreachable("invalid fixup kind!");
  case llvm::FK_Data_4:
    return ELF::R_AIE_135;
  }
}

static unsigned getRelocTypeAIE4(const MCFixup &Fixup, bool IsPCRel) {
  MCFixupKind Kind = Fixup.getKind();

  // One-to-one mapping between the fixups and the relocations as the
  // enumerations are dense (fixup_aie4_i maps to R_AIE_i for all i).
  // AIE4 fixup ranges:
  // - fixup_aie4_1-16: Small immediate relocations (R_AIE_1-16)
  // - fixup_aie4_17-24: Absolute relocations (R_AIE_17-24)
  // - fixup_aie4_25-32: PC-relative jalr/jar (R_AIE_25-32)
  // - fixup_aie4_33-40: PC-relative bar_cnd (R_AIE_33-40)
  // - fixup_aie4_41-48: Absolute split-field relocations (R_AIE_41-48)
  // - fixup_aie4_49-56: PC-relative zero-overhead loop (R_AIE_49-56)
  // - fixup_aie4_57-68: Data memory relocations (R_AIE_57-68)
  if (AIEMCFixupKinds::isTargetFixup(Kind)) {
    unsigned RelocType = Kind - AIE4::fixup_aie4_1 + ELF::R_AIE_1;

    // Verify consistency: All PC-relative fixups should have IsPCRel=true
    // PC-relative ranges: R_AIE_25-40 (jalr/jar and bar_cnd) and R_AIE_49-56
    // (zloop)
    bool IsPCRelReloc =
        (RelocType >= ELF::R_AIE_25 && RelocType <= ELF::R_AIE_40) ||
        (RelocType >= ELF::R_AIE_49 && RelocType <= ELF::R_AIE_56);
    assert((IsPCRelReloc == IsPCRel) &&
           "PC-relative flag mismatch: fixup and relocation type inconsistent");

    return RelocType;
  }

  // Conversely, the other fixups (targeting data memory words) must be handled
  // manually below:
  switch (unsigned(Kind)) {
  default:
    dbgs() << "Fixup Kind: " << Kind << "\n";
    llvm_unreachable("invalid fixup kind!");
  case llvm::FK_Data_4:
    return ELF::R_AIE_57;
  }
}

unsigned AIEELFObjectWriter::getRelocType(const MCFixup &Fixup,
                                          const MCValue &Target,
                                          bool IsPCRel) const {
  // NOTE: There are no pc-relative calls in AIE1/AIE2/AIE2P, so the value of
  // IsPCRel isn't relevant for those architectures.
  // AIE4 supports PC-relative relocations for branches, calls, and loops:
  //   - R_AIE_25-32: PC-relative jalr/jar instructions
  //   - R_AIE_33-40: PC-relative bar_cnd (barrier conditional) instructions
  //   - R_AIE_49-56: PC-relative zero-overhead loop (ls_wm, le_wm) instructions
  // The IsPCRel flag is used to distinguish between absolute and PC-relative
  // relocations when they use the same instruction field layout.
  if (TargetTriple.getArch() == Triple::aie)
    return getRelocTypeAIE1(Fixup);
  if (TargetTriple.getArch() == Triple::aie2)
    return getRelocTypeAIE2(Fixup);
  if (TargetTriple.getArch() == Triple::aie2p)
    return getRelocTypeAIE2P(Fixup);
  if (TargetTriple.getArch() == Triple::aie2ps)
    return getRelocTypeAIE2PS(Fixup);
  if (TargetTriple.getArch() == Triple::aie4)
    return getRelocTypeAIE4(Fixup, IsPCRel);
  llvm_unreachable("Unsupported Relocations for other AIE version");
}

std::unique_ptr<MCObjectTargetWriter>
llvm::createAIEELFObjectWriter(uint8_t OSABI, Triple TargetTriple) {
  return std::make_unique<AIEELFObjectWriter>(OSABI, TargetTriple);
}
