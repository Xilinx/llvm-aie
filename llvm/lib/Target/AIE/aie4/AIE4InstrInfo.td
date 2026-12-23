//===-- AIE4InstrInfo.td - Target Description for AIE4 --*- tablegen -*-==//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2025-2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//
//
// This file describes the AIE4 instructions in TableGen format.
//
//===----------------------------------------------------------------------===//

//===----------------------------------------------------------------------===//
// AIE4 specific DAG Nodes.
//===----------------------------------------------------------------------===//
include "AIEBaseInstrInfo.td"
include "aie4/AIE4InstrFormats.td"
include "aie4/AIE4CompositeFormats.td"

// An operand for (signed) target address offsets. A simple imm20 cannot be used
// as it isn't compatible with the `bb` SDNode, which prevents writing patterns.
def cpmadre : Operand<OtherVT> {
  let MCOperandPredicate = [{
    int64_t Imm;
    if (MCOp.evaluateAsConstantImm(Imm))
      return isInt<20>(Imm);
    return MCOp.isBareSymbolRef();
  }];
  let DecoderMethod = "decodeSImmOperand<20>";
}

include "aie4/AIE4RegOperandDef.td"
include "aie4/AIE4ImmOperands.td"
include "aie4/AIE4GenInstrInfo.td"

// Modified OR instruction to mimic MOV operation
// OR $dst, $src, $src is equivalent to MOV $dst, $src
let Itinerary = II_OR, isCodeGenOnly = 1, hasSideEffects = false,
    mayLoad = 0, mayStore = 0 in {
  def MOV_OR : AIE4_inst_alu_instr32 <(outs OP_mRx:$d0), (ins OP_mRx:$s0), "or", " $d0, $s0, $s0">{
    bits<5> s0;
    bits<5> d0;
    let alu = {s0, d0, s0, 0b0101, 0b00};
  }
}

include "aie4/AIE4MultiSlotPseudoInstrInfo.td"


// Define _split variants for instructions using 2D registers
class Split2DInstr<Instruction RealInst, int opidx> : SplitPseudo<RealInst,
    opidx, (ins eM:$mod_2d, eDN:$dim_size, eDJ:$dim_stride, eDC:$dim_count)> {}

foreach instr = [PADDA_2D, PADDB_2D, PADDS_2D, PADD_2D_pseudo] in
    def instr # _split : Split2DInstr<instr, /*opidx=*/3>;

foreach instr = [
  LDA_2D_dml_lda_scalar_L,
  LDA_2D_dms_lda_scalar,
  LDA_2D_s16,
  LDA_2D_s8,
  LDA_2D_u16,
  LDA_2D_u8,
  LDA_TM_2D,
  ST_2D_dml_sts_scalar,
  ST_2D_dms_sts_scalar,
  ST_2D_s16,
  ST_2D_s8,
  ST_TM_2D,
  VLDA_2D_128,
  VLDA_2D_CONV_fp32_bf16_dmx_lda_ups_f16,
  VLDA_2D_CONV_fp32_bf16_dmy_lda_ups_f16_mDM_imm,
  VLDA_2D_CONV_fp32_fp16_dmx_lda_ups_f16,
  VLDA_2D_CONV_fp32_fp16_dmy_lda_ups_f16_mDM_imm,
  VLDA_2D_CONV_fp8_fp4,
  VLDA_2D_dml_lda2_scalar_xeg,
  VLDA_2D_dmw_lda_w,
  VLDA_2D_dmx_lda_x,
  VLDA_2D_dmy_lda_cm_mCM_imm,
  VLDA_2D_dmy_lda_y,
  VLDB_2D_128,
  VLDB_2D_CONV_fp8_fp4_dmx_ldb_conv_fp4,
  VLDB_2D_CONV_fp8_fp4_dmx_ldb_conv_fp4z,
  VLDB_2D_UNPACK_2x_dmw_ldb_unpack_unpackSign0,
  VLDB_2D_UNPACK_2x_dmw_ldb_unpack_unpackSign1,
  VLDB_2D_UNPACK_2x_dmx_ldb_unpack_unpackSign0,
  VLDB_2D_UNPACK_2x_dmx_ldb_unpack_unpackSign1,
  VLDB_2D_UNPACK_2x_dmx_ldb_unpack_z_unpackSign0,
  VLDB_2D_UNPACK_2x_dmx_ldb_unpack_z_unpackSign1,
  VLDB_2D_UNPACK_4x_dmw_ldb_unpack_4x_unpackSign0,
  VLDB_2D_UNPACK_4x_dmw_ldb_unpack_4x_unpackSign1,
  VLDB_2D_UNPACK_4x_dmw_ldb_unpack_4x_z_unpackSign0,
  VLDB_2D_UNPACK_4x_dmw_ldb_unpack_4x_z_unpackSign1,
  VLDB_2D_UNPACK_8x_dmv_ldb_unpack_8x_unpackSign0,
  VLDB_2D_UNPACK_8x_dmv_ldb_unpack_8x_unpackSign1,
  VLDB_2D_UNPACK_8x_dmv_ldb_unpack_8x_z_unpackSign0,
  VLDB_2D_UNPACK_8x_dmv_ldb_unpack_8x_z_unpackSign1,
  VLDB_2D_dmw_ldb,
  VLDB_2D_dmx_ldb_x,
  VLDB_2D_dmy_ldb_q,
  VLDB_2D_dmy_ldb_y,
  VLDB_2D_dmy_ldb_zz0_fp8,
  VLDB_2D_dmy_ldb_zz0_int,
  VST_2D_128,
  VST_2D_CONV_bf16_fp32_dmw_sts_srs_bf16_x,
  VST_2D_CONV_bf16_fp32_dmx_sts_srs_bf16_y,
  VST_2D_CONV_bf16_fp32_dmy_sts_srs_bf16_mDM_imm,
  VST_2D_CONV_fp16_fp32_dmw_sts_srs_fp16_x,
  VST_2D_CONV_fp16_fp32_dmx_sts_srs_fp16_y,
  VST_2D_CONV_fp16_fp32_dmy_sts_srs_fp16_mDM_imm,
  VST_2D_CONV_fp8_fp16,
  VST_2D_PACK_dmw_sts_pack_packSign0,
  VST_2D_PACK_dmw_sts_pack_packSign1,
  VST_2D_PACK_dmx_sts_pack_packSign0,
  VST_2D_PACK_dmx_sts_pack_packSign1,
  VST_2D_dmw_sts_w,
  VST_2D_dmx_sts_x,
  VST_2D_dmy_sts_cm_mCM_imm,
  VST_2D_dmy_sts_y,
  VLDB_2D_CONV_fp8_fp4_dmx_ldb_conv_fp4zi_mI_idx_raw_E5,
  VLDB_2D_UNPACK_2x_dmx_ldb_unpack_zi_mI_idx_raw_E5_unpackSign0,
  VLDB_2D_UNPACK_2x_dmx_ldb_unpack_zi_mI_idx_raw_E5_unpackSign1,
  VLDB_2D_UNPACK_4x_dmw_ldb_unpack_4x_zi_mI_idx_raw_E5_unpackSign0,
  VLDB_2D_UNPACK_4x_dmw_ldb_unpack_4x_zi_mI_idx_raw_E5_unpackSign1,
  VLDB_2D_UNPACK_8x_dmv_ldb_unpack_8x_zi_mI_idx_raw_E5_unpackSign0,
  VLDB_2D_UNPACK_8x_dmv_ldb_unpack_8x_zi_mI_idx_raw_E5_unpackSign1,
  VLDB_2D_dmy_ldb_zz_idx_fp8_mI_idx_raw_E5,
  VLDB_2D_dmy_ldb_zz_idx_int_mI_idx_raw_E5,
  VST_2D_CONV_bf16_fp32_dmy_sts_srs_bf16_idx_mDM_idx_mI_idx_raw_ID,
  VST_2D_CONV_fp16_fp32_dmy_sts_srs_fp16_idx_mDM_idx_mI_idx_raw_ID,
  VST_2D_dmy_sts_cm_idx_mCM_idx_mI_idx_raw_ID,
  VLD_2D_128_pseudo] in
    def instr # _split : Split2DInstr<instr, /*opidx=*/4>;

