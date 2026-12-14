//===-AIE4MCCodeEmitterGen.inc -----------------------------*- tablegen -*-===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2025 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//
//* Automatically generated file, do not edit! *

void AIE4MCCodeEmitter::getmMXI_XsvOpValue(const MCInst &MI, unsigned OpNo,
                                           APInt &Op,
                                           SmallVectorImpl<MCFixup> &Fixups,
                                           const MCSubtargetInfo &STI) const {
  MCOperand RegOp = MI.getOperand(OpNo);
  unsigned Reg = RegOp.getReg();
  uint64_t Result = 0;
  uint64_t Encoding = Ctx.getRegisterInfo()->getEncodingValue(Reg);

  if (AIE4MCRegisterClasses[AIE4::eMXI_XseRegClassID].contains(Reg)) {
    Result = (Encoding << 1) | 0b0;
  } else if (AIE4MCRegisterClasses[AIE4::eMXI_XsoRegClassID].contains(Reg)) {
    Result = (Encoding << 1) | 0b1;
  } else {
    llvm_unreachable("Register not in mMXI_Xsv");
  }
  Op = Result;
}

void AIE4MCCodeEmitter::getmRV4sOpValue(const MCInst &MI, unsigned OpNo,
                                        APInt &Op,
                                        SmallVectorImpl<MCFixup> &Fixups,
                                        const MCSubtargetInfo &STI) const {
  MCOperand RegOp = MI.getOperand(OpNo);
  unsigned Reg = RegOp.getReg();
  uint64_t Result = 0;
  uint64_t Encoding = Ctx.getRegisterInfo()->getEncodingValue(Reg);

  if (AIE4MCRegisterClasses[AIE4::eReV4RegClassID].contains(Reg)) {
    Result = (Encoding << 1) | 0b0;
  } else if (AIE4MCRegisterClasses[AIE4::eRoV4RegClassID].contains(Reg)) {
    Result = (Encoding << 1) | 0b1;
  } else {
    llvm_unreachable("Register not in mRV4s");
  }
  Op = Result;
}

void AIE4MCCodeEmitter::getmCRxOpValue(const MCInst &MI, unsigned OpNo,
                                       APInt &Op,
                                       SmallVectorImpl<MCFixup> &Fixups,
                                       const MCSubtargetInfo &STI) const {
  MCOperand RegOp = MI.getOperand(OpNo);
  unsigned Reg = RegOp.getReg();
  uint64_t Result = 0;
  uint64_t Encoding = Ctx.getRegisterInfo()->getEncodingValue(Reg);

  if (Reg == AIE4::crSat) {
    Result = 0b100100;
  } else if (Reg == AIE4::crRnd) {
    Result = 0b011110;
  } else if (Reg == AIE4::crVecSat) {
    Result = 0b101100;
  } else if (Reg == AIE4::crVecRnd) {
    Result = 0b101010;
  } else if (Reg == AIE4::crFPMMask) {
    Result = 0b010000;
  } else if (Reg == AIE4::crF2IMask) {
    Result = 0b001000;
  } else if (Reg == AIE4::crF2FMask) {
    Result = 0b000110;
  } else if (Reg == AIE4::crF2BMask) {
    Result = 0b000100;
  } else if (Reg == AIE4::crSRSMode) {
    Result = 0b100010;
  } else if (Reg == AIE4::crUPSMode) {
    Result = 0b100110;
  } else if (Reg == AIE4::crUnpackSize) {
    Result = 0b101000;
  } else if (Reg == AIE4::crPackSize) {
    Result = 0b011100;
  } else if (Reg == AIE4::crFPConvSat) {
    Result = 0b001110;
  } else if (Reg == AIE4::crF2BConvSat) {
    Result = 0b000010;
  } else if (Reg == AIE4::crF2BConvEBS) {
    Result = 0b000000;
  } else if (Reg == AIE4::crFPOrder) {
    Result = 0b010100;
  } else if (Reg == AIE4::crSCDEn) {
    Result = 0b100000;
  } else if (Reg == AIE4::crMCDEn) {
    Result = 0b011010;
  } else if (Reg == AIE4::crFPNlfMask) {
    Result = 0b010010;
  } else if (Reg == AIE4::crFPVMask) {
    Result = 0b010110;
  } else if (Reg == AIE4::crFPCnvFx2FlMask) {
    Result = 0b001100;
  } else if (Reg == AIE4::crFPCnvFl2FxMask) {
    Result = 0b001010;
  } else if (Reg == AIE4::crIntMMode) {
    Result = 0b011000;
  } else if (AIE4MCRegisterClasses[AIE4::eSRSSignRegClassID].contains(Reg)) {
    Result = (Encoding << 5) | 0b00101;
  } else if (AIE4MCRegisterClasses[AIE4::eUPSSignRegClassID].contains(Reg)) {
    Result = (Encoding << 5) | 0b01001;
  } else if (AIE4MCRegisterClasses[AIE4::ePackSignRegClassID].contains(Reg)) {
    Result = (Encoding << 5) | 0b00001;
  } else if (AIE4MCRegisterClasses[AIE4::eUnpackSignRegClassID].contains(Reg)) {
    Result = (Encoding << 5) | 0b01101;
  } else if (AIE4MCRegisterClasses[AIE4::eVaddSignRegClassID].contains(Reg)) {
    Result = (Encoding << 5) | 0b10001;
  } else {
    llvm_unreachable("Register not in mCRx");
  }
  Op = Result;
}

void AIE4MCCodeEmitter::getmAguSrcOpValue(const MCInst &MI, unsigned OpNo,
                                          APInt &Op,
                                          SmallVectorImpl<MCFixup> &Fixups,
                                          const MCSubtargetInfo &STI) const {
  MCOperand RegOp = MI.getOperand(OpNo);
  unsigned Reg = RegOp.getReg();
  uint64_t Result = 0;
  uint64_t Encoding = Ctx.getRegisterInfo()->getEncodingValue(Reg);

  if (AIE4MCRegisterClasses[AIE4::ePRegClassID].contains(Reg)) {
    Result = (Encoding << 4) | 0b0010;
  } else if (AIE4MCRegisterClasses[AIE4::eMRegClassID].contains(Reg)) {
    Result = (Encoding << 4) | 0b1101;
  } else if (AIE4MCRegisterClasses[AIE4::eDNRegClassID].contains(Reg)) {
    Result = (Encoding << 4) | 0b1001;
  } else if (AIE4MCRegisterClasses[AIE4::eDJRegClassID].contains(Reg)) {
    Result = (Encoding << 4) | 0b0101;
  } else if (AIE4MCRegisterClasses[AIE4::eDCRegClassID].contains(Reg)) {
    Result = (Encoding << 4) | 0b0001;
  } else if (AIE4MCRegisterClasses[AIE4::eReRegClassID].contains(Reg)) {
    Result = (Encoding << 3) | 0b000;
  } else if (AIE4MCRegisterClasses[AIE4::eRoRegClassID].contains(Reg)) {
    Result = (Encoding << 3) | 0b100;
  } else {
    llvm_unreachable("Register not in mAguSrc");
  }
  Op = Result;
}

void AIE4MCCodeEmitter::getmRS8sOpValue(const MCInst &MI, unsigned OpNo,
                                        APInt &Op,
                                        SmallVectorImpl<MCFixup> &Fixups,
                                        const MCSubtargetInfo &STI) const {
  MCOperand RegOp = MI.getOperand(OpNo);
  unsigned Reg = RegOp.getReg();
  uint64_t Result = 0;
  uint64_t Encoding = Ctx.getRegisterInfo()->getEncodingValue(Reg);

  if (AIE4MCRegisterClasses[AIE4::eReS8RegClassID].contains(Reg)) {
    Result = (Encoding << 1) | 0b0;
  } else if (AIE4MCRegisterClasses[AIE4::eRoS8RegClassID].contains(Reg)) {
    Result = (Encoding << 1) | 0b1;
  } else {
    llvm_unreachable("Register not in mRS8s");
  }
  Op = Result;
}

void AIE4MCCodeEmitter::getmRv8OpValue(const MCInst &MI, unsigned OpNo,
                                       APInt &Op,
                                       SmallVectorImpl<MCFixup> &Fixups,
                                       const MCSubtargetInfo &STI) const {
  MCOperand RegOp = MI.getOperand(OpNo);
  unsigned Reg = RegOp.getReg();
  uint64_t Result = 0;
  uint64_t Encoding = Ctx.getRegisterInfo()->getEncodingValue(Reg);

  if (AIE4MCRegisterClasses[AIE4::eReV8RegClassID].contains(Reg)) {
    Result = (Encoding << 1) | 0b0;
  } else if (AIE4MCRegisterClasses[AIE4::eRoV8RegClassID].contains(Reg)) {
    Result = (Encoding << 1) | 0b1;
  } else {
    llvm_unreachable("Register not in mRv8");
  }
  Op = Result;
}

