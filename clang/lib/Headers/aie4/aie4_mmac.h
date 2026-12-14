//===-------------------- AIEngine AIE4 intrinsics ------------------------===
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2025-2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//

//* Automatically generated file, do not edit! *
//

// single lane - native only

// vectorized GEMM MAC
static inline int aie4_mac_control(int sgn_x, int sgn_y, int bmode, int emode,
                                   int zero_acc) {
  return (emode << 10) // XPND_COL_BCAST, XPND_8x8_8x8, XPND_CONVO_PH0
         | (sgn_x << 9) | (sgn_y << 8) | (bmode << 3) // 0: 4x4, 1: 8x8
         | (zero_acc << 0); // 1: replace accu input with zero
}

static inline int aie4_mac_control(int sgn_x, int sgn_y, int bmode,
                                   int zero_acc) {
  return aie4_mac_control(sgn_x, sgn_y, bmode, 0, zero_acc);
}

#define MMAC_FP_CONF(T, VARIANT)                                               \
  INTRINSIC(v64accfloat) mac_conf(T x, v64accfloat acc, int zero_acc) {        \
    int conf = aie4_mac_control(0, 0, 0, zero_acc);                            \
    EMIT_BODY_MMAC(T, x, v64accfloat, VARIANT)                                 \
  }

#define MMAC_FP(T, VARIANT)                                                    \
  INTRINSIC(v64accfloat) mac(T x, v64accfloat acc) {                           \
    int conf = aie4_mac_control(0, 0, 0, 0);                                   \
    EMIT_BODY_MMAC(T, x, v64accfloat, VARIANT)                                 \
  }

#define MMUL_FP(T, VARIANT)                                                    \
  INTRINSIC(v64accfloat) mul(T x) {                                            \
    int conf = aie4_mac_control(0, 0, 0, 1);                                   \
    EMIT_BODY_MMUL(T, x, v64accfloat, VARIANT)                                 \
  }

#define MMAC_MXINT8_CONF(T, VARIANT)                                           \
  INTRINSIC(v64accfloat) mac_conf(T x, v64accfloat acc, int zero_acc) {        \
    int conf = aie4_mac_control(1, 1, dtype8x8, zero_acc);                     \
    EMIT_BODY_MMAC(T, x, v64accfloat, VARIANT)                                 \
  }

#define MMAC_MXINT8(T, VARIANT)                                                \
  INTRINSIC(v64accfloat) mac(T x, v64accfloat acc) {                           \
    int conf = aie4_mac_control(1, 1, dtype8x8, 0);                            \
    EMIT_BODY_MMAC(T, x, v64accfloat, VARIANT)                                 \
  }

#define MMUL_MXINT8(T, VARIANT)                                                \
  INTRINSIC(v64accfloat) mul(T x) {                                            \
    int conf = aie4_mac_control(1, 1, dtype8x8, 1);                            \
    EMIT_BODY_MMUL(T, x, v64accfloat, VARIANT)                                 \
  }

MMAC_FP_CONF(v64float8, VARIANT_FP8)
MMAC_FP(v64float8, VARIANT_FP8)
MMUL_FP(v64float8, VARIANT_FP8)

MMAC_FP_CONF(v128float8, VARIANT_FP8)
MMAC_FP(v128float8, VARIANT_FP8)
MMUL_FP(v128float8, VARIANT_FP8)

#ifdef ME_HAS_MX_OCP
MMAC_FP_CONF(v64mxfp8, VARIANT_V64MX)
MMAC_FP(v64mxfp8, VARIANT_V64MX)
MMUL_FP(v64mxfp8, VARIANT_V64MX)
#endif
#undef MMAC_FP_CONF
#undef MMAC_FP
#undef MMUL_FP

#ifdef ME_HAS_MX_OCP
MMAC_MXINT8_CONF(v64mxint8_ebs32, VARIANT_V64MX)
MMAC_MXINT8_CONF(v64mxint8_ebs16, VARIANT_V64MX)
MMAC_MXINT8_CONF(v64mxint8_ebs8, VARIANT_V64MX)
MMAC_MXINT8(v64mxint8_ebs32, VARIANT_V64MX)
MMAC_MXINT8(v64mxint8_ebs16, VARIANT_V64MX)
MMAC_MXINT8(v64mxint8_ebs8, VARIANT_V64MX)
MMUL_MXINT8(v64mxint8_ebs32, VARIANT_V64MX)
MMUL_MXINT8(v64mxint8_ebs16, VARIANT_V64MX)
MMUL_MXINT8(v64mxint8_ebs8, VARIANT_V64MX)
#endif
#undef MMAC_MXINT8_CONF
#undef MMAC_MXINT8
#undef MMUL_MXINT8

#ifdef ME_HAS_I4
INTRINSIC(v64acc32) mac_conf_uu(v128uint4 x, v64acc32 acc, int zero_acc) {
  int conf = aie4_mac_control(0, 0, dtype4x4, zero_acc);
  EMIT_BODY_MMAC_INT(v128uint4, x, v64acc32)
}

