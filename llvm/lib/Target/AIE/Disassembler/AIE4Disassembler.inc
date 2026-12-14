//===-AIE4Disassembler.inc ---------------------------------*- tablegen -*-===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2025 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//
//* Automatically generated file, do not edit! *

// Decoder Tables for Enumerator Register Classes.
static const unsigned eZQaDecoderTable[] = {
    zqa0,  zqa1,  zqa2,  zqa3,  zqa4,  zqa5,  zqa6,  zqa7,  zqa8,  zqa9,  zqa10,
    zqa11, zqa12, zqa13, zqa14, zqa15, zqa16, zqa17, zqa18, zqa19, zqa20, zqa21,
    zqa22, zqa23, zqa24, zqa25, zqa26, zqa27, zqa28, zqa29, zqa30, zqa31};
TABLEBASEDDECODER(eZQa)
static const unsigned eZEGaDecoderTable[] = {
    zega0,  zega1,  zega2,  zega3,  zega4,  zega5,  zega6,  zega7,
    zega8,  zega9,  zega10, zega11, zega12, zega13, zega14, zega15,
    zega16, zega17, zega18, zega19, zega20, zega21, zega22, zega23,
    zega24, zega25, zega26, zega27, zega28, zega29, zega30, zega31};
TABLEBASEDDECODER(eZEGa)
static const unsigned eIDecoderTable[] = {idx0, idx1, idx2, idx3,
                                          idx4, idx5, idx6, idx7};
TABLEBASEDDECODER(eI)
static const unsigned eZSaDecoderTable[] = {
    zsa0,  zsa1,  zsa2,  zsa3,  zsa4,  zsa5,  zsa6,  zsa7,  zsa8,  zsa9,  zsa10,
    zsa11, zsa12, zsa13, zsa14, zsa15, zsa16, zsa17, zsa18, zsa19, zsa20, zsa21,
    zsa22, zsa23, zsa24, zsa25, zsa26, zsa27, zsa28, zsa29, zsa30, zsa31};
TABLEBASEDDECODER(eZSa)
static const unsigned eDJDecoderTable[] = {dj0, dj1, dj2, dj3,
                                           dj4, dj5, dj6, dj7};
TABLEBASEDDECODER(eDJ)
static const unsigned eDSDecoderTable[] = {d0, d1, d2, d3};
static const unsigned eDNHDecoderTable[] = {dn4, dn5, dn6, dn7};
static const unsigned eDCDecoderTable[] = {dc0, dc1, dc2, dc3,
                                           dc4, dc5, dc6, dc7};
static const unsigned eZTaDecoderTable[] = {
    zta0,  zta1,  zta2,  zta3,  zta4,  zta5,  zta6,  zta7,  zta8,  zta9,  zta10,
    zta11, zta12, zta13, zta14, zta15, zta16, zta17, zta18, zta19, zta20, zta21,
    zta22, zta23, zta24, zta25, zta26, zta27, zta28, zta29, zta30, zta31};
TABLEBASEDDECODER(eZTa)
static const unsigned eMXI_YsDecoderTable[] = {mxi_y0, mxi_y1};
TABLEBASEDDECODER(eMXI_Ys)
static const unsigned eDJLDecoderTable[] = {dj0, dj1, dj2, dj3};
static const unsigned eLDecoderTable[] = {l0, l1, l2,  l3,  l4,  l5,  l6,  l7,
                                          l8, l9, l10, l11, l12, l13, l14, l15};
TABLEBASEDDECODER(eL)
static const unsigned eDCHDecoderTable[] = {dc4, dc5, dc6, dc7};
static const unsigned eDJHDecoderTable[] = {dj4, dj5, dj6, dj7};
static const unsigned eDNDecoderTable[] = {dn0, dn1, dn2, dn3,
                                           dn4, dn5, dn6, dn7};
static const unsigned eLdFifoRegDecoderTable[] = {lf0, lf1};
static const unsigned eLS8DecoderTable[] = {l0, l1, l2, l3, l4, l5, l6, l7};
TABLEBASEDDECODER(eLS8)
static const unsigned ePDecoderTable[] = {p0, p1, p2, p3, p4, p5, p6, p7};
TABLEBASEDDECODER(eP)
static const unsigned eYDecoderTable[] = {
    llvm::AIE4::y0, llvm::AIE4::y1, llvm::AIE4::y2, llvm::AIE4::y3,
    llvm::AIE4::y4, llvm::AIE4::y5, llvm::AIE4::y6, llvm::AIE4::y7};
TABLEBASEDDECODER(eY)
static const unsigned eDNLDecoderTable[] = {dn0, dn1, dn2, dn3};
static const unsigned ePSDecoderTable[] = {p0, p1};
static const unsigned eDDecoderTable[] = {d0, d1, d2, d3, d4, d5, d6, d7};
static const unsigned eMXF_YsDecoderTable[] = {mxf_y0, mxf_y1};
TABLEBASEDDECODER(eMXF_Ys)
static const unsigned eSDecoderTable[] = {s0, s1, s2, s3};
TABLEBASEDDECODER(eS)
static const unsigned eZEaDecoderTable[] = {
    zea0,  zea1,  zea2,  zea3,  zea4,  zea5,  zea6,  zea7,  zea8,  zea9,  zea10,
    zea11, zea12, zea13, zea14, zea15, zea16, zea17, zea18, zea19, zea20, zea21,
    zea22, zea23, zea24, zea25, zea26, zea27, zea28, zea29, zea30, zea31};