foreach instr = [
  VLDA_2D_CONV_fp32_bf16_dmy_lda_ups_f16_idx_mDM_idx_mI_idx_raw_E5,
  VLDA_2D_CONV_fp32_fp16_dmy_lda_ups_f16_idx_mDM_idx_mI_idx_raw_E5,
  VLDA_2D_dmy_lda_cm_idx_mCM_idx_mI_idx_raw_E5,
  VLDB_2D_CONV_fp8_fp4_dmx_ldb_conv_fp4zi_mI_idx_pm_E5,
  VLDB_2D_UNPACK_2x_dmx_ldb_unpack_zi_mI_idx_pm_E5_unpackSign0,
  VLDB_2D_UNPACK_2x_dmx_ldb_unpack_zi_mI_idx_pm_E5_unpackSign1,
  VLDB_2D_UNPACK_4x_dmw_ldb_unpack_4x_zi_mI_idx_pm_E5_unpackSign0,
  VLDB_2D_UNPACK_4x_dmw_ldb_unpack_4x_zi_mI_idx_pm_E5_unpackSign1,
  VLDB_2D_UNPACK_8x_dmv_ldb_unpack_8x_zi_mI_idx_pm_E5_unpackSign0,
  VLDB_2D_UNPACK_8x_dmv_ldb_unpack_8x_zi_mI_idx_pm_E5_unpackSign1,
  VLDB_2D_dmy_ldb_zz_idx_fp8_mI_idx_pm_E5,
  VLDB_2D_dmy_ldb_zz_idx_int_mI_idx_pm_E5,
  VST_2D_CONV_bf16_fp32_dmy_sts_srs_bf16_idx_mDM_idx_mI_idx_pm_ID,
  VST_2D_CONV_fp16_fp32_dmy_sts_srs_fp16_idx_mDM_idx_mI_idx_pm_ID,
  VST_2D_CONV_fp4_fp32_dmw_sts_srs_fp4_idx_mDM_idx_mI_idx_raw_ID,
  VST_2D_CONV_fp8_fp32_dmx_sts_srs_fp8_idx_mDM_idx_mI_idx_raw_ID,
  VST_2D_SRS_2x_dmy_sts_srs_dm_idx_mDM_idx_mI_idx_raw_ID_srsSign0,
  VST_2D_SRS_2x_dmy_sts_srs_dm_idx_mDM_idx_mI_idx_raw_ID_srsSign1,
  VST_2D_SRS_4x_dmx_sts_srs_dm_idx_mDM_idx_mI_idx_raw_ID_srsSign0,
  VST_2D_SRS_4x_dmx_sts_srs_dm_idx_mDM_idx_mI_idx_raw_ID_srsSign1,
  VST_2D_SRS_8x_dmw_sts_srs_dm_idx_mDM_idx_mI_idx_raw_ID_srsSign0,
  VST_2D_SRS_8x_dmw_sts_srs_dm_idx_mDM_idx_mI_idx_raw_ID_srsSign1,
  VST_2D_dmy_sts_cm_idx_mCM_idx_mI_idx_pm_ID,
  VLDA_2D_UPS_2x_dmw_lda_ups_w2b_upsSign0,
  VLDA_2D_UPS_2x_dmw_lda_ups_w2b_upsSign1,
  VLDA_2D_UPS_2x_dmx_lda_ups_x2c_upsSign0,
  VLDA_2D_UPS_2x_dmx_lda_ups_x2c_upsSign1,
  VLDA_2D_UPS_2x_dmy_lda_ups_y2d_mDM_imm_upsSign0,
  VLDA_2D_UPS_2x_dmy_lda_ups_y2d_mDM_imm_upsSign1,
  VLDA_2D_UPS_4x_dmw_lda_ups_w2c_upsSign0,
  VLDA_2D_UPS_4x_dmw_lda_ups_w2c_upsSign1,
  VLDA_2D_UPS_4x_dmx_lda_ups_x2d_mDM_imm_upsSign0,
  VLDA_2D_UPS_4x_dmx_lda_ups_x2d_mDM_imm_upsSign1,
  VST_2D_CONV_fp4_fp32_dmv_sts_srs_fp4_y,
  VST_2D_CONV_fp4_fp32_dmw_sts_srs_fp4_mDM_imm,
  VST_2D_CONV_fp8_bf16,
  VST_2D_CONV_fp8_fp32_dmw_sts_srs_fp8_y,
  VST_2D_CONV_fp8_fp32_dmx_sts_srs_fp8_mDM_imm,
  VST_2D_CONV_i16_bf16_srsSign0,
  VST_2D_CONV_i16_bf16_srsSign1,
  VST_2D_CONV_i16_fp16_srsSign0,
  VST_2D_CONV_i16_fp16_srsSign1,
  VST_2D_CONV_i16_fp32_srsSign0,
  VST_2D_CONV_i16_fp32_srsSign1,
  VST_2D_CONV_i32_fp32_srsSign0,
  VST_2D_CONV_i32_fp32_srsSign1,
  VST_2D_CONV_i4_bf16_srsSign0,
  VST_2D_CONV_i4_bf16_srsSign1,
  VST_2D_CONV_i4_fp16_srsSign0,
  VST_2D_CONV_i4_fp16_srsSign1,
  VST_2D_CONV_i4_fp32_srsSign0,
  VST_2D_CONV_i4_fp32_srsSign1,
  VST_2D_CONV_i8_bf16_srsSign0,
  VST_2D_CONV_i8_bf16_srsSign1,
  VST_2D_CONV_i8_fp16_srsSign0,
  VST_2D_CONV_i8_fp16_srsSign1,
  VST_2D_CONV_i8_fp32_srsSign0,
  VST_2D_CONV_i8_fp32_srsSign1,
  VST_2D_SRS_2x_dmw_sts_srs_x_srsSign0,
  VST_2D_SRS_2x_dmw_sts_srs_x_srsSign1,
  VST_2D_SRS_2x_dmx_sts_srs_y_srsSign0,
  VST_2D_SRS_2x_dmx_sts_srs_y_srsSign1,
  VST_2D_SRS_2x_dmy_sts_srs_dm_mDM_imm_srsSign0,
  VST_2D_SRS_2x_dmy_sts_srs_dm_mDM_imm_srsSign1,
  VST_2D_SRS_4x_dmw_sts_srs_y_srsSign0,
  VST_2D_SRS_4x_dmw_sts_srs_y_srsSign1,
  VST_2D_SRS_4x_dmx_sts_srs_dm_mDM_imm_srsSign0,
  VST_2D_SRS_4x_dmx_sts_srs_dm_mDM_imm_srsSign1,
  VST_2D_SRS_8x_dmv_sts_srs_y_srsSign0,
  VST_2D_SRS_8x_dmv_sts_srs_y_srsSign1,
  VST_2D_SRS_8x_dmw_sts_srs_dm_mDM_imm_srsSign0,
  VST_2D_SRS_8x_dmw_sts_srs_dm_mDM_imm_srsSign1] in
    def instr # _split : Split2DInstr<instr, /*opidx=*/5>;