void AIE4MCCodeEmitter::getmMvSclDstOpValue(const MCInst &MI, unsigned OpNo,
                                            APInt &Op,
                                            SmallVectorImpl<MCFixup> &Fixups,
                                            const MCSubtargetInfo &STI) const {
  MCOperand RegOp = MI.getOperand(OpNo);
  unsigned Reg = RegOp.getReg();
  uint64_t Result = 0;
  uint64_t Encoding = Ctx.getRegisterInfo()->getEncodingValue(Reg);

  if (AIE4MCRegisterClasses[AIE4::eReRegClassID].contains(Reg)) {
    Result = (Encoding << 3) | 0b001;
  } else if (AIE4MCRegisterClasses[AIE4::eRoRegClassID].contains(Reg)) {
    Result = (Encoding << 3) | 0b101;
  } else if (AIE4MCRegisterClasses[AIE4::eDNRegClassID].contains(Reg)) {
    Result = (Encoding << 4) | 0b0100;
  } else if (AIE4MCRegisterClasses[AIE4::eDJRegClassID].contains(Reg)) {
    Result = (Encoding << 4) | 0b1000;
  } else if (AIE4MCRegisterClasses[AIE4::eDCRegClassID].contains(Reg)) {
    Result = (Encoding << 4) | 0b1100;
  } else if (AIE4MCRegisterClasses[AIE4::eMRegClassID].contains(Reg)) {
    Result = (Encoding << 4) | 0b0000;
  } else if (AIE4MCRegisterClasses[AIE4::ePRegClassID].contains(Reg)) {
    Result = (Encoding << 4) | 0b0110;
  } else if (AIE4MCRegisterClasses[AIE4::eSRegClassID].contains(Reg)) {
    Result = (Encoding << 5) | 0b01110;
  } else if (Reg == AIE4::lr) {
    Result = 0b0111110;
  } else if (Reg == AIE4::sp) {
    Result = 0b1011110;
  } else if (AIE4MCRegisterClasses[AIE4::eSRSSignRegClassID].contains(Reg)) {
    Result = (Encoding << 6) | 0b001010;
  } else if (AIE4MCRegisterClasses[AIE4::eUPSSignRegClassID].contains(Reg)) {
    Result = (Encoding << 6) | 0b010010;
  } else if (AIE4MCRegisterClasses[AIE4::ePackSignRegClassID].contains(Reg)) {
    Result = (Encoding << 6) | 0b000010;
  } else if (AIE4MCRegisterClasses[AIE4::eUnpackSignRegClassID].contains(Reg)) {
    Result = (Encoding << 6) | 0b011010;
  } else if (AIE4MCRegisterClasses[AIE4::eVaddSignRegClassID].contains(Reg)) {
    Result = (Encoding << 6) | 0b100010;
  } else if (Reg == AIE4::lc) {
    Result = 0b0011110;
  } else {
    llvm_unreachable("Register not in mMvSclDst");
  }
  Op = Result;
}

void AIE4MCCodeEmitter::getmXEGsa_w64OpValue(const MCInst &MI, unsigned OpNo,
                                             APInt &Op,
                                             SmallVectorImpl<MCFixup> &Fixups,
                                             const MCSubtargetInfo &STI) const {
  MCOperand RegOp = MI.getOperand(OpNo);
  unsigned Reg = RegOp.getReg();
  uint64_t Result = 0;
  uint64_t Encoding = Ctx.getRegisterInfo()->getEncodingValue(Reg);

  if (AIE4MCRegisterClasses[AIE4::eXEGseRegClassID].contains(Reg)) {
    Result = (Encoding << 1) | 0b0;
  } else if (AIE4MCRegisterClasses[AIE4::eXEGsoRegClassID].contains(Reg)) {
    Result = (Encoding << 1) | 0b1;
  } else {
    llvm_unreachable("Register not in mXEGsa_w64");
  }
  Op = Result;
}

void AIE4MCCodeEmitter::getmQb_1K_E2OpValue(const MCInst &MI, unsigned OpNo,
                                            APInt &Op,
                                            SmallVectorImpl<MCFixup> &Fixups,
                                            const MCSubtargetInfo &STI) const {
  MCOperand RegOp = MI.getOperand(OpNo);
  unsigned Reg = RegOp.getReg();
  uint64_t Result = 0;
  if (Reg == AIE4::zqa_r0) {
    Result = 0b000;
  } else if (Reg == AIE4::zqa_r1) {
    Result = 0b001;
  } else if (Reg == AIE4::zqa_r2) {
    Result = 0b010;
  } else if (Reg == AIE4::zqa_r3) {
    Result = 0b011;
  } else if (Reg == AIE4::zqa_r4) {
    Result = 0b100;
  } else if (Reg == AIE4::zqa_r5) {
    Result = 0b101;
  } else {
    llvm_unreachable("Register not in mQb_1K_E2");
  }
  Op = Result;
}

void AIE4MCCodeEmitter::getmMXF_XsmOpValue(const MCInst &MI, unsigned OpNo,
                                           APInt &Op,
                                           SmallVectorImpl<MCFixup> &Fixups,
                                           const MCSubtargetInfo &STI) const {
  MCOperand RegOp = MI.getOperand(OpNo);
  unsigned Reg = RegOp.getReg();
  uint64_t Result = 0;
  uint64_t Encoding = Ctx.getRegisterInfo()->getEncodingValue(Reg);

  if (AIE4MCRegisterClasses[AIE4::eMXF_XseRegClassID].contains(Reg)) {
    Result = (Encoding << 1) | 0b0;
  } else if (AIE4MCRegisterClasses[AIE4::eMXF_XsoRegClassID].contains(Reg)) {
    Result = (Encoding << 1) | 0b1;
  } else {
    llvm_unreachable("Register not in mMXF_Xsm");
  }
  Op = Result;
}

void AIE4MCCodeEmitter::getmMXI_XsmOpValue(const MCInst &MI, unsigned OpNo,
                                           APInt &Op,
                                           SmallVectorImpl<MCFixup> &Fixups,
                                           const MCSubtargetInfo &STI) const {
  MCOperand RegOp = MI.getOperand(OpNo);
  unsigned Reg = RegOp.getReg();
  uint64_t Result = 0;
  uint64_t Encoding = Ctx.getRegisterInfo()->getEncodingValue(Reg);

  if (AIE4MCRegisterClasses[AIE4::eMXI_XseRegClassID].contains(Reg)) {
    Result = (Encoding << 1) | 0b0;
  } else if (AIE4MCRegisterClasses[AIE4::eMXI_XsoRegClassID].contains(Reg)) {
    Result = (Encoding << 1) | 0b1;
  } else {
    llvm_unreachable("Register not in mMXI_Xsm");
  }
  Op = Result;
}

void AIE4MCCodeEmitter::getmMv_X_srcOpValue(const MCInst &MI, unsigned OpNo,
                                            APInt &Op,
                                            SmallVectorImpl<MCFixup> &Fixups,
                                            const MCSubtargetInfo &STI) const {
  MCOperand RegOp = MI.getOperand(OpNo);
  unsigned Reg = RegOp.getReg();
  uint64_t Result = 0;
  uint64_t Encoding = Ctx.getRegisterInfo()->getEncodingValue(Reg);

  if (AIE4MCRegisterClasses[AIE4::eXeRegClassID].contains(Reg)) {
    Result = (Encoding << 6) | 0b000011;
  } else if (AIE4MCRegisterClasses[AIE4::eXoRegClassID].contains(Reg)) {
    Result = (Encoding << 6) | 0b100011;
  } else {
    llvm_unreachable("Register not in mMv_X_src");
  }
  Op = Result;
}

void AIE4MCCodeEmitter::getmRS8mOpValue(const MCInst &MI, unsigned OpNo,
                                        APInt &Op,
                                        SmallVectorImpl<MCFixup> &Fixups,
                                        const MCSubtargetInfo &STI) const {
  MCOperand RegOp = MI.getOperand(OpNo);
  unsigned Reg = RegOp.getReg();
  uint64_t Result = 0;
  uint64_t Encoding = Ctx.getRegisterInfo()->getEncodingValue(Reg);

  if (AIE4MCRegisterClasses[AIE4::eReS8RegClassID].contains(Reg)) {
    Result = (Encoding << 1) | 0b0;
  } else if (AIE4MCRegisterClasses[AIE4::eRoS8RegClassID].contains(Reg)) {
    Result = (Encoding << 1) | 0b1;
  } else {
    llvm_unreachable("Register not in mRS8m");
  }
  Op = Result;
}

void AIE4MCCodeEmitter::getmRsOpValue(const MCInst &MI, unsigned OpNo,
                                      APInt &Op,
                                      SmallVectorImpl<MCFixup> &Fixups,
                                      const MCSubtargetInfo &STI) const {
  MCOperand RegOp = MI.getOperand(OpNo);
  unsigned Reg = RegOp.getReg();
  uint64_t Result = 0;
  uint64_t Encoding = Ctx.getRegisterInfo()->getEncodingValue(Reg);

  if (AIE4MCRegisterClasses[AIE4::eReRegClassID].contains(Reg)) {
    Result = (Encoding << 1) | 0b0;
  } else if (AIE4MCRegisterClasses[AIE4::eRoRegClassID].contains(Reg)) {
    Result = (Encoding << 1) | 0b1;
  } else {
    llvm_unreachable("Register not in mRs");
  }
  Op = Result;
}

