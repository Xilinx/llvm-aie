//===- AIE4MultiSlotPseudoInstrInfo.td --------------------*- tablegen -*-===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2024-2026 Advanced Micro Devices, Inc. or its affiliates
//
//===---------------------------------------------------------------------===//

// Define Instructions that can be materialized to different slots using
// MulitSlot_Pseudo.The last parameter to the MulitSlot_Pseudo is
// instruction into which the Multi-Slot Pseudo could be materialize to.
// Priority to Slot/Instruction is based on the sequence in which
// the real instructions are passed

// Pseudo PADD
let mayLoad = false, mayStore = false, hasSideEffects = false, Itinerary = II_PADDA_pstm_nrm_imm in {
  let Constraints = "$ptr = $res" in {
    def PADD_mod_pseudo : MultiSlot_Pseudo< (outs eP:$res), (ins eP:$ptr, eM:$mod),
                          "padd_mod_pseudo", "[$ptr], $mod",
                          [PADDA_pstm_nrm, PADDB_pstm_nrm, PADDS_pstm_nrm] >;
    def PADD_imm_pseudo : MultiSlot_Pseudo< (outs eP:$res), (ins eP:$ptr, c10s_step64:$imm),
                          "padd_imm_pseudo", "[$ptr], $imm",
                          [PADDA_pstm_nrm_imm, PADDB_pstm_nrm_imm, PADDS_pstm_nrm_imm] >;
  }

  let Itinerary = II_PADDB_2D in
  let Constraints = "$ptr_out = $ptr" in {
    def PADD_2D_pseudo : MultiSlot_Pseudo< (outs eP:$ptr_out, eDC:$dc), (ins eP:$ptr, eD:$mod),
                        "padd_2d_pseudo", "[$ptr], $mod", [PADDB_2D, PADDS_2D, PADDA_2D]>, AIE_HasTiedSubregister;
  }

  let Itinerary = II_PADDB_3D in
  let Constraints = "$ptr_out = $ptr" in {
    def PADD_3D_pseudo : MultiSlot_Pseudo< (outs eP:$ptr_out, eDCL:$dcl, eDCH:$dch), (ins eP:$ptr, eDS:$mod),
                        "padd_3d_pseudo", "[$ptr], $mod", [PADDB_3D, PADDS_3D, PADDA_3D]>, AIE_HasTiedSubregister;
  }
}

// Pseudo MOV
let isMoveImm = 1, isReMaterializable = 1, isAsCheapAsAMove = 1, Itinerary = II_MOVX_mvx_cr_r,
    hasSideEffects = false, mayLoad = false, mayStore = false in {

  // To move 11bit imm to R/lc type reg.
  def MOV_RLC_imm11_pseudo : MultiSlot_Pseudo< (outs mAluCg:$dst) , (ins c11s:$i),
      "mov_rlc_imm11_pseudo ", "$dst, $i", [MOVA, MOVX_alu_cg_or, MOV_alu_mv_mv_mv_cg_or, MOVXM_lng_cg]>;
  // To move 11bit imm to P/D type reg.
  def MOV_PD_imm11_pseudo : MultiSlot_Pseudo< (outs mAguDst:$dst) , (ins c11s:$i),
      "mov_pd_imm11_pseudo ", "$dst, $i", [MOVA, MOV_alu_mv_mv_mv_cg_or, MOVXM_lng_cg]>;
  // To move 11bit imm to S type reg.
  def MOV_S_imm11_pseudo : MultiSlot_Pseudo< (outs eS:$dst) , (ins c11s:$i),
      "mov_s_imm11_pseudo ", "$dst, $i", [MOV_alu_mv_mv_mv_cg_or, MOVXM_lng_cg]>;
  // To move 11bit imm to Any type reg. (try to use the above first before using the following)
  def MOV_scalar_imm11_pseudo : MultiSlot_Pseudo< (outs mMvSclDst:$dst) , (ins c11s:$i),
      "mov_scalar_imm11_pseudo ", "$dst, $i", [MOV_alu_mv_mv_mv_cg_or, MOVXM_lng_cg]>;
  // To move 5bit unsigned imm to index register.
  def MOV_IDX_imm5_pseudo : MultiSlot_Pseudo< (outs eI:$dst) , (ins c5u:$i),
      "mov_idx_imm5_pseudo ", "$dst, $i", [MOVS_mv_idx_cg_s, MOVX_mv_idx_cg_x, MOV_alu_mv_mv_mv_idx_cg]>;
}