foreach instr = [
  VLDA_2D_CONV_fp32_bf16_dmy_lda_ups_f16_idx_mDM_idx_mI_idx_pm_E5,
  VLDA_2D_CONV_fp32_fp16_dmy_lda_ups_f16_idx_mDM_idx_mI_idx_pm_E5,
  VLDA_2D_UPS_2x_dmy_lda_ups_y2d_idx_mDM_idx_mI_idx_raw_E7_upsSign0,
  VLDA_2D_UPS_2x_dmy_lda_ups_y2d_idx_mDM_idx_mI_idx_raw_E7_upsSign1,
  VLDA_2D_UPS_4x_dmx_lda_ups_x2d_idx_mDM_idx_mI_idx_raw_E7_upsSign0,
  VLDA_2D_UPS_4x_dmx_lda_ups_x2d_idx_mDM_idx_mI_idx_raw_E7_upsSign1,
  VLDA_2D_dmy_lda_cm_idx_mCM_idx_mI_idx_pm_E5,
  VST_2D_CONV_fp4_fp32_dmw_sts_srs_fp4_idx_mDM_idx_mI_idx_pm_ID,
  VST_2D_CONV_fp8_fp32_dmx_sts_srs_fp8_idx_mDM_idx_mI_idx_pm_ID,
  VST_2D_SRS_2x_dmy_sts_srs_dm_idx_mDM_idx_mI_idx_pm_ID_srsSign0,
  VST_2D_SRS_2x_dmy_sts_srs_dm_idx_mDM_idx_mI_idx_pm_ID_srsSign1,
  VST_2D_SRS_4x_dmx_sts_srs_dm_idx_mDM_idx_mI_idx_pm_ID_srsSign0,
  VST_2D_SRS_4x_dmx_sts_srs_dm_idx_mDM_idx_mI_idx_pm_ID_srsSign1,
  VST_2D_SRS_8x_dmw_sts_srs_dm_idx_mDM_idx_mI_idx_pm_ID_srsSign0,
  VST_2D_SRS_8x_dmw_sts_srs_dm_idx_mDM_idx_mI_idx_pm_ID_srsSign1] in
    def instr # _split : Split2DInstr<instr, /*opidx=*/6>;

foreach instr = [
  VLDA_2D_UPS_2x_dmy_lda_ups_y2d_idx_mDM_idx_mI_idx_pm_E7_upsSign0,
  VLDA_2D_UPS_2x_dmy_lda_ups_y2d_idx_mDM_idx_mI_idx_pm_E7_upsSign1,
  VLDA_2D_UPS_4x_dmx_lda_ups_x2d_idx_mDM_idx_mI_idx_pm_E7_upsSign0,
  VLDA_2D_UPS_4x_dmx_lda_ups_x2d_idx_mDM_idx_mI_idx_pm_E7_upsSign1,
  VST_FLUSH_2D,
  VST_FLUSH_d_2D] in
    def instr # _split : Split2DInstr<instr, /*opidx=*/7>;

foreach instr = [
  VLDA_POP_2D_dmy_lda_fifo_mxfy_fifo_2d_pop,
  VLDA_POP_2D_dmy_lda_fifo_mxiy_fifo_2d_pop,
  VLDA_POP_2D_dmy_lda_fifo_x,
  VLDA_POP_2D_dmy_lda_fifo_y,
  VLDA_POP_ebs8_2D,
  VLDA_POP_fp4_2D,
  VLDA_POP_fp6_2D_dmy_lda_fifo_fp6_fifo_2d_pop,
  VLDA_POP_fp6_2D_dmy_lda_fifo_mxfp6_fifo_2d_pop,
  VLDB_POP_2D_dmy_ldb_fifo2_dmy_ldb_fifo_mxfy_fifo_2d_pop,
  VLDB_POP_2D_dmy_ldb_fifo2_dmy_ldb_fifo_mxiy_fifo_2d_pop,
  VLDB_POP_2D_dmy_ldb_fifo_dmy_ldb_fifo_mxfz_fifo_2d_pop,
  VLDB_POP_2D_dmy_ldb_fifo_dmy_ldb_fifo_mxiz_fifo_2d_pop,
  VLDB_POP_2D_dmy_ldb_fifo_dmy_ldb_fifo_qzf,
  VLDB_POP_2D_dmy_ldb_fifo_dmy_ldb_fifo_qzi,
  VLDB_POP_2D_dmy_ldb_fifo_dmy_ldb_fifo_x,
  VLDB_POP_2D_dmy_ldb_fifo_dmy_ldb_fifo_y,
  VLDB_POP_2D_dmy_ldb_fifo_dmy_ldb_fifo_zf,
  VLDB_POP_2D_dmy_ldb_fifo_dmy_ldb_fifo_zi,
  VLDB_POP_ebs8_2D_dmy_ldb_fifo2,
  VLDB_POP_ebs8_2D_dmy_ldb_fifo_dmy_ldb_fifo_mxibz_fifo_2d_pop,
  VLDB_POP_fp4_2D_dmy_ldb_fifo_mxfp4_fifo_2d_pop,
  VLDB_POP_fp4_2D_dmy_ldb_fifo_mxfp4z_fifo_2d_pop,
  VLDB_POP_fp6_2D_dmy_ldb_fifo_fp6_fifo_2d_pop,
  VLDB_POP_fp6_2D_dmy_ldb_fifo_fp6z_fifo_2d_pop,
  VLDB_POP_fp6_2D_dmy_ldb_fifo_mxfp6_fifo_2d_pop,
  VLDB_POP_fp6_2D_dmy_ldb_fifo_mxfp6z_fifo_2d_pop,
  VLDB_POP_2D_dmy_ldb_fifo_dmy_ldb_fifo_mxfz_idx_fifo_2d_pop_mI_idx_raw_E6,
  VLDB_POP_2D_dmy_ldb_fifo_dmy_ldb_fifo_mxiz_idx_fifo_2d_pop_mI_idx_raw_E6,
  VLDB_POP_2D_dmy_ldb_fifo_dmy_ldb_fifo_qzf_idx_mI_idx_raw_E6,
  VLDB_POP_2D_dmy_ldb_fifo_dmy_ldb_fifo_qzi_idx_mI_idx_raw_E6,
  VLDB_POP_2D_dmy_ldb_fifo_dmy_ldb_fifo_zf_idx_mI_idx_raw_E6,
  VLDB_POP_2D_dmy_ldb_fifo_dmy_ldb_fifo_zi_idx_mI_idx_raw_E6,
  VLDB_POP_ebs8_2D_dmy_ldb_fifo_dmy_ldb_fifo_mxibz_idx_fifo_2d_pop_mI_idx_raw_E6,
  VLDB_POP_fp4_2D_dmy_ldb_fifo_mxfp4z_idx_fifo_2d_pop_mI_idx_raw_E6,
  VLDB_POP_fp6_2D_dmy_ldb_fifo_fp6z_idx_fifo_2d_pop_mI_idx_raw_E6,
  VLDB_POP_fp6_2D_dmy_ldb_fifo_mxfp6z_idx_fifo_2d_pop_mI_idx_raw_E6] in
    def instr # _split : Split2DInstr<instr, /*opidx=*/8>;