void AIE4MCCodeEmitter::getmWbOpValue(const MCInst &MI, unsigned OpNo,
                                      APInt &Op,
                                      SmallVectorImpl<MCFixup> &Fixups,
                                      const MCSubtargetInfo &STI) const {
  MCOperand RegOp = MI.getOperand(OpNo);
  unsigned Reg = RegOp.getReg();
  uint64_t Result = 0;
  uint64_t Encoding = Ctx.getRegisterInfo()->getEncodingValue(Reg);

  if (AIE4MCRegisterClasses[AIE4::eWleRegClassID].contains(Reg)) {
    Result = (Encoding << 2) | 0b00;
  } else if (AIE4MCRegisterClasses[AIE4::eWloRegClassID].contains(Reg)) {
    Result = (Encoding << 2) | 0b10;
  } else if (AIE4MCRegisterClasses[AIE4::eWheRegClassID].contains(Reg)) {
    Result = (Encoding << 2) | 0b01;
  } else if (AIE4MCRegisterClasses[AIE4::eWhoRegClassID].contains(Reg)) {
    Result = (Encoding << 2) | 0b11;
  } else {
    llvm_unreachable("Register not in mWb");
  }
  Op = Result;
}

void AIE4MCCodeEmitter::getmXsOpValue(const MCInst &MI, unsigned OpNo,
                                      APInt &Op,
                                      SmallVectorImpl<MCFixup> &Fixups,
                                      const MCSubtargetInfo &STI) const {
  MCOperand RegOp = MI.getOperand(OpNo);
  unsigned Reg = RegOp.getReg();
  uint64_t Result = 0;
  uint64_t Encoding = Ctx.getRegisterInfo()->getEncodingValue(Reg);

  if (AIE4MCRegisterClasses[AIE4::eXeRegClassID].contains(Reg)) {
    Result = (Encoding << 1) | 0b0;
  } else if (AIE4MCRegisterClasses[AIE4::eXoRegClassID].contains(Reg)) {
    Result = (Encoding << 1) | 0b1;
  } else {
    llvm_unreachable("Register not in mXs");
  }
  Op = Result;
}

void AIE4MCCodeEmitter::getmMXI_WsmOpValue(const MCInst &MI, unsigned OpNo,
                                           APInt &Op,
                                           SmallVectorImpl<MCFixup> &Fixups,
                                           const MCSubtargetInfo &STI) const {
  MCOperand RegOp = MI.getOperand(OpNo);
  unsigned Reg = RegOp.getReg();
  uint64_t Result = 0;
  uint64_t Encoding = Ctx.getRegisterInfo()->getEncodingValue(Reg);

  if (AIE4MCRegisterClasses[AIE4::eMXI_WsleRegClassID].contains(Reg)) {
    Result = (Encoding << 2) | 0b00;
  } else if (AIE4MCRegisterClasses[AIE4::eMXI_WsloRegClassID].contains(Reg)) {
    Result = (Encoding << 2) | 0b10;
  } else if (AIE4MCRegisterClasses[AIE4::eMXI_WsheRegClassID].contains(Reg)) {
    Result = (Encoding << 2) | 0b01;
  } else if (AIE4MCRegisterClasses[AIE4::eMXI_WshoRegClassID].contains(Reg)) {
    Result = (Encoding << 2) | 0b11;
  } else {
    llvm_unreachable("Register not in mMXI_Wsm");
  }
  Op = Result;
}

void AIE4MCCodeEmitter::getmMv_fifo_dstOpValue(
    const MCInst &MI, unsigned OpNo, APInt &Op,
    SmallVectorImpl<MCFixup> &Fixups, const MCSubtargetInfo &STI) const {
  MCOperand RegOp = MI.getOperand(OpNo);
  unsigned Reg = RegOp.getReg();
  uint64_t Result = 0;
  uint64_t Encoding = Ctx.getRegisterInfo()->getEncodingValue(Reg);

  if (Reg == AIE4::sfh) {
    Result = 0b11000011;
  } else if (Reg == AIE4::sfl) {
    Result = 0b01100011;
  } else if (AIE4MCRegisterClasses[AIE4::eLdFifoHRegRegClassID].contains(Reg)) {
    Result = (Encoding << 7) | 0b0000011;
  } else if (AIE4MCRegisterClasses[AIE4::eLdFifoLRegRegClassID].contains(Reg)) {
    Result = (Encoding << 7) | 0b0100011;
  } else if (Reg == AIE4::lfe) {
    Result = 0b01000011;
  } else {
    llvm_unreachable("Register not in mMv_fifo_dst");
  }
  Op = Result;
}

void AIE4MCCodeEmitter::getmRc8OpValue(const MCInst &MI, unsigned OpNo,
                                       APInt &Op,
                                       SmallVectorImpl<MCFixup> &Fixups,
                                       const MCSubtargetInfo &STI) const {
  MCOperand RegOp = MI.getOperand(OpNo);
  unsigned Reg = RegOp.getReg();
  uint64_t Result = 0;
  uint64_t Encoding = Ctx.getRegisterInfo()->getEncodingValue(Reg);

  if (AIE4MCRegisterClasses[AIE4::eReV8RegClassID].contains(Reg)) {
    Result = (Encoding << 1) | 0b0;
  } else if (AIE4MCRegisterClasses[AIE4::eRoV8RegClassID].contains(Reg)) {
    Result = (Encoding << 1) | 0b1;
  } else {
    llvm_unreachable("Register not in mRc8");
  }
  Op = Result;
}

void AIE4MCCodeEmitter::getmMvSclSrcOpValue(const MCInst &MI, unsigned OpNo,
                                            APInt &Op,
                                            SmallVectorImpl<MCFixup> &Fixups,
                                            const MCSubtargetInfo &STI) const {
  MCOperand RegOp = MI.getOperand(OpNo);
  unsigned Reg = RegOp.getReg();
  uint64_t Result = 0;
  uint64_t Encoding = Ctx.getRegisterInfo()->getEncodingValue(Reg);

  if (AIE4MCRegisterClasses[AIE4::eReRegClassID].contains(Reg)) {
    Result = (Encoding << 3) | 0b001;
  } else if (AIE4MCRegisterClasses[AIE4::eRoRegClassID].contains(Reg)) {
    Result = (Encoding << 3) | 0b101;
  } else if (AIE4MCRegisterClasses[AIE4::eDNRegClassID].contains(Reg)) {
    Result = (Encoding << 4) | 0b0100;
  } else if (AIE4MCRegisterClasses[AIE4::eDJRegClassID].contains(Reg)) {
    Result = (Encoding << 4) | 0b1000;
  } else if (AIE4MCRegisterClasses[AIE4::eDCRegClassID].contains(Reg)) {
    Result = (Encoding << 4) | 0b1100;
  } else if (AIE4MCRegisterClasses[AIE4::eMRegClassID].contains(Reg)) {
    Result = (Encoding << 4) | 0b0000;
  } else if (AIE4MCRegisterClasses[AIE4::ePRegClassID].contains(Reg)) {
    Result = (Encoding << 4) | 0b0110;
  } else if (AIE4MCRegisterClasses[AIE4::eSRegClassID].contains(Reg)) {
    Result = (Encoding << 5) | 0b01110;
  } else if (Reg == AIE4::lr) {
    Result = 0b1111110;
  } else if (Reg == AIE4::sp) {
    Result = 0b0100011;
  } else if (AIE4MCRegisterClasses[AIE4::eSRSSignRegClassID].contains(Reg)) {
    Result = (Encoding << 6) | 0b001010;
  } else if (AIE4MCRegisterClasses[AIE4::eUPSSignRegClassID].contains(Reg)) {
    Result = (Encoding << 6) | 0b010010;
  } else if (AIE4MCRegisterClasses[AIE4::ePackSignRegClassID].contains(Reg)) {
    Result = (Encoding << 6) | 0b000010;
  } else if (AIE4MCRegisterClasses[AIE4::eUnpackSignRegClassID].contains(Reg)) {
    Result = (Encoding << 6) | 0b011010;
  } else if (AIE4MCRegisterClasses[AIE4::eVaddSignRegClassID].contains(Reg)) {
    Result = (Encoding << 6) | 0b100010;
  } else if (Reg == AIE4::lc) {
    Result = 0b0111110;
  } else if (Reg == AIE4::le) {
    Result = 0b1011110;
  } else if (Reg == AIE4::ls) {
    Result = 0b0000011;
  } else if (Reg == AIE4::CORE_ID) {
    Result = 0b0011110;
  } else {
    llvm_unreachable("Register not in mMvSclSrc");
  }
  Op = Result;
}

void AIE4MCCodeEmitter::getmMXF_XsvOpValue(const MCInst &MI, unsigned OpNo,
                                           APInt &Op,
                                           SmallVectorImpl<MCFixup> &Fixups,
                                           const MCSubtargetInfo &STI) const {
  MCOperand RegOp = MI.getOperand(OpNo);
  unsigned Reg = RegOp.getReg();
  uint64_t Result = 0;
  uint64_t Encoding = Ctx.getRegisterInfo()->getEncodingValue(Reg);

  if (AIE4MCRegisterClasses[AIE4::eMXF_XseRegClassID].contains(Reg)) {
    Result = (Encoding << 1) | 0b0;
  } else if (AIE4MCRegisterClasses[AIE4::eMXF_XsoRegClassID].contains(Reg)) {
    Result = (Encoding << 1) | 0b1;
  } else {
    llvm_unreachable("Register not in mMXF_Xsv");
  }
  Op = Result;
}