TABLEBASEDDECODER(eZEa)
static const unsigned eMDecoderTable[] = {m0, m1, m2, m3, m4, m5, m6, m7};
TABLEBASEDDECODER(eM)
static const unsigned eF_ZaDecoderTable[] = {
    f_za0,  f_za1,  f_za2,  f_za3,  f_za4,  f_za5,  f_za6,  f_za7,
    f_za8,  f_za9,  f_za10, f_za11, f_za12, f_za13, f_za14, f_za15,
    f_za16, f_za17, f_za18, f_za19, f_za20, f_za21, f_za22, f_za23,
    f_za24, f_za25, f_za26, f_za27, f_za28, f_za29, f_za30, f_za31};
TABLEBASEDDECODER(eF_Za)
static const unsigned eDCLDecoderTable[] = {dc0, dc1, dc2, dc3};
// Decoder Tables for 'Compound' Register Classes.
static const unsigned mMXI_XsvDecoderTable[] = {mxi_x0, mxi_x1, mxi_x2, mxi_x3};
TABLEBASEDDECODER(mMXI_Xsv)
static const unsigned mRV4sDecoderTable[] = {r8, r9, r10, r11};
TABLEBASEDDECODER(mRV4s)
static const unsigned mCRxDecoderTable[] = {crF2BConvEBS,
                                            packSign0,
                                            crF2BConvSat,
                                            packSign0,
                                            crF2BMask,
                                            srsSign0,
                                            crF2FMask,
                                            srsSign0,
                                            crF2IMask,
                                            upsSign0,
                                            crFPCnvFl2FxMask,
                                            upsSign0,
                                            crFPCnvFx2FlMask,
                                            unpackSign0,
                                            crFPConvSat,
                                            unpackSign0,
                                            crFPMMask,
                                            vaddSign0,
                                            crFPNlfMask,
                                            vaddSign0,
                                            crFPOrder,
                                            0,
                                            crFPVMask,
                                            0,
                                            crIntMMode,
                                            0,
                                            crMCDEn,
                                            0,
                                            crPackSize,
                                            0,
                                            crRnd,
                                            0,
                                            crSCDEn,
                                            packSign1,
                                            crSRSMode,
                                            packSign1,
                                            crSat,
                                            srsSign1,
                                            crUPSMode,
                                            srsSign1,
                                            crUnpackSize,
                                            upsSign1,
                                            crVecRnd,
                                            upsSign1,
                                            crVecSat,
                                            unpackSign1,
                                            0,
                                            unpackSign1,
                                            0,
                                            vaddSign1,
                                            0,
                                            vaddSign1,
                                            0,
                                            0,
                                            0,
                                            0,
                                            0,
                                            0,
                                            0,
                                            0,
                                            0,
                                            0,
                                            0,
                                            0};
TABLEBASEDDECODER(mCRx)
static const unsigned mAguSrcDecoderTable[] = {
    r0,  dc0, p0, 0, r1,  dj0, 0, 0, r2,  dn0, 0, 0, r3,  m0, 0, 0,
    r4,  dc1, p1, 0, r5,  dj1, 0, 0, r6,  dn1, 0, 0, r7,  m1, 0, 0,
    r8,  dc2, p2, 0, r9,  dj2, 0, 0, r10, dn2, 0, 0, r11, m2, 0, 0,
    r12, dc3, p3, 0, r13, dj3, 0, 0, r14, dn3, 0, 0, r15, m3, 0, 0,
    r16, dc4, p4, 0, r17, dj4, 0, 0, r18, dn4, 0, 0, r19, m4, 0, 0,
    r20, dc5, p5, 0, r21, dj5, 0, 0, r22, dn5, 0, 0, r23, m5, 0, 0,
    r24, dc6, p6, 0, r25, dj6, 0, 0, r26, dn6, 0, 0, r27, m6, 0, 0,
    r28, dc7, p7, 0, r29, dj7, 0, 0, r30, dn7, 0, 0, r31, m7, 0, 0};
TABLEBASEDDECODER(mAguSrc)
static const unsigned mRS8sDecoderTable[] = {r0, r1, r2, r3, r4, r5, r6, r7};
TABLEBASEDDECODER(mRS8s)
static const unsigned mRv8DecoderTable[] = {r8,  r9,  r10, r11,
                                            r12, r13, r14, r15};
TABLEBASEDDECODER(mRv8)
static const unsigned mMvSclDstDecoderTable[] = {
    m0,  r0,  packSign0,   0, dn0, r1,  p0,          0, dj0, r2,  srsSign0,  0,
    dc0, r3,  s0,          0, m1,  r4,  upsSign0,    0, dn1, r5,  p1,        0,
    dj1, r6,  unpackSign0, 0, dc1, r7,  lc,          0, m2,  r8,  vaddSign0, 0,
    dn2, r9,  p2,          0, dj2, r10, 0,           0, dc2, r11, s1,        0,
    m3,  r12, 0,           0, dn3, r13, p3,          0, dj3, r14, 0,         0,
    dc3, r15, lr,          0, m4,  r16, packSign1,   0, dn4, r17, p4,        0,
    dj4, r18, srsSign1,    0, dc4, r19, s2,          0, m5,  r20, upsSign1,  0,
    dn5, r21, p5,          0, dj5, r22, unpackSign1, 0, dc5, r23, sp,        0,
    m6,  r24, vaddSign1,   0, dn6, r25, p6,          0, dj6, r26, 0,         0,
    dc6, r27, s3,          0, m7,  r28, 0,           0, dn7, r29, p7,        0,
    dj7, r30, 0,           0, dc7, r31, 0,           0};
TABLEBASEDDECODER(mMvSclDst)
static const unsigned mXEGsa_w64DecoderTable[] = {xeg0, xeg1, xeg2, xeg3};
TABLEBASEDDECODER(mXEGsa_w64)
static const unsigned mQb_1K_E2DecoderTable[] = {zqa_r0, zqa_r1, zqa_r2, zqa_r3,
                                                 zqa_r4, zqa_r5, 0,      0};
