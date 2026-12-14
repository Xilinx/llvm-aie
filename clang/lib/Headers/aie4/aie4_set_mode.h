//===-------------------- AIEngine AIE4 intrinsics --------------------------===
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2025 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//

#ifndef AIE4_SET_MODE_H
#define AIE4_SET_MODE_H

//* Automatically generated file, do not edit! *
//
typedef unsigned int crsat_t;

typedef unsigned int crrnd_t;

INTRINSIC(unsigned int) get_satmode() {
  return __builtin_aie4_get_ctrl_reg(crSat);
}
INTRINSIC(void) set_satmode(unsigned int val) {
  __builtin_aie4_set_ctrl_reg(crSat, val);
}
INTRINSIC(void) set_sat() { __builtin_aie4_set_ctrl_reg(crSat, 1); }
INTRINSIC(void) set_symsat() { __builtin_aie4_set_ctrl_reg(crSat, 3); }
INTRINSIC(void) clr_sat() { __builtin_aie4_set_ctrl_reg(crSat, 0); }
INTRINSIC(unsigned int) get_sat() { return __builtin_aie4_get_ctrl_reg(crSat); }
INTRINSIC(unsigned int) get_symsat() {
  return __builtin_aie4_get_ctrl_reg(crSat);
}

INTRINSIC(unsigned int) get_vec_satmode() {
  return __builtin_aie4_get_ctrl_reg(crVecSat);
}
INTRINSIC(void) set_vec_satmode(unsigned int val) {
  __builtin_aie4_set_ctrl_reg(crVecSat, val);
}
INTRINSIC(void) set_vec_sat() { __builtin_aie4_set_ctrl_reg(crVecSat, 1); }
INTRINSIC(void) set_vec_symsat() { __builtin_aie4_set_ctrl_reg(crVecSat, 3); }
INTRINSIC(void) clr_vec_sat() { __builtin_aie4_set_ctrl_reg(crVecSat, 0); }
INTRINSIC(unsigned int) get_vec_sat() {
  return __builtin_aie4_get_ctrl_reg(crVecSat);
}
INTRINSIC(unsigned int) get_vec_symsat() {
  return __builtin_aie4_get_ctrl_reg(crVecSat);
}

INTRINSIC(unsigned int) get_rnd() { return __builtin_aie4_get_ctrl_reg(crRnd); }
INTRINSIC(void) set_rnd(unsigned int val) {
  __builtin_aie4_set_ctrl_reg(crRnd, val);
}
INTRINSIC(unsigned int) get_vec_rnd() {
  return __builtin_aie4_get_ctrl_reg(crVecRnd);
}
INTRINSIC(void) set_vec_rnd(unsigned int val) {
  __builtin_aie4_set_ctrl_reg(crVecRnd, val);
}
INTRINSIC(unsigned int) get_fp_conv_sat_conf() {
  return __builtin_aie4_get_ctrl_reg(crFPConvSat);
}
INTRINSIC(void) set_fp_conv_sat_conf(unsigned int val) {
  __builtin_aie4_set_ctrl_reg(crFPConvSat, val);
}
INTRINSIC(unsigned int) get_fp2bfp_conv_sat_conf() {
  return __builtin_aie4_get_ctrl_reg(crF2BConvSat);
}
INTRINSIC(void) set_fp2bfp_conv_sat_conf(unsigned int val) {
  __builtin_aie4_set_ctrl_reg(crF2BConvSat, val);
}

INTRINSIC(unsigned int) get_fpm_mask() {
  return __builtin_aie4_get_ctrl_reg(crFPMMask);
}
INTRINSIC(void) set_fpm_mask(unsigned int val) {
  __builtin_aie4_set_ctrl_reg(crFPMMask, val);
}
INTRINSIC(unsigned int) get_fpvecmulmac_mask() {
  return __builtin_aie4_get_ctrl_reg(crFPVMask);
}
INTRINSIC(void) set_fpvecmulmac_mask(unsigned int val) {
  __builtin_aie4_set_ctrl_reg(crFPVMask, val);
}

INTRINSIC(unsigned int) get_fp2int_mask() {
  return __builtin_aie4_get_ctrl_reg(crF2Imask);
}
INTRINSIC(void) set_fp2int_mask(unsigned int val) {
  __builtin_aie4_set_ctrl_reg(crF2Imask, val);
}

INTRINSIC(unsigned int) get_fp2bf_mask() {
  return __builtin_aie4_get_ctrl_reg(crF2Fmask);
}
INTRINSIC(void) set_fp2bf_mask(unsigned int val) {
  __builtin_aie4_set_ctrl_reg(crF2Fmask, val);
}

INTRINSIC(unsigned int) get_fp2bfp_mask() {
  return __builtin_aie4_get_ctrl_reg(crF2Bmask);
}
INTRINSIC(void) set_fp2bfp_mask(unsigned int val) {
  __builtin_aie4_set_ctrl_reg(crF2Bmask, val);
}

INTRINSIC(unsigned int) get_nlf_mask() {
  return __builtin_aie4_get_ctrl_reg(crFPNlfMask);
}
INTRINSIC(void) set_nlf_mask(unsigned int val) {
  __builtin_aie4_set_ctrl_reg(crFPNlfMask, val);
}

INTRINSIC(unsigned int) get_fx2fl_mask() {
  return __builtin_aie4_get_ctrl_reg(crFPCnvFx2FlMask);
}
INTRINSIC(void) set_fx2fl_mask(unsigned int val) {
  __builtin_aie4_set_ctrl_reg(crFPCnvFx2FlMask, val);
}