void AIE4MCCodeEmitter::getmSclStOpValue(const MCInst &MI, unsigned OpNo,
                                         APInt &Op,
                                         SmallVectorImpl<MCFixup> &Fixups,
                                         const MCSubtargetInfo &STI) const {
  MCOperand RegOp = MI.getOperand(OpNo);
  unsigned Reg = RegOp.getReg();
  uint64_t Result = 0;
  uint64_t Encoding = Ctx.getRegisterInfo()->getEncodingValue(Reg);

  if (AIE4MCRegisterClasses[AIE4::eReRegClassID].contains(Reg)) {
    Result = (Encoding << 3) | 0b001;
  } else if (AIE4MCRegisterClasses[AIE4::eRoRegClassID].contains(Reg)) {
    Result = (Encoding << 3) | 0b101;
  } else if (AIE4MCRegisterClasses[AIE4::eDNRegClassID].contains(Reg)) {
    Result = (Encoding << 4) | 0b0100;
  } else if (AIE4MCRegisterClasses[AIE4::eDJRegClassID].contains(Reg)) {
    Result = (Encoding << 4) | 0b1000;
  } else if (AIE4MCRegisterClasses[AIE4::eDCRegClassID].contains(Reg)) {
    Result = (Encoding << 4) | 0b1100;
  } else if (AIE4MCRegisterClasses[AIE4::eMRegClassID].contains(Reg)) {
    Result = (Encoding << 4) | 0b0000;
  } else if (AIE4MCRegisterClasses[AIE4::ePRegClassID].contains(Reg)) {
    Result = (Encoding << 4) | 0b0010;
  } else if (Reg == AIE4::lr) {
    Result = 0b0000110;
  } else {
    llvm_unreachable("Register not in mSclSt");
  }
  Op = Result;
}

void AIE4MCCodeEmitter::getmMXI_WssOpValue(const MCInst &MI, unsigned OpNo,
                                           APInt &Op,
                                           SmallVectorImpl<MCFixup> &Fixups,
                                           const MCSubtargetInfo &STI) const {
  MCOperand RegOp = MI.getOperand(OpNo);
  unsigned Reg = RegOp.getReg();
  uint64_t Result = 0;
  uint64_t Encoding = Ctx.getRegisterInfo()->getEncodingValue(Reg);

  if (AIE4MCRegisterClasses[AIE4::eMXI_WsleRegClassID].contains(Reg)) {
    Result = (Encoding << 2) | 0b00;
  } else if (AIE4MCRegisterClasses[AIE4::eMXI_WsloRegClassID].contains(Reg)) {
    Result = (Encoding << 2) | 0b10;
  } else if (AIE4MCRegisterClasses[AIE4::eMXI_WsheRegClassID].contains(Reg)) {
    Result = (Encoding << 2) | 0b01;
  } else if (AIE4MCRegisterClasses[AIE4::eMXI_WshoRegClassID].contains(Reg)) {
    Result = (Encoding << 2) | 0b11;
  } else {
    llvm_unreachable("Register not in mMXI_Wss");
  }
  Op = Result;
}

void AIE4MCCodeEmitter::getmRyOpValue(const MCInst &MI, unsigned OpNo,
                                      APInt &Op,
                                      SmallVectorImpl<MCFixup> &Fixups,
                                      const MCSubtargetInfo &STI) const {
  MCOperand RegOp = MI.getOperand(OpNo);
  unsigned Reg = RegOp.getReg();
  uint64_t Result = 0;
  uint64_t Encoding = Ctx.getRegisterInfo()->getEncodingValue(Reg);

  if (AIE4MCRegisterClasses[AIE4::eReRegClassID].contains(Reg)) {
    Result = (Encoding << 1) | 0b0;
  } else if (AIE4MCRegisterClasses[AIE4::eRoRegClassID].contains(Reg)) {
    Result = (Encoding << 1) | 0b1;
  } else {
    llvm_unreachable("Register not in mRy");
  }
  Op = Result;
}

void AIE4MCCodeEmitter::getmWaOpValue(const MCInst &MI, unsigned OpNo,
                                      APInt &Op,
                                      SmallVectorImpl<MCFixup> &Fixups,
                                      const MCSubtargetInfo &STI) const {
  MCOperand RegOp = MI.getOperand(OpNo);
  unsigned Reg = RegOp.getReg();
  uint64_t Result = 0;
  uint64_t Encoding = Ctx.getRegisterInfo()->getEncodingValue(Reg);

  if (AIE4MCRegisterClasses[AIE4::eWleRegClassID].contains(Reg)) {
    Result = (Encoding << 2) | 0b00;
  } else if (AIE4MCRegisterClasses[AIE4::eWloRegClassID].contains(Reg)) {
    Result = (Encoding << 2) | 0b10;
  } else if (AIE4MCRegisterClasses[AIE4::eWheRegClassID].contains(Reg)) {
    Result = (Encoding << 2) | 0b01;
  } else if (AIE4MCRegisterClasses[AIE4::eWhoRegClassID].contains(Reg)) {
    Result = (Encoding << 2) | 0b11;
  } else {
    llvm_unreachable("Register not in mWa");
  }
  Op = Result;
}

void AIE4MCCodeEmitter::getmXmOpValue(const MCInst &MI, unsigned OpNo,
                                      APInt &Op,
                                      SmallVectorImpl<MCFixup> &Fixups,
                                      const MCSubtargetInfo &STI) const {
  MCOperand RegOp = MI.getOperand(OpNo);
  unsigned Reg = RegOp.getReg();
  uint64_t Result = 0;
  uint64_t Encoding = Ctx.getRegisterInfo()->getEncodingValue(Reg);

  if (AIE4MCRegisterClasses[AIE4::eXeRegClassID].contains(Reg)) {
    Result = (Encoding << 1) | 0b0;
  } else if (AIE4MCRegisterClasses[AIE4::eXoRegClassID].contains(Reg)) {
    Result = (Encoding << 1) | 0b1;
  } else {
    llvm_unreachable("Register not in mXm");
  }
  Op = Result;
}

void AIE4MCCodeEmitter::getmMXF_WsmOpValue(const MCInst &MI, unsigned OpNo,
                                           APInt &Op,
                                           SmallVectorImpl<MCFixup> &Fixups,
                                           const MCSubtargetInfo &STI) const {
  MCOperand RegOp = MI.getOperand(OpNo);
  unsigned Reg = RegOp.getReg();
  uint64_t Result = 0;
  uint64_t Encoding = Ctx.getRegisterInfo()->getEncodingValue(Reg);

  if (AIE4MCRegisterClasses[AIE4::eMXF_WsleRegClassID].contains(Reg)) {
    Result = (Encoding << 2) | 0b00;
  } else if (AIE4MCRegisterClasses[AIE4::eMXF_WsloRegClassID].contains(Reg)) {
    Result = (Encoding << 2) | 0b10;
  } else if (AIE4MCRegisterClasses[AIE4::eMXF_WsheRegClassID].contains(Reg)) {
    Result = (Encoding << 2) | 0b01;
  } else if (AIE4MCRegisterClasses[AIE4::eMXF_WshoRegClassID].contains(Reg)) {
    Result = (Encoding << 2) | 0b11;
  } else {
    llvm_unreachable("Register not in mMXF_Wsm");
  }
  Op = Result;
}

void AIE4MCCodeEmitter::getmRaOpValue(const MCInst &MI, unsigned OpNo,
                                      APInt &Op,
                                      SmallVectorImpl<MCFixup> &Fixups,
                                      const MCSubtargetInfo &STI) const {
  MCOperand RegOp = MI.getOperand(OpNo);
  unsigned Reg = RegOp.getReg();
  uint64_t Result = 0;
  uint64_t Encoding = Ctx.getRegisterInfo()->getEncodingValue(Reg);

  if (AIE4MCRegisterClasses[AIE4::eReRegClassID].contains(Reg)) {
    Result = (Encoding << 1) | 0b0;
  } else if (AIE4MCRegisterClasses[AIE4::eRoRegClassID].contains(Reg)) {
    Result = (Encoding << 1) | 0b1;
  } else {
    llvm_unreachable("Register not in mRa");
  }
  Op = Result;
}

void AIE4MCCodeEmitter::getmR_relOpValue(const MCInst &MI, unsigned OpNo,
                                         APInt &Op,
                                         SmallVectorImpl<MCFixup> &Fixups,
                                         const MCSubtargetInfo &STI) const {
  MCOperand RegOp = MI.getOperand(OpNo);
  unsigned Reg = RegOp.getReg();
  uint64_t Result = 0;
  if (Reg == AIE4::r22) {
    Result = 0b0;
  } else if (Reg == AIE4::r23) {
    Result = 0b1;
  } else {
    llvm_unreachable("Register not in mR_rel");
  }
  Op = Result;
}

void AIE4MCCodeEmitter::getmRxOpValue(const MCInst &MI, unsigned OpNo,
                                      APInt &Op,
                                      SmallVectorImpl<MCFixup> &Fixups,
                                      const MCSubtargetInfo &STI) const {
  MCOperand RegOp = MI.getOperand(OpNo);
  unsigned Reg = RegOp.getReg();
  uint64_t Result = 0;
  uint64_t Encoding = Ctx.getRegisterInfo()->getEncodingValue(Reg);

  if (AIE4MCRegisterClasses[AIE4::eReRegClassID].contains(Reg)) {
    Result = (Encoding << 1) | 0b0;
  } else if (AIE4MCRegisterClasses[AIE4::eRoRegClassID].contains(Reg)) {
    Result = (Encoding << 1) | 0b1;
  } else {
    llvm_unreachable("Register not in mRx");
  }
  Op = Result;
}