TABLEBASEDDECODER(mQb_1K_E2)
static const unsigned mMXF_XsmDecoderTable[] = {mxf_x0, mxf_x1, mxf_x2, mxf_x3};
TABLEBASEDDECODER(mMXF_Xsm)
static const unsigned mMXI_XsmDecoderTable[] = {mxi_x0, mxi_x1, mxi_x2, mxi_x3};
TABLEBASEDDECODER(mMXI_Xsm)
static const unsigned mMv_X_srcDecoderTable[] = {
    0, 0, 0, x0,  0, 0, 0, x0,  0, 0, 0, x0,  0, 0, 0, x0,  0, 0, 0, x0,
    0, 0, 0, x0,  0, 0, 0, x0,  0, 0, 0, x0,  0, 0, 0, x1,  0, 0, 0, x1,
    0, 0, 0, x1,  0, 0, 0, x1,  0, 0, 0, x1,  0, 0, 0, x1,  0, 0, 0, x1,
    0, 0, 0, x1,  0, 0, 0, x2,  0, 0, 0, x2,  0, 0, 0, x2,  0, 0, 0, x2,
    0, 0, 0, x2,  0, 0, 0, x2,  0, 0, 0, x2,  0, 0, 0, x2,  0, 0, 0, x3,
    0, 0, 0, x3,  0, 0, 0, x3,  0, 0, 0, x3,  0, 0, 0, x3,  0, 0, 0, x3,
    0, 0, 0, x3,  0, 0, 0, x3,  0, 0, 0, x4,  0, 0, 0, x4,  0, 0, 0, x4,
    0, 0, 0, x4,  0, 0, 0, x4,  0, 0, 0, x4,  0, 0, 0, x4,  0, 0, 0, x4,
    0, 0, 0, x5,  0, 0, 0, x5,  0, 0, 0, x5,  0, 0, 0, x5,  0, 0, 0, x5,
    0, 0, 0, x5,  0, 0, 0, x5,  0, 0, 0, x5,  0, 0, 0, x6,  0, 0, 0, x6,
    0, 0, 0, x6,  0, 0, 0, x6,  0, 0, 0, x6,  0, 0, 0, x6,  0, 0, 0, x6,
    0, 0, 0, x6,  0, 0, 0, x7,  0, 0, 0, x7,  0, 0, 0, x7,  0, 0, 0, x7,
    0, 0, 0, x7,  0, 0, 0, x7,  0, 0, 0, x7,  0, 0, 0, x7,  0, 0, 0, x8,
    0, 0, 0, x8,  0, 0, 0, x8,  0, 0, 0, x8,  0, 0, 0, x8,  0, 0, 0, x8,
    0, 0, 0, x8,  0, 0, 0, x8,  0, 0, 0, x9,  0, 0, 0, x9,  0, 0, 0, x9,
    0, 0, 0, x9,  0, 0, 0, x9,  0, 0, 0, x9,  0, 0, 0, x9,  0, 0, 0, x9,
    0, 0, 0, x10, 0, 0, 0, x10, 0, 0, 0, x10, 0, 0, 0, x10, 0, 0, 0, x10,
    0, 0, 0, x10, 0, 0, 0, x10, 0, 0, 0, x10, 0, 0, 0, x11, 0, 0, 0, x11,
    0, 0, 0, x11, 0, 0, 0, x11, 0, 0, 0, x11, 0, 0, 0, x11, 0, 0, 0, x11,
    0, 0, 0, x11, 0, 0, 0, x12, 0, 0, 0, x12, 0, 0, 0, x12, 0, 0, 0, x12,
    0, 0, 0, x12, 0, 0, 0, x12, 0, 0, 0, x12, 0, 0, 0, x12, 0, 0, 0, x13,
    0, 0, 0, x13, 0, 0, 0, x13, 0, 0, 0, x13, 0, 0, 0, x13, 0, 0, 0, x13,
    0, 0, 0, x13, 0, 0, 0, x13, 0, 0, 0, x14, 0, 0, 0, x14, 0, 0, 0, x14,
    0, 0, 0, x14, 0, 0, 0, x14, 0, 0, 0, x14, 0, 0, 0, x14, 0, 0, 0, x14,
    0, 0, 0, x15, 0, 0, 0, x15, 0, 0, 0, x15, 0, 0, 0, x15, 0, 0, 0, x15,
    0, 0, 0, x15, 0, 0, 0, x15, 0, 0, 0, x15};
TABLEBASEDDECODER(mMv_X_src)
static const unsigned mRS8mDecoderTable[] = {r0, r1, r2, r3, r4, r5, r6, r7};
TABLEBASEDDECODER(mRS8m)
static const unsigned mRsDecoderTable[] = {
    r0,  r1,  r2,  r3,  r4,  r5,  r6,  r7,  r8,  r9,  r10,
    r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21,
    r22, r23, r24, r25, r26, r27, r28, r29, r30, r31};
TABLEBASEDDECODER(mRs)
static const unsigned mWbDecoderTable[] = {
    wl0,  wh0,  wl1,  wh1,  wl2,  wh2,  wl3,  wh3,  wl4,  wh4,  wl5,
    wh5,  wl6,  wh6,  wl7,  wh7,  wl8,  wh8,  wl9,  wh9,  wl10, wh10,
    wl11, wh11, wl12, wh12, wl13, wh13, wl14, wh14, wl15, wh15};
TABLEBASEDDECODER(mWb)
static const unsigned mXsDecoderTable[] = {
    x0, x1, x2, x3, x4, x5, x6, x7, x8, x9, x10, x11, x12, x13, x14, x15};