// Loop-versioning trip-count guard threshold. See AIE2MultiSlotPseudoInstrInfo.td.
let isMoveImm = 1, Itinerary = II_MOVX_mvx_cr_r, hasSideEffects = 1,
    isNotDuplicable = 1, mayLoad = 0, mayStore = 0 in
  def PseudoLoopVersionThreshold
      : MultiSlot_Pseudo<(outs mMvSclDst:$dst), (ins c11s:$i),
                         "pseudo_loop_version_threshold", "$dst, $i",
                         [MOV_alu_mv_mv_mv_cg_or, MOVXM_lng_cg]>;

// Pseudo Scalar MOV. The MOVS register set is a strict subset
let Itinerary = II_MOVS_mvs_agu, hasSideEffects = false, mayLoad = false, mayStore = false in {
  def MOV_scalar_pseudo : MultiSlot_Pseudo< (outs OP_mAguDst:$dst), (ins OP_mAguSrc:$src),
      "MOV_scalar_pseudo", "$dst, $src", [MOV_alu_mv_mv_mv_scl, MOVS_mvs_agu] >;
}

// We use OR to mimic MOV behavior, and not ADD with 0 because ADD uses $srCarry register
let Itinerary = II_MOV_alu_mv_mv_mv_scl, isMoveReg = 1, hasSideEffects = false, mayLoad = false, mayStore = false in {
    def MOV_OR_pseudo : MultiSlot_Pseudo<(outs eR:$mRx), (ins eR:$mRx0),
                                          "mov_scl_pseudo", "$mRx, $mRx0",
                                          [MOV_alu_mv_mv_mv_scl, MOV_OR]>;
}

