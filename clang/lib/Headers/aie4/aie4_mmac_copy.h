//===-------------------- AIEngine AIE4 intrinsics -----------------------===
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2025 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//
#ifndef __AIE4_MMAC_COPY_H__
#define __AIE4_MMAC_COPY_H__

INTRINSIC(void) staging_to_matrix_m64x64int8() {
  __builtin_aie4_staging_to_matrix_I32768();
}
INTRINSIC(void) staging_to_matrix_m64x64uint8() {
  __builtin_aie4_staging_to_matrix_I32768();
}

#ifdef ME_HAS_BF16_MMAC
INTRINSIC(void) staging_to_matrix_m32x64bfloat16() {
  __builtin_aie4_staging_to_matrix_I32768();
}
#endif

#ifdef ME_HAS_I4
INTRINSIC(void) staging_to_matrix_m128x64int4() {
  __builtin_aie4_staging_to_matrix_I4_I32768();
}
INTRINSIC(void) staging_to_matrix_m128x64uint4() {
  __builtin_aie4_staging_to_matrix_I4_I32768();
}
#endif

INTRINSIC(void) staging_to_matrix_m64x64float8() {
  __builtin_aie4_staging_to_matrix_FP32768();
}

#ifdef ME_HAS_MX_OCP
INTRINSIC(void) staging_to_matrix_m64x64mxint8_ebs32() {
  __builtin_aie4_staging_to_matrix_MXINT8();
}
INTRINSIC(void) staging_to_matrix_m64x64mxint8_ebs16() {
  __builtin_aie4_staging_to_matrix_MXINT8();
}
INTRINSIC(void) staging_to_matrix_m64x64mxint8_ebs8() {
  __builtin_aie4_staging_to_matrix_MXINT8();
}
INTRINSIC(void) staging_to_matrix_m64x64mxint8() {
  __builtin_aie4_staging_to_matrix_MXINT8();
}
INTRINSIC(void) staging_to_matrix_m64x64bfp16() {
  __builtin_aie4_staging_to_matrix_MXINT8();
}
INTRINSIC(void) staging_to_matrix_m64x64mxfp8() {
  __builtin_aie4_staging_to_matrix_MXFP8();
}
#endif

INTRINSIC(void) staging_to_matrix_m128x64int8_sparse() {
  __builtin_aie4_staging_to_matrix_sparse_I38912();
}
INTRINSIC(void) staging_to_matrix_m128x64float8_sparse() {
  __builtin_aie4_staging_to_matrix_sparse_FP43008();
}
INTRINSIC(void) staging_to_matrix_v64sparsity_t() {
  __builtin_aie4_staging_to_matrix_sparse_6144();
}

#ifdef ME_HAS_MX6
INTRINSIC(void) staging_to_matrix_m128x64mx6() {
  __builtin_aie4_staging_to_matrix_MX6();
}
INTRINSIC(void) staging_to_matrix_m128x64mx6b() {
  __builtin_aie4_staging_to_matrix_MX6();
}

INTRINSIC(void) staging_to_matrix_m256x64mx6b_sparse() {
  __builtin_aie4_staging_to_matrix_sparse_MX6_61440();
}
#endif
#endif // __AIE4_MMAC_COPY_H__
