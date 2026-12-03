//===-------------------- AIEngine AIE4 intrinsics -----------------------===
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2025 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//

#ifndef __AIE_MMAC_UPD_EXT_H__
#define __AIE_MMAC_UPD_EXT_H__

// ------------- insert_staging ------------

INTRINSIC(void) insert_staging(v64bfloat16 a, uint5_t i) {
  __builtin_aie4_insert_staging_bf16_I1024(a, i, (int)MMAC_UINT8);
}

INTRINSIC(void) insert_staging(v128float8 a, uint5_t i) {
  __builtin_aie4_insert_staging_fp8_I1024(a.data, i);
}

INTRINSIC(void)
insert_staging(v128int8 a, uint5_t i, int mode) {
  __builtin_aie4_insert_staging_int_I1024(a, i, mode);
}

INTRINSIC(void)
insert_staging(v128uint8 a, uint5_t i, int mode) {
  __builtin_aie4_insert_staging_int_I1024(a, i, mode);
}

INTRINSIC(void)
insert_staging(v128int8 a, uint5_t i) {
  __builtin_aie4_insert_staging_int_I1024(a, i, (int)MMAC_INT8);
}

INTRINSIC(void)
insert_staging(v128uint8 a, uint5_t i) {
  __builtin_aie4_insert_staging_int_I1024(a, i, (int)MMAC_UINT8);
}

#ifdef ME_HAS_I4

INTRINSIC(void)
insert_staging(v256int4 a, uint5_t i, int mode) {
  __builtin_aie4_insert_staging_int_I1024(a, i, mode);
}

INTRINSIC(void)
insert_staging(v256uint4 a, uint5_t i, int mode) {
  __builtin_aie4_insert_staging_int_I1024(a, i, mode);
}

INTRINSIC(void)
insert_staging(v256int4 a, uint5_t i) {
  __builtin_aie4_insert_staging_int_I1024(a, i, (int)MMAC_INT4);
}

INTRINSIC(void)
insert_staging(v256uint4 a, uint5_t i) {
  __builtin_aie4_insert_staging_int_I1024(a, i, (int)MMAC_UINT4);
}

#endif

INTRINSIC(void)
insert_staging_sparsity(v32uint32 *q) {
  __builtin_aie4_insert_staging_sparsity_int32_I1024(q);
}

// ------------- get_ss ------------

INTRINSIC(void)
get_ss_m64x64int8(int idx_ss, int mode) {
  __builtin_aie4_get_ss_m64x64int8(idx_ss, mode);
}

INTRINSIC(void)
get_ss_m64x64int8(int idx_ss) { get_ss_m64x64int8(idx_ss, (int)MMAC_INT8); }

INTRINSIC(void)
get_ss_m64x64uint8(int idx_ss, int mode) {
  __builtin_aie4_get_ss_m64x64int8(idx_ss, mode);
}

INTRINSIC(void)
get_ss_m64x64uint8(int idx_ss) { get_ss_m64x64uint8(idx_ss, (int)MMAC_UINT8); }

#ifdef ME_HAS_I4

INTRINSIC(void)
get_ss_m128x64int4(int idx_ss, int mode) {
  __builtin_aie4_get_ss_m128x64int4(idx_ss, mode);
}

INTRINSIC(void)
get_ss_m128x64int4(int idx_ss) { get_ss_m128x64int4(idx_ss, (int)MMAC_INT4); }

INTRINSIC(void)
get_ss_m128x64uint4(int idx_ss, int mode) {
  __builtin_aie4_get_ss_m128x64int4(idx_ss, mode);
}

INTRINSIC(void)
get_ss_m128x64uint4(int idx_ss) {
  get_ss_m128x64uint4(idx_ss, (int)MMAC_UINT4);
}
#endif

INTRINSIC(void)
get_ss_m64x64float8(int idx_ss) { __builtin_aie4_get_ss_m64x64float8(idx_ss); }

// ------------- load_staging ------------

INTRINSIC(void)
load_staging(v128float8 *z) {
#pragma unroll
  for (int i = 1; i < 32; i++) {
    __builtin_aie4_insert_staging_fp8_I1024(z[i].data, i);
  }
  // Move z[0] load to last stage so that it can be combined with ptr
  // post-increment
  __builtin_aie4_insert_staging_fp8_I1024(z[0].data, 0);
}