TABLEBASEDDECODER(mXs)
static const unsigned mMXI_WsmDecoderTable[] = {
    mxi_wl0, mxi_wh0, mxi_wl1, mxi_wh1, mxi_wl2, mxi_wh2, mxi_wl3, mxi_wh3};
TABLEBASEDDECODER(mMXI_Wsm)
static const unsigned mMv_fifo_dstDecoderTable[] = {
    0, 0, 0, lfh0, 0, 0, 0, 0,    0, 0, 0, lfh0, 0, 0, 0, 0,    0, 0, 0, lfh0,
    0, 0, 0, 0,    0, 0, 0, lfh0, 0, 0, 0, 0,    0, 0, 0, lfl0, 0, 0, 0, 0,
    0, 0, 0, lfl0, 0, 0, 0, 0,    0, 0, 0, lfl0, 0, 0, 0, 0,    0, 0, 0, lfl0,
    0, 0, 0, 0,    0, 0, 0, lfe,  0, 0, 0, 0,    0, 0, 0, lfe,  0, 0, 0, 0,
    0, 0, 0, lfe,  0, 0, 0, 0,    0, 0, 0, lfe,  0, 0, 0, 0,    0, 0, 0, sfl,
    0, 0, 0, 0,    0, 0, 0, sfl,  0, 0, 0, 0,    0, 0, 0, sfl,  0, 0, 0, 0,
    0, 0, 0, sfl,  0, 0, 0, 0,    0, 0, 0, lfh1, 0, 0, 0, 0,    0, 0, 0, lfh1,
    0, 0, 0, 0,    0, 0, 0, lfh1, 0, 0, 0, 0,    0, 0, 0, lfh1, 0, 0, 0, 0,
    0, 0, 0, lfl1, 0, 0, 0, 0,    0, 0, 0, lfl1, 0, 0, 0, 0,    0, 0, 0, lfl1,
    0, 0, 0, 0,    0, 0, 0, lfl1, 0, 0, 0, 0,    0, 0, 0, sfh,  0, 0, 0, 0,
    0, 0, 0, sfh,  0, 0, 0, 0,    0, 0, 0, sfh,  0, 0, 0, 0,    0, 0, 0, sfh,
    0, 0, 0, 0,    0, 0, 0, 0,    0, 0, 0, 0,    0, 0, 0, 0,    0, 0, 0, 0,
    0, 0, 0, 0,    0, 0, 0, 0,    0, 0, 0, 0,    0, 0, 0, 0};
TABLEBASEDDECODER(mMv_fifo_dst)
static const unsigned mRc8DecoderTable[] = {r8,  r9,  r10, r11,
                                            r12, r13, r14, r15};
TABLEBASEDDECODER(mRc8)
static const unsigned mRF2aDecoderTable[] = {r24, r25};
static const unsigned mMvSclSrcDecoderTable[] = {
    m0,  r0,  packSign0,   ls, dn0, r1,  p0,      0,
    dj0, r2,  srsSign0,    0,  dc0, r3,  s0,      0,
    m1,  r4,  upsSign0,    0,  dn1, r5,  p1,      0,
    dj1, r6,  unpackSign0, 0,  dc1, r7,  CORE_ID, 0,
    m2,  r8,  vaddSign0,   sp, dn2, r9,  p2,      0,
    dj2, r10, 0,           0,  dc2, r11, s1,      0,
    m3,  r12, 0,           0,  dn3, r13, p3,      0,
    dj3, r14, 0,           0,  dc3, r15, lc,      0,
    m4,  r16, packSign1,   0,  dn4, r17, p4,      0,
    dj4, r18, srsSign1,    0,  dc4, r19, s2,      0,
    m5,  r20, upsSign1,    0,  dn5, r21, p5,      0,
    dj5, r22, unpackSign1, 0,  dc5, r23, le,      0,
    m6,  r24, vaddSign1,   0,  dn6, r25, p6,      0,
    dj6, r26, 0,           0,  dc6, r27, s3,      0,
    m7,  r28, 0,           0,  dn7, r29, p7,      0,
    dj7, r30, 0,           0,  dc7, r31, lr,      0};
TABLEBASEDDECODER(mMvSclSrc)
static const unsigned mMXF_XsvDecoderTable[] = {mxf_x0, mxf_x1, mxf_x2, mxf_x3};
TABLEBASEDDECODER(mMXF_Xsv)
static const unsigned mSclStDecoderTable[] = {
    m0, r0,  p0, 0, dn0, r1,  lr, 0, dj0, r2,  p0, 0, dc0, r3,  lr, 0,
    m1, r4,  p1, 0, dn1, r5,  lr, 0, dj1, r6,  p1, 0, dc1, r7,  lr, 0,
    m2, r8,  p2, 0, dn2, r9,  lr, 0, dj2, r10, p2, 0, dc2, r11, lr, 0,
    m3, r12, p3, 0, dn3, r13, lr, 0, dj3, r14, p3, 0, dc3, r15, lr, 0,
    m4, r16, p4, 0, dn4, r17, lr, 0, dj4, r18, p4, 0, dc4, r19, lr, 0,
    m5, r20, p5, 0, dn5, r21, lr, 0, dj5, r22, p5, 0, dc5, r23, lr, 0,
    m6, r24, p6, 0, dn6, r25, lr, 0, dj6, r26, p6, 0, dc6, r27, lr, 0,
    m7, r28, p7, 0, dn7, r29, lr, 0, dj7, r30, p7, 0, dc7, r31, lr, 0};
TABLEBASEDDECODER(mSclSt)
static const unsigned mMXI_WssDecoderTable[] = {
    mxi_wl0, mxi_wh0, mxi_wl1, mxi_wh1, mxi_wl2, mxi_wh2, mxi_wl3, mxi_wh3};
