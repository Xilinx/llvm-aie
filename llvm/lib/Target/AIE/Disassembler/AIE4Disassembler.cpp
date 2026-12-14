//===-- AIE4Disassembler.cpp - Disassembler for AIE4 -------------------===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2025 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//
//
// This file implements the AIE4Disassembler class.
//
//===----------------------------------------------------------------------===//

#include "AIEBaseDisassembler.h"
#include "AIEDisassemblerPP.h"
#include "MCTargetDesc/aie4/AIE4MCTargetDesc.h"
#include "aie4/AIE4RegisterInfo.h"
#include "llvm/MC/MCDecoder.h"
#include "llvm/MC/MCDecoderOps.h"
#include "llvm/MC/MCDisassembler/MCDisassembler.h"
#include "llvm/MC/MCInst.h"
#include "llvm/MC/MCSubtargetInfo.h"
#include "llvm/MC/TargetRegistry.h"
#include "llvm/Support/Format.h"

using namespace llvm;

#define DEBUG_TYPE "aie4-disassembler"

using namespace AIE4;

typedef MCDisassembler::DecodeStatus DecodeStatus;

namespace {
class AIE4Disassembler : public MCDisassembler {

public:
  AIE4Disassembler(const MCSubtargetInfo &STI, MCContext &Ctx)
      : MCDisassembler(STI, Ctx) {}

  DecodeStatus getInstruction(MCInst &Instr, uint64_t &Size,
                              ArrayRef<uint8_t> Bytes, uint64_t Address,
                              raw_ostream &CStream) const override;
};
} // end anonymous namespace

MCDisassembler *createAIE4Disassembler(const Target &T,
                                       const MCSubtargetInfo &STI,
                                       MCContext &Ctx) {
  return new AIE4Disassembler(STI, Ctx);
}

#include "AIE4GenDecoderMethods.h"

#include "AIE4Disassembler.inc"

// Manually written decoder tables for the merged accumulator register classes
static const unsigned eBMDecoderTable[] = {
    bmall0,  bmbll0,  bmalh0,  bmblh0,  bmahl0,  bmbhl0,  bmahh0,  bmbhh0,
    bmall1,  bmbll1,  bmalh1,  bmblh1,  bmahl1,  bmbhl1,  bmahh1,  bmbhh1,
    bmall2,  bmbll2,  bmalh2,  bmblh2,  bmahl2,  bmbhl2,  bmahh2,  bmbhh2,
    bmall3,  bmbll3,  bmalh3,  bmblh3,  bmahl3,  bmbhl3,  bmahh3,  bmbhh3,
    bmall4,  bmbll4,  bmalh4,  bmblh4,  bmahl4,  bmbhl4,  bmahh4,  bmbhh4,
    bmall5,  bmbll5,  bmalh5,  bmblh5,  bmahl5,  bmbhl5,  bmahh5,  bmbhh5,
    bmall6,  bmbll6,  bmalh6,  bmblh6,  bmahl6,  bmbhl6,  bmahh6,  bmbhh6,
    bmall7,  bmbll7,  bmalh7,  bmblh7,  bmahl7,  bmbhl7,  bmahh7,  bmbhh7,
    bmall8,  bmbll8,  bmalh8,  bmblh8,  bmahl8,  bmbhl8,  bmahh8,  bmbhh8,
    bmall9,  bmbll9,  bmalh9,  bmblh9,  bmahl9,  bmbhl9,  bmahh9,  bmbhh9,
    bmall10, bmbll10, bmalh10, bmblh10, bmahl10, bmbhl10, bmahh10, bmbhh10,
    bmall11, bmbll11, bmalh11, bmblh11, bmahl11, bmbhl11, bmahh11, bmbhh11,
    bmall12, bmbll12, bmalh12, bmblh12, bmahl12, bmbhl12, bmahh12, bmbhh12,
    bmall13, bmbll13, bmalh13, bmblh13, bmahl13, bmbhl13, bmahh13, bmbhh13,
    bmall14, bmbll14, bmalh14, bmblh14, bmahl14, bmbhl14, bmahh14, bmbhh14,
    bmall15, bmbll15, bmalh15, bmblh15, bmahl15, bmbhl15, bmahh15, bmbhh15,
    bmall16, bmbll16, bmalh16, bmblh16, bmahl16, bmbhl16, bmahh16, bmbhh16,
    bmall17, bmbll17, bmalh17, bmblh17, bmahl17, bmbhl17, bmahh17, bmbhh17,
    bmall18, bmbll18, bmalh18, bmblh18, bmahl18, bmbhl18, bmahh18, bmbhh18,
    bmall19, bmbll19, bmalh19, bmblh19, bmahl19, bmbhl19, bmahh19, bmbhh19,
    bmall20, bmbll20, bmalh20, bmblh20, bmahl20, bmbhl20, bmahh20, bmbhh20,
    bmall21, bmbll21, bmalh21, bmblh21, bmahl21, bmbhl21, bmahh21, bmbhh21,
    bmall22, bmbll22, bmalh22, bmblh22, bmahl22, bmbhl22, bmahh22, bmbhh22,
    bmall23, bmbll23, bmalh23, bmblh23, bmahl23, bmbhl23, bmahh23, bmbhh23,
    bmall24, bmbll24, bmalh24, bmblh24, bmahl24, bmbhl24, bmahh24, bmbhh24,
    bmall25, bmbll25, bmalh25, bmblh25, bmahl25, bmbhl25, bmahh25, bmbhh25,
    bmall26, bmbll26, bmalh26, bmblh26, bmahl26, bmbhl26, bmahh26, bmbhh26,
    bmall27, bmbll27, bmalh27, bmblh27, bmahl27, bmbhl27, bmahh27, bmbhh27,
    bmall28, bmbll28, bmalh28, bmblh28, bmahl28, bmbhl28, bmahh28, bmbhh28,
    bmall29, bmbll29, bmalh29, bmblh29, bmahl29, bmbhl29, bmahh29, bmbhh29,
    bmall30, bmbll30, bmalh30, bmblh30, bmahl30, bmbhl30, bmahh30, bmbhh30,
    bmall31, bmbll31, bmalh31, bmblh31, bmahl31, bmbhl31, bmahh31, bmbhh31};