foreach instr = [
  VLDB_POP_2D_dmy_ldb_fifo_dmy_ldb_fifo_mxfz_idx_fifo_2d_pop_mI_idx_pm_E6,
  VLDB_POP_2D_dmy_ldb_fifo_dmy_ldb_fifo_mxiz_idx_fifo_2d_pop_mI_idx_pm_E6,
  VLDB_POP_2D_dmy_ldb_fifo_dmy_ldb_fifo_qzf_idx_mI_idx_pm_E6,
  VLDB_POP_2D_dmy_ldb_fifo_dmy_ldb_fifo_qzi_idx_mI_idx_pm_E6,
  VLDB_POP_2D_dmy_ldb_fifo_dmy_ldb_fifo_zf_idx_mI_idx_pm_E6,
  VLDB_POP_2D_dmy_ldb_fifo_dmy_ldb_fifo_zi_idx_mI_idx_pm_E6,
  VLDB_POP_ebs8_2D_dmy_ldb_fifo_dmy_ldb_fifo_mxibz_idx_fifo_2d_pop_mI_idx_pm_E6,
  VLDB_POP_fp4_2D_dmy_ldb_fifo_mxfp4z_idx_fifo_2d_pop_mI_idx_pm_E6,
  VLDB_POP_fp6_2D_dmy_ldb_fifo_fp6z_idx_fifo_2d_pop_mI_idx_pm_E6,
  VLDB_POP_fp6_2D_dmy_ldb_fifo_mxfp6z_idx_fifo_2d_pop_mI_idx_pm_E6] in
    def instr # _split : Split2DInstr<instr, /*opidx=*/9>;

foreach instr = [
  VLDA_POPX_2D,
  VLDB_POPX_2D] in
    def instr # _split : Split2DInstr<instr, /*opidx=*/10>;

// Define _split variants for instructions using 3D registers
class Split3DInstr<Instruction RealInst, int opidx> : SplitPseudo<RealInst,
    opidx, (ins eM:$mod1, eDN:$dim_size1, eDJ:$dim_stride1, eDC:$dim_count1,
                eM:$mod2, eDN:$dim_size2, eDJ:$dim_stride2, eDC:$dim_count2)> {}

foreach instr = [PADDA_3D, PADDB_3D, PADDS_3D, PADD_3D_pseudo] in
    def instr # _split : Split3DInstr<instr, /*opidx=*/4>;

foreach instr = [
  LDA_3D_dml_lda_scalar_L,
  LDA_3D_dms_lda_scalar,
  LDA_3D_s16,
  LDA_3D_s8,
  LDA_3D_u16,
  LDA_3D_u8,
  LDA_TM_3D,
  ST_3D_dml_sts_scalar,
  ST_3D_dms_sts_scalar,
  ST_3D_s16,
  ST_3D_s8,
  ST_TM_3D,
  VLDA_3D_128,
  VLDA_3D_CONV_fp32_bf16_dmx_lda_ups_f16,
  VLDA_3D_CONV_fp32_bf16_dmy_lda_ups_f16_mDM_imm,
  VLDA_3D_CONV_fp32_fp16_dmx_lda_ups_f16,
  VLDA_3D_CONV_fp32_fp16_dmy_lda_ups_f16_mDM_imm,
  VLDA_3D_CONV_fp8_fp4,
  VLDA_3D_dml_lda2_scalar_xeg,
  VLDA_3D_dmw_lda_w,
  VLDA_3D_dmx_lda_x,
  VLDA_3D_dmy_lda_cm_mCM_imm,
  VLDA_3D_dmy_lda_y,
  VLDB_3D_128,
  VLDB_3D_CONV_fp8_fp4_dmx_ldb_conv_fp4,
  VLDB_3D_CONV_fp8_fp4_dmx_ldb_conv_fp4z,
  VLDB_3D_UNPACK_2x_dmw_ldb_unpack_unpackSign0,
  VLDB_3D_UNPACK_2x_dmw_ldb_unpack_unpackSign1,
  VLDB_3D_UNPACK_2x_dmx_ldb_unpack_unpackSign0,
  VLDB_3D_UNPACK_2x_dmx_ldb_unpack_unpackSign1,
  VLDB_3D_UNPACK_2x_dmx_ldb_unpack_z_unpackSign0,
  VLDB_3D_UNPACK_2x_dmx_ldb_unpack_z_unpackSign1,
  VLDB_3D_UNPACK_4x_dmw_ldb_unpack_4x_unpackSign0,
  VLDB_3D_UNPACK_4x_dmw_ldb_unpack_4x_unpackSign1,
  VLDB_3D_UNPACK_4x_dmw_ldb_unpack_4x_z_unpackSign0,
  VLDB_3D_UNPACK_4x_dmw_ldb_unpack_4x_z_unpackSign1,
  VLDB_3D_UNPACK_8x_dmv_ldb_unpack_8x_unpackSign0,
  VLDB_3D_UNPACK_8x_dmv_ldb_unpack_8x_unpackSign1,
  VLDB_3D_UNPACK_8x_dmv_ldb_unpack_8x_z_unpackSign0,
  VLDB_3D_UNPACK_8x_dmv_ldb_unpack_8x_z_unpackSign1,
  VLDB_3D_dmw_ldb,
  VLDB_3D_dmx_ldb_x,
  VLDB_3D_dmy_ldb_q,
  VLDB_3D_dmy_ldb_y,
  VLDB_3D_dmy_ldb_zz0_fp8,
  VLDB_3D_dmy_ldb_zz0_int,
  VST_3D_128,
  VST_3D_CONV_bf16_fp32_dmw_sts_srs_bf16_x,
  VST_3D_CONV_bf16_fp32_dmx_sts_srs_bf16_y,
  VST_3D_CONV_bf16_fp32_dmy_sts_srs_bf16_mDM_imm,
  VST_3D_CONV_fp16_fp32_dmw_sts_srs_fp16_x,
  VST_3D_CONV_fp16_fp32_dmx_sts_srs_fp16_y,
  VST_3D_CONV_fp16_fp32_dmy_sts_srs_fp16_mDM_imm,
  VST_3D_CONV_fp8_fp16,
  VST_3D_PACK_dmw_sts_pack_packSign0,
  VST_3D_PACK_dmw_sts_pack_packSign1,
  VST_3D_PACK_dmx_sts_pack_packSign0,
  VST_3D_PACK_dmx_sts_pack_packSign1,
  VST_3D_dmw_sts_w,
  VST_3D_dmx_sts_x,
  VST_3D_dmy_sts_cm_mCM_imm,
  VST_3D_dmy_sts_y,
  VLDB_3D_CONV_fp8_fp4_dmx_ldb_conv_fp4zi_mI_idx_raw_E5,
  VLDB_3D_UNPACK_2x_dmx_ldb_unpack_zi_mI_idx_raw_E5_unpackSign0,
  VLDB_3D_UNPACK_2x_dmx_ldb_unpack_zi_mI_idx_raw_E5_unpackSign1,
  VLDB_3D_UNPACK_4x_dmw_ldb_unpack_4x_zi_mI_idx_raw_E5_unpackSign0,
  VLDB_3D_UNPACK_4x_dmw_ldb_unpack_4x_zi_mI_idx_raw_E5_unpackSign1,
  VLDB_3D_UNPACK_8x_dmv_ldb_unpack_8x_zi_mI_idx_raw_E5_unpackSign0,
  VLDB_3D_UNPACK_8x_dmv_ldb_unpack_8x_zi_mI_idx_raw_E5_unpackSign1,
  VLDB_3D_dmy_ldb_zz_idx_fp8_mI_idx_raw_E5,
  VLDB_3D_dmy_ldb_zz_idx_int_mI_idx_raw_E5,
  VST_3D_CONV_bf16_fp32_dmy_sts_srs_bf16_idx_mDM_idx_mI_idx_raw_ID,
  VST_3D_CONV_fp16_fp32_dmy_sts_srs_fp16_idx_mDM_idx_mI_idx_raw_ID,
  VST_3D_dmy_sts_cm_idx_mCM_idx_mI_idx_raw_ID,
  VLD_3D_128_pseudo] in
    def instr # _split : Split3DInstr<instr, /*opidx=*/5>;