// Pseudo VLD
let hasSideEffects = false, mayLoad = true, mayStore = false in {
  let Itinerary = II_VLDB_dmw_ldb_idx_imm in {
  def VLD_w_idx_imm_pseudo : MultiSlot_Pseudo< (outs mWa:$dst),
                                                  (ins eP:$ptr, c9s_step32:$imm),
      "vld_w_idx_imm_pseudo", "$dst, [$ptr, #$imm]",
      [VLDB_dmw_ldb_idx_imm, VLDA_dmw_lda_w_ld_idx_imm]>;
  }

  let Itinerary = II_VLDB_dmw_ldb_idx in {
  def VLD_w_idx_pseudo : MultiSlot_Pseudo< (outs OP_mWa:$dst),
                                         (ins eP:$ptr, eDJ:$dj),
      "vld_w_idx_pseudo", "$dst, [$ptr, $dj]",
      [VLDB_dmw_ldb_idx, VLDA_dmw_lda_w_ld_idx]>;
  }

  let Itinerary = II_VLDB_dmx_ldb_x_idx_imm in {
  def VLD_x_idx_imm_pseudo : MultiSlot_Pseudo< (outs mXa:$dst),
                                                  (ins eP:$ptr, c10s_step64:$imm),
      "vld_x_idx_imm_pseudo", "$dst, [$ptr, #$imm]",
      [VLDB_dmx_ldb_x_idx_imm, VLDA_dmx_lda_x_ld_idx_imm]>;
  }

  let Itinerary = II_VLDB_dmx_ldb_x_idx in {
  def VLD_x_idx_pseudo : MultiSlot_Pseudo< (outs OP_mXa:$dst),
                                         (ins eP:$ptr, eDJ:$dj),
      "vld_x_idx_pseudo", "$dst, [$ptr, $dj]",
      [VLDB_dmx_ldb_x_idx, VLDA_dmx_lda_x_ld_idx]>;
  }

 let Itinerary = II_VLDB_dmy_ldb_y_idx_imm in {
  def VLD_y_idx_imm_pseudo : MultiSlot_Pseudo< (outs eY:$dst),
                                                  (ins eP:$ptr, c11s_step128:$imm),
      "vld_y_idx_imm_pseudo", "$dst, [$ptr, #$imm]",
      [VLDB_dmy_ldb_y_idx_imm, VLDA_dmy_lda_y_ld_idx_imm]>;
  }

 let Itinerary = II_VLDB_dmy_ldb_y_idx in {
  def VLD_y_idx_pseudo : MultiSlot_Pseudo< (outs eY:$dst),
                                                  (ins eP:$ptr, eDJ:$dj),
      "vld_y_idx_pseudo", "$dst, [$ptr, $dj]",
      [VLDB_dmy_ldb_y_idx, VLDA_dmy_lda_y_ld_idx]>;
  }

  // Post-increment 256-bit (w) load.
  let Itinerary = II_VLDB_dmw_ldb_pstm_nrm in
  let Constraints = "$ptr_out = $ptr" in {
  def VLD_w_pstm_nrm_pseudo : MultiSlot_Pseudo< (outs mWa:$dst, eP:$ptr_out),
                                          (ins eP:$ptr, eM:$mod),
      "vld_w_pstm_nrm_pseudo", "$dst, [$ptr], $mod",
      [VLDB_dmw_ldb_pstm_nrm, VLDA_dmw_lda_w_ld_pstm_nrm]>;
  }

  let Itinerary = II_VLDB_dmw_ldb_pstm_nrm_imm in
  let Constraints = "$ptr_out = $ptr" in {
  def VLD_w_pstm_nrm_imm_pseudo : MultiSlot_Pseudo< (outs mWa:$dst, eP:$ptr_out),
                                                   (ins eP:$ptr, c9s_step32:$imm),
      "vld_w_pstm_nrm_imm_pseudo", "$dst, [$ptr], #$imm",
      [VLDB_dmw_ldb_pstm_nrm_imm, VLDA_dmw_lda_w_ld_pstm_nrm_imm]>;
  }

  // Post-increment 512-bit (x) load.
  let Itinerary = II_VLDB_dmx_ldb_x_pstm_nrm in
  let Constraints = "$ptr_out = $ptr" in {
  def VLD_x_pstm_nrm_pseudo : MultiSlot_Pseudo< (outs mXa:$dst, eP:$ptr_out),
                                          (ins eP:$ptr, eM:$mod),
      "vld_x_pstm_nrm_pseudo", "$dst, [$ptr], $mod",
      [VLDB_dmx_ldb_x_pstm_nrm, VLDA_dmx_lda_x_ld_pstm_nrm]>;
  }

  let Itinerary = II_VLDB_dmx_ldb_x_pstm_nrm_imm in
  let Constraints = "$ptr_out = $ptr" in {
  def VLD_x_pstm_nrm_imm_pseudo : MultiSlot_Pseudo< (outs mXa:$dst, eP:$ptr_out),
                                                   (ins eP:$ptr, c10s_step64:$imm),
      "vld_x_pstm_nrm_imm_pseudo", "$dst, [$ptr], #$imm",
      [VLDB_dmx_ldb_x_pstm_nrm_imm, VLDA_dmx_lda_x_ld_pstm_nrm_imm]>;
  }

  // Post-increment 1024-bit (y) load.
  let Itinerary = II_VLDB_dmy_ldb_y_pstm_nrm in
  let Constraints = "$ptr_out = $ptr" in {
  def VLD_y_pstm_nrm_pseudo : MultiSlot_Pseudo< (outs eY:$dst, eP:$ptr_out),
                                          (ins eP:$ptr, eM:$mod),
      "vld_y_pstm_nrm_pseudo", "$dst, [$ptr], $mod",
      [VLDB_dmy_ldb_y_pstm_nrm, VLDA_dmy_lda_y_ld_pstm_nrm]>;
  }

  let Itinerary = II_VLDB_dmy_ldb_y_pstm_nrm_imm in
  let Constraints = "$ptr_out = $ptr" in {
  def VLD_y_pstm_nrm_imm_pseudo : MultiSlot_Pseudo< (outs eY:$dst, eP:$ptr_out),
                                                   (ins eP:$ptr, c11s_step128:$imm),
      "vld_y_pstm_nrm_imm_pseudo", "$dst, [$ptr], #$imm",
      [VLDB_dmy_ldb_y_pstm_nrm_imm, VLDA_dmy_lda_y_ld_pstm_nrm_imm]>;
  }

  // 2D 256-bit (w) load.
  let Itinerary = II_VLDB_2D_dmw_ldb in
  let Constraints = "$ptr_out = $ptr" in {
  def VLD_2D_w_pseudo : MultiSlot_Pseudo< (outs mWa:$dst, eP:$ptr_out, eDC:$dc),
                                          (ins eP:$ptr, eD:$mod),
      "vld_2d_w_pseudo", "$dst, [$ptr], $mod",
      [VLDB_2D_dmw_ldb, VLDA_2D_dmw_lda_w]>, AIE_HasTiedSubregister;
  }

  // 2D 512-bit (x) load.
  let Itinerary = II_VLDB_2D_dmx_ldb_x in
  let Constraints = "$ptr_out = $ptr" in {
  def VLD_2D_x_pseudo : MultiSlot_Pseudo< (outs mXa:$dst, eP:$ptr_out, eDC:$dc),
                                                   (ins eP:$ptr, eD:$mod),
      "vld_2d_x_pseudo", "$dst, [$ptr], $mod",
      [VLDB_2D_dmx_ldb_x, VLDA_2D_dmx_lda_x]>, AIE_HasTiedSubregister;
  }

  // 2D 1024-bit (y) VRegBank load.
  let Itinerary = II_VLDB_2D_dmy_ldb_y in
  let Constraints = "$ptr_out = $ptr" in {
  def VLD_2D_y_pseudo : MultiSlot_Pseudo< (outs eY:$dst, eP:$ptr_out, eDC:$dc),
                                                   (ins eP:$ptr, eD:$mod),
      "vld_2d_y_pseudo", "$dst, [$ptr], $mod",
      [VLDB_2D_dmy_ldb_y, VLDA_2D_dmy_lda_y]>, AIE_HasTiedSubregister;
  }

  // 3D 256-bit (w) load.
  let Itinerary = II_VLDB_3D_dmw_ldb in
  let Constraints = "$ptr_out = $ptr" in {
  def VLD_3D_w_pseudo : MultiSlot_Pseudo< (outs mWa:$dst, eP:$ptr_out, eDCL:$dcl, eDCH:$dch),
                                          (ins eP:$ptr, eDS:$mod),
      "vld_3d_w_pseudo", "$dst, [$ptr], $mod",
      [VLDB_3D_dmw_ldb, VLDA_3D_dmw_lda_w]>, AIE_HasTiedSubregister;
  }

  // 3D 512-bit (x) load.
  let Itinerary = II_VLDB_3D_dmx_ldb_x in
  let Constraints = "$ptr_out = $ptr" in {
  def VLD_3D_x_pseudo : MultiSlot_Pseudo< (outs mXa:$dst, eP:$ptr_out, eDCL:$dcl, eDCH:$dch),
                                                   (ins eP:$ptr, eDS:$mod),
      "vld_3d_x_pseudo", "$dst, [$ptr], $mod",
      [VLDB_3D_dmx_ldb_x, VLDA_3D_dmx_lda_x]>, AIE_HasTiedSubregister;
  }

  // 3D 1024-bit (y) VRegBank load.
  let Itinerary = II_VLDB_3D_dmy_ldb_y in
  let Constraints = "$ptr_out = $ptr" in {
  def VLD_3D_y_pseudo : MultiSlot_Pseudo< (outs eY:$dst, eP:$ptr_out, eDCL:$dcl, eDCH:$dch),
                                                   (ins eP:$ptr, eDS:$mod),
      "vld_3d_y_pseudo", "$dst, [$ptr], $mod",
      [VLDB_3D_dmy_ldb_y, VLDA_3D_dmy_lda_y]>, AIE_HasTiedSubregister;
  }
}

