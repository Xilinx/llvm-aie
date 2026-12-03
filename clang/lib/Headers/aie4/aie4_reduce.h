//===- aie4_reduce.h --------------------------------------------*- C++ -*-===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2025-2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//

#ifndef __AIE4_REDUCE_H__
#define __AIE4_REDUCE_H__

INTRINSIC(int) extract_element(v32int32 v, int idx) { return v[idx]; }
INTRINSIC(v32int32) insert_element(v32int32 v, int idx, int b) {
  v[idx] = b;
  return v;
}
INTRINSIC(int) extract_element(v32acc32 v, int idx) {
  return extract_element((v32int32)v, idx);
}
INTRINSIC(v32acc32) insert_element(v32acc32 v, int idx, int b) {
  return insert_element((v32int32)v, idx, b);
}
INTRINSIC(long long) extract_element(v16acc64 v, int idx) {
  return ((v16int64)v)[idx];
}
INTRINSIC(v16acc64) insert_element(v16acc64 v, int idx, long long b) {
  v16int64 tmp = v;
  tmp[idx] = b;
  return tmp;
}
INTRINSIC(v32int32) upd_elem(v32int32 v, int idx, int b) {
  return insert_element(v, idx, b);
}
INTRINSIC(v32acc32) upd_elem(v32acc32 v, int idx, int b) {
  return insert_element(v, idx, b);
}
INTRINSIC(v16acc64) upd_elem(v16acc64 v, int idx, int b) {
  return insert_element(v, idx, (long long)b);
}
INTRINSIC(int) ext_elem(v32int32 v, int idx) { return extract_element(v, idx); }
INTRINSIC(int) ext_elem(v32acc32 v, int idx) { return extract_element(v, idx); }
INTRINSIC(long long) ext_elem(v16acc64 v, int idx) {
  return extract_element(v, idx);
}

// min/max/add reduce
#define MIN_MAX_ADD_REDUCE(PREFIX)                                             \
  INTRINSIC(int) PREFIX##_reduce(v32int32 val) {                               \
    return __builtin_aie4_##PREFIX##_reduce_I1024(val, 0);                     \
  }                                                                            \
  INTRINSIC(int) PREFIX##_reduce(v32int32 val, int scl) {                      \
    return __builtin_aie4_##PREFIX##_reduce_I1024(val, scl);                   \
  }                                                                            \
  INTRINSIC(float) PREFIX##_reduce(v32float val) {                             \
    return __builtin_aie4_##PREFIX##_reduce_FP1024(val);                       \
  }                                                                            \
  INTRINSIC(float) PREFIX##_reduce(v32float val, float scl) {                  \
    return __builtin_aie4_##PREFIX##_reduce_FP1024_scl(val, scl);              \
  }

MIN_MAX_ADD_REDUCE(min)
MIN_MAX_ADD_REDUCE(max)
MIN_MAX_ADD_REDUCE(add)
#undef MIN_MAX_ADD_REDUCE

// abs min/max reduce
#define ABS_MIN_MAX_REDUCE(MINMAX)                                             \
  INTRINSIC(unsigned int) abs_##MINMAX##_reduce(v32int32 val) {                \
    return __builtin_aie4_abs_##MINMAX##_reduce_I1024(val, 0);                 \
  }                                                                            \
  INTRINSIC(unsigned int)                                                      \
  abs_##MINMAX##_reduce(v32int32 val, unsigned int scl) {                      \
    return __builtin_aie4_abs_##MINMAX##_reduce_I1024(val, scl);               \
  }                                                                            \
  INTRINSIC(float) abs_##MINMAX##_reduce(v32float val) {                       \
    return __builtin_aie4_abs_##MINMAX##_reduce_FP1024(val);                   \
  }                                                                            \
  INTRINSIC(float) abs_##MINMAX##_reduce(v32float val, float scl) {            \
    return __builtin_aie4_abs_##MINMAX##_reduce_FP1024_scl(val, scl);          \
  }

ABS_MIN_MAX_REDUCE(min)
ABS_MIN_MAX_REDUCE(max)
#undef ABS_MIN_MAX_REDUCE

// arg min/max
#define ARG_MIN_MAX(SUFFIX)                                                    \
  INTRINSIC(int) arg_##SUFFIX(v32int32 val) {                                  \
    return __builtin_aie4_arg_##SUFFIX##_I1024(val);                           \
  }                                                                            \
  INTRINSIC(int) arg_##SUFFIX(v32float val) {                                  \
    return __builtin_aie4_arg_##SUFFIX##_FP1024(val);                          \
  }

ARG_MIN_MAX(min)
ARG_MIN_MAX(max)
#undef ARG_MIN_MAX

#endif // __AIE4_REDUCE_H__