INTRINSIC(v64acc32) mac_conf_su(v128int4 x, v64acc32 acc, int zero_acc) {
  int conf = aie4_mac_control(1, 0, dtype4x4, zero_acc);
  EMIT_BODY_MMAC_INT(v128int4, x, v64acc32)
}

INTRINSIC(v64acc32) mac_conf_us(v128uint4 x, v64acc32 acc, int zero_acc) {
  int conf = aie4_mac_control(0, 1, dtype4x4, zero_acc);
  EMIT_BODY_MMAC_INT(v128uint4, x, v64acc32)
}

INTRINSIC(v64acc32) mac_conf_ss(v128int4 x, v64acc32 acc, int zero_acc) {
  int conf = aie4_mac_control(1, 1, dtype4x4, zero_acc);
  EMIT_BODY_MMAC_INT(v128int4, x, v64acc32)
}

INTRINSIC(v64acc32) mac_conf(v128uint4 x, v64acc32 acc, int zero_acc) {
  int conf = aie4_mac_control(0, 1, dtype4x4, zero_acc);
  EMIT_BODY_MMAC_INT(v128uint4, x, v64acc32)
}

INTRINSIC(v64acc32) mac_conf(v128int4 x, v64acc32 acc, int zero_acc) {
  int conf = aie4_mac_control(1, 1, dtype4x4, zero_acc);
  EMIT_BODY_MMAC_INT(v128int4, x, v64acc32)
}
INTRINSIC(v64acc32)
mac_conf(v128int4 x, int sgn_x, v64acc32 acc, int zero_acc) {
  int conf = aie4_mac_control(sgn_x, 1, dtype4x4, zero_acc);
  EMIT_BODY_MMAC_INT(v128int4, x, v64acc32)
}

INTRINSIC(v64acc32)
mac_conf(v128int4 x, int sgn_x, int sgn_y, v64acc32 acc, int zero_acc) {
  int conf = aie4_mac_control(sgn_x, sgn_y, dtype4x4, zero_acc);
  EMIT_BODY_MMAC_INT(v128int4, x, v64acc32)
}

INTRINSIC(v64acc32)
mac_conf(v128int4 x, int sgn_x, v64acc32 acc, eMacDType dtype, int zero_acc) {
  int conf = aie4_mac_control(sgn_x, 1, dtype, zero_acc);
  EMIT_BODY_MMAC_INT(v128int4, x, v64acc32)
}

INTRINSIC(v64acc32)
mac_conf(v128int4 x, int sgn_x, int sgn_y, v64acc32 acc, eMacDType dtype,
         int zero_acc) {
  int conf = aie4_mac_control(sgn_x, sgn_y, dtype, zero_acc);
  EMIT_BODY_MMAC_INT(v128int4, x, v64acc32)
}

INTRINSIC(v64acc32)
mac_conf(v128uint4 x, int sgn_x, v64acc32 acc, int zero_acc) {
  int conf = aie4_mac_control(sgn_x, 1, dtype4x4, zero_acc);
  EMIT_BODY_MMAC_INT(v128uint4, x, v64acc32)
}

INTRINSIC(v64acc32)
mac_conf(v128uint4 x, int sgn_x, int sgn_y, v64acc32 acc, int zero_acc) {
  int conf = aie4_mac_control(sgn_x, sgn_y, dtype4x4, zero_acc);
  EMIT_BODY_MMAC_INT(v128uint4, x, v64acc32)
}

INTRINSIC(v64acc32)
mac_conf(v128uint4 x, int sgn_x, v64acc32 acc, eMacDType dtype, int zero_acc) {
  int conf = aie4_mac_control(sgn_x, 1, dtype, zero_acc);
  EMIT_BODY_MMAC_INT(v128uint4, x, v64acc32)
}

INTRINSIC(v64acc32)
mac_conf(v128uint4 x, int sgn_x, int sgn_y, v64acc32 acc, eMacDType dtype,
         int zero_acc) {
  int conf = aie4_mac_control(sgn_x, sgn_y, dtype, zero_acc);
  EMIT_BODY_MMAC_INT(v128uint4, x, v64acc32)
}
INTRINSIC(v64acc32) mac_uu(v128uint4 x, v64acc32 acc) {
  int conf = aie4_mac_control(0, 0, dtype4x4, 0);
  EMIT_BODY_MMAC_INT(v128uint4, x, v64acc32)
}

INTRINSIC(v64acc32) mac_su(v128int4 x, v64acc32 acc) {
  int conf = aie4_mac_control(1, 0, dtype4x4, 0);
  EMIT_BODY_MMAC_INT(v128uint4, x, v64acc32)
}

INTRINSIC(v64acc32) mac_us(v128uint4 x, v64acc32 acc) {
  int conf = aie4_mac_control(0, 1, dtype4x4, 0);
  EMIT_BODY_MMAC_INT(v128uint4, x, v64acc32)
}

INTRINSIC(v64acc32) mac_ss(v128int4 x, v64acc32 acc) {
  int conf = aie4_mac_control(1, 1, dtype4x4, 0);
  EMIT_BODY_MMAC_INT(v128int4, x, v64acc32)
}

