//===-------------------- AIEngine AIE4 intrinsics --------------------------===
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2025-2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//
//* Automatically generated file, do not edit! *
//

#ifndef AIE4_VMAC_H
#define AIE4_VMAC_H

#include "aie4_enums.h"

static inline int aie4_compute_ewise_control(int sgn_x, int sgn_y, int amode,
                                             int bmode, int zero_acc,
                                             int sub_mul, int sub_acc,
                                             int x_bfloat, int y_bfloat,
                                             int o_bfloat) {

  // u1 xbf       = ctrl[5];
  // u1 ybf       = ctrl[6];
  // fp_o_mode    = ctrl[7];
  return ((sub_mul & 0x1) << 11) | (sub_acc << 12) | (sgn_x << 9) |
         (sgn_y << 8) | (o_bfloat << 7) | (y_bfloat << 6) | (x_bfloat << 5) |
         ((bmode & 3) << 3) | ((amode & 3) << 1) | (zero_acc << 0);
}

#define EWISE_MUL_F(ACC, ACC_SCL, ACCNUM, DATAX, DATAY, SIGNX, SIGNY, AMODE,   \
                    NAME, BMODE, GROUP, FLOAT, XBFLOAT, YBFLOAT, OBFLOAT)      \
  INTRINSIC(ACC) PP_CAT(mul_, NAME)(DATAX a, DATAY b) {                        \
    int conf = aie4_compute_ewise_control(SIGNX, SIGNY, AMODE, BMODE, 0, 0, 0, \
                                          XBFLOAT, YBFLOAT, OBFLOAT);          \
    EMIT_BODY_MUL(_mul_ewise, ACC, ACCNUM, FLOAT, DATAX, DATAY, AMODE, BMODE)  \
  }                                                                            \
  INTRINSIC(ACC) PP_CAT(negmul_, NAME)(DATAX a, DATAY b) {                     \
    int conf = aie4_compute_ewise_control(SIGNX, SIGNY, AMODE, BMODE, 0, 0, 0, \
                                          XBFLOAT, YBFLOAT, OBFLOAT);          \
    EMIT_BODY_MUL(_negmul_ewise, ACC, ACCNUM, FLOAT, DATAX, DATAY, AMODE,      \
                  BMODE)                                                       \
  }                                                                            \
  INTRINSIC(ACC) PP_CAT(mul_, NAME)(DATAX a, int sgn_x, DATAY b, int sgn_y) {  \
    int conf = aie4_compute_ewise_control(sgn_x, sgn_y, AMODE, BMODE, 0, 0, 0, \
                                          XBFLOAT, YBFLOAT, OBFLOAT);          \
    EMIT_BODY_MUL(_mul_ewise, ACC, ACCNUM, FLOAT, DATAX, DATAY, AMODE, BMODE)  \
  }                                                                            \
  INTRINSIC(ACC)                                                               \
  PP_CAT(negmul_, NAME)(DATAX a, int sgn_x, DATAY b, int sgn_y) {              \
    int conf = aie4_compute_ewise_control(sgn_x, sgn_y, AMODE, BMODE, 0, 0, 0, \
                                          XBFLOAT, YBFLOAT, OBFLOAT);          \
    EMIT_BODY_MUL(_negmul_ewise, ACC, ACCNUM, FLOAT, DATAX, DATAY, AMODE,      \
                  BMODE)                                                       \
  }                                                                            \
  INTRINSIC(ACC) PP_CAT3(mul_, NAME, _conf)(DATAX a, DATAY b, int sub_mul) {   \
    int conf = aie4_compute_ewise_control(                                     \
        SIGNX, SIGNY, AMODE, BMODE, 0, sub_mul, 0, XBFLOAT, YBFLOAT, OBFLOAT); \
    EMIT_BODY_MUL(_mul_ewise, ACC, ACCNUM, FLOAT, DATAX, DATAY, AMODE, BMODE)  \
  }                                                                            \
  INTRINSIC(ACC) PP_CAT(negmul_, NAME)(DATAX a, DATAY b, int sub_mul) {        \
    int conf = aie4_compute_ewise_control(                                     \
        SIGNX, SIGNY, AMODE, BMODE, 0, sub_mul, 0, XBFLOAT, YBFLOAT, OBFLOAT); \
    EMIT_BODY_MUL(_negmul_ewise, ACC, ACCNUM, FLOAT, DATAX, DATAY, AMODE,      \
                  BMODE)                                                       \
  }                                                                            \
  INTRINSIC(ACC)                                                               \
  PP_CAT3(mul_, NAME, _conf)                                                   \
  (DATAX a, int sgn_x, DATAY b, int sgn_y, int sub_mul) {                      \
    int conf = aie4_compute_ewise_control(                                     \
        sgn_x, sgn_y, AMODE, BMODE, 0, sub_mul, 0, XBFLOAT, YBFLOAT, OBFLOAT); \
    EMIT_BODY_MUL(_mul_ewise, ACC, ACCNUM, FLOAT, DATAX, DATAY, AMODE, BMODE)  \
  }                                                                            \
  INTRINSIC(ACC)                                                               \
  PP_CAT3(negmul_, NAME, _conf)                                                \
  (DATAX a, int sgn_x, DATAY b, int sgn_y, int sub_mul) {                      \
    int conf = aie4_compute_ewise_control(                                     \
        sgn_x, sgn_y, AMODE, BMODE, 0, sub_mul, 0, XBFLOAT, YBFLOAT, OBFLOAT); \
    EMIT_BODY_MUL(_negmul_ewise, ACC, ACCNUM, FLOAT, DATAX, DATAY, AMODE,      \
                  BMODE)                                                       \
  }