// 128-bit variants.
let hasSideEffects = false, mayLoad = true, mayStore = false in {
  let Itinerary = II_VLDB_128_idx in {
  def VLD_128_idx_pseudo : MultiSlot_Pseudo< (outs mWa:$dst),
                                          (ins eP:$ptr, eDJ:$dj),
      "vld_128_idx_pseudo", "$dst, [$ptr, $dj]",
      [VLDB_128_idx, VLDA_128_dmv_lda_w_idx]>;
  }

  let Itinerary = II_VLDB_128_idx_imm in {
  def VLD_128_idx_imm_pseudo : MultiSlot_Pseudo< (outs mWa:$dst),
                                          (ins eP:$ptr, c8s_step16:$imm),
      "vld_128_idx_imm_pseudo", "$dst, [$ptr, #$imm]",
      [VLDB_128_idx_imm, VLDA_128_dmv_lda_w_idx_imm]>;
  }

  let Itinerary = II_VLDB_128_pstm_nrm in
  let Constraints = "$ptr_out = $ptr" in {
  def VLD_128_pstm_nrm_pseudo : MultiSlot_Pseudo< (outs mWa:$dst, eP:$ptr_out),
                                          (ins eP:$ptr, eM:$mod),
      "vld_128_pstm_nrm_pseudo", "$dst, [$ptr], $mod",
      [VLDB_128_pstm_nrm, VLDA_128_dmv_lda_w_pstm_nrm]>;
  }

  let Itinerary = II_VLDB_128_pstm_nrm_imm in
  let Constraints = "$ptr_out = $ptr" in {
  def VLD_128_pstm_nrm_imm_pseudo : MultiSlot_Pseudo< (outs mWa:$dst, eP:$ptr_out),
                                          (ins eP:$ptr, c8s_step16:$imm),
      "vld_128_pstm_nrm_pseudo", "$dst, [$ptr], #$imm",
      [VLDB_128_pstm_nrm_imm, VLDA_128_dmv_lda_w_pstm_nrm_imm]>;
  }

  let Itinerary = II_VLDB_2D_128 in
  let Constraints = "$ptr_out = $ptr" in {
  def VLD_2D_128_pseudo : MultiSlot_Pseudo< (outs mWa:$dst, eP:$ptr_out, eDC:$dc),
                                          (ins eP:$ptr, eD:$mod),
      "vld_2d_128_pseudo", "$dst, [$ptr], $mod",
      [VLDB_2D_128, VLDA_2D_128]>, AIE_HasTiedSubregister;
  }

  let Itinerary = II_VLDB_3D_128 in
  let Constraints = "$ptr_out = $ptr" in {
  def VLD_3D_128_pseudo : MultiSlot_Pseudo< (outs mWa:$dst, eP:$ptr_out, eDCL:$dcl, eDCH:$dch),
                                          (ins eP:$ptr, eDS:$mod),
      "vld_3d_128_pseudo", "$dst, [$ptr], $mod",
      [VLDB_3D_128, VLDA_3D_128]>, AIE_HasTiedSubregister;
  }
}