INTRINSIC(v64acc32) mac(v128uint4 x, v64acc32 acc) {
  int conf = aie4_mac_control(0, 1, dtype4x4, 0);
  EMIT_BODY_MMAC_INT(v128uint4, x, v64acc32)
}

INTRINSIC(v64acc32) mac(v128int4 x, v64acc32 acc) {
  int conf = aie4_mac_control(1, 1, dtype4x4, 0);
  EMIT_BODY_MMAC_INT(v128int4, x, v64acc32)
}
INTRINSIC(v64acc32) mul_uu(v128uint4 x) {
  int conf = aie4_mac_control(0, 0, dtype4x4, 1);
  EMIT_BODY_MMUL_INT(v128uint4, x, v64acc32)
}

INTRINSIC(v64acc32) mul_su(v128int4 x) {
  int conf = aie4_mac_control(1, 0, dtype4x4, 1);
  EMIT_BODY_MMUL_INT(v128int4, x, v64acc32)
}

INTRINSIC(v64acc32) mul_us(v128uint4 x) {
  int conf = aie4_mac_control(0, 1, dtype4x4, 1);
  EMIT_BODY_MMUL_INT(v128uint4, x, v64acc32)
}

INTRINSIC(v64acc32) mul_ss(v128int4 x) {
  int conf = aie4_mac_control(1, 1, dtype4x4, 1);
  EMIT_BODY_MMUL_INT(v128int4, x, v64acc32)
}

INTRINSIC(v64acc32) mul(v128uint4 x) {
  int conf = aie4_mac_control(0, 1, dtype4x4, 1);
  EMIT_BODY_MMUL_INT(v128uint4, x, v64acc32)
}

INTRINSIC(v64acc32) mul(v128int4 x) {
  int conf = aie4_mac_control(1, 1, dtype4x4, 1);
  EMIT_BODY_MMUL_INT(v128int4, x, v64acc32)
}
#endif

INTRINSIC(v64acc32) mac_conf_uu(v64uint8 x, v64acc32 acc, int zero_acc) {
  int conf = aie4_mac_control(0, 0, dtype8x8, zero_acc);
  EMIT_BODY_MMAC_INT(v64uint8, x, v64acc32)
}

INTRINSIC(v64acc32) mac_conf_su(v64int8 x, v64acc32 acc, int zero_acc) {
  int conf = aie4_mac_control(1, 0, dtype8x8, zero_acc);
  EMIT_BODY_MMAC_INT(v64int8, x, v64acc32)
}

INTRINSIC(v64acc32) mac_conf_us(v64uint8 x, v64acc32 acc, int zero_acc) {
  int conf = aie4_mac_control(0, 1, dtype8x8, zero_acc);
  EMIT_BODY_MMAC_INT(v64int8, x, v64acc32)
}

INTRINSIC(v64acc32) mac_conf_ss(v64int8 x, v64acc32 acc, int zero_acc) {
  int conf = aie4_mac_control(1, 1, dtype8x8, zero_acc);
  EMIT_BODY_MMAC_INT(v64int8, x, v64acc32)
}
INTRINSIC(v64acc32)
mac_conf(v64int8 x, int sgn_x, int sgn_y, v64acc32 acc, int zero_acc) {
  int conf = aie4_mac_control(sgn_x, sgn_y, dtype8x8, zero_acc);
  EMIT_BODY_MMAC_INT(v64int8, x, v64acc32)
}

INTRINSIC(v64acc32)
mac_conf(v64uint8 x, int sgn_x, int sgn_y, v64acc32 acc, int zero_acc) {
  int conf = aie4_mac_control(sgn_x, sgn_y, dtype8x8, zero_acc);
  EMIT_BODY_MMAC_INT(v64uint8, x, v64acc32)
}
INTRINSIC(v64acc32) mac_uu(v64uint8 x, v64acc32 acc) {
  int conf = aie4_mac_control(0, 0, dtype8x8, 0);
  EMIT_BODY_MMAC_INT(v64uint8, x, v64acc32)
}

INTRINSIC(v64acc32) mac_su(v64int8 x, v64acc32 acc) {
  int conf = aie4_mac_control(1, 0, dtype8x8, 0);
  EMIT_BODY_MMAC_INT(v64int8, x, v64acc32)
}

INTRINSIC(v64acc32) mac_us(v64uint8 x, v64acc32 acc) {
  int conf = aie4_mac_control(0, 1, dtype8x8, 0);
  EMIT_BODY_MMAC_INT(v64uint8, x, v64acc32)
}

INTRINSIC(v64acc32) mac_ss(v64int8 x, v64acc32 acc) {
  int conf = aie4_mac_control(1, 1, dtype8x8, 0);
  EMIT_BODY_MMAC_INT(v64int8, x, v64acc32)
}

INTRINSIC(v64acc32) mac(v64uint8 x, v64acc32 acc) {
  int conf = aie4_mac_control(0, 1, dtype8x8, 0);
  EMIT_BODY_MMAC_INT(v64uint8, x, v64acc32)
}