void AIE4MCCodeEmitter::getmLdaSclOpValue(const MCInst &MI, unsigned OpNo,
                                          APInt &Op,
                                          SmallVectorImpl<MCFixup> &Fixups,
                                          const MCSubtargetInfo &STI) const {
  MCOperand RegOp = MI.getOperand(OpNo);
  unsigned Reg = RegOp.getReg();
  uint64_t Result = 0;
  uint64_t Encoding = Ctx.getRegisterInfo()->getEncodingValue(Reg);

  if (AIE4MCRegisterClasses[AIE4::eReRegClassID].contains(Reg)) {
    Result = (Encoding << 3) | 0b001;
  } else if (AIE4MCRegisterClasses[AIE4::eRoRegClassID].contains(Reg)) {
    Result = (Encoding << 3) | 0b101;
  } else if (AIE4MCRegisterClasses[AIE4::eDNRegClassID].contains(Reg)) {
    Result = (Encoding << 4) | 0b0100;
  } else if (AIE4MCRegisterClasses[AIE4::eDJRegClassID].contains(Reg)) {
    Result = (Encoding << 4) | 0b1000;
  } else if (AIE4MCRegisterClasses[AIE4::eDCRegClassID].contains(Reg)) {
    Result = (Encoding << 4) | 0b1100;
  } else if (AIE4MCRegisterClasses[AIE4::eMRegClassID].contains(Reg)) {
    Result = (Encoding << 4) | 0b0000;
  } else if (AIE4MCRegisterClasses[AIE4::ePRegClassID].contains(Reg)) {
    Result = (Encoding << 4) | 0b0010;
  } else if (Reg == AIE4::lr) {
    Result = 0b0110110;
  } else if (AIE4MCRegisterClasses[AIE4::eXEseRegClassID].contains(Reg)) {
    Result = (Encoding << 6) | 0b000110;
  } else if (AIE4MCRegisterClasses[AIE4::eXEsoRegClassID].contains(Reg)) {
    Result = (Encoding << 6) | 0b100110;
  } else if (AIE4MCRegisterClasses[AIE4::eYEsRegClassID].contains(Reg)) {
    Result = (Encoding << 6) | 0b010110;
  } else {
    llvm_unreachable("Register not in mLdaScl");
  }
  Op = Result;
}

void AIE4MCCodeEmitter::getmMv_Y_fifo_srcOpValue(
    const MCInst &MI, unsigned OpNo, APInt &Op,
    SmallVectorImpl<MCFixup> &Fixups, const MCSubtargetInfo &STI) const {
  MCOperand RegOp = MI.getOperand(OpNo);
  unsigned Reg = RegOp.getReg();
  uint64_t Result = 0;
  uint64_t Encoding = Ctx.getRegisterInfo()->getEncodingValue(Reg);

  if (AIE4MCRegisterClasses[AIE4::eYRegClassID].contains(Reg)) {
    Result = (Encoding << 5) | 0b00111;
  } else if (Reg == AIE4::sfh) {
    Result = 0b11000011;
  } else if (Reg == AIE4::sfl) {
    Result = 0b01100011;
  } else if (AIE4MCRegisterClasses[AIE4::eLdFifoHRegRegClassID].contains(Reg)) {
    Result = (Encoding << 7) | 0b0000011;
  } else if (AIE4MCRegisterClasses[AIE4::eLdFifoLRegRegClassID].contains(Reg)) {
    Result = (Encoding << 7) | 0b0100011;
  } else if (Reg == AIE4::lfe) {
    Result = 0b01000011;
  } else {
    llvm_unreachable("Register not in mMv_Y_fifo_src");
  }
  Op = Result;
}

void AIE4MCCodeEmitter::getmWsOpValue(const MCInst &MI, unsigned OpNo,
                                      APInt &Op,
                                      SmallVectorImpl<MCFixup> &Fixups,
                                      const MCSubtargetInfo &STI) const {
  MCOperand RegOp = MI.getOperand(OpNo);
  unsigned Reg = RegOp.getReg();
  uint64_t Result = 0;
  uint64_t Encoding = Ctx.getRegisterInfo()->getEncodingValue(Reg);

  if (AIE4MCRegisterClasses[AIE4::eWleRegClassID].contains(Reg)) {
    Result = (Encoding << 2) | 0b00;
  } else if (AIE4MCRegisterClasses[AIE4::eWloRegClassID].contains(Reg)) {
    Result = (Encoding << 2) | 0b10;
  } else if (AIE4MCRegisterClasses[AIE4::eWheRegClassID].contains(Reg)) {
    Result = (Encoding << 2) | 0b01;
  } else if (AIE4MCRegisterClasses[AIE4::eWhoRegClassID].contains(Reg)) {
    Result = (Encoding << 2) | 0b11;
  } else {
    llvm_unreachable("Register not in mWs");
  }
  Op = Result;
}

void AIE4MCCodeEmitter::getmMXI_WsaOpValue(const MCInst &MI, unsigned OpNo,
                                           APInt &Op,
                                           SmallVectorImpl<MCFixup> &Fixups,
                                           const MCSubtargetInfo &STI) const {
  MCOperand RegOp = MI.getOperand(OpNo);
  unsigned Reg = RegOp.getReg();
  uint64_t Result = 0;
  uint64_t Encoding = Ctx.getRegisterInfo()->getEncodingValue(Reg);

  if (AIE4MCRegisterClasses[AIE4::eMXI_WsleRegClassID].contains(Reg)) {
    Result = (Encoding << 2) | 0b00;
  } else if (AIE4MCRegisterClasses[AIE4::eMXI_WsloRegClassID].contains(Reg)) {
    Result = (Encoding << 2) | 0b10;
  } else if (AIE4MCRegisterClasses[AIE4::eMXI_WsheRegClassID].contains(Reg)) {
    Result = (Encoding << 2) | 0b01;
  } else if (AIE4MCRegisterClasses[AIE4::eMXI_WshoRegClassID].contains(Reg)) {
    Result = (Encoding << 2) | 0b11;
  } else {
    llvm_unreachable("Register not in mMXI_Wsa");
  }
  Op = Result;
}

void AIE4MCCodeEmitter::getmAguDstOpValue(const MCInst &MI, unsigned OpNo,
                                          APInt &Op,
                                          SmallVectorImpl<MCFixup> &Fixups,
                                          const MCSubtargetInfo &STI) const {
  MCOperand RegOp = MI.getOperand(OpNo);
  unsigned Reg = RegOp.getReg();
  uint64_t Result = 0;
  uint64_t Encoding = Ctx.getRegisterInfo()->getEncodingValue(Reg);

  if (AIE4MCRegisterClasses[AIE4::ePRegClassID].contains(Reg)) {
    Result = (Encoding << 3) | 0b100;
  } else if (AIE4MCRegisterClasses[AIE4::eMRegClassID].contains(Reg)) {
    Result = (Encoding << 3) | 0b011;
  } else if (AIE4MCRegisterClasses[AIE4::eDNRegClassID].contains(Reg)) {
    Result = (Encoding << 3) | 0b010;
  } else if (AIE4MCRegisterClasses[AIE4::eDJRegClassID].contains(Reg)) {
    Result = (Encoding << 3) | 0b001;
  } else if (AIE4MCRegisterClasses[AIE4::eDCRegClassID].contains(Reg)) {
    Result = (Encoding << 3) | 0b000;
  } else {
    llvm_unreachable("Register not in mAguDst");
  }
  Op = Result;
}

void AIE4MCCodeEmitter::getmRS8aOpValue(const MCInst &MI, unsigned OpNo,
                                        APInt &Op,
                                        SmallVectorImpl<MCFixup> &Fixups,
                                        const MCSubtargetInfo &STI) const {
  MCOperand RegOp = MI.getOperand(OpNo);
  unsigned Reg = RegOp.getReg();
  uint64_t Result = 0;
  uint64_t Encoding = Ctx.getRegisterInfo()->getEncodingValue(Reg);

  if (AIE4MCRegisterClasses[AIE4::eReS8RegClassID].contains(Reg)) {
    Result = (Encoding << 1) | 0b0;
  } else if (AIE4MCRegisterClasses[AIE4::eRoS8RegClassID].contains(Reg)) {
    Result = (Encoding << 1) | 0b1;
  } else {
    llvm_unreachable("Register not in mRS8a");
  }
  Op = Result;
}

void AIE4MCCodeEmitter::getmRS8xOpValue(const MCInst &MI, unsigned OpNo,
                                        APInt &Op,
                                        SmallVectorImpl<MCFixup> &Fixups,
                                        const MCSubtargetInfo &STI) const {
  MCOperand RegOp = MI.getOperand(OpNo);
  unsigned Reg = RegOp.getReg();
  uint64_t Result = 0;
  uint64_t Encoding = Ctx.getRegisterInfo()->getEncodingValue(Reg);

  if (AIE4MCRegisterClasses[AIE4::eReS8RegClassID].contains(Reg)) {
    Result = (Encoding << 1) | 0b0;
  } else if (AIE4MCRegisterClasses[AIE4::eRoS8RegClassID].contains(Reg)) {
    Result = (Encoding << 1) | 0b1;
  } else {
    llvm_unreachable("Register not in mRS8x");
  }
  Op = Result;
}

void AIE4MCCodeEmitter::getmShflXDstOpValue(const MCInst &MI, unsigned OpNo,
                                            APInt &Op,
                                            SmallVectorImpl<MCFixup> &Fixups,
                                            const MCSubtargetInfo &STI) const {
  MCOperand RegOp = MI.getOperand(OpNo);
  unsigned Reg = RegOp.getReg();
  uint64_t Result = 0;
  uint64_t Encoding = Ctx.getRegisterInfo()->getEncodingValue(Reg);

  if (AIE4MCRegisterClasses[AIE4::eXeRegClassID].contains(Reg)) {
    Result = (Encoding << 1) | 0b0;
  } else if (AIE4MCRegisterClasses[AIE4::eXoRegClassID].contains(Reg)) {
    Result = (Encoding << 1) | 0b1;
  } else {
    llvm_unreachable("Register not in mShflXDst");
  }
  Op = Result;
}