TABLEBASEDDECODER(eBM)

static const unsigned eCMDecoderTable[] = {
    cmal0,  cmbl0,  cmah0,  cmbh0,  cmal1,  cmbl1,  cmah1,  cmbh1,  cmal2,
    cmbl2,  cmah2,  cmbh2,  cmal3,  cmbl3,  cmah3,  cmbh3,  cmal4,  cmbl4,
    cmah4,  cmbh4,  cmal5,  cmbl5,  cmah5,  cmbh5,  cmal6,  cmbl6,  cmah6,
    cmbh6,  cmal7,  cmbl7,  cmah7,  cmbh7,  cmal8,  cmbl8,  cmah8,  cmbh8,
    cmal9,  cmbl9,  cmah9,  cmbh9,  cmal10, cmbl10, cmah10, cmbh10, cmal11,
    cmbl11, cmah11, cmbh11, cmal12, cmbl12, cmah12, cmbh12, cmal13, cmbl13,
    cmah13, cmbh13, cmal14, cmbl14, cmah14, cmbh14, cmal15, cmbl15, cmah15,
    cmbh15, cmal16, cmbl16, cmah16, cmbh16, cmal17, cmbl17, cmah17, cmbh17,
    cmal18, cmbl18, cmah18, cmbh18, cmal19, cmbl19, cmah19, cmbh19, cmal20,
    cmbl20, cmah20, cmbh20, cmal21, cmbl21, cmah21, cmbh21, cmal22, cmbl22,
    cmah22, cmbh22, cmal23, cmbl23, cmah23, cmbh23, cmal24, cmbl24, cmah24,
    cmbh24, cmal25, cmbl25, cmah25, cmbh25, cmal26, cmbl26, cmah26, cmbh26,
    cmal27, cmbl27, cmah27, cmbh27, cmal28, cmbl28, cmah28, cmbh28, cmal29,
    cmbl29, cmah29, cmbh29, cmal30, cmbl30, cmah30, cmbh30, cmal31, cmbl31,
    cmah31, cmbh31};
TABLEBASEDDECODER(eCM)