#define EWISE_MAC_F(ACC, ACC_SCL, ACCNUM, DATAX, DATAY, SIGNX, SIGNY, AMODE,   \
                    NAME, BMODE, GROUP, FLOAT, XBFLOAT, YBFLOAT, OBFLOAT,      \
                    DO_ACC_SCL)                                                \
  INTRINSIC(ACC) PP_CAT(mac_, NAME)(DATAX a, DATAY b, ACC acc) {               \
    int conf = aie4_compute_ewise_control(SIGNX, SIGNY, AMODE, BMODE, 0, 0, 0, \
                                          XBFLOAT, YBFLOAT, OBFLOAT);          \
    EMIT_BODY_MAC(_mac_ewise, ACC, ACCNUM, FLOAT, DATAX, DATAY, AMODE, BMODE)  \
  }                                                                            \
  INTRINSIC(ACC) PP_CAT(msc_, NAME)(DATAX a, DATAY b, ACC acc) {               \
    int conf = aie4_compute_ewise_control(SIGNX, SIGNY, AMODE, BMODE, 0, 0, 0, \
                                          XBFLOAT, YBFLOAT, OBFLOAT);          \
    EMIT_BODY_MAC(_msc_ewise, ACC, ACCNUM, FLOAT, DATAX, DATAY, AMODE, BMODE)  \
  }                                                                            \
  PP_IF(                                                                       \
      DO_ACC_SCL,                                                              \
      INTRINSIC(ACC) PP_CAT(mac_, NAME)(DATAX a, DATAY b, ACC_SCL acc) {       \
        int conf = aie4_compute_ewise_control(                                 \
            SIGNX, SIGNY, AMODE, BMODE, 0, 0, 0, XBFLOAT, YBFLOAT, OBFLOAT);   \
        EMIT_BODY_MAC_ACC_SCL(_mac_ewise, ACC, ACC_SCL, ACCNUM, FLOAT, DATAX,  \
                              DATAY, AMODE, BMODE, DO_ACC_SCL)                 \
      } INTRINSIC(ACC) PP_CAT(msc_, NAME)(DATAX a, DATAY b, ACC_SCL acc) {     \
        int conf = aie4_compute_ewise_control(                                 \
            SIGNX, SIGNY, AMODE, BMODE, 0, 0, 0, XBFLOAT, YBFLOAT, OBFLOAT);   \
        EMIT_BODY_MAC_ACC_SCL(_msc_ewise, ACC, ACC_SCL, ACCNUM, FLOAT, DATAX,  \
                              DATAY, AMODE, BMODE, DO_ACC_SCL)                 \
      }, )                                                                     \
  INTRINSIC(ACC)                                                               \
  PP_CAT(mac_, NAME)(DATAX a, int sgn_x, DATAY b, int sgn_y, ACC acc) {        \
    int conf = aie4_compute_ewise_control(sgn_x, sgn_y, AMODE, BMODE, 0, 0, 0, \
                                          XBFLOAT, YBFLOAT, OBFLOAT);          \
    EMIT_BODY_MAC(_mac_ewise, ACC, ACCNUM, FLOAT, DATAX, DATAY, AMODE, BMODE)  \
  }                                                                            \
  INTRINSIC(ACC)                                                               \
  PP_CAT(msc_, NAME)(DATAX a, int sgn_x, DATAY b, int sgn_y, ACC acc) {        \
    int conf = aie4_compute_ewise_control(sgn_x, sgn_y, AMODE, BMODE, 0, 0, 0, \
                                          XBFLOAT, YBFLOAT, OBFLOAT);          \
    EMIT_BODY_MAC(_msc_ewise, ACC, ACCNUM, FLOAT, DATAX, DATAY, AMODE, BMODE)  \
  }                                                                            \
  PP_IF(                                                                       \
      DO_ACC_SCL,                                                              \
      INTRINSIC(ACC) PP_CAT(mac_, NAME)(DATAX a, int sgn_x, DATAY b,           \
                                        int sgn_y, ACC_SCL acc) {              \
        int conf = aie4_compute_ewise_control(                                 \
            sgn_x, sgn_y, AMODE, BMODE, 0, 0, 0, XBFLOAT, YBFLOAT, OBFLOAT);   \
        EMIT_BODY_MAC_ACC_SCL(_mac_ewise, ACC, ACC_SCL, ACCNUM, FLOAT, DATAX,  \
                              DATAY, AMODE, BMODE, DO_ACC_SCL)                 \
      } INTRINSIC(ACC) PP_CAT(msc_, NAME)(DATAX a, int sgn_x, DATAY b,         \
                                          int sgn_y, ACC_SCL acc) {            \
        int conf = aie4_compute_ewise_control(                                 \
            sgn_x, sgn_y, AMODE, BMODE, 0, 0, 0, XBFLOAT, YBFLOAT, OBFLOAT);   \
        EMIT_BODY_MAC_ACC_SCL(_msc_ewise, ACC, ACC_SCL, ACCNUM, FLOAT, DATAX,  \
                              DATAY, AMODE, BMODE, DO_ACC_SCL)                 \
      }, )                                                                     \
  INTRINSIC(ACC) PP_CAT(mac_, NAME)(DATAX a, DATAY b, ACC acc, int sub_mul) {  \
    int conf = aie4_compute_ewise_control(                                     \
        SIGNX, SIGNY, AMODE, BMODE, 0, sub_mul, 0, XBFLOAT, YBFLOAT, OBFLOAT); \
    EMIT_BODY_MAC(_mac_ewise, ACC, ACCNUM, FLOAT, DATAX, DATAY, AMODE, BMODE)  \
  }                                                                            \
  INTRINSIC(ACC) PP_CAT(msc_, NAME)(DATAX a, DATAY b, ACC acc, int sub_mul) {  \
    int conf = aie4_compute_ewise_control(                                     \
        SIGNX, SIGNY, AMODE, BMODE, 0, sub_mul, 0, XBFLOAT, YBFLOAT, OBFLOAT); \
    EMIT_BODY_MAC(_msc_ewise, ACC, ACCNUM, FLOAT, DATAX, DATAY, AMODE, BMODE)  \
  }                                                                            \
  PP_IF(                                                                       \
      DO_ACC_SCL,                                                              \
      INTRINSIC(ACC) PP_CAT(mac_, NAME)(DATAX a, DATAY b, ACC_SCL acc,         \
                                        int sub_mul) {                         \
        int conf =                                                             \
            aie4_compute_ewise_control(SIGNX, SIGNY, AMODE, BMODE, 0, sub_mul, \
                                       0, XBFLOAT, YBFLOAT, OBFLOAT);          \
        EMIT_BODY_MAC_ACC_SCL(_mac_ewise, ACC, ACC_SCL, ACCNUM, FLOAT, DATAX,  \
                              DATAY, AMODE, BMODE, DO_ACC_SCL)                 \
      } INTRINSIC(ACC)                                                         \
          PP_CAT(msc_, NAME)(DATAX a, DATAY b, ACC_SCL acc, int sub_mul) {     \
            int conf = aie4_compute_ewise_control(SIGNX, SIGNY, AMODE, BMODE,  \
                                                  0, sub_mul, 0, XBFLOAT,      \
                                                  YBFLOAT, OBFLOAT);           \
            EMIT_BODY_MAC_ACC_SCL(_msc_ewise, ACC, ACC_SCL, ACCNUM, FLOAT,     \
                                  DATAX, DATAY, AMODE, BMODE, DO_ACC_SCL)      \
          }, )                                                                 \
  INTRINSIC(ACC)                                                               \
  PP_CAT3(mac_, NAME, _conf)                                                   \
  (DATAX a, DATAY b, ACC acc, int zero_acc, int sub_mul, int sub_acc1) {       \
    int conf = aie4_compute_ewise_control(SIGNX, SIGNY, AMODE, BMODE,          \
                                          zero_acc, sub_mul, sub_acc1,         \
                                          XBFLOAT, YBFLOAT, OBFLOAT);          \
    EMIT_BODY_MAC(_mac_ewise, ACC, ACCNUM, FLOAT, DATAX, DATAY, AMODE, BMODE)  \
  }                                                                            \
  INTRINSIC(ACC)                                                               \
  PP_CAT3(msc_, NAME, _conf)                                                   \
  (DATAX a, DATAY b, ACC acc, int zero_acc, int sub_mul, int sub_acc1) {       \
    int conf = aie4_compute_ewise_control(SIGNX, SIGNY, AMODE, BMODE,          \
                                          zero_acc, sub_mul, sub_acc1,         \
                                          XBFLOAT, YBFLOAT, OBFLOAT);          \
    EMIT_BODY_MAC(_msc_ewise, ACC, ACCNUM, FLOAT, DATAX, DATAY, AMODE, BMODE)  \
  }                                                                            \
  PP_IF(                                                                       \
      DO_ACC_SCL,                                                              \
      INTRINSIC(ACC) PP_CAT3(mac_, NAME, _conf)(DATAX a, DATAY b, ACC_SCL acc, \
                                                int zero_acc, int sub_mul,     \
                                                int sub_acc1) {                \
        int conf = aie4_compute_ewise_control(SIGNX, SIGNY, AMODE, BMODE,      \
                                              zero_acc, sub_mul, sub_acc1,     \
                                              XBFLOAT, YBFLOAT, OBFLOAT);      \
        EMIT_BODY_MAC_ACC_SCL(_mac_ewise, ACC, ACC_SCL, ACCNUM, FLOAT, DATAX,  \
                              DATAY, AMODE, BMODE, DO_ACC_SCL)                 \
      } INTRINSIC(ACC) PP_CAT3(msc_, NAME, _conf)(DATAX a, DATAY b,            \
                                                  ACC_SCL acc, int zero_acc,   \
                                                  int sub_mul, int sub_acc1) { \
        int conf = aie4_compute_ewise_control(SIGNX, SIGNY, AMODE, BMODE,      \
                                              zero_acc, sub_mul, sub_acc1,     \
                                              XBFLOAT, YBFLOAT, OBFLOAT);      \
        EMIT_BODY_MAC_ACC_SCL(_msc_ewise, ACC, ACC_SCL, ACCNUM, FLOAT, DATAX,  \
                              DATAY, AMODE, BMODE, DO_ACC_SCL)                 \
      }, )                                                                     \
  INTRINSIC(ACC)                                                               \
  PP_CAT3(mac_, NAME, _conf)                                                   \
  (DATAX a, int sgn_x, DATAY b, int sgn_y, ACC acc, int zero_acc, int sub_mul, \
   int sub_acc1) {                                                             \
    int conf = aie4_compute_ewise_control(sgn_x, sgn_y, AMODE, BMODE,          \
                                          zero_acc, sub_mul, sub_acc1,         \
                                          XBFLOAT, YBFLOAT, OBFLOAT);          \
    EMIT_BODY_MAC(_mac_ewise, ACC, ACCNUM, FLOAT, DATAX, DATAY, AMODE, BMODE)  \
  }                                                                            \
  INTRINSIC(ACC)                                                               \
  PP_CAT3(msc_, NAME, _conf)                                                   \
  (DATAX a, int sgn_x, DATAY b, int sgn_y, ACC acc, int zero_acc, int sub_mul, \
   int sub_acc1) {                                                             \
    int conf = aie4_compute_ewise_control(sgn_x, sgn_y, AMODE, BMODE,          \
                                          zero_acc, sub_mul, sub_acc1,         \
                                          XBFLOAT, YBFLOAT, OBFLOAT);          \
    EMIT_BODY_MAC(_msc_ewise, ACC, ACCNUM, FLOAT, DATAX, DATAY, AMODE, BMODE)  \
  }                                                                            \
  PP_IF(                                                                       \
      DO_ACC_SCL,                                                              \
      INTRINSIC(ACC) PP_CAT3(mac_, NAME, _conf)(                               \
          DATAX a, int sgn_x, DATAY b, int sgn_y, ACC_SCL acc, int zero_acc,   \
          int sub_mul, int sub_acc1) {                                         \
        int conf = aie4_compute_ewise_control(sgn_x, sgn_y, AMODE, BMODE,      \
                                              zero_acc, sub_mul, sub_acc1,     \
                                              XBFLOAT, YBFLOAT, OBFLOAT);      \
        EMIT_BODY_MAC_ACC_SCL(_mac_ewise, ACC, ACC_SCL, ACCNUM, FLOAT, DATAX,  \
                              DATAY, AMODE, BMODE, DO_ACC_SCL)                 \
      } INTRINSIC(ACC)                                                         \
          PP_CAT3(msc_, NAME, _conf)(DATAX a, int sgn_x, DATAY b, int sgn_y,   \
                                     ACC_SCL acc, int zero_acc, int sub_mul,   \
                                     int sub_acc1) {                           \
            int conf = aie4_compute_ewise_control(sgn_x, sgn_y, AMODE, BMODE,  \
                                                  zero_acc, sub_mul, sub_acc1, \
                                                  XBFLOAT, YBFLOAT, OBFLOAT);  \
            EMIT_BODY_MAC_ACC_SCL(_msc_ewise, ACC, ACC_SCL, ACCNUM, FLOAT,     \
                                  DATAX, DATAY, AMODE, BMODE, DO_ACC_SCL)      \
          }, )

