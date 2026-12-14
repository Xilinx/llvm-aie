//===- AIE.cpp ------------------------------------------------------------===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2023-2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//

#include "InputFiles.h"
#include "Target.h"
#include "llvm/MC/AIERelocationPatch.h"
#include "llvm/Support/ErrorHandling.h"

using namespace llvm;
using namespace llvm::object;
using namespace llvm::support::endian;
using namespace llvm::ELF;
using namespace lld;
using namespace lld::elf;

namespace {

// This is vector of NOP instructions of sizes from 1 to 8 bytes.  The
// appropriately sized instructions are used to fill the gaps between sections
// which are executed during fall through.
static const std::vector<std::vector<uint8_t>> nopInstructions = {
    {0x00},
    {0x01, 0x00},
    {0x01, 0x00, 0x00},
    {0x01, 0x00, 0x01, 0x00},
    {0x01, 0x00, 0x01, 0x00, 0x00},
    {0x01, 0x00, 0x01, 0x00, 0x01, 0x00},
    {0x01, 0x00, 0x01, 0x00, 0x01, 0x00, 0x00},
    {0x01, 0x00, 0x01, 0x00, 0x01, 0x00, 0x01, 0x00}};

class AIETarget final : public TargetInfo {
public:
  AIETarget(Ctx &ctx);
  uint32_t calcEFlags() const override;
  RelExpr getRelExpr(RelType Type, const Symbol &S,
                     const uint8_t *Loc) const override;
  void relocate(uint8_t *Loc, const Relocation &rel, uint64_t Val) const override;

private:
  void relocateAIE1(uint8_t *Loc, const Relocation &rel, uint64_t Val) const;
  void relocateAIE2(uint8_t *Loc, const Relocation &rel, uint64_t Val) const;
  void relocateAIE2P(uint8_t *Loc, const Relocation &rel, uint64_t Val) const;
  void relocateAIE2PS(uint8_t *Loc, const Relocation &rel, uint64_t Val) const;
  void relocateAIE4(uint8_t *Loc, const Relocation &rel, uint64_t Val) const;
};

} // end anonymous namespace

AIETarget::AIETarget(Ctx &ctx) : TargetInfo(ctx) {
  // FIXME: How do we represent this?
  // noneRel = R_AIE_NONE;

  // AIE link scripts and linker tests use address zero by default.
  defaultImageBase = 0;
  symbolicRel = -1;
  // Relocation type 0 is a real AIE relocation (R_AIE_0), not a dynamic one.
  iRelSymbolicRel = -1;
  nopInstrs = nopInstructions;
}

static uint32_t getEFlags(InputFile *F) {
  return cast<ObjFile<ELF32LE>>(F)->getObj().getHeader().e_flags;
}

uint32_t AIETarget::calcEFlags() const {
  assert(!ctx.objectFiles.empty());

  uint32_t Target = getEFlags(ctx.objectFiles.front());
  return Target;
}

RelExpr AIETarget::getRelExpr(const RelType Type, const Symbol &S,
                              const uint8_t *Loc) const {
  // Get architecture version from EFlags
  unsigned Arch = calcEFlags() & 0x7;

  // AIE4 PC-relative relocations
  if (Arch == 6) { // AIE4
    switch (Type) {
    case 25: // R_AIE_25: PC-relative in iword[32] @165
    case 26: // R_AIE_26: PC-relative in iword[8] @5
    case 27: // R_AIE_27: PC-relative in iword[10] @30
    case 28: // R_AIE_28: PC-relative in iword[12] @48
    case 29: // R_AIE_29: PC-relative in iword[14] @29
    case 30: // R_AIE_30: PC-relative in iword[16] @29
    case 31: // R_AIE_31: PC-relative in iword[18] @29
    case 32: // R_AIE_32: PC-relative in iword[20] @69
    case 33: // R_AIE_33: PC-relative bar_cnd in iword[32] @170
    case 34: // R_AIE_34: PC-relative bar_cnd in iword[8] @10
    case 35: // R_AIE_35: PC-relative bar_cnd in iword[10] @35
    case 36: // R_AIE_36: PC-relative bar_cnd in iword[12] @53
    case 37: // R_AIE_37: PC-relative bar_cnd in iword[14] @34
    case 38: // R_AIE_38: PC-relative bar_cnd in iword[16] @34
    case 39: // R_AIE_39: PC-relative bar_cnd in iword[18] @34
    case 40: // R_AIE_40: PC-relative bar_cnd in iword[20] @74
    // PC-relative relocations (49-56): zero-overhead loop (ls_wm, le_wm)
    case 49: // R_AIE_49: PC-relative zloop in iword[32] @165
    case 50: // R_AIE_50: PC-relative zloop in iword[8] @5
    case 51: // R_AIE_51: PC-relative zloop in iword[10] @30
    case 52: // R_AIE_52: PC-relative zloop in iword[12] @48
    case 53: // R_AIE_53: PC-relative zloop in iword[14] @29
    case 54: // R_AIE_54: PC-relative zloop in iword[16] @29
    case 55: // R_AIE_55: PC-relative zloop in iword[18] @29
    case 56: // R_AIE_56: PC-relative zloop in iword[20] @69
      return R_PC;
    default:
      break;
    }
  }

  switch (Type) {
  default:
    return R_ABS;
  }
}