static const unsigned eDMDecoderTable[] = {
    dma0,  dmb0,  dma1,  dmb1,  dma2,  dmb2,  dma3,  dmb3,  dma4,  dmb4,  dma5,
    dmb5,  dma6,  dmb6,  dma7,  dmb7,  dma8,  dmb8,  dma9,  dmb9,  dma10, dmb10,
    dma11, dmb11, dma12, dmb12, dma13, dmb13, dma14, dmb14, dma15, dmb15, dma16,
    dmb16, dma17, dmb17, dma18, dmb18, dma19, dmb19, dma20, dmb20, dma21, dmb21,
    dma22, dmb22, dma23, dmb23, dma24, dmb24, dma25, dmb25, dma26, dmb26, dma27,
    dmb27, dma28, dmb28, dma29, dmb29, dma30, dmb30, dma31, dmb31};
TABLEBASEDDECODER(eDM)

static const unsigned eBMClassDecoderTable[] = {bmall, bmbll, bmalh, bmblh,
                                                bmahl, bmbhl, bmahh, bmbhh};
TABLEBASEDDECODER(eBMClass)

static const unsigned eCMClassDecoderTable[] = {cmal, cmbl, cmah, cmbh};
TABLEBASEDDECODER(eCMClass)

static const unsigned eDMClassDecoderTable[] = {dma, dmb};
TABLEBASEDDECODER(eDMClass)

namespace {
SLOTDECODERDecl(Lda);
SLOTDECODERDecl(Ldb);
SLOTDECODERDecl(Alu);
SLOTDECODERDecl(St);
SLOTDECODERDecl(Mv);
SLOTDECODERDecl(Vec1);
SLOTDECODERDecl(Vec2);
SLOTDECODERDecl(Lng);
SLOTDECODERDecl(Nop);
} // namespace

using namespace llvm::MCD;
#include "AIE4GenDisassemblerTables.inc"

#include "AIE4GenDecoderMethods.inc"

