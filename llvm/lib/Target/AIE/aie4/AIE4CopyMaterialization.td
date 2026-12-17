//===-- AIE4CopyMaterialization.td - AIE4 copy tables -*- tablegen -*-===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//

include "llvm/Target/AIECopyMaterialization.td"

defm COPY_SCL_eR : DirectCopy<eR, eR, MOV_OR_pseudo, 20>;
defm COPY_SCL_AGU : DirectCopy<mAguDst, mAguSrc, MOV_scalar_pseudo, 10>;
defm COPY_SCL : DirectCopy<mMvSclDst, mMvSclSrc, MOV_alu_mv_mv_mv_scl>;

def COPY_eL : CopyRecipe<eL, eL, [CopyAllSubRegs]>;
def COPY_eD : CopyRecipe<eD, eD, [CopyAllSubRegs]>;
def COPY_eDS : CopyRecipe<eDS, eDS, [CopyAllSubRegs]>;
// sub_srwd has no direct move; AIE4InstrInfo::copyPhysReg copies it first,
// bouncing it through the destination's sub_avail.
def COPY_ePSRFLdF : CopyRecipe<ePSRFLdF, ePSRFLdF, [
  CopyThroughSubRegs<[sub_lo_fifo, sub_hi_fifo, sub_ptr, sub_avail],
                     [sub_lo_fifo, sub_hi_fifo, sub_ptr, sub_avail]>
]>;

multiclass RecursiveCopy<RegisterClass dst, RegisterClass src,
    SubRegIndex dstLo, SubRegIndex dstHi, SubRegIndex srcLo, SubRegIndex srcHi> {
  def NAME : CopyRecipe<dst, src, [
    CopyThroughSubRegs<[dstLo, dstHi], [srcLo, srcHi]>
  ]>;
}

defm COPY_ACC2048 : RecursiveCopy<ACC2048, ACC2048,
    sub_1024_acc_lo, sub_1024_acc_hi, sub_1024_acc_lo, sub_1024_acc_hi>;
defm COPY_ACC2048_FIFO2048 : RecursiveCopy<FIFO2048, ACC2048,
    sub_lo_fifo, sub_hi_fifo, sub_1024_acc_lo, sub_1024_acc_hi>;
defm COPY_FIFO2048_ACC2048 : RecursiveCopy<ACC2048, FIFO2048,
    sub_1024_acc_lo, sub_1024_acc_hi, sub_lo_fifo, sub_hi_fifo>;
defm COPY_FIFO2048 : RecursiveCopy<FIFO2048, FIFO2048,
    sub_lo_fifo, sub_hi_fifo, sub_lo_fifo, sub_hi_fifo>;

defm COPY_eI_mRm : DirectCopy<mRm, eI, MOV_alu_mv_mv_mv_r_idx>;
defm COPY_mRm_eI : DirectCopy<eI, mRm, MOV_alu_mv_mv_mv_idx_r>;
defm COPY_eI : DirectCopy<eI, eI, MOV_alu_mv_mv_mv_idx>;
defm COPY_mSCm_mRm : DirectCopy<mRm, mSCm, MOV_alu_mv_mv_mv_r_sc>;
defm COPY_mRm_mSCm : DirectCopy<mSCm, mRm, MOV_alu_mv_mv_mv_sc_r>;

defm COPY_mWm : DirectCopy<mWm, mWm, VMOV_alu_mv_mv_mv_256>;
defm COPY_VEC256_eZEGa : DirectCopy<eZEGa, VEC256, VMOV_alu_mv_mv_mv_w_to_zeg>;

defm COPY_VEC512 : DirectCopy<VEC512, VEC512,
    VMOV_alu_mv_mv_mv_512_mv_512_x_x>;
defm COPY_ACC512 : DirectCopy<ACC512, ACC512,
    VMOV_alu_mv_mv_mv_512_mv_512_bm_bm_imm_mBM_imm>;
defm COPY_VEC512_ACC512 : DirectCopy<ACC512, VEC512,
    VMOV_alu_mv_mv_mv_512_mv_512_bm_x_imm_mBM_imm>;
defm COPY_ACC512_VEC512 : DirectCopy<VEC512, ACC512,
    VMOV_alu_mv_mv_mv_512_mv_512_x_bm_imm_mBM_imm>;

defm COPY_VEC1024 : DirectCopy<VEC1024, VEC1024,
    VMOV_alu_mv_mv_mv_1024_mv_1024_y_fy>;
defm COPY_ACC1024 : DirectCopy<ACC1024, ACC1024,
    VMOV_alu_mv_mv_mv_1024_mv_1024_cm_cm_imm_mCM_imm>;
defm COPY_FIFO1024 : DirectCopy<FIFO1024, FIFO1024,
    VMOV_alu_mv_mv_mv_1024_mv_1024_f_fy>;
defm COPY_VEC1024_ACC1024 : DirectCopy<ACC1024, VEC1024,
    VMOV_alu_mv_mv_mv_1024_mv_1024_cm_fy_imm_mCM_imm>;
defm COPY_ACC1024_VEC1024 : DirectCopy<VEC1024, ACC1024,
    VMOV_alu_mv_mv_mv_1024_mv_1024_y_cm_imm_mCM_imm>;
defm COPY_VEC1024_FIFO1024 : DirectCopy<FIFO1024, VEC1024,
    VMOV_alu_mv_mv_mv_1024_mv_1024_f_fy>;
defm COPY_FIFO1024_VEC1024 : DirectCopy<VEC1024, FIFO1024,
    VMOV_alu_mv_mv_mv_1024_mv_1024_y_fy>;
defm COPY_ACC1024_FIFO1024 : DirectCopy<FIFO1024, ACC1024,
    VMOV_alu_mv_mv_mv_1024_mv_1024_f_cm_imm_mCM_imm>;
defm COPY_FIFO1024_ACC1024 : DirectCopy<ACC1024, FIFO1024,
    VMOV_alu_mv_mv_mv_1024_mv_1024_cm_fy_imm_mCM_imm>;

defm COPY_mMXI_Wsa : DirectCopy<mMXI_Wsa, mMXI_Wsa, VMOV_alu_mv_mv_mv_mxi_w>;
defm COPY_mMXI_Xsm : DirectCopy<mMXI_Xsm, mMXI_Xsm, VMOV_alu_mv_mv_mv_mxi_x>;
defm COPY_eMXI_Ys : DirectCopy<eMXI_Ys, eMXI_Ys, VMOV_alu_mv_mv_mv_mxi_y>;
defm COPY_mMXF_Wsm : DirectCopy<mMXF_Wsm, mMXF_Wsm, VMOV_alu_mv_mv_mv_mxf_w>;
defm COPY_mMXF_Xsm : DirectCopy<mMXF_Xsm, mMXF_Xsm, VMOV_alu_mv_mv_mv_mxf_x>;
defm COPY_eMXF_Ys : DirectCopy<eMXF_Ys, eMXF_Ys, VMOV_alu_mv_mv_mv_mxf_y>;
