//===-AIE4GenDecoderMethods.inc -----------------------------*- tablegen
//-*-===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2025 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//
//* Automatically generated file, do not edit! *

template <typename InsnType>
static DecodeStatus
DecodeLDA_2D_dml_lda_scalar_L(MCInst &MI, InsnType &Insn, uint64_t Address,
                              const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 4;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 10, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eLDecoderTable));
  Register dstReg = eLDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 17, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 17, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeLDA_2D_dms_lda_scalar(MCInst &MI, InsnType &Insn,
                                                uint64_t Address,
                                                const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 7;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 7, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(mLdaSclDecoderTable));
  Register dstReg = mLdaSclDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 17, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 17, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeLDA_2D(MCInst &MI, InsnType &Insn, uint64_t Address,
                                 const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 5;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 9, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(mRaDecoderTable));
  Register dstReg = mRaDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 17, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 17, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeLDA_3D_dml_lda_scalar_L(MCInst &MI, InsnType &Insn, uint64_t Address,
                              const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 4;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 10, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eLDecoderTable));
  Register dstReg = eLDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 17, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 17, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 17, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeLDA_3D_dms_lda_scalar(MCInst &MI, InsnType &Insn,
                                                uint64_t Address,
                                                const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 7;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 7, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(mLdaSclDecoderTable));
  Register dstReg = mLdaSclDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 17, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 17, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 17, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeLDA_3D(MCInst &MI, InsnType &Insn, uint64_t Address,
                                 const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 5;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 9, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(mRaDecoderTable));
  Register dstReg = mRaDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 17, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 17, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 17, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeLDA_TM_2D(MCInst &MI, InsnType &Insn,
                                    uint64_t Address,
                                    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 5;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 9, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(mRaDecoderTable));
  Register dstReg = mRaDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 17, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 17, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeLDA_TM_3D(MCInst &MI, InsnType &Insn,
                                    uint64_t Address,
                                    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 5;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 9, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(mRaDecoderTable));
  Register dstReg = mRaDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 17, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 17, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 17, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodePADDA_2D(MCInst &MI, InsnType &Insn, uint64_t Address,
                                   const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 17, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 17, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodePADDA_3D(MCInst &MI, InsnType &Insn, uint64_t Address,
                                   const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 17, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 17, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 17, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodePADDB_2D(MCInst &MI, InsnType &Insn, uint64_t Address,
                                   const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 10, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 13, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 10, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 13, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodePADDB_3D(MCInst &MI, InsnType &Insn, uint64_t Address,
                                   const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 10, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 13, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 13, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 10, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 13, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodePADDS_2D(MCInst &MI, InsnType &Insn, uint64_t Address,
                                   const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 13, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 16, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 13, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 16, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodePADDS_3D(MCInst &MI, InsnType &Insn, uint64_t Address,
                                   const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 13, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 16, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 16, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 13, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 16, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeST_2D_dml_sts_scalar(MCInst &MI, InsnType &Insn,
                                               uint64_t Address,
                                               const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 13, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 16, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  // --------------------- Ins ------------------------
  const unsigned srcRegRawNumBits = 4;
  unsigned srcRegRaw = fieldFromInstruction(Insn, 9, srcRegRawNumBits);
  static_assert((1 << srcRegRawNumBits) == std::size(eLDecoderTable));
  Register srcReg = eLDecoderTable[srcRegRaw];
  if (!srcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(srcReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 13, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 16, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeST_2D_dms_sts_scalar(MCInst &MI, InsnType &Insn,
                                               uint64_t Address,
                                               const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 13, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 16, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  // --------------------- Ins ------------------------
  const unsigned srcRegRawNumBits = 7;
  unsigned srcRegRaw = fieldFromInstruction(Insn, 6, srcRegRawNumBits);
  static_assert((1 << srcRegRawNumBits) == std::size(mSclStDecoderTable));
  Register srcReg = mSclStDecoderTable[srcRegRaw];
  if (!srcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(srcReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 13, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 16, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeST_2D(MCInst &MI, InsnType &Insn, uint64_t Address,
                                const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 17, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  // --------------------- Ins ------------------------
  const unsigned srcRegRawNumBits = 5;
  unsigned srcRegRaw = fieldFromInstruction(Insn, 9, srcRegRawNumBits);
  static_assert((1 << srcRegRawNumBits) == std::size(mRsDecoderTable));
  Register srcReg = mRsDecoderTable[srcRegRaw];
  if (!srcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(srcReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 17, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeST_3D_dml_sts_scalar(MCInst &MI, InsnType &Insn,
                                               uint64_t Address,
                                               const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 13, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 16, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 16, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  // --------------------- Ins ------------------------
  const unsigned srcRegRawNumBits = 4;
  unsigned srcRegRaw = fieldFromInstruction(Insn, 9, srcRegRawNumBits);
  static_assert((1 << srcRegRawNumBits) == std::size(eLDecoderTable));
  Register srcReg = eLDecoderTable[srcRegRaw];
  if (!srcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(srcReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 13, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 16, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeST_3D_dms_sts_scalar(MCInst &MI, InsnType &Insn,
                                               uint64_t Address,
                                               const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 13, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 16, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 16, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  // --------------------- Ins ------------------------
  const unsigned srcRegRawNumBits = 7;
  unsigned srcRegRaw = fieldFromInstruction(Insn, 6, srcRegRawNumBits);
  static_assert((1 << srcRegRawNumBits) == std::size(mSclStDecoderTable));
  Register srcReg = mSclStDecoderTable[srcRegRaw];
  if (!srcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(srcReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 13, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 16, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeST_3D(MCInst &MI, InsnType &Insn, uint64_t Address,
                                const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 17, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 17, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  // --------------------- Ins ------------------------
  const unsigned srcRegRawNumBits = 5;
  unsigned srcRegRaw = fieldFromInstruction(Insn, 9, srcRegRawNumBits);
  static_assert((1 << srcRegRawNumBits) == std::size(mRsDecoderTable));
  Register srcReg = mRsDecoderTable[srcRegRaw];
  if (!srcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(srcReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 17, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeST_TM_2D(MCInst &MI, InsnType &Insn, uint64_t Address,
                                   const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 13, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 16, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  // --------------------- Ins ------------------------
  const unsigned srcRegRawNumBits = 5;
  unsigned srcRegRaw = fieldFromInstruction(Insn, 8, srcRegRawNumBits);
  static_assert((1 << srcRegRawNumBits) == std::size(mRsDecoderTable));
  Register srcReg = mRsDecoderTable[srcRegRaw];
  if (!srcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(srcReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 13, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 16, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeST_TM_3D(MCInst &MI, InsnType &Insn, uint64_t Address,
                                   const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 13, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 16, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 16, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  // --------------------- Ins ------------------------
  const unsigned srcRegRawNumBits = 5;
  unsigned srcRegRaw = fieldFromInstruction(Insn, 8, srcRegRawNumBits);
  static_assert((1 << srcRegRawNumBits) == std::size(mRsDecoderTable));
  Register srcReg = mRsDecoderTable[srcRegRaw];
  if (!srcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(srcReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 13, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 16, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDA_2D(MCInst &MI, InsnType &Insn, uint64_t Address,
                                  const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 5;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 9, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(mWaDecoderTable));
  Register dstReg = mWaDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 17, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 17, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDA_2D_CONV(MCInst &MI, InsnType &Insn,
                                       uint64_t Address,
                                       const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 11, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eYDecoderTable));
  Register dstReg = eYDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 17, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 17, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDA_2D_CONV_fp32(MCInst &MI, InsnType &Insn,
                                            uint64_t Address,
                                            const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 6;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 8, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eDMDecoderTable));
  Register dstReg = eDMDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 17, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 17, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDA_2D_CONV_fp32_2(MCInst &MI, InsnType &Insn,
                                              uint64_t Address,
                                              const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dst_outRegRawNumBits = 3;
  unsigned dst_outRegRaw = fieldFromInstruction(Insn, 11, dst_outRegRawNumBits);
  static_assert((1 << dst_outRegRawNumBits) == std::size(eIDecoderTable));
  Register dst_outReg = eIDecoderTable[dst_outRegRaw];
  if (!dst_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dst_outReg));

  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 17, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  const unsigned dst_acc_outRegRawNumBits = 1;
  unsigned dst_acc_outRegRaw =
      fieldFromInstruction(Insn, 9, dst_acc_outRegRawNumBits);
  static_assert((1 << dst_acc_outRegRawNumBits) ==
                std::size(eDMClassDecoderTable));
  Register dst_acc_outReg = eDMClassDecoderTable[dst_acc_outRegRaw];
  if (!dst_acc_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dst_acc_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 11, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 17, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  const unsigned dst_accRegRawNumBits = 1;
  unsigned dst_accRegRaw = fieldFromInstruction(Insn, 9, dst_accRegRawNumBits);
  static_assert((1 << dst_accRegRawNumBits) == std::size(eDMClassDecoderTable));
  Register dst_accReg = eDMClassDecoderTable[dst_accRegRaw];
  if (!dst_accReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dst_accReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDA_2D_CONV_fp32_1(MCInst &MI, InsnType &Insn,
                                              uint64_t Address,
                                              const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 17, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  const unsigned dst_acc_outRegRawNumBits = 1;
  unsigned dst_acc_outRegRaw =
      fieldFromInstruction(Insn, 9, dst_acc_outRegRawNumBits);
  static_assert((1 << dst_acc_outRegRawNumBits) ==
                std::size(eDMClassDecoderTable));
  Register dst_acc_outReg = eDMClassDecoderTable[dst_acc_outRegRaw];
  if (!dst_acc_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dst_acc_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 11, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 17, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  const unsigned dst_accRegRawNumBits = 1;
  unsigned dst_accRegRaw = fieldFromInstruction(Insn, 9, dst_accRegRawNumBits);
  static_assert((1 << dst_accRegRawNumBits) == std::size(eDMClassDecoderTable));
  Register dst_accReg = eDMClassDecoderTable[dst_accRegRaw];
  if (!dst_accReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dst_accReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDA_2D_UPS_2x_dmw_lda_ups_w2b_upsS(MCInst &MI, InsnType &Insn,
                                          uint64_t Address,
                                          const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 4;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 10, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(mXaDecoderTable));
  Register dstReg = mXaDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 17, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  // --------------------- Ins ------------------------
  const unsigned baseRegRawNumBits = 2;
  unsigned baseRegRaw = fieldFromInstruction(Insn, 8, baseRegRawNumBits);
  static_assert((1 << baseRegRawNumBits) == std::size(eSDecoderTable));
  Register baseReg = eSDecoderTable[baseRegRaw];
  if (!baseReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(baseReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 17, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDA_2D_UPS(MCInst &MI, InsnType &Insn,
                                      uint64_t Address,
                                      const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 11, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eYDecoderTable));
  Register dstReg = eYDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 17, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  // --------------------- Ins ------------------------
  const unsigned baseRegRawNumBits = 2;
  unsigned baseRegRaw = fieldFromInstruction(Insn, 8, baseRegRawNumBits);
  static_assert((1 << baseRegRawNumBits) == std::size(eSDecoderTable));
  Register baseReg = eSDecoderTable[baseRegRaw];
  if (!baseReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(baseReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 17, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDA_2D_UPS_2x_dmy_lda_ups_y2d_mDM_imm_upsS(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 6;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 8, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eDMDecoderTable));
  Register dstReg = eDMDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 17, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  // --------------------- Ins ------------------------
  const unsigned baseRegRawNumBits = 2;
  unsigned baseRegRaw = fieldFromInstruction(Insn, 5, baseRegRawNumBits);
  static_assert((1 << baseRegRawNumBits) == std::size(eSDecoderTable));
  Register baseReg = eSDecoderTable[baseRegRaw];
  if (!baseReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(baseReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 17, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDA_2D_UPS_2x_dmy_lda_ups_y2d_idx_mDM(MCInst &MI, InsnType &Insn,
                                             uint64_t Address,
                                             const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dst_outRegRawNumBits = 3;
  unsigned dst_outRegRaw = fieldFromInstruction(Insn, 11, dst_outRegRawNumBits);
  static_assert((1 << dst_outRegRawNumBits) == std::size(eIDecoderTable));
  Register dst_outReg = eIDecoderTable[dst_outRegRaw];
  if (!dst_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dst_outReg));

  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 17, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  const unsigned dst_acc_outRegRawNumBits = 1;
  unsigned dst_acc_outRegRaw =
      fieldFromInstruction(Insn, 9, dst_acc_outRegRawNumBits);
  static_assert((1 << dst_acc_outRegRawNumBits) ==
                std::size(eDMClassDecoderTable));
  Register dst_acc_outReg = eDMClassDecoderTable[dst_acc_outRegRaw];
  if (!dst_acc_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dst_acc_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 11, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned baseRegRawNumBits = 2;
  unsigned baseRegRaw = fieldFromInstruction(Insn, 6, baseRegRawNumBits);
  static_assert((1 << baseRegRawNumBits) == std::size(eSDecoderTable));
  Register baseReg = eSDecoderTable[baseRegRaw];
  if (!baseReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(baseReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 17, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  const unsigned dst_accRegRawNumBits = 1;
  unsigned dst_accRegRaw = fieldFromInstruction(Insn, 9, dst_accRegRawNumBits);
  static_assert((1 << dst_accRegRawNumBits) == std::size(eDMClassDecoderTable));
  Register dst_accReg = eDMClassDecoderTable[dst_accRegRaw];
  if (!dst_accReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dst_accReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDA_2D_UPS_2x_dmy_lda_ups_y2d_idx_mDM_1(MCInst &MI, InsnType &Insn,
                                               uint64_t Address,
                                               const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 17, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  const unsigned dst_acc_outRegRawNumBits = 1;
  unsigned dst_acc_outRegRaw =
      fieldFromInstruction(Insn, 9, dst_acc_outRegRawNumBits);
  static_assert((1 << dst_acc_outRegRawNumBits) ==
                std::size(eDMClassDecoderTable));
  Register dst_acc_outReg = eDMClassDecoderTable[dst_acc_outRegRaw];
  if (!dst_acc_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dst_acc_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 11, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned baseRegRawNumBits = 2;
  unsigned baseRegRaw = fieldFromInstruction(Insn, 6, baseRegRawNumBits);
  static_assert((1 << baseRegRawNumBits) == std::size(eSDecoderTable));
  Register baseReg = eSDecoderTable[baseRegRaw];
  if (!baseReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(baseReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 17, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  const unsigned dst_accRegRawNumBits = 1;
  unsigned dst_accRegRaw = fieldFromInstruction(Insn, 9, dst_accRegRawNumBits);
  static_assert((1 << dst_accRegRawNumBits) == std::size(eDMClassDecoderTable));
  Register dst_accReg = eDMClassDecoderTable[dst_accRegRaw];
  if (!dst_accReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dst_accReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDA_2D_UPS_4x_dmx_lda_ups_x2d_mDM_imm_upsS(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 6;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 8, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eDMDecoderTable));
  Register dstReg = eDMDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 17, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  // --------------------- Ins ------------------------
  const unsigned baseRegRawNumBits = 2;
  unsigned baseRegRaw = fieldFromInstruction(Insn, 4, baseRegRawNumBits);
  static_assert((1 << baseRegRawNumBits) == std::size(eSDecoderTable));
  Register baseReg = eSDecoderTable[baseRegRaw];
  if (!baseReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(baseReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 17, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDA_2D_UPS_4x_dmx_lda_ups_x2d_idx_mDM(MCInst &MI, InsnType &Insn,
                                             uint64_t Address,
                                             const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dst_outRegRawNumBits = 3;
  unsigned dst_outRegRaw = fieldFromInstruction(Insn, 11, dst_outRegRawNumBits);
  static_assert((1 << dst_outRegRawNumBits) == std::size(eIDecoderTable));
  Register dst_outReg = eIDecoderTable[dst_outRegRaw];
  if (!dst_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dst_outReg));

  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 17, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  const unsigned dst_acc_outRegRawNumBits = 1;
  unsigned dst_acc_outRegRaw =
      fieldFromInstruction(Insn, 9, dst_acc_outRegRawNumBits);
  static_assert((1 << dst_acc_outRegRawNumBits) ==
                std::size(eDMClassDecoderTable));
  Register dst_acc_outReg = eDMClassDecoderTable[dst_acc_outRegRaw];
  if (!dst_acc_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dst_acc_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 11, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned baseRegRawNumBits = 2;
  unsigned baseRegRaw = fieldFromInstruction(Insn, 5, baseRegRawNumBits);
  static_assert((1 << baseRegRawNumBits) == std::size(eSDecoderTable));
  Register baseReg = eSDecoderTable[baseRegRaw];
  if (!baseReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(baseReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 17, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  const unsigned dst_accRegRawNumBits = 1;
  unsigned dst_accRegRaw = fieldFromInstruction(Insn, 9, dst_accRegRawNumBits);
  static_assert((1 << dst_accRegRawNumBits) == std::size(eDMClassDecoderTable));
  Register dst_accReg = eDMClassDecoderTable[dst_accRegRaw];
  if (!dst_accReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dst_accReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDA_2D_UPS_4x_dmx_lda_ups_x2d_idx_mDM_1(MCInst &MI, InsnType &Insn,
                                               uint64_t Address,
                                               const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 17, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  const unsigned dst_acc_outRegRawNumBits = 1;
  unsigned dst_acc_outRegRaw =
      fieldFromInstruction(Insn, 9, dst_acc_outRegRawNumBits);
  static_assert((1 << dst_acc_outRegRawNumBits) ==
                std::size(eDMClassDecoderTable));
  Register dst_acc_outReg = eDMClassDecoderTable[dst_acc_outRegRaw];
  if (!dst_acc_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dst_acc_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 11, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned baseRegRawNumBits = 2;
  unsigned baseRegRaw = fieldFromInstruction(Insn, 5, baseRegRawNumBits);
  static_assert((1 << baseRegRawNumBits) == std::size(eSDecoderTable));
  Register baseReg = eSDecoderTable[baseRegRaw];
  if (!baseReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(baseReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 17, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  const unsigned dst_accRegRawNumBits = 1;
  unsigned dst_accRegRaw = fieldFromInstruction(Insn, 9, dst_accRegRawNumBits);
  static_assert((1 << dst_accRegRawNumBits) == std::size(eDMClassDecoderTable));
  Register dst_accReg = eDMClassDecoderTable[dst_accRegRaw];
  if (!dst_accReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dst_accReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDA_2D_dml_lda2_scalar_xeg(MCInst &MI, InsnType &Insn, uint64_t Address,
                                  const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 2;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 12, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(mXEGsa_w64DecoderTable));
  Register dstReg = mXEGsa_w64DecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 17, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 17, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDA_2D_dmx_lda_x(MCInst &MI, InsnType &Insn,
                                            uint64_t Address,
                                            const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 4;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 10, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(mXaDecoderTable));
  Register dstReg = mXaDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 17, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 17, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDA_2D_dmy_lda_cm_mCM_imm(MCInst &MI, InsnType &Insn, uint64_t Address,
                                 const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 7;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 7, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eCMDecoderTable));
  Register dstReg = eCMDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 17, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 17, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDA_2D_dmy_lda_cm_idx_mCM(MCInst &MI, InsnType &Insn, uint64_t Address,
                                 const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dst_outRegRawNumBits = 3;
  unsigned dst_outRegRaw = fieldFromInstruction(Insn, 11, dst_outRegRawNumBits);
  static_assert((1 << dst_outRegRawNumBits) == std::size(eIDecoderTable));
  Register dst_outReg = eIDecoderTable[dst_outRegRaw];
  if (!dst_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dst_outReg));

  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 17, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  const unsigned dst_acc_outRegRawNumBits = 2;
  unsigned dst_acc_outRegRaw =
      fieldFromInstruction(Insn, 8, dst_acc_outRegRawNumBits);
  static_assert((1 << dst_acc_outRegRawNumBits) ==
                std::size(eCMClassDecoderTable));
  Register dst_acc_outReg = eCMClassDecoderTable[dst_acc_outRegRaw];
  if (!dst_acc_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dst_acc_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 11, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 17, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  const unsigned dst_accRegRawNumBits = 2;
  unsigned dst_accRegRaw = fieldFromInstruction(Insn, 8, dst_accRegRawNumBits);
  static_assert((1 << dst_accRegRawNumBits) == std::size(eCMClassDecoderTable));
  Register dst_accReg = eCMClassDecoderTable[dst_accRegRaw];
  if (!dst_accReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dst_accReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDA_2D_dmy_lda_cm_idx_mCM_1(MCInst &MI, InsnType &Insn, uint64_t Address,
                                   const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 17, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  const unsigned dst_acc_outRegRawNumBits = 2;
  unsigned dst_acc_outRegRaw =
      fieldFromInstruction(Insn, 8, dst_acc_outRegRawNumBits);
  static_assert((1 << dst_acc_outRegRawNumBits) ==
                std::size(eCMClassDecoderTable));
  Register dst_acc_outReg = eCMClassDecoderTable[dst_acc_outRegRaw];
  if (!dst_acc_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dst_acc_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 11, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 17, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  const unsigned dst_accRegRawNumBits = 2;
  unsigned dst_accRegRaw = fieldFromInstruction(Insn, 8, dst_accRegRawNumBits);
  static_assert((1 << dst_accRegRawNumBits) == std::size(eCMClassDecoderTable));
  Register dst_accReg = eCMClassDecoderTable[dst_accRegRaw];
  if (!dst_accReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dst_accReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDA_2D_dmy_lda_y(MCInst &MI, InsnType &Insn,
                                            uint64_t Address,
                                            const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 11, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eYDecoderTable));
  Register dstReg = eYDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 17, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 17, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDA_3D(MCInst &MI, InsnType &Insn, uint64_t Address,
                                  const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 5;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 9, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(mWaDecoderTable));
  Register dstReg = mWaDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 17, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 17, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 17, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDA_3D_CONV(MCInst &MI, InsnType &Insn,
                                       uint64_t Address,
                                       const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 11, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eYDecoderTable));
  Register dstReg = eYDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 17, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 17, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 17, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDA_3D_CONV_fp32(MCInst &MI, InsnType &Insn,
                                            uint64_t Address,
                                            const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 6;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 8, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eDMDecoderTable));
  Register dstReg = eDMDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 17, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 17, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 17, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDA_3D_CONV_fp32_2(MCInst &MI, InsnType &Insn,
                                              uint64_t Address,
                                              const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dst_outRegRawNumBits = 3;
  unsigned dst_outRegRaw = fieldFromInstruction(Insn, 11, dst_outRegRawNumBits);
  static_assert((1 << dst_outRegRawNumBits) == std::size(eIDecoderTable));
  Register dst_outReg = eIDecoderTable[dst_outRegRaw];
  if (!dst_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dst_outReg));

  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 17, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 17, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  const unsigned dst_acc_outRegRawNumBits = 1;
  unsigned dst_acc_outRegRaw =
      fieldFromInstruction(Insn, 9, dst_acc_outRegRawNumBits);
  static_assert((1 << dst_acc_outRegRawNumBits) ==
                std::size(eDMClassDecoderTable));
  Register dst_acc_outReg = eDMClassDecoderTable[dst_acc_outRegRaw];
  if (!dst_acc_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dst_acc_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 11, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 17, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  const unsigned dst_accRegRawNumBits = 1;
  unsigned dst_accRegRaw = fieldFromInstruction(Insn, 9, dst_accRegRawNumBits);
  static_assert((1 << dst_accRegRawNumBits) == std::size(eDMClassDecoderTable));
  Register dst_accReg = eDMClassDecoderTable[dst_accRegRaw];
  if (!dst_accReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dst_accReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDA_3D_CONV_fp32_1(MCInst &MI, InsnType &Insn,
                                              uint64_t Address,
                                              const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 17, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 17, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  const unsigned dst_acc_outRegRawNumBits = 1;
  unsigned dst_acc_outRegRaw =
      fieldFromInstruction(Insn, 9, dst_acc_outRegRawNumBits);
  static_assert((1 << dst_acc_outRegRawNumBits) ==
                std::size(eDMClassDecoderTable));
  Register dst_acc_outReg = eDMClassDecoderTable[dst_acc_outRegRaw];
  if (!dst_acc_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dst_acc_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 11, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 17, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  const unsigned dst_accRegRawNumBits = 1;
  unsigned dst_accRegRaw = fieldFromInstruction(Insn, 9, dst_accRegRawNumBits);
  static_assert((1 << dst_accRegRawNumBits) == std::size(eDMClassDecoderTable));
  Register dst_accReg = eDMClassDecoderTable[dst_accRegRaw];
  if (!dst_accReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dst_accReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDA_3D_UPS_2x_dmw_lda_ups_w2b_upsS(MCInst &MI, InsnType &Insn,
                                          uint64_t Address,
                                          const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 4;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 10, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(mXaDecoderTable));
  Register dstReg = mXaDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 17, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 17, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  // --------------------- Ins ------------------------
  const unsigned baseRegRawNumBits = 2;
  unsigned baseRegRaw = fieldFromInstruction(Insn, 8, baseRegRawNumBits);
  static_assert((1 << baseRegRawNumBits) == std::size(eSDecoderTable));
  Register baseReg = eSDecoderTable[baseRegRaw];
  if (!baseReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(baseReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 17, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDA_3D_UPS(MCInst &MI, InsnType &Insn,
                                      uint64_t Address,
                                      const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 11, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eYDecoderTable));
  Register dstReg = eYDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 17, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 17, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  // --------------------- Ins ------------------------
  const unsigned baseRegRawNumBits = 2;
  unsigned baseRegRaw = fieldFromInstruction(Insn, 8, baseRegRawNumBits);
  static_assert((1 << baseRegRawNumBits) == std::size(eSDecoderTable));
  Register baseReg = eSDecoderTable[baseRegRaw];
  if (!baseReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(baseReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 17, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDA_3D_UPS_2x_dmy_lda_ups_y2d_mDM_imm_upsS(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 6;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 8, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eDMDecoderTable));
  Register dstReg = eDMDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 17, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 17, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  // --------------------- Ins ------------------------
  const unsigned baseRegRawNumBits = 2;
  unsigned baseRegRaw = fieldFromInstruction(Insn, 5, baseRegRawNumBits);
  static_assert((1 << baseRegRawNumBits) == std::size(eSDecoderTable));
  Register baseReg = eSDecoderTable[baseRegRaw];
  if (!baseReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(baseReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 17, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDA_3D_UPS_2x_dmy_lda_ups_y2d_idx_mDM(MCInst &MI, InsnType &Insn,
                                             uint64_t Address,
                                             const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dst_outRegRawNumBits = 3;
  unsigned dst_outRegRaw = fieldFromInstruction(Insn, 11, dst_outRegRawNumBits);
  static_assert((1 << dst_outRegRawNumBits) == std::size(eIDecoderTable));
  Register dst_outReg = eIDecoderTable[dst_outRegRaw];
  if (!dst_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dst_outReg));

  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 17, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 17, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  const unsigned dst_acc_outRegRawNumBits = 1;
  unsigned dst_acc_outRegRaw =
      fieldFromInstruction(Insn, 9, dst_acc_outRegRawNumBits);
  static_assert((1 << dst_acc_outRegRawNumBits) ==
                std::size(eDMClassDecoderTable));
  Register dst_acc_outReg = eDMClassDecoderTable[dst_acc_outRegRaw];
  if (!dst_acc_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dst_acc_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 11, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned baseRegRawNumBits = 2;
  unsigned baseRegRaw = fieldFromInstruction(Insn, 6, baseRegRawNumBits);
  static_assert((1 << baseRegRawNumBits) == std::size(eSDecoderTable));
  Register baseReg = eSDecoderTable[baseRegRaw];
  if (!baseReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(baseReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 17, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  const unsigned dst_accRegRawNumBits = 1;
  unsigned dst_accRegRaw = fieldFromInstruction(Insn, 9, dst_accRegRawNumBits);
  static_assert((1 << dst_accRegRawNumBits) == std::size(eDMClassDecoderTable));
  Register dst_accReg = eDMClassDecoderTable[dst_accRegRaw];
  if (!dst_accReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dst_accReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDA_3D_UPS_2x_dmy_lda_ups_y2d_idx_mDM_1(MCInst &MI, InsnType &Insn,
                                               uint64_t Address,
                                               const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 17, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 17, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  const unsigned dst_acc_outRegRawNumBits = 1;
  unsigned dst_acc_outRegRaw =
      fieldFromInstruction(Insn, 9, dst_acc_outRegRawNumBits);
  static_assert((1 << dst_acc_outRegRawNumBits) ==
                std::size(eDMClassDecoderTable));
  Register dst_acc_outReg = eDMClassDecoderTable[dst_acc_outRegRaw];
  if (!dst_acc_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dst_acc_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 11, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned baseRegRawNumBits = 2;
  unsigned baseRegRaw = fieldFromInstruction(Insn, 6, baseRegRawNumBits);
  static_assert((1 << baseRegRawNumBits) == std::size(eSDecoderTable));
  Register baseReg = eSDecoderTable[baseRegRaw];
  if (!baseReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(baseReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 17, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  const unsigned dst_accRegRawNumBits = 1;
  unsigned dst_accRegRaw = fieldFromInstruction(Insn, 9, dst_accRegRawNumBits);
  static_assert((1 << dst_accRegRawNumBits) == std::size(eDMClassDecoderTable));
  Register dst_accReg = eDMClassDecoderTable[dst_accRegRaw];
  if (!dst_accReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dst_accReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDA_3D_UPS_4x_dmx_lda_ups_x2d_mDM_imm_upsS(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 6;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 8, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eDMDecoderTable));
  Register dstReg = eDMDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 17, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 17, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  // --------------------- Ins ------------------------
  const unsigned baseRegRawNumBits = 2;
  unsigned baseRegRaw = fieldFromInstruction(Insn, 4, baseRegRawNumBits);
  static_assert((1 << baseRegRawNumBits) == std::size(eSDecoderTable));
  Register baseReg = eSDecoderTable[baseRegRaw];
  if (!baseReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(baseReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 17, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDA_3D_UPS_4x_dmx_lda_ups_x2d_idx_mDM_1(MCInst &MI, InsnType &Insn,
                                               uint64_t Address,
                                               const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dst_outRegRawNumBits = 3;
  unsigned dst_outRegRaw = fieldFromInstruction(Insn, 11, dst_outRegRawNumBits);
  static_assert((1 << dst_outRegRawNumBits) == std::size(eIDecoderTable));
  Register dst_outReg = eIDecoderTable[dst_outRegRaw];
  if (!dst_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dst_outReg));

  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 17, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 17, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  const unsigned dst_acc_outRegRawNumBits = 1;
  unsigned dst_acc_outRegRaw =
      fieldFromInstruction(Insn, 9, dst_acc_outRegRawNumBits);
  static_assert((1 << dst_acc_outRegRawNumBits) ==
                std::size(eDMClassDecoderTable));
  Register dst_acc_outReg = eDMClassDecoderTable[dst_acc_outRegRaw];
  if (!dst_acc_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dst_acc_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 11, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned baseRegRawNumBits = 2;
  unsigned baseRegRaw = fieldFromInstruction(Insn, 5, baseRegRawNumBits);
  static_assert((1 << baseRegRawNumBits) == std::size(eSDecoderTable));
  Register baseReg = eSDecoderTable[baseRegRaw];
  if (!baseReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(baseReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 17, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  const unsigned dst_accRegRawNumBits = 1;
  unsigned dst_accRegRaw = fieldFromInstruction(Insn, 9, dst_accRegRawNumBits);
  static_assert((1 << dst_accRegRawNumBits) == std::size(eDMClassDecoderTable));
  Register dst_accReg = eDMClassDecoderTable[dst_accRegRaw];
  if (!dst_accReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dst_accReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDA_3D_UPS_4x_dmx_lda_ups_x2d_idx_mDM(MCInst &MI, InsnType &Insn,
                                             uint64_t Address,
                                             const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 17, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 17, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  const unsigned dst_acc_outRegRawNumBits = 1;
  unsigned dst_acc_outRegRaw =
      fieldFromInstruction(Insn, 9, dst_acc_outRegRawNumBits);
  static_assert((1 << dst_acc_outRegRawNumBits) ==
                std::size(eDMClassDecoderTable));
  Register dst_acc_outReg = eDMClassDecoderTable[dst_acc_outRegRaw];
  if (!dst_acc_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dst_acc_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 11, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned baseRegRawNumBits = 2;
  unsigned baseRegRaw = fieldFromInstruction(Insn, 5, baseRegRawNumBits);
  static_assert((1 << baseRegRawNumBits) == std::size(eSDecoderTable));
  Register baseReg = eSDecoderTable[baseRegRaw];
  if (!baseReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(baseReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 17, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  const unsigned dst_accRegRawNumBits = 1;
  unsigned dst_accRegRaw = fieldFromInstruction(Insn, 9, dst_accRegRawNumBits);
  static_assert((1 << dst_accRegRawNumBits) == std::size(eDMClassDecoderTable));
  Register dst_accReg = eDMClassDecoderTable[dst_accRegRaw];
  if (!dst_accReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dst_accReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDA_3D_dml_lda2_scalar_xeg(MCInst &MI, InsnType &Insn, uint64_t Address,
                                  const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 2;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 12, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(mXEGsa_w64DecoderTable));
  Register dstReg = mXEGsa_w64DecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 17, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 17, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 17, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDA_3D_dmx_lda_x(MCInst &MI, InsnType &Insn,
                                            uint64_t Address,
                                            const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 4;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 10, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(mXaDecoderTable));
  Register dstReg = mXaDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 17, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 17, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 17, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDA_3D_dmy_lda_cm_mCM_imm(MCInst &MI, InsnType &Insn, uint64_t Address,
                                 const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 7;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 7, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eCMDecoderTable));
  Register dstReg = eCMDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 17, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 17, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 17, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDA_3D_dmy_lda_cm_idx_mCM(MCInst &MI, InsnType &Insn, uint64_t Address,
                                 const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dst_outRegRawNumBits = 3;
  unsigned dst_outRegRaw = fieldFromInstruction(Insn, 11, dst_outRegRawNumBits);
  static_assert((1 << dst_outRegRawNumBits) == std::size(eIDecoderTable));
  Register dst_outReg = eIDecoderTable[dst_outRegRaw];
  if (!dst_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dst_outReg));

  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 17, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 17, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  const unsigned dst_acc_outRegRawNumBits = 2;
  unsigned dst_acc_outRegRaw =
      fieldFromInstruction(Insn, 8, dst_acc_outRegRawNumBits);
  static_assert((1 << dst_acc_outRegRawNumBits) ==
                std::size(eCMClassDecoderTable));
  Register dst_acc_outReg = eCMClassDecoderTable[dst_acc_outRegRaw];
  if (!dst_acc_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dst_acc_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 11, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 17, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  const unsigned dst_accRegRawNumBits = 2;
  unsigned dst_accRegRaw = fieldFromInstruction(Insn, 8, dst_accRegRawNumBits);
  static_assert((1 << dst_accRegRawNumBits) == std::size(eCMClassDecoderTable));
  Register dst_accReg = eCMClassDecoderTable[dst_accRegRaw];
  if (!dst_accReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dst_accReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDA_3D_dmy_lda_cm_idx_mCM_1(MCInst &MI, InsnType &Insn, uint64_t Address,
                                   const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 17, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 17, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  const unsigned dst_acc_outRegRawNumBits = 2;
  unsigned dst_acc_outRegRaw =
      fieldFromInstruction(Insn, 8, dst_acc_outRegRawNumBits);
  static_assert((1 << dst_acc_outRegRawNumBits) ==
                std::size(eCMClassDecoderTable));
  Register dst_acc_outReg = eCMClassDecoderTable[dst_acc_outRegRaw];
  if (!dst_acc_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dst_acc_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 11, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 17, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  const unsigned dst_accRegRawNumBits = 2;
  unsigned dst_accRegRaw = fieldFromInstruction(Insn, 8, dst_accRegRawNumBits);
  static_assert((1 << dst_accRegRawNumBits) == std::size(eCMClassDecoderTable));
  Register dst_accReg = eCMClassDecoderTable[dst_accRegRaw];
  if (!dst_accReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dst_accReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDA_3D_dmy_lda_y(MCInst &MI, InsnType &Insn,
                                            uint64_t Address,
                                            const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 11, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eYDecoderTable));
  Register dstReg = eYDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 17, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 17, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 17, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDA_FILLX(MCInst &MI, InsnType &Insn,
                                     uint64_t Address,
                                     const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 18, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 18, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 18, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2aDecoderTable));
  Register pos_outReg = mRF2aDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const TargetRegisterClass &conf_e1RC = AIE4::mR30_fifo_step_e1RegClass;
  if (conf_e1RC.getNumRegs() != 1)
    return MCDisassembler::Fail;
  unsigned conf_e1Reg = conf_e1RC.getRegister(0);
  MI.addOperand(MCOperand::createReg(conf_e1Reg));

  const TargetRegisterClass &conf_lastRC = AIE4::mR30_fifo_step_e7RegClass;
  if (conf_lastRC.getNumRegs() != 1)
    return MCDisassembler::Fail;
  unsigned conf_lastReg = conf_lastRC.getRegister(0);
  MI.addOperand(MCOperand::createReg(conf_lastReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 18, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 18, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 18, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2aDecoderTable));
  Register posReg = mRF2aDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDA_FILL_normal_fill(MCInst &MI, InsnType &Insn,
                                                uint64_t Address,
                                                const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 18, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 18, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 18, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2aDecoderTable));
  Register pos_outReg = mRF2aDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 18, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 18, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 18, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2aDecoderTable));
  Register posReg = mRF2aDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDA_FILL_normal_fill_ss(MCInst &MI, InsnType &Insn, uint64_t Address,
                               const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned sr_wdRegRawNumBits = 1;
  unsigned sr_wdRegRaw = fieldFromInstruction(Insn, 18, sr_wdRegRawNumBits);
  static_assert((1 << sr_wdRegRawNumBits) ==
                std::size(mSRFifo_wd_aDecoderTable));
  Register sr_wdReg = mSRFifo_wd_aDecoderTable[sr_wdRegRaw];
  if (!sr_wdReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(sr_wdReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 18, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 18, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2aDecoderTable));
  Register pos_outReg = mRF2aDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 18, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 18, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 18, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2aDecoderTable));
  Register posReg = mRF2aDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDA_POPX_2D(MCInst &MI, InsnType &Insn,
                                       uint64_t Address,
                                       const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 4;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 8, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(mXaDecoderTable));
  Register dstReg = mXaDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 18, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 18, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 18, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2aDecoderTable));
  Register pos_outReg = mRF2aDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 15, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  // --------------------- Ins ------------------------
  const TargetRegisterClass &conf_e1RC = AIE4::mR30_fifo_step_e1RegClass;
  if (conf_e1RC.getNumRegs() != 1)
    return MCDisassembler::Fail;
  unsigned conf_e1Reg = conf_e1RC.getRegister(0);
  MI.addOperand(MCOperand::createReg(conf_e1Reg));

  const TargetRegisterClass &conf_lastRC = AIE4::mR30_fifo_step_e7RegClass;
  if (conf_lastRC.getNumRegs() != 1)
    return MCDisassembler::Fail;
  unsigned conf_lastReg = conf_lastRC.getRegister(0);
  MI.addOperand(MCOperand::createReg(conf_lastReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 18, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 18, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 18, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2aDecoderTable));
  Register posReg = mRF2aDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 15, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDA_POPX_3D(MCInst &MI, InsnType &Insn,
                                       uint64_t Address,
                                       const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 4;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 8, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(mXaDecoderTable));
  Register dstReg = mXaDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 18, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 18, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 18, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2aDecoderTable));
  Register pos_outReg = mRF2aDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 15, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 15, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  // --------------------- Ins ------------------------
  const TargetRegisterClass &conf_e1RC = AIE4::mR30_fifo_step_e1RegClass;
  if (conf_e1RC.getNumRegs() != 1)
    return MCDisassembler::Fail;
  unsigned conf_e1Reg = conf_e1RC.getRegister(0);
  MI.addOperand(MCOperand::createReg(conf_e1Reg));

  const TargetRegisterClass &conf_lastRC = AIE4::mR30_fifo_step_e7RegClass;
  if (conf_lastRC.getNumRegs() != 1)
    return MCDisassembler::Fail;
  unsigned conf_lastReg = conf_lastRC.getRegister(0);
  MI.addOperand(MCOperand::createReg(conf_lastReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 18, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 18, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 18, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2aDecoderTable));
  Register posReg = mRF2aDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 15, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDA_POPX_fifo_1d_popx(MCInst &MI, InsnType &Insn, uint64_t Address,
                             const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 4;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 8, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(mXaDecoderTable));
  Register dstReg = mXaDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 18, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 18, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 18, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2aDecoderTable));
  Register pos_outReg = mRF2aDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const TargetRegisterClass &conf_e1RC = AIE4::mR30_fifo_step_e1RegClass;
  if (conf_e1RC.getNumRegs() != 1)
    return MCDisassembler::Fail;
  unsigned conf_e1Reg = conf_e1RC.getRegister(0);
  MI.addOperand(MCOperand::createReg(conf_e1Reg));

  const TargetRegisterClass &conf_lastRC = AIE4::mR30_fifo_step_e7RegClass;
  if (conf_lastRC.getNumRegs() != 1)
    return MCDisassembler::Fail;
  unsigned conf_lastReg = conf_lastRC.getRegister(0);
  MI.addOperand(MCOperand::createReg(conf_lastReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 18, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 18, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 18, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2aDecoderTable));
  Register posReg = mRF2aDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 15, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eMDecoderTable));
  Register modReg = eMDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDA_POPX_normal_popx(MCInst &MI, InsnType &Insn,
                                                uint64_t Address,
                                                const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 4;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 8, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(mXaDecoderTable));
  Register dstReg = mXaDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 18, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 18, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 18, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2aDecoderTable));
  Register pos_outReg = mRF2aDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const TargetRegisterClass &conf_e1RC = AIE4::mR30_fifo_step_e1RegClass;
  if (conf_e1RC.getNumRegs() != 1)
    return MCDisassembler::Fail;
  unsigned conf_e1Reg = conf_e1RC.getRegister(0);
  MI.addOperand(MCOperand::createReg(conf_e1Reg));

  const TargetRegisterClass &conf_lastRC = AIE4::mR30_fifo_step_e7RegClass;
  if (conf_lastRC.getNumRegs() != 1)
    return MCDisassembler::Fail;
  unsigned conf_lastReg = conf_lastRC.getRegister(0);
  MI.addOperand(MCOperand::createReg(conf_lastReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 18, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 18, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 18, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2aDecoderTable));
  Register posReg = mRF2aDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDA_POP_2D_1(MCInst &MI, InsnType &Insn,
                                        uint64_t Address,
                                        const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 1;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 11, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eMXF_YsDecoderTable));
  Register dstReg = eMXF_YsDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 18, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 18, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 18, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2aDecoderTable));
  Register pos_outReg = mRF2aDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 15, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 18, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 18, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 18, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2aDecoderTable));
  Register posReg = mRF2aDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 15, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDA_POP_2D(MCInst &MI, InsnType &Insn,
                                      uint64_t Address,
                                      const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 1;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 11, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eMXI_YsDecoderTable));
  Register dstReg = eMXI_YsDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 18, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 18, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 18, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2aDecoderTable));
  Register pos_outReg = mRF2aDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 15, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 18, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 18, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 18, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2aDecoderTable));
  Register posReg = mRF2aDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 15, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDA_POP_2D_dmy_lda_fifo_x(MCInst &MI, InsnType &Insn, uint64_t Address,
                                 const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 4;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 8, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(mXaDecoderTable));
  Register dstReg = mXaDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 18, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 18, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 18, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2aDecoderTable));
  Register pos_outReg = mRF2aDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 15, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 18, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 18, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 18, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2aDecoderTable));
  Register posReg = mRF2aDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 15, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDA_POP_2D_2(MCInst &MI, InsnType &Insn,
                                        uint64_t Address,
                                        const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 9, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eYDecoderTable));
  Register dstReg = eYDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 18, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 18, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 18, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2aDecoderTable));
  Register pos_outReg = mRF2aDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 15, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 18, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 18, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 18, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2aDecoderTable));
  Register posReg = mRF2aDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 15, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDA_POP_3D_2(MCInst &MI, InsnType &Insn,
                                        uint64_t Address,
                                        const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 1;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 11, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eMXF_YsDecoderTable));
  Register dstReg = eMXF_YsDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 18, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 18, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 18, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2aDecoderTable));
  Register pos_outReg = mRF2aDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 15, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 15, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 18, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 18, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 18, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2aDecoderTable));
  Register posReg = mRF2aDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 15, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDA_POP_3D(MCInst &MI, InsnType &Insn,
                                      uint64_t Address,
                                      const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 1;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 11, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eMXI_YsDecoderTable));
  Register dstReg = eMXI_YsDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 18, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 18, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 18, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2aDecoderTable));
  Register pos_outReg = mRF2aDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 15, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 15, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 18, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 18, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 18, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2aDecoderTable));
  Register posReg = mRF2aDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 15, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDA_POP_3D_dmy_lda_fifo_x(MCInst &MI, InsnType &Insn, uint64_t Address,
                                 const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 4;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 8, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(mXaDecoderTable));
  Register dstReg = mXaDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 18, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 18, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 18, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2aDecoderTable));
  Register pos_outReg = mRF2aDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 15, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 15, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 18, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 18, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 18, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2aDecoderTable));
  Register posReg = mRF2aDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 15, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDA_POP_3D_1(MCInst &MI, InsnType &Insn,
                                        uint64_t Address,
                                        const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 9, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eYDecoderTable));
  Register dstReg = eYDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 18, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 18, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 18, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2aDecoderTable));
  Register pos_outReg = mRF2aDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 15, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 15, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 18, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 18, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 18, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2aDecoderTable));
  Register posReg = mRF2aDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 15, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDA_POP_dmy_lda_fifo_mxfy_fifo_1d_pop(MCInst &MI, InsnType &Insn,
                                             uint64_t Address,
                                             const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 1;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 11, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eMXF_YsDecoderTable));
  Register dstReg = eMXF_YsDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 18, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 18, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 18, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2aDecoderTable));
  Register pos_outReg = mRF2aDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 18, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 18, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 18, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2aDecoderTable));
  Register posReg = mRF2aDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 15, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eMDecoderTable));
  Register modReg = eMDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDA_POP_dmy_lda_fifo_mxfy_normal_pop(MCInst &MI, InsnType &Insn,
                                            uint64_t Address,
                                            const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 1;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 11, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eMXF_YsDecoderTable));
  Register dstReg = eMXF_YsDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 18, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 18, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 18, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2aDecoderTable));
  Register pos_outReg = mRF2aDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 18, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 18, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 18, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2aDecoderTable));
  Register posReg = mRF2aDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDA_POP_dmy_lda_fifo_mxfy_normal_ss_pop(MCInst &MI, InsnType &Insn,
                                               uint64_t Address,
                                               const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 1;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 11, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eMXF_YsDecoderTable));
  Register dstReg = eMXF_YsDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned sr_wdRegRawNumBits = 1;
  unsigned sr_wdRegRaw = fieldFromInstruction(Insn, 18, sr_wdRegRawNumBits);
  static_assert((1 << sr_wdRegRawNumBits) ==
                std::size(mSRFifo_wd_aDecoderTable));
  Register sr_wdReg = mSRFifo_wd_aDecoderTable[sr_wdRegRaw];
  if (!sr_wdReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(sr_wdReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 18, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 18, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2aDecoderTable));
  Register pos_outReg = mRF2aDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 18, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 18, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 18, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2aDecoderTable));
  Register posReg = mRF2aDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDA_POP_dmy_lda_fifo_mxiy_fifo_1d_pop(MCInst &MI, InsnType &Insn,
                                             uint64_t Address,
                                             const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 1;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 11, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eMXI_YsDecoderTable));
  Register dstReg = eMXI_YsDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 18, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 18, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 18, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2aDecoderTable));
  Register pos_outReg = mRF2aDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 18, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 18, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 18, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2aDecoderTable));
  Register posReg = mRF2aDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 15, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eMDecoderTable));
  Register modReg = eMDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDA_POP_dmy_lda_fifo_mxiy_normal_pop(MCInst &MI, InsnType &Insn,
                                            uint64_t Address,
                                            const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 1;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 11, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eMXI_YsDecoderTable));
  Register dstReg = eMXI_YsDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 18, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 18, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 18, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2aDecoderTable));
  Register pos_outReg = mRF2aDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 18, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 18, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 18, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2aDecoderTable));
  Register posReg = mRF2aDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDA_POP_dmy_lda_fifo_mxiy_normal_ss_pop(MCInst &MI, InsnType &Insn,
                                               uint64_t Address,
                                               const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 1;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 11, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eMXI_YsDecoderTable));
  Register dstReg = eMXI_YsDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned sr_wdRegRawNumBits = 1;
  unsigned sr_wdRegRaw = fieldFromInstruction(Insn, 18, sr_wdRegRawNumBits);
  static_assert((1 << sr_wdRegRawNumBits) ==
                std::size(mSRFifo_wd_aDecoderTable));
  Register sr_wdReg = mSRFifo_wd_aDecoderTable[sr_wdRegRaw];
  if (!sr_wdReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(sr_wdReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 18, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 18, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2aDecoderTable));
  Register pos_outReg = mRF2aDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 18, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 18, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 18, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2aDecoderTable));
  Register posReg = mRF2aDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDA_POP_dmy_lda_fifo_r(MCInst &MI, InsnType &Insn, uint64_t Address,
                              const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 5;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 7, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(mRaDecoderTable));
  Register dstReg = mRaDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned sr_wdRegRawNumBits = 1;
  unsigned sr_wdRegRaw = fieldFromInstruction(Insn, 18, sr_wdRegRawNumBits);
  static_assert((1 << sr_wdRegRawNumBits) ==
                std::size(mSRFifo_wd_aDecoderTable));
  Register sr_wdReg = mSRFifo_wd_aDecoderTable[sr_wdRegRaw];
  if (!sr_wdReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(sr_wdReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 18, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 18, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2aDecoderTable));
  Register pos_outReg = mRF2aDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 18, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 18, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 18, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2aDecoderTable));
  Register posReg = mRF2aDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDA_POP_dmy_lda_fifo_x_fifo_1d_pop(MCInst &MI, InsnType &Insn,
                                          uint64_t Address,
                                          const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 4;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 8, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(mXaDecoderTable));
  Register dstReg = mXaDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 18, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 18, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 18, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2aDecoderTable));
  Register pos_outReg = mRF2aDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 18, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 18, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 18, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2aDecoderTable));
  Register posReg = mRF2aDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 15, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eMDecoderTable));
  Register modReg = eMDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDA_POP_dmy_lda_fifo_x_normal_pop(MCInst &MI, InsnType &Insn,
                                         uint64_t Address,
                                         const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 4;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 8, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(mXaDecoderTable));
  Register dstReg = mXaDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 18, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 18, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 18, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2aDecoderTable));
  Register pos_outReg = mRF2aDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 18, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 18, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 18, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2aDecoderTable));
  Register posReg = mRF2aDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDA_POP_dmy_lda_fifo_x_normal_ss_pop(MCInst &MI, InsnType &Insn,
                                            uint64_t Address,
                                            const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 4;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 8, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(mXaDecoderTable));
  Register dstReg = mXaDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned sr_wdRegRawNumBits = 1;
  unsigned sr_wdRegRaw = fieldFromInstruction(Insn, 18, sr_wdRegRawNumBits);
  static_assert((1 << sr_wdRegRawNumBits) ==
                std::size(mSRFifo_wd_aDecoderTable));
  Register sr_wdReg = mSRFifo_wd_aDecoderTable[sr_wdRegRaw];
  if (!sr_wdReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(sr_wdReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 18, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 18, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2aDecoderTable));
  Register pos_outReg = mRF2aDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 18, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 18, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 18, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2aDecoderTable));
  Register posReg = mRF2aDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDA_POP_dmy_lda_fifo_y_fifo_1d_pop(MCInst &MI, InsnType &Insn,
                                          uint64_t Address,
                                          const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 9, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eYDecoderTable));
  Register dstReg = eYDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 18, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 18, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 18, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2aDecoderTable));
  Register pos_outReg = mRF2aDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 18, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 18, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 18, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2aDecoderTable));
  Register posReg = mRF2aDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 15, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eMDecoderTable));
  Register modReg = eMDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDA_POP_dmy_lda_fifo_y_normal_pop(MCInst &MI, InsnType &Insn,
                                         uint64_t Address,
                                         const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 9, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eYDecoderTable));
  Register dstReg = eYDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 18, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 18, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 18, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2aDecoderTable));
  Register pos_outReg = mRF2aDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 18, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 18, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 18, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2aDecoderTable));
  Register posReg = mRF2aDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDA_POP_dmy_lda_fifo_y_normal_ss_pop(MCInst &MI, InsnType &Insn,
                                            uint64_t Address,
                                            const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 9, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eYDecoderTable));
  Register dstReg = eYDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned sr_wdRegRawNumBits = 1;
  unsigned sr_wdRegRaw = fieldFromInstruction(Insn, 18, sr_wdRegRawNumBits);
  static_assert((1 << sr_wdRegRawNumBits) ==
                std::size(mSRFifo_wd_aDecoderTable));
  Register sr_wdReg = mSRFifo_wd_aDecoderTable[sr_wdRegRaw];
  if (!sr_wdReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(sr_wdReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 18, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 18, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2aDecoderTable));
  Register pos_outReg = mRF2aDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 18, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 18, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 18, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2aDecoderTable));
  Register posReg = mRF2aDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDA_POP_ebs8_dmy_lda_fifo_mxiby_fifo_1d_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 1;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 11, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eMXI_YsDecoderTable));
  Register dstReg = eMXI_YsDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 18, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 18, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 18, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2aDecoderTable));
  Register pos_outReg = mRF2aDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 18, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 18, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 18, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2aDecoderTable));
  Register posReg = mRF2aDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 15, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eMDecoderTable));
  Register modReg = eMDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDA_POP_ebs8_dmy_lda_fifo_mxiby_normal_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 1;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 11, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eMXI_YsDecoderTable));
  Register dstReg = eMXI_YsDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 18, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 18, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 18, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2aDecoderTable));
  Register pos_outReg = mRF2aDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 18, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 18, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 18, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2aDecoderTable));
  Register posReg = mRF2aDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDA_POP_ebs8_dmy_lda_fifo_mxiby_normal_ss_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 1;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 11, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eMXI_YsDecoderTable));
  Register dstReg = eMXI_YsDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned sr_wdRegRawNumBits = 1;
  unsigned sr_wdRegRaw = fieldFromInstruction(Insn, 18, sr_wdRegRawNumBits);
  static_assert((1 << sr_wdRegRawNumBits) ==
                std::size(mSRFifo_wd_aDecoderTable));
  Register sr_wdReg = mSRFifo_wd_aDecoderTable[sr_wdRegRaw];
  if (!sr_wdReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(sr_wdReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 18, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 18, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2aDecoderTable));
  Register pos_outReg = mRF2aDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 18, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 18, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 18, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2aDecoderTable));
  Register posReg = mRF2aDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDA_POP_fp4_dmy_lda_fifo_mxfp4_fifo_1d_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 1;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 11, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eMXF_YsDecoderTable));
  Register dstReg = eMXF_YsDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 18, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 18, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 18, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2aDecoderTable));
  Register pos_outReg = mRF2aDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 18, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 18, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 18, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2aDecoderTable));
  Register posReg = mRF2aDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 15, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eMDecoderTable));
  Register modReg = eMDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDA_POP_fp4_dmy_lda_fifo_mxfp4_normal_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 1;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 11, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eMXF_YsDecoderTable));
  Register dstReg = eMXF_YsDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 18, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 18, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 18, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2aDecoderTable));
  Register pos_outReg = mRF2aDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 18, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 18, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 18, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2aDecoderTable));
  Register posReg = mRF2aDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDA_POP_fp4_dmy_lda_fifo_mxfp4_normal_ss_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 1;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 11, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eMXF_YsDecoderTable));
  Register dstReg = eMXF_YsDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned sr_wdRegRawNumBits = 1;
  unsigned sr_wdRegRaw = fieldFromInstruction(Insn, 18, sr_wdRegRawNumBits);
  static_assert((1 << sr_wdRegRawNumBits) ==
                std::size(mSRFifo_wd_aDecoderTable));
  Register sr_wdReg = mSRFifo_wd_aDecoderTable[sr_wdRegRaw];
  if (!sr_wdReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(sr_wdReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 18, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 18, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2aDecoderTable));
  Register pos_outReg = mRF2aDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 18, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 18, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 18, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2aDecoderTable));
  Register posReg = mRF2aDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDA_POP_fp6_dmy_lda_fifo_fp6_fifo_1d_pop(MCInst &MI, InsnType &Insn,
                                                uint64_t Address,
                                                const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 9, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eYDecoderTable));
  Register dstReg = eYDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 18, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 18, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 18, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2aDecoderTable));
  Register pos_outReg = mRF2aDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 18, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 18, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 18, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2aDecoderTable));
  Register posReg = mRF2aDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 15, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eMDecoderTable));
  Register modReg = eMDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDA_POP_fp6_dmy_lda_fifo_fp6_normal_pop(MCInst &MI, InsnType &Insn,
                                               uint64_t Address,
                                               const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 9, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eYDecoderTable));
  Register dstReg = eYDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 18, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 18, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 18, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2aDecoderTable));
  Register pos_outReg = mRF2aDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 18, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 18, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 18, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2aDecoderTable));
  Register posReg = mRF2aDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDA_POP_fp6_dmy_lda_fifo_fp6_normal_ss_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 9, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eYDecoderTable));
  Register dstReg = eYDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned sr_wdRegRawNumBits = 1;
  unsigned sr_wdRegRaw = fieldFromInstruction(Insn, 18, sr_wdRegRawNumBits);
  static_assert((1 << sr_wdRegRawNumBits) ==
                std::size(mSRFifo_wd_aDecoderTable));
  Register sr_wdReg = mSRFifo_wd_aDecoderTable[sr_wdRegRaw];
  if (!sr_wdReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(sr_wdReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 18, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 18, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2aDecoderTable));
  Register pos_outReg = mRF2aDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 18, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 18, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 18, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2aDecoderTable));
  Register posReg = mRF2aDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDA_POP_fp6_dmy_lda_fifo_mxfp6_fifo_1d_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 1;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 11, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eMXF_YsDecoderTable));
  Register dstReg = eMXF_YsDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 18, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 18, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 18, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2aDecoderTable));
  Register pos_outReg = mRF2aDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 18, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 18, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 18, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2aDecoderTable));
  Register posReg = mRF2aDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 15, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eMDecoderTable));
  Register modReg = eMDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDA_POP_fp6_dmy_lda_fifo_mxfp6_normal_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 1;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 11, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eMXF_YsDecoderTable));
  Register dstReg = eMXF_YsDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 18, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 18, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 18, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2aDecoderTable));
  Register pos_outReg = mRF2aDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 18, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 18, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 18, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2aDecoderTable));
  Register posReg = mRF2aDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDA_POP_fp6_dmy_lda_fifo_mxfp6_normal_ss_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 1;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 11, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eMXF_YsDecoderTable));
  Register dstReg = eMXF_YsDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned sr_wdRegRawNumBits = 1;
  unsigned sr_wdRegRaw = fieldFromInstruction(Insn, 18, sr_wdRegRawNumBits);
  static_assert((1 << sr_wdRegRawNumBits) ==
                std::size(mSRFifo_wd_aDecoderTable));
  Register sr_wdReg = mSRFifo_wd_aDecoderTable[sr_wdRegRaw];
  if (!sr_wdReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(sr_wdReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 18, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 18, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2aDecoderTable));
  Register pos_outReg = mRF2aDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 18, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 18, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 18, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2aDecoderTable));
  Register posReg = mRF2aDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_2D_3(MCInst &MI, InsnType &Insn,
                                    uint64_t Address,
                                    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 5;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 5, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(mWbDecoderTable));
  Register dstReg = mWbDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 10, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 13, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 10, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 13, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_2D_4(MCInst &MI, InsnType &Insn,
                                    uint64_t Address,
                                    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 7, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eYDecoderTable));
  Register dstReg = eYDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 10, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 13, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 10, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 13, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_2D_CONV_fp8_fp4_dmx_ldb_conv_fp4z(MCInst &MI, InsnType &Insn,
                                             uint64_t Address,
                                             const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 5;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 5, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eF_ZaDecoderTable));
  Register dstReg = eF_ZaDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 10, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 13, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 10, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 13, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_2D_5(MCInst &MI, InsnType &Insn,
                                    uint64_t Address,
                                    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dst_outRegRawNumBits = 3;
  unsigned dst_outRegRaw = fieldFromInstruction(Insn, 7, dst_outRegRawNumBits);
  static_assert((1 << dst_outRegRawNumBits) == std::size(eIDecoderTable));
  Register dst_outReg = eIDecoderTable[dst_outRegRaw];
  if (!dst_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dst_outReg));

  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 10, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 13, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 7, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 10, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 13, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_2D(MCInst &MI, InsnType &Insn, uint64_t Address,
                                  const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 10, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 13, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 7, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 10, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 13, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_2D_UNPACK_2x_dmw_ldb_unpack_unpackS(MCInst &MI, InsnType &Insn,
                                               uint64_t Address,
                                               const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 4;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 6, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(mXbDecoderTable));
  Register dstReg = mXbDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 10, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 13, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 10, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 13, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_2D_UNPACK_2x_dmx_ldb_unpack_unpackS(MCInst &MI, InsnType &Insn,
                                               uint64_t Address,
                                               const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 7, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eYDecoderTable));
  Register dstReg = eYDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 10, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 13, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 10, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 13, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_2D_UNPACK_2x_dmx_ldb_unpack_z_unpackS(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 10, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 13, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRaw = fieldFromInstruction(Insn, 5, 5);
  if (dstRegRaw >= (1 << 5))
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createImm(dstRegRaw));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 10, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 13, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_2D_UNPACK_2x_dmx_ldb_unpack_zi_mI_idx_pm_E5_unpackS(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dst_outRegRawNumBits = 3;
  unsigned dst_outRegRaw = fieldFromInstruction(Insn, 7, dst_outRegRawNumBits);
  static_assert((1 << dst_outRegRawNumBits) == std::size(eIDecoderTable));
  Register dst_outReg = eIDecoderTable[dst_outRegRaw];
  if (!dst_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dst_outReg));

  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 10, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 13, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 7, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 10, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 13, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_2D_UNPACK_2x_dmx_ldb_unpack_zi_mI_idx_raw_E5_unpackS(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 10, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 13, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 7, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 10, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 13, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_2D_UNPACK(MCInst &MI, InsnType &Insn,
                                         uint64_t Address,
                                         const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 10, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 13, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRaw = fieldFromInstruction(Insn, 5, 5);
  if (dstRegRaw >= (1 << 5))
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createImm(dstRegRaw));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 10, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 13, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_2D_dmx_ldb_x(MCInst &MI, InsnType &Insn,
                                            uint64_t Address,
                                            const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 4;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 6, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(mXbDecoderTable));
  Register dstReg = mXbDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 10, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 13, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 10, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 13, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_2D_dmy_ldb_q(MCInst &MI, InsnType &Insn,
                                            uint64_t Address,
                                            const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 7, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(mQb_1K_MRDecoderTable));
  Register dstReg = mQb_1K_MRDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 10, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 13, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 10, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 13, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_2D_dmy_ldb_y(MCInst &MI, InsnType &Insn,
                                            uint64_t Address,
                                            const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 7, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eYDecoderTable));
  Register dstReg = eYDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 10, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 13, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 10, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 13, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_2D_2(MCInst &MI, InsnType &Insn,
                                    uint64_t Address,
                                    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dst_outRegRawNumBits = 3;
  unsigned dst_outRegRaw = fieldFromInstruction(Insn, 7, dst_outRegRawNumBits);
  static_assert((1 << dst_outRegRawNumBits) == std::size(eIDecoderTable));
  Register dst_outReg = eIDecoderTable[dst_outRegRaw];
  if (!dst_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dst_outReg));

  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 10, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 13, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 7, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 10, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 13, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_2D_1(MCInst &MI, InsnType &Insn,
                                    uint64_t Address,
                                    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 10, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 13, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 7, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 10, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 13, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_3D_5(MCInst &MI, InsnType &Insn,
                                    uint64_t Address,
                                    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 5;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 5, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(mWbDecoderTable));
  Register dstReg = mWbDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 10, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 13, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 13, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 10, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 13, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_3D_2(MCInst &MI, InsnType &Insn,
                                    uint64_t Address,
                                    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 7, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eYDecoderTable));
  Register dstReg = eYDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 10, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 13, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 13, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 10, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 13, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_3D_CONV_fp8_fp4_dmx_ldb_conv_fp4z(MCInst &MI, InsnType &Insn,
                                             uint64_t Address,
                                             const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 5;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 5, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eF_ZaDecoderTable));
  Register dstReg = eF_ZaDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 10, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 13, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 13, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 10, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 13, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_3D_1(MCInst &MI, InsnType &Insn,
                                    uint64_t Address,
                                    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dst_outRegRawNumBits = 3;
  unsigned dst_outRegRaw = fieldFromInstruction(Insn, 7, dst_outRegRawNumBits);
  static_assert((1 << dst_outRegRawNumBits) == std::size(eIDecoderTable));
  Register dst_outReg = eIDecoderTable[dst_outRegRaw];
  if (!dst_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dst_outReg));

  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 10, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 13, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 13, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 7, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 10, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 13, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_3D_4(MCInst &MI, InsnType &Insn,
                                    uint64_t Address,
                                    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 10, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 13, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 13, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 7, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 10, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 13, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_3D_UNPACK_2x_dmw_ldb_unpack_unpackS(MCInst &MI, InsnType &Insn,
                                               uint64_t Address,
                                               const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 4;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 6, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(mXbDecoderTable));
  Register dstReg = mXbDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 10, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 13, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 13, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 10, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 13, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_3D_UNPACK_2x_dmx_ldb_unpack_unpackS(MCInst &MI, InsnType &Insn,
                                               uint64_t Address,
                                               const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 7, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eYDecoderTable));
  Register dstReg = eYDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 10, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 13, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 13, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 10, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 13, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_3D_UNPACK_2x_dmx_ldb_unpack_z_unpackS(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 10, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 13, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 13, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRaw = fieldFromInstruction(Insn, 5, 5);
  if (dstRegRaw >= (1 << 5))
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createImm(dstRegRaw));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 10, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 13, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_3D_UNPACK_2x_dmx_ldb_unpack_zi_mI_idx_pm_E5_unpackS(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dst_outRegRawNumBits = 3;
  unsigned dst_outRegRaw = fieldFromInstruction(Insn, 7, dst_outRegRawNumBits);
  static_assert((1 << dst_outRegRawNumBits) == std::size(eIDecoderTable));
  Register dst_outReg = eIDecoderTable[dst_outRegRaw];
  if (!dst_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dst_outReg));

  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 10, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 13, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 13, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 7, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 10, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 13, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_3D_UNPACK_2x_dmx_ldb_unpack_zi_mI_idx_raw_E5_unpackS(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 10, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 13, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 13, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 7, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 10, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 13, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_3D_UNPACK(MCInst &MI, InsnType &Insn,
                                         uint64_t Address,
                                         const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 10, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 13, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 13, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRaw = fieldFromInstruction(Insn, 5, 5);
  if (dstRegRaw >= (1 << 5))
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createImm(dstRegRaw));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 10, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 13, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_3D_dmx_ldb_x(MCInst &MI, InsnType &Insn,
                                            uint64_t Address,
                                            const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 4;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 6, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(mXbDecoderTable));
  Register dstReg = mXbDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 10, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 13, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 13, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 10, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 13, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_3D_dmy_ldb_q(MCInst &MI, InsnType &Insn,
                                            uint64_t Address,
                                            const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 7, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(mQb_1K_MRDecoderTable));
  Register dstReg = mQb_1K_MRDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 10, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 13, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 13, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 10, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 13, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_3D_dmy_ldb_y(MCInst &MI, InsnType &Insn,
                                            uint64_t Address,
                                            const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 7, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eYDecoderTable));
  Register dstReg = eYDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 10, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 13, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 13, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 10, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 13, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_3D(MCInst &MI, InsnType &Insn, uint64_t Address,
                                  const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dst_outRegRawNumBits = 3;
  unsigned dst_outRegRaw = fieldFromInstruction(Insn, 7, dst_outRegRawNumBits);
  static_assert((1 << dst_outRegRawNumBits) == std::size(eIDecoderTable));
  Register dst_outReg = eIDecoderTable[dst_outRegRaw];
  if (!dst_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dst_outReg));

  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 10, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 13, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 13, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 7, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 10, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 13, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_3D_3(MCInst &MI, InsnType &Insn,
                                    uint64_t Address,
                                    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 10, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 13, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 13, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 7, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 10, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 13, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_FILLX(MCInst &MI, InsnType &Insn,
                                     uint64_t Address,
                                     const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const TargetRegisterClass &conf_e1RC = AIE4::mR30_fifo_step_e1RegClass;
  if (conf_e1RC.getNumRegs() != 1)
    return MCDisassembler::Fail;
  unsigned conf_e1Reg = conf_e1RC.getRegister(0);
  MI.addOperand(MCOperand::createReg(conf_e1Reg));

  const TargetRegisterClass &conf_lastRC = AIE4::mR30_fifo_step_e7RegClass;
  if (conf_lastRC.getNumRegs() != 1)
    return MCDisassembler::Fail;
  unsigned conf_lastReg = conf_lastRC.getRegister(0);
  MI.addOperand(MCOperand::createReg(conf_lastReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_FILL_normal_fill(MCInst &MI, InsnType &Insn,
                                                uint64_t Address,
                                                const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_FILL_normal_fill_ss(MCInst &MI, InsnType &Insn, uint64_t Address,
                               const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned sr_wdRegRawNumBits = 1;
  unsigned sr_wdRegRaw = fieldFromInstruction(Insn, 14, sr_wdRegRawNumBits);
  static_assert((1 << sr_wdRegRawNumBits) ==
                std::size(mSRFifo_wd_bDecoderTable));
  Register sr_wdReg = mSRFifo_wd_bDecoderTable[sr_wdRegRaw];
  if (!sr_wdReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(sr_wdReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_POPX_2D(MCInst &MI, InsnType &Insn,
                                       uint64_t Address,
                                       const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 4;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 4, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(mXbDecoderTable));
  Register dstReg = mXbDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 11, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  // --------------------- Ins ------------------------
  const TargetRegisterClass &conf_e1RC = AIE4::mR30_fifo_step_e1RegClass;
  if (conf_e1RC.getNumRegs() != 1)
    return MCDisassembler::Fail;
  unsigned conf_e1Reg = conf_e1RC.getRegister(0);
  MI.addOperand(MCOperand::createReg(conf_e1Reg));

  const TargetRegisterClass &conf_lastRC = AIE4::mR30_fifo_step_e7RegClass;
  if (conf_lastRC.getNumRegs() != 1)
    return MCDisassembler::Fail;
  unsigned conf_lastReg = conf_lastRC.getRegister(0);
  MI.addOperand(MCOperand::createReg(conf_lastReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 11, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_POPX_3D(MCInst &MI, InsnType &Insn,
                                       uint64_t Address,
                                       const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 4;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 4, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(mXbDecoderTable));
  Register dstReg = mXbDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 11, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 11, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  // --------------------- Ins ------------------------
  const TargetRegisterClass &conf_e1RC = AIE4::mR30_fifo_step_e1RegClass;
  if (conf_e1RC.getNumRegs() != 1)
    return MCDisassembler::Fail;
  unsigned conf_e1Reg = conf_e1RC.getRegister(0);
  MI.addOperand(MCOperand::createReg(conf_e1Reg));

  const TargetRegisterClass &conf_lastRC = AIE4::mR30_fifo_step_e7RegClass;
  if (conf_lastRC.getNumRegs() != 1)
    return MCDisassembler::Fail;
  unsigned conf_lastReg = conf_lastRC.getRegister(0);
  MI.addOperand(MCOperand::createReg(conf_lastReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 11, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POPX_fifo_1d_popx(MCInst &MI, InsnType &Insn, uint64_t Address,
                             const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 4;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 4, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(mXbDecoderTable));
  Register dstReg = mXbDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const TargetRegisterClass &conf_e1RC = AIE4::mR30_fifo_step_e1RegClass;
  if (conf_e1RC.getNumRegs() != 1)
    return MCDisassembler::Fail;
  unsigned conf_e1Reg = conf_e1RC.getRegister(0);
  MI.addOperand(MCOperand::createReg(conf_e1Reg));

  const TargetRegisterClass &conf_lastRC = AIE4::mR30_fifo_step_e7RegClass;
  if (conf_lastRC.getNumRegs() != 1)
    return MCDisassembler::Fail;
  unsigned conf_lastReg = conf_lastRC.getRegister(0);
  MI.addOperand(MCOperand::createReg(conf_lastReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 11, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eMDecoderTable));
  Register modReg = eMDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_POPX_normal_popx(MCInst &MI, InsnType &Insn,
                                                uint64_t Address,
                                                const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 4;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 4, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(mXbDecoderTable));
  Register dstReg = mXbDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const TargetRegisterClass &conf_e1RC = AIE4::mR30_fifo_step_e1RegClass;
  if (conf_e1RC.getNumRegs() != 1)
    return MCDisassembler::Fail;
  unsigned conf_e1Reg = conf_e1RC.getRegister(0);
  MI.addOperand(MCOperand::createReg(conf_e1Reg));

  const TargetRegisterClass &conf_lastRC = AIE4::mR30_fifo_step_e7RegClass;
  if (conf_lastRC.getNumRegs() != 1)
    return MCDisassembler::Fail;
  unsigned conf_lastReg = conf_lastRC.getRegister(0);
  MI.addOperand(MCOperand::createReg(conf_lastReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_2D_dmy_ldb_fifo2_dmy_ldb_fifo_mxfy_fifo_2d_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 1;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 14, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eMXF_YsDecoderTable));
  Register dstReg = eMXF_YsDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 18, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 18, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 18, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 15, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 18, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 18, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 18, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 15, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_2D_6(MCInst &MI, InsnType &Insn,
                                        uint64_t Address,
                                        const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 1;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 14, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eMXI_YsDecoderTable));
  Register dstReg = eMXI_YsDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 18, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 18, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 18, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 15, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 18, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 18, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 18, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 15, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_2D_4(MCInst &MI, InsnType &Insn,
                                        uint64_t Address,
                                        const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 11, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRaw = fieldFromInstruction(Insn, 4, 5);
  if (dstRegRaw >= (1 << 5))
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createImm(dstRegRaw));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 11, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_2D_1(MCInst &MI, InsnType &Insn,
                                        uint64_t Address,
                                        const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dst_outRegRawNumBits = 3;
  unsigned dst_outRegRaw = fieldFromInstruction(Insn, 6, dst_outRegRawNumBits);
  static_assert((1 << dst_outRegRawNumBits) == std::size(eIDecoderTable));
  Register dst_outReg = eIDecoderTable[dst_outRegRaw];
  if (!dst_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dst_outReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 11, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 6, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 11, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_2D_2(MCInst &MI, InsnType &Insn,
                                        uint64_t Address,
                                        const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 11, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 6, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 11, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_2D_5(MCInst &MI, InsnType &Insn,
                                        uint64_t Address,
                                        const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 11, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRaw = fieldFromInstruction(Insn, 3, 5);
  if (dstRegRaw >= (1 << 5))
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createImm(dstRegRaw));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 11, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_2D_8(MCInst &MI, InsnType &Insn,
                                        uint64_t Address,
                                        const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dst_outRegRawNumBits = 3;
  unsigned dst_outRegRaw = fieldFromInstruction(Insn, 5, dst_outRegRawNumBits);
  static_assert((1 << dst_outRegRawNumBits) == std::size(eIDecoderTable));
  Register dst_outReg = eIDecoderTable[dst_outRegRaw];
  if (!dst_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dst_outReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 11, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 5, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 11, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_2D(MCInst &MI, InsnType &Insn,
                                      uint64_t Address,
                                      const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 11, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 5, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 11, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_2D_dmy_ldb_fifo_dmy_ldb_fifo_x(MCInst &MI, InsnType &Insn,
                                              uint64_t Address,
                                              const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 4;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 4, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(mXbDecoderTable));
  Register dstReg = mXbDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 11, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 11, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_2D_3(MCInst &MI, InsnType &Insn,
                                        uint64_t Address,
                                        const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 5, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eYDecoderTable));
  Register dstReg = eYDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 11, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 11, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_2D_dmy_ldb_fifo_dmy_ldb_fifo_zf(MCInst &MI, InsnType &Insn,
                                               uint64_t Address,
                                               const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 5;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 3, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eF_ZaDecoderTable));
  Register dstReg = eF_ZaDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 11, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 11, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_3D_dmy_ldb_fifo2_dmy_ldb_fifo_mxfy_fifo_3d_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 1;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 14, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eMXF_YsDecoderTable));
  Register dstReg = eMXF_YsDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 18, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 18, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 18, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 15, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 15, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 18, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 18, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 18, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 15, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_3D_3(MCInst &MI, InsnType &Insn,
                                        uint64_t Address,
                                        const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 1;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 14, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eMXI_YsDecoderTable));
  Register dstReg = eMXI_YsDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 18, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 18, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 18, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 15, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 15, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 18, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 18, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 18, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 15, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_3D_4(MCInst &MI, InsnType &Insn,
                                        uint64_t Address,
                                        const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 11, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 11, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRaw = fieldFromInstruction(Insn, 4, 5);
  if (dstRegRaw >= (1 << 5))
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createImm(dstRegRaw));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 11, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_3D_1(MCInst &MI, InsnType &Insn,
                                        uint64_t Address,
                                        const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dst_outRegRawNumBits = 3;
  unsigned dst_outRegRaw = fieldFromInstruction(Insn, 6, dst_outRegRawNumBits);
  static_assert((1 << dst_outRegRawNumBits) == std::size(eIDecoderTable));
  Register dst_outReg = eIDecoderTable[dst_outRegRaw];
  if (!dst_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dst_outReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 11, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 11, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 6, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 11, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_3D_8(MCInst &MI, InsnType &Insn,
                                        uint64_t Address,
                                        const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 11, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 11, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 6, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 11, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_3D(MCInst &MI, InsnType &Insn,
                                      uint64_t Address,
                                      const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 11, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 11, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRaw = fieldFromInstruction(Insn, 3, 5);
  if (dstRegRaw >= (1 << 5))
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createImm(dstRegRaw));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 11, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_3D_5(MCInst &MI, InsnType &Insn,
                                        uint64_t Address,
                                        const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dst_outRegRawNumBits = 3;
  unsigned dst_outRegRaw = fieldFromInstruction(Insn, 5, dst_outRegRawNumBits);
  static_assert((1 << dst_outRegRawNumBits) == std::size(eIDecoderTable));
  Register dst_outReg = eIDecoderTable[dst_outRegRaw];
  if (!dst_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dst_outReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 11, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 11, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 5, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 11, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_3D_6(MCInst &MI, InsnType &Insn,
                                        uint64_t Address,
                                        const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 11, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 11, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 5, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 11, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_3D_dmy_ldb_fifo_dmy_ldb_fifo_x(MCInst &MI, InsnType &Insn,
                                              uint64_t Address,
                                              const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 4;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 4, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(mXbDecoderTable));
  Register dstReg = mXbDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 11, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 11, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 11, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_3D_7(MCInst &MI, InsnType &Insn,
                                        uint64_t Address,
                                        const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 5, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eYDecoderTable));
  Register dstReg = eYDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 11, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 11, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 11, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_3D_dmy_ldb_fifo_dmy_ldb_fifo_zf(MCInst &MI, InsnType &Insn,
                                               uint64_t Address,
                                               const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 5;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 3, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eF_ZaDecoderTable));
  Register dstReg = eF_ZaDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 11, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 11, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 11, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_UNPACK_4x_dmy_ldb_fifo_unpack_4x_unpackSign0(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 5, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eYDecoderTable));
  Register dstReg = eYDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned sr_wdRegRawNumBits = 1;
  unsigned sr_wdRegRaw = fieldFromInstruction(Insn, 14, sr_wdRegRawNumBits);
  static_assert((1 << sr_wdRegRawNumBits) ==
                std::size(mSRFifo_wd_bDecoderTable));
  Register sr_wdReg = mSRFifo_wd_bDecoderTable[sr_wdRegRaw];
  if (!sr_wdReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(sr_wdReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_UNPACK_4x_dmy_ldb_fifo_unpack_4x_unpackSign1(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 5, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eYDecoderTable));
  Register dstReg = eYDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned sr_wdRegRawNumBits = 1;
  unsigned sr_wdRegRaw = fieldFromInstruction(Insn, 14, sr_wdRegRawNumBits);
  static_assert((1 << sr_wdRegRawNumBits) ==
                std::size(mSRFifo_wd_bDecoderTable));
  Register sr_wdReg = mSRFifo_wd_bDecoderTable[sr_wdRegRaw];
  if (!sr_wdReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(sr_wdReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_UNPACK_4x_dmy_ldb_fifo_unpack_4x_z_unpackSign0(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned sr_wdRegRawNumBits = 1;
  unsigned sr_wdRegRaw = fieldFromInstruction(Insn, 14, sr_wdRegRawNumBits);
  static_assert((1 << sr_wdRegRawNumBits) ==
                std::size(mSRFifo_wd_bDecoderTable));
  Register sr_wdReg = mSRFifo_wd_bDecoderTable[sr_wdRegRaw];
  if (!sr_wdReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(sr_wdReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRaw = fieldFromInstruction(Insn, 4, 5);
  if (dstRegRaw >= (1 << 5))
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createImm(dstRegRaw));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_UNPACK_4x_dmy_ldb_fifo_unpack_4x_z_unpackSign1(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned sr_wdRegRawNumBits = 1;
  unsigned sr_wdRegRaw = fieldFromInstruction(Insn, 14, sr_wdRegRawNumBits);
  static_assert((1 << sr_wdRegRawNumBits) ==
                std::size(mSRFifo_wd_bDecoderTable));
  Register sr_wdReg = mSRFifo_wd_bDecoderTable[sr_wdRegRaw];
  if (!sr_wdReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(sr_wdReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRaw = fieldFromInstruction(Insn, 4, 5);
  if (dstRegRaw >= (1 << 5))
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createImm(dstRegRaw));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_UNPACK_4x_dmy_ldb_fifo_unpack_4x_zi_mI_idx_pm_E6_unpackSign0(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned sr_wdRegRawNumBits = 1;
  unsigned sr_wdRegRaw = fieldFromInstruction(Insn, 14, sr_wdRegRawNumBits);
  static_assert((1 << sr_wdRegRawNumBits) ==
                std::size(mSRFifo_wd_bDecoderTable));
  Register sr_wdReg = mSRFifo_wd_bDecoderTable[sr_wdRegRaw];
  if (!sr_wdReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(sr_wdReg));

  const unsigned dst_outRegRawNumBits = 3;
  unsigned dst_outRegRaw = fieldFromInstruction(Insn, 5, dst_outRegRawNumBits);
  static_assert((1 << dst_outRegRawNumBits) == std::size(eIDecoderTable));
  Register dst_outReg = eIDecoderTable[dst_outRegRaw];
  if (!dst_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dst_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 5, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_UNPACK_4x_dmy_ldb_fifo_unpack_4x_zi_mI_idx_pm_E6_unpackSign1(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned sr_wdRegRawNumBits = 1;
  unsigned sr_wdRegRaw = fieldFromInstruction(Insn, 14, sr_wdRegRawNumBits);
  static_assert((1 << sr_wdRegRawNumBits) ==
                std::size(mSRFifo_wd_bDecoderTable));
  Register sr_wdReg = mSRFifo_wd_bDecoderTable[sr_wdRegRaw];
  if (!sr_wdReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(sr_wdReg));

  const unsigned dst_outRegRawNumBits = 3;
  unsigned dst_outRegRaw = fieldFromInstruction(Insn, 5, dst_outRegRawNumBits);
  static_assert((1 << dst_outRegRawNumBits) == std::size(eIDecoderTable));
  Register dst_outReg = eIDecoderTable[dst_outRegRaw];
  if (!dst_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dst_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 5, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_UNPACK_4x_dmy_ldb_fifo_unpack_4x_zi_mI_idx_raw_E6_unpackSign0(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned sr_wdRegRawNumBits = 1;
  unsigned sr_wdRegRaw = fieldFromInstruction(Insn, 14, sr_wdRegRawNumBits);
  static_assert((1 << sr_wdRegRawNumBits) ==
                std::size(mSRFifo_wd_bDecoderTable));
  Register sr_wdReg = mSRFifo_wd_bDecoderTable[sr_wdRegRaw];
  if (!sr_wdReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(sr_wdReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 5, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_UNPACK_4x_dmy_ldb_fifo_unpack_4x_zi_mI_idx_raw_E6_unpackSign1(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned sr_wdRegRawNumBits = 1;
  unsigned sr_wdRegRaw = fieldFromInstruction(Insn, 14, sr_wdRegRawNumBits);
  static_assert((1 << sr_wdRegRawNumBits) ==
                std::size(mSRFifo_wd_bDecoderTable));
  Register sr_wdReg = mSRFifo_wd_bDecoderTable[sr_wdRegRaw];
  if (!sr_wdReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(sr_wdReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 5, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_UNPACK_8x_dmy_ldb_fifo_unpack_8x_unpackSign0(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 5, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eYDecoderTable));
  Register dstReg = eYDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned sr_wdRegRawNumBits = 1;
  unsigned sr_wdRegRaw = fieldFromInstruction(Insn, 14, sr_wdRegRawNumBits);
  static_assert((1 << sr_wdRegRawNumBits) ==
                std::size(mSRFifo_wd_bDecoderTable));
  Register sr_wdReg = mSRFifo_wd_bDecoderTable[sr_wdRegRaw];
  if (!sr_wdReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(sr_wdReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_UNPACK_8x_dmy_ldb_fifo_unpack_8x_unpackSign1(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 5, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eYDecoderTable));
  Register dstReg = eYDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned sr_wdRegRawNumBits = 1;
  unsigned sr_wdRegRaw = fieldFromInstruction(Insn, 14, sr_wdRegRawNumBits);
  static_assert((1 << sr_wdRegRawNumBits) ==
                std::size(mSRFifo_wd_bDecoderTable));
  Register sr_wdReg = mSRFifo_wd_bDecoderTable[sr_wdRegRaw];
  if (!sr_wdReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(sr_wdReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_UNPACK_8x_dmy_ldb_fifo_unpack_8x_z_unpackSign0(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned sr_wdRegRawNumBits = 1;
  unsigned sr_wdRegRaw = fieldFromInstruction(Insn, 14, sr_wdRegRawNumBits);
  static_assert((1 << sr_wdRegRawNumBits) ==
                std::size(mSRFifo_wd_bDecoderTable));
  Register sr_wdReg = mSRFifo_wd_bDecoderTable[sr_wdRegRaw];
  if (!sr_wdReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(sr_wdReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRaw = fieldFromInstruction(Insn, 4, 5);
  if (dstRegRaw >= (1 << 5))
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createImm(dstRegRaw));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_UNPACK_8x_dmy_ldb_fifo_unpack_8x_z_unpackSign1(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned sr_wdRegRawNumBits = 1;
  unsigned sr_wdRegRaw = fieldFromInstruction(Insn, 14, sr_wdRegRawNumBits);
  static_assert((1 << sr_wdRegRawNumBits) ==
                std::size(mSRFifo_wd_bDecoderTable));
  Register sr_wdReg = mSRFifo_wd_bDecoderTable[sr_wdRegRaw];
  if (!sr_wdReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(sr_wdReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRaw = fieldFromInstruction(Insn, 4, 5);
  if (dstRegRaw >= (1 << 5))
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createImm(dstRegRaw));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_UNPACK_8x_dmy_ldb_fifo_unpack_8x_zi_mI_idx_pm_E6_unpackSign0(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned sr_wdRegRawNumBits = 1;
  unsigned sr_wdRegRaw = fieldFromInstruction(Insn, 14, sr_wdRegRawNumBits);
  static_assert((1 << sr_wdRegRawNumBits) ==
                std::size(mSRFifo_wd_bDecoderTable));
  Register sr_wdReg = mSRFifo_wd_bDecoderTable[sr_wdRegRaw];
  if (!sr_wdReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(sr_wdReg));

  const unsigned dst_outRegRawNumBits = 3;
  unsigned dst_outRegRaw = fieldFromInstruction(Insn, 5, dst_outRegRawNumBits);
  static_assert((1 << dst_outRegRawNumBits) == std::size(eIDecoderTable));
  Register dst_outReg = eIDecoderTable[dst_outRegRaw];
  if (!dst_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dst_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 5, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_UNPACK_8x_dmy_ldb_fifo_unpack_8x_zi_mI_idx_pm_E6_unpackSign1(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned sr_wdRegRawNumBits = 1;
  unsigned sr_wdRegRaw = fieldFromInstruction(Insn, 14, sr_wdRegRawNumBits);
  static_assert((1 << sr_wdRegRawNumBits) ==
                std::size(mSRFifo_wd_bDecoderTable));
  Register sr_wdReg = mSRFifo_wd_bDecoderTable[sr_wdRegRaw];
  if (!sr_wdReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(sr_wdReg));

  const unsigned dst_outRegRawNumBits = 3;
  unsigned dst_outRegRaw = fieldFromInstruction(Insn, 5, dst_outRegRawNumBits);
  static_assert((1 << dst_outRegRawNumBits) == std::size(eIDecoderTable));
  Register dst_outReg = eIDecoderTable[dst_outRegRaw];
  if (!dst_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dst_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 5, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_UNPACK_8x_dmy_ldb_fifo_unpack_8x_zi_mI_idx_raw_E6_unpackSign0(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned sr_wdRegRawNumBits = 1;
  unsigned sr_wdRegRaw = fieldFromInstruction(Insn, 14, sr_wdRegRawNumBits);
  static_assert((1 << sr_wdRegRawNumBits) ==
                std::size(mSRFifo_wd_bDecoderTable));
  Register sr_wdReg = mSRFifo_wd_bDecoderTable[sr_wdRegRaw];
  if (!sr_wdReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(sr_wdReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 5, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_UNPACK_8x_dmy_ldb_fifo_unpack_8x_zi_mI_idx_raw_E6_unpackSign1(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned sr_wdRegRawNumBits = 1;
  unsigned sr_wdRegRaw = fieldFromInstruction(Insn, 14, sr_wdRegRawNumBits);
  static_assert((1 << sr_wdRegRawNumBits) ==
                std::size(mSRFifo_wd_bDecoderTable));
  Register sr_wdReg = mSRFifo_wd_bDecoderTable[sr_wdRegRaw];
  if (!sr_wdReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(sr_wdReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 5, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_dmy_ldb_fifo2_dmy_ldb_fifo_mxfy_fifo_1d_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 1;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 14, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eMXF_YsDecoderTable));
  Register dstReg = eMXF_YsDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 18, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 18, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 18, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 18, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 18, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 18, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 15, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eMDecoderTable));
  Register modReg = eMDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_dmy_ldb_fifo2_dmy_ldb_fifo_mxfy_normal_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 1;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 14, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eMXF_YsDecoderTable));
  Register dstReg = eMXF_YsDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 18, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 18, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 18, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 18, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 18, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 18, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_dmy_ldb_fifo2_dmy_ldb_fifo_mxfy_normal_ss_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 1;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 14, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eMXF_YsDecoderTable));
  Register dstReg = eMXF_YsDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned sr_wdRegRawNumBits = 1;
  unsigned sr_wdRegRaw = fieldFromInstruction(Insn, 18, sr_wdRegRawNumBits);
  static_assert((1 << sr_wdRegRawNumBits) ==
                std::size(mSRFifo_wd_bDecoderTable));
  Register sr_wdReg = mSRFifo_wd_bDecoderTable[sr_wdRegRaw];
  if (!sr_wdReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(sr_wdReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 18, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 18, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 18, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 18, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 18, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_dmy_ldb_fifo2_dmy_ldb_fifo_mxiy_fifo_1d_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 1;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 14, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eMXI_YsDecoderTable));
  Register dstReg = eMXI_YsDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 18, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 18, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 18, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 18, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 18, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 18, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 15, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eMDecoderTable));
  Register modReg = eMDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_dmy_ldb_fifo2_dmy_ldb_fifo_mxiy_normal_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 1;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 14, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eMXI_YsDecoderTable));
  Register dstReg = eMXI_YsDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 18, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 18, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 18, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 18, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 18, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 18, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_dmy_ldb_fifo2_dmy_ldb_fifo_mxiy_normal_ss_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 1;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 14, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eMXI_YsDecoderTable));
  Register dstReg = eMXI_YsDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned sr_wdRegRawNumBits = 1;
  unsigned sr_wdRegRaw = fieldFromInstruction(Insn, 18, sr_wdRegRawNumBits);
  static_assert((1 << sr_wdRegRawNumBits) ==
                std::size(mSRFifo_wd_bDecoderTable));
  Register sr_wdReg = mSRFifo_wd_bDecoderTable[sr_wdRegRaw];
  if (!sr_wdReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(sr_wdReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 18, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 18, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 18, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 18, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 18, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_mxfz_fifo_1d_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRaw = fieldFromInstruction(Insn, 4, 5);
  if (dstRegRaw >= (1 << 5))
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createImm(dstRegRaw));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 11, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eMDecoderTable));
  Register modReg = eMDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_mxfz_idx_fifo_1d_pop_mI_idx_pm_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dst_outRegRawNumBits = 3;
  unsigned dst_outRegRaw = fieldFromInstruction(Insn, 6, dst_outRegRawNumBits);
  static_assert((1 << dst_outRegRawNumBits) == std::size(eIDecoderTable));
  Register dst_outReg = eIDecoderTable[dst_outRegRaw];
  if (!dst_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dst_outReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 6, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 11, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eMDecoderTable));
  Register modReg = eMDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_mxfz_idx_fifo_1d_pop_mI_idx_raw_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 6, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 11, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eMDecoderTable));
  Register modReg = eMDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_mxfz_idx_normal_pop_mI_idx_pm_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dst_outRegRawNumBits = 3;
  unsigned dst_outRegRaw = fieldFromInstruction(Insn, 6, dst_outRegRawNumBits);
  static_assert((1 << dst_outRegRawNumBits) == std::size(eIDecoderTable));
  Register dst_outReg = eIDecoderTable[dst_outRegRaw];
  if (!dst_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dst_outReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 6, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_mxfz_idx_normal_pop_mI_idx_raw_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 6, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_mxfz_idx_normal_ss_pop_mI_idx_pm_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned sr_wdRegRawNumBits = 1;
  unsigned sr_wdRegRaw = fieldFromInstruction(Insn, 14, sr_wdRegRawNumBits);
  static_assert((1 << sr_wdRegRawNumBits) ==
                std::size(mSRFifo_wd_bDecoderTable));
  Register sr_wdReg = mSRFifo_wd_bDecoderTable[sr_wdRegRaw];
  if (!sr_wdReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(sr_wdReg));

  const unsigned dst_outRegRawNumBits = 3;
  unsigned dst_outRegRaw = fieldFromInstruction(Insn, 6, dst_outRegRawNumBits);
  static_assert((1 << dst_outRegRawNumBits) == std::size(eIDecoderTable));
  Register dst_outReg = eIDecoderTable[dst_outRegRaw];
  if (!dst_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dst_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 6, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_mxfz_idx_normal_ss_pop_mI_idx_raw_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned sr_wdRegRawNumBits = 1;
  unsigned sr_wdRegRaw = fieldFromInstruction(Insn, 14, sr_wdRegRawNumBits);
  static_assert((1 << sr_wdRegRawNumBits) ==
                std::size(mSRFifo_wd_bDecoderTable));
  Register sr_wdReg = mSRFifo_wd_bDecoderTable[sr_wdRegRaw];
  if (!sr_wdReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(sr_wdReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 6, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_mxfz_normal_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRaw = fieldFromInstruction(Insn, 4, 5);
  if (dstRegRaw >= (1 << 5))
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createImm(dstRegRaw));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_mxfz_normal_ss_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned sr_wdRegRawNumBits = 1;
  unsigned sr_wdRegRaw = fieldFromInstruction(Insn, 14, sr_wdRegRawNumBits);
  static_assert((1 << sr_wdRegRawNumBits) ==
                std::size(mSRFifo_wd_bDecoderTable));
  Register sr_wdReg = mSRFifo_wd_bDecoderTable[sr_wdRegRaw];
  if (!sr_wdReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(sr_wdReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRaw = fieldFromInstruction(Insn, 4, 5);
  if (dstRegRaw >= (1 << 5))
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createImm(dstRegRaw));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_mxiz_fifo_1d_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRaw = fieldFromInstruction(Insn, 4, 5);
  if (dstRegRaw >= (1 << 5))
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createImm(dstRegRaw));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 11, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eMDecoderTable));
  Register modReg = eMDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_mxiz_idx_fifo_1d_pop_mI_idx_pm_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dst_outRegRawNumBits = 3;
  unsigned dst_outRegRaw = fieldFromInstruction(Insn, 6, dst_outRegRawNumBits);
  static_assert((1 << dst_outRegRawNumBits) == std::size(eIDecoderTable));
  Register dst_outReg = eIDecoderTable[dst_outRegRaw];
  if (!dst_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dst_outReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 6, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 11, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eMDecoderTable));
  Register modReg = eMDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_mxiz_idx_fifo_1d_pop_mI_idx_raw_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 6, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 11, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eMDecoderTable));
  Register modReg = eMDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_mxiz_idx_normal_pop_mI_idx_pm_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dst_outRegRawNumBits = 3;
  unsigned dst_outRegRaw = fieldFromInstruction(Insn, 6, dst_outRegRawNumBits);
  static_assert((1 << dst_outRegRawNumBits) == std::size(eIDecoderTable));
  Register dst_outReg = eIDecoderTable[dst_outRegRaw];
  if (!dst_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dst_outReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 6, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_mxiz_idx_normal_pop_mI_idx_raw_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 6, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_mxiz_idx_normal_ss_pop_mI_idx_pm_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned sr_wdRegRawNumBits = 1;
  unsigned sr_wdRegRaw = fieldFromInstruction(Insn, 14, sr_wdRegRawNumBits);
  static_assert((1 << sr_wdRegRawNumBits) ==
                std::size(mSRFifo_wd_bDecoderTable));
  Register sr_wdReg = mSRFifo_wd_bDecoderTable[sr_wdRegRaw];
  if (!sr_wdReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(sr_wdReg));

  const unsigned dst_outRegRawNumBits = 3;
  unsigned dst_outRegRaw = fieldFromInstruction(Insn, 6, dst_outRegRawNumBits);
  static_assert((1 << dst_outRegRawNumBits) == std::size(eIDecoderTable));
  Register dst_outReg = eIDecoderTable[dst_outRegRaw];
  if (!dst_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dst_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 6, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_mxiz_idx_normal_ss_pop_mI_idx_raw_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned sr_wdRegRawNumBits = 1;
  unsigned sr_wdRegRaw = fieldFromInstruction(Insn, 14, sr_wdRegRawNumBits);
  static_assert((1 << sr_wdRegRawNumBits) ==
                std::size(mSRFifo_wd_bDecoderTable));
  Register sr_wdReg = mSRFifo_wd_bDecoderTable[sr_wdRegRaw];
  if (!sr_wdReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(sr_wdReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 6, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_mxiz_normal_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRaw = fieldFromInstruction(Insn, 4, 5);
  if (dstRegRaw >= (1 << 5))
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createImm(dstRegRaw));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_mxiz_normal_ss_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned sr_wdRegRawNumBits = 1;
  unsigned sr_wdRegRaw = fieldFromInstruction(Insn, 14, sr_wdRegRawNumBits);
  static_assert((1 << sr_wdRegRawNumBits) ==
                std::size(mSRFifo_wd_bDecoderTable));
  Register sr_wdReg = mSRFifo_wd_bDecoderTable[sr_wdRegRaw];
  if (!sr_wdReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(sr_wdReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRaw = fieldFromInstruction(Insn, 4, 5);
  if (dstRegRaw >= (1 << 5))
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createImm(dstRegRaw));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_qzf_fifo_1d_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRaw = fieldFromInstruction(Insn, 3, 5);
  if (dstRegRaw >= (1 << 5))
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createImm(dstRegRaw));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 11, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eMDecoderTable));
  Register modReg = eMDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_qzf_normal_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRaw = fieldFromInstruction(Insn, 3, 5);
  if (dstRegRaw >= (1 << 5))
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createImm(dstRegRaw));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_qzf_normal_ss_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned sr_wdRegRawNumBits = 1;
  unsigned sr_wdRegRaw = fieldFromInstruction(Insn, 14, sr_wdRegRawNumBits);
  static_assert((1 << sr_wdRegRawNumBits) ==
                std::size(mSRFifo_wd_bDecoderTable));
  Register sr_wdReg = mSRFifo_wd_bDecoderTable[sr_wdRegRaw];
  if (!sr_wdReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(sr_wdReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRaw = fieldFromInstruction(Insn, 3, 5);
  if (dstRegRaw >= (1 << 5))
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createImm(dstRegRaw));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_qzf_idx_fifo_1d_pop_mI_idx_pm_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dst_outRegRawNumBits = 3;
  unsigned dst_outRegRaw = fieldFromInstruction(Insn, 5, dst_outRegRawNumBits);
  static_assert((1 << dst_outRegRawNumBits) == std::size(eIDecoderTable));
  Register dst_outReg = eIDecoderTable[dst_outRegRaw];
  if (!dst_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dst_outReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 5, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 11, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eMDecoderTable));
  Register modReg = eMDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_qzf_idx_fifo_1d_pop_mI_idx_raw_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 5, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 11, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eMDecoderTable));
  Register modReg = eMDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_qzf_idx_normal_pop_mI_idx_pm_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dst_outRegRawNumBits = 3;
  unsigned dst_outRegRaw = fieldFromInstruction(Insn, 5, dst_outRegRawNumBits);
  static_assert((1 << dst_outRegRawNumBits) == std::size(eIDecoderTable));
  Register dst_outReg = eIDecoderTable[dst_outRegRaw];
  if (!dst_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dst_outReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 5, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_qzf_idx_normal_pop_mI_idx_raw_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 5, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_qzf_idx_normal_ss_pop_mI_idx_pm_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned sr_wdRegRawNumBits = 1;
  unsigned sr_wdRegRaw = fieldFromInstruction(Insn, 14, sr_wdRegRawNumBits);
  static_assert((1 << sr_wdRegRawNumBits) ==
                std::size(mSRFifo_wd_bDecoderTable));
  Register sr_wdReg = mSRFifo_wd_bDecoderTable[sr_wdRegRaw];
  if (!sr_wdReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(sr_wdReg));

  const unsigned dst_outRegRawNumBits = 3;
  unsigned dst_outRegRaw = fieldFromInstruction(Insn, 5, dst_outRegRawNumBits);
  static_assert((1 << dst_outRegRawNumBits) == std::size(eIDecoderTable));
  Register dst_outReg = eIDecoderTable[dst_outRegRaw];
  if (!dst_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dst_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 5, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_qzf_idx_normal_ss_pop_mI_idx_raw_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned sr_wdRegRawNumBits = 1;
  unsigned sr_wdRegRaw = fieldFromInstruction(Insn, 14, sr_wdRegRawNumBits);
  static_assert((1 << sr_wdRegRawNumBits) ==
                std::size(mSRFifo_wd_bDecoderTable));
  Register sr_wdReg = mSRFifo_wd_bDecoderTable[sr_wdRegRaw];
  if (!sr_wdReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(sr_wdReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 5, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_qzi_fifo_1d_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRaw = fieldFromInstruction(Insn, 3, 5);
  if (dstRegRaw >= (1 << 5))
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createImm(dstRegRaw));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 11, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eMDecoderTable));
  Register modReg = eMDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_qzi_normal_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRaw = fieldFromInstruction(Insn, 3, 5);
  if (dstRegRaw >= (1 << 5))
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createImm(dstRegRaw));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_qzi_normal_ss_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned sr_wdRegRawNumBits = 1;
  unsigned sr_wdRegRaw = fieldFromInstruction(Insn, 14, sr_wdRegRawNumBits);
  static_assert((1 << sr_wdRegRawNumBits) ==
                std::size(mSRFifo_wd_bDecoderTable));
  Register sr_wdReg = mSRFifo_wd_bDecoderTable[sr_wdRegRaw];
  if (!sr_wdReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(sr_wdReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRaw = fieldFromInstruction(Insn, 3, 5);
  if (dstRegRaw >= (1 << 5))
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createImm(dstRegRaw));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_qzi_idx_fifo_1d_pop_mI_idx_pm_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dst_outRegRawNumBits = 3;
  unsigned dst_outRegRaw = fieldFromInstruction(Insn, 5, dst_outRegRawNumBits);
  static_assert((1 << dst_outRegRawNumBits) == std::size(eIDecoderTable));
  Register dst_outReg = eIDecoderTable[dst_outRegRaw];
  if (!dst_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dst_outReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 5, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 11, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eMDecoderTable));
  Register modReg = eMDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_qzi_idx_fifo_1d_pop_mI_idx_raw_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 5, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 11, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eMDecoderTable));
  Register modReg = eMDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_qzi_idx_normal_pop_mI_idx_pm_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dst_outRegRawNumBits = 3;
  unsigned dst_outRegRaw = fieldFromInstruction(Insn, 5, dst_outRegRawNumBits);
  static_assert((1 << dst_outRegRawNumBits) == std::size(eIDecoderTable));
  Register dst_outReg = eIDecoderTable[dst_outRegRaw];
  if (!dst_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dst_outReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 5, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_qzi_idx_normal_pop_mI_idx_raw_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 5, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_qzi_idx_normal_ss_pop_mI_idx_pm_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned sr_wdRegRawNumBits = 1;
  unsigned sr_wdRegRaw = fieldFromInstruction(Insn, 14, sr_wdRegRawNumBits);
  static_assert((1 << sr_wdRegRawNumBits) ==
                std::size(mSRFifo_wd_bDecoderTable));
  Register sr_wdReg = mSRFifo_wd_bDecoderTable[sr_wdRegRaw];
  if (!sr_wdReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(sr_wdReg));

  const unsigned dst_outRegRawNumBits = 3;
  unsigned dst_outRegRaw = fieldFromInstruction(Insn, 5, dst_outRegRawNumBits);
  static_assert((1 << dst_outRegRawNumBits) == std::size(eIDecoderTable));
  Register dst_outReg = eIDecoderTable[dst_outRegRaw];
  if (!dst_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dst_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 5, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_qzi_idx_normal_ss_pop_mI_idx_raw_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned sr_wdRegRawNumBits = 1;
  unsigned sr_wdRegRaw = fieldFromInstruction(Insn, 14, sr_wdRegRawNumBits);
  static_assert((1 << sr_wdRegRawNumBits) ==
                std::size(mSRFifo_wd_bDecoderTable));
  Register sr_wdReg = mSRFifo_wd_bDecoderTable[sr_wdRegRaw];
  if (!sr_wdReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(sr_wdReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 5, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_x_fifo_1d_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 4;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 4, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(mXbDecoderTable));
  Register dstReg = mXbDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 11, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eMDecoderTable));
  Register modReg = eMDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_x_normal_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 4;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 4, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(mXbDecoderTable));
  Register dstReg = mXbDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_x_normal_ss_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 4;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 4, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(mXbDecoderTable));
  Register dstReg = mXbDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned sr_wdRegRawNumBits = 1;
  unsigned sr_wdRegRaw = fieldFromInstruction(Insn, 14, sr_wdRegRawNumBits);
  static_assert((1 << sr_wdRegRawNumBits) ==
                std::size(mSRFifo_wd_bDecoderTable));
  Register sr_wdReg = mSRFifo_wd_bDecoderTable[sr_wdRegRaw];
  if (!sr_wdReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(sr_wdReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_y_fifo_1d_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 5, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eYDecoderTable));
  Register dstReg = eYDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 11, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eMDecoderTable));
  Register modReg = eMDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_y_normal_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 5, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eYDecoderTable));
  Register dstReg = eYDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_y_normal_ss_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 5, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eYDecoderTable));
  Register dstReg = eYDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned sr_wdRegRawNumBits = 1;
  unsigned sr_wdRegRaw = fieldFromInstruction(Insn, 14, sr_wdRegRawNumBits);
  static_assert((1 << sr_wdRegRawNumBits) ==
                std::size(mSRFifo_wd_bDecoderTable));
  Register sr_wdReg = mSRFifo_wd_bDecoderTable[sr_wdRegRaw];
  if (!sr_wdReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(sr_wdReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_zf_fifo_1d_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 5;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 3, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eF_ZaDecoderTable));
  Register dstReg = eF_ZaDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 11, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eMDecoderTable));
  Register modReg = eMDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_zf_normal_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 5;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 3, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eF_ZaDecoderTable));
  Register dstReg = eF_ZaDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_zf_normal_ss_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 5;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 3, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eF_ZaDecoderTable));
  Register dstReg = eF_ZaDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned sr_wdRegRawNumBits = 1;
  unsigned sr_wdRegRaw = fieldFromInstruction(Insn, 14, sr_wdRegRawNumBits);
  static_assert((1 << sr_wdRegRawNumBits) ==
                std::size(mSRFifo_wd_bDecoderTable));
  Register sr_wdReg = mSRFifo_wd_bDecoderTable[sr_wdRegRaw];
  if (!sr_wdReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(sr_wdReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_zf_idx_fifo_1d_pop_mI_idx_pm_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dst_outRegRawNumBits = 3;
  unsigned dst_outRegRaw = fieldFromInstruction(Insn, 5, dst_outRegRawNumBits);
  static_assert((1 << dst_outRegRawNumBits) == std::size(eIDecoderTable));
  Register dst_outReg = eIDecoderTable[dst_outRegRaw];
  if (!dst_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dst_outReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 5, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 11, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eMDecoderTable));
  Register modReg = eMDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_zf_idx_fifo_1d_pop_mI_idx_raw_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 5, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 11, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eMDecoderTable));
  Register modReg = eMDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_zf_idx_normal_pop_mI_idx_pm_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dst_outRegRawNumBits = 3;
  unsigned dst_outRegRaw = fieldFromInstruction(Insn, 5, dst_outRegRawNumBits);
  static_assert((1 << dst_outRegRawNumBits) == std::size(eIDecoderTable));
  Register dst_outReg = eIDecoderTable[dst_outRegRaw];
  if (!dst_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dst_outReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 5, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_zf_idx_normal_pop_mI_idx_raw_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 5, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_zf_idx_normal_ss_pop_mI_idx_pm_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned sr_wdRegRawNumBits = 1;
  unsigned sr_wdRegRaw = fieldFromInstruction(Insn, 14, sr_wdRegRawNumBits);
  static_assert((1 << sr_wdRegRawNumBits) ==
                std::size(mSRFifo_wd_bDecoderTable));
  Register sr_wdReg = mSRFifo_wd_bDecoderTable[sr_wdRegRaw];
  if (!sr_wdReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(sr_wdReg));

  const unsigned dst_outRegRawNumBits = 3;
  unsigned dst_outRegRaw = fieldFromInstruction(Insn, 5, dst_outRegRawNumBits);
  static_assert((1 << dst_outRegRawNumBits) == std::size(eIDecoderTable));
  Register dst_outReg = eIDecoderTable[dst_outRegRaw];
  if (!dst_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dst_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 5, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_zf_idx_normal_ss_pop_mI_idx_raw_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned sr_wdRegRawNumBits = 1;
  unsigned sr_wdRegRaw = fieldFromInstruction(Insn, 14, sr_wdRegRawNumBits);
  static_assert((1 << sr_wdRegRawNumBits) ==
                std::size(mSRFifo_wd_bDecoderTable));
  Register sr_wdReg = mSRFifo_wd_bDecoderTable[sr_wdRegRaw];
  if (!sr_wdReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(sr_wdReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 5, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_zi_fifo_1d_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRaw = fieldFromInstruction(Insn, 3, 5);
  if (dstRegRaw >= (1 << 5))
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createImm(dstRegRaw));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 11, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eMDecoderTable));
  Register modReg = eMDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_zi_normal_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRaw = fieldFromInstruction(Insn, 3, 5);
  if (dstRegRaw >= (1 << 5))
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createImm(dstRegRaw));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_zi_normal_ss_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned sr_wdRegRawNumBits = 1;
  unsigned sr_wdRegRaw = fieldFromInstruction(Insn, 14, sr_wdRegRawNumBits);
  static_assert((1 << sr_wdRegRawNumBits) ==
                std::size(mSRFifo_wd_bDecoderTable));
  Register sr_wdReg = mSRFifo_wd_bDecoderTable[sr_wdRegRaw];
  if (!sr_wdReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(sr_wdReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRaw = fieldFromInstruction(Insn, 3, 5);
  if (dstRegRaw >= (1 << 5))
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createImm(dstRegRaw));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_zi_idx_fifo_1d_pop_mI_idx_pm_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dst_outRegRawNumBits = 3;
  unsigned dst_outRegRaw = fieldFromInstruction(Insn, 5, dst_outRegRawNumBits);
  static_assert((1 << dst_outRegRawNumBits) == std::size(eIDecoderTable));
  Register dst_outReg = eIDecoderTable[dst_outRegRaw];
  if (!dst_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dst_outReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 5, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 11, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eMDecoderTable));
  Register modReg = eMDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_zi_idx_fifo_1d_pop_mI_idx_raw_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 5, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 11, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eMDecoderTable));
  Register modReg = eMDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_zi_idx_normal_pop_mI_idx_pm_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dst_outRegRawNumBits = 3;
  unsigned dst_outRegRaw = fieldFromInstruction(Insn, 5, dst_outRegRawNumBits);
  static_assert((1 << dst_outRegRawNumBits) == std::size(eIDecoderTable));
  Register dst_outReg = eIDecoderTable[dst_outRegRaw];
  if (!dst_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dst_outReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 5, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_zi_idx_normal_pop_mI_idx_raw_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 5, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_zi_idx_normal_ss_pop_mI_idx_pm_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned sr_wdRegRawNumBits = 1;
  unsigned sr_wdRegRaw = fieldFromInstruction(Insn, 14, sr_wdRegRawNumBits);
  static_assert((1 << sr_wdRegRawNumBits) ==
                std::size(mSRFifo_wd_bDecoderTable));
  Register sr_wdReg = mSRFifo_wd_bDecoderTable[sr_wdRegRaw];
  if (!sr_wdReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(sr_wdReg));

  const unsigned dst_outRegRawNumBits = 3;
  unsigned dst_outRegRaw = fieldFromInstruction(Insn, 5, dst_outRegRawNumBits);
  static_assert((1 << dst_outRegRawNumBits) == std::size(eIDecoderTable));
  Register dst_outReg = eIDecoderTable[dst_outRegRaw];
  if (!dst_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dst_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 5, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_zi_idx_normal_ss_pop_mI_idx_raw_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned sr_wdRegRawNumBits = 1;
  unsigned sr_wdRegRaw = fieldFromInstruction(Insn, 14, sr_wdRegRawNumBits);
  static_assert((1 << sr_wdRegRawNumBits) ==
                std::size(mSRFifo_wd_bDecoderTable));
  Register sr_wdReg = mSRFifo_wd_bDecoderTable[sr_wdRegRaw];
  if (!sr_wdReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(sr_wdReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 5, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_ebs8_dmy_ldb_fifo2_dmy_ldb_fifo_mxiby_fifo_1d_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 1;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 14, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eMXI_YsDecoderTable));
  Register dstReg = eMXI_YsDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 18, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 18, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 18, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 18, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 18, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 18, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 15, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eMDecoderTable));
  Register modReg = eMDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_ebs8_dmy_ldb_fifo2_dmy_ldb_fifo_mxiby_normal_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 1;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 14, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eMXI_YsDecoderTable));
  Register dstReg = eMXI_YsDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 18, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 18, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 18, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 18, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 18, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 18, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_ebs8_dmy_ldb_fifo2_dmy_ldb_fifo_mxiby_normal_ss_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 1;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 14, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eMXI_YsDecoderTable));
  Register dstReg = eMXI_YsDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned sr_wdRegRawNumBits = 1;
  unsigned sr_wdRegRaw = fieldFromInstruction(Insn, 18, sr_wdRegRawNumBits);
  static_assert((1 << sr_wdRegRawNumBits) ==
                std::size(mSRFifo_wd_bDecoderTable));
  Register sr_wdReg = mSRFifo_wd_bDecoderTable[sr_wdRegRaw];
  if (!sr_wdReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(sr_wdReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 18, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 18, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 18, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 18, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 18, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_ebs8_dmy_ldb_fifo_dmy_ldb_fifo_mxibz_fifo_1d_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRaw = fieldFromInstruction(Insn, 4, 5);
  if (dstRegRaw >= (1 << 5))
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createImm(dstRegRaw));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 11, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eMDecoderTable));
  Register modReg = eMDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_ebs8_dmy_ldb_fifo_dmy_ldb_fifo_mxibz_idx_fifo_1d_pop_mI_idx_pm_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dst_outRegRawNumBits = 3;
  unsigned dst_outRegRaw = fieldFromInstruction(Insn, 6, dst_outRegRawNumBits);
  static_assert((1 << dst_outRegRawNumBits) == std::size(eIDecoderTable));
  Register dst_outReg = eIDecoderTable[dst_outRegRaw];
  if (!dst_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dst_outReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 6, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 11, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eMDecoderTable));
  Register modReg = eMDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_ebs8_dmy_ldb_fifo_dmy_ldb_fifo_mxibz_idx_fifo_1d_pop_mI_idx_raw_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 6, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 11, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eMDecoderTable));
  Register modReg = eMDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_ebs8_dmy_ldb_fifo_dmy_ldb_fifo_mxibz_idx_normal_pop_mI_idx_pm_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dst_outRegRawNumBits = 3;
  unsigned dst_outRegRaw = fieldFromInstruction(Insn, 6, dst_outRegRawNumBits);
  static_assert((1 << dst_outRegRawNumBits) == std::size(eIDecoderTable));
  Register dst_outReg = eIDecoderTable[dst_outRegRaw];
  if (!dst_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dst_outReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 6, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_ebs8_dmy_ldb_fifo_dmy_ldb_fifo_mxibz_idx_normal_pop_mI_idx_raw_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 6, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_ebs8_dmy_ldb_fifo_dmy_ldb_fifo_mxibz_idx_normal_ss_pop_mI_idx_pm_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned sr_wdRegRawNumBits = 1;
  unsigned sr_wdRegRaw = fieldFromInstruction(Insn, 14, sr_wdRegRawNumBits);
  static_assert((1 << sr_wdRegRawNumBits) ==
                std::size(mSRFifo_wd_bDecoderTable));
  Register sr_wdReg = mSRFifo_wd_bDecoderTable[sr_wdRegRaw];
  if (!sr_wdReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(sr_wdReg));

  const unsigned dst_outRegRawNumBits = 3;
  unsigned dst_outRegRaw = fieldFromInstruction(Insn, 6, dst_outRegRawNumBits);
  static_assert((1 << dst_outRegRawNumBits) == std::size(eIDecoderTable));
  Register dst_outReg = eIDecoderTable[dst_outRegRaw];
  if (!dst_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dst_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 6, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_ebs8_dmy_ldb_fifo_dmy_ldb_fifo_mxibz_idx_normal_ss_pop_mI_idx_raw_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned sr_wdRegRawNumBits = 1;
  unsigned sr_wdRegRaw = fieldFromInstruction(Insn, 14, sr_wdRegRawNumBits);
  static_assert((1 << sr_wdRegRawNumBits) ==
                std::size(mSRFifo_wd_bDecoderTable));
  Register sr_wdReg = mSRFifo_wd_bDecoderTable[sr_wdRegRaw];
  if (!sr_wdReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(sr_wdReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 6, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_ebs8_dmy_ldb_fifo_dmy_ldb_fifo_mxibz_normal_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRaw = fieldFromInstruction(Insn, 4, 5);
  if (dstRegRaw >= (1 << 5))
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createImm(dstRegRaw));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_ebs8_dmy_ldb_fifo_dmy_ldb_fifo_mxibz_normal_ss_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned sr_wdRegRawNumBits = 1;
  unsigned sr_wdRegRaw = fieldFromInstruction(Insn, 14, sr_wdRegRawNumBits);
  static_assert((1 << sr_wdRegRawNumBits) ==
                std::size(mSRFifo_wd_bDecoderTable));
  Register sr_wdReg = mSRFifo_wd_bDecoderTable[sr_wdRegRaw];
  if (!sr_wdReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(sr_wdReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRaw = fieldFromInstruction(Insn, 4, 5);
  if (dstRegRaw >= (1 << 5))
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createImm(dstRegRaw));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_2D_7(MCInst &MI, InsnType &Insn,
                                        uint64_t Address,
                                        const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 1;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 7, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eMXF_YsDecoderTable));
  Register dstReg = eMXF_YsDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 11, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 11, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_3D_2(MCInst &MI, InsnType &Insn,
                                        uint64_t Address,
                                        const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 1;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 7, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eMXF_YsDecoderTable));
  Register dstReg = eMXF_YsDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 11, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 11, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 11, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_fp4_dmy_ldb_fifo_mxfp4_fifo_1d_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 1;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 7, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eMXF_YsDecoderTable));
  Register dstReg = eMXF_YsDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 11, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eMDecoderTable));
  Register modReg = eMDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_fp4_dmy_ldb_fifo_mxfp4_normal_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 1;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 7, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eMXF_YsDecoderTable));
  Register dstReg = eMXF_YsDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_fp4_dmy_ldb_fifo_mxfp4_normal_ss_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 1;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 7, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eMXF_YsDecoderTable));
  Register dstReg = eMXF_YsDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned sr_wdRegRawNumBits = 1;
  unsigned sr_wdRegRaw = fieldFromInstruction(Insn, 14, sr_wdRegRawNumBits);
  static_assert((1 << sr_wdRegRawNumBits) ==
                std::size(mSRFifo_wd_bDecoderTable));
  Register sr_wdReg = mSRFifo_wd_bDecoderTable[sr_wdRegRaw];
  if (!sr_wdReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(sr_wdReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_fp4_dmy_ldb_fifo_mxfp4z_fifo_1d_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRaw = fieldFromInstruction(Insn, 4, 5);
  if (dstRegRaw >= (1 << 5))
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createImm(dstRegRaw));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 11, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eMDecoderTable));
  Register modReg = eMDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_fp4_dmy_ldb_fifo_mxfp4z_idx_fifo_1d_pop_mI_idx_pm_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dst_outRegRawNumBits = 3;
  unsigned dst_outRegRaw = fieldFromInstruction(Insn, 6, dst_outRegRawNumBits);
  static_assert((1 << dst_outRegRawNumBits) == std::size(eIDecoderTable));
  Register dst_outReg = eIDecoderTable[dst_outRegRaw];
  if (!dst_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dst_outReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 6, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 11, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eMDecoderTable));
  Register modReg = eMDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_fp4_dmy_ldb_fifo_mxfp4z_idx_fifo_1d_pop_mI_idx_raw_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 6, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 11, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eMDecoderTable));
  Register modReg = eMDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_fp4_dmy_ldb_fifo_mxfp4z_idx_normal_pop_mI_idx_pm_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dst_outRegRawNumBits = 3;
  unsigned dst_outRegRaw = fieldFromInstruction(Insn, 6, dst_outRegRawNumBits);
  static_assert((1 << dst_outRegRawNumBits) == std::size(eIDecoderTable));
  Register dst_outReg = eIDecoderTable[dst_outRegRaw];
  if (!dst_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dst_outReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 6, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_fp4_dmy_ldb_fifo_mxfp4z_idx_normal_pop_mI_idx_raw_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 6, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_fp4_dmy_ldb_fifo_mxfp4z_idx_normal_ss_pop_mI_idx_pm_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned sr_wdRegRawNumBits = 1;
  unsigned sr_wdRegRaw = fieldFromInstruction(Insn, 14, sr_wdRegRawNumBits);
  static_assert((1 << sr_wdRegRawNumBits) ==
                std::size(mSRFifo_wd_bDecoderTable));
  Register sr_wdReg = mSRFifo_wd_bDecoderTable[sr_wdRegRaw];
  if (!sr_wdReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(sr_wdReg));

  const unsigned dst_outRegRawNumBits = 3;
  unsigned dst_outRegRaw = fieldFromInstruction(Insn, 6, dst_outRegRawNumBits);
  static_assert((1 << dst_outRegRawNumBits) == std::size(eIDecoderTable));
  Register dst_outReg = eIDecoderTable[dst_outRegRaw];
  if (!dst_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dst_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 6, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_fp4_dmy_ldb_fifo_mxfp4z_idx_normal_ss_pop_mI_idx_raw_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned sr_wdRegRawNumBits = 1;
  unsigned sr_wdRegRaw = fieldFromInstruction(Insn, 14, sr_wdRegRawNumBits);
  static_assert((1 << sr_wdRegRawNumBits) ==
                std::size(mSRFifo_wd_bDecoderTable));
  Register sr_wdReg = mSRFifo_wd_bDecoderTable[sr_wdRegRaw];
  if (!sr_wdReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(sr_wdReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 6, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_fp4_dmy_ldb_fifo_mxfp4z_normal_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRaw = fieldFromInstruction(Insn, 4, 5);
  if (dstRegRaw >= (1 << 5))
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createImm(dstRegRaw));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_fp4_dmy_ldb_fifo_mxfp4z_normal_ss_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned sr_wdRegRawNumBits = 1;
  unsigned sr_wdRegRaw = fieldFromInstruction(Insn, 14, sr_wdRegRawNumBits);
  static_assert((1 << sr_wdRegRawNumBits) ==
                std::size(mSRFifo_wd_bDecoderTable));
  Register sr_wdReg = mSRFifo_wd_bDecoderTable[sr_wdRegRaw];
  if (!sr_wdReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(sr_wdReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRaw = fieldFromInstruction(Insn, 4, 5);
  if (dstRegRaw >= (1 << 5))
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createImm(dstRegRaw));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_fp6_2D_dmy_ldb_fifo_fp6z_fifo_2d_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 5;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 5, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eF_ZaDecoderTable));
  Register dstReg = eF_ZaDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 11, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 11, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_fp6_3D_dmy_ldb_fifo_fp6z_fifo_3d_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 5;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 5, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eF_ZaDecoderTable));
  Register dstReg = eF_ZaDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 11, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 11, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 11, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_fp6_dmy_ldb_fifo_fp6_fifo_1d_pop(MCInst &MI, InsnType &Insn,
                                                uint64_t Address,
                                                const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 5, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eYDecoderTable));
  Register dstReg = eYDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 11, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eMDecoderTable));
  Register modReg = eMDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_fp6_dmy_ldb_fifo_fp6_normal_pop(MCInst &MI, InsnType &Insn,
                                               uint64_t Address,
                                               const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 5, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eYDecoderTable));
  Register dstReg = eYDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_fp6_dmy_ldb_fifo_fp6_normal_ss_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 5, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eYDecoderTable));
  Register dstReg = eYDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned sr_wdRegRawNumBits = 1;
  unsigned sr_wdRegRaw = fieldFromInstruction(Insn, 14, sr_wdRegRawNumBits);
  static_assert((1 << sr_wdRegRawNumBits) ==
                std::size(mSRFifo_wd_bDecoderTable));
  Register sr_wdReg = mSRFifo_wd_bDecoderTable[sr_wdRegRaw];
  if (!sr_wdReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(sr_wdReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_fp6_dmy_ldb_fifo_fp6z_fifo_1d_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 5;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 5, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eF_ZaDecoderTable));
  Register dstReg = eF_ZaDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 11, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eMDecoderTable));
  Register modReg = eMDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_fp6_dmy_ldb_fifo_fp6z_idx_fifo_1d_pop_mI_idx_pm_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dst_outRegRawNumBits = 3;
  unsigned dst_outRegRaw = fieldFromInstruction(Insn, 6, dst_outRegRawNumBits);
  static_assert((1 << dst_outRegRawNumBits) == std::size(eIDecoderTable));
  Register dst_outReg = eIDecoderTable[dst_outRegRaw];
  if (!dst_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dst_outReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 6, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 11, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eMDecoderTable));
  Register modReg = eMDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_fp6_dmy_ldb_fifo_fp6z_idx_fifo_1d_pop_mI_idx_raw_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 6, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 11, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eMDecoderTable));
  Register modReg = eMDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_fp6_dmy_ldb_fifo_fp6z_idx_normal_pop_mI_idx_pm_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dst_outRegRawNumBits = 3;
  unsigned dst_outRegRaw = fieldFromInstruction(Insn, 6, dst_outRegRawNumBits);
  static_assert((1 << dst_outRegRawNumBits) == std::size(eIDecoderTable));
  Register dst_outReg = eIDecoderTable[dst_outRegRaw];
  if (!dst_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dst_outReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 6, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_fp6_dmy_ldb_fifo_fp6z_idx_normal_pop_mI_idx_raw_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 6, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_fp6_dmy_ldb_fifo_fp6z_idx_normal_ss_pop_mI_idx_pm_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned sr_wdRegRawNumBits = 1;
  unsigned sr_wdRegRaw = fieldFromInstruction(Insn, 14, sr_wdRegRawNumBits);
  static_assert((1 << sr_wdRegRawNumBits) ==
                std::size(mSRFifo_wd_bDecoderTable));
  Register sr_wdReg = mSRFifo_wd_bDecoderTable[sr_wdRegRaw];
  if (!sr_wdReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(sr_wdReg));

  const unsigned dst_outRegRawNumBits = 3;
  unsigned dst_outRegRaw = fieldFromInstruction(Insn, 6, dst_outRegRawNumBits);
  static_assert((1 << dst_outRegRawNumBits) == std::size(eIDecoderTable));
  Register dst_outReg = eIDecoderTable[dst_outRegRaw];
  if (!dst_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dst_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 6, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_fp6_dmy_ldb_fifo_fp6z_idx_normal_ss_pop_mI_idx_raw_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned sr_wdRegRawNumBits = 1;
  unsigned sr_wdRegRaw = fieldFromInstruction(Insn, 14, sr_wdRegRawNumBits);
  static_assert((1 << sr_wdRegRawNumBits) ==
                std::size(mSRFifo_wd_bDecoderTable));
  Register sr_wdReg = mSRFifo_wd_bDecoderTable[sr_wdRegRaw];
  if (!sr_wdReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(sr_wdReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 6, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_fp6_dmy_ldb_fifo_fp6z_normal_pop(MCInst &MI, InsnType &Insn,
                                                uint64_t Address,
                                                const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 5;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 5, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eF_ZaDecoderTable));
  Register dstReg = eF_ZaDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_fp6_dmy_ldb_fifo_fp6z_normal_ss_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 5;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 5, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eF_ZaDecoderTable));
  Register dstReg = eF_ZaDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned sr_wdRegRawNumBits = 1;
  unsigned sr_wdRegRaw = fieldFromInstruction(Insn, 14, sr_wdRegRawNumBits);
  static_assert((1 << sr_wdRegRawNumBits) ==
                std::size(mSRFifo_wd_bDecoderTable));
  Register sr_wdReg = mSRFifo_wd_bDecoderTable[sr_wdRegRaw];
  if (!sr_wdReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(sr_wdReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_fp6_dmy_ldb_fifo_mxfp6_fifo_1d_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 1;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 7, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eMXF_YsDecoderTable));
  Register dstReg = eMXF_YsDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 11, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eMDecoderTable));
  Register modReg = eMDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_fp6_dmy_ldb_fifo_mxfp6_normal_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 1;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 7, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eMXF_YsDecoderTable));
  Register dstReg = eMXF_YsDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_fp6_dmy_ldb_fifo_mxfp6_normal_ss_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 1;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 7, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eMXF_YsDecoderTable));
  Register dstReg = eMXF_YsDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned sr_wdRegRawNumBits = 1;
  unsigned sr_wdRegRaw = fieldFromInstruction(Insn, 14, sr_wdRegRawNumBits);
  static_assert((1 << sr_wdRegRawNumBits) ==
                std::size(mSRFifo_wd_bDecoderTable));
  Register sr_wdReg = mSRFifo_wd_bDecoderTable[sr_wdRegRaw];
  if (!sr_wdReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(sr_wdReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_fp6_dmy_ldb_fifo_mxfp6z_fifo_1d_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRaw = fieldFromInstruction(Insn, 4, 5);
  if (dstRegRaw >= (1 << 5))
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createImm(dstRegRaw));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 11, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eMDecoderTable));
  Register modReg = eMDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_fp6_dmy_ldb_fifo_mxfp6z_idx_fifo_1d_pop_mI_idx_pm_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dst_outRegRawNumBits = 3;
  unsigned dst_outRegRaw = fieldFromInstruction(Insn, 6, dst_outRegRawNumBits);
  static_assert((1 << dst_outRegRawNumBits) == std::size(eIDecoderTable));
  Register dst_outReg = eIDecoderTable[dst_outRegRaw];
  if (!dst_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dst_outReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 6, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 11, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eMDecoderTable));
  Register modReg = eMDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_fp6_dmy_ldb_fifo_mxfp6z_idx_fifo_1d_pop_mI_idx_raw_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 6, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 11, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eMDecoderTable));
  Register modReg = eMDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_fp6_dmy_ldb_fifo_mxfp6z_idx_normal_pop_mI_idx_pm_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dst_outRegRawNumBits = 3;
  unsigned dst_outRegRaw = fieldFromInstruction(Insn, 6, dst_outRegRawNumBits);
  static_assert((1 << dst_outRegRawNumBits) == std::size(eIDecoderTable));
  Register dst_outReg = eIDecoderTable[dst_outRegRaw];
  if (!dst_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dst_outReg));

  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 6, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_fp6_dmy_ldb_fifo_mxfp6z_idx_normal_pop_mI_idx_raw_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 6, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_fp6_dmy_ldb_fifo_mxfp6z_idx_normal_ss_pop_mI_idx_pm_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned sr_wdRegRawNumBits = 1;
  unsigned sr_wdRegRaw = fieldFromInstruction(Insn, 14, sr_wdRegRawNumBits);
  static_assert((1 << sr_wdRegRawNumBits) ==
                std::size(mSRFifo_wd_bDecoderTable));
  Register sr_wdReg = mSRFifo_wd_bDecoderTable[sr_wdRegRaw];
  if (!sr_wdReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(sr_wdReg));

  const unsigned dst_outRegRawNumBits = 3;
  unsigned dst_outRegRaw = fieldFromInstruction(Insn, 6, dst_outRegRawNumBits);
  static_assert((1 << dst_outRegRawNumBits) == std::size(eIDecoderTable));
  Register dst_outReg = eIDecoderTable[dst_outRegRaw];
  if (!dst_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dst_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 6, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_fp6_dmy_ldb_fifo_mxfp6z_idx_normal_ss_pop_mI_idx_raw_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned sr_wdRegRawNumBits = 1;
  unsigned sr_wdRegRaw = fieldFromInstruction(Insn, 14, sr_wdRegRawNumBits);
  static_assert((1 << sr_wdRegRawNumBits) ==
                std::size(mSRFifo_wd_bDecoderTable));
  Register sr_wdReg = mSRFifo_wd_bDecoderTable[sr_wdRegRaw];
  if (!sr_wdReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(sr_wdReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRawNumBits = 3;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 6, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eIDecoderTable));
  Register dstReg = eIDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_fp6_dmy_ldb_fifo_mxfp6z_normal_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 1;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 14, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptr_outReg = ePSDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRaw = fieldFromInstruction(Insn, 4, 5);
  if (dstRegRaw >= (1 << 5))
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createImm(dstRegRaw));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_fp6_dmy_ldb_fifo_mxfp6z_normal_ss_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned sr_wdRegRawNumBits = 1;
  unsigned sr_wdRegRaw = fieldFromInstruction(Insn, 14, sr_wdRegRawNumBits);
  static_assert((1 << sr_wdRegRawNumBits) ==
                std::size(mSRFifo_wd_bDecoderTable));
  Register sr_wdReg = mSRFifo_wd_bDecoderTable[sr_wdRegRaw];
  if (!sr_wdReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(sr_wdReg));

  const unsigned fifo_reg_outRegRawNumBits = 1;
  unsigned fifo_reg_outRegRaw =
      fieldFromInstruction(Insn, 14, fifo_reg_outRegRawNumBits);
  static_assert((1 << fifo_reg_outRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_reg_outReg = eLdFifoRegDecoderTable[fifo_reg_outRegRaw];
  if (!fifo_reg_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const unsigned pos_outRegRawNumBits = 1;
  unsigned pos_outRegRaw = fieldFromInstruction(Insn, 14, pos_outRegRawNumBits);
  static_assert((1 << pos_outRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register pos_outReg = mRF2bDecoderTable[pos_outRegRaw];
  if (!pos_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(pos_outReg));

  // --------------------- Ins ------------------------
  const unsigned dstRegRaw = fieldFromInstruction(Insn, 4, 5);
  if (dstRegRaw >= (1 << 5))
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createImm(dstRegRaw));

  const unsigned ptrRegRawNumBits = 1;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 14, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePSDecoderTable));
  Register ptrReg = ePSDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned fifo_regRegRawNumBits = 1;
  unsigned fifo_regRegRaw =
      fieldFromInstruction(Insn, 14, fifo_regRegRawNumBits);
  static_assert((1 << fifo_regRegRawNumBits) ==
                std::size(eLdFifoRegDecoderTable));
  Register fifo_regReg = eLdFifoRegDecoderTable[fifo_regRegRaw];
  if (!fifo_regReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const unsigned posRegRawNumBits = 1;
  unsigned posRegRaw = fieldFromInstruction(Insn, 14, posRegRawNumBits);
  static_assert((1 << posRegRawNumBits) == std::size(mRF2bDecoderTable));
  Register posReg = mRF2bDecoderTable[posRegRaw];
  if (!posReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(posReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_dmy_ldb_zz_fp8(MCInst &MI, InsnType &Insn,
                                              uint64_t Address,
                                              const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned dstRegRawNumBits = 5;
  unsigned dstRegRaw = fieldFromInstruction(Insn, 11, dstRegRawNumBits);
  static_assert((1 << dstRegRawNumBits) == std::size(eF_ZaDecoderTable));
  Register dstReg = eF_ZaDecoderTable[dstRegRaw];
  if (!dstReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dstReg));

  // --------------------- Ins ------------------------
  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 16, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned immRegRaw = fieldFromInstruction(Insn, 11, 5);
  if (immRegRaw >= (1 << 5))
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createImm(immRegRaw * 128));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVLDB_dmy_ldb_zz_int(MCInst &MI, InsnType &Insn,
                                              uint64_t Address,
                                              const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------

  // --------------------- Ins ------------------------
  const unsigned dstRegRaw = fieldFromInstruction(Insn, 11, 5);
  if (dstRegRaw >= (1 << 5))
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createImm(dstRegRaw));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 16, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned immRegRaw = fieldFromInstruction(Insn, 11, 5);
  if (immRegRaw >= (1 << 5))
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createImm(immRegRaw * 128));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVST_2D_128(MCInst &MI, InsnType &Insn,
                                     uint64_t Address,
                                     const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 13, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 16, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  // --------------------- Ins ------------------------
  const unsigned srcRegRawNumBits = 5;
  unsigned srcRegRaw = fieldFromInstruction(Insn, 8, srcRegRawNumBits);
  static_assert((1 << srcRegRawNumBits) == std::size(mWs_128bDecoderTable));
  Register srcReg = mWs_128bDecoderTable[srcRegRaw];
  if (!srcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(srcReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 13, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 16, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVST_2D_CONV_5(MCInst &MI, InsnType &Insn,
                                        uint64_t Address,
                                        const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 13, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 16, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  // --------------------- Ins ------------------------
  const unsigned srcRegRawNumBits = 4;
  unsigned srcRegRaw = fieldFromInstruction(Insn, 9, srcRegRawNumBits);
  static_assert((1 << srcRegRawNumBits) == std::size(mXsDecoderTable));
  Register srcReg = mXsDecoderTable[srcRegRaw];
  if (!srcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(srcReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 13, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 16, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVST_2D(MCInst &MI, InsnType &Insn, uint64_t Address,
                                 const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 13, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 16, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  // --------------------- Ins ------------------------
  const unsigned srcRegRawNumBits = 3;
  unsigned srcRegRaw = fieldFromInstruction(Insn, 10, srcRegRawNumBits);
  static_assert((1 << srcRegRawNumBits) == std::size(eYDecoderTable));
  Register srcReg = eYDecoderTable[srcRegRaw];
  if (!srcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(srcReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 13, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 16, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVST_2D_CONV_10(MCInst &MI, InsnType &Insn,
                                         uint64_t Address,
                                         const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 13, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 16, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  // --------------------- Ins ------------------------
  const unsigned srcRegRawNumBits = 6;
  unsigned srcRegRaw = fieldFromInstruction(Insn, 7, srcRegRawNumBits);
  static_assert((1 << srcRegRawNumBits) == std::size(eDMDecoderTable));
  Register srcReg = eDMDecoderTable[srcRegRaw];
  if (!srcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(srcReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 13, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 16, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVST_2D_CONV_4(MCInst &MI, InsnType &Insn,
                                        uint64_t Address,
                                        const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned src_outRegRawNumBits = 3;
  unsigned src_outRegRaw = fieldFromInstruction(Insn, 10, src_outRegRawNumBits);
  static_assert((1 << src_outRegRawNumBits) == std::size(eIDecoderTable));
  Register src_outReg = eIDecoderTable[src_outRegRaw];
  if (!src_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(src_outReg));

  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 13, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 16, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  // --------------------- Ins ------------------------
  const unsigned srcRegRawNumBits = 3;
  unsigned srcRegRaw = fieldFromInstruction(Insn, 10, srcRegRawNumBits);
  static_assert((1 << srcRegRawNumBits) == std::size(eIDecoderTable));
  Register srcReg = eIDecoderTable[srcRegRaw];
  if (!srcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(srcReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 13, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 16, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  const unsigned src_accRegRawNumBits = 1;
  unsigned src_accRegRaw = fieldFromInstruction(Insn, 8, src_accRegRawNumBits);
  static_assert((1 << src_accRegRawNumBits) == std::size(eDMClassDecoderTable));
  Register src_accReg = eDMClassDecoderTable[src_accRegRaw];
  if (!src_accReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(src_accReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVST_2D_CONV_7(MCInst &MI, InsnType &Insn,
                                        uint64_t Address,
                                        const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 13, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 16, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  // --------------------- Ins ------------------------
  const unsigned srcRegRawNumBits = 3;
  unsigned srcRegRaw = fieldFromInstruction(Insn, 10, srcRegRawNumBits);
  static_assert((1 << srcRegRawNumBits) == std::size(eIDecoderTable));
  Register srcReg = eIDecoderTable[srcRegRaw];
  if (!srcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(srcReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 13, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 16, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  const unsigned src_accRegRawNumBits = 1;
  unsigned src_accRegRaw = fieldFromInstruction(Insn, 8, src_accRegRawNumBits);
  static_assert((1 << src_accRegRawNumBits) == std::size(eDMClassDecoderTable));
  Register src_accReg = eDMClassDecoderTable[src_accRegRaw];
  if (!src_accReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(src_accReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVST_2D_CONV(MCInst &MI, InsnType &Insn,
                                      uint64_t Address,
                                      const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 13, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 16, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  // --------------------- Ins ------------------------
  const unsigned srcRegRawNumBits = 3;
  unsigned srcRegRaw = fieldFromInstruction(Insn, 10, srcRegRawNumBits);
  static_assert((1 << srcRegRawNumBits) == std::size(eYDecoderTable));
  Register srcReg = eYDecoderTable[srcRegRaw];
  if (!srcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(srcReg));

  const unsigned iRegRawNumBits = 2;
  unsigned iRegRaw = fieldFromInstruction(Insn, 8, iRegRawNumBits);
  static_assert((1 << iRegRawNumBits) == std::size(eSDecoderTable));
  Register iReg = eSDecoderTable[iRegRaw];
  if (!iReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(iReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 13, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 16, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVST_2D_CONV_6(MCInst &MI, InsnType &Insn,
                                        uint64_t Address,
                                        const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 13, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 16, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  // --------------------- Ins ------------------------
  const unsigned srcRegRawNumBits = 6;
  unsigned srcRegRaw = fieldFromInstruction(Insn, 7, srcRegRawNumBits);
  static_assert((1 << srcRegRawNumBits) == std::size(eDMDecoderTable));
  Register srcReg = eDMDecoderTable[srcRegRaw];
  if (!srcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(srcReg));

  const unsigned iRegRawNumBits = 2;
  unsigned iRegRaw = fieldFromInstruction(Insn, 5, iRegRawNumBits);
  static_assert((1 << iRegRawNumBits) == std::size(eSDecoderTable));
  Register iReg = eSDecoderTable[iRegRaw];
  if (!iReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(iReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 13, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 16, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVST_2D_CONV_2(MCInst &MI, InsnType &Insn,
                                        uint64_t Address,
                                        const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned src_outRegRawNumBits = 3;
  unsigned src_outRegRaw = fieldFromInstruction(Insn, 10, src_outRegRawNumBits);
  static_assert((1 << src_outRegRawNumBits) == std::size(eIDecoderTable));
  Register src_outReg = eIDecoderTable[src_outRegRaw];
  if (!src_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(src_outReg));

  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 13, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 16, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  // --------------------- Ins ------------------------
  const unsigned srcRegRawNumBits = 3;
  unsigned srcRegRaw = fieldFromInstruction(Insn, 10, srcRegRawNumBits);
  static_assert((1 << srcRegRawNumBits) == std::size(eIDecoderTable));
  Register srcReg = eIDecoderTable[srcRegRaw];
  if (!srcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(srcReg));

  const unsigned iRegRawNumBits = 2;
  unsigned iRegRaw = fieldFromInstruction(Insn, 6, iRegRawNumBits);
  static_assert((1 << iRegRawNumBits) == std::size(eSDecoderTable));
  Register iReg = eSDecoderTable[iRegRaw];
  if (!iReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(iReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 13, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 16, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  const unsigned src_accRegRawNumBits = 1;
  unsigned src_accRegRaw = fieldFromInstruction(Insn, 8, src_accRegRawNumBits);
  static_assert((1 << src_accRegRawNumBits) == std::size(eDMClassDecoderTable));
  Register src_accReg = eDMClassDecoderTable[src_accRegRaw];
  if (!src_accReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(src_accReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVST_2D_CONV_1(MCInst &MI, InsnType &Insn,
                                        uint64_t Address,
                                        const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 13, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 16, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  // --------------------- Ins ------------------------
  const unsigned srcRegRawNumBits = 3;
  unsigned srcRegRaw = fieldFromInstruction(Insn, 10, srcRegRawNumBits);
  static_assert((1 << srcRegRawNumBits) == std::size(eIDecoderTable));
  Register srcReg = eIDecoderTable[srcRegRaw];
  if (!srcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(srcReg));

  const unsigned iRegRawNumBits = 2;
  unsigned iRegRaw = fieldFromInstruction(Insn, 6, iRegRawNumBits);
  static_assert((1 << iRegRawNumBits) == std::size(eSDecoderTable));
  Register iReg = eSDecoderTable[iRegRaw];
  if (!iReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(iReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 13, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 16, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  const unsigned src_accRegRawNumBits = 1;
  unsigned src_accRegRaw = fieldFromInstruction(Insn, 8, src_accRegRawNumBits);
  static_assert((1 << src_accRegRawNumBits) == std::size(eDMClassDecoderTable));
  Register src_accReg = eDMClassDecoderTable[src_accRegRaw];
  if (!src_accReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(src_accReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVST_2D_CONV_9(MCInst &MI, InsnType &Insn,
                                        uint64_t Address,
                                        const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 13, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 16, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  // --------------------- Ins ------------------------
  const unsigned srcRegRawNumBits = 3;
  unsigned srcRegRaw = fieldFromInstruction(Insn, 10, srcRegRawNumBits);
  static_assert((1 << srcRegRawNumBits) == std::size(eYDecoderTable));
  Register srcReg = eYDecoderTable[srcRegRaw];
  if (!srcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(srcReg));

  const TargetRegisterClass &s3RC = AIE4::mS3RegClass;
  if (s3RC.getNumRegs() != 1)
    return MCDisassembler::Fail;
  unsigned s3Reg = s3RC.getRegister(0);
  MI.addOperand(MCOperand::createReg(s3Reg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 13, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 16, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVST_2D_PACK_dmw_sts_pack_packS(MCInst &MI, InsnType &Insn,
                                     uint64_t Address,
                                     const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 13, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 16, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  // --------------------- Ins ------------------------
  const unsigned srcRegRawNumBits = 4;
  unsigned srcRegRaw = fieldFromInstruction(Insn, 9, srcRegRawNumBits);
  static_assert((1 << srcRegRawNumBits) == std::size(mXsDecoderTable));
  Register srcReg = mXsDecoderTable[srcRegRaw];
  if (!srcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(srcReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 13, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 16, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVST_2D_PACK_dmx_sts_pack_packS(MCInst &MI, InsnType &Insn,
                                     uint64_t Address,
                                     const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 13, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 16, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  // --------------------- Ins ------------------------
  const unsigned srcRegRawNumBits = 3;
  unsigned srcRegRaw = fieldFromInstruction(Insn, 10, srcRegRawNumBits);
  static_assert((1 << srcRegRawNumBits) == std::size(eYDecoderTable));
  Register srcReg = eYDecoderTable[srcRegRaw];
  if (!srcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(srcReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 13, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 16, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVST_2D_SRS_2x_dmw_sts_srs_x_srsS(MCInst &MI, InsnType &Insn,
                                       uint64_t Address,
                                       const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 13, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 16, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  // --------------------- Ins ------------------------
  const unsigned srcRegRawNumBits = 4;
  unsigned srcRegRaw = fieldFromInstruction(Insn, 9, srcRegRawNumBits);
  static_assert((1 << srcRegRawNumBits) == std::size(mXsDecoderTable));
  Register srcReg = mXsDecoderTable[srcRegRaw];
  if (!srcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(srcReg));

  const unsigned baseRegRawNumBits = 2;
  unsigned baseRegRaw = fieldFromInstruction(Insn, 7, baseRegRawNumBits);
  static_assert((1 << baseRegRawNumBits) == std::size(eSDecoderTable));
  Register baseReg = eSDecoderTable[baseRegRaw];
  if (!baseReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(baseReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 13, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 16, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVST_2D_SRS(MCInst &MI, InsnType &Insn,
                                     uint64_t Address,
                                     const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 13, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 16, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  // --------------------- Ins ------------------------
  const unsigned srcRegRawNumBits = 3;
  unsigned srcRegRaw = fieldFromInstruction(Insn, 10, srcRegRawNumBits);
  static_assert((1 << srcRegRawNumBits) == std::size(eYDecoderTable));
  Register srcReg = eYDecoderTable[srcRegRaw];
  if (!srcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(srcReg));

  const unsigned baseRegRawNumBits = 2;
  unsigned baseRegRaw = fieldFromInstruction(Insn, 8, baseRegRawNumBits);
  static_assert((1 << baseRegRawNumBits) == std::size(eSDecoderTable));
  Register baseReg = eSDecoderTable[baseRegRaw];
  if (!baseReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(baseReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 13, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 16, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVST_2D_SRS_1(MCInst &MI, InsnType &Insn,
                                       uint64_t Address,
                                       const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 13, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 16, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  // --------------------- Ins ------------------------
  const unsigned srcRegRawNumBits = 6;
  unsigned srcRegRaw = fieldFromInstruction(Insn, 7, srcRegRawNumBits);
  static_assert((1 << srcRegRawNumBits) == std::size(eDMDecoderTable));
  Register srcReg = eDMDecoderTable[srcRegRaw];
  if (!srcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(srcReg));

  const unsigned baseRegRawNumBits = 2;
  unsigned baseRegRaw = fieldFromInstruction(Insn, 5, baseRegRawNumBits);
  static_assert((1 << baseRegRawNumBits) == std::size(eSDecoderTable));
  Register baseReg = eSDecoderTable[baseRegRaw];
  if (!baseReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(baseReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 13, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 16, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVST_2D_SRS_3(MCInst &MI, InsnType &Insn,
                                       uint64_t Address,
                                       const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned src_outRegRawNumBits = 3;
  unsigned src_outRegRaw = fieldFromInstruction(Insn, 10, src_outRegRawNumBits);
  static_assert((1 << src_outRegRawNumBits) == std::size(eIDecoderTable));
  Register src_outReg = eIDecoderTable[src_outRegRaw];
  if (!src_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(src_outReg));

  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 13, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 16, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  // --------------------- Ins ------------------------
  const unsigned srcRegRawNumBits = 3;
  unsigned srcRegRaw = fieldFromInstruction(Insn, 10, srcRegRawNumBits);
  static_assert((1 << srcRegRawNumBits) == std::size(eIDecoderTable));
  Register srcReg = eIDecoderTable[srcRegRaw];
  if (!srcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(srcReg));

  const unsigned baseRegRawNumBits = 2;
  unsigned baseRegRaw = fieldFromInstruction(Insn, 6, baseRegRawNumBits);
  static_assert((1 << baseRegRawNumBits) == std::size(eSDecoderTable));
  Register baseReg = eSDecoderTable[baseRegRaw];
  if (!baseReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(baseReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 13, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 16, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  const unsigned src_accRegRawNumBits = 1;
  unsigned src_accRegRaw = fieldFromInstruction(Insn, 8, src_accRegRawNumBits);
  static_assert((1 << src_accRegRawNumBits) == std::size(eDMClassDecoderTable));
  Register src_accReg = eDMClassDecoderTable[src_accRegRaw];
  if (!src_accReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(src_accReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVST_2D_SRS_4(MCInst &MI, InsnType &Insn,
                                       uint64_t Address,
                                       const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 13, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 16, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  // --------------------- Ins ------------------------
  const unsigned srcRegRawNumBits = 3;
  unsigned srcRegRaw = fieldFromInstruction(Insn, 10, srcRegRawNumBits);
  static_assert((1 << srcRegRawNumBits) == std::size(eIDecoderTable));
  Register srcReg = eIDecoderTable[srcRegRaw];
  if (!srcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(srcReg));

  const unsigned baseRegRawNumBits = 2;
  unsigned baseRegRaw = fieldFromInstruction(Insn, 6, baseRegRawNumBits);
  static_assert((1 << baseRegRawNumBits) == std::size(eSDecoderTable));
  Register baseReg = eSDecoderTable[baseRegRaw];
  if (!baseReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(baseReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 13, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 16, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  const unsigned src_accRegRawNumBits = 1;
  unsigned src_accRegRaw = fieldFromInstruction(Insn, 8, src_accRegRawNumBits);
  static_assert((1 << src_accRegRawNumBits) == std::size(eDMClassDecoderTable));
  Register src_accReg = eDMClassDecoderTable[src_accRegRaw];
  if (!src_accReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(src_accReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVST_2D_dmw_sts_w(MCInst &MI, InsnType &Insn,
                                           uint64_t Address,
                                           const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 13, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 16, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  // --------------------- Ins ------------------------
  const unsigned srcRegRawNumBits = 5;
  unsigned srcRegRaw = fieldFromInstruction(Insn, 8, srcRegRawNumBits);
  static_assert((1 << srcRegRawNumBits) == std::size(mWsDecoderTable));
  Register srcReg = mWsDecoderTable[srcRegRaw];
  if (!srcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(srcReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 13, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 16, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVST_2D_dmx_sts_x(MCInst &MI, InsnType &Insn,
                                           uint64_t Address,
                                           const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 13, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 16, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  // --------------------- Ins ------------------------
  const unsigned srcRegRawNumBits = 4;
  unsigned srcRegRaw = fieldFromInstruction(Insn, 9, srcRegRawNumBits);
  static_assert((1 << srcRegRawNumBits) == std::size(mXs_splitDecoderTable));
  Register srcReg = mXs_splitDecoderTable[srcRegRaw];
  if (!srcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(srcReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 13, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 16, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVST_2D_dmy_sts_cm_mCM_imm(MCInst &MI, InsnType &Insn, uint64_t Address,
                                const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 13, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 16, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  // --------------------- Ins ------------------------
  const unsigned srcRegRawNumBits = 7;
  unsigned srcRegRaw = fieldFromInstruction(Insn, 6, srcRegRawNumBits);
  static_assert((1 << srcRegRawNumBits) == std::size(eCMDecoderTable));
  Register srcReg = eCMDecoderTable[srcRegRaw];
  if (!srcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(srcReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 13, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 16, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVST_2D_dmy_sts_cm_idx_mCM(MCInst &MI, InsnType &Insn, uint64_t Address,
                                const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned src_outRegRawNumBits = 3;
  unsigned src_outRegRaw = fieldFromInstruction(Insn, 10, src_outRegRawNumBits);
  static_assert((1 << src_outRegRawNumBits) == std::size(eIDecoderTable));
  Register src_outReg = eIDecoderTable[src_outRegRaw];
  if (!src_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(src_outReg));

  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 13, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 16, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  // --------------------- Ins ------------------------
  const unsigned srcRegRawNumBits = 3;
  unsigned srcRegRaw = fieldFromInstruction(Insn, 10, srcRegRawNumBits);
  static_assert((1 << srcRegRawNumBits) == std::size(eIDecoderTable));
  Register srcReg = eIDecoderTable[srcRegRaw];
  if (!srcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(srcReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 13, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 16, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  const unsigned src_accRegRawNumBits = 2;
  unsigned src_accRegRaw = fieldFromInstruction(Insn, 7, src_accRegRawNumBits);
  static_assert((1 << src_accRegRawNumBits) == std::size(eCMClassDecoderTable));
  Register src_accReg = eCMClassDecoderTable[src_accRegRaw];
  if (!src_accReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(src_accReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVST_2D_dmy_sts_cm_idx_mCM_1(MCInst &MI, InsnType &Insn, uint64_t Address,
                                  const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 13, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 16, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  // --------------------- Ins ------------------------
  const unsigned srcRegRawNumBits = 3;
  unsigned srcRegRaw = fieldFromInstruction(Insn, 10, srcRegRawNumBits);
  static_assert((1 << srcRegRawNumBits) == std::size(eIDecoderTable));
  Register srcReg = eIDecoderTable[srcRegRaw];
  if (!srcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(srcReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 13, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 16, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  const unsigned src_accRegRawNumBits = 2;
  unsigned src_accRegRaw = fieldFromInstruction(Insn, 7, src_accRegRawNumBits);
  static_assert((1 << src_accRegRawNumBits) == std::size(eCMClassDecoderTable));
  Register src_accReg = eCMClassDecoderTable[src_accRegRaw];
  if (!src_accReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(src_accReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVST_3D_128(MCInst &MI, InsnType &Insn,
                                     uint64_t Address,
                                     const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 13, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 16, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 16, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  // --------------------- Ins ------------------------
  const unsigned srcRegRawNumBits = 5;
  unsigned srcRegRaw = fieldFromInstruction(Insn, 8, srcRegRawNumBits);
  static_assert((1 << srcRegRawNumBits) == std::size(mWs_128bDecoderTable));
  Register srcReg = mWs_128bDecoderTable[srcRegRaw];
  if (!srcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(srcReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 13, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 16, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVST_3D_CONV_6(MCInst &MI, InsnType &Insn,
                                        uint64_t Address,
                                        const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 13, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 16, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 16, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  // --------------------- Ins ------------------------
  const unsigned srcRegRawNumBits = 4;
  unsigned srcRegRaw = fieldFromInstruction(Insn, 9, srcRegRawNumBits);
  static_assert((1 << srcRegRawNumBits) == std::size(mXsDecoderTable));
  Register srcReg = mXsDecoderTable[srcRegRaw];
  if (!srcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(srcReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 13, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 16, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVST_3D(MCInst &MI, InsnType &Insn, uint64_t Address,
                                 const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 13, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 16, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 16, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  // --------------------- Ins ------------------------
  const unsigned srcRegRawNumBits = 3;
  unsigned srcRegRaw = fieldFromInstruction(Insn, 10, srcRegRawNumBits);
  static_assert((1 << srcRegRawNumBits) == std::size(eYDecoderTable));
  Register srcReg = eYDecoderTable[srcRegRaw];
  if (!srcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(srcReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 13, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 16, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVST_3D_CONV_2(MCInst &MI, InsnType &Insn,
                                        uint64_t Address,
                                        const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 13, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 16, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 16, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  // --------------------- Ins ------------------------
  const unsigned srcRegRawNumBits = 6;
  unsigned srcRegRaw = fieldFromInstruction(Insn, 7, srcRegRawNumBits);
  static_assert((1 << srcRegRawNumBits) == std::size(eDMDecoderTable));
  Register srcReg = eDMDecoderTable[srcRegRaw];
  if (!srcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(srcReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 13, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 16, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVST_3D_CONV_10(MCInst &MI, InsnType &Insn,
                                         uint64_t Address,
                                         const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned src_outRegRawNumBits = 3;
  unsigned src_outRegRaw = fieldFromInstruction(Insn, 10, src_outRegRawNumBits);
  static_assert((1 << src_outRegRawNumBits) == std::size(eIDecoderTable));
  Register src_outReg = eIDecoderTable[src_outRegRaw];
  if (!src_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(src_outReg));

  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 13, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 16, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 16, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  // --------------------- Ins ------------------------
  const unsigned srcRegRawNumBits = 3;
  unsigned srcRegRaw = fieldFromInstruction(Insn, 10, srcRegRawNumBits);
  static_assert((1 << srcRegRawNumBits) == std::size(eIDecoderTable));
  Register srcReg = eIDecoderTable[srcRegRaw];
  if (!srcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(srcReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 13, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 16, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  const unsigned src_accRegRawNumBits = 1;
  unsigned src_accRegRaw = fieldFromInstruction(Insn, 8, src_accRegRawNumBits);
  static_assert((1 << src_accRegRawNumBits) == std::size(eDMClassDecoderTable));
  Register src_accReg = eDMClassDecoderTable[src_accRegRaw];
  if (!src_accReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(src_accReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVST_3D_CONV(MCInst &MI, InsnType &Insn,
                                      uint64_t Address,
                                      const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 13, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 16, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 16, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  // --------------------- Ins ------------------------
  const unsigned srcRegRawNumBits = 3;
  unsigned srcRegRaw = fieldFromInstruction(Insn, 10, srcRegRawNumBits);
  static_assert((1 << srcRegRawNumBits) == std::size(eIDecoderTable));
  Register srcReg = eIDecoderTable[srcRegRaw];
  if (!srcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(srcReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 13, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 16, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  const unsigned src_accRegRawNumBits = 1;
  unsigned src_accRegRaw = fieldFromInstruction(Insn, 8, src_accRegRawNumBits);
  static_assert((1 << src_accRegRawNumBits) == std::size(eDMClassDecoderTable));
  Register src_accReg = eDMClassDecoderTable[src_accRegRaw];
  if (!src_accReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(src_accReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVST_3D_CONV_8(MCInst &MI, InsnType &Insn,
                                        uint64_t Address,
                                        const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 13, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 16, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 16, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  // --------------------- Ins ------------------------
  const unsigned srcRegRawNumBits = 3;
  unsigned srcRegRaw = fieldFromInstruction(Insn, 10, srcRegRawNumBits);
  static_assert((1 << srcRegRawNumBits) == std::size(eYDecoderTable));
  Register srcReg = eYDecoderTable[srcRegRaw];
  if (!srcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(srcReg));

  const unsigned iRegRawNumBits = 2;
  unsigned iRegRaw = fieldFromInstruction(Insn, 8, iRegRawNumBits);
  static_assert((1 << iRegRawNumBits) == std::size(eSDecoderTable));
  Register iReg = eSDecoderTable[iRegRaw];
  if (!iReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(iReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 13, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 16, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVST_3D_CONV_4(MCInst &MI, InsnType &Insn,
                                        uint64_t Address,
                                        const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 13, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 16, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 16, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  // --------------------- Ins ------------------------
  const unsigned srcRegRawNumBits = 6;
  unsigned srcRegRaw = fieldFromInstruction(Insn, 7, srcRegRawNumBits);
  static_assert((1 << srcRegRawNumBits) == std::size(eDMDecoderTable));
  Register srcReg = eDMDecoderTable[srcRegRaw];
  if (!srcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(srcReg));

  const unsigned iRegRawNumBits = 2;
  unsigned iRegRaw = fieldFromInstruction(Insn, 5, iRegRawNumBits);
  static_assert((1 << iRegRawNumBits) == std::size(eSDecoderTable));
  Register iReg = eSDecoderTable[iRegRaw];
  if (!iReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(iReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 13, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 16, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVST_3D_CONV_1(MCInst &MI, InsnType &Insn,
                                        uint64_t Address,
                                        const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned src_outRegRawNumBits = 3;
  unsigned src_outRegRaw = fieldFromInstruction(Insn, 10, src_outRegRawNumBits);
  static_assert((1 << src_outRegRawNumBits) == std::size(eIDecoderTable));
  Register src_outReg = eIDecoderTable[src_outRegRaw];
  if (!src_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(src_outReg));

  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 13, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 16, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 16, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  // --------------------- Ins ------------------------
  const unsigned srcRegRawNumBits = 3;
  unsigned srcRegRaw = fieldFromInstruction(Insn, 10, srcRegRawNumBits);
  static_assert((1 << srcRegRawNumBits) == std::size(eIDecoderTable));
  Register srcReg = eIDecoderTable[srcRegRaw];
  if (!srcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(srcReg));

  const unsigned iRegRawNumBits = 2;
  unsigned iRegRaw = fieldFromInstruction(Insn, 6, iRegRawNumBits);
  static_assert((1 << iRegRawNumBits) == std::size(eSDecoderTable));
  Register iReg = eSDecoderTable[iRegRaw];
  if (!iReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(iReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 13, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 16, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  const unsigned src_accRegRawNumBits = 1;
  unsigned src_accRegRaw = fieldFromInstruction(Insn, 8, src_accRegRawNumBits);
  static_assert((1 << src_accRegRawNumBits) == std::size(eDMClassDecoderTable));
  Register src_accReg = eDMClassDecoderTable[src_accRegRaw];
  if (!src_accReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(src_accReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVST_3D_CONV_3(MCInst &MI, InsnType &Insn,
                                        uint64_t Address,
                                        const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 13, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 16, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 16, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  // --------------------- Ins ------------------------
  const unsigned srcRegRawNumBits = 3;
  unsigned srcRegRaw = fieldFromInstruction(Insn, 10, srcRegRawNumBits);
  static_assert((1 << srcRegRawNumBits) == std::size(eIDecoderTable));
  Register srcReg = eIDecoderTable[srcRegRaw];
  if (!srcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(srcReg));

  const unsigned iRegRawNumBits = 2;
  unsigned iRegRaw = fieldFromInstruction(Insn, 6, iRegRawNumBits);
  static_assert((1 << iRegRawNumBits) == std::size(eSDecoderTable));
  Register iReg = eSDecoderTable[iRegRaw];
  if (!iReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(iReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 13, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 16, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  const unsigned src_accRegRawNumBits = 1;
  unsigned src_accRegRaw = fieldFromInstruction(Insn, 8, src_accRegRawNumBits);
  static_assert((1 << src_accRegRawNumBits) == std::size(eDMClassDecoderTable));
  Register src_accReg = eDMClassDecoderTable[src_accRegRaw];
  if (!src_accReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(src_accReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVST_3D_CONV_5(MCInst &MI, InsnType &Insn,
                                        uint64_t Address,
                                        const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 13, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 16, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 16, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  // --------------------- Ins ------------------------
  const unsigned srcRegRawNumBits = 3;
  unsigned srcRegRaw = fieldFromInstruction(Insn, 10, srcRegRawNumBits);
  static_assert((1 << srcRegRawNumBits) == std::size(eYDecoderTable));
  Register srcReg = eYDecoderTable[srcRegRaw];
  if (!srcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(srcReg));

  const TargetRegisterClass &s3RC = AIE4::mS3RegClass;
  if (s3RC.getNumRegs() != 1)
    return MCDisassembler::Fail;
  unsigned s3Reg = s3RC.getRegister(0);
  MI.addOperand(MCOperand::createReg(s3Reg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 13, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 16, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVST_3D_PACK_dmw_sts_pack_packS(MCInst &MI, InsnType &Insn,
                                     uint64_t Address,
                                     const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 13, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 16, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 16, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  // --------------------- Ins ------------------------
  const unsigned srcRegRawNumBits = 4;
  unsigned srcRegRaw = fieldFromInstruction(Insn, 9, srcRegRawNumBits);
  static_assert((1 << srcRegRawNumBits) == std::size(mXsDecoderTable));
  Register srcReg = mXsDecoderTable[srcRegRaw];
  if (!srcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(srcReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 13, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 16, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVST_3D_PACK_dmx_sts_pack_packS(MCInst &MI, InsnType &Insn,
                                     uint64_t Address,
                                     const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 13, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 16, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 16, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  // --------------------- Ins ------------------------
  const unsigned srcRegRawNumBits = 3;
  unsigned srcRegRaw = fieldFromInstruction(Insn, 10, srcRegRawNumBits);
  static_assert((1 << srcRegRawNumBits) == std::size(eYDecoderTable));
  Register srcReg = eYDecoderTable[srcRegRaw];
  if (!srcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(srcReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 13, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 16, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVST_3D_SRS_2x_dmw_sts_srs_x_srsS(MCInst &MI, InsnType &Insn,
                                       uint64_t Address,
                                       const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 13, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 16, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 16, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  // --------------------- Ins ------------------------
  const unsigned srcRegRawNumBits = 4;
  unsigned srcRegRaw = fieldFromInstruction(Insn, 9, srcRegRawNumBits);
  static_assert((1 << srcRegRawNumBits) == std::size(mXsDecoderTable));
  Register srcReg = mXsDecoderTable[srcRegRaw];
  if (!srcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(srcReg));

  const unsigned baseRegRawNumBits = 2;
  unsigned baseRegRaw = fieldFromInstruction(Insn, 7, baseRegRawNumBits);
  static_assert((1 << baseRegRawNumBits) == std::size(eSDecoderTable));
  Register baseReg = eSDecoderTable[baseRegRaw];
  if (!baseReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(baseReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 13, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 16, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVST_3D_SRS_1(MCInst &MI, InsnType &Insn,
                                       uint64_t Address,
                                       const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 13, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 16, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 16, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  // --------------------- Ins ------------------------
  const unsigned srcRegRawNumBits = 3;
  unsigned srcRegRaw = fieldFromInstruction(Insn, 10, srcRegRawNumBits);
  static_assert((1 << srcRegRawNumBits) == std::size(eYDecoderTable));
  Register srcReg = eYDecoderTable[srcRegRaw];
  if (!srcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(srcReg));

  const unsigned baseRegRawNumBits = 2;
  unsigned baseRegRaw = fieldFromInstruction(Insn, 8, baseRegRawNumBits);
  static_assert((1 << baseRegRawNumBits) == std::size(eSDecoderTable));
  Register baseReg = eSDecoderTable[baseRegRaw];
  if (!baseReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(baseReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 13, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 16, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVST_3D_SRS(MCInst &MI, InsnType &Insn,
                                     uint64_t Address,
                                     const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 13, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 16, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 16, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  // --------------------- Ins ------------------------
  const unsigned srcRegRawNumBits = 6;
  unsigned srcRegRaw = fieldFromInstruction(Insn, 7, srcRegRawNumBits);
  static_assert((1 << srcRegRawNumBits) == std::size(eDMDecoderTable));
  Register srcReg = eDMDecoderTable[srcRegRaw];
  if (!srcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(srcReg));

  const unsigned baseRegRawNumBits = 2;
  unsigned baseRegRaw = fieldFromInstruction(Insn, 5, baseRegRawNumBits);
  static_assert((1 << baseRegRawNumBits) == std::size(eSDecoderTable));
  Register baseReg = eSDecoderTable[baseRegRaw];
  if (!baseReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(baseReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 13, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 16, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVST_3D_SRS_2(MCInst &MI, InsnType &Insn,
                                       uint64_t Address,
                                       const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned src_outRegRawNumBits = 3;
  unsigned src_outRegRaw = fieldFromInstruction(Insn, 10, src_outRegRawNumBits);
  static_assert((1 << src_outRegRawNumBits) == std::size(eIDecoderTable));
  Register src_outReg = eIDecoderTable[src_outRegRaw];
  if (!src_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(src_outReg));

  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 13, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 16, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 16, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  // --------------------- Ins ------------------------
  const unsigned srcRegRawNumBits = 3;
  unsigned srcRegRaw = fieldFromInstruction(Insn, 10, srcRegRawNumBits);
  static_assert((1 << srcRegRawNumBits) == std::size(eIDecoderTable));
  Register srcReg = eIDecoderTable[srcRegRaw];
  if (!srcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(srcReg));

  const unsigned baseRegRawNumBits = 2;
  unsigned baseRegRaw = fieldFromInstruction(Insn, 6, baseRegRawNumBits);
  static_assert((1 << baseRegRawNumBits) == std::size(eSDecoderTable));
  Register baseReg = eSDecoderTable[baseRegRaw];
  if (!baseReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(baseReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 13, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 16, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  const unsigned src_accRegRawNumBits = 1;
  unsigned src_accRegRaw = fieldFromInstruction(Insn, 8, src_accRegRawNumBits);
  static_assert((1 << src_accRegRawNumBits) == std::size(eDMClassDecoderTable));
  Register src_accReg = eDMClassDecoderTable[src_accRegRaw];
  if (!src_accReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(src_accReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVST_3D_SRS_4(MCInst &MI, InsnType &Insn,
                                       uint64_t Address,
                                       const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 13, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 16, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 16, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  // --------------------- Ins ------------------------
  const unsigned srcRegRawNumBits = 3;
  unsigned srcRegRaw = fieldFromInstruction(Insn, 10, srcRegRawNumBits);
  static_assert((1 << srcRegRawNumBits) == std::size(eIDecoderTable));
  Register srcReg = eIDecoderTable[srcRegRaw];
  if (!srcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(srcReg));

  const unsigned baseRegRawNumBits = 2;
  unsigned baseRegRaw = fieldFromInstruction(Insn, 6, baseRegRawNumBits);
  static_assert((1 << baseRegRawNumBits) == std::size(eSDecoderTable));
  Register baseReg = eSDecoderTable[baseRegRaw];
  if (!baseReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(baseReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 13, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 16, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  const unsigned src_accRegRawNumBits = 1;
  unsigned src_accRegRaw = fieldFromInstruction(Insn, 8, src_accRegRawNumBits);
  static_assert((1 << src_accRegRawNumBits) == std::size(eDMClassDecoderTable));
  Register src_accReg = eDMClassDecoderTable[src_accRegRaw];
  if (!src_accReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(src_accReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVST_3D_dmw_sts_w(MCInst &MI, InsnType &Insn,
                                           uint64_t Address,
                                           const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 13, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 16, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 16, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  // --------------------- Ins ------------------------
  const unsigned srcRegRawNumBits = 5;
  unsigned srcRegRaw = fieldFromInstruction(Insn, 8, srcRegRawNumBits);
  static_assert((1 << srcRegRawNumBits) == std::size(mWsDecoderTable));
  Register srcReg = mWsDecoderTable[srcRegRaw];
  if (!srcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(srcReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 13, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 16, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVST_3D_dmx_sts_x(MCInst &MI, InsnType &Insn,
                                           uint64_t Address,
                                           const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 13, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 16, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 16, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  // --------------------- Ins ------------------------
  const unsigned srcRegRawNumBits = 4;
  unsigned srcRegRaw = fieldFromInstruction(Insn, 9, srcRegRawNumBits);
  static_assert((1 << srcRegRawNumBits) == std::size(mXs_splitDecoderTable));
  Register srcReg = mXs_splitDecoderTable[srcRegRaw];
  if (!srcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(srcReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 13, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 16, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVST_3D_dmy_sts_cm_mCM_imm(MCInst &MI, InsnType &Insn, uint64_t Address,
                                const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 13, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 16, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 16, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  // --------------------- Ins ------------------------
  const unsigned srcRegRawNumBits = 7;
  unsigned srcRegRaw = fieldFromInstruction(Insn, 6, srcRegRawNumBits);
  static_assert((1 << srcRegRawNumBits) == std::size(eCMDecoderTable));
  Register srcReg = eCMDecoderTable[srcRegRaw];
  if (!srcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(srcReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 13, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 16, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVST_3D_dmy_sts_cm_idx_mCM_1(MCInst &MI, InsnType &Insn, uint64_t Address,
                                  const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned src_outRegRawNumBits = 3;
  unsigned src_outRegRaw = fieldFromInstruction(Insn, 10, src_outRegRawNumBits);
  static_assert((1 << src_outRegRawNumBits) == std::size(eIDecoderTable));
  Register src_outReg = eIDecoderTable[src_outRegRaw];
  if (!src_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(src_outReg));

  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 13, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 16, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 16, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  // --------------------- Ins ------------------------
  const unsigned srcRegRawNumBits = 3;
  unsigned srcRegRaw = fieldFromInstruction(Insn, 10, srcRegRawNumBits);
  static_assert((1 << srcRegRawNumBits) == std::size(eIDecoderTable));
  Register srcReg = eIDecoderTable[srcRegRaw];
  if (!srcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(srcReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 13, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 16, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  const unsigned src_accRegRawNumBits = 2;
  unsigned src_accRegRaw = fieldFromInstruction(Insn, 7, src_accRegRawNumBits);
  static_assert((1 << src_accRegRawNumBits) == std::size(eCMClassDecoderTable));
  Register src_accReg = eCMClassDecoderTable[src_accRegRaw];
  if (!src_accReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(src_accReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus
DecodeVST_3D_dmy_sts_cm_idx_mCM(MCInst &MI, InsnType &Insn, uint64_t Address,
                                const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const unsigned ptr_outRegRawNumBits = 3;
  unsigned ptr_outRegRaw = fieldFromInstruction(Insn, 13, ptr_outRegRawNumBits);
  static_assert((1 << ptr_outRegRawNumBits) == std::size(ePDecoderTable));
  Register ptr_outReg = ePDecoderTable[ptr_outRegRaw];
  if (!ptr_outReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 16, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 16, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  // --------------------- Ins ------------------------
  const unsigned srcRegRawNumBits = 3;
  unsigned srcRegRaw = fieldFromInstruction(Insn, 10, srcRegRawNumBits);
  static_assert((1 << srcRegRawNumBits) == std::size(eIDecoderTable));
  Register srcReg = eIDecoderTable[srcRegRaw];
  if (!srcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(srcReg));

  const unsigned ptrRegRawNumBits = 3;
  unsigned ptrRegRaw = fieldFromInstruction(Insn, 13, ptrRegRawNumBits);
  static_assert((1 << ptrRegRawNumBits) == std::size(ePDecoderTable));
  Register ptrReg = ePDecoderTable[ptrRegRaw];
  if (!ptrReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(ptrReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 16, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  const unsigned src_accRegRawNumBits = 2;
  unsigned src_accRegRaw = fieldFromInstruction(Insn, 7, src_accRegRawNumBits);
  static_assert((1 << src_accRegRawNumBits) == std::size(eCMClassDecoderTable));
  Register src_accReg = eCMClassDecoderTable[src_accRegRaw];
  if (!src_accReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(src_accReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVST_FLUSH_2D(MCInst &MI, InsnType &Insn,
                                       uint64_t Address,
                                       const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const TargetRegisterClass &fifo_reg_outRC = AIE4::mStFifoRegClass;
  if (fifo_reg_outRC.getNumRegs() != 1)
    return MCDisassembler::Fail;
  unsigned fifo_reg_outReg = fifo_reg_outRC.getRegister(0);
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const TargetRegisterClass &ptr_outRC = AIE4::mPfsRegClass;
  if (ptr_outRC.getNumRegs() != 1)
    return MCDisassembler::Fail;
  unsigned ptr_outReg = ptr_outRC.getRegister(0);
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const TargetRegisterClass &avail_outRC = AIE4::mR26_fifo_stRegClass;
  if (avail_outRC.getNumRegs() != 1)
    return MCDisassembler::Fail;
  unsigned avail_outReg = avail_outRC.getRegister(0);
  MI.addOperand(MCOperand::createReg(avail_outReg));

  const unsigned dcRegRawNumBits = 3;
  unsigned dcRegRaw = fieldFromInstruction(Insn, 16, dcRegRawNumBits);
  static_assert((1 << dcRegRawNumBits) == std::size(eDCDecoderTable));
  Register dcReg = eDCDecoderTable[dcRegRaw];
  if (!dcReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dcReg));

  // --------------------- Ins ------------------------
  const TargetRegisterClass &fifo_regRC = AIE4::mStFifoRegClass;
  if (fifo_regRC.getNumRegs() != 1)
    return MCDisassembler::Fail;
  unsigned fifo_regReg = fifo_regRC.getRegister(0);
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const TargetRegisterClass &ptrRC = AIE4::mPfsRegClass;
  if (ptrRC.getNumRegs() != 1)
    return MCDisassembler::Fail;
  unsigned ptrReg = ptrRC.getRegister(0);
  MI.addOperand(MCOperand::createReg(ptrReg));

  const TargetRegisterClass &availRC = AIE4::mR26_fifo_stRegClass;
  if (availRC.getNumRegs() != 1)
    return MCDisassembler::Fail;
  unsigned availReg = availRC.getRegister(0);
  MI.addOperand(MCOperand::createReg(availReg));

  const unsigned modRegRawNumBits = 3;
  unsigned modRegRaw = fieldFromInstruction(Insn, 16, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDDecoderTable));
  Register modReg = eDDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}

template <typename InsnType>
static DecodeStatus DecodeVST_FLUSH_3D(MCInst &MI, InsnType &Insn,
                                       uint64_t Address,
                                       const MCDisassembler *Decoder) {
  // ------------------- Outs ------------------------
  const TargetRegisterClass &fifo_reg_outRC = AIE4::mStFifoRegClass;
  if (fifo_reg_outRC.getNumRegs() != 1)
    return MCDisassembler::Fail;
  unsigned fifo_reg_outReg = fifo_reg_outRC.getRegister(0);
  MI.addOperand(MCOperand::createReg(fifo_reg_outReg));

  const TargetRegisterClass &ptr_outRC = AIE4::mPfsRegClass;
  if (ptr_outRC.getNumRegs() != 1)
    return MCDisassembler::Fail;
  unsigned ptr_outReg = ptr_outRC.getRegister(0);
  MI.addOperand(MCOperand::createReg(ptr_outReg));

  const TargetRegisterClass &avail_outRC = AIE4::mR26_fifo_stRegClass;
  if (avail_outRC.getNumRegs() != 1)
    return MCDisassembler::Fail;
  unsigned avail_outReg = avail_outRC.getRegister(0);
  MI.addOperand(MCOperand::createReg(avail_outReg));

  const unsigned dclRegRawNumBits = 2;
  unsigned dclRegRaw = fieldFromInstruction(Insn, 16, dclRegRawNumBits);
  static_assert((1 << dclRegRawNumBits) == std::size(eDCLDecoderTable));
  Register dclReg = eDCLDecoderTable[dclRegRaw];
  if (!dclReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dclReg));

  const unsigned dchRegRawNumBits = 2;
  unsigned dchRegRaw = fieldFromInstruction(Insn, 16, dchRegRawNumBits);
  static_assert((1 << dchRegRawNumBits) == std::size(eDCHDecoderTable));
  Register dchReg = eDCHDecoderTable[dchRegRaw];
  if (!dchReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(dchReg));

  // --------------------- Ins ------------------------
  const TargetRegisterClass &fifo_regRC = AIE4::mStFifoRegClass;
  if (fifo_regRC.getNumRegs() != 1)
    return MCDisassembler::Fail;
  unsigned fifo_regReg = fifo_regRC.getRegister(0);
  MI.addOperand(MCOperand::createReg(fifo_regReg));

  const TargetRegisterClass &ptrRC = AIE4::mPfsRegClass;
  if (ptrRC.getNumRegs() != 1)
    return MCDisassembler::Fail;
  unsigned ptrReg = ptrRC.getRegister(0);
  MI.addOperand(MCOperand::createReg(ptrReg));

  const TargetRegisterClass &availRC = AIE4::mR26_fifo_stRegClass;
  if (availRC.getNumRegs() != 1)
    return MCDisassembler::Fail;
  unsigned availReg = availRC.getRegister(0);
  MI.addOperand(MCOperand::createReg(availReg));

  const unsigned modRegRawNumBits = 2;
  unsigned modRegRaw = fieldFromInstruction(Insn, 16, modRegRawNumBits);
  static_assert((1 << modRegRawNumBits) == std::size(eDSDecoderTable));
  Register modReg = eDSDecoderTable[modRegRaw];
  if (!modReg)
    return MCDisassembler::Fail;
  MI.addOperand(MCOperand::createReg(modReg));

  return MCDisassembler::Success;
}