static void patch4bytes(uint8_t *Loc, const uint64_t V, uint32_t Begin,
                        uint32_t End, uint32_t Pos) {
  ::llvm::AIE::patchNBytes(4, Loc, V, Begin, End, Pos);
}

static void patch6bytes(uint8_t *Loc, const uint64_t V, uint32_t Begin,
                        uint32_t End, uint32_t Pos) {
  ::llvm::AIE::patchNBytes(6, Loc, V, Begin, End, Pos);
}

static void patch8bytes(uint8_t *Loc, const uint64_t V, uint32_t Begin,
                        uint32_t End, uint32_t Pos) {
  ::llvm::AIE::patchNBytes(8, Loc, V, Begin, End, Pos);
}

static void patch10bytes(uint8_t *Loc, const uint64_t V, uint32_t Begin,
                         uint32_t End, uint32_t Pos) {
  ::llvm::AIE::patchNBytes(10, Loc, V, Begin, End, Pos);
}

static void patch12bytes(uint8_t *Loc, const uint64_t V, uint32_t Begin,
                         uint32_t End, uint32_t Pos) {
  ::llvm::AIE::patchNBytes(12, Loc, V, Begin, End, Pos);
}

static void patch14bytes(uint8_t *Loc, const uint64_t V, uint32_t Begin,
                         uint32_t End, uint32_t Pos) {
  ::llvm::AIE::patchNBytes(14, Loc, V, Begin, End, Pos);
}

static void patch16bytes(uint8_t *Loc, const uint64_t V, uint32_t Begin,
                         uint32_t End, uint32_t Pos) {
  ::llvm::AIE::patchNBytes(16, Loc, V, Begin, End, Pos);
}

static void patch18bytes(uint8_t *Loc, const uint64_t V, uint32_t Begin,
                         uint32_t End, uint32_t Pos) {
  ::llvm::AIE::patchNBytes(18, Loc, V, Begin, End, Pos);
}

static void patch20bytes(uint8_t *Loc, const uint64_t V, uint32_t Begin,
                         uint32_t End, uint32_t Pos) {
  ::llvm::AIE::patchNBytes(20, Loc, V, Begin, End, Pos);
}

static void patch32bytes(uint8_t *Loc, const uint64_t V, uint32_t Begin,
                         uint32_t End, uint32_t Pos) {
  ::llvm::AIE::patchNBytes(32, Loc, V, Begin, End, Pos);
}

void AIETarget::relocateAIE1(uint8_t *Loc, const Relocation &rel,
                             uint64_t Val) const {
  if (errorHandler().verbose)
        lld::outs() << "Relocation expr=" << rel.expr << " " << rel.type << "@"
                    << getErrorLoc(ctx, Loc) << "\n";

  // Relocation applied to debug_info
  if (rel.expr == R_NONE) {
        checkUInt(ctx, Loc, Val, 20, rel);
        patch4bytes(Loc, Val, 19, 0, 12);
        return;
  }

  switch (rel.type) {
    // Most relocations are implemented in a file which is
    // automatically generated from the processor description.
#include "AIE_rela.inc"

      //72 : (symbol_addr_AR  + addend )  :  addr [19..0]@0 in w08[4]      // with default addend 0
      //73 : (symbol_addr_AR  + addend )  :  addr [19..0]@0 in w32[1]      // with default addend 0
  case 72:
  case 73:
    checkUInt(ctx, Loc, Val, 20, rel);
    patch4bytes(Loc, Val, 19, 0, 12);
    return;
    // 74 : (symbol_addr_AR  + addend )  :  t01u [0..0]@0 in w08[4]      //
    // with default addend 0 75 : (symbol_addr_AR  + addend )  :  t01u
    // [0..0]@0 in w32[1]      // with default addend 0
  case 74:
  case 75:
    checkUInt(ctx, Loc, Val, 1, rel);
    patch4bytes(Loc, Val, 0, 0, 31);
    return;

  default:
    error(getErrorLoc(ctx, Loc) +
          "unimplemented relocation: " + toStr(ctx, rel.type));
    return;
  }
}