#define SIGNED_EWISE_MUL_F(ACC, ACC_SCL, ACCNUM, DATAX_1, DATAX_2, DATAY_1,    \
                           DATAY_2, AMODE, NAME, BMODE, GROUP, FLOAT, XBFLOAT, \
                           YBFLOAT, OBFLOAT, DO_SCL_MUL, DO_SCL_ACC,           \
                           DO_OPERATOR)                                        \
  EWISE_MUL_F(ACC, ACC_SCL, ACCNUM, PP_CAT3(DATAX_1, u, DATAX_2),              \
              PP_IF(PP_NOT(DO_SCL_MUL), PP_CAT3(DATAY_1, u, DATAY_2),          \
                    unsigned DATAY_2),                                         \
              __SIGN_UNSIGNED, __SIGN_UNSIGNED, AMODE, NAME, BMODE, GROUP,     \
              FLOAT, XBFLOAT, YBFLOAT, OBFLOAT);                               \
  EWISE_MUL_F(                                                                 \
      ACC, ACC_SCL, ACCNUM, PP_CAT3(DATAX_1, u, DATAX_2),                      \
      PP_IF(PP_NOT(DO_SCL_MUL), PP_CAT(DATAY_1, DATAY_2), signed DATAY_2),     \
      __SIGN_UNSIGNED, __SIGN_SIGNED, AMODE, NAME, BMODE, GROUP, FLOAT,        \
      XBFLOAT, YBFLOAT, OBFLOAT);                                              \
  EWISE_MUL_F(ACC, ACC_SCL, ACCNUM, PP_CAT(DATAX_1, DATAX_2),                  \
              PP_IF(PP_NOT(DO_SCL_MUL), PP_CAT3(DATAY_1, u, DATAY_2),          \
                    unsigned DATAY_2),                                         \
              __SIGN_SIGNED, __SIGN_UNSIGNED, AMODE, NAME, BMODE, GROUP,       \
              FLOAT, XBFLOAT, YBFLOAT, OBFLOAT);                               \
  EWISE_MUL_F(                                                                 \
      ACC, ACC_SCL, ACCNUM, PP_CAT(DATAX_1, DATAX_2),                          \
      PP_IF(PP_NOT(DO_SCL_MUL), PP_CAT(DATAY_1, DATAY_2), signed DATAY_2),     \
      __SIGN_SIGNED, __SIGN_SIGNED, AMODE, NAME, BMODE, GROUP, FLOAT, XBFLOAT, \
      YBFLOAT, OBFLOAT);