INTRINSIC(unsigned int) get_fl2fx_mask() {
  return __builtin_aie4_get_ctrl_reg(crFPCnvFl2FxMask);
}
INTRINSIC(void) set_fl2fx_mask(unsigned int val) {
  __builtin_aie4_set_ctrl_reg(crFPCnvFl2FxMask, val);
}
INTRINSIC(unsigned int) get_srs_of() {
  return __builtin_aie4_get_status_reg(srSRS_of);
}
INTRINSIC(void) set_srs_of() { __builtin_aie4_set_status_reg(srSRS_of, 1); }
INTRINSIC(void) set_srs_of(unsigned int val) {
  __builtin_aie4_set_status_reg(srSRS_of, val);
}
INTRINSIC(void) clr_srs_of() { __builtin_aie4_set_status_reg(srSRS_of, 0); }

INTRINSIC(unsigned int) get_ups_of() {
  return __builtin_aie4_get_status_reg(srUPS_of);
}
INTRINSIC(void) set_ups_of() { __builtin_aie4_set_status_reg(srUPS_of, 1); }
INTRINSIC(void) set_ups_of(unsigned int val) {
  __builtin_aie4_set_status_reg(srUPS_of, val);
}
INTRINSIC(void) clr_ups_of() { __builtin_aie4_set_status_reg(srUPS_of, 0); }

INTRINSIC(unsigned int) get_fpmulmac_flags() {
  return __builtin_aie4_get_status_reg(srFPMflags);
}
INTRINSIC(void) set_fpmulmac_flags(unsigned int val) {
  __builtin_aie4_set_status_reg(srFPMflags, val);
}
INTRINSIC(unsigned int) get_fpvecmulmac_flags() {
  return __builtin_aie4_get_status_reg(srFPVflags);
}
INTRINSIC(void) set_fpvecmulmac_flags(unsigned int val) {
  __builtin_aie4_set_status_reg(srFPVflags, val);
}
INTRINSIC(unsigned int) get_fp2int_flags() {
  return __builtin_aie4_get_status_reg(srF2Iflags);
}
INTRINSIC(void) set_fp2int_flags(unsigned int val) {
  __builtin_aie4_set_status_reg(srF2Iflags, val);
}
INTRINSIC(unsigned int) get_fpf2f_flags() {
  return __builtin_aie4_get_status_reg(srF2Fflags);
}
INTRINSIC(void) set_fpf2f_flags(unsigned int val) {
  __builtin_aie4_set_status_reg(srF2Fflags, val);
}
INTRINSIC(unsigned int) get_fpf2bfp_flags() {
  return __builtin_aie4_get_status_reg(srF2Bflags);
}
INTRINSIC(void) set_fpf2bfp_flags(unsigned int val) {
  __builtin_aie4_set_status_reg(srF2Bflags, val);
}

INTRINSIC(unsigned int) get_sparse_of() {
  return __builtin_aie4_get_status_reg(srSparse_of);
}
INTRINSIC(void) set_sparse_of() {
  __builtin_aie4_set_status_reg(srSparse_of, 1);
}
INTRINSIC(void) set_sparse_of(unsigned int val) {
  __builtin_aie4_set_status_reg(srSparse_of, val);
}
INTRINSIC(void) clr_sparse_of() {
  __builtin_aie4_set_status_reg(srSparse_of, 0);
}

INTRINSIC(unsigned int) get_fifo_st_of() {
  return __builtin_aie4_get_status_reg(srFifo_of);
}
INTRINSIC(void) set_fifo_st_of() {
  __builtin_aie4_set_status_reg(srFifo_of, 1);
}
INTRINSIC(void) set_fifo_st_of(unsigned int val) {
  __builtin_aie4_set_status_reg(srFifo_of, val);
}
INTRINSIC(void) clr_fifo_st_of() {
  __builtin_aie4_set_status_reg(srFifo_of, 0);
}
INTRINSIC(unsigned int) get_fifo_ld_uf() {
  return __builtin_aie4_get_status_reg(srFifo_uf);
}
INTRINSIC(void) set_fifo_ld_uf() {
  __builtin_aie4_set_status_reg(srFifo_uf, 1);
}
INTRINSIC(void) set_fifo_ld_uf(unsigned int val) {
  __builtin_aie4_set_status_reg(srFifo_uf, val);
}
INTRINSIC(void) clr_fifo_ld_uf() {
  __builtin_aie4_set_status_reg(srFifo_uf, 0);
}

INTRINSIC(unsigned int) get_nlf() {
  return __builtin_aie4_get_status_reg(srFPNlf);
}
INTRINSIC(void) set_nlf(unsigned int val) {
  __builtin_aie4_set_status_reg(srFPNlf, val);
}

INTRINSIC(unsigned int) get_fx2fl() {
  return __builtin_aie4_get_status_reg(srFPCnvFx2Fl);
}
INTRINSIC(void) set_fx2fl(unsigned int val) {
  __builtin_aie4_set_status_reg(srFPCnvFx2Fl, val);
}

INTRINSIC(unsigned int) get_fl2fx() {
  return __builtin_aie4_get_status_reg(srFPCnvFl2Fx);
}
INTRINSIC(void) set_fl2fx(unsigned int val) {
  __builtin_aie4_set_status_reg(srFPCnvFl2Fx, val);
}

INTRINSIC(unsigned int) get_mx6b_error() {
  return __builtin_aie4_get_status_reg(srMX6bError);
}
INTRINSIC(void) set_mx6b_error() {
  __builtin_aie4_set_status_reg(srMX6bError, 1);
}
INTRINSIC(void) set_mx6b_error(unsigned int val) {
  __builtin_aie4_set_status_reg(srMX6bError, val);
}
INTRINSIC(void) clr_mx6b_error() {
  __builtin_aie4_set_status_reg(srMX6bError, 0);
}

#endif // AIE4_SET_MODE_H