void AIETarget::relocateAIE2(uint8_t *Loc, const Relocation &rel,
                             uint64_t Val) const {
  if (errorHandler().verbose)
    lld::outs() << "Relocation expr=" << rel.expr << " " << rel.type << "@"
                << getErrorLoc(ctx, Loc) << "\n";

  // Relocation applied to debug_info
  if (rel.expr == R_NONE) {
    checkUInt(ctx, Loc, Val, 20, rel);
    patch4bytes(Loc, Val, 19, 0, 12);
    return;
  }

  switch (rel.type) {
    // Most relocations are implemented in a file which is
    // automatically generated from the processor description.
#include "AIE2_rela.inc"

    // 50 : (symbol_addr_AR  + addend )  :  addr [19..0]@0 in w08[4]      //
    // with default addend 0 52 : (symbol_addr_AR  + addend )  :  addr [19..0]@0
    // in w32[1]      // with default addend 0
  case 50:
  case 52:
    checkUInt(ctx, Loc, Val, 20, rel);
    patch4bytes(Loc, Val, 19, 0, 12);
    return;
    // 51 : (symbol_addr_AR  + addend )  :  w32 [31..0]@0 in w08[4]      // with
    // default addend 0 53 : (symbol_addr_AR  + addend )  :  w32 [31..0]@0 in
    // w32[1]      // with default addend 0
  case 51:
  case 53:
    checkUInt(ctx, Loc, Val, 32, rel);
    patch4bytes(Loc, Val, 31, 0, 0);
    return;

  default:
    error(getErrorLoc(ctx, Loc) +
          "unimplemented relocation: " + toStr(ctx, rel.type));
    return;
  }
}

void AIETarget::relocateAIE2P(uint8_t *Loc, const Relocation &rel,
                              uint64_t Val) const {
  if (errorHandler().verbose)
    lld::outs() << "Relocation expr=" << rel.expr << " " << rel.type << "@"
                << getErrorLoc(ctx, Loc) << "\n";

  // Relocation applied to debug_info
  if (rel.expr == R_NONE) {
    checkUInt(ctx, Loc, Val, 20, rel);
    patch4bytes(Loc, Val, 19, 0, 12);
    return;
  }

  switch (rel.type) {
    // Most relocations are implemented in a file which is
    // automatically generated from the processor description.
#include "AIE2P_rela.inc"
  // 62: (symbol_addr_AR  + addend )  :  addr [19..0]@0 in w8[4]
  // 64: (symbol_addr_AR  + addend )  :  addr [19..0]@0 in w32[1]
  // with default addend 0
  case 62:
  case 64:
    checkUInt(ctx, Loc, Val, 20, rel);
    patch4bytes(Loc, Val, 19, 0, 12);
    return;
  // 63 : (symbol_addr_AR  + addend )  :  w32 [31..0]@0 in w8[4]
  // 65 : (symbol_addr_AR  + addend )  :  w32 [31..0]@0 in w32[1]
  // with default addend 0
  case 63:
  case 65:
    checkUInt(ctx, Loc, Val, 32, rel);
    patch4bytes(Loc, Val, 31, 0, 0);
    return;
  default:
    error(getErrorLoc(ctx, Loc) +
          "unimplemented relocation: " + toStr(ctx, rel.type));
    return;
  }
}