namespace {
/// Slot decoders
template <typename InsnType>
DecodeStatus decodeAIE4Slot(const uint8_t *DecoderTable, MCInst &Inst,
                            InsnType &Imm, int64_t Address,
                            const MCDisassembler *Decoder) {
  MCInst *MCI = Decoder->getContext().createMCInst();
  DecodeStatus Result = decodeInstruction(DecoderTable, *MCI, Imm, Address,
                                          Decoder, Decoder->getSubtargetInfo());
  if (Result != MCDisassembler::Success) {
    MCI->clear();
  }
  Inst.addOperand(MCOperand::createInst(MCI));
  return MCDisassembler::Success;
}

template <typename InsnType>
DecodeStatus decodeNopSlot(MCInst &Inst, InsnType &Imm, int64_t Address,
                           const MCDisassembler *Decoder) {
  LLVM_DEBUG(dbgs() << "Decode Nop Instruction\n");
  return decodeAIE4Slot(DecoderTableNop16, Inst, Imm, Address, Decoder);
}

template <typename InsnType>
DecodeStatus decodeLdaSlot(MCInst &Inst, InsnType &Imm, int64_t Address,
                           const MCDisassembler *Decoder) {
  LLVM_DEBUG(dbgs() << "Decode Lda Instruction\n");
  return decodeAIE4Slot(DecoderTableLda32, Inst, Imm, Address, Decoder);
}

template <typename InsnType>
DecodeStatus decodeLdbSlot(MCInst &Inst, InsnType &Imm, int64_t Address,
                           const MCDisassembler *Decoder) {
  LLVM_DEBUG(dbgs() << "Decode Ldb Instruction\n");
  return decodeAIE4Slot(DecoderTableLdb32, Inst, Imm, Address, Decoder);
}

template <typename InsnType>
DecodeStatus decodeAluSlot(MCInst &Inst, InsnType &Imm, int64_t Address,
                           const MCDisassembler *Decoder) {
  LLVM_DEBUG(dbgs() << "Decode Alu Instruction\n");
  return decodeAIE4Slot(DecoderTableAlu32, Inst, Imm, Address, Decoder);
}

template <typename InsnType>
DecodeStatus decodeMvSlot(MCInst &Inst, InsnType &Imm, int64_t Address,
                          const MCDisassembler *Decoder) {
  LLVM_DEBUG(dbgs() << "Decode Mv Instruction\n");
  return decodeAIE4Slot(DecoderTableMv32, Inst, Imm, Address, Decoder);
}

template <typename InsnType>
DecodeStatus decodeStSlot(MCInst &Inst, InsnType &Imm, int64_t Address,
                          const MCDisassembler *Decoder) {
  LLVM_DEBUG(dbgs() << "Decode St Instruction\n");
  return decodeAIE4Slot(DecoderTableSt32, Inst, Imm, Address, Decoder);
}

template <typename InsnType>
DecodeStatus decodeVec1Slot(MCInst &Inst, InsnType &Imm, int64_t Address,
                            const MCDisassembler *Decoder) {
  LLVM_DEBUG(dbgs() << "Decode Vec1 Instruction\n");
  return decodeAIE4Slot(DecoderTableVec132, Inst, Imm, Address, Decoder);
}

template <typename InsnType>
DecodeStatus decodeVec2Slot(MCInst &Inst, InsnType &Imm, int64_t Address,
                            const MCDisassembler *Decoder) {
  LLVM_DEBUG(dbgs() << "Decode Vec2 Instruction\n");
  return decodeAIE4Slot(DecoderTableVec232, Inst, Imm, Address, Decoder);
}

template <typename InsnType>
DecodeStatus decodeLngSlot(MCInst &Inst, InsnType &Imm, int64_t Address,
                           const MCDisassembler *Decoder) {
  LLVM_DEBUG(dbgs() << "Decode Lng Instruction\n");
  return decodeAIE4Slot(DecoderTableLng64, Inst, Imm, Address, Decoder);
}

/// Interpret the code bits to determine the format size.
int formatSize(ArrayRef<uint8_t> Bytes) {
  switch (Bytes[0] & 0b11111) {
  default:
    break;
  case 0b00011:
  case 0b00111:
  case 0b01011:
  case 0b01111:
  case 0b10011:
  case 0b10111:
  case 0b11011:
  case 0b11111:
    return 32;
  case 0b00010:
  case 0b00110:
  case 0b01010:
  case 0b01110:
  case 0b10010:
  case 0b10110:
  case 0b11010:
  case 0b11110:
    return 20;
  case 0b01101:
  case 0b11101:
    return 18;
  case 0b01001:
  case 0b11001:
    return 16;
  case 0b00101:
  case 0b10101:
    return 14;
  case 0b00001:
  case 0b10001:
    return 12;
  case 0b01000:
  case 0b11000:
    return 10;
  case 0b00100:
  case 0b10100:
    return 8;
  case 0b00000:
  case 0b10000:
    return 6;
  case 0b11100:
    return 4;
  case 0b01100:
    return 2;
  }
  dbgs() << format("0x%08x", Bytes[0]) << "\n";
  report_fatal_error("Unknown Instruction in Disassembler");
  return -1;
}

} // namespace