#define SIGNED_EWISE_MAC_F(ACC, ACC_SCL, ACCNUM, DATAX_1, DATAX_2, DATAY_1,    \
                           DATAY_2, AMODE, NAME, BMODE, GROUP, FLOAT, XBFLOAT, \
                           YBFLOAT, OBFLOAT, DO_SCL_MUL, DO_SCL_ACC,           \
                           DO_OPERATOR)                                        \
  EWISE_MAC_F(ACC, ACC_SCL, ACCNUM, PP_CAT3(DATAX_1, u, DATAX_2),              \
              PP_IF(PP_NOT(DO_SCL_MUL), PP_CAT3(DATAY_1, u, DATAY_2),          \
                    unsigned DATAY_2),                                         \
              __SIGN_UNSIGNED, __SIGN_UNSIGNED, AMODE, NAME, BMODE, GROUP,     \
              FLOAT, XBFLOAT, YBFLOAT, OBFLOAT, DO_SCL_ACC);                   \
  EWISE_MAC_F(                                                                 \
      ACC, ACC_SCL, ACCNUM, PP_CAT3(DATAX_1, u, DATAX_2),                      \
      PP_IF(PP_NOT(DO_SCL_MUL), PP_CAT(DATAY_1, DATAY_2), signed DATAY_2),     \
      __SIGN_UNSIGNED, __SIGN_SIGNED, AMODE, NAME, BMODE, GROUP, FLOAT,        \
      XBFLOAT, YBFLOAT, OBFLOAT, DO_SCL_ACC);                                  \
  EWISE_MAC_F(ACC, ACC_SCL, ACCNUM, PP_CAT(DATAX_1, DATAX_2),                  \
              PP_IF(PP_NOT(DO_SCL_MUL), PP_CAT3(DATAY_1, u, DATAY_2),          \
                    unsigned DATAY_2),                                         \
              __SIGN_SIGNED, __SIGN_UNSIGNED, AMODE, NAME, BMODE, GROUP,       \
              FLOAT, XBFLOAT, YBFLOAT, OBFLOAT, DO_SCL_ACC);                   \
  EWISE_MAC_F(                                                                 \
      ACC, ACC_SCL, ACCNUM, PP_CAT(DATAX_1, DATAX_2),                          \
      PP_IF(PP_NOT(DO_SCL_MUL), PP_CAT(DATAY_1, DATAY_2), signed DATAY_2),     \
      __SIGN_SIGNED, __SIGN_SIGNED, AMODE, NAME, BMODE, GROUP, FLOAT, XBFLOAT, \
      YBFLOAT, OBFLOAT, DO_SCL_ACC);                                           \
  PP_IF(DO_OPERATOR, , )

#define MUL_NEGMUL_64(TA, TB, XBFLOAT, YBFLOAT, OBFLOAT)                       \
  INTRINSIC(v64float16) mul_elem_64(TA a, TB b) {                              \
    int conf = aie4_compute_ewise_control(0, 0, AMODE_FP, VMAC_16x16_b, 0, 0,  \
                                          0, XBFLOAT, YBFLOAT, OBFLOAT);       \
    return PP_CAT8(__builtin_aie4_, TYPE_NAME(TA), _, TYPE_NAME(TB), _,        \
                   TYPE_NAME(v64float16), _mul_ewise_64, _conf)(a, b, conf);   \
  }                                                                            \
  INTRINSIC(v64float16) negmul_elem_64(TA a, TB b) {                           \
    int conf = aie4_compute_ewise_control(0, 0, AMODE_FP, VMAC_16x16_b, 0, 0,  \
                                          0, XBFLOAT, YBFLOAT, OBFLOAT);       \
    return PP_CAT8(__builtin_aie4_, TYPE_NAME(TA), _, TYPE_NAME(TB), _,        \
                   TYPE_NAME(v64float16), _negmul_ewise_64,                    \
                   _conf)(a, b, conf);                                         \
  }

#define MUL_NEGMUL_64B(TA, TB, XBFLOAT, YBFLOAT, OBFLOAT)                      \
  INTRINSIC(v64bfloat16) mul_elem_64b(TA a, TB b) {                            \
    int conf = aie4_compute_ewise_control(0, 0, AMODE_FP, VMAC_16x16_b, 0, 0,  \
                                          0, XBFLOAT, YBFLOAT, OBFLOAT);       \
    return PP_CAT8(__builtin_aie4_, TYPE_NAME(TA), _, TYPE_NAME(TB), _,        \
                   TYPE_NAME(v64bfloat16), _mul_ewise_64b, _conf)(a, b, conf); \
  }                                                                            \
  INTRINSIC(v64bfloat16) negmul_elem_64b(TA a, TB b) {                         \
    int conf = aie4_compute_ewise_control(0, 0, AMODE_FP, VMAC_16x16_b, 0, 0,  \
                                          0, XBFLOAT, YBFLOAT, OBFLOAT);       \
    return PP_CAT8(__builtin_aie4_, TYPE_NAME(TA), _, TYPE_NAME(TB), _,        \
                   TYPE_NAME(v64bfloat16), _negmul_ewise_64b,                  \
                   _conf)(a, b, conf);                                         \
  }

#define MUL_NEGMUL_SCL_64(TA, TB, XBFLOAT, YBFLOAT, OBFLOAT)                   \
  INTRINSIC(v64float16) mul_elem_64(TA a, TB b) {                              \
    int conf = aie4_compute_ewise_control(0, 0, AMODE_FP, VMAC_16x16_b, 0, 0,  \
                                          0, XBFLOAT, YBFLOAT, OBFLOAT);       \
    return PP_CAT8(__builtin_aie4_, TYPE_NAME(TA), _, TYPE_NAME(TB), _,        \
                   TYPE_NAME(v64float16), _mul_ewise_64, _conf)(a, b, conf);   \
  }                                                                            \
  INTRINSIC(v64float16) negmul_elem_64(TA a, TB b) {                           \
    int conf = aie4_compute_ewise_control(0, 0, AMODE_FP, VMAC_16x16_b, 0, 0,  \
                                          0, XBFLOAT, YBFLOAT, OBFLOAT);       \
    return PP_CAT8(__builtin_aie4_, TYPE_NAME(TA), _, TYPE_NAME(TB), _,        \
                   TYPE_NAME(v64float16), _negmul_ewise_64,                    \
                   _conf)(a, b, conf);                                         \
  }

#define MUL_NEGMUL_SCL_64B(TA, TB, XBFLOAT, YBFLOAT, OBFLOAT)                  \
  INTRINSIC(v64bfloat16) mul_elem_64b(TA a, TB b) {                            \
    int conf = aie4_compute_ewise_control(0, 0, AMODE_FP, VMAC_16x16_b, 0, 0,  \
                                          0, XBFLOAT, YBFLOAT, OBFLOAT);       \
    return PP_CAT8(__builtin_aie4_, TYPE_NAME(TA), _, TYPE_NAME(TB), _,        \
                   TYPE_NAME(v64bfloat16), _mul_ewise_64b, _conf)(a, b, conf); \
  }                                                                            \
  INTRINSIC(v64bfloat16) negmul_elem_64b(TA a, TB b) {                         \
    int conf = aie4_compute_ewise_control(0, 0, AMODE_FP, VMAC_16x16_b, 0, 0,  \
                                          0, XBFLOAT, YBFLOAT, OBFLOAT);       \
    return PP_CAT8(__builtin_aie4_, TYPE_NAME(TA), _, TYPE_NAME(TB), _,        \
                   TYPE_NAME(v64bfloat16), _negmul_ewise_64b,                  \
                   _conf)(a, b, conf);                                         \
  }