INTRINSIC(v64acc32) mac(v64int8 x, v64acc32 acc) {
  int conf = aie4_mac_control(1, 1, dtype8x8, 0);
  EMIT_BODY_MMAC_INT(v64int8, x, v64acc32)
}
INTRINSIC(v64acc32) mul_uu(v64uint8 x) {
  int conf = aie4_mac_control(0, 0, dtype8x8, 1);
  EMIT_BODY_MMUL_INT(v64uint8, x, v64acc32)
}

INTRINSIC(v64acc32) mul_su(v64int8 x) {
  int conf = aie4_mac_control(1, 0, dtype8x8, 1);
  EMIT_BODY_MMUL_INT(v64int8, x, v64acc32)
}

INTRINSIC(v64acc32) mul_us(v64uint8 x) {
  int conf = aie4_mac_control(0, 1, dtype8x8, 1);
  EMIT_BODY_MMUL_INT(v64uint8, x, v64acc32)
}

INTRINSIC(v64acc32) mul_ss(v64int8 x) {
  int conf = aie4_mac_control(1, 1, dtype8x8, 1);
  EMIT_BODY_MMUL_INT(v64int8, x, v64acc32)
}

INTRINSIC(v64acc32) mul(v64uint8 x) {
  int conf = aie4_mac_control(0, 1, dtype8x8, 1);
  EMIT_BODY_MMUL_INT(v64uint8, x, v64acc32)
}

INTRINSIC(v64acc32) mul(v64int8 x) {
  int conf = aie4_mac_control(1, 1, dtype8x8, 1);
  EMIT_BODY_MMUL_INT(v64int8, x, v64acc32)
}

INTRINSIC(v64acc32) mac_conf_uu(v128uint8 x, v64acc32 acc, int zero_acc) {
  int conf = aie4_mac_control(0, 0, dtype8x8, zero_acc);
  EMIT_BODY_MMAC_INT(v128uint8, x, v64acc32)
}

INTRINSIC(v64acc32) mac_conf_su(v128int8 x, v64acc32 acc, int zero_acc) {
  int conf = aie4_mac_control(1, 0, dtype8x8, zero_acc);
  EMIT_BODY_MMAC_INT(v128int8, x, v64acc32)
}

INTRINSIC(v64acc32) mac_conf_us(v128uint8 x, v64acc32 acc, int zero_acc) {
  int conf = aie4_mac_control(0, 1, dtype8x8, zero_acc);
  EMIT_BODY_MMAC_INT(v128uint8, x, v64acc32)
}

INTRINSIC(v64acc32) mac_conf_ss(v128int8 x, v64acc32 acc, int zero_acc) {
  int conf = aie4_mac_control(1, 1, dtype8x8, zero_acc);
  EMIT_BODY_MMAC_INT(v128int8, x, v64acc32)
}
INTRINSIC(v64acc32)
mac_conf(v128int8 x, int sgn_x, int sgn_y, v64acc32 acc, int zero_acc) {
  int conf = aie4_mac_control(sgn_x, sgn_y, dtype8x8, zero_acc);
  EMIT_BODY_MMAC_INT(v128int8, x, v64acc32)
}

INTRINSIC(v64acc32)
mac_conf(v128uint8 x, int sgn_x, int sgn_y, v64acc32 acc, int zero_acc) {
  int conf = aie4_mac_control(sgn_x, sgn_y, dtype8x8, zero_acc);
  EMIT_BODY_MMAC_INT(v128uint8, x, v64acc32)
}
INTRINSIC(v64acc32) mac_uu(v128uint8 x, v64acc32 acc) {
  int conf = aie4_mac_control(0, 0, dtype8x8, 0);
  EMIT_BODY_MMAC_INT(v128int8, x, v64acc32)
}

INTRINSIC(v64acc32) mac_su(v128int8 x, v64acc32 acc) {
  int conf = aie4_mac_control(1, 0, dtype8x8, 0);
  EMIT_BODY_MMAC_INT(v128int8, x, v64acc32)
}

INTRINSIC(v64acc32) mac_us(v128uint8 x, v64acc32 acc) {
  int conf = aie4_mac_control(0, 1, dtype8x8, 0);
  EMIT_BODY_MMAC_INT(v128uint8, x, v64acc32)
}

INTRINSIC(v64acc32) mac_ss(v128int8 x, v64acc32 acc) {
  int conf = aie4_mac_control(1, 1, dtype8x8, 0);
  EMIT_BODY_MMAC_INT(v128int8, x, v64acc32)
}

INTRINSIC(v64acc32) mac(v128uint8 x, v64acc32 acc) {
  int conf = aie4_mac_control(0, 1, dtype8x8, 0);
  EMIT_BODY_MMAC_INT(v128uint8, x, v64acc32)
}

INTRINSIC(v64acc32) mac(v128int8 x, v64acc32 acc) {
  int conf = aie4_mac_control(1, 1, dtype8x8, 0);
  EMIT_BODY_MMAC_INT(v128int8, x, v64acc32)
}
INTRINSIC(v64acc32) mul_uu(v128uint8 x) {
  int conf = aie4_mac_control(0, 0, dtype8x8, 1);
  EMIT_BODY_MMUL_INT(v128uint8, x, v64acc32)
}

INTRINSIC(v64acc32) mul_su(v128int8 x) {
  int conf = aie4_mac_control(1, 0, dtype8x8, 1);
  EMIT_BODY_MMUL_INT(v128int8, x, v64acc32)
}