foreach instr = [
  VLDA_3D_CONV_fp32_bf16_dmy_lda_ups_f16_idx_mDM_idx_mI_idx_raw_E5,
  VLDA_3D_CONV_fp32_fp16_dmy_lda_ups_f16_idx_mDM_idx_mI_idx_raw_E5,
  VLDA_3D_dmy_lda_cm_idx_mCM_idx_mI_idx_raw_E5,
  VLDB_3D_CONV_fp8_fp4_dmx_ldb_conv_fp4zi_mI_idx_pm_E5,
  VLDB_3D_UNPACK_2x_dmx_ldb_unpack_zi_mI_idx_pm_E5_unpackSign0,
  VLDB_3D_UNPACK_2x_dmx_ldb_unpack_zi_mI_idx_pm_E5_unpackSign1,
  VLDB_3D_UNPACK_4x_dmw_ldb_unpack_4x_zi_mI_idx_pm_E5_unpackSign0,
  VLDB_3D_UNPACK_4x_dmw_ldb_unpack_4x_zi_mI_idx_pm_E5_unpackSign1,
  VLDB_3D_UNPACK_8x_dmv_ldb_unpack_8x_zi_mI_idx_pm_E5_unpackSign0,
  VLDB_3D_UNPACK_8x_dmv_ldb_unpack_8x_zi_mI_idx_pm_E5_unpackSign1,
  VLDB_3D_dmy_ldb_zz_idx_fp8_mI_idx_pm_E5,
  VLDB_3D_dmy_ldb_zz_idx_int_mI_idx_pm_E5,
  VST_3D_CONV_bf16_fp32_dmy_sts_srs_bf16_idx_mDM_idx_mI_idx_pm_ID,
  VST_3D_CONV_fp16_fp32_dmy_sts_srs_fp16_idx_mDM_idx_mI_idx_pm_ID,
  VST_3D_CONV_fp4_fp32_dmw_sts_srs_fp4_idx_mDM_idx_mI_idx_raw_ID,
  VST_3D_CONV_fp8_fp32_dmx_sts_srs_fp8_idx_mDM_idx_mI_idx_raw_ID,
  VST_3D_SRS_2x_dmy_sts_srs_dm_idx_mDM_idx_mI_idx_raw_ID_srsSign0,
  VST_3D_SRS_2x_dmy_sts_srs_dm_idx_mDM_idx_mI_idx_raw_ID_srsSign1,
  VST_3D_SRS_4x_dmx_sts_srs_dm_idx_mDM_idx_mI_idx_raw_ID_srsSign0,
  VST_3D_SRS_4x_dmx_sts_srs_dm_idx_mDM_idx_mI_idx_raw_ID_srsSign1,
  VST_3D_SRS_8x_dmw_sts_srs_dm_idx_mDM_idx_mI_idx_raw_ID_srsSign0,
  VST_3D_SRS_8x_dmw_sts_srs_dm_idx_mDM_idx_mI_idx_raw_ID_srsSign1,
  VST_3D_dmy_sts_cm_idx_mCM_idx_mI_idx_pm_ID,
  VLDA_3D_UPS_2x_dmw_lda_ups_w2b_upsSign0,
  VLDA_3D_UPS_2x_dmw_lda_ups_w2b_upsSign1,
  VLDA_3D_UPS_2x_dmx_lda_ups_x2c_upsSign0,
  VLDA_3D_UPS_2x_dmx_lda_ups_x2c_upsSign1,
  VLDA_3D_UPS_2x_dmy_lda_ups_y2d_mDM_imm_upsSign0,
  VLDA_3D_UPS_2x_dmy_lda_ups_y2d_mDM_imm_upsSign1,
  VLDA_3D_UPS_4x_dmw_lda_ups_w2c_upsSign0,
  VLDA_3D_UPS_4x_dmw_lda_ups_w2c_upsSign1,
  VLDA_3D_UPS_4x_dmx_lda_ups_x2d_mDM_imm_upsSign0,
  VLDA_3D_UPS_4x_dmx_lda_ups_x2d_mDM_imm_upsSign1,
  VST_3D_CONV_fp4_fp32_dmv_sts_srs_fp4_y,
  VST_3D_CONV_fp4_fp32_dmw_sts_srs_fp4_mDM_imm,
  VST_3D_CONV_fp8_bf16,
  VST_3D_CONV_fp8_fp32_dmw_sts_srs_fp8_y,
  VST_3D_CONV_fp8_fp32_dmx_sts_srs_fp8_mDM_imm,
  VST_3D_CONV_i16_bf16_srsSign0,
  VST_3D_CONV_i16_bf16_srsSign1,
  VST_3D_CONV_i16_fp16_srsSign0,
  VST_3D_CONV_i16_fp16_srsSign1,
  VST_3D_CONV_i16_fp32_srsSign0,
  VST_3D_CONV_i16_fp32_srsSign1,
  VST_3D_CONV_i32_fp32_srsSign0,
  VST_3D_CONV_i32_fp32_srsSign1,
  VST_3D_CONV_i4_bf16_srsSign0,
  VST_3D_CONV_i4_bf16_srsSign1,
  VST_3D_CONV_i4_fp16_srsSign0,
  VST_3D_CONV_i4_fp16_srsSign1,
  VST_3D_CONV_i4_fp32_srsSign0,
  VST_3D_CONV_i4_fp32_srsSign1,
  VST_3D_CONV_i8_bf16_srsSign0,
  VST_3D_CONV_i8_bf16_srsSign1,
  VST_3D_CONV_i8_fp16_srsSign0,
  VST_3D_CONV_i8_fp16_srsSign1,
  VST_3D_CONV_i8_fp32_srsSign0,
  VST_3D_CONV_i8_fp32_srsSign1,
  VST_3D_SRS_2x_dmw_sts_srs_x_srsSign0,
  VST_3D_SRS_2x_dmw_sts_srs_x_srsSign1,
  VST_3D_SRS_2x_dmx_sts_srs_y_srsSign0,
  VST_3D_SRS_2x_dmx_sts_srs_y_srsSign1,
  VST_3D_SRS_2x_dmy_sts_srs_dm_mDM_imm_srsSign0,
  VST_3D_SRS_2x_dmy_sts_srs_dm_mDM_imm_srsSign1,
  VST_3D_SRS_4x_dmw_sts_srs_y_srsSign0,
  VST_3D_SRS_4x_dmw_sts_srs_y_srsSign1,
  VST_3D_SRS_4x_dmx_sts_srs_dm_mDM_imm_srsSign0,
  VST_3D_SRS_4x_dmx_sts_srs_dm_mDM_imm_srsSign1,
  VST_3D_SRS_8x_dmv_sts_srs_y_srsSign0,
  VST_3D_SRS_8x_dmv_sts_srs_y_srsSign1,
  VST_3D_SRS_8x_dmw_sts_srs_dm_mDM_imm_srsSign0,
  VST_3D_SRS_8x_dmw_sts_srs_dm_mDM_imm_srsSign1] in
    def instr # _split : Split3DInstr<instr, /*opidx=*/6>;