SIGNED_EWISE_MUL_F(v32acc32, int, 32, v32, int8, v32, int8, AMODE_INT, elem_32,
                   VMAC_8x8, , 0, 0, 0, 0, 0, 1, 1);
SIGNED_EWISE_MAC_F(v32acc32, int, 32, v32, int8, v32, int8, AMODE_INT, elem_32,
                   VMAC_8x8, , 0, 0, 0, 0, 0, 1, 1);
SIGNED_EWISE_MUL_F(v32acc32, int, 32, v32, int16, v32, int16, AMODE_INT,
                   elem_32, VMAC_16x16, , 0, 0, 0, 0, 0, 1, 1);
SIGNED_EWISE_MAC_F(v32acc32, int, 32, v32, int16, v32, int16, AMODE_INT,
                   elem_32, VMAC_16x16, , 0, 0, 0, 0, 0, 1, 1);
SIGNED_EWISE_MUL_F(v16acc64, mask64, 16, v16, int32, v16, int16, AMODE_INT,
                   elem_16, VMAC_32x16, , 0, 0, 0, 0, 0, 1, 1);
SIGNED_EWISE_MAC_F(v16acc64, mask64, 16, v16, int32, v16, int16, AMODE_INT,
                   elem_16, VMAC_32x16, , 0, 0, 0, 0, 0, 1, 1);
SIGNED_EWISE_MUL_F(v16acc64, mask64, 16, v16, int32, v16, int32, AMODE_INT,
                   elem_16, VMAC_32x32, , 0, 0, 0, 0, 0, 1, 1);
SIGNED_EWISE_MAC_F(v16acc64, mask64, 16, v16, int32, v16, int32, AMODE_INT,
                   elem_16, VMAC_32x32, , 0, 0, 0, 0, 0, 1, 1);
SIGNED_EWISE_MUL_F(v32acc32, int, 32, v32, int8, , char, AMODE_INT, elem_32,
                   VMAC_8x8, , 0, 0, 0, 0, 1, 0, 1);
SIGNED_EWISE_MAC_F(v32acc32, int, 32, v32, int8, , char, AMODE_INT, elem_32,
                   VMAC_8x8, , 0, 0, 0, 0, 1, 0, 1);
SIGNED_EWISE_MUL_F(v32acc32, int, 32, v32, int16, , short, AMODE_INT, elem_32,
                   VMAC_16x16, , 0, 0, 0, 0, 1, 0, 1);
SIGNED_EWISE_MAC_F(v32acc32, int, 32, v32, int16, , short, AMODE_INT, elem_32,
                   VMAC_16x16, , 0, 0, 0, 0, 1, 0, 1);
SIGNED_EWISE_MUL_F(v16acc64, mask64, 16, v16, int32, , short, AMODE_INT,
                   elem_16, VMAC_32x16, , 0, 0, 0, 0, 1, 0, 1);
SIGNED_EWISE_MAC_F(v16acc64, mask64, 16, v16, int32, , short, AMODE_INT,
                   elem_16, VMAC_32x16, , 0, 0, 0, 0, 1, 0, 1);
SIGNED_EWISE_MUL_F(v16acc64, mask64, 16, v16, int32, , int, AMODE_INT, elem_16,
                   VMAC_32x32, , 0, 0, 0, 0, 1, 0, 1);
SIGNED_EWISE_MAC_F(v16acc64, mask64, 16, v16, int32, , int, AMODE_INT, elem_16,
                   VMAC_32x32, , 0, 0, 0, 0, 1, 0, 1);
#undef SIGNED_EWISE_MUL_F
#undef SIGNED_EWISE_MAC_F

EWISE_MUL_F(v32accfloat, float, 32, v32float8, v32float8, __SIGN_SIGNED,
            __SIGN_SIGNED, AMODE_FP, elem_32, VMAC_8x8, , 1, 0, 0, 0);
EWISE_MUL_F(v32accfloat, float, 32, v32float16, v32float16, __SIGN_SIGNED,
            __SIGN_SIGNED, AMODE_FP, elem_32, VMAC_16x16_a, , 1, VMUL_CONV_FP,
            VMUL_CONV_FP, 0);
EWISE_MUL_F(v32accfloat, float, 32, v32bfloat16, v32float16, __SIGN_SIGNED,
            __SIGN_SIGNED, AMODE_FP, elem_32, VMAC_16x16_a, , 1, VMUL_CONV_BF,
            VMUL_CONV_FP, 0);
EWISE_MUL_F(v32accfloat, float, 32, v32float16, v32bfloat16, __SIGN_SIGNED,
            __SIGN_SIGNED, AMODE_FP, elem_32, VMAC_16x16_a, , 1, VMUL_CONV_FP,
            VMUL_CONV_BF, 0);
EWISE_MUL_F(v32accfloat, float, 32, v32bfloat16, v32bfloat16, __SIGN_SIGNED,
            __SIGN_SIGNED, AMODE_FP, elem_32, VMAC_16x16_a, , 1, VMUL_CONV_BF,
            VMUL_CONV_BF, 0);
EWISE_MUL_F(v32accfloat, float, 32, v32float, v32float, __SIGN_SIGNED,
            __SIGN_SIGNED, AMODE_FP, elem_32, VMAC_32x32, , 1, 0, 0, 0);
EWISE_MUL_F(v32accfloat, float, 32, v32int32, v32float, __SIGN_SIGNED,
            __SIGN_SIGNED, AMODE_I_FP, elem_32, VMAC_32x32, , 1, 0, 0, 0);
EWISE_MUL_F(v32accfloat, float, 32, v32uint32, v32float, __SIGN_UNSIGNED,
            __SIGN_SIGNED, AMODE_I_FP, elem_32, VMAC_32x32, , 1, 0, 0, 0);
// elem_64
MUL_NEGMUL_64(v64float16, v64float16, VMUL_CONV_FP, VMUL_CONV_FP, VMUL_CONV_FP)
MUL_NEGMUL_64(v64bfloat16, v64float16, VMUL_CONV_BF, VMUL_CONV_FP, VMUL_CONV_FP)
MUL_NEGMUL_64(v64float16, v64bfloat16, VMUL_CONV_FP, VMUL_CONV_BF, VMUL_CONV_FP)
MUL_NEGMUL_64(v64bfloat16, v64bfloat16, VMUL_CONV_BF, VMUL_CONV_BF,
              VMUL_CONV_FP)
MUL_NEGMUL_64B(v64float16, v64float16, VMUL_CONV_FP, VMUL_CONV_FP, VMUL_CONV_BF)
MUL_NEGMUL_64B(v64bfloat16, v64float16, VMUL_CONV_BF, VMUL_CONV_FP,
               VMUL_CONV_BF)
MUL_NEGMUL_64B(v64float16, v64bfloat16, VMUL_CONV_FP, VMUL_CONV_BF,
               VMUL_CONV_BF)
MUL_NEGMUL_64B(v64bfloat16, v64bfloat16, VMUL_CONV_BF, VMUL_CONV_BF,
               VMUL_CONV_BF)