INTRINSIC(v64acc32) mul_us(v128uint8 x) {
  int conf = aie4_mac_control(0, 1, dtype8x8, 1);
  EMIT_BODY_MMUL_INT(v128uint8, x, v64acc32)
}

INTRINSIC(v64acc32) mul_ss(v128int8 x) {
  int conf = aie4_mac_control(1, 1, dtype8x8, 1);
  EMIT_BODY_MMUL_INT(v128int8, x, v64acc32)
}

INTRINSIC(v64acc32) mul(v128uint8 x) {
  int conf = aie4_mac_control(0, 1, dtype8x8, 1);
  EMIT_BODY_MMUL_INT(v128uint8, x, v64acc32)
}

INTRINSIC(v64acc32) mul(v128int8 x) {
  int conf = aie4_mac_control(1, 1, dtype8x8, 1);
  EMIT_BODY_MMUL_INT(v128int8, x, v64acc32)
}

#ifdef ME_HAS_MX6
INTRINSIC(v64accfloat) mac_conf(v128mx6 x, v64accfloat acc, int zero_acc) {
  int conf = aie4_mac_control(0, 0, 0 /*3xNA*/, zero_acc);
  return __builtin_aie4_MX768_ACC2048_mmac(acc, UNPACK_V128MX6(x), conf);
}

INTRINSIC(v64accfloat) mac_conf(v128mx6b x, v64accfloat acc, int zero_acc) {
  int conf = aie4_mac_control(0, 0, 0 /*3xNA*/, zero_acc);
  return __builtin_aie4_MX768_ACC2048_mmac(acc, UNPACK_V128MX6(x), conf);
}
INTRINSIC(v64accfloat) mac(v128mx6 x, v64accfloat acc) {
  int conf = aie4_mac_control(0, 0, 0 /*3xNA*/, 0);
  return __builtin_aie4_MX768_ACC2048_mmac(acc, UNPACK_V128MX6(x), conf);
}

INTRINSIC(v64accfloat) mac(v128mx6b x, v64accfloat acc) {
  int conf = aie4_mac_control(0, 0, 0 /*3xNA*/, 0);
  return __builtin_aie4_MX768_ACC2048_mmac(acc, UNPACK_V128MX6(x), conf);
}
INTRINSIC(v64accfloat) mul(v128mx6 x) {
  int conf = aie4_mac_control(0, 0, 0 /*3xNA*/, 1);
  return __builtin_aie4_MX768_ACC2048_mmac(undef_v64accfloat(),
                                           UNPACK_V128MX6(x), conf);
}

INTRINSIC(v64accfloat) mul(v128mx6b x) {
  int conf = aie4_mac_control(0, 0, 0 /*3xNA*/, 1);
  return __builtin_aie4_MX768_ACC2048_mmac(undef_v64accfloat(),
                                           UNPACK_V128MX6(x), conf);
}
INTRINSIC(v64accfloat) mac_conf(v256mx6b x, v64accfloat acc, int zero_acc) {
  int conf = aie4_mac_control(0, 0, 0 /*3xNA*/, zero_acc);
  return __builtin_aie4_MX1536_ACC2048_mmac(acc, UNPACK_V256MX6(x), conf);
}

INTRINSIC(v64accfloat) mac(v256mx6b x, v64accfloat acc) {
  int conf = aie4_mac_control(0, 0, 0 /*3xNA*/, 0);
  return __builtin_aie4_MX1536_ACC2048_mmac(acc, UNPACK_V256MX6(x), conf);
}

INTRINSIC(v64accfloat) mul(v256mx6b x) {
  int conf = aie4_mac_control(0, 0, 0 /*3xNA*/, 1);
  return __builtin_aie4_MX1536_ACC2048_mmac(undef_v64accfloat(),
                                            UNPACK_V256MX6(x), conf);
}
#endif

#ifdef ME_HAS_BF16_MMAC
INTRINSIC(v64accfloat) mac_conf(v32bfloat16 x, v64accfloat acc, int zero_acc) {
  int conf = aie4_mac_control(0, 0, 0 /*3xNA*/, zero_acc);
  return __builtin_aie4_bf16_I512_ACC2048_mmac(acc, x, conf);
}

INTRINSIC(v64accfloat) mac(v32bfloat16 x, v64accfloat acc) {
  int conf = aie4_mac_control(0, 0, 0 /*3xNA*/, 0);
  return __builtin_aie4_bf16_I512_ACC2048_mmac(acc, x, conf);
}

INTRINSIC(v64accfloat) mul(v32bfloat16 x) {
  int conf = aie4_mac_control(0, 0, 0 /*3xNA*/, 1);
  return __builtin_aie4_bf16_I512_ACC2048_mmac(undef_v64accfloat(), x, conf);
}
#endif

