//===-------------------- AIEngine AIE4 intrinsics --------------------------===
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2025 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//

#ifndef __AIE4_FLOAT_TO_INT_H__
#define __AIE4_FLOAT_TO_INT_H__

typedef unsigned int crsat_t;
typedef unsigned int crrnd_t;

// accfloat and float share the same backend representation
#define VCONV_SUFFIX_v32float v32float
#define VCONV_SUFFIX_v32accfloat v32float
#define VCONV_SUFFIX_v16float v16float
#define VCONV_SUFFIX_v16accfloat v16float
#define VCONV_SUFFIX_v64float16 v64float16
#define VCONV_SUFFIX_v32float16 v32float16
#define VCONV_SUFFIX_v64bfloat16 v64bfloat16
#define VCONV_SUFFIX_v32bfloat16 v32bfloat16

#define VCONV_BUILTIN_PASTE(L, W, SUFFIX)                                      \
  __builtin_aie4_##SUFFIX##_to_v##L##int##W
#define VCONV_BUILTIN_EXPAND(L, W, SUFFIX) VCONV_BUILTIN_PASTE(L, W, SUFFIX)
#define VCONV_BUILTIN(L, W, T) VCONV_BUILTIN_EXPAND(L, W, VCONV_SUFFIX_##T)

// T: a type, L: number of lanes, W: return type width
#define FLT_TO_INT(T, L, W)                                                    \
  INTRINSIC(v##L##int##W) to_v##L##int##W(T a, int scale, int sign) {          \
    return VCONV_BUILTIN(L, W, T)(a, scale, sign);                             \
  }                                                                            \
  INTRINSIC(v##L##uint##W) to_v##L##uint##W(T a, int scale) {                  \
    return VCONV_BUILTIN(L, W, T)(a, scale, __SIGN_UNSIGNED);                  \
  }                                                                            \
  INTRINSIC(v##L##int##W) to_v##L##int##W(T a, int scale) {                    \
    return VCONV_BUILTIN(L, W, T)(a, scale, __SIGN_SIGNED);                    \
  }                                                                            \
  INTRINSIC(v##L##uint##W) to_v##L##uint##W(T a) {                             \
    return VCONV_BUILTIN(L, W, T)(a, 0, __SIGN_UNSIGNED);                      \
  }                                                                            \
  INTRINSIC(v##L##int##W) to_v##L##int##W(T a) {                               \
    return VCONV_BUILTIN(L, W, T)(a, 0, __SIGN_SIGNED);                        \
  }                                                                            \
  INTRINSIC(v##L##int##W)                                                      \
  to_v##L##int##W##_conf(T a, int scale, int sign, crrnd_t rnd, crsat_t sat) { \
    crrnd_t prev_rnd = get_rnd();                                              \
    crsat_t prev_sat = get_sat();                                              \
    set_rnd(rnd);                                                              \
    set_satmode(sat);                                                          \
    v##L##int##W r = VCONV_BUILTIN(L, W, T)(a, scale, sign);                   \
    set_rnd(prev_rnd);                                                         \
    set_satmode(prev_sat);                                                     \
    return r;                                                                  \
  }                                                                            \
  INTRINSIC(v##L##uint##W)                                                     \
  to_v##L##uint##W##_conf(T a, int scale, crrnd_t rnd, crsat_t sat) {          \
    crrnd_t prev_rnd = get_rnd();                                              \
    crsat_t prev_sat = get_sat();                                              \
    set_rnd(rnd);                                                              \
    set_satmode(sat);                                                          \
    v##L##uint##W r = VCONV_BUILTIN(L, W, T)(a, scale, __SIGN_UNSIGNED);       \
    set_rnd(prev_rnd);                                                         \
    set_satmode(prev_sat);                                                     \
    return r;                                                                  \
  }                                                                            \
  INTRINSIC(v##L##int##W)                                                      \
  to_v##L##int##W##_conf(T a, int scale, crrnd_t rnd, crsat_t sat) {           \
    crrnd_t prev_rnd = get_rnd();                                              \
    crsat_t prev_sat = get_sat();                                              \
    set_rnd(rnd);                                                              \
    set_satmode(sat);                                                          \
    v##L##int##W r = VCONV_BUILTIN(L, W, T)(a, scale, __SIGN_SIGNED);          \
    set_rnd(prev_rnd);                                                         \
    set_satmode(prev_sat);                                                     \
    return r;                                                                  \
  }                                                                            \
  INTRINSIC(v##L##uint##W)                                                     \
  to_v##L##uint##W##_conf(T a, crrnd_t rnd, crsat_t sat) {                     \
    crrnd_t prev_rnd = get_rnd();                                              \
    crsat_t prev_sat = get_sat();                                              \
    set_rnd(rnd);                                                              \
    set_satmode(sat);                                                          \
    v##L##uint##W r = VCONV_BUILTIN(L, W, T)(a, 0, __SIGN_UNSIGNED);           \
    set_rnd(prev_rnd);                                                         \
    set_satmode(prev_sat);                                                     \
    return r;                                                                  \
  }                                                                            \
  INTRINSIC(v##L##int##W)                                                      \
  to_v##L##int##W##_conf(T a, crrnd_t rnd, crsat_t sat) {                      \
    crrnd_t prev_rnd = get_rnd();                                              \
    crsat_t prev_sat = get_sat();                                              \
    set_rnd(rnd);                                                              \
    set_satmode(sat);                                                          \
    v##L##int##W r = VCONV_BUILTIN(L, W, T)(a, 0, __SIGN_SIGNED);              \
    set_rnd(prev_rnd);                                                         \
    set_satmode(prev_sat);                                                     \
    return r;                                                                  \
  }