void AIETarget::relocateAIE4(uint8_t *Loc, const Relocation &rel,
                             uint64_t Val) const {
  if (errorHandler().verbose)
    lld::outs() << "Relocation expr=" << rel.expr << " " << rel.type << "@"
                << getErrorLoc(ctx, Loc) << "\n";

  // Relocation applied to debug_info
  if (rel.expr == R_NONE) {
    checkUInt(ctx, Loc, Val, 20, rel);
    patch4bytes(Loc, Val, 19, 0, 12);
    return;
  }

  switch (rel.type) {
    // Most relocations are implemented in a file which is
    // automatically generated from the processor description.
#include "AIE4_rela.inc"
  // 57 : (symbol_addr_AR  + addend )  :  addr [19..0]@0 in w8[4]
  // 59 : (symbol_addr_AR  + addend )  :  addr [19..0]@0 in tm_byte[4]
  // 61 : (symbol_addr_AR  + addend )  :  addr [19..0]@0 in w32[1]
  // with default addend 0
  case 57:
  case 59:
  case 61:
    checkUInt(ctx, Loc, Val, 20, rel);
    patch4bytes(Loc, Val, 19, 0, 12);
    return;
  // 58 : (symbol_addr_AR  + addend )  :  w32 [31..0]@0 in w8[4]
  // 60 : (symbol_addr_AR  + addend )  :  w32 [31..0]@0 in tm_byte[4]
  // 62 : (symbol_addr_AR  + addend )  :  w32 [31..0]@0 in w32[1]
  // with default addend 0
  case 58:
  case 60:
  case 62:
    checkUInt(ctx, Loc, Val, 32, rel);
    patch4bytes(Loc, Val, 31, 0, 0);
    return;
  // 63 : (symbol_addr_AR  + addend )  :  u5 [4..0]@0 in w8[4]
  // 64 : (symbol_addr_AR  + addend )  :  u5 [4..0]@0 in tm_byte[4]
  // 65 : (symbol_addr_AR  + addend )  :  u5 [4..0]@0 in w32[1]
  // with default addend 0
  case 63:
  case 64:
  case 65:
    checkUInt(ctx, Loc, Val, 5, rel);
    patch4bytes(Loc, Val, 4, 0, 27);
    return;
  // 66 : (symbol_addr_AR  + addend )  :  u1 [0..0]@0 in w8[4]
  // 67 : (symbol_addr_AR  + addend )  :  u1 [0..0]@0 in tm_byte[4]
  // 68 : (symbol_addr_AR  + addend )  :  u1 [0..0]@0 in w32[1]
  // with default addend 0
  case 66:
  case 67:
  case 68:
    checkUInt(ctx, Loc, Val, 1, rel);
    patch4bytes(Loc, Val, 0, 0, 31);
    return;
  default:
    error(getErrorLoc(ctx, Loc) +
          "unimplemented relocation: " + toStr(ctx, rel.type));
    return;
  }
}

void AIETarget::relocateAIE2PS(uint8_t *Loc, const Relocation &rel,
                               uint64_t Val) const {
  if (errorHandler().verbose)
    lld::outs() << "Relocation expr=" << rel.expr << " " << rel.type << "@"
                << getErrorLoc(ctx, Loc) << "\n";

  // Relocation applied to debug_info
  if (rel.expr == R_NONE) {
    checkUInt(ctx, Loc, Val, 20, rel);
    patch4bytes(Loc, Val, 19, 0, 12);
    return;
  }

  switch (rel.type) {
    // Most relocations are implemented in a file which is
    // automatically generated from the processor description.
#include "AIE2PS_rela.inc"
  // 135 : (symbol_addr_AR  + addend )  :  addr [19..0]@0 in w8[4]
  // 137 : (symbol_addr_AR  + addend )  :  addr [19..0]@0 in tm_byte[4]
  // with default addend 0
  case 135:
  case 137:
    checkUInt(ctx, Loc, Val, 20, rel);
    patch4bytes(Loc, Val, 19, 0, 12);
    return;
  // 136 : (symbol_addr_AR  + addend )  :  w32 [31..0]@0 in w8[4]
  // 138 : (symbol_addr_AR  + addend )  :  w32 [31..0]@0 in tm_byte[4]
  // with default addend 0
  case 136:
  case 138:
    checkUInt(ctx, Loc, Val, 32, rel);
    patch4bytes(Loc, Val, 31, 0, 0);
    return;
  default:
    error(getErrorLoc(ctx, Loc) +
          "unimplemented relocation: " + toStr(ctx, rel.type));
    return;
  }
}

void AIETarget::relocate(uint8_t *Loc, const Relocation &rel,
                         uint64_t Val) const {
  unsigned Arch = calcEFlags() & 0x7;
  switch (Arch) {
  case 0:
    // Backward compatible with not setting arch flags.
  case 1:
    relocateAIE1(Loc, rel, Val);
    break;
  case 2:
    relocateAIE2(Loc, rel, Val);
    break;
  case 3:
    relocateAIE2P(Loc, rel, Val);
    break;
  case 4:
    relocateAIE2PS(Loc, rel, Val);
    break;
  case 6:
    relocateAIE4(Loc, rel, Val);
    break;
  default:
    llvm_unreachable("Unknown AIE version in EFLAGS");
  }
}

void elf::setAIETargetInfo(Ctx &ctx) { ctx.target.reset(new AIETarget(ctx)); }