#undef MUL_NEGMUL_64
#undef MUL_NEGMUL_64B
EWISE_MAC_F(v32accfloat, float, 32, v32float8, v32float8, __SIGN_SIGNED,
            __SIGN_SIGNED, AMODE_FP, elem_32, VMAC_8x8, , 1, 0, 0, 0, 1);
EWISE_MAC_F(v32accfloat, float, 32, v32float16, v32float16, __SIGN_SIGNED,
            __SIGN_SIGNED, AMODE_FP, elem_32, VMAC_16x16_a, , 1, VMUL_CONV_FP,
            VMUL_CONV_FP, 0, 1);
EWISE_MAC_F(v32accfloat, float, 32, v32bfloat16, v32float16, __SIGN_SIGNED,
            __SIGN_SIGNED, AMODE_FP, elem_32, VMAC_16x16_a, , 1, VMUL_CONV_BF,
            VMUL_CONV_FP, 0, 1);
EWISE_MAC_F(v32accfloat, float, 32, v32float16, v32bfloat16, __SIGN_SIGNED,
            __SIGN_SIGNED, AMODE_FP, elem_32, VMAC_16x16_a, , 1, VMUL_CONV_FP,
            VMUL_CONV_BF, 0, 1);
EWISE_MAC_F(v32accfloat, float, 32, v32bfloat16, v32bfloat16, __SIGN_SIGNED,
            __SIGN_SIGNED, AMODE_FP, elem_32, VMAC_16x16_a, , 1, VMUL_CONV_BF,
            VMUL_CONV_BF, 0, 1);
EWISE_MAC_F(v32accfloat, float, 32, v32float, v32float, __SIGN_SIGNED,
            __SIGN_SIGNED, AMODE_FP, elem_32, VMAC_32x32, , 1, 0, 0, 0, 1);
EWISE_MAC_F(v32accfloat, float, 32, v32int32, v32float, __SIGN_SIGNED,
            __SIGN_SIGNED, AMODE_I_FP, elem_32, VMAC_32x32, , 1, 0, 0, 0, 1);
// EWISE_MAC_F ( v32accfloat, float, 32, v32uint32   , v32float    ,
// __SIGN_UNSIGNED, __SIGN_SIGNED, AMODE_I_FP, elem_32, VMAC_32x32  , , 1, 0, 0,
// 0, 1 );

EWISE_MUL_F(v32accfloat, float, 32, v32float8, float8, __SIGN_SIGNED,
            __SIGN_SIGNED, AMODE_FP, elem_32, VMAC_8x8, , 1, 0, 0, 0);
EWISE_MUL_F(v32accfloat, float, 32, v32float16, float16, __SIGN_SIGNED,
            __SIGN_SIGNED, AMODE_FP, elem_32, VMAC_16x16_a, , 1, VMUL_CONV_FP,
            VMUL_CONV_FP, 0);
EWISE_MUL_F(v32accfloat, float, 32, v32bfloat16, float16, __SIGN_SIGNED,
            __SIGN_SIGNED, AMODE_FP, elem_32, VMAC_16x16_a, , 1, VMUL_CONV_BF,
            VMUL_CONV_FP, 0);
EWISE_MUL_F(v32accfloat, float, 32, v32float16, bfloat16, __SIGN_SIGNED,
            __SIGN_SIGNED, AMODE_FP, elem_32, VMAC_16x16_a, , 1, VMUL_CONV_FP,
            VMUL_CONV_BF, 0);
EWISE_MUL_F(v32accfloat, float, 32, v32bfloat16, bfloat16, __SIGN_SIGNED,
            __SIGN_SIGNED, AMODE_FP, elem_32, VMAC_16x16_a, , 1, VMUL_CONV_BF,
            VMUL_CONV_BF, 0);
EWISE_MUL_F(v32accfloat, float, 32, v32float, float, __SIGN_SIGNED,
            __SIGN_SIGNED, AMODE_FP, elem_32, VMAC_32x32, , 1, 0, 0, 0);
EWISE_MUL_F(v32accfloat, float, 32, v32int32, float, __SIGN_SIGNED,
            __SIGN_SIGNED, AMODE_I_FP, elem_32, VMAC_32x32, , 1, 0, 0, 0);
EWISE_MUL_F(v32accfloat, float, 32, v32uint32, float, __SIGN_UNSIGNED,
            __SIGN_SIGNED, AMODE_I_FP, elem_32, VMAC_32x32, , 1, 0, 0, 0);
#undef EWISE_MUL_F
// elem_64_vector_scalar
MUL_NEGMUL_SCL_64(v64float16, float16, VMUL_CONV_FP, VMUL_CONV_FP, VMUL_CONV_FP)
MUL_NEGMUL_SCL_64(v64bfloat16, float16, VMUL_CONV_BF, VMUL_CONV_FP,
                  VMUL_CONV_FP)
MUL_NEGMUL_SCL_64(v64float16, bfloat16, VMUL_CONV_FP, VMUL_CONV_BF,
                  VMUL_CONV_FP)
MUL_NEGMUL_SCL_64(v64bfloat16, bfloat16, VMUL_CONV_BF, VMUL_CONV_BF,
                  VMUL_CONV_FP)
MUL_NEGMUL_SCL_64B(v64float16, float16, VMUL_CONV_FP, VMUL_CONV_FP,
                   VMUL_CONV_BF)
MUL_NEGMUL_SCL_64B(v64bfloat16, float16, VMUL_CONV_BF, VMUL_CONV_FP,
                   VMUL_CONV_BF)
MUL_NEGMUL_SCL_64B(v64float16, bfloat16, VMUL_CONV_FP, VMUL_CONV_BF,
                   VMUL_CONV_BF)
MUL_NEGMUL_SCL_64B(v64bfloat16, bfloat16, VMUL_CONV_BF, VMUL_CONV_BF,
                   VMUL_CONV_BF)
#undef MUL_NEGMUL_SCL_64
#undef MUL_NEGMUL_SCL_64B
EWISE_MAC_F(v32accfloat, float, 32, v32float8, float8, __SIGN_SIGNED,
            __SIGN_SIGNED, AMODE_FP, elem_32, VMAC_8x8, , 1, 0, 0, 0, 0);
EWISE_MAC_F(v32accfloat, float, 32, v32float16, float16, __SIGN_SIGNED,
            __SIGN_SIGNED, AMODE_FP, elem_32, VMAC_16x16_a, , 1, VMUL_CONV_FP,
            VMUL_CONV_FP, 0, 0);
EWISE_MAC_F(v32accfloat, float, 32, v32bfloat16, float16, __SIGN_SIGNED,
            __SIGN_SIGNED, AMODE_FP, elem_32, VMAC_16x16_a, , 1, VMUL_CONV_BF,
            VMUL_CONV_FP, 0, 0);
EWISE_MAC_F(v32accfloat, float, 32, v32float16, bfloat16, __SIGN_SIGNED,
            __SIGN_SIGNED, AMODE_FP, elem_32, VMAC_16x16_a, , 1, VMUL_CONV_FP,
            VMUL_CONV_BF, 0, 0);
EWISE_MAC_F(v32accfloat, float, 32, v32bfloat16, bfloat16, __SIGN_SIGNED,
            __SIGN_SIGNED, AMODE_FP, elem_32, VMAC_16x16_a, , 1, VMUL_CONV_BF,
            VMUL_CONV_BF, 0, 0);