TABLEBASEDDECODER(mMXI_Wss)
static const unsigned mRyDecoderTable[] = {
    r0,  r1,  r2,  r3,  r4,  r5,  r6,  r7,  r8,  r9,  r10,
    r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21,
    r22, r23, r24, r25, r26, r27, r28, r29, r30, r31};
TABLEBASEDDECODER(mRy)
static const unsigned mRzDecoderTable[] = {
    r0,  r1,  r2,  r3,  r4,  r5,  r6,  r7,  r8,  r9,  r10,
    r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21,
    r22, r23, r24, r25, r26, r27, r28, r29, r30, r31};
TABLEBASEDDECODER(mRz)
static const unsigned mWaDecoderTable[] = {
    wl0,  wh0,  wl1,  wh1,  wl2,  wh2,  wl3,  wh3,  wl4,  wh4,  wl5,
    wh5,  wl6,  wh6,  wl7,  wh7,  wl8,  wh8,  wl9,  wh9,  wl10, wh10,
    wl11, wh11, wl12, wh12, wl13, wh13, wl14, wh14, wl15, wh15};
TABLEBASEDDECODER(mWa)
static const unsigned mXmDecoderTable[] = {
    x0, x1, x2, x3, x4, x5, x6, x7, x8, x9, x10, x11, x12, x13, x14, x15};
TABLEBASEDDECODER(mXm)
static const unsigned mMXF_WsmDecoderTable[] = {
    mxf_wl0, mxf_wh0, mxf_wl1, mxf_wh1, mxf_wl2, mxf_wh2, mxf_wl3, mxf_wh3};
TABLEBASEDDECODER(mMXF_Wsm)
static const unsigned mRaDecoderTable[] = {
    r0,  r1,  r2,  r3,  r4,  r5,  r6,  r7,  r8,  r9,  r10,
    r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21,
    r22, r23, r24, r25, r26, r27, r28, r29, r30, r31};
TABLEBASEDDECODER(mRa)
static const unsigned mR_relDecoderTable[] = {r22, r23};
TABLEBASEDDECODER(mR_rel)
static const unsigned mRxDecoderTable[] = {
    r0,  r1,  r2,  r3,  r4,  r5,  r6,  r7,  r8,  r9,  r10,
    r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21,
    r22, r23, r24, r25, r26, r27, r28, r29, r30, r31};
TABLEBASEDDECODER(mRx)
static const unsigned mLdaSclDecoderTable[] = {
    m0, r0,  p0, 0, dn0, r1,  xe0, 0, dj0, r2,  p0, 0, dc0, r3,  xe0, 0,
    m1, r4,  p1, 0, dn1, r5,  ye0, 0, dj1, r6,  p1, 0, dc1, r7,  ye0, 0,
    m2, r8,  p2, 0, dn2, r9,  xe1, 0, dj2, r10, p2, 0, dc2, r11, xe1, 0,
    m3, r12, p3, 0, dn3, r13, lr,  0, dj3, r14, p3, 0, dc3, r15, lr,  0,
    m4, r16, p4, 0, dn4, r17, xe2, 0, dj4, r18, p4, 0, dc4, r19, xe2, 0,
    m5, r20, p5, 0, dn5, r21, ye1, 0, dj5, r22, p5, 0, dc5, r23, ye1, 0,
    m6, r24, p6, 0, dn6, r25, xe3, 0, dj6, r26, p6, 0, dc6, r27, xe3, 0,
    m7, r28, p7, 0, dn7, r29, lr,  0, dj7, r30, p7, 0, dc7, r31, lr,  0};
TABLEBASEDDECODER(mLdaScl)
static const unsigned mMv_Y_fifo_srcDecoderTable[] = {
    0, 0, 0, lfh0, 0, 0, 0, llvm::AIE4::y0,
    0, 0, 0, lfh0, 0, 0, 0, llvm::AIE4::y0,
    0, 0, 0, lfh0, 0, 0, 0, llvm::AIE4::y0,
    0, 0, 0, lfh0, 0, 0, 0, llvm::AIE4::y0,
    0, 0, 0, lfl0, 0, 0, 0, llvm::AIE4::y1,
    0, 0, 0, lfl0, 0, 0, 0, llvm::AIE4::y1,
    0, 0, 0, lfl0, 0, 0, 0, llvm::AIE4::y1,
    0, 0, 0, lfl0, 0, 0, 0, llvm::AIE4::y1,
    0, 0, 0, lfe,  0, 0, 0, llvm::AIE4::y2,
    0, 0, 0, lfe,  0, 0, 0, llvm::AIE4::y2,
    0, 0, 0, lfe,  0, 0, 0, llvm::AIE4::y2,
    0, 0, 0, lfe,  0, 0, 0, llvm::AIE4::y2,
    0, 0, 0, sfl,  0, 0, 0, llvm::AIE4::y3,
    0, 0, 0, sfl,  0, 0, 0, llvm::AIE4::y3,
    0, 0, 0, sfl,  0, 0, 0, llvm::AIE4::y3,
    0, 0, 0, sfl,  0, 0, 0, llvm::AIE4::y3,
    0, 0, 0, lfh1, 0, 0, 0, llvm::AIE4::y4,
    0, 0, 0, lfh1, 0, 0, 0, llvm::AIE4::y4,
    0, 0, 0, lfh1, 0, 0, 0, llvm::AIE4::y4,
    0, 0, 0, lfh1, 0, 0, 0, llvm::AIE4::y4,
    0, 0, 0, lfl1, 0, 0, 0, llvm::AIE4::y5,
    0, 0, 0, lfl1, 0, 0, 0, llvm::AIE4::y5,
    0, 0, 0, lfl1, 0, 0, 0, llvm::AIE4::y5,
    0, 0, 0, lfl1, 0, 0, 0, llvm::AIE4::y5,
    0, 0, 0, sfh,  0, 0, 0, llvm::AIE4::y6,
    0, 0, 0, sfh,  0, 0, 0, llvm::AIE4::y6,
    0, 0, 0, sfh,  0, 0, 0, llvm::AIE4::y6,
    0, 0, 0, sfh,  0, 0, 0, llvm::AIE4::y6,
    0, 0, 0, 0,    0, 0, 0, llvm::AIE4::y7,
    0, 0, 0, 0,    0, 0, 0, llvm::AIE4::y7,
    0, 0, 0, 0,    0, 0, 0, llvm::AIE4::y7,
    0, 0, 0, 0,    0, 0, 0, llvm::AIE4::y7};