//! @defgroup intr_gpvectorop_mmac_8x8_fp8 float8 8x8 MMAC
//!
//! The matrix MAC unit computes the multiplication of a vector times a very
//! large matrix. For those cases where smaller matrices are needed, AIE4 can
//! emulate the multiplication of two 8x8 matrices with the help of some
//! preprocessing. The left matrix operand is stored in the vector register in
//! row major order. The right matrix operand is written to the 64x64 matrix
//! register using an expansion instruction. The following code outlines an int8
//! (8x8) x (8x8) matrix multiplication:
//!
//! \code{cpp}
//! VMOV.8x8 za, x5
//! SWAP zb, za
//! MOVX r15, #777
//! MMAC.i dm0, dm0, x4, zb, r15
//! \endcode
//!
//! And the following code outlines an fp8 (8x8) x (8x8) matrix multiplication:
//!
//! \code{cpp}
//! VMOV.8x8 f_za, x5
//! SWAP f_zb, f_za
//! MOVXM r15, #1025 // emode==1
//! MMAC.f dm0, dm0, x4, f_zb, r15
//! \endcode
//!
//! Therefore, a potential pseudo-code to perform a 8x8x8 operation on int8:
//!
//! \code{cpp}
//! set_staging_convo( xa );
//! staging_to_matrix_m64x64int8();
//! acc0 = mac_8x8_8x8_conf( w, acc, 0, 0, 0 );
//! \endcode
//!
//! For FP8, additionally we have the emode configuration bits, for the NaN
//! processing of fp8 operand X. Possible values:
//! * 0 – OR all X buffer NaN (default)
//! * 1 – OR subset of X buffer NaN corresponding to expand_8x8_8x8
//! * 2 – OR subset of X buffer NaN corresponding to expand_convo
//! @{
//! \name float8 convolution MAC operations
//! @{

/** @brief Performs a float8-based (8x8) x (8x8) MAC operation exploiting a
   vector of type v64float8, a portion matrix stored in the staging stage of the
   weights register file, and an accumulator register of type v64accfloat. \n
           The accumulator can be dynamically zero-initialized through the
   zero_acc input.
    @param [in] x The input vector of type v64float8.
    @param [in] acc The MAC accumulator register of type v64accfloat.
    @param [in] emode Specifies the processing mode for NaNs for fp8 MMAC
   operations (See Section 14.1 of AIE4-ISA-Spec document).
    @param [in] zero_acc If 1, the accumulator register is inizialized to 0.
    @return MAC result, of type v64accfloat.
*/
INTRINSIC(v64accfloat)
mac_8x8_8x8_conf(v64float8 x, v64accfloat acc, int emode, int zero_acc) {
  int conf = aie4_mac_control(0, 0, 0 /*3xNA*/, emode, zero_acc);
  return __builtin_aie4_fp8_I512_ACC2048_mmac(acc, x.data, conf);
}

INTRINSIC(v64accfloat)
mac_8x8_8x8_conf(v64float8 x, v64accfloat acc, int zero_acc) {
  int conf = aie4_mac_control(0, 0, 0 /*3xNA*/, XPND_8x8_8x8, zero_acc);
  return __builtin_aie4_fp8_I512_ACC2048_mmac(acc, x.data, conf);
}

INTRINSIC(v64accfloat) mac_8x8_8x8(v64float8 x, v64accfloat acc) {
  int conf = aie4_mac_control(0, 0, 0 /*3xNA*/, XPND_8x8_8x8, 0);
  return __builtin_aie4_fp8_I512_ACC2048_mmac(acc, x.data, conf);
}

INTRINSIC(v64accfloat) mul_8x8_8x8(v64float8 x) {
  int conf = aie4_mac_control(0, 0, 0 /*3xNA*/, XPND_8x8_8x8, 1);
  return __builtin_aie4_fp8_I512_ACC2048_mmac(undef_v64accfloat(), x.data,
                                              conf);
}
INTRINSIC(void) set_staging_8x8_8x8(v64float8 a) {
  __builtin_aie4_expand_f8x8_8x8(a.data);
}

//! @defgroup intr_gpvectorop_mmac_8x8_int8 int8/uint8 8x8 MMAC
//!
//! The matrix MAC unit computes the multiplication of a vector times a very
//! large matrix. For those cases where smaller matrices are needed, AIE4 can
//! emulate the multiplication of two 8x8 matrices with the help of some
//! preprocessing. The left matrix operand is stored in the vector register in
//! row major order. The right matrix operand is written to the 64x64 matrix
//! register using an expansion instruction. The following code outlines an int8
//! (8x8) x (8x8) matrix multiplication:
//!
//! \code{cpp}
//! VMOV.8x8 za, x5
//! SWAP zb, za
//! MOVX r15, #777
//! MMAC.i dm0, dm0, x4, zb, r15
//! \endcode
//!
//! And the following code outlines an fp8 (8x8) x (8x8) matrix multiplication:
//!
//! \code{cpp}
//! VMOV.8x8 f_za, x5
//! SWAP f_zb, f_za
//! MOVXM r15, #1025 // emode==1
//! MMAC.f dm0, dm0, x4, f_zb, r15
//! \endcode
//!
//! Therefore, a potential pseudo-code to perform a 8x8x8 operation on int8:
//!
//! \code{cpp}
//! set_staging_convo( xa );
//! staging_to_matrix_m64x64int8();
//! acc0 = mac_8x8_8x8_conf( w, acc, 0, 0, 0 );
//! \endcode
//!
//! For FP8, additionally we have the emode configuration bits, for the NaN
//! processing of fp8 operand X. Possible values:
//! * 0 – OR all X buffer NaN (default)
//! * 1 – OR subset of X buffer NaN corresponding to expand_8x8_8x8
//! * 2 – OR subset of X buffer NaN corresponding to expand_convo
//! @{