void AIE4MCCodeEmitter::getmR_acqOpValue(const MCInst &MI, unsigned OpNo,
                                         APInt &Op,
                                         SmallVectorImpl<MCFixup> &Fixups,
                                         const MCSubtargetInfo &STI) const {
  MCOperand RegOp = MI.getOperand(OpNo);
  unsigned Reg = RegOp.getReg();
  uint64_t Result = 0;
  if (Reg == AIE4::r20) {
    Result = 0b0;
  } else if (Reg == AIE4::r21) {
    Result = 0b1;
  } else {
    llvm_unreachable("Register not in mR_acq");
  }
  Op = Result;
}

void AIE4MCCodeEmitter::getmMvSclDstCgOpValue(
    const MCInst &MI, unsigned OpNo, APInt &Op,
    SmallVectorImpl<MCFixup> &Fixups, const MCSubtargetInfo &STI) const {
  MCOperand RegOp = MI.getOperand(OpNo);
  unsigned Reg = RegOp.getReg();
  uint64_t Result = 0;
  uint64_t Encoding = Ctx.getRegisterInfo()->getEncodingValue(Reg);

  if (AIE4MCRegisterClasses[AIE4::eReRegClassID].contains(Reg)) {
    Result = (Encoding << 3) | 0b001;
  } else if (AIE4MCRegisterClasses[AIE4::eRoRegClassID].contains(Reg)) {
    Result = (Encoding << 3) | 0b101;
  } else if (AIE4MCRegisterClasses[AIE4::eDNRegClassID].contains(Reg)) {
    Result = (Encoding << 4) | 0b0100;
  } else if (AIE4MCRegisterClasses[AIE4::eDJRegClassID].contains(Reg)) {
    Result = (Encoding << 4) | 0b1000;
  } else if (AIE4MCRegisterClasses[AIE4::eDCRegClassID].contains(Reg)) {
    Result = (Encoding << 4) | 0b1100;
  } else if (AIE4MCRegisterClasses[AIE4::eMRegClassID].contains(Reg)) {
    Result = (Encoding << 4) | 0b0000;
  } else if (AIE4MCRegisterClasses[AIE4::ePRegClassID].contains(Reg)) {
    Result = (Encoding << 4) | 0b0110;
  } else if (AIE4MCRegisterClasses[AIE4::eSRegClassID].contains(Reg)) {
    Result = (Encoding << 5) | 0b01110;
  } else if (Reg == AIE4::lr) {
    Result = 0b0111110;
  } else if (Reg == AIE4::sp) {
    Result = 0b1011110;
  } else if (AIE4MCRegisterClasses[AIE4::eSRSSignRegClassID].contains(Reg)) {
    Result = (Encoding << 6) | 0b001010;
  } else if (AIE4MCRegisterClasses[AIE4::eUPSSignRegClassID].contains(Reg)) {
    Result = (Encoding << 6) | 0b010010;
  } else if (AIE4MCRegisterClasses[AIE4::ePackSignRegClassID].contains(Reg)) {
    Result = (Encoding << 6) | 0b000010;
  } else if (AIE4MCRegisterClasses[AIE4::eUnpackSignRegClassID].contains(Reg)) {
    Result = (Encoding << 6) | 0b011010;
  } else if (AIE4MCRegisterClasses[AIE4::eVaddSignRegClassID].contains(Reg)) {
    Result = (Encoding << 6) | 0b100010;
  } else if (Reg == AIE4::lc) {
    Result = 0b0011110;
  } else {
    llvm_unreachable("Register not in mMvSclDstCg");
  }
  Op = Result;
}

void AIE4MCCodeEmitter::getmXnOpValue(const MCInst &MI, unsigned OpNo,
                                      APInt &Op,
                                      SmallVectorImpl<MCFixup> &Fixups,
                                      const MCSubtargetInfo &STI) const {
  MCOperand RegOp = MI.getOperand(OpNo);
  unsigned Reg = RegOp.getReg();
  uint64_t Result = 0;
  uint64_t Encoding = Ctx.getRegisterInfo()->getEncodingValue(Reg);

  if (AIE4MCRegisterClasses[AIE4::eXeRegClassID].contains(Reg)) {
    Result = (Encoding << 1) | 0b0;
  } else if (AIE4MCRegisterClasses[AIE4::eXoRegClassID].contains(Reg)) {
    Result = (Encoding << 1) | 0b1;
  } else {
    llvm_unreachable("Register not in mXn");
  }
  Op = Result;
}

void AIE4MCCodeEmitter::getmXvOpValue(const MCInst &MI, unsigned OpNo,
                                      APInt &Op,
                                      SmallVectorImpl<MCFixup> &Fixups,
                                      const MCSubtargetInfo &STI) const {
  MCOperand RegOp = MI.getOperand(OpNo);
  unsigned Reg = RegOp.getReg();
  uint64_t Result = 0;
  uint64_t Encoding = Ctx.getRegisterInfo()->getEncodingValue(Reg);

  if (AIE4MCRegisterClasses[AIE4::eXeRegClassID].contains(Reg)) {
    Result = (Encoding << 1) | 0b0;
  } else if (AIE4MCRegisterClasses[AIE4::eXoRegClassID].contains(Reg)) {
    Result = (Encoding << 1) | 0b1;
  } else {
    llvm_unreachable("Register not in mXv");
  }
  Op = Result;
}

void AIE4MCCodeEmitter::getmMXF_WssOpValue(const MCInst &MI, unsigned OpNo,
                                           APInt &Op,
                                           SmallVectorImpl<MCFixup> &Fixups,
                                           const MCSubtargetInfo &STI) const {
  MCOperand RegOp = MI.getOperand(OpNo);
  unsigned Reg = RegOp.getReg();
  uint64_t Result = 0;
  uint64_t Encoding = Ctx.getRegisterInfo()->getEncodingValue(Reg);

  if (AIE4MCRegisterClasses[AIE4::eMXF_WsleRegClassID].contains(Reg)) {
    Result = (Encoding << 2) | 0b00;
  } else if (AIE4MCRegisterClasses[AIE4::eMXF_WsloRegClassID].contains(Reg)) {
    Result = (Encoding << 2) | 0b10;
  } else if (AIE4MCRegisterClasses[AIE4::eMXF_WsheRegClassID].contains(Reg)) {
    Result = (Encoding << 2) | 0b01;
  } else if (AIE4MCRegisterClasses[AIE4::eMXF_WshoRegClassID].contains(Reg)) {
    Result = (Encoding << 2) | 0b11;
  } else {
    llvm_unreachable("Register not in mMXF_Wss");
  }
  Op = Result;
}

void AIE4MCCodeEmitter::getmAluCgOpValue(const MCInst &MI, unsigned OpNo,
                                         APInt &Op,
                                         SmallVectorImpl<MCFixup> &Fixups,
                                         const MCSubtargetInfo &STI) const {
  MCOperand RegOp = MI.getOperand(OpNo);
  unsigned Reg = RegOp.getReg();
  uint64_t Result = 0;
  uint64_t Encoding = Ctx.getRegisterInfo()->getEncodingValue(Reg);

  if (AIE4MCRegisterClasses[AIE4::eReRegClassID].contains(Reg)) {
    Result = (Encoding << 2) | 0b00;
  } else if (AIE4MCRegisterClasses[AIE4::eRoRegClassID].contains(Reg)) {
    Result = (Encoding << 2) | 0b10;
  } else if (Reg == AIE4::lc) {
    Result = 0b000001;
  } else {
    llvm_unreachable("Register not in mAluCg");
  }
  Op = Result;
}

void AIE4MCCodeEmitter::getmMXI_XssOpValue(const MCInst &MI, unsigned OpNo,
                                           APInt &Op,
                                           SmallVectorImpl<MCFixup> &Fixups,
                                           const MCSubtargetInfo &STI) const {
  MCOperand RegOp = MI.getOperand(OpNo);
  unsigned Reg = RegOp.getReg();
  uint64_t Result = 0;
  uint64_t Encoding = Ctx.getRegisterInfo()->getEncodingValue(Reg);

  if (AIE4MCRegisterClasses[AIE4::eMXI_XseRegClassID].contains(Reg)) {
    Result = (Encoding << 1) | 0b0;
  } else if (AIE4MCRegisterClasses[AIE4::eMXI_XsoRegClassID].contains(Reg)) {
    Result = (Encoding << 1) | 0b1;
  } else {
    llvm_unreachable("Register not in mMXI_Xss");
  }
  Op = Result;
}