// v32float -> int32/16/8/4
FLT_TO_INT(v32float, 32, 32)
FLT_TO_INT(v32float, 32, 16)
FLT_TO_INT(v32float, 32, 8)
FLT_TO_INT(v32float, 32, 4)

// v32accfloat -> int32/16/8/4
FLT_TO_INT(v32accfloat, 32, 32)
FLT_TO_INT(v32accfloat, 32, 16)
FLT_TO_INT(v32accfloat, 32, 8)
FLT_TO_INT(v32accfloat, 32, 4)

// v16float -> int32/16
FLT_TO_INT(v16float, 16, 32)
FLT_TO_INT(v16float, 16, 16)

// v16accfloat -> int32/16
FLT_TO_INT(v16accfloat, 16, 32)
FLT_TO_INT(v16accfloat, 16, 16)

// v64float16 -> int16/8/4
FLT_TO_INT(v64float16, 64, 16)
FLT_TO_INT(v64float16, 64, 8)
FLT_TO_INT(v64float16, 64, 4)

// v32float16 -> int16
FLT_TO_INT(v32float16, 32, 16)

// v64bfloat16 -> int16/8/4
FLT_TO_INT(v64bfloat16, 64, 16)
FLT_TO_INT(v64bfloat16, 64, 8)
FLT_TO_INT(v64bfloat16, 64, 4)

// v32bfloat16 -> int16
FLT_TO_INT(v32bfloat16, 32, 16)

#undef FLT_TO_INT
#undef VCONV_BUILTIN
#undef VCONV_BUILTIN_EXPAND
#undef VCONV_BUILTIN_PASTE
#undef VCONV_SUFFIX_v32float
#undef VCONV_SUFFIX_v32accfloat
#undef VCONV_SUFFIX_v16float
#undef VCONV_SUFFIX_v16accfloat
#undef VCONV_SUFFIX_v64float16
#undef VCONV_SUFFIX_v32float16
#undef VCONV_SUFFIX_v64bfloat16
#undef VCONV_SUFFIX_v32bfloat16

#endif // __AIE4_FLOAT_TO_INT_H__