//! \name int8 convolution MAC operations
//! @{

INTRINSIC(v64acc32)
mac_8x8_8x8_conf(v64int8 x, v64acc32 acc, int sgn_x, int sgn_y, int zero_acc) {
  return mac_conf((v64int8)x, sgn_x, sgn_y, acc, zero_acc);
}

INTRINSIC(v64acc32)
mac_8x8_8x8_conf(v64uint8 x, v64acc32 acc, int sgn_x, int sgn_y, int zero_acc) {
  return mac_conf((v64int8)x, sgn_x, sgn_y, acc, zero_acc);
}

INTRINSIC(v64acc32) mac_8x8_8x8_uu(v64uint8 x, v64acc32 acc) {
  return mac_uu(x, acc);
}

INTRINSIC(v64acc32) mul_8x8_8x8_uu(v64uint8 x) { return mul_uu(x); }

INTRINSIC(v64acc32) mac_8x8_8x8_us(v64uint8 x, v64acc32 acc) {
  return mac_us(x, acc);
}

INTRINSIC(v64acc32) mul_8x8_8x8_us(v64uint8 x) { return mul_us(x); }

INTRINSIC(v64acc32) mac_8x8_8x8_ss(v64int8 x, v64acc32 acc) {
  return mac_ss(x, acc);
}

INTRINSIC(v64acc32) mul_8x8_8x8_ss(v64int8 x) { return mul_ss(x); }

INTRINSIC(v64acc32) mac_8x8_8x8_su(v64int8 x, v64acc32 acc) {
  return mac_su(x, acc);
}

INTRINSIC(v64acc32) mul_8x8_8x8_su(v64int8 x) { return mul_su(x); }
INTRINSIC(void) set_staging_8x8_8x8(v64int8 a) {
  __builtin_aie4_expand_i8x8_8x8((v64int8)a);
}

INTRINSIC(void) set_staging_8x8_8x8(v64uint8 a) {
  __builtin_aie4_expand_i8x8_8x8((v64int8)a);
}

INTRINSIC(void) set_convo_mode() {
  // Program the 'cdcdabab' sparsity pattern into the Q register rows.
  v32uint32 w0 = broadcast_to_v32uint32((v2uint32){0x00000000, 0xdb6ddb6d});
  v32uint32 w1 = broadcast_to_v32uint32((v2uint32){0x00000000, 0x6db66db6});
  v32uint32 w2 = broadcast_to_v32uint32((v2uint32){0x00000000, 0xb6dbb6db});
  __builtin_aie4_vmov_to_q_row(0, w0);
  __builtin_aie4_vmov_to_q_row(1, w1);
  __builtin_aie4_vmov_to_q_row(2, w2);
  __builtin_aie4_vmov_to_q_row(3, w0);
  __builtin_aie4_vmov_to_q_row(4, w1);
  __builtin_aie4_vmov_to_q_row(5, w2);
  staging_to_matrix_v64sparsity_t();
}

INTRINSIC(v64acc32)
mac_convo(v128int8 x, v64acc32 acc, int sgn_x, int sgn_y, int zero_acc) {
  int conf = aie4_mac_control(sgn_x, sgn_y, dtype8x8, zero_acc);
  return __builtin_aie4_I1024_ACC2048_mac_c(acc, x, conf);
}

INTRINSIC(v64acc32) mac_convo(v128int8 x, v64acc32 acc, int sgn_x, int sgn_y) {
  int conf = aie4_mac_control(sgn_x, sgn_y, dtype8x8, 0);
  return __builtin_aie4_I1024_ACC2048_mac_c(acc, x, conf);
}

INTRINSIC(v64acc32)
mac_convo(v128uint8 x, v64acc32 acc, int sgn_x, int sgn_y, int zero_acc) {
  int conf = aie4_mac_control(sgn_x, sgn_y, dtype8x8, zero_acc);
  return __builtin_aie4_I1024_ACC2048_mac_c(acc, (v128int8)x, conf);
}

INTRINSIC(v64acc32) mac_convo(v128uint8 x, v64acc32 acc, int sgn_x, int sgn_y) {
  int conf = aie4_mac_control(sgn_x, sgn_y, dtype8x8, 0);
  return __builtin_aie4_I1024_ACC2048_mac_c(acc, (v128int8)x, conf);
}

INTRINSIC(v64acc32) mac_convo_uu(v128uint8 x, v64acc32 acc, int zero_acc) {
  int conf = aie4_mac_control(0, 0, dtype8x8, zero_acc);
  return __builtin_aie4_I1024_ACC2048_mac_c(acc, (v128int8)x, conf);
}

