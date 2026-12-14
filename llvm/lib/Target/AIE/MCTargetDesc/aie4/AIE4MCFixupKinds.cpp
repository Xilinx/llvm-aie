//===---- AIE4MCFixupKinds.cpp - AIE4 Specific Fixup Entries ---*- C++ -*-===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2025-2026 Advanced Micro Devices, Inc. or its affiliates
//
//===---------------------------------------------------------------------===//

#include "AIE4MCFixupKinds.h"
#include "AIEMCTargetDesc.h"
#include "llvm/BinaryFormat/ELF.h"
#include "llvm/Support/Debug.h"
#include "llvm/Support/ErrorHandling.h"
#include "llvm/Support/raw_ostream.h"
#include <vector>

using namespace llvm;

// Need to get instruction opcodes for PC-relative detection
#define GET_INSTRINFO_ENUM
#include "AIE4GenInstrInfo.inc"

// Enum to identify which PC-relative fixup range to use
enum class PCRelType {
  None,    // Not PC-relative
  JalrJar, // PC-relative jalr/jar: fixups 25-32
  BarCnd,  // PC-relative bar_cnd: fixups 33-40 (has different field layout)
  ZOL      // PC-relative zero-overhead loop: fixups 49-56
};

// AIE4 PC-relative instruction detection
// Returns which type of PC-relative fixup this instruction should use
static PCRelType getAIE4PCRelType(unsigned Opcode) {
  switch (Opcode) {
  // PC-relative jump instructions.
  case AIE4::JL_lng_jumpr_link_imm: // jl pc[#offset]
  case AIE4::J_lng_jumpr_imm:       // j pc[#offset]
  case AIE4::JZ_lng_jumprc_imm:     // jz reg, pc[#offset]
  case AIE4::JNZ_lng_jumprc_imm:    // jnz reg, pc[#offset]
    return PCRelType::JalrJar;

  default:
    return PCRelType::None;
  }
}

// This array lists the ambiguous cases of the ISA where signedness is
// important. It should record all the relocatable instructions that need
// disambiguation when choosing a particular fixup/relocation. For AIE1, there
// are only 2 instructions (3 opcodes) of this kind.
// All of the others relocatable instructions are automatically considered as
// (FixupFlag::)Unconstrained when calling getInstrFieldSignedness().
const static std::map<unsigned, FixupFlag> AIE4InstrFixupFlags = {};

#define AIE4_CUSTOM_FIXUP_KINDS
#define GET_MCFIXUPKINDS_IMPLEM
#include "FixupInfo/AIE4FixupInfo.inc"

// Override for AIE4 to handle PC-relative fixup selection
namespace llvm {
class AIE4MCFixupKinds : public AIEMCFixupKinds {
public:
  using AIEMCFixupKinds::AIEMCFixupKinds;

  bool isPCRelFixup(MCFixupKind Kind) const override {
    if (!isTargetFixup(Kind))
      return false;
    unsigned FixupNum = Kind - AIE4::fixup_aie4_1 + 1;
    // jalr/jar and bar_cnd (25-40), and zero-overhead loops (49-56).
    return (FixupNum >= 25 && FixupNum <= 40) ||
           (FixupNum >= 49 && FixupNum <= 56);
  }

  MCFixupKind findFixupfromFixupFields(
      const MCInst &Inst, unsigned FormatSize,
      const SmallVector<FixupField> &Fields) const override {
    // First, get the base result from the parent class
    MCFixupKind BaseFixup =
        AIEMCFixupKinds::findFixupfromFixupFields(Inst, FormatSize, Fields);

    // For AIE4 PC-relative instructions, we need to map absolute fixups (17-24)
    // to their PC-relative counterparts (25-32 for jalr/jar, 49-56 for zloop)
    // These relocations have identical field layout.
    PCRelType PCRelTy = getAIE4PCRelType(Inst.getOpcode());
    if (PCRelTy != PCRelType::None) {
      unsigned BaseReloc = BaseFixup - AIE4::fixup_aie4_1 + ELF::R_AIE_1;

      // If we got an absolute fixup (17-24), convert to appropriate PC-relative
      // fixup
      if (BaseReloc >= ELF::R_AIE_17 && BaseReloc <= ELF::R_AIE_24) {
        unsigned Offset = BaseReloc - ELF::R_AIE_17; // 0-7 within the range

        switch (PCRelTy) {
        case PCRelType::JalrJar:
          // Map R_AIE_17-24 → R_AIE_25-32
          BaseReloc = ELF::R_AIE_25 + Offset;
          break;
        case PCRelType::ZOL:
          // Map R_AIE_17-24 → R_AIE_49-56
          BaseReloc = ELF::R_AIE_49 + Offset;
          break;
        case PCRelType::BarCnd:
          // bar_cnd instructions use different field layouts, so they'll
          // naturally get fixup_aie4_33-40 without conversion.
          break;
        case PCRelType::None:
          break;
        }

        return MCFixupKind(BaseReloc - ELF::R_AIE_1 + AIE4::fixup_aie4_1);
      }
    }

    return BaseFixup;
  }
};

// Provide the factory function that returns our custom subclass
std::unique_ptr<AIEMCFixupKinds> createAIE4MCFixupKinds() {
  return std::make_unique<AIE4MCFixupKinds>(
      AIE4FixupFieldsInfos, AIE4FixupFieldsMapper, AIE4FixupFormatSize,
      AIE4FixupFlagMap, AIE4InstrFixupFlags);
}
} // namespace llvm