EWISE_MAC_F(v32accfloat, float, 32, v32float, float, __SIGN_SIGNED,
            __SIGN_SIGNED, AMODE_FP, elem_32, VMAC_32x32, , 1, 0, 0, 0, 0);
EWISE_MAC_F(v32accfloat, float, 32, v32int32, float, __SIGN_SIGNED,
            __SIGN_SIGNED, AMODE_I_FP, elem_32, VMAC_32x32, , 1, 0, 0, 0, 0);
// EWISE_MAC_F ( v32accfloat, float, 32, v32uint32   , float    ,
// __SIGN_UNSIGNED,
// __SIGN_SIGNED, AMODE_I_FP, elem_32, VMAC_32x32  , , 1,            0, 0, 0, 0
// );
#undef EWISE_MAC_F

// The following mac/msc intrinsics are not present in the core model,
// but they are used in applications, so no harm including them here.
#define EWISE_MAC_SCL_ACC(DATAX, DATAY)                                        \
  INTRINSIC(v32accfloat) mac_elem_32(DATAX a, DATAY b, float acc) {            \
    return mac_elem_32(a, b, broadcast_to_v32accfloat(acc));                   \
  }                                                                            \
  INTRINSIC(v32accfloat) msc_elem_32(DATAX a, DATAY b, float acc) {            \
    return msc_elem_32(a, b, broadcast_to_v32accfloat(acc));                   \
  }

EWISE_MAC_SCL_ACC(v32float8, float8)
EWISE_MAC_SCL_ACC(v32float16, float16)
EWISE_MAC_SCL_ACC(v32bfloat16, float16)
EWISE_MAC_SCL_ACC(v32float16, bfloat16)
EWISE_MAC_SCL_ACC(v32bfloat16, bfloat16)
EWISE_MAC_SCL_ACC(v32float, float)
EWISE_MAC_SCL_ACC(v32int32, float)
#undef EWISE_MAC_SCL_ACC

INTRINSIC(float) add(float a, float b) {
  // config is the default value
  return __builtin_aie4_add_fp32(a, b);
}

INTRINSIC(float) sub(float a, float b) {
  // config is the default value
  return __builtin_aie4_sub_fp32(a, b);
}
INTRINSIC(float) mul(float a, float b) {
  // config is the default value
  return __builtin_aie4_mul_fp32(a, b);
}

INTRINSIC(float) negmul(float a, float b) {
  // config is the default value
  return __builtin_aie4_negmul_fp32(a, b);
}
INTRINSIC(float) mac(float a, float b, float acc) {
  // config is the default value
  return __builtin_aie4_mac_fp32(a, b, acc);
}

INTRINSIC(float) msc(float a, float b, float acc) {
  // config is the default value
  return __builtin_aie4_msc_fp32(a, b, acc);
}

#define ADD_SUB_NEG_V32FLOAT(T)                                                \
  INTRINSIC(T) add_conf(T a, T b, int zero_acc2, int sub_acc1, int sub_acc2) { \
    int conf = aie4_compute_ewise_control(0, 0, 0, 0, zero_acc2, sub_acc1,     \
                                          sub_acc2, 0, 0, 0);                  \
    return PP_CAT4(__builtin_aie4_vadd32f_, TYPE_NAME(T), _,                   \
                   TYPE_NAME(T))(a, b, conf);                                  \
  }                                                                            \
  INTRINSIC(T) sub_conf(T a, T b, int zero_acc2, int sub_acc1, int sub_acc2) { \
    int conf = aie4_compute_ewise_control(0, 0, 0, 0, zero_acc2, sub_acc1,     \
                                          sub_acc2, 0, 0, 0);                  \
    return PP_CAT4(__builtin_aie4_vsub32f_, TYPE_NAME(T), _,                   \
                   TYPE_NAME(T))(a, b, conf);                                  \
  }                                                                            \
  INTRINSIC(T)                                                                 \
  add_conf(T a, float b, int zero_acc2, int sub_acc1, int sub_acc2) {          \
    int conf = aie4_compute_ewise_control(0, 0, 0, 0, zero_acc2, sub_acc1,     \
                                          sub_acc2, 0, 0, 0);                  \
    return PP_CAT4(__builtin_aie4_vadd32f_, TYPE_NAME(T), _,                   \
                   TYPE_NAME(float))(a, b, conf);                              \
  }                                                                            \
  INTRINSIC(T)                                                                 \
  sub_conf(T a, float b, int zero_acc2, int sub_acc1, int sub_acc2) {          \
    int conf = aie4_compute_ewise_control(0, 0, 0, 0, zero_acc2, sub_acc1,     \
                                          sub_acc2, 0, 0, 0);                  \
    return PP_CAT4(__builtin_aie4_vsub32f_, TYPE_NAME(T), _,                   \
                   TYPE_NAME(float))(a, b, conf);                              \
  }                                                                            \
  INTRINSIC(T) neg_conf(T a, int zero_in, int sub_acc2) {                      \
    int conf =                                                                 \
        aie4_compute_ewise_control(0, 0, 0, 0, zero_in, 0, sub_acc2, 0, 0, 0); \
    return PP_CAT(__builtin_aie4_vneg32f_, TYPE_NAME(T))(a, conf);             \
  }                                                                            \
  INTRINSIC(T) add(T a, T b) { return add_conf(a, b, 0, 0, 0); }               \
  INTRINSIC(T) sub(T a, T b) { return sub_conf(a, b, 0, 0, 0); }               \
  INTRINSIC(T) add(T a, float b) { return add_conf(a, b, 0, 0, 0); }           \
  INTRINSIC(T) sub(T a, float b) { return sub_conf(a, b, 0, 0, 0); }

ADD_SUB_NEG_V32FLOAT(v32float)
ADD_SUB_NEG_V32FLOAT(v32accfloat)
#undef ADD_SUB_NEG_V32FLOAT

#define ADD_SUB_V16_WRAP(T16, T32, SCALAR)                                     \
  INTRINSIC(T16)                                                               \
  add_conf(T16 a, T16 b, int zero_acc2, int sub_acc1, int sub_acc2) {          \
    return PP_CAT(extract_, T16)(add_conf(PP_CAT(set_, T32)(0, a),             \
                                          PP_CAT(set_, T32)(0, b), zero_acc2,  \
                                          sub_acc1, sub_acc2),                 \
                                 0);                                           \
  }                                                                            \
  INTRINSIC(T16)                                                               \
  sub_conf(T16 a, T16 b, int zero_acc2, int sub_acc1, int sub_acc2) {          \
    return PP_CAT(extract_, T16)(sub_conf(PP_CAT(set_, T32)(0, a),             \
                                          PP_CAT(set_, T32)(0, b), zero_acc2,  \
                                          sub_acc1, sub_acc2),                 \
                                 0);                                           \
  }                                                                            \
  INTRINSIC(T16)                                                               \
  add_conf(T16 a, SCALAR b, int zero_acc2, int sub_acc1, int sub_acc2) {       \
    return PP_CAT(extract_, T16)(                                              \
        add_conf(PP_CAT(set_, T32)(0, a), b, zero_acc2, sub_acc1, sub_acc2),   \
        0);                                                                    \
  }                                                                            \
  INTRINSIC(T16)                                                               \
  sub_conf(T16 a, SCALAR b, int zero_acc2, int sub_acc1, int sub_acc2) {       \
    return PP_CAT(extract_, T16)(                                              \
        sub_conf(PP_CAT(set_, T32)(0, a), b, zero_acc2, sub_acc1, sub_acc2),   \
        0);                                                                    \
  }                                                                            \
  INTRINSIC(T16) add(T16 a, T16 b) { return add_conf(a, b, 0, 0, 0); }         \
  INTRINSIC(T16) sub(T16 a, T16 b) { return sub_conf(a, b, 0, 0, 0); }         \
  INTRINSIC(T16) add(T16 a, SCALAR b) { return add_conf(a, b, 0, 0, 0); }      \
  INTRINSIC(T16) sub(T16 a, SCALAR b) { return sub_conf(a, b, 0, 0, 0); }