TABLEBASEDDECODER(mMv_Y_fifo_src)
static const unsigned mWsDecoderTable[] = {
    wl0,  wh0,  wl1,  wh1,  wl2,  wh2,  wl3,  wh3,  wl4,  wh4,  wl5,
    wh5,  wl6,  wh6,  wl7,  wh7,  wl8,  wh8,  wl9,  wh9,  wl10, wh10,
    wl11, wh11, wl12, wh12, wl13, wh13, wl14, wh14, wl15, wh15};
TABLEBASEDDECODER(mWs)
static const unsigned mMXI_WsaDecoderTable[] = {
    mxi_wl0, mxi_wh0, mxi_wl1, mxi_wh1, mxi_wl2, mxi_wh2, mxi_wl3, mxi_wh3};
TABLEBASEDDECODER(mMXI_Wsa)
static const unsigned mAguDstDecoderTable[] = {
    dc0, dj0, dn0, m0, p0, 0, 0, 0, dc1, dj1, dn1, m1, p1, 0, 0, 0,
    dc2, dj2, dn2, m2, p2, 0, 0, 0, dc3, dj3, dn3, m3, p3, 0, 0, 0,
    dc4, dj4, dn4, m4, p4, 0, 0, 0, dc5, dj5, dn5, m5, p5, 0, 0, 0,
    dc6, dj6, dn6, m6, p6, 0, 0, 0, dc7, dj7, dn7, m7, p7, 0, 0, 0};
TABLEBASEDDECODER(mAguDst)
static const unsigned mRS8aDecoderTable[] = {r0, r1, r2, r3, r4, r5, r6, r7};
TABLEBASEDDECODER(mRS8a)
static const unsigned mRS8xDecoderTable[] = {r0, r1, r2, r3, r4, r5, r6, r7};
TABLEBASEDDECODER(mRS8x)
static const unsigned mSRFifo_wd_bDecoderTable[] = {srFifoa_wd, srFifob_wd};
static const unsigned mShflXDstDecoderTable[] = {
    x0, x1, x2, x3, x4, x5, x6, x7, x8, x9, x10, x11, x12, x13, x14, x15};
TABLEBASEDDECODER(mShflXDst)
static const unsigned mR_acqDecoderTable[] = {r20, r21};
TABLEBASEDDECODER(mR_acq)
static const unsigned mMvSclDstCgDecoderTable[] = {
    m0,  r0,  packSign0,   0, dn0, r1,  p0,          0, dj0, r2,  srsSign0,  0,
    dc0, r3,  s0,          0, m1,  r4,  upsSign0,    0, dn1, r5,  p1,        0,
    dj1, r6,  unpackSign0, 0, dc1, r7,  lc,          0, m2,  r8,  vaddSign0, 0,
    dn2, r9,  p2,          0, dj2, r10, 0,           0, dc2, r11, s1,        0,
    m3,  r12, 0,           0, dn3, r13, p3,          0, dj3, r14, 0,         0,
    dc3, r15, lr,          0, m4,  r16, packSign1,   0, dn4, r17, p4,        0,
    dj4, r18, srsSign1,    0, dc4, r19, s2,          0, m5,  r20, upsSign1,  0,
    dn5, r21, p5,          0, dj5, r22, unpackSign1, 0, dc5, r23, sp,        0,
    m6,  r24, vaddSign1,   0, dn6, r25, p6,          0, dj6, r26, 0,         0,
    dc6, r27, s3,          0, m7,  r28, 0,           0, dn7, r29, p7,        0,
    dj7, r30, 0,           0, dc7, r31, 0,           0};
TABLEBASEDDECODER(mMvSclDstCg)
static const unsigned mXnDecoderTable[] = {
    x0, x1, x2, x3, x4, x5, x6, x7, x8, x9, x10, x11, x12, x13, x14, x15};
TABLEBASEDDECODER(mXn)
static const unsigned mXvDecoderTable[] = {
    x0, x1, x2, x3, x4, x5, x6, x7, x8, x9, x10, x11, x12, x13, x14, x15};
TABLEBASEDDECODER(mXv)
static const unsigned mMXF_WssDecoderTable[] = {
    mxf_wl0, mxf_wh0, mxf_wl1, mxf_wh1, mxf_wl2, mxf_wh2, mxf_wl3, mxf_wh3};
TABLEBASEDDECODER(mMXF_Wss)
static const unsigned mAluCgDecoderTable[] = {
    r0,  lc, r1,  0, r2,  lc, r3,  0, r4,  lc, r5,  0, r6,  lc, r7,  0,
    r8,  lc, r9,  0, r10, lc, r11, 0, r12, lc, r13, 0, r14, lc, r15, 0,
    r16, lc, r17, 0, r18, lc, r19, 0, r20, lc, r21, 0, r22, lc, r23, 0,
    r24, lc, r25, 0, r26, lc, r27, 0, r28, lc, r29, 0, r30, lc, r31, 0};