DecodeStatus AIE4Disassembler::getInstruction(MCInst &MI, uint64_t &Size,
                                              ArrayRef<uint8_t> Bytes,
                                              uint64_t Address,
                                              raw_ostream &CS) const {
  Size = formatSize(Bytes);
  if (Bytes.size() < Size) {
    LLVM_DEBUG(dbgs() << "Disassembler failed with buffer overrun: "
                      << Bytes.size() << "<" << Size << "\n");
    Size = 0;
    return MCDisassembler::Fail;
  }

  // Calling the auto-generated decoder function.
  // For formats bigger than 64 bits we use APint.
  // Note that there are some nasty bits in the instruction decode
  // tables generated by tablegen if decoding more than 64 bits at
  // once. See: https://reviews.llvm.org/D52100
  // TLDR: The format size can be more than 64 bits, but any
  // field extracted from it should fit in a 64 bit type.
  // Since all stand-alone instructions fit in 64 bits, this is not a
  // problem.
  switch (Size) {
  case 2: {
    uint16_t Insn = support::endian::read16le(Bytes.data());
    LLVM_DEBUG(dbgs() << "Trying AIE16 table :\n");
    return decodeInstruction(DecoderTableFormats16, MI, Insn, Address, this,
                             STI);
  }
  case 4: {
    uint32_t Insn = support::endian::read32le(Bytes.data());
    LLVM_DEBUG(dbgs() << "Trying AIE32 table :\n";);
    return decodeInstruction(DecoderTableFormats32, MI, Insn, Address, this,
                             STI);
  }
  case 6: {
    uint64_t Low = support::endian::read32le(Bytes.data());
    uint64_t High = support::endian::read16le(Bytes.data() + 4);
    uint64_t Insn = (High << 32) | Low;
    LLVM_DEBUG(dbgs() << "Trying AIE48 table :\n";);
    return decodeInstruction(DecoderTableFormats48, MI, Insn, Address, this,
                             STI);
  }
  case 8: {
    uint64_t Insn = support::endian::read64le(Bytes.data());
    LLVM_DEBUG(dbgs() << "Trying AIE64 table :\n";);
    return decodeInstruction(DecoderTableFormats64, MI, Insn, Address, this,
                             STI);
  }
  case 10: {
    APInt Insn(96, support::endian::read16le(Bytes.data() + 8));
    Insn <<= 64;
    Insn |= support::endian::read64le(Bytes.data());
    LLVM_DEBUG(dbgs() << "Trying AIE80 table :\n");
    return decodeInstruction(DecoderTableFormats80, MI, Insn, Address, this,
                             STI);
  }
  case 12: {
    APInt Insn(96, support::endian::read32le(Bytes.data() + 8));
    Insn <<= 64;
    Insn |= support::endian::read64le(Bytes.data());
    LLVM_DEBUG(dbgs() << "Trying AIE96 table :\n");
    return decodeInstruction(DecoderTableFormats96, MI, Insn, Address, this,
                             STI);
  }
  case 14: {
    APInt Insn(112, support::endian::read16le(Bytes.data() + 12));
    Insn <<= 32;
    Insn |= support::endian::read32le(Bytes.data() + 8);
    Insn <<= 64;
    Insn |= support::endian::read64le(Bytes.data());
    LLVM_DEBUG(dbgs() << "Trying AIE112 table :\n");
    return decodeInstruction(DecoderTableFormats112, MI, Insn, Address, this,
                             STI);
  }
  case 16: {
    APInt Insn(128, support::endian::read64le(Bytes.data() + 8));
    Insn <<= 64;
    Insn |= support::endian::read64le(Bytes.data());
    LLVM_DEBUG(dbgs() << "Trying AIE128 table :\n");
    return decodeInstruction(DecoderTableFormats128, MI, Insn, Address, this,
                             STI);
  }
  case 18: {
    APInt Insn(144, support::endian::read16le(Bytes.data() + 16));
    Insn <<= 64;
    Insn |= support::endian::read64le(Bytes.data() + 8);
    Insn <<= 64;
    Insn |= support::endian::read64le(Bytes.data());
    LLVM_DEBUG(dbgs() << "Trying AIE144 table :\n");
    return decodeInstruction(DecoderTableFormats144, MI, Insn, Address, this,
                             STI);
  }
  case 20: {
    APInt Insn(160, support::endian::read32le(Bytes.data() + 16));
    Insn <<= 64;
    Insn |= support::endian::read64le(Bytes.data() + 8);
    Insn <<= 64;
    Insn |= support::endian::read64le(Bytes.data());
    LLVM_DEBUG(dbgs() << "Trying AIE160 table :\n");
    return decodeInstruction(DecoderTableFormats160, MI, Insn, Address, this,
                             STI);
  }
  case 32: {
    // Read 256-bit instruction as four 64-bit little-endian chunks
    APInt Insn(256,
               support::endian::read64le(Bytes.data() + 24)); // top 8 bytes
    Insn <<= 64;
    Insn |= support::endian::read64le(Bytes.data() + 16);
    Insn <<= 64;
    Insn |= support::endian::read64le(Bytes.data() + 8);
    Insn <<= 64;
    Insn |= support::endian::read64le(Bytes.data()); // lowest 8 bytes

    LLVM_DEBUG(dbgs() << "Trying AIE256 table :\n");
    return decodeInstruction(DecoderTableFormats256, MI, Insn, Address, this,
                             STI);
  }
  default:
    assert(false);
  }
  return MCDisassembler::Fail;
}
