//===-AIE4GenDecoderMethods.h -----------------------------*- tablegen -*-===//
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
                              const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeLDA_2D_dms_lda_scalar(MCInst &MI, InsnType &Insn,
                                                uint64_t Address,
                                                const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeLDA_2D(MCInst &MI, InsnType &Insn, uint64_t Address,
                                 const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeLDA_3D_dml_lda_scalar_L(MCInst &MI, InsnType &Insn, uint64_t Address,
                              const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeLDA_3D_dms_lda_scalar(MCInst &MI, InsnType &Insn,
                                                uint64_t Address,
                                                const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeLDA_3D(MCInst &MI, InsnType &Insn, uint64_t Address,
                                 const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeLDA_TM_2D(MCInst &MI, InsnType &Insn,
                                    uint64_t Address,
                                    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeLDA_TM_3D(MCInst &MI, InsnType &Insn,
                                    uint64_t Address,
                                    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodePADDA_2D(MCInst &MI, InsnType &Insn, uint64_t Address,
                                   const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodePADDA_3D(MCInst &MI, InsnType &Insn, uint64_t Address,
                                   const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodePADDB_2D(MCInst &MI, InsnType &Insn, uint64_t Address,
                                   const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodePADDB_3D(MCInst &MI, InsnType &Insn, uint64_t Address,
                                   const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodePADDS_2D(MCInst &MI, InsnType &Insn, uint64_t Address,
                                   const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodePADDS_3D(MCInst &MI, InsnType &Insn, uint64_t Address,
                                   const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeST_2D_dml_sts_scalar(MCInst &MI, InsnType &Insn,
                                               uint64_t Address,
                                               const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeST_2D_dms_sts_scalar(MCInst &MI, InsnType &Insn,
                                               uint64_t Address,
                                               const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeST_2D(MCInst &MI, InsnType &Insn, uint64_t Address,
                                const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeST_3D_dml_sts_scalar(MCInst &MI, InsnType &Insn,
                                               uint64_t Address,
                                               const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeST_3D_dms_sts_scalar(MCInst &MI, InsnType &Insn,
                                               uint64_t Address,
                                               const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeST_3D(MCInst &MI, InsnType &Insn, uint64_t Address,
                                const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeST_TM_2D(MCInst &MI, InsnType &Insn, uint64_t Address,
                                   const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeST_TM_3D(MCInst &MI, InsnType &Insn, uint64_t Address,
                                   const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDA_2D(MCInst &MI, InsnType &Insn, uint64_t Address,
                                  const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDA_2D_CONV(MCInst &MI, InsnType &Insn,
                                       uint64_t Address,
                                       const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDA_2D_CONV_fp32(MCInst &MI, InsnType &Insn,
                                            uint64_t Address,
                                            const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDA_2D_CONV_fp32_2(MCInst &MI, InsnType &Insn,
                                              uint64_t Address,
                                              const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDA_2D_CONV_fp32_1(MCInst &MI, InsnType &Insn,
                                              uint64_t Address,
                                              const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDA_2D_UPS_2x_dmw_lda_ups_w2b_upsS(MCInst &MI, InsnType &Insn,
                                          uint64_t Address,
                                          const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDA_2D_UPS(MCInst &MI, InsnType &Insn,
                                      uint64_t Address,
                                      const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDA_2D_UPS_2x_dmy_lda_ups_y2d_mDM_imm_upsS(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDA_2D_UPS_2x_dmy_lda_ups_y2d_idx_mDM(MCInst &MI, InsnType &Insn,
                                             uint64_t Address,
                                             const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDA_2D_UPS_2x_dmy_lda_ups_y2d_idx_mDM_1(MCInst &MI, InsnType &Insn,
                                               uint64_t Address,
                                               const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDA_2D_UPS_4x_dmx_lda_ups_x2d_mDM_imm_upsS(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDA_2D_UPS_4x_dmx_lda_ups_x2d_idx_mDM(MCInst &MI, InsnType &Insn,
                                             uint64_t Address,
                                             const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDA_2D_UPS_4x_dmx_lda_ups_x2d_idx_mDM_1(MCInst &MI, InsnType &Insn,
                                               uint64_t Address,
                                               const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDA_2D_dml_lda2_scalar_xeg(MCInst &MI, InsnType &Insn, uint64_t Address,
                                  const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDA_2D_dmx_lda_x(MCInst &MI, InsnType &Insn,
                                            uint64_t Address,
                                            const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDA_2D_dmy_lda_cm_mCM_imm(MCInst &MI, InsnType &Insn, uint64_t Address,
                                 const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDA_2D_dmy_lda_cm_idx_mCM(MCInst &MI, InsnType &Insn, uint64_t Address,
                                 const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDA_2D_dmy_lda_cm_idx_mCM_1(MCInst &MI, InsnType &Insn, uint64_t Address,
                                   const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDA_2D_dmy_lda_y(MCInst &MI, InsnType &Insn,
                                            uint64_t Address,
                                            const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDA_3D(MCInst &MI, InsnType &Insn, uint64_t Address,
                                  const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDA_3D_CONV(MCInst &MI, InsnType &Insn,
                                       uint64_t Address,
                                       const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDA_3D_CONV_fp32(MCInst &MI, InsnType &Insn,
                                            uint64_t Address,
                                            const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDA_3D_CONV_fp32_2(MCInst &MI, InsnType &Insn,
                                              uint64_t Address,
                                              const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDA_3D_CONV_fp32_1(MCInst &MI, InsnType &Insn,
                                              uint64_t Address,
                                              const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDA_3D_UPS_2x_dmw_lda_ups_w2b_upsS(MCInst &MI, InsnType &Insn,
                                          uint64_t Address,
                                          const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDA_3D_UPS(MCInst &MI, InsnType &Insn,
                                      uint64_t Address,
                                      const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDA_3D_UPS_2x_dmy_lda_ups_y2d_mDM_imm_upsS(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDA_3D_UPS_2x_dmy_lda_ups_y2d_idx_mDM(MCInst &MI, InsnType &Insn,
                                             uint64_t Address,
                                             const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDA_3D_UPS_2x_dmy_lda_ups_y2d_idx_mDM_1(MCInst &MI, InsnType &Insn,
                                               uint64_t Address,
                                               const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDA_3D_UPS_4x_dmx_lda_ups_x2d_mDM_imm_upsS(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDA_3D_UPS_4x_dmx_lda_ups_x2d_idx_mDM_1(MCInst &MI, InsnType &Insn,
                                               uint64_t Address,
                                               const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDA_3D_UPS_4x_dmx_lda_ups_x2d_idx_mDM(MCInst &MI, InsnType &Insn,
                                             uint64_t Address,
                                             const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDA_3D_dml_lda2_scalar_xeg(MCInst &MI, InsnType &Insn, uint64_t Address,
                                  const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDA_3D_dmx_lda_x(MCInst &MI, InsnType &Insn,
                                            uint64_t Address,
                                            const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDA_3D_dmy_lda_cm_mCM_imm(MCInst &MI, InsnType &Insn, uint64_t Address,
                                 const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDA_3D_dmy_lda_cm_idx_mCM(MCInst &MI, InsnType &Insn, uint64_t Address,
                                 const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDA_3D_dmy_lda_cm_idx_mCM_1(MCInst &MI, InsnType &Insn, uint64_t Address,
                                   const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDA_3D_dmy_lda_y(MCInst &MI, InsnType &Insn,
                                            uint64_t Address,
                                            const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDA_FILLX(MCInst &MI, InsnType &Insn,
                                     uint64_t Address,
                                     const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDA_FILL_normal_fill(MCInst &MI, InsnType &Insn,
                                                uint64_t Address,
                                                const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDA_FILL_normal_fill_ss(MCInst &MI, InsnType &Insn, uint64_t Address,
                               const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDA_POPX_2D(MCInst &MI, InsnType &Insn,
                                       uint64_t Address,
                                       const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDA_POPX_3D(MCInst &MI, InsnType &Insn,
                                       uint64_t Address,
                                       const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDA_POPX_fifo_1d_popx(MCInst &MI, InsnType &Insn,
                                                 uint64_t Address,
                                                 const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDA_POPX_normal_popx(MCInst &MI, InsnType &Insn,
                                                uint64_t Address,
                                                const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDA_POP_2D_1(MCInst &MI, InsnType &Insn,
                                        uint64_t Address,
                                        const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDA_POP_2D(MCInst &MI, InsnType &Insn,
                                      uint64_t Address,
                                      const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDA_POP_2D_dmy_lda_fifo_x(MCInst &MI, InsnType &Insn, uint64_t Address,
                                 const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDA_POP_2D_2(MCInst &MI, InsnType &Insn,
                                        uint64_t Address,
                                        const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDA_POP_3D_2(MCInst &MI, InsnType &Insn,
                                        uint64_t Address,
                                        const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDA_POP_3D(MCInst &MI, InsnType &Insn,
                                      uint64_t Address,
                                      const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDA_POP_3D_dmy_lda_fifo_x(MCInst &MI, InsnType &Insn, uint64_t Address,
                                 const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDA_POP_3D_1(MCInst &MI, InsnType &Insn,
                                        uint64_t Address,
                                        const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDA_POP_dmy_lda_fifo_mxfy_fifo_1d_pop(MCInst &MI, InsnType &Insn,
                                             uint64_t Address,
                                             const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDA_POP_dmy_lda_fifo_mxfy_normal_pop(MCInst &MI, InsnType &Insn,
                                            uint64_t Address,
                                            const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDA_POP_dmy_lda_fifo_mxfy_normal_ss_pop(MCInst &MI, InsnType &Insn,
                                               uint64_t Address,
                                               const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDA_POP_dmy_lda_fifo_mxiy_fifo_1d_pop(MCInst &MI, InsnType &Insn,
                                             uint64_t Address,
                                             const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDA_POP_dmy_lda_fifo_mxiy_normal_pop(MCInst &MI, InsnType &Insn,
                                            uint64_t Address,
                                            const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDA_POP_dmy_lda_fifo_mxiy_normal_ss_pop(MCInst &MI, InsnType &Insn,
                                               uint64_t Address,
                                               const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDA_POP_dmy_lda_fifo_r(MCInst &MI, InsnType &Insn, uint64_t Address,
                              const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDA_POP_dmy_lda_fifo_x_fifo_1d_pop(MCInst &MI, InsnType &Insn,
                                          uint64_t Address,
                                          const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDA_POP_dmy_lda_fifo_x_normal_pop(MCInst &MI, InsnType &Insn,
                                         uint64_t Address,
                                         const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDA_POP_dmy_lda_fifo_x_normal_ss_pop(MCInst &MI, InsnType &Insn,
                                            uint64_t Address,
                                            const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDA_POP_dmy_lda_fifo_y_fifo_1d_pop(MCInst &MI, InsnType &Insn,
                                          uint64_t Address,
                                          const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDA_POP_dmy_lda_fifo_y_normal_pop(MCInst &MI, InsnType &Insn,
                                         uint64_t Address,
                                         const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDA_POP_dmy_lda_fifo_y_normal_ss_pop(MCInst &MI, InsnType &Insn,
                                            uint64_t Address,
                                            const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDA_POP_ebs8_dmy_lda_fifo_mxiby_fifo_1d_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDA_POP_ebs8_dmy_lda_fifo_mxiby_normal_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDA_POP_ebs8_dmy_lda_fifo_mxiby_normal_ss_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDA_POP_fp4_dmy_lda_fifo_mxfp4_fifo_1d_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDA_POP_fp4_dmy_lda_fifo_mxfp4_normal_pop(MCInst &MI, InsnType &Insn,
                                                 uint64_t Address,
                                                 const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDA_POP_fp4_dmy_lda_fifo_mxfp4_normal_ss_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDA_POP_fp6_dmy_lda_fifo_fp6_fifo_1d_pop(MCInst &MI, InsnType &Insn,
                                                uint64_t Address,
                                                const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDA_POP_fp6_dmy_lda_fifo_fp6_normal_pop(MCInst &MI, InsnType &Insn,
                                               uint64_t Address,
                                               const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDA_POP_fp6_dmy_lda_fifo_fp6_normal_ss_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDA_POP_fp6_dmy_lda_fifo_mxfp6_fifo_1d_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDA_POP_fp6_dmy_lda_fifo_mxfp6_normal_pop(MCInst &MI, InsnType &Insn,
                                                 uint64_t Address,
                                                 const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDA_POP_fp6_dmy_lda_fifo_mxfp6_normal_ss_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_2D_3(MCInst &MI, InsnType &Insn,
                                    uint64_t Address,
                                    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_2D_4(MCInst &MI, InsnType &Insn,
                                    uint64_t Address,
                                    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_2D_CONV_fp8_fp4_dmx_ldb_conv_fp4z(MCInst &MI, InsnType &Insn,
                                             uint64_t Address,
                                             const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_2D_5(MCInst &MI, InsnType &Insn,
                                    uint64_t Address,
                                    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_2D(MCInst &MI, InsnType &Insn, uint64_t Address,
                                  const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_2D_UNPACK_2x_dmw_ldb_unpack_unpackS(MCInst &MI, InsnType &Insn,
                                               uint64_t Address,
                                               const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_2D_UNPACK_2x_dmx_ldb_unpack_unpackS(MCInst &MI, InsnType &Insn,
                                               uint64_t Address,
                                               const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_2D_UNPACK_2x_dmx_ldb_unpack_z_unpackS(MCInst &MI, InsnType &Insn,
                                                 uint64_t Address,
                                                 const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_2D_UNPACK_2x_dmx_ldb_unpack_zi_mI_idx_pm_E5_unpackS(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_2D_UNPACK_2x_dmx_ldb_unpack_zi_mI_idx_raw_E5_unpackS(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_2D_UNPACK(MCInst &MI, InsnType &Insn,
                                         uint64_t Address,
                                         const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_2D_dmx_ldb_x(MCInst &MI, InsnType &Insn,
                                            uint64_t Address,
                                            const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_2D_dmy_ldb_q(MCInst &MI, InsnType &Insn,
                                            uint64_t Address,
                                            const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_2D_dmy_ldb_y(MCInst &MI, InsnType &Insn,
                                            uint64_t Address,
                                            const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_2D_2(MCInst &MI, InsnType &Insn,
                                    uint64_t Address,
                                    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_2D_1(MCInst &MI, InsnType &Insn,
                                    uint64_t Address,
                                    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_3D_5(MCInst &MI, InsnType &Insn,
                                    uint64_t Address,
                                    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_3D_2(MCInst &MI, InsnType &Insn,
                                    uint64_t Address,
                                    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_3D_CONV_fp8_fp4_dmx_ldb_conv_fp4z(MCInst &MI, InsnType &Insn,
                                             uint64_t Address,
                                             const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_3D_1(MCInst &MI, InsnType &Insn,
                                    uint64_t Address,
                                    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_3D_4(MCInst &MI, InsnType &Insn,
                                    uint64_t Address,
                                    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_3D_UNPACK_2x_dmw_ldb_unpack_unpackS(MCInst &MI, InsnType &Insn,
                                               uint64_t Address,
                                               const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_3D_UNPACK_2x_dmx_ldb_unpack_unpackS(MCInst &MI, InsnType &Insn,
                                               uint64_t Address,
                                               const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_3D_UNPACK_2x_dmx_ldb_unpack_z_unpackS(MCInst &MI, InsnType &Insn,
                                                 uint64_t Address,
                                                 const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_3D_UNPACK_2x_dmx_ldb_unpack_zi_mI_idx_pm_E5_unpackS(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_3D_UNPACK_2x_dmx_ldb_unpack_zi_mI_idx_raw_E5_unpackS(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_3D_UNPACK(MCInst &MI, InsnType &Insn,
                                         uint64_t Address,
                                         const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_3D_dmx_ldb_x(MCInst &MI, InsnType &Insn,
                                            uint64_t Address,
                                            const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_3D_dmy_ldb_q(MCInst &MI, InsnType &Insn,
                                            uint64_t Address,
                                            const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_3D_dmy_ldb_y(MCInst &MI, InsnType &Insn,
                                            uint64_t Address,
                                            const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_3D(MCInst &MI, InsnType &Insn, uint64_t Address,
                                  const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_3D_3(MCInst &MI, InsnType &Insn,
                                    uint64_t Address,
                                    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_FILLX(MCInst &MI, InsnType &Insn,
                                     uint64_t Address,
                                     const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_FILL_normal_fill(MCInst &MI, InsnType &Insn,
                                                uint64_t Address,
                                                const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_FILL_normal_fill_ss(MCInst &MI, InsnType &Insn, uint64_t Address,
                               const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_POPX_2D(MCInst &MI, InsnType &Insn,
                                       uint64_t Address,
                                       const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_POPX_3D(MCInst &MI, InsnType &Insn,
                                       uint64_t Address,
                                       const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_POPX_fifo_1d_popx(MCInst &MI, InsnType &Insn,
                                                 uint64_t Address,
                                                 const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_POPX_normal_popx(MCInst &MI, InsnType &Insn,
                                                uint64_t Address,
                                                const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_2D_dmy_ldb_fifo2_dmy_ldb_fifo_mxfy_fifo_2d_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_2D_6(MCInst &MI, InsnType &Insn,
                                        uint64_t Address,
                                        const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_2D_4(MCInst &MI, InsnType &Insn,
                                        uint64_t Address,
                                        const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_2D_1(MCInst &MI, InsnType &Insn,
                                        uint64_t Address,
                                        const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_2D_2(MCInst &MI, InsnType &Insn,
                                        uint64_t Address,
                                        const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_2D_5(MCInst &MI, InsnType &Insn,
                                        uint64_t Address,
                                        const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_2D_8(MCInst &MI, InsnType &Insn,
                                        uint64_t Address,
                                        const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_2D(MCInst &MI, InsnType &Insn,
                                      uint64_t Address,
                                      const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_2D_dmy_ldb_fifo_dmy_ldb_fifo_x(MCInst &MI, InsnType &Insn,
                                              uint64_t Address,
                                              const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_2D_3(MCInst &MI, InsnType &Insn,
                                        uint64_t Address,
                                        const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_2D_dmy_ldb_fifo_dmy_ldb_fifo_zf(MCInst &MI, InsnType &Insn,
                                               uint64_t Address,
                                               const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_3D_dmy_ldb_fifo2_dmy_ldb_fifo_mxfy_fifo_3d_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_3D_3(MCInst &MI, InsnType &Insn,
                                        uint64_t Address,
                                        const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_3D_4(MCInst &MI, InsnType &Insn,
                                        uint64_t Address,
                                        const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_3D_1(MCInst &MI, InsnType &Insn,
                                        uint64_t Address,
                                        const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_3D_8(MCInst &MI, InsnType &Insn,
                                        uint64_t Address,
                                        const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_3D(MCInst &MI, InsnType &Insn,
                                      uint64_t Address,
                                      const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_3D_5(MCInst &MI, InsnType &Insn,
                                        uint64_t Address,
                                        const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_3D_6(MCInst &MI, InsnType &Insn,
                                        uint64_t Address,
                                        const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_3D_dmy_ldb_fifo_dmy_ldb_fifo_x(MCInst &MI, InsnType &Insn,
                                              uint64_t Address,
                                              const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_3D_7(MCInst &MI, InsnType &Insn,
                                        uint64_t Address,
                                        const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_3D_dmy_ldb_fifo_dmy_ldb_fifo_zf(MCInst &MI, InsnType &Insn,
                                               uint64_t Address,
                                               const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_UNPACK_4x_dmy_ldb_fifo_unpack_4x_unpackSign0(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_UNPACK_4x_dmy_ldb_fifo_unpack_4x_unpackSign1(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_UNPACK_4x_dmy_ldb_fifo_unpack_4x_z_unpackSign0(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_UNPACK_4x_dmy_ldb_fifo_unpack_4x_z_unpackSign1(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_UNPACK_4x_dmy_ldb_fifo_unpack_4x_zi_mI_idx_pm_E6_unpackSign0(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_UNPACK_4x_dmy_ldb_fifo_unpack_4x_zi_mI_idx_pm_E6_unpackSign1(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_UNPACK_4x_dmy_ldb_fifo_unpack_4x_zi_mI_idx_raw_E6_unpackSign0(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_UNPACK_4x_dmy_ldb_fifo_unpack_4x_zi_mI_idx_raw_E6_unpackSign1(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_UNPACK_8x_dmy_ldb_fifo_unpack_8x_unpackSign0(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_UNPACK_8x_dmy_ldb_fifo_unpack_8x_unpackSign1(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_UNPACK_8x_dmy_ldb_fifo_unpack_8x_z_unpackSign0(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_UNPACK_8x_dmy_ldb_fifo_unpack_8x_z_unpackSign1(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_UNPACK_8x_dmy_ldb_fifo_unpack_8x_zi_mI_idx_pm_E6_unpackSign0(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_UNPACK_8x_dmy_ldb_fifo_unpack_8x_zi_mI_idx_pm_E6_unpackSign1(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_UNPACK_8x_dmy_ldb_fifo_unpack_8x_zi_mI_idx_raw_E6_unpackSign0(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_UNPACK_8x_dmy_ldb_fifo_unpack_8x_zi_mI_idx_raw_E6_unpackSign1(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_dmy_ldb_fifo2_dmy_ldb_fifo_mxfy_fifo_1d_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_dmy_ldb_fifo2_dmy_ldb_fifo_mxfy_normal_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_dmy_ldb_fifo2_dmy_ldb_fifo_mxfy_normal_ss_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_dmy_ldb_fifo2_dmy_ldb_fifo_mxiy_fifo_1d_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_dmy_ldb_fifo2_dmy_ldb_fifo_mxiy_normal_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_dmy_ldb_fifo2_dmy_ldb_fifo_mxiy_normal_ss_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_mxfz_fifo_1d_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_mxfz_idx_fifo_1d_pop_mI_idx_pm_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_mxfz_idx_fifo_1d_pop_mI_idx_raw_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_mxfz_idx_normal_pop_mI_idx_pm_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_mxfz_idx_normal_pop_mI_idx_raw_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_mxfz_idx_normal_ss_pop_mI_idx_pm_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_mxfz_idx_normal_ss_pop_mI_idx_raw_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_mxfz_normal_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_mxfz_normal_ss_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_mxiz_fifo_1d_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_mxiz_idx_fifo_1d_pop_mI_idx_pm_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_mxiz_idx_fifo_1d_pop_mI_idx_raw_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_mxiz_idx_normal_pop_mI_idx_pm_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_mxiz_idx_normal_pop_mI_idx_raw_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_mxiz_idx_normal_ss_pop_mI_idx_pm_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_mxiz_idx_normal_ss_pop_mI_idx_raw_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_mxiz_normal_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_mxiz_normal_ss_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_qzf_fifo_1d_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_qzf_normal_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_qzf_normal_ss_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_qzf_idx_fifo_1d_pop_mI_idx_pm_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_qzf_idx_fifo_1d_pop_mI_idx_raw_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_qzf_idx_normal_pop_mI_idx_pm_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_qzf_idx_normal_pop_mI_idx_raw_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_qzf_idx_normal_ss_pop_mI_idx_pm_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_qzf_idx_normal_ss_pop_mI_idx_raw_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_qzi_fifo_1d_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_qzi_normal_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_qzi_normal_ss_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_qzi_idx_fifo_1d_pop_mI_idx_pm_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_qzi_idx_fifo_1d_pop_mI_idx_raw_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_qzi_idx_normal_pop_mI_idx_pm_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_qzi_idx_normal_pop_mI_idx_raw_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_qzi_idx_normal_ss_pop_mI_idx_pm_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_qzi_idx_normal_ss_pop_mI_idx_raw_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_x_fifo_1d_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_x_normal_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_x_normal_ss_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_y_fifo_1d_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_y_normal_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_y_normal_ss_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_zf_fifo_1d_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_zf_normal_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_zf_normal_ss_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_zf_idx_fifo_1d_pop_mI_idx_pm_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_zf_idx_fifo_1d_pop_mI_idx_raw_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_zf_idx_normal_pop_mI_idx_pm_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_zf_idx_normal_pop_mI_idx_raw_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_zf_idx_normal_ss_pop_mI_idx_pm_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_zf_idx_normal_ss_pop_mI_idx_raw_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_zi_fifo_1d_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_zi_normal_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_zi_normal_ss_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_zi_idx_fifo_1d_pop_mI_idx_pm_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_zi_idx_fifo_1d_pop_mI_idx_raw_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_zi_idx_normal_pop_mI_idx_pm_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_zi_idx_normal_pop_mI_idx_raw_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_zi_idx_normal_ss_pop_mI_idx_pm_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_zi_idx_normal_ss_pop_mI_idx_raw_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_ebs8_dmy_ldb_fifo2_dmy_ldb_fifo_mxiby_fifo_1d_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_ebs8_dmy_ldb_fifo2_dmy_ldb_fifo_mxiby_normal_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_ebs8_dmy_ldb_fifo2_dmy_ldb_fifo_mxiby_normal_ss_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_ebs8_dmy_ldb_fifo_dmy_ldb_fifo_mxibz_fifo_1d_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_ebs8_dmy_ldb_fifo_dmy_ldb_fifo_mxibz_idx_fifo_1d_pop_mI_idx_pm_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_ebs8_dmy_ldb_fifo_dmy_ldb_fifo_mxibz_idx_fifo_1d_pop_mI_idx_raw_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_ebs8_dmy_ldb_fifo_dmy_ldb_fifo_mxibz_idx_normal_pop_mI_idx_pm_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_ebs8_dmy_ldb_fifo_dmy_ldb_fifo_mxibz_idx_normal_pop_mI_idx_raw_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_ebs8_dmy_ldb_fifo_dmy_ldb_fifo_mxibz_idx_normal_ss_pop_mI_idx_pm_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_ebs8_dmy_ldb_fifo_dmy_ldb_fifo_mxibz_idx_normal_ss_pop_mI_idx_raw_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_ebs8_dmy_ldb_fifo_dmy_ldb_fifo_mxibz_normal_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_ebs8_dmy_ldb_fifo_dmy_ldb_fifo_mxibz_normal_ss_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_2D_7(MCInst &MI, InsnType &Insn,
                                        uint64_t Address,
                                        const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_3D_2(MCInst &MI, InsnType &Insn,
                                        uint64_t Address,
                                        const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_fp4_dmy_ldb_fifo_mxfp4_fifo_1d_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_fp4_dmy_ldb_fifo_mxfp4_normal_pop(MCInst &MI, InsnType &Insn,
                                                 uint64_t Address,
                                                 const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_fp4_dmy_ldb_fifo_mxfp4_normal_ss_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_fp4_dmy_ldb_fifo_mxfp4z_fifo_1d_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_fp4_dmy_ldb_fifo_mxfp4z_idx_fifo_1d_pop_mI_idx_pm_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_fp4_dmy_ldb_fifo_mxfp4z_idx_fifo_1d_pop_mI_idx_raw_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_fp4_dmy_ldb_fifo_mxfp4z_idx_normal_pop_mI_idx_pm_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_fp4_dmy_ldb_fifo_mxfp4z_idx_normal_pop_mI_idx_raw_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_fp4_dmy_ldb_fifo_mxfp4z_idx_normal_ss_pop_mI_idx_pm_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_fp4_dmy_ldb_fifo_mxfp4z_idx_normal_ss_pop_mI_idx_raw_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_fp4_dmy_ldb_fifo_mxfp4z_normal_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_fp4_dmy_ldb_fifo_mxfp4z_normal_ss_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_fp6_2D_dmy_ldb_fifo_fp6z_fifo_2d_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_fp6_3D_dmy_ldb_fifo_fp6z_fifo_3d_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_fp6_dmy_ldb_fifo_fp6_fifo_1d_pop(MCInst &MI, InsnType &Insn,
                                                uint64_t Address,
                                                const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_fp6_dmy_ldb_fifo_fp6_normal_pop(MCInst &MI, InsnType &Insn,
                                               uint64_t Address,
                                               const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_fp6_dmy_ldb_fifo_fp6_normal_ss_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_fp6_dmy_ldb_fifo_fp6z_fifo_1d_pop(MCInst &MI, InsnType &Insn,
                                                 uint64_t Address,
                                                 const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_fp6_dmy_ldb_fifo_fp6z_idx_fifo_1d_pop_mI_idx_pm_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_fp6_dmy_ldb_fifo_fp6z_idx_fifo_1d_pop_mI_idx_raw_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_fp6_dmy_ldb_fifo_fp6z_idx_normal_pop_mI_idx_pm_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_fp6_dmy_ldb_fifo_fp6z_idx_normal_pop_mI_idx_raw_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_fp6_dmy_ldb_fifo_fp6z_idx_normal_ss_pop_mI_idx_pm_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_fp6_dmy_ldb_fifo_fp6z_idx_normal_ss_pop_mI_idx_raw_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_fp6_dmy_ldb_fifo_fp6z_normal_pop(MCInst &MI, InsnType &Insn,
                                                uint64_t Address,
                                                const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_fp6_dmy_ldb_fifo_fp6z_normal_ss_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_fp6_dmy_ldb_fifo_mxfp6_fifo_1d_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_fp6_dmy_ldb_fifo_mxfp6_normal_pop(MCInst &MI, InsnType &Insn,
                                                 uint64_t Address,
                                                 const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_fp6_dmy_ldb_fifo_mxfp6_normal_ss_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_fp6_dmy_ldb_fifo_mxfp6z_fifo_1d_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_fp6_dmy_ldb_fifo_mxfp6z_idx_fifo_1d_pop_mI_idx_pm_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_fp6_dmy_ldb_fifo_mxfp6z_idx_fifo_1d_pop_mI_idx_raw_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_fp6_dmy_ldb_fifo_mxfp6z_idx_normal_pop_mI_idx_pm_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_fp6_dmy_ldb_fifo_mxfp6z_idx_normal_pop_mI_idx_raw_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_fp6_dmy_ldb_fifo_mxfp6z_idx_normal_ss_pop_mI_idx_pm_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVLDB_POP_fp6_dmy_ldb_fifo_mxfp6z_idx_normal_ss_pop_mI_idx_raw_E6(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_fp6_dmy_ldb_fifo_mxfp6z_normal_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_POP_fp6_dmy_ldb_fifo_mxfp6z_normal_ss_pop(
    MCInst &MI, InsnType &Insn, uint64_t Address,
    const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_dmy_ldb_zz_fp8(MCInst &MI, InsnType &Insn,
                                              uint64_t Address,
                                              const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVLDB_dmy_ldb_zz_int(MCInst &MI, InsnType &Insn,
                                              uint64_t Address,
                                              const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVST_2D_128(MCInst &MI, InsnType &Insn,
                                     uint64_t Address,
                                     const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVST_2D_CONV_5(MCInst &MI, InsnType &Insn,
                                        uint64_t Address,
                                        const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVST_2D(MCInst &MI, InsnType &Insn, uint64_t Address,
                                 const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVST_2D_CONV_10(MCInst &MI, InsnType &Insn,
                                         uint64_t Address,
                                         const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVST_2D_CONV_4(MCInst &MI, InsnType &Insn,
                                        uint64_t Address,
                                        const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVST_2D_CONV_7(MCInst &MI, InsnType &Insn,
                                        uint64_t Address,
                                        const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVST_2D_CONV(MCInst &MI, InsnType &Insn,
                                      uint64_t Address,
                                      const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVST_2D_CONV_6(MCInst &MI, InsnType &Insn,
                                        uint64_t Address,
                                        const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVST_2D_CONV_2(MCInst &MI, InsnType &Insn,
                                        uint64_t Address,
                                        const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVST_2D_CONV_1(MCInst &MI, InsnType &Insn,
                                        uint64_t Address,
                                        const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVST_2D_CONV_9(MCInst &MI, InsnType &Insn,
                                        uint64_t Address,
                                        const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVST_2D_PACK_dmw_sts_pack_packS(MCInst &MI, InsnType &Insn,
                                     uint64_t Address,
                                     const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVST_2D_PACK_dmx_sts_pack_packS(MCInst &MI, InsnType &Insn,
                                     uint64_t Address,
                                     const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVST_2D_SRS_2x_dmw_sts_srs_x_srsS(MCInst &MI, InsnType &Insn,
                                       uint64_t Address,
                                       const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVST_2D_SRS(MCInst &MI, InsnType &Insn,
                                     uint64_t Address,
                                     const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVST_2D_SRS_1(MCInst &MI, InsnType &Insn,
                                       uint64_t Address,
                                       const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVST_2D_SRS_3(MCInst &MI, InsnType &Insn,
                                       uint64_t Address,
                                       const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVST_2D_SRS_4(MCInst &MI, InsnType &Insn,
                                       uint64_t Address,
                                       const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVST_2D_dmw_sts_w(MCInst &MI, InsnType &Insn,
                                           uint64_t Address,
                                           const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVST_2D_dmx_sts_x(MCInst &MI, InsnType &Insn,
                                           uint64_t Address,
                                           const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVST_2D_dmy_sts_cm_mCM_imm(MCInst &MI, InsnType &Insn, uint64_t Address,
                                const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVST_2D_dmy_sts_cm_idx_mCM(MCInst &MI, InsnType &Insn, uint64_t Address,
                                const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVST_2D_dmy_sts_cm_idx_mCM_1(MCInst &MI, InsnType &Insn, uint64_t Address,
                                  const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVST_3D_128(MCInst &MI, InsnType &Insn,
                                     uint64_t Address,
                                     const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVST_3D_CONV_6(MCInst &MI, InsnType &Insn,
                                        uint64_t Address,
                                        const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVST_3D(MCInst &MI, InsnType &Insn, uint64_t Address,
                                 const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVST_3D_CONV_2(MCInst &MI, InsnType &Insn,
                                        uint64_t Address,
                                        const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVST_3D_CONV_10(MCInst &MI, InsnType &Insn,
                                         uint64_t Address,
                                         const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVST_3D_CONV(MCInst &MI, InsnType &Insn,
                                      uint64_t Address,
                                      const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVST_3D_CONV_8(MCInst &MI, InsnType &Insn,
                                        uint64_t Address,
                                        const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVST_3D_CONV_4(MCInst &MI, InsnType &Insn,
                                        uint64_t Address,
                                        const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVST_3D_CONV_1(MCInst &MI, InsnType &Insn,
                                        uint64_t Address,
                                        const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVST_3D_CONV_3(MCInst &MI, InsnType &Insn,
                                        uint64_t Address,
                                        const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVST_3D_CONV_5(MCInst &MI, InsnType &Insn,
                                        uint64_t Address,
                                        const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVST_3D_PACK_dmw_sts_pack_packS(MCInst &MI, InsnType &Insn,
                                     uint64_t Address,
                                     const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVST_3D_PACK_dmx_sts_pack_packS(MCInst &MI, InsnType &Insn,
                                     uint64_t Address,
                                     const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVST_3D_SRS_2x_dmw_sts_srs_x_srsS(MCInst &MI, InsnType &Insn,
                                       uint64_t Address,
                                       const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVST_3D_SRS_1(MCInst &MI, InsnType &Insn,
                                       uint64_t Address,
                                       const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVST_3D_SRS(MCInst &MI, InsnType &Insn,
                                     uint64_t Address,
                                     const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVST_3D_SRS_2(MCInst &MI, InsnType &Insn,
                                       uint64_t Address,
                                       const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVST_3D_SRS_4(MCInst &MI, InsnType &Insn,
                                       uint64_t Address,
                                       const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVST_3D_dmw_sts_w(MCInst &MI, InsnType &Insn,
                                           uint64_t Address,
                                           const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVST_3D_dmx_sts_x(MCInst &MI, InsnType &Insn,
                                           uint64_t Address,
                                           const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVST_3D_dmy_sts_cm_mCM_imm(MCInst &MI, InsnType &Insn, uint64_t Address,
                                const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVST_3D_dmy_sts_cm_idx_mCM_1(MCInst &MI, InsnType &Insn, uint64_t Address,
                                  const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus
DecodeVST_3D_dmy_sts_cm_idx_mCM(MCInst &MI, InsnType &Insn, uint64_t Address,
                                const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVST_FLUSH_2D(MCInst &MI, InsnType &Insn,
                                       uint64_t Address,
                                       const MCDisassembler *Decoder);
template <typename InsnType>
static DecodeStatus DecodeVST_FLUSH_3D(MCInst &MI, InsnType &Insn,
                                       uint64_t Address,
                                       const MCDisassembler *Decoder);