// Variant for types where add/sub(T16, T16) already exists (only scalar ops)
#define ADD_SUB_V16_WRAP_SCALAR_ONLY(T16, T32, SCALAR)                         \
  INTRINSIC(T16)                                                               \
  add_conf(T16 a, SCALAR b, int zero_acc2, int sub_acc1, int sub_acc2) {       \
    return PP_CAT(extract_, T16)(                                              \
        add_conf(PP_CAT(set_, T32)(0, a), b, zero_acc2, sub_acc1, sub_acc2),   \
        0);                                                                    \
  }                                                                            \
  INTRINSIC(T16)                                                               \
  sub_conf(T16 a, SCALAR b, int zero_acc2, int sub_acc1, int sub_acc2) {       \
    return PP_CAT(extract_, T16)(                                              \
        sub_conf(PP_CAT(set_, T32)(0, a), b, zero_acc2, sub_acc1, sub_acc2),   \
        0);                                                                    \
  }                                                                            \
  INTRINSIC(T16) add(T16 a, SCALAR b) { return add_conf(a, b, 0, 0, 0); }      \
  INTRINSIC(T16) sub(T16 a, SCALAR b) { return sub_conf(a, b, 0, 0, 0); }

ADD_SUB_V16_WRAP(v16float, v32float, float)
ADD_SUB_V16_WRAP(v16accfloat, v32accfloat, float)
#undef ADD_SUB_V16_WRAP

#define ADD_SUB_NEG_CONF_INT(TA, TB, VMAC_SIZE, N_LANES)                       \
  INTRINSIC(TA)                                                                \
  add_conf(TA a, TA b, int zero_acc2, int sub_acc1, int sub_acc2) {            \
    int conf = aie4_compute_ewise_control(                                     \
        1, 0, AMODE_INT, VMAC_SIZE, zero_acc2, sub_acc1, sub_acc2, 0, 0, 0);   \
    return PP_CAT5(__builtin_aie4_vadd##N_LANES, _, TYPE_NAME(TA), _,          \
                   TYPE_NAME(TA))(a, b, conf);                                 \
  }                                                                            \
  INTRINSIC(TA)                                                                \
  sub_conf(TA a, TA b, int zero_acc2, int sub_acc1, int sub_acc2) {            \
    int conf = aie4_compute_ewise_control(                                     \
        1, 0, AMODE_INT, VMAC_SIZE, zero_acc2, sub_acc1, sub_acc2, 0, 0, 0);   \
    return PP_CAT5(__builtin_aie4_vsub##N_LANES, _, TYPE_NAME(TA), _,          \
                   TYPE_NAME(TA))(a, b, conf);                                 \
  }                                                                            \
  INTRINSIC(TA)                                                                \
  add_conf(TA a, TB b, int zero_acc2, int sub_acc1, int sub_acc2) {            \
    int conf = aie4_compute_ewise_control(                                     \
        1, 0, AMODE_INT, VMAC_SIZE, zero_acc2, sub_acc1, sub_acc2, 0, 0, 0);   \
    return PP_CAT5(__builtin_aie4_vadd##N_LANES, _, TYPE_NAME(TA), _,          \
                   TYPE_NAME(TB))(a, b, conf);                                 \
  }                                                                            \
  INTRINSIC(TA)                                                                \
  sub_conf(TA a, TB b, int zero_acc2, int sub_acc1, int sub_acc2) {            \
    int conf = aie4_compute_ewise_control(                                     \
        1, 0, AMODE_INT, VMAC_SIZE, zero_acc2, sub_acc1, sub_acc2, 0, 0, 0);   \
    return PP_CAT5(__builtin_aie4_vsub##N_LANES, _, TYPE_NAME(TA), _,          \
                   TYPE_NAME(TB))(a, b, conf);                                 \
  }                                                                            \
  INTRINSIC(TA) neg_conf(TA a, int zero_in, int sub_acc2) {                    \
    int conf = aie4_compute_ewise_control(1, 0, AMODE_INT, VMAC_SIZE, zero_in, \
                                          0, sub_acc2, 0, 0, 0);               \
    return PP_CAT(__builtin_aie4_vneg##N_LANES##s_, TYPE_NAME(TA))(a, conf);   \
  }

#define ADD_SUB_NEG_INT(TA, TB)                                                \
  INTRINSIC(TA) add(TA a, TA b) { return add_conf(a, b, 0, 0, 0); }            \
  INTRINSIC(TA) sub(TA a, TA b) { return sub_conf(a, b, 0, 0, 0); }            \
  INTRINSIC(TA) add(TA a, TB b) { return add_conf(a, b, 0, 0, 0); }            \
  INTRINSIC(TA) sub(TA a, TB b) { return sub_conf(a, b, 0, 0, 0); }            \
  INTRINSIC(TA) neg(TA a) { return neg_conf(a, 0, 0); }

ADD_SUB_NEG_CONF_INT(v32int32, int, VMAC_16x16, 32)

INTRINSIC(v32int32) add_s(v32int32 a, v32int32 b) {
  return __builtin_aie4_vadd_s32(a, b);
}

INTRINSIC(v32int32) sub_s(v32int32 a, v32int32 b) {
  return __builtin_aie4_vsub_s32(a, b);
}

INTRINSIC(v32int32) add(v32int32 a, int b) { return add_conf(a, b, 0, 0, 0); }
INTRINSIC(v32int32) sub(v32int32 a, int b) { return sub_conf(a, b, 0, 0, 0); }
INTRINSIC(v32int32) neg_s(v32int32 a) { return __builtin_aie4_vneg_s32(a); }

ADD_SUB_V16_WRAP_SCALAR_ONLY(v16int32, v32int32, int)
#undef ADD_SUB_V16_WRAP_SCALAR_ONLY

ADD_SUB_NEG_CONF_INT(v16int64, mask64, VMAC_32x32, 64)
ADD_SUB_NEG_INT(v16int64, mask64)
ADD_SUB_NEG_CONF_INT(v32acc32, int, VMAC_16x16, 32)
ADD_SUB_NEG_INT(v32acc32, int)
ADD_SUB_NEG_CONF_INT(v16acc64, mask64, VMAC_32x32, 64)
ADD_SUB_NEG_INT(v16acc64, mask64)
#undef ADD_SUB_NEG_INT
#undef ADD_SUB_NEG_CONF_INT

#include "aie4_mmac.h"

#endif // AIE4_VMAC_H