foreach instr = [
  VLDA_3D_CONV_fp32_bf16_dmy_lda_ups_f16_idx_mDM_idx_mI_idx_pm_E5,
  VLDA_3D_CONV_fp32_fp16_dmy_lda_ups_f16_idx_mDM_idx_mI_idx_pm_E5,
  VLDA_3D_UPS_2x_dmy_lda_ups_y2d_idx_mDM_idx_mI_idx_raw_E7_upsSign0,
  VLDA_3D_UPS_2x_dmy_lda_ups_y2d_idx_mDM_idx_mI_idx_raw_E7_upsSign1,
  VLDA_3D_UPS_4x_dmx_lda_ups_x2d_idx_mDM_idx_mI_idx_raw_E7_upsSign0,
  VLDA_3D_UPS_4x_dmx_lda_ups_x2d_idx_mDM_idx_mI_idx_raw_E7_upsSign1,
  VLDA_3D_dmy_lda_cm_idx_mCM_idx_mI_idx_pm_E5,
  VST_3D_CONV_fp4_fp32_dmw_sts_srs_fp4_idx_mDM_idx_mI_idx_pm_ID,
  VST_3D_CONV_fp8_fp32_dmx_sts_srs_fp8_idx_mDM_idx_mI_idx_pm_ID,
  VST_3D_SRS_2x_dmy_sts_srs_dm_idx_mDM_idx_mI_idx_pm_ID_srsSign0,
  VST_3D_SRS_2x_dmy_sts_srs_dm_idx_mDM_idx_mI_idx_pm_ID_srsSign1,
  VST_3D_SRS_4x_dmx_sts_srs_dm_idx_mDM_idx_mI_idx_pm_ID_srsSign0,
  VST_3D_SRS_4x_dmx_sts_srs_dm_idx_mDM_idx_mI_idx_pm_ID_srsSign1,
  VST_3D_SRS_8x_dmw_sts_srs_dm_idx_mDM_idx_mI_idx_pm_ID_srsSign0,
  VST_3D_SRS_8x_dmw_sts_srs_dm_idx_mDM_idx_mI_idx_pm_ID_srsSign1] in
    def instr # _split : Split3DInstr<instr, /*opidx=*/7>;

foreach instr = [
  VLDA_3D_UPS_2x_dmy_lda_ups_y2d_idx_mDM_idx_mI_idx_pm_E7_upsSign0,
  VLDA_3D_UPS_2x_dmy_lda_ups_y2d_idx_mDM_idx_mI_idx_pm_E7_upsSign1,
  VLDA_3D_UPS_4x_dmx_lda_ups_x2d_idx_mDM_idx_mI_idx_pm_E7_upsSign0,
  VLDA_3D_UPS_4x_dmx_lda_ups_x2d_idx_mDM_idx_mI_idx_pm_E7_upsSign1,
  VST_FLUSH_3D,
  VST_FLUSH_d_3D] in
    def instr # _split : Split3DInstr<instr, /*opidx=*/8>;

foreach instr = [
  VLDA_POP_3D_dmy_lda_fifo_mxfy_fifo_3d_pop,
  VLDA_POP_3D_dmy_lda_fifo_mxiy_fifo_3d_pop,
  VLDA_POP_3D_dmy_lda_fifo_x,
  VLDA_POP_3D_dmy_lda_fifo_y,
  VLDA_POP_ebs8_3D,
  VLDA_POP_fp4_3D,
  VLDA_POP_fp6_3D_dmy_lda_fifo_fp6_fifo_3d_pop,
  VLDA_POP_fp6_3D_dmy_lda_fifo_mxfp6_fifo_3d_pop,
  VLDB_POP_3D_dmy_ldb_fifo2_dmy_ldb_fifo_mxfy_fifo_3d_pop,
  VLDB_POP_3D_dmy_ldb_fifo2_dmy_ldb_fifo_mxiy_fifo_3d_pop,
  VLDB_POP_3D_dmy_ldb_fifo_dmy_ldb_fifo_mxfz_fifo_3d_pop,
  VLDB_POP_3D_dmy_ldb_fifo_dmy_ldb_fifo_mxiz_fifo_3d_pop,
  VLDB_POP_3D_dmy_ldb_fifo_dmy_ldb_fifo_qzf,
  VLDB_POP_3D_dmy_ldb_fifo_dmy_ldb_fifo_qzi,
  VLDB_POP_3D_dmy_ldb_fifo_dmy_ldb_fifo_x,
  VLDB_POP_3D_dmy_ldb_fifo_dmy_ldb_fifo_y,
  VLDB_POP_3D_dmy_ldb_fifo_dmy_ldb_fifo_zf,
  VLDB_POP_3D_dmy_ldb_fifo_dmy_ldb_fifo_zi,
  VLDB_POP_ebs8_3D_dmy_ldb_fifo2,
  VLDB_POP_ebs8_3D_dmy_ldb_fifo_dmy_ldb_fifo_mxibz_fifo_3d_pop,
  VLDB_POP_fp4_3D_dmy_ldb_fifo_mxfp4_fifo_3d_pop,
  VLDB_POP_fp4_3D_dmy_ldb_fifo_mxfp4z_fifo_3d_pop,
  VLDB_POP_fp6_3D_dmy_ldb_fifo_fp6_fifo_3d_pop,
  VLDB_POP_fp6_3D_dmy_ldb_fifo_fp6z_fifo_3d_pop,
  VLDB_POP_fp6_3D_dmy_ldb_fifo_mxfp6_fifo_3d_pop,
  VLDB_POP_fp6_3D_dmy_ldb_fifo_mxfp6z_fifo_3d_pop,
  VLDB_POP_3D_dmy_ldb_fifo_dmy_ldb_fifo_mxfz_idx_fifo_3d_pop_mI_idx_raw_E6,
  VLDB_POP_3D_dmy_ldb_fifo_dmy_ldb_fifo_mxiz_idx_fifo_3d_pop_mI_idx_raw_E6,
  VLDB_POP_3D_dmy_ldb_fifo_dmy_ldb_fifo_qzf_idx_mI_idx_raw_E6,
  VLDB_POP_3D_dmy_ldb_fifo_dmy_ldb_fifo_qzi_idx_mI_idx_raw_E6,
  VLDB_POP_3D_dmy_ldb_fifo_dmy_ldb_fifo_zf_idx_mI_idx_raw_E6,
  VLDB_POP_3D_dmy_ldb_fifo_dmy_ldb_fifo_zi_idx_mI_idx_raw_E6,
  VLDB_POP_ebs8_3D_dmy_ldb_fifo_dmy_ldb_fifo_mxibz_idx_fifo_3d_pop_mI_idx_raw_E6,
  VLDB_POP_fp4_3D_dmy_ldb_fifo_mxfp4z_idx_fifo_3d_pop_mI_idx_raw_E6,
  VLDB_POP_fp6_3D_dmy_ldb_fifo_fp6z_idx_fifo_3d_pop_mI_idx_raw_E6,
  VLDB_POP_fp6_3D_dmy_ldb_fifo_mxfp6z_idx_fifo_3d_pop_mI_idx_raw_E6] in
    def instr # _split : Split3DInstr<instr, /*opidx=*/9>;