INTRINSIC(v64acc32) mac_convo_uu(v128uint8 x, v64acc32 acc) {
  int conf = aie4_mac_control(0, 0, dtype8x8, 0);
  return __builtin_aie4_I1024_ACC2048_mac_c(acc, (v128int8)x, conf);
}

INTRINSIC(v64acc32) mac_convo_us(v128uint8 x, v64acc32 acc, int zero_acc) {
  int conf = aie4_mac_control(0, 1, dtype8x8, zero_acc);
  return __builtin_aie4_I1024_ACC2048_mac_c(acc, (v128int8)x, conf);
}

INTRINSIC(v64acc32) mac_convo_us(v128uint8 x, v64acc32 acc) {
  int conf = aie4_mac_control(0, 1, dtype8x8, 0);
  return __builtin_aie4_I1024_ACC2048_mac_c(acc, (v128int8)x, conf);
}

INTRINSIC(v64acc32) mac_convo_ss(v128int8 x, v64acc32 acc, int zero_acc) {
  int conf = aie4_mac_control(1, 1, dtype8x8, zero_acc);
  return __builtin_aie4_I1024_ACC2048_mac_c(acc, x, conf);
}

INTRINSIC(v64acc32) mac_convo_ss(v128int8 x, v64acc32 acc) {
  int conf = aie4_mac_control(1, 1, dtype8x8, 0);
  return __builtin_aie4_I1024_ACC2048_mac_c(acc, x, conf);
}

INTRINSIC(v64acc32) mac_convo_su(v128int8 x, v64acc32 acc, int zero_acc) {
  int conf = aie4_mac_control(1, 0, dtype8x8, zero_acc);
  return __builtin_aie4_I1024_ACC2048_mac_c(acc, x, conf);
}

INTRINSIC(v64acc32) mac_convo_su(v128int8 x, v64acc32 acc) {
  int conf = aie4_mac_control(1, 0, dtype8x8, 0);
  return __builtin_aie4_I1024_ACC2048_mac_c(acc, x, conf);
}

INTRINSIC(v64acc32) mul_convo(v128int8 x, int sgn_x, int sgn_y) {
  int conf = aie4_mac_control(sgn_x, sgn_y, dtype8x8, 1);
  return __builtin_aie4_I1024_ACC2048_mac_c(undef_v64acc32(), x, conf);
}

INTRINSIC(v64acc32) mul_convo(v128uint8 x, int sgn_x, int sgn_y) {
  int conf = aie4_mac_control(sgn_x, sgn_y, dtype8x8, 1);
  return __builtin_aie4_I1024_ACC2048_mac_c(undef_v64acc32(), (v128int8)x,
                                            conf);
}

INTRINSIC(v64acc32) mul_convo_u(v128uint8 x) {
  int conf = aie4_mac_control(0, 0, dtype8x8, 1);
  return __builtin_aie4_I1024_ACC2048_mac_c(undef_v64acc32(), (v128int8)x,
                                            conf);
}

INTRINSIC(v64acc32) mul_convo_s(v128int8 x) {
  int conf = aie4_mac_control(1, 1, dtype8x8, 1);
  return __builtin_aie4_I1024_ACC2048_mac_c(undef_v64acc32(), x, conf);
}
INTRINSIC(void) set_staging_convo(v128int8 a) {
  __builtin_aie4_expand_iconvo_ph0((v128int8)a);
}

INTRINSIC(void) set_staging_convo(v128int8 a, v64int8 b) {
  set_staging_convo((v128int8)a);
  __builtin_aie4_expand_iconvo_ph1((v64int8)b);
}

INTRINSIC(void) set_staging_convo(v128uint8 a) {
  __builtin_aie4_expand_iconvo_ph0((v128int8)a);
}

INTRINSIC(void) set_staging_convo(v128uint8 a, v64uint8 b) {
  set_staging_convo((v128int8)a);
  __builtin_aie4_expand_iconvo_ph1((v64int8)b);
}
INTRINSIC(v64accfloat) mac_convo(v128float8 x, v64accfloat acc, int zero_acc) {
  int conf = aie4_mac_control(0, 0, 0 /*3xNA*/, XPND_CONVO_PH0, zero_acc);
  return __builtin_aie4_fp8_I1024_ACC2048_mac_c(acc, x.data, conf);
}

INTRINSIC(v64accfloat) mac_convo(v128float8 x, v64accfloat acc) {
  int conf = aie4_mac_control(0, 0, 0 /*3xNA*/, XPND_CONVO_PH0, 0);
  return __builtin_aie4_fp8_I1024_ACC2048_mac_c(acc, x.data, conf);
}

INTRINSIC(v64accfloat) mul_convo(v128float8 x) {
  int conf = aie4_mac_control(0, 0, 0 /*3xNA*/, XPND_CONVO_PH0, 1);
  return __builtin_aie4_fp8_I1024_ACC2048_mac_c(undef_v64accfloat(), x.data,
                                                conf);
}
INTRINSIC(void) set_staging_convo(v128float8 a) {
  __builtin_aie4_expand_fconvo_ph0(a.data);
}

INTRINSIC(void) set_staging_convo(v128float8 a, v64float8 b) {
  set_staging_convo(a.data);
  __builtin_aie4_expand_fconvo_ph1(b.data);
}