TABLEBASEDDECODER(mAluCg)
static const unsigned mMXI_XssDecoderTable[] = {mxi_x0, mxi_x1, mxi_x2, mxi_x3};
TABLEBASEDDECODER(mMXI_Xss)
static const unsigned mWs_128bDecoderTable[] = {
    wl0,  wh0,  wl1,  wh1,  wl2,  wh2,  wl3,  wh3,  wl4,  wh4,  wl5,
    wh5,  wl6,  wh6,  wl7,  wh7,  wl8,  wh8,  wl9,  wh9,  wl10, wh10,
    wl11, wh11, wl12, wh12, wl13, wh13, wl14, wh14, wl15, wh15};
TABLEBASEDDECODER(mWs_128b)
static const unsigned mRS16mDecoderTable[] = {r16, r17, r18, r19, r20, r21,
                                              r22, r23, r24, r25, r26, r27,
                                              r28, r29, r30, r31};
TABLEBASEDDECODER(mRS16m)
static const unsigned mMv_X_dstDecoderTable[] = {
    0, 0, 0, x0,  0, 0, 0, x0,  0, 0, 0, x0,  0, 0, 0, x0,  0, 0, 0, x0,
    0, 0, 0, x0,  0, 0, 0, x0,  0, 0, 0, x0,  0, 0, 0, x1,  0, 0, 0, x1,
    0, 0, 0, x1,  0, 0, 0, x1,  0, 0, 0, x1,  0, 0, 0, x1,  0, 0, 0, x1,
    0, 0, 0, x1,  0, 0, 0, x2,  0, 0, 0, x2,  0, 0, 0, x2,  0, 0, 0, x2,
    0, 0, 0, x2,  0, 0, 0, x2,  0, 0, 0, x2,  0, 0, 0, x2,  0, 0, 0, x3,
    0, 0, 0, x3,  0, 0, 0, x3,  0, 0, 0, x3,  0, 0, 0, x3,  0, 0, 0, x3,
    0, 0, 0, x3,  0, 0, 0, x3,  0, 0, 0, x4,  0, 0, 0, x4,  0, 0, 0, x4,
    0, 0, 0, x4,  0, 0, 0, x4,  0, 0, 0, x4,  0, 0, 0, x4,  0, 0, 0, x4,
    0, 0, 0, x5,  0, 0, 0, x5,  0, 0, 0, x5,  0, 0, 0, x5,  0, 0, 0, x5,
    0, 0, 0, x5,  0, 0, 0, x5,  0, 0, 0, x5,  0, 0, 0, x6,  0, 0, 0, x6,
    0, 0, 0, x6,  0, 0, 0, x6,  0, 0, 0, x6,  0, 0, 0, x6,  0, 0, 0, x6,
    0, 0, 0, x6,  0, 0, 0, x7,  0, 0, 0, x7,  0, 0, 0, x7,  0, 0, 0, x7,
    0, 0, 0, x7,  0, 0, 0, x7,  0, 0, 0, x7,  0, 0, 0, x7,  0, 0, 0, x8,
    0, 0, 0, x8,  0, 0, 0, x8,  0, 0, 0, x8,  0, 0, 0, x8,  0, 0, 0, x8,
    0, 0, 0, x8,  0, 0, 0, x8,  0, 0, 0, x9,  0, 0, 0, x9,  0, 0, 0, x9,
    0, 0, 0, x9,  0, 0, 0, x9,  0, 0, 0, x9,  0, 0, 0, x9,  0, 0, 0, x9,
    0, 0, 0, x10, 0, 0, 0, x10, 0, 0, 0, x10, 0, 0, 0, x10, 0, 0, 0, x10,
    0, 0, 0, x10, 0, 0, 0, x10, 0, 0, 0, x10, 0, 0, 0, x11, 0, 0, 0, x11,
    0, 0, 0, x11, 0, 0, 0, x11, 0, 0, 0, x11, 0, 0, 0, x11, 0, 0, 0, x11,
    0, 0, 0, x11, 0, 0, 0, x12, 0, 0, 0, x12, 0, 0, 0, x12, 0, 0, 0, x12,
    0, 0, 0, x12, 0, 0, 0, x12, 0, 0, 0, x12, 0, 0, 0, x12, 0, 0, 0, x13,
    0, 0, 0, x13, 0, 0, 0, x13, 0, 0, 0, x13, 0, 0, 0, x13, 0, 0, 0, x13,
    0, 0, 0, x13, 0, 0, 0, x13, 0, 0, 0, x14, 0, 0, 0, x14, 0, 0, 0, x14,
    0, 0, 0, x14, 0, 0, 0, x14, 0, 0, 0, x14, 0, 0, 0, x14, 0, 0, 0, x14,
    0, 0, 0, x15, 0, 0, 0, x15, 0, 0, 0, x15, 0, 0, 0, x15, 0, 0, 0, x15,
    0, 0, 0, x15, 0, 0, 0, x15, 0, 0, 0, x15};
TABLEBASEDDECODER(mMv_X_dst)
static const unsigned mXaDecoderTable[] = {
    x0, x1, x2, x3, x4, x5, x6, x7, x8, x9, x10, x11, x12, x13, x14, x15};
TABLEBASEDDECODER(mXa)
static const unsigned mRS8yDecoderTable[] = {r0, r1, r2, r3, r4, r5, r6, r7};
TABLEBASEDDECODER(mRS8y)
static const unsigned mRF2bDecoderTable[] = {r24, r25};
static const unsigned mWmDecoderTable[] = {
    wl0,  wh0,  wl1,  wh1,  wl2,  wh2,  wl3,  wh3,  wl4,  wh4,  wl5,
    wh5,  wl6,  wh6,  wl7,  wh7,  wl8,  wh8,  wl9,  wh9,  wl10, wh10,
    wl11, wh11, wl12, wh12, wl13, wh13, wl14, wh14, wl15, wh15};