// mayStore matches the expanded VMOV*_ss instructions: a stream read pops the
// FIFO and must neither be reordered with other reads nor deleted when dead.
let hasSideEffects = false, mayLoad = true, mayStore = true in {
  let Itinerary = II_VMOVX_mv_ss2y in {
  def VMOV_mv_ss2y_pseudo : MultiSlot_Pseudo< (outs eY:$dst), (ins eP:$bss),
      "vmov_mv_ss2y_pseudo", "$dst, ss[$bss]",
      [VMOVB_mv_ssb2scl, VMOVA_mv_ssa2scl, VMOVX_mv_ss2y]>;
  }
}

// FIFO Loads
let hasSideEffects = false, mayLoad = true, mayStore = false in {
  let Itinerary = II_VLDA_FILL_normal_fill in {
  // Fifo normal fill 512-bit.
  def VLD_FILL_512_pseudo : MultiSlot_Pseudo< (outs ePS:$ptr_out, eLdFifoReg:$fifo_reg_out, mRF2a:$pos_out),
                                          (ins ePS:$ptr, eLdFifoReg:$fifo_reg, mRF2a:$pos),
      "vld_fill_512_pseudo", " [$ptr, $fifo_reg, $pos]",
      [VLDB_FILL_normal_fill, VLDA_FILL_normal_fill]>, AIE_HasTiedSubregister;
  }

  // All POP variants define srFifo_uf.
  let Defs = [srFifo_uf] in {
  // Fifo normal pop 512-bit.
  let Itinerary = II_VLDA_POP_dmy_lda_fifo_x_normal_pop in
  {
  def VLD_POP_512_normal_pop_pseudo : MultiSlot_Pseudo< (outs mXa:$dst, ePS:$ptr_out, eLdFifoReg:$fifo_reg_out, mRF2a:$pos_out),
                                          (ins ePS:$ptr, eLdFifoReg:$fifo_reg, mRF2a:$pos),
      "vld_pop_512_normal_pop_pseudo", " $dst, [$ptr, $fifo_reg, $pos]",
      [VLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_x_normal_pop, VLDA_POP_dmy_lda_fifo_x_normal_pop]>, AIE_HasTiedSubregister;
  }

  // Fifo normal pop 1024-bit.
  let Itinerary = II_VLDA_POP_dmy_lda_fifo_y_normal_pop in
  {
  def VLD_POP_1024_normal_pop_pseudo : MultiSlot_Pseudo< (outs eY:$dst, ePS:$ptr_out, eLdFifoReg:$fifo_reg_out, mRF2a:$pos_out),
                                          (ins ePS:$ptr, eLdFifoReg:$fifo_reg, mRF2a:$pos),
      "vld_pop_1024_normal_pop_pseudo", " $dst, [$ptr, $fifo_reg, $pos]",
      [VLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_y_normal_pop, VLDA_POP_dmy_lda_fifo_y_normal_pop]>, AIE_HasTiedSubregister;
  }

  // Fifo 1D variants 512-bit.
  let Itinerary = II_VLDA_POP_dmy_lda_fifo_x_fifo_1d_pop in
  {
  def VLD_POP_512_fifo_1d_pop_pseudo : MultiSlot_Pseudo<(outs mXa:$dst, ePS:$ptr_out, eLdFifoReg:$fifo_reg_out, mRF2a:$pos_out),
                                          (ins ePS:$ptr, eLdFifoReg:$fifo_reg, mRF2a:$pos, eM:$mod),
      "vld_pop_512_fifo_1d_pop_pseudo", " $dst, [$ptr, $fifo_reg, $pos, $mod]",
      [VLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_x_fifo_1d_pop, VLDA_POP_dmy_lda_fifo_x_fifo_1d_pop]>, AIE_HasTiedSubregister;
  }

  // Fifo 1D variants 1024-bit.
  let Itinerary = II_VLDA_POP_dmy_lda_fifo_y_fifo_1d_pop in
  {
  def VLD_POP_1024_fifo_1d_pop_pseudo : MultiSlot_Pseudo<(outs eY:$dst, ePS:$ptr_out, eLdFifoReg:$fifo_reg_out, mRF2a:$pos_out),
                                          (ins ePS:$ptr, eLdFifoReg:$fifo_reg, mRF2a:$pos, eM:$mod),
      "vld_pop_1024_fifo_1d_pop_pseudo", " $dst, [$ptr, $fifo_reg, $pos, $mod]",
      [VLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_y_fifo_1d_pop, VLDA_POP_dmy_lda_fifo_y_fifo_1d_pop]>, AIE_HasTiedSubregister;
  }

  // Fifo 2D variants 512-bit.
  let Itinerary = II_VLDA_POP_2D_dmy_lda_fifo_x in
  {
  def VLD_POP_512_2D_pseudo : MultiSlot_Pseudo<(outs mXa:$dst, ePS:$ptr_out, eLdFifoReg:$fifo_reg_out, mRF2a:$pos_out, eDC:$dc),
                                          (ins ePS:$ptr, eLdFifoReg:$fifo_reg, mRF2a:$pos, eD:$mod),
      "vld_pop_512_2d_pseudo", " $dst, [$ptr, $fifo_reg, $pos, $mod]",
      [VLDB_POP_2D_dmy_ldb_fifo_dmy_ldb_fifo_x, VLDA_POP_2D_dmy_lda_fifo_x]>, AIE_HasTiedSubregister;
  }

  // Fifo 2D variants 1024-bit.
  let Itinerary = II_VLDA_POP_2D_dmy_lda_fifo_y in
  {
  def VLD_POP_1024_2D_pseudo : MultiSlot_Pseudo<(outs eY:$dst, ePS:$ptr_out, eLdFifoReg:$fifo_reg_out, mRF2a:$pos_out, eDC:$dc),
                                          (ins ePS:$ptr, eLdFifoReg:$fifo_reg, mRF2a:$pos, eD:$mod),
      "vld_pop_1024_2d_pseudo", " $dst, [$ptr, $fifo_reg, $pos, $mod]",
      [VLDB_POP_2D_dmy_ldb_fifo_dmy_ldb_fifo_y, VLDA_POP_2D_dmy_lda_fifo_y]>, AIE_HasTiedSubregister;
  }

  // Fifo 3D variants 512-bit.
  let Itinerary = II_VLDA_POP_3D_dmy_lda_fifo_x in
  {
  def VLD_POP_512_3D_pseudo : MultiSlot_Pseudo<(outs mXa:$dst, ePS:$ptr_out, eLdFifoReg:$fifo_reg_out, mRF2a:$pos_out, eDCL:$dcl, eDCH:$dch),
                                          (ins ePS:$ptr, eLdFifoReg:$fifo_reg, mRF2a:$pos, eDS:$mod),
      "vld_pop_512_3d_pseudo", " $dst, [$ptr, $fifo_reg, $pos, $mod]",
      [VLDB_POP_3D_dmy_ldb_fifo_dmy_ldb_fifo_x, VLDA_POP_3D_dmy_lda_fifo_x]>, AIE_HasTiedSubregister;
  }

  // Fifo 3D variants 1024-bit.
  let Itinerary = II_VLDA_POP_3D_dmy_lda_fifo_y in
  {
  def VLD_POP_1024_3D_pseudo : MultiSlot_Pseudo<(outs eY:$dst, ePS:$ptr_out, eLdFifoReg:$fifo_reg_out, mRF2a:$pos_out, eDCL:$dcl, eDCH:$dch),
                                          (ins ePS:$ptr, eLdFifoReg:$fifo_reg, mRF2a:$pos, eDS:$mod),
      "vld_pop_1024_3d_pseudo", " $dst, [$ptr, $fifo_reg, $pos, $mod]",
      [VLDB_POP_3D_dmy_ldb_fifo_dmy_ldb_fifo_y, VLDA_POP_3D_dmy_lda_fifo_y]>, AIE_HasTiedSubregister;
  }
  } // let Defs = [srFifo_uf]

  // FILLX variants
  let Defs = [lfe], Uses = [lfe] in {
  let Itinerary = II_VLDA_FILLX in
  {
  def VLD_FILLX_512_pseudo : MultiSlot_Pseudo< (outs ePS:$ptr_out, eLdFifoReg:$fifo_reg_out, mRF2a:$pos_out),
                                          (ins mR30_fifo_step_e1:$conf_e1, mR30_fifo_step_e7:$conf_e7, ePS:$ptr, eLdFifoReg:$fifo_reg, mRF2a:$pos),
      "vld_fillx_512_pseudo", " [$ptr, $fifo_reg, $pos, r30]",
      [VLDB_FILLX, VLDA_FILLX]>, AIE_HasTiedSubregister;
  }
  } // let Defs = [lfe], Uses = [lfe]

  // POPX variants
  let Defs = [lfe, srFifo_uf], Uses = [lfe] in {
  let Itinerary = II_VLDA_POPX_normal_popx in
  {
  def VLD_POPX_512_pseudo : MultiSlot_Pseudo< (outs mXa:$dst, ePS:$ptr_out, eLdFifoReg:$fifo_reg_out, mRF2a:$pos_out),
                                          (ins mR30_fifo_step_e1:$conf_e1, mR30_fifo_step_e7:$conf_e7, ePS:$ptr, eLdFifoReg:$fifo_reg, mRF2a:$pos),
      "vld_popx_512_pseudo", " $dst, [$ptr, $fifo_reg, $pos, r30]",
      [VLDB_POPX_normal_popx, VLDA_POPX_normal_popx]>, AIE_HasTiedSubregister;
  }

  let Itinerary = II_VLDA_POPX_fifo_1d_popx in
  {
  def VLD_POPX_512_1D_pseudo : MultiSlot_Pseudo< (outs mXa:$dst, ePS:$ptr_out, eLdFifoReg:$fifo_reg_out, mRF2a:$pos_out),
                                          (ins mR30_fifo_step_e1:$conf_e1, mR30_fifo_step_e7:$conf_e7, ePS:$ptr, eLdFifoReg:$fifo_reg, mRF2a:$pos, eM:$mod),
      "vld_popx_512_1d_pseudo", " $dst, [$ptr, $fifo_reg, $pos, r30, $mod]",
      [VLDB_POPX_fifo_1d_popx, VLDA_POPX_fifo_1d_popx]>, AIE_HasTiedSubregister;
  }

  let Itinerary = II_VLDA_POPX_2D in
  {
  def VLD_POPX_512_2D_pseudo : MultiSlot_Pseudo< (outs mXa:$dst, ePS:$ptr_out, eLdFifoReg:$fifo_reg_out, mRF2a:$pos_out, eDC:$dc),
                                          (ins mR30_fifo_step_e1:$conf_e1, mR30_fifo_step_e7:$conf_e7, ePS:$ptr, eLdFifoReg:$fifo_reg, mRF2a:$pos, eD:$mod),
      "vld_popx_512_2d_pseudo", " $dst, [$ptr, $fifo_reg, $pos, r30, $mod]",
      [VLDB_POPX_2D, VLDA_POPX_2D]>, AIE_HasTiedSubregister;
  }

  let Itinerary = II_VLDA_POPX_3D in
  {
  def VLD_POPX_512_3D_pseudo : MultiSlot_Pseudo< (outs mXa:$dst, ePS:$ptr_out, eLdFifoReg:$fifo_reg_out, mRF2a:$pos_out, eDCL:$dcl, eDCH:$dch),
                                          (ins mR30_fifo_step_e1:$conf_e1, mR30_fifo_step_e7:$conf_e7, ePS:$ptr, eLdFifoReg:$fifo_reg, mRF2a:$pos, eDS:$mod),
      "vld_popx_512_3d_pseudo", " $dst, [$ptr, $fifo_reg, $pos, r30, $mod]",
      [VLDB_POPX_3D, VLDA_POPX_3D]>, AIE_HasTiedSubregister;
  }
  } // let Defs = [lfe, srFifo_uf], Uses = [lfe]
}