foreach instr = [
  VLDB_POP_3D_dmy_ldb_fifo_dmy_ldb_fifo_mxfz_idx_fifo_3d_pop_mI_idx_pm_E6,
  VLDB_POP_3D_dmy_ldb_fifo_dmy_ldb_fifo_mxiz_idx_fifo_3d_pop_mI_idx_pm_E6,
  VLDB_POP_3D_dmy_ldb_fifo_dmy_ldb_fifo_qzf_idx_mI_idx_pm_E6,
  VLDB_POP_3D_dmy_ldb_fifo_dmy_ldb_fifo_qzi_idx_mI_idx_pm_E6,
  VLDB_POP_3D_dmy_ldb_fifo_dmy_ldb_fifo_zf_idx_mI_idx_pm_E6,
  VLDB_POP_3D_dmy_ldb_fifo_dmy_ldb_fifo_zi_idx_mI_idx_pm_E6,
  VLDB_POP_ebs8_3D_dmy_ldb_fifo_dmy_ldb_fifo_mxibz_idx_fifo_3d_pop_mI_idx_pm_E6,
  VLDB_POP_fp4_3D_dmy_ldb_fifo_mxfp4z_idx_fifo_3d_pop_mI_idx_pm_E6,
  VLDB_POP_fp6_3D_dmy_ldb_fifo_fp6z_idx_fifo_3d_pop_mI_idx_pm_E6,
  VLDB_POP_fp6_3D_dmy_ldb_fifo_mxfp6z_idx_fifo_3d_pop_mI_idx_pm_E6] in
    def instr # _split : Split3DInstr<instr, /*opidx=*/10>;

foreach instr = [
  VLDA_POPX_3D,
  VLDB_POPX_3D] in
    def instr # _split : Split3DInstr<instr, /*opidx=*/11>;

let isMeta = true, hasSideEffects = 0, mayLoad = 0, mayStore = 0 in {
  def DelayedSchedBarrier : Pseudo<(outs), (ins)>;
}

// Pessimistically assume the stack pointer will be clobbered
let Defs = [sp], Uses = [sp],
    hasSideEffects=false, mayLoad=false, mayStore=false in {
  def ADJCALLSTACKUP   : Pseudo<(outs), (ins i32imm:$amt1, i32imm:$amt2)>;
  def ADJCALLSTACKDOWN : Pseudo<(outs), (ins i32imm:$amt1, i32imm:$amt2)>;
}

// Pre-scheduling pseudo instruction for RET
let Uses = [lr],
    hasDelaySlot = 1, isBarrier = 1, isReturn = 1, isTerminator = 1,
    hasSideEffects = false, mayLoad = 0, mayStore = 0 in
def PseudoRET : Pseudo<(outs), (ins)>,
                PreSchedInstExpansion<RET, DelayedSchedBarrier>;

//NOP
let hasSideEffects = 0, mayLoad = 0, mayStore = 0, isSlotNOP = true in {
  def NOP : AIE4_nop_nop_inst_nop<(outs), (ins), "nop">;
}

let hasNoSchedulingInfo = true, hasSideEffects = true, mayLoad = false, mayStore = false, isConvergent = true, isMeta = true in {
  def SCHED_BARRIER : Pseudo<(outs), (ins)>;
}


// Pre-scheduling pseudo instructions for calls.
let Defs = [lr],
    hasDelaySlot = true, isCall = true, isTerminator = false,
    hasSideEffects = true, mayLoad = false, mayStore = false  in {
  def PseudoJL : Pseudo<(outs), (ins cpmaddr:$cpmaddr)>,
      PreSchedInstExpansion<JL_lng_jump_link_imm, DelayedSchedBarrier>;
  def PseudoJL_IND : Pseudo<(outs), (ins eP:$mPm)>,
      PreSchedInstExpansion<JL_alumv_or_jump_link_ind, DelayedSchedBarrier>;
}

// Loop related Pseudos
// JNZD loops
let hasSideEffects = 0, mayLoad = 0, mayStore = 0, Defs = [srCarry],
    isNotDuplicable = 1 in
def LoopDec :
    Pseudo<(outs eR:$dst), (ins eR:$src), "loop_dec", "${dst}, ${src}">;

let hasSideEffects = 0,  mayLoad = 0, mayStore = 0, isBranch = 1, isIndirectBranch = 1, isTerminator = true in
def LoopJNZ :
    Pseudo<(outs), (ins eR:$tc, eP:$target), "loop_jnz", "${tc}, ${target}">;

// PC-relative counterpart of LoopJNZ. The loop header stays a branch target
// operand instead of being materialized into a pointer register, which keeps
// that register free for the duration of the loop.
let hasSideEffects = 0, mayLoad = 0, mayStore = 0, isBranch = 1, isTerminator = true,
    isNotDuplicable = 1 in
def LoopJNZ_imm :
    Pseudo<(outs), (ins eR:$tc, cpmaddr:$target), "loop_jnz_imm", "${tc}, ${target}">;

// Zero overhead loops
let hasSideEffects = true, mayLoad = false, mayStore = false,
    isNotDuplicable = true in {
  def LoopStart : Pseudo<(outs), (ins eR:$src, c7s:$adj), "loop_start", "${src}, ${adj}">;

  // PseudoLoopEnd represents the terminator of a ZOL. You can view it as a
  // conditional branch to the loop body. We make this a meta instruction,
  // since it doesn't need to be emitted itself, it only carries info for
  // its predecessor bundle
  let isBranch = true,  isTerminator = true, isMeta = true in
    def PseudoLoopEnd : Pseudo<(outs), (ins cpmaddr:$lastInstr, cpmaddr:$target),
      "pseudo_loop_end", "${lastInstr}, ${target}">;
}

// Pseudo Copy
// Target specific impl. of isCopyInstrImp causes the MOVE to be deleted, the Pseudo is
// kind of work around so that its not deleted
let Itinerary = II_MOV_alu_mv_mv_mv_scl, hasSideEffects = 0,  mayLoad = 0, mayStore = 0 in {
  def PseudoMove :
      Pseudo<(outs OP_mMvSclDst:$mMvSclDst), (ins OP_mMvSclSrc:$mMvSclSrc), "copy","$mMvSclDst, $mMvSclSrc">;
}

// Pseudo instructions for branches.
let hasDelaySlot = true, isBranch = true, isTerminator = true,
    hasSideEffects = false, mayLoad = false, mayStore = false in {
  def PseudoJZ : Pseudo<(outs), (ins eR:$mRx, cpmaddr:$cpmaddr)>,
      PreSchedInstExpansion<JZ_lng_jumpc_imm, DelayedSchedBarrier>;
  def PseudoJNZ : Pseudo<(outs), (ins eR:$mRx, cpmaddr:$cpmaddr)>,
      PreSchedInstExpansion<JNZ_lng_jumpc_imm, DelayedSchedBarrier>;

  let isIndirectBranch = true, Defs = [srCarry] in
  def PseudoJNZD : Pseudo<(outs eR:$mRx), (ins eR:$mRx0, eP:$mPm)>,
      PreSchedInstExpansion<JNZD_alumv_or_jumpc_decr_ind, DelayedSchedBarrier>;

  let Defs = [srCarry] in
  def PseudoJNZD_imm : Pseudo<(outs eR:$mRx), (ins eR:$mRx0, cpmaddr:$cpmaddr)>,
      PreSchedInstExpansion<JNZD_lng, DelayedSchedBarrier>;

  let isBarrier = true in {
    def PseudoJ_jump_imm : Pseudo<(outs), (ins cpmaddr:$cpmaddr)>,
        PreSchedInstExpansion<J_lng_jump_imm, DelayedSchedBarrier>;
    def PseudoJ_jump_ind : Pseudo<(outs), (ins eP:$mPm)>,
        PreSchedInstExpansion<J_alumv_or_jump_ind, DelayedSchedBarrier>;
  }

  let isCall = true, isReturn = true in {
    def PseudoJ_TCO_jump_imm : Pseudo<(outs), (ins cpmaddr:$cpmaddr)>,
        PreSchedInstExpansion<J_lng_jump_imm, DelayedSchedBarrier>;
    def PseudoJ_TCO_jump_ind : Pseudo<(outs), (ins eP_TC:$mPm)>,
        PreSchedInstExpansion<J_alumv_or_jump_ind, DelayedSchedBarrier>;
  }
}