INTRINSIC(void)
load_staging(v128int8 *z, int mode) {
#pragma unroll
  for (int i = 1; i < 32; i++) {
    __builtin_aie4_insert_staging_int_I1024(z[i], i, mode);
  }
  // Move z[0] load to last stage so that it can be combined with ptr
  // post-increment
  __builtin_aie4_insert_staging_int_I1024(z[0], 0, mode);
}

INTRINSIC(void)
load_staging(v128uint8 *z, int mode) {
#pragma unroll
  for (int i = 1; i < 32; i++) {
    __builtin_aie4_insert_staging_int_I1024(z[i], i, mode);
  }
  // Move z[0] load to last stage so that it can be combined with ptr
  // post-increment
  __builtin_aie4_insert_staging_int_I1024(z[0], 0, mode);
}

INTRINSIC(void)
load_staging(v128int8 *z) {
#pragma unroll
  for (int i = 1; i < 32; i++) {
    __builtin_aie4_insert_staging_int_I1024(z[i], i, (int)MMAC_INT8);
  }
  // Move z[0] load to last stage so that it can be combined with ptr
  // post-increment
  __builtin_aie4_insert_staging_int_I1024(z[0], 0, (int)MMAC_INT8);
}

INTRINSIC(void)
load_staging(v128uint8 *z) {
#pragma unroll
  for (int i = 1; i < 32; i++) {
    __builtin_aie4_insert_staging_int_I1024(z[i], i, (int)MMAC_UINT8);
  }
  // Move z[0] load to last stage so that it can be combined with ptr
  // post-increment
  __builtin_aie4_insert_staging_int_I1024(z[0], 0, (int)MMAC_UINT8);
}

#ifdef ME_HAS_I4

INTRINSIC(void)
load_staging(v256int4 *z, int mode) {
#pragma unroll
  for (int i = 1; i < 32; i++) {
    __builtin_aie4_insert_staging_int_I1024(z[i], i, mode);
  }
  // Move z[0] load to last stage so that it can be combined with ptr
  // post-increment
  __builtin_aie4_insert_staging_int_I1024(z[0], 0, mode);
}

INTRINSIC(void)
load_staging(v256uint4 *z, int mode) {
#pragma unroll
  for (int i = 1; i < 32; i++) {
    __builtin_aie4_insert_staging_int_I1024(z[i], i, mode);
  }
  // Move z[0] load to last stage so that it can be combined with ptr
  // post-increment
  __builtin_aie4_insert_staging_int_I1024(z[0], 0, mode);
}

INTRINSIC(void)
load_staging(v256int4 *z) {
#pragma unroll
  for (int i = 1; i < 32; i++) {
    __builtin_aie4_insert_staging_int_I1024(z[i], i, (int)MMAC_INT4);
  }
  // Move z[0] load to last stage so that it can be combined with ptr
  // post-increment
  __builtin_aie4_insert_staging_int_I1024(z[0], 0, (int)MMAC_INT4);
}

INTRINSIC(void)
load_staging(v256uint4 *z) {
#pragma unroll
  for (int i = 1; i < 32; i++) {
    __builtin_aie4_insert_staging_int_I1024(z[i], i, (int)MMAC_UINT4);
  }
  // Move z[0] load to last stage so that it can be combined with ptr
  // post-increment
  __builtin_aie4_insert_staging_int_I1024(z[0], 0, (int)MMAC_UINT4);
}

#endif

INTRINSIC(void)
load_staging(v64bfloat16 *z) {
#pragma unroll
  for (int i = 1; i < 32; i++) {
    __builtin_aie4_insert_staging_bf16_I1024(z[i], i, (int)MMAC_UINT8);
  }
  // Move z[0] load to last stage so that it can be combined with ptr
  // post-increment
  __builtin_aie4_insert_staging_bf16_I1024(z[0], 0, (int)MMAC_UINT8);
}

INTRINSIC(void)
load_staging(v128int8 *z, v32uint32 *q) {
  __builtin_aie4_load_staging_int8_int32_I1024(z, q);
}

INTRINSIC(void)
load_staging(v128float8 *z, v32uint32 *q) {
  __builtin_aie4_load_staging_fp8_int32_I1024(z, q);
}

INTRINSIC(void)
load_staging_sparse(v32uint32 *q) {
  __builtin_aie4_load_staging_sparse_int32_I1024(q);
}

#endif // __AIE_MMAC_UPD_EXT_H__