TABLEBASEDDECODER(mWm)
static const unsigned mQb_1K_MRDecoderTable[] = {zqa_r0, zqa_r1, zqa_r2, zqa_r3,
                                                 zqa_r4, zqa_r5, 0,      0};
TABLEBASEDDECODER(mQb_1K_MR)
static const unsigned mXs_splitDecoderTable[] = {
    x0, x1, x2, x3, x4, x5, x6, x7, x8, x9, x10, x11, x12, x13, x14, x15};
TABLEBASEDDECODER(mXs_split)
static const unsigned mMXF_XsnDecoderTable[] = {mxf_x0, mxf_x1, mxf_x2, mxf_x3};
TABLEBASEDDECODER(mMXF_Xsn)
static const unsigned mSCmDecoderTable[] = {crF2BConvEBS,
                                            srCarry,
                                            crF2BConvSat,
                                            srF2BFlags,
                                            crF2BMask,
                                            srF2FFlags,
                                            crF2FMask,
                                            srF2IFlags,
                                            crF2IMask,
                                            srFPCnvFl2Fx,
                                            crFPCnvFl2FxMask,
                                            srFPCnvFx2Fl,
                                            crFPCnvFx2FlMask,
                                            srFPMFlags,
                                            crFPConvSat,
                                            srFPNlf,
                                            crFPMMask,
                                            srFPVFlags,
                                            crFPNlfMask,
                                            srFifo_of,
                                            crFPOrder,
                                            srFifo_uf,
                                            crFPVMask,
                                            srFifoa_wd,
                                            crIntMMode,
                                            srFifob_wd,
                                            crMCDEn,
                                            srMX6bError,
                                            crPackSize,
                                            srSRS_of,
                                            crRnd,
                                            srSparse_of,
                                            crSCDEn,
                                            srUPS_of,
                                            crSRSMode,
                                            srSS0_cf,
                                            crSat,
                                            srSS0_tkeep,
                                            crUPSMode,
                                            srSS0_tlast,
                                            crUnpackSize,
                                            srSS1_cf,
                                            crVecRnd,
                                            srSS1_tkeep,
                                            crVecSat,
                                            srSS1_tlast,
                                            0,
                                            0,
                                            0,
                                            0,
                                            0,
                                            0,
                                            0,
                                            0,
                                            0,
                                            0,
                                            0,
                                            0,
                                            0,
                                            0,
                                            0,
                                            0,
                                            0,
                                            0};
TABLEBASEDDECODER(mSCm)
static const unsigned mMXF_XssDecoderTable[] = {mxf_x0, mxf_x1, mxf_x2, mxf_x3};
TABLEBASEDDECODER(mMXF_Xss)
static const unsigned mSRFifo_wd_aDecoderTable[] = {srFifoa_wd, srFifob_wd};
static const unsigned mLdaCgDecoderTable[] = {
    r0,  0, m0, 0, r1,  0,  dn0, 0, r2,  0, dj0, 0, r3,  p0, dc0, 0,
    r4,  0, m1, 0, r5,  lc, dn1, 0, r6,  0, dj1, 0, r7,  p1, dc1, 0,
    r8,  0, m2, 0, r9,  0,  dn2, 0, r10, 0, dj2, 0, r11, p2, dc2, 0,
    r12, 0, m3, 0, r13, lc, dn3, 0, r14, 0, dj3, 0, r15, p3, dc3, 0,
    r16, 0, m4, 0, r17, 0,  dn4, 0, r18, 0, dj4, 0, r19, p4, dc4, 0,
    r20, 0, m5, 0, r21, lc, dn5, 0, r22, 0, dj5, 0, r23, p5, dc5, 0,
    r24, 0, m6, 0, r25, 0,  dn6, 0, r26, 0, dj6, 0, r27, p6, dc6, 0,
    r28, 0, m7, 0, r29, lc, dn7, 0, r30, 0, dj7, 0, r31, p7, dc7, 0};
TABLEBASEDDECODER(mLdaCg)
static const unsigned mMXI_XsnDecoderTable[] = {mxi_x0, mxi_x1, mxi_x2, mxi_x3};
TABLEBASEDDECODER(mMXI_Xsn)
static const unsigned mXbDecoderTable[] = {
    x0, x1, x2, x3, x4, x5, x6, x7, x8, x9, x10, x11, x12, x13, x14, x15};
TABLEBASEDDECODER(mXb)
static const unsigned mSS_statusDecoderTable[] = {srSS_cf, srSS_tkeep,
                                                  srSS_tlast, 0};
TABLEBASEDDECODER(mSS_status)
static const unsigned mRmDecoderTable[] = {
    r0,  r1,  r2,  r3,  r4,  r5,  r6,  r7,  r8,  r9,  r10,
    r11, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21,
    r22, r23, r24, r25, r26, r27, r28, r29, r30, r31};
TABLEBASEDDECODER(mRm)

// Decoder Tables for Singleton Register Classes.
FIXEDREGDECODER(mL8m)
FIXEDREGDECODER(mS3)
FIXEDREGDECODER(mR30_shiftx)
FIXEDREGDECODER(mL0_exp)
FIXEDREGDECODER(mR0_exp)
FIXEDREGDECODER(mPfs)
FIXEDREGDECODER(mR2_exp)
FIXEDREGDECODER(mR31_divs)
FIXEDREGDECODER(mR27_select)
FIXEDREGDECODER(mLCx)
FIXEDREGDECODER(mR16m)
FIXEDREGDECODER(mS2)
FIXEDREGDECODER(mStFifo)
FIXEDREGDECODER(mR26_fifo_st)
FIXEDREGDECODER(mR28_tlast)
FIXEDREGDECODER(mL1_exp)
FIXEDREGDECODER(mX0)
FIXEDREGDECODER(mR29_insert)