void AIE4MCCodeEmitter::getmWs_128bOpValue(const MCInst &MI, unsigned OpNo,
                                           APInt &Op,
                                           SmallVectorImpl<MCFixup> &Fixups,
                                           const MCSubtargetInfo &STI) const {
  MCOperand RegOp = MI.getOperand(OpNo);
  unsigned Reg = RegOp.getReg();
  uint64_t Result = 0;
  uint64_t Encoding = Ctx.getRegisterInfo()->getEncodingValue(Reg);

  if (AIE4MCRegisterClasses[AIE4::eWleRegClassID].contains(Reg)) {
    Result = (Encoding << 2) | 0b00;
  } else if (AIE4MCRegisterClasses[AIE4::eWloRegClassID].contains(Reg)) {
    Result = (Encoding << 2) | 0b10;
  } else if (AIE4MCRegisterClasses[AIE4::eWheRegClassID].contains(Reg)) {
    Result = (Encoding << 2) | 0b01;
  } else if (AIE4MCRegisterClasses[AIE4::eWhoRegClassID].contains(Reg)) {
    Result = (Encoding << 2) | 0b11;
  } else {
    llvm_unreachable("Register not in mWs_128b");
  }
  Op = Result;
}

void AIE4MCCodeEmitter::getmRS16mOpValue(const MCInst &MI, unsigned OpNo,
                                         APInt &Op,
                                         SmallVectorImpl<MCFixup> &Fixups,
                                         const MCSubtargetInfo &STI) const {
  MCOperand RegOp = MI.getOperand(OpNo);
  unsigned Reg = RegOp.getReg();
  uint64_t Result = 0;
  uint64_t Encoding = Ctx.getRegisterInfo()->getEncodingValue(Reg);

  if (AIE4MCRegisterClasses[AIE4::eReS16RegClassID].contains(Reg)) {
    Result = (Encoding << 1) | 0b0;
  } else if (AIE4MCRegisterClasses[AIE4::eRoS16RegClassID].contains(Reg)) {
    Result = (Encoding << 1) | 0b1;
  } else {
    llvm_unreachable("Register not in mRS16m");
  }
  Op = Result;
}

void AIE4MCCodeEmitter::getmMv_X_dstOpValue(const MCInst &MI, unsigned OpNo,
                                            APInt &Op,
                                            SmallVectorImpl<MCFixup> &Fixups,
                                            const MCSubtargetInfo &STI) const {
  MCOperand RegOp = MI.getOperand(OpNo);
  unsigned Reg = RegOp.getReg();
  uint64_t Result = 0;
  uint64_t Encoding = Ctx.getRegisterInfo()->getEncodingValue(Reg);

  if (AIE4MCRegisterClasses[AIE4::eXeRegClassID].contains(Reg)) {
    Result = (Encoding << 6) | 0b000011;
  } else if (AIE4MCRegisterClasses[AIE4::eXoRegClassID].contains(Reg)) {
    Result = (Encoding << 6) | 0b100011;
  } else {
    llvm_unreachable("Register not in mMv_X_dst");
  }
  Op = Result;
}

void AIE4MCCodeEmitter::getmXaOpValue(const MCInst &MI, unsigned OpNo,
                                      APInt &Op,
                                      SmallVectorImpl<MCFixup> &Fixups,
                                      const MCSubtargetInfo &STI) const {
  MCOperand RegOp = MI.getOperand(OpNo);
  unsigned Reg = RegOp.getReg();
  uint64_t Result = 0;
  uint64_t Encoding = Ctx.getRegisterInfo()->getEncodingValue(Reg);

  if (AIE4MCRegisterClasses[AIE4::eXeRegClassID].contains(Reg)) {
    Result = (Encoding << 1) | 0b0;
  } else if (AIE4MCRegisterClasses[AIE4::eXoRegClassID].contains(Reg)) {
    Result = (Encoding << 1) | 0b1;
  } else {
    llvm_unreachable("Register not in mXa");
  }
  Op = Result;
}

void AIE4MCCodeEmitter::getmRS8yOpValue(const MCInst &MI, unsigned OpNo,
                                        APInt &Op,
                                        SmallVectorImpl<MCFixup> &Fixups,
                                        const MCSubtargetInfo &STI) const {
  MCOperand RegOp = MI.getOperand(OpNo);
  unsigned Reg = RegOp.getReg();
  uint64_t Result = 0;
  uint64_t Encoding = Ctx.getRegisterInfo()->getEncodingValue(Reg);

  if (AIE4MCRegisterClasses[AIE4::eReS8RegClassID].contains(Reg)) {
    Result = (Encoding << 1) | 0b0;
  } else if (AIE4MCRegisterClasses[AIE4::eRoS8RegClassID].contains(Reg)) {
    Result = (Encoding << 1) | 0b1;
  } else {
    llvm_unreachable("Register not in mRS8y");
  }
  Op = Result;
}

void AIE4MCCodeEmitter::getmWmOpValue(const MCInst &MI, unsigned OpNo,
                                      APInt &Op,
                                      SmallVectorImpl<MCFixup> &Fixups,
                                      const MCSubtargetInfo &STI) const {
  MCOperand RegOp = MI.getOperand(OpNo);
  unsigned Reg = RegOp.getReg();
  uint64_t Result = 0;
  uint64_t Encoding = Ctx.getRegisterInfo()->getEncodingValue(Reg);

  if (AIE4MCRegisterClasses[AIE4::eWleRegClassID].contains(Reg)) {
    Result = (Encoding << 2) | 0b00;
  } else if (AIE4MCRegisterClasses[AIE4::eWloRegClassID].contains(Reg)) {
    Result = (Encoding << 2) | 0b10;
  } else if (AIE4MCRegisterClasses[AIE4::eWheRegClassID].contains(Reg)) {
    Result = (Encoding << 2) | 0b01;
  } else if (AIE4MCRegisterClasses[AIE4::eWhoRegClassID].contains(Reg)) {
    Result = (Encoding << 2) | 0b11;
  } else {
    llvm_unreachable("Register not in mWm");
  }
  Op = Result;
}

void AIE4MCCodeEmitter::getmQb_1K_MROpValue(const MCInst &MI, unsigned OpNo,
                                            APInt &Op,
                                            SmallVectorImpl<MCFixup> &Fixups,
                                            const MCSubtargetInfo &STI) const {
  MCOperand RegOp = MI.getOperand(OpNo);
  unsigned Reg = RegOp.getReg();
  uint64_t Result = 0;
  if (Reg == AIE4::zqa_r0) {
    Result = 0b000;
  } else if (Reg == AIE4::zqa_r1) {
    Result = 0b001;
  } else if (Reg == AIE4::zqa_r2) {
    Result = 0b010;
  } else if (Reg == AIE4::zqa_r3) {
    Result = 0b011;
  } else if (Reg == AIE4::zqa_r4) {
    Result = 0b100;
  } else if (Reg == AIE4::zqa_r5) {
    Result = 0b101;
  } else {
    llvm_unreachable("Register not in mQb_1K_MR");
  }
  Op = Result;
}

void AIE4MCCodeEmitter::getmXs_splitOpValue(const MCInst &MI, unsigned OpNo,
                                            APInt &Op,
                                            SmallVectorImpl<MCFixup> &Fixups,
                                            const MCSubtargetInfo &STI) const {
  MCOperand RegOp = MI.getOperand(OpNo);
  unsigned Reg = RegOp.getReg();
  uint64_t Result = 0;
  uint64_t Encoding = Ctx.getRegisterInfo()->getEncodingValue(Reg);

  if (AIE4MCRegisterClasses[AIE4::eXeRegClassID].contains(Reg)) {
    Result = (Encoding << 1) | 0b0;
  } else if (AIE4MCRegisterClasses[AIE4::eXoRegClassID].contains(Reg)) {
    Result = (Encoding << 1) | 0b1;
  } else {
    llvm_unreachable("Register not in mXs_split");
  }
  Op = Result;
}

void AIE4MCCodeEmitter::getmMXF_XsnOpValue(const MCInst &MI, unsigned OpNo,
                                           APInt &Op,
                                           SmallVectorImpl<MCFixup> &Fixups,
                                           const MCSubtargetInfo &STI) const {
  MCOperand RegOp = MI.getOperand(OpNo);
  unsigned Reg = RegOp.getReg();
  uint64_t Result = 0;
  uint64_t Encoding = Ctx.getRegisterInfo()->getEncodingValue(Reg);

  if (AIE4MCRegisterClasses[AIE4::eMXF_XseRegClassID].contains(Reg)) {
    Result = (Encoding << 1) | 0b0;
  } else if (AIE4MCRegisterClasses[AIE4::eMXF_XsoRegClassID].contains(Reg)) {
    Result = (Encoding << 1) | 0b1;
  } else {
    llvm_unreachable("Register not in mMXF_Xsn");
  }
  Op = Result;
}