let isMeta = true, hasSideEffects = 0, mayLoad = 0, mayStore = 0 in {
  def CYCLE_SEPARATOR : Pseudo<(outs), (ins)>;
}

let hasSideEffects = 0, Uses = [sp] in {
let mayLoad = false, mayStore = true in {
// Although it is ideal to avoid the use of ST_R_SPILL and LDA_R_SPILL,
// these instructions are included to simplify handling in certain
// scenarios. For example, they help eliminate the need for custom handling
// in places like eliminateFrameIndex. By including these instructions, we
// can streamline the code and improve readability.
def ST_R_SPILL : Pseudo<(outs ), (ins mSclSt:$src, c12n_step4:$imm), "st_r_spill", "$src, [sp, $imm]">;
def ST_L_SPILL : Pseudo<(outs ), (ins eL:$src, c13n_step8:$imm), "st_l_spill", "$src, [sp, $imm]">;
def VST_W_SPILL : Pseudo<(outs ), (ins VEC256:$src, c15n_step32:$imm), "vst_w_spill", "${src}, [sp, $imm]">;
def VST_X_SPILL : Pseudo<(outs ), (ins VEC512:$src, c16n_step64:$imm), "vst_x_spill", "${src}, [sp, $imm]">;
def VST_Y_SPILL : Pseudo<(outs ), (ins VEC1024:$src, c17n_step128:$imm), "vst_y_spill", "${src}, [sp, $imm]">;
def VST_CM_SPILL : Pseudo<(outs ), (ins ACC1024:$src, c17n_step128:$imm), "vst_cm_spill", "${src}, [sp, $imm]">;
def VST_1024_COMPOSED_REG_SPILL : Pseudo<(outs ), (ins spill_vec1024_to_composite:$src, c17n_step128:$imm), "vst_1024_composed_reg_spill", "${src}, [sp, $imm]">;
def VST_DM_SPILL : Pseudo<(outs ), (ins ACC2048:$src, c17n_step128:$imm), "vst_dm_spill", "${src}, [sp, $imm]">;
def ST_D_SPILL : Pseudo<(outs ), (ins eD:$src, c12n_step4:$imm), "st_d_spill", "$src, [sp, $imm]">;
def ST_DS_SPILL : Pseudo<(outs ), (ins eDS:$src, c12n_step4:$imm), "st_ds_spill", "$src, [sp, $imm]">;
def VST_ACC65536_SPILL : Pseudo<(outs ), (ins ACC65536:$src, c17n_step128:$imm), "vst_acc65536_spill", "$src, [sp, $imm]">;
def VST_ACC32768_SPILL : Pseudo<(outs ), (ins ACC32768:$src, c17n_step128:$imm), "vst_acc32768_spill", "$src, [sp, $imm]">;
// srFifo*_wd cannot be stored directly; $wd_tmp is the GPR it is bounced
// through. The full composite is an implicit use of the pseudo.
let Constraints = "@earlyclobber $wd_tmp" in
def VST_PLFR_SPILL : Pseudo<(outs mRm:$wd_tmp), (ins VEC1024:$fifo_lo, VEC1024:$fifo_hi, mSclSt:$avail, mSclSt:$ptr, c17n_step128:$imm), "vst_plfr_spill", "$wd_tmp, $fifo_lo, $fifo_hi, $avail, $ptr, [sp, $imm]">;
// The MXI registers are spilled in 288-bit units, each occupying a 64-byte
// slice of the spill slot. The 1152-bit Y and 576-bit X pseudos are expanded
// down that sub-register hierarchy until only W spills remain.
def VST_MXI_Y_SPILL : Pseudo<(outs ), (ins eMXI_Ys:$src, c16n_step64:$imm), "vst_mxi_y_spill", "${src}, [sp, $imm]">;
def VST_MXI_X_SPILL : Pseudo<(outs ), (ins mMXI_Xss:$src, c16n_step64:$imm), "vst_mxi_x_spill", "${src}, [sp, $imm]">;
def VST_MXI_W_SPILL : Pseudo<(outs ), (ins mMXI_Wss:$src, c16n_step64:$imm), "vst_mxi_w_spill", "${src}, [sp, $imm]">;
}

let mayLoad = true, mayStore = false in {
def LDA_R_SPILL : Pseudo<(outs mLdaScl:$dst), (ins c12n_step4:$imm), "lda_r_spill", "$dst, [sp, $imm]">;
def LDA_L_SPILL : Pseudo<(outs eL:$dst), (ins c13n_step8:$imm), "lda_l_spill", "$dst, [sp, $imm]">;
def VLDA_W_SPILL : Pseudo<(outs VEC256:$dst), (ins c15n_step32:$imm), "vlda_w_spill", "${dst}, [sp, $imm]">;
def VLDA_X_SPILL : Pseudo<(outs VEC512:$dst), (ins c16n_step64:$imm), "vlda_x_spill", "${dst}, [sp, $imm]">;
def VLDA_Y_SPILL : Pseudo<(outs VEC1024:$dst), (ins c17n_step128:$imm), "vlda_y_spill", "${dst}, [sp, $imm]">;
def VLDA_CM_SPILL : Pseudo<(outs ACC1024:$dst), (ins c17n_step128:$imm), "vlda_cm_spill", "${dst}, [sp, $imm]">;
def VLDA_1024_COMPOSED_REG_SPILL : Pseudo<(outs spill_vec1024_to_composite:$dst), (ins c17n_step128:$imm), "vlda_1024_composed_reg_spill", "${dst}, [sp, $imm]">;
def VLDA_DM_SPILL : Pseudo<(outs ACC2048:$dst), (ins c17n_step128:$imm), "vlda_dm_spill", "${dst}, [sp, $imm]">;
def LDA_D_SPILL : Pseudo<(outs eD:$dst), (ins c12n_step4:$imm), "lda_d_spill", "${dst}, [sp, $imm]">;
def LDA_DS_SPILL : Pseudo<(outs eDS:$dst), (ins c12n_step4:$imm), "lda_ds_spill", "${dst}, [sp, $imm]">;
def VLDA_ACC65536_SPILL : Pseudo<(outs ACC65536:$dst), (ins c17n_step128:$imm), "vlda_acc65536_spill", "${dst}, [sp, $imm]">;
def VLDA_ACC32768_SPILL : Pseudo<(outs ACC32768:$dst), (ins c17n_step128:$imm), "vlda_acc32768_spill", "${dst}, [sp, $imm]">;
def VLDA_PLFR_SPILL : Pseudo<(outs VEC1024:$fifo_lo, VEC1024:$fifo_hi, ePSRFLdF:$plfr), (ins c17n_step128:$imm), "vlda_plfr_spill", "$fifo_lo, $fifo_hi, $plfr, [sp, $imm]">;
def VLDA_MXI_Y_SPILL : Pseudo<(outs eMXI_Ys:$dst), (ins c16n_step64:$imm), "vlda_mxi_y_spill", "${dst}, [sp, $imm]">;
def VLDA_MXI_X_SPILL : Pseudo<(outs mMXI_Xss:$dst), (ins c16n_step64:$imm), "vlda_mxi_x_spill", "${dst}, [sp, $imm]">;
def VLDA_MXI_W_SPILL : Pseudo<(outs mMXI_Wss:$dst), (ins c16n_step64:$imm), "vlda_mxi_w_spill", "${dst}, [sp, $imm]">;
}
}

include "aie4/AIE4InstrPatterns.td"