void AIE4MCCodeEmitter::getmSCmOpValue(const MCInst &MI, unsigned OpNo,
                                       APInt &Op,
                                       SmallVectorImpl<MCFixup> &Fixups,
                                       const MCSubtargetInfo &STI) const {
  MCOperand RegOp = MI.getOperand(OpNo);
  unsigned Reg = RegOp.getReg();
  uint64_t Result = 0;
  if (Reg == AIE4::crSat) {
    Result = 0b100100;
  } else if (Reg == AIE4::crRnd) {
    Result = 0b011110;
  } else if (Reg == AIE4::crVecSat) {
    Result = 0b101100;
  } else if (Reg == AIE4::crVecRnd) {
    Result = 0b101010;
  } else if (Reg == AIE4::crFPMMask) {
    Result = 0b010000;
  } else if (Reg == AIE4::crF2IMask) {
    Result = 0b001000;
  } else if (Reg == AIE4::crF2FMask) {
    Result = 0b000110;
  } else if (Reg == AIE4::crF2BMask) {
    Result = 0b000100;
  } else if (Reg == AIE4::crSRSMode) {
    Result = 0b100010;
  } else if (Reg == AIE4::crUPSMode) {
    Result = 0b100110;
  } else if (Reg == AIE4::crUnpackSize) {
    Result = 0b101000;
  } else if (Reg == AIE4::crPackSize) {
    Result = 0b011100;
  } else if (Reg == AIE4::crFPConvSat) {
    Result = 0b001110;
  } else if (Reg == AIE4::crF2BConvSat) {
    Result = 0b000010;
  } else if (Reg == AIE4::crF2BConvEBS) {
    Result = 0b000000;
  } else if (Reg == AIE4::crFPOrder) {
    Result = 0b010100;
  } else if (Reg == AIE4::crSCDEn) {
    Result = 0b100000;
  } else if (Reg == AIE4::crMCDEn) {
    Result = 0b011010;
  } else if (Reg == AIE4::crFPNlfMask) {
    Result = 0b010010;
  } else if (Reg == AIE4::crFPVMask) {
    Result = 0b010110;
  } else if (Reg == AIE4::crFPCnvFx2FlMask) {
    Result = 0b001100;
  } else if (Reg == AIE4::crFPCnvFl2FxMask) {
    Result = 0b001010;
  } else if (Reg == AIE4::crIntMMode) {
    Result = 0b011000;
  } else if (Reg == AIE4::srCarry) {
    Result = 0b000001;
  } else if (Reg == AIE4::srSRS_of) {
    Result = 0b011101;
  } else if (Reg == AIE4::srUPS_of) {
    Result = 0b100001;
  } else if (Reg == AIE4::srFifo_of) {
    Result = 0b010011;
  } else if (Reg == AIE4::srFifo_uf) {
    Result = 0b010101;
  } else if (Reg == AIE4::srSparse_of) {
    Result = 0b011111;
  } else if (Reg == AIE4::srFPMFlags) {
    Result = 0b001101;
  } else if (Reg == AIE4::srF2IFlags) {
    Result = 0b000111;
  } else if (Reg == AIE4::srF2FFlags) {
    Result = 0b000101;
  } else if (Reg == AIE4::srF2BFlags) {
    Result = 0b000011;
  } else if (Reg == AIE4::srMX6bError) {
    Result = 0b011011;
  } else if (Reg == AIE4::srFPVFlags) {
    Result = 0b010001;
  } else if (Reg == AIE4::srFPNlf) {
    Result = 0b001111;
  } else if (Reg == AIE4::srFPCnvFx2Fl) {
    Result = 0b001011;
  } else if (Reg == AIE4::srFPCnvFl2Fx) {
    Result = 0b001001;
  } else if (Reg == AIE4::srFifoa_wd) {
    Result = 0b010111;
  } else if (Reg == AIE4::srFifob_wd) {
    Result = 0b011001;
  } else if (Reg == AIE4::srSS0_tlast) {
    Result = 0b100111;
  } else if (Reg == AIE4::srSS0_cf) {
    Result = 0b100011;
  } else if (Reg == AIE4::srSS0_tkeep) {
    Result = 0b100101;
  } else if (Reg == AIE4::srSS1_tlast) {
    Result = 0b101101;
  } else if (Reg == AIE4::srSS1_cf) {
    Result = 0b101001;
  } else if (Reg == AIE4::srSS1_tkeep) {
    Result = 0b101011;
  } else {
    llvm_unreachable("Register not in mSCm");
  }
  Op = Result;
}

void AIE4MCCodeEmitter::getmMXF_XssOpValue(const MCInst &MI, unsigned OpNo,
                                           APInt &Op,
                                           SmallVectorImpl<MCFixup> &Fixups,
                                           const MCSubtargetInfo &STI) const {
  MCOperand RegOp = MI.getOperand(OpNo);
  unsigned Reg = RegOp.getReg();
  uint64_t Result = 0;
  uint64_t Encoding = Ctx.getRegisterInfo()->getEncodingValue(Reg);

  if (AIE4MCRegisterClasses[AIE4::eMXF_XseRegClassID].contains(Reg)) {
    Result = (Encoding << 1) | 0b0;
  } else if (AIE4MCRegisterClasses[AIE4::eMXF_XsoRegClassID].contains(Reg)) {
    Result = (Encoding << 1) | 0b1;
  } else {
    llvm_unreachable("Register not in mMXF_Xss");
  }
  Op = Result;
}

void AIE4MCCodeEmitter::getmLdaCgOpValue(const MCInst &MI, unsigned OpNo,
                                         APInt &Op,
                                         SmallVectorImpl<MCFixup> &Fixups,
                                         const MCSubtargetInfo &STI) const {
  MCOperand RegOp = MI.getOperand(OpNo);
  unsigned Reg = RegOp.getReg();
  uint64_t Result = 0;
  uint64_t Encoding = Ctx.getRegisterInfo()->getEncodingValue(Reg);

  if (AIE4MCRegisterClasses[AIE4::eReRegClassID].contains(Reg)) {
    Result = (Encoding << 3) | 0b000;
  } else if (AIE4MCRegisterClasses[AIE4::eRoRegClassID].contains(Reg)) {
    Result = (Encoding << 3) | 0b100;
  } else if (AIE4MCRegisterClasses[AIE4::eDNRegClassID].contains(Reg)) {
    Result = (Encoding << 4) | 0b0110;
  } else if (AIE4MCRegisterClasses[AIE4::eDJRegClassID].contains(Reg)) {
    Result = (Encoding << 4) | 0b1010;
  } else if (AIE4MCRegisterClasses[AIE4::eDCRegClassID].contains(Reg)) {
    Result = (Encoding << 4) | 0b1110;
  } else if (AIE4MCRegisterClasses[AIE4::eMRegClassID].contains(Reg)) {
    Result = (Encoding << 4) | 0b0010;
  } else if (AIE4MCRegisterClasses[AIE4::ePRegClassID].contains(Reg)) {
    Result = (Encoding << 4) | 0b1101;
  } else if (Reg == AIE4::lc) {
    Result = 0b0010101;
  } else {
    llvm_unreachable("Register not in mLdaCg");
  }
  Op = Result;
}

void AIE4MCCodeEmitter::getmMXI_XsnOpValue(const MCInst &MI, unsigned OpNo,
                                           APInt &Op,
                                           SmallVectorImpl<MCFixup> &Fixups,
                                           const MCSubtargetInfo &STI) const {
  MCOperand RegOp = MI.getOperand(OpNo);
  unsigned Reg = RegOp.getReg();
  uint64_t Result = 0;
  uint64_t Encoding = Ctx.getRegisterInfo()->getEncodingValue(Reg);

  if (AIE4MCRegisterClasses[AIE4::eMXI_XseRegClassID].contains(Reg)) {
    Result = (Encoding << 1) | 0b0;
  } else if (AIE4MCRegisterClasses[AIE4::eMXI_XsoRegClassID].contains(Reg)) {
    Result = (Encoding << 1) | 0b1;
  } else {
    llvm_unreachable("Register not in mMXI_Xsn");
  }
  Op = Result;
}

void AIE4MCCodeEmitter::getmXbOpValue(const MCInst &MI, unsigned OpNo,
                                      APInt &Op,
                                      SmallVectorImpl<MCFixup> &Fixups,
                                      const MCSubtargetInfo &STI) const {
  MCOperand RegOp = MI.getOperand(OpNo);
  unsigned Reg = RegOp.getReg();
  uint64_t Result = 0;
  uint64_t Encoding = Ctx.getRegisterInfo()->getEncodingValue(Reg);

  if (AIE4MCRegisterClasses[AIE4::eXeRegClassID].contains(Reg)) {
    Result = (Encoding << 1) | 0b0;
  } else if (AIE4MCRegisterClasses[AIE4::eXoRegClassID].contains(Reg)) {
    Result = (Encoding << 1) | 0b1;
  } else {
    llvm_unreachable("Register not in mXb");
  }
  Op = Result;
}

void AIE4MCCodeEmitter::getmSS_statusOpValue(const MCInst &MI, unsigned OpNo,
                                             APInt &Op,
                                             SmallVectorImpl<MCFixup> &Fixups,
                                             const MCSubtargetInfo &STI) const {
  MCOperand RegOp = MI.getOperand(OpNo);
  unsigned Reg = RegOp.getReg();
  uint64_t Result = 0;
  if (Reg == AIE4::srSS_tlast) {
    Result = 0b10;
  } else if (Reg == AIE4::srSS_cf) {
    Result = 0b00;
  } else if (Reg == AIE4::srSS_tkeep) {
    Result = 0b01;
  } else {
    llvm_unreachable("Register not in mSS_status");
  }
  Op = Result;
}

void AIE4MCCodeEmitter::getmRmOpValue(const MCInst &MI, unsigned OpNo,
                                      APInt &Op,
                                      SmallVectorImpl<MCFixup> &Fixups,
                                      const MCSubtargetInfo &STI) const {
  MCOperand RegOp = MI.getOperand(OpNo);
  unsigned Reg = RegOp.getReg();
  uint64_t Result = 0;
  uint64_t Encoding = Ctx.getRegisterInfo()->getEncodingValue(Reg);

  if (AIE4MCRegisterClasses[AIE4::eReRegClassID].contains(Reg)) {
    Result = (Encoding << 1) | 0b0;
  } else if (AIE4MCRegisterClasses[AIE4::eRoRegClassID].contains(Reg)) {
    Result = (Encoding << 1) | 0b1;
  } else {
    llvm_unreachable("Register not in mRm");
  }
  Op = Result;
}
