//===- aie4_vadd.h -------------------------------------------*- C++ -*-===//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2025 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//

#ifndef __AIE4_VADD_H__
#define __AIE4_VADD_H__

// 512b
// ------------------------------------------------------------

//! @defgroup intr_gpvectorop_add_v64int8 add/sub v64int8
//!  Vector add/sub and related intrinsics for datatype v64int8
//! @ingroup intr_gpvectorop_add
//! @{
/**
    @brief Performs an addition operation (a+b) between a vector a of type
   v64int8 and a vector b of type v64int8.
    @param [in] a    Vector a, of type v64int8.
    @param [in] b    Vector b, of type v64int8.
    @returns         Result of addition, of type v64int8.
*/
INTRINSIC(v64int8) add(v64int8 a, v64int8 b) { return (a + b); }
/**
    @brief Performs a subtraction operation (a-b) between a vector a of type
   v64int8 and a vector b of type v64int8.
    @param [in] a    Vector a, of type v64int8.
    @param [in] b    Vector b, of type v64int8.
    @returns         Result of subtraction, of type v64int8.
*/
INTRINSIC(v64int8) sub(v64int8 a, v64int8 b) { return (a - b); }

/**
    @brief Performs vector addition or subtraction. Selection of operation is
   given by *as*. If a bit of *as* is zero an addition is performed on the
   corresponding lane, else a subtraction is performed.
    @param [in] a    Vector a, of type v64int8.
    @param [in] b    Vector b, of type v64int8.
    @param [in] as   Selects if addition or subtraction of lane is performed.
    @returns         Result of operation addition or subtraction operation, of
   type v64int8.
*/
INTRINSIC(v64int8) addsub(v64int8 a, v64int8 b, unsigned long long as) {
  return __builtin_aie4_vadd8_mask_512(a, b, __SIGN_UNSIGNED, VADDSUB, as,
                                       FP32_PAR_ORDER);
}

/**
    @brief Negates vector a and returns the result. Also checks for which vector
   lanes a >= b is fulfilled.
    @param [in]  a    Vector a, of type v64int8.
    @param [out] cmp  Result of: a > 0.
    @returns          Result of negation.
*/
INTRINSIC(v64int8) neg_gtz(v64int8 a, unsigned long long &cmp) {
  return __builtin_aie4_vabs8_512(a, __SIGN_SIGNED, VNEG_GTZ, cmp);
}
/**
    @brief Negates vector a and returns the result.
    @param [in] a    Vector a, of type v64int8.
    @returns         Result of negation.
*/
INTRINSIC(v64int8) neg(v64int8 a) {
  unsigned long long cmp;
  return __builtin_aie4_vabs8_512(a, __SIGN_SIGNED, VNEG_GTZ, cmp);
}
//! @}

//! @defgroup intr_gpvectorop_max_v64int8 min/max v64int8
//!  Vector min/max and combined intrinsics for datatype v64int8
//! @ingroup intr_gpvectorop_max
//! @{

// ------------------------------------------------------------

/**
    @brief Computes the subtraction operation among two vectors of type v64int8.
   Also performs lane-wise a < b operation.
    @param [in]  a    Vector a, of type v64int8.
    @param [in]  b    Vector b, of type v64int8.
    @param [out] cmp  Result of < operation.
    @returns          Result of subtraction, of type v64int8.
*/
INTRINSIC(v64int8)
sub_lt(v64int8 a, v64int8 b, unsigned long long &cmp) // static sign
{
  return __builtin_aie4_vadd8_512(a, b, __SIGN_SIGNED, VSUB_LT, FP32_PAR_ORDER,
                                  cmp);
}
/**
    @brief Computes the subtraction operation among two vectors of type v64int8.
   Also performs lane-wise a < b operation.
    @param [in]  a    Vector a, of type v64int8.
    @param [in]  b    Vector b, of type v64int8.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @param [out] cmp  Result of < operation.
    @returns          Result of subtraction, of type v64int8.
*/
INTRINSIC(v64int8)
sub_lt(v64int8 a, v64int8 b, bool sgn, unsigned long long &cmp) // dynamic sign
{
  return __builtin_aie4_vadd8_512(a, b, (uint1_t)sgn, VSUB_LT, FP32_PAR_ORDER,
                                  cmp);
}

/**
    @brief Computes the subtraction operation among two vectors of type v64int8.
   Also performs lane-wise a >= b operation.
    @param [in]  a    Vector a, of type v64int8.
    @param [in]  b    Vector b, of type v64int8.
    @param [out] cmp  Result of >= operation.
    @returns          Result of subtraction, of type v64int8.
*/
INTRINSIC(v64int8)
sub_ge(v64int8 a, v64int8 b, unsigned long long &cmp) // static sign
{
  return __builtin_aie4_vadd8_512(a, b, __SIGN_SIGNED, VSUB_GE, FP32_PAR_ORDER,
                                  cmp);
}
/**
    @brief Computes the subtraction operation among two vectors of type v64int8.
   Also performs lane-wise a >= b operation.
    @param [in]  a    Vector a, of type v64int8.
    @param [in]  b    Vector b, of type v64int8.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @param [out] cmp  Result of >= operation.
    @returns          Result of subtraction, of type v64int8.
*/
INTRINSIC(v64int8)
sub_ge(v64int8 a, v64int8 b, bool sgn, unsigned long long &cmp) // dynamic sign
{
  return __builtin_aie4_vadd8_512(a, b, (uint1_t)sgn, VSUB_GE, FP32_PAR_ORDER,
                                  cmp);
}

/**
    @brief Computes the maxdiff operation among two vectors of type v64int8.
   Also performs lane-wise a < b operation.
    @param [in]  a    Vector a, of type v64int8.
    @param [in]  b    Vector b, of type v64int8.
    @param [out] cmp  Result of < operation.
    @returns          Result of maxdiff, of type v64int8.
*/
INTRINSIC(v64int8)
maxdiff_lt(v64int8 a, v64int8 b, unsigned long long &cmp) // static sign
{
  return __builtin_aie4_vadd8_512(a, b, __SIGN_SIGNED, VMAXDIFF_LT,
                                  FP32_PAR_ORDER, cmp);
}
/**
    @brief Computes the maxdiff operation among two vectors of type v64int8.
   Also performs lane-wise a < b operation.
    @param [in]  a    Vector a, of type v64int8.
    @param [in]  b    Vector b, of type v64int8.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @param [out] cmp  Result of < operation.
    @returns          Result of maxdiff, of type v64int8.
*/
INTRINSIC(v64int8)
maxdiff_lt(v64int8 a, v64int8 b, bool sgn,
           unsigned long long &cmp) // dynamic sign
{
  return __builtin_aie4_vadd8_512(a, b, (uint1_t)sgn, VMAXDIFF_LT,
                                  FP32_PAR_ORDER, cmp);
}

/**
    @brief Computes the maxdiff operation among two vectors of type v64int8.
    @param [in]  a           Vector a, of type v64int8.
    @param [in]  b           Vector b, of type v64int8.
    @returns                 Result of maxdiff, of type v64int8.
*/
INTRINSIC(v64int8)
maxdiff(v64int8 a, v64int8 b) // static sign
{
  unsigned long long cmp;
  return maxdiff_lt(a, b, cmp);
}
/**
    @brief Computes the maxdiff operation among two vectors of type v64int8.
    @param [in]  a    Vector a, of type v64int8.
    @param [in]  b    Vector b, of type v64int8.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @returns          Result of maxdiff, of type v64int8.
*/
INTRINSIC(v64int8)
maxdiff(v64int8 a, v64int8 b, bool sgn) // dynamic sign
{
  unsigned long long cmp;
  return maxdiff_lt(a, b, sgn, cmp);
}

/**
    @brief Computes the minimum operation among two vectors of type v64int8.
   Also performs lane-wise a >= b operation.
    @param [in]  a    Vector a, of type v64int8.
    @param [in]  b    Vector b, of type v64int8.
    @param [out] cmp  Result of >= operation.
    @returns          Result of minimum, of type v64int8.
*/
INTRINSIC(v64int8)
min_ge(v64int8 a, v64int8 b, unsigned long long &cmp) // static sign
{
  return __builtin_aie4_vadd8_512(a, b, __SIGN_SIGNED, VMIN_GE, FP32_PAR_ORDER,
                                  cmp);
}
/**
    @brief Computes the minimum operation among two vectors of type v64int8.
   Also performs lane-wise a >= b operation.
    @param [in]  a    Vector a, of type v64int8.
    @param [in]  b    Vector b, of type v64int8.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @param [out] cmp  Result of >= operation.
    @returns          Result of minimum, of type v64int8.
*/
INTRINSIC(v64int8)
min_ge(v64int8 a, v64int8 b, bool sgn, unsigned long long &cmp) // dynamic sign
{
  return __builtin_aie4_vadd8_512(a, b, (uint1_t)sgn, VMIN_GE, FP32_PAR_ORDER,
                                  cmp);
}

/**
    @brief Computes the minimum operation among two vectors of type v64int8.
    @param [in]  a           Vector a, of type v64int8.
    @param [in]  b           Vector b, of type v64int8.
    @returns                 Result of minimum, of type v64int8.
*/
INTRINSIC(v64int8)
min(v64int8 a, v64int8 b) // static sign
{
  unsigned long long cmp;
  return min_ge(a, b, cmp);
}
/**
    @brief Computes the minimum operation among two vectors of type v64int8.
    @param [in]  a    Vector a, of type v64int8.
    @param [in]  b    Vector b, of type v64int8.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @returns          Result of minimum, of type v64int8.
*/
INTRINSIC(v64int8)
min(v64int8 a, v64int8 b, bool sgn) // dynamic sign
{
  unsigned long long cmp;
  return min_ge(a, b, sgn, cmp);
}

/**
    @brief Computes the maximum operation among two vectors of type v64int8.
   Also performs lane-wise a < b operation.
    @param [in]  a    Vector a, of type v64int8.
    @param [in]  b    Vector b, of type v64int8.
    @param [out] cmp  Result of < operation.
    @returns          Result of maximum, of type v64int8.
*/
INTRINSIC(v64int8)
max_lt(v64int8 a, v64int8 b, unsigned long long &cmp) // static sign
{
  return __builtin_aie4_vadd8_512(a, b, __SIGN_SIGNED, VMAX_LT, FP32_PAR_ORDER,
                                  cmp);
}
/**
    @brief Computes the maximum operation among two vectors of type v64int8.
   Also performs lane-wise a < b operation.
    @param [in]  a    Vector a, of type v64int8.
    @param [in]  b    Vector b, of type v64int8.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @param [out] cmp  Result of < operation.
    @returns          Result of maximum, of type v64int8.
*/
INTRINSIC(v64int8)
max_lt(v64int8 a, v64int8 b, bool sgn, unsigned long long &cmp) // dynamic sign
{
  return __builtin_aie4_vadd8_512(a, b, (uint1_t)sgn, VMAX_LT, FP32_PAR_ORDER,
                                  cmp);
}

/**
    @brief Computes the maximum operation among two vectors of type v64int8.
    @param [in]  a           Vector a, of type v64int8.
    @param [in]  b           Vector b, of type v64int8.
    @returns                 Result of maximum, of type v64int8.
*/
INTRINSIC(v64int8)
max(v64int8 a, v64int8 b) // static sign
{
  unsigned long long cmp;
  return max_lt(a, b, cmp);
}
/**
    @brief Computes the maximum operation among two vectors of type v64int8.
    @param [in]  a    Vector a, of type v64int8.
    @param [in]  b    Vector b, of type v64int8.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @returns          Result of maximum, of type v64int8.
*/
INTRINSIC(v64int8)
max(v64int8 a, v64int8 b, bool sgn) // dynamic sign
{
  unsigned long long cmp;
  return max_lt(a, b, sgn, cmp);
}

//! @}

//! @defgroup intr_gpvectorop_logic_v64int8 bitwise v64int8
//!  Vector bitwise operations for datatype v64int8
//! @ingroup intr_gpvectorop_logic

// ------------------------------------------------------------
//! @{

/**
    @brief Performs a bitwise AND operation between a vector a of type v64int8
   and a vector b of type v64int8.
    @param [in] a    Vector a, of type v64int8.
    @param [in] b    Vector b, of type v64int8.
    @returns         Result of bitwise AND operation, of type v64int8.
*/
INTRINSIC(v64int8) band(v64int8 a, v64int8 b) { return a & b; }

/**
    @brief Performs a bitwise OR operation between a vector a of type v64int8
   and a vector b of type v64int8.
    @param [in] a    Vector a, of type v64int8.
    @param [in] b    Vector b, of type v64int8.
    @returns         Result of bitwise OR operation, of type v64int8.
*/
INTRINSIC(v64int8) bor(v64int8 a, v64int8 b) { return a | b; }

/**
    @brief Performs a bitwise XOR operation between a vector a of type v64int8
   and a vector b of type v64int8.
    @param [in] a    Vector a, of type v64int8.
    @param [in] b    Vector b, of type v64int8.
    @returns         Result of bitwise XOR operation, of type v64int8.
*/
INTRINSIC(v64int8) bxor(v64int8 a, v64int8 b) { return a ^ b; }

/**
    @brief Performs bitwise negation of a vector a of type v64int8. Also checks
   for which vector lanes (a < 0) is fulfilled.
    @param [in]  a    Vector a, of type v64int8.
    @param [out] cmp  Result of: a < 0.
    @returns          Result of bitwise negation
*/
INTRINSIC(v64int8)
bneg_ltz(v64int8 a, unsigned long long &cmp) // static sign
{
  v64int8 r = __builtin_aie4_vabs8_512(a, __SIGN_SIGNED, VBNEG_LTZ, cmp);
  return r;
}

/**
    @brief Performs bitwise negation. Also checks for which vector lanes (a < 0)
   is fulfilled.
    @param [in]  a    Vector a, of type v64int8.
    @param [in]  sgn  Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @param [out] cmp  Result of: a < 0.
    @returns          Result of bitwise negation.
*/
INTRINSIC(v64int8)
bneg_ltz(v64int8 a, bool sgn, unsigned long long &cmp) // dynamic sign
{
  v64int8 r = __builtin_aie4_vabs8_512(a, __SIGN_SIGNED, VBNEG_LTZ, cmp);
  unsigned long long zero_mask{};
  cmp = sgn ? cmp : zero_mask;
  return r;
}

/**
    @brief Performs bitwise negation of a vector a of type v64int8.
    @param a    Vector a, of type v64int8.
    @returns    Result of operation bitwise negation.
*/
INTRINSIC(v64int8) bneg(v64int8 a) {
  unsigned long long cmp;
  v64int8 r = bneg_ltz(a, cmp);
  return r;
}

///! @defgroup intr_gpvectorop_abs_v64int8 abs v64int8
//!  Vector absolute value intrinsics for datatype v64int8
//! @ingroup intr_gpvectorop_abs

// ------------------------------------------------------------
//! @{
/**
    @brief Returns the lane-wise absolute value of a vector a of type v64int8.
   Also checks for which vector lanes (a > 0) is fulfilled.
    @param [in]  a    Vector a, of type v64int8.
    @param [out] cmp  Result of: a > 0
    @returns          Result of: abs(a)
*/
INTRINSIC(v64int8)
abs_gtz(v64int8 a, unsigned long long &cmp) // static sign
{
  return __builtin_aie4_vabs8_512(a, __SIGN_SIGNED, VABS_GTZ, cmp);
}

/**
    @brief Returns the lane-wise absolute value of a vector a of type v64int8.
   Also checks for which vector lanes (a > 0) is fulfilled.
    @param [in]  a    Vector a, of type v64int8.
    @param [in]  sgn  Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @param [out] cmp  Result of: a > 0
    @returns          Result of: abs(a)
*/
INTRINSIC(v64int8)
abs_gtz(v64int8 a, bool sgn, unsigned long long &cmp) // dynamic sign
{
  return __builtin_aie4_vabs8_512(a, (uint1_t)sgn, VABS_GTZ, cmp);
}

/**
    @brief Returns the lane-wise absolute value of a vector a of type v64int8.
    @param [in] a    Vector a, of type v64int8.
    @returns         Result of: abs(a)
*/
INTRINSIC(v64int8)
abs(v64int8 a) // static sign
{
  unsigned long long cmp;
  return abs_gtz(a, cmp);
}

/**
    @brief Returns the lane-wise absolute value of a vector a of type v64int8.
    @param [in] a    Vector a, of type v64int8.
    @param [in] sgn  Sign flag indicating whether vector a is signed (1) or
   unsigned (0).
    @returns         Result of: abs(a)
*/
INTRINSIC(v64int8)
abs(v64int8 a, bool sgn) // dynamic sign
{
  unsigned long long cmp;
  return abs_gtz(a, sgn, cmp);
}

//! @}

// ------------------------------------------------------------
//! @defgroup intr_gpvectorop_cmp_v64int8 cmp v64int8
//!  Vector comparison intrinsics for datatype v64int8
//! @ingroup intr_gpvectorop_cmp
//! @{
/**
    @brief Checks for which vector lanes a < b is fulfilled.
    @param [in] a    Vector a, of type v64int8.
    @param [in] b    Vector b, of type v64int8.
    @returns         Result of: a < b.
*/
INTRINSIC(unsigned long long)
lt(v64int8 a, v64int8 b) // static sign
{
  unsigned long long cmp;
  __builtin_aie4_vadd8_512(a, b, __SIGN_SIGNED, VLT, FP32_PAR_ORDER, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a >= b is fulfilled.
    @param [in] a    Vector a, of type v64int8.
    @param [in] b    Vector b, of type v64int8.
    @returns         Result of: a >= b.
*/
INTRINSIC(unsigned long long)
ge(v64int8 a, v64int8 b) // static sign
{
  unsigned long long cmp;
  __builtin_aie4_vadd8_512(a, b, __SIGN_SIGNED, VGE, FP32_PAR_ORDER, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a <= b is fulfilled.
    @param [in] a    Vector a, of type v64int8.
    @param [in] b    Vector b, of type v64int8.
    @returns         Result of: a <= b.
*/
INTRINSIC(unsigned long long) le(v64int8 a, v64int8 b) { return ge(b, a); }

/**
    @brief Checks for which vector lanes a > b is fulfilled.
    @param [in] a    Vector a, of type v64int8.
    @param [in] b    Vector b, of type v64int8.
    @returns         Result of: a > b.
*/
INTRINSIC(unsigned long long) gt(v64int8 a, v64int8 b) { return lt(b, a); }

/**
    @brief Checks for which vector lanes a < b is fulfilled.
    @param [in] a    Vector a, of type v64int8.
    @param [in] b    Vector b, of type v64int8.
    @param [in] sgn  Sign flag indicating whether vectors a and b are signed (1)
   or unsigned (0).
    @returns         Result of: a < b.
*/
INTRINSIC(unsigned long long)
lt(v64int8 a, v64int8 b, bool sgn) // dynamic sign
{
  unsigned long long cmp;
  __builtin_aie4_vadd8_512(a, b, (uint1_t)sgn, VLT, FP32_PAR_ORDER, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a >= b is fulfilled.
    @param [in] a    Vector a, of type v64int8.
    @param [in] b    Vector b, of type v64int8.
    @param [in] sgn  Sign flag indicating whether vectors a and b are signed (1)
   or unsigned (0).
    @returns         Result of: a >= b.
*/
INTRINSIC(unsigned long long)
ge(v64int8 a, v64int8 b, bool sgn) // dynamic sign
{
  unsigned long long cmp;
  __builtin_aie4_vadd8_512(a, b, (uint1_t)sgn, VGE, FP32_PAR_ORDER, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a <= b is fulfilled.
    @param [in] a    Vector a, of type v64int8.
    @param [in] b    Vector b, of type v64int8.
    @param [in] sgn  Sign flag indicating whether vectors a and b are signed (1)
   or unsigned (0).
    @returns         Result of: a <= b.
*/
INTRINSIC(unsigned long long) le(v64int8 a, v64int8 b, bool sgn) {
  return ge(b, a, sgn);
}
/**
    @brief Checks for which vector lanes a > b is fulfilled.
    @param [in] a    Vector a, of type v64int8.
    @param [in] b    Vector b, of type v64int8.
    @param [in] sgn  Sign flag indicating whether vectors a and b are signed (1)
   or unsigned (0).
    @returns         Result of: a > b.
*/
INTRINSIC(unsigned long long) gt(v64int8 a, v64int8 b, bool sgn) {
  return lt(b, a, sgn);
}

/**
    @brief Checks for which vector lanes a < 0 is fulfilled.
    @param [in] a    Vector a, of type v64int8.
    @returns         Result of: a < 0.
*/
INTRINSIC(unsigned long long)
ltz(v64int8 a) // static sign
{
  unsigned long long cmp;
  bneg_ltz(a, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a < 0 is fulfilled.
    @param [in] a    Vector a, of type v64int8.
    @param [in] sgn  Sign flag indicating whether vectors a and b are signed (1)
   or unsigned (0).
    @returns         Result of: a < 0.
*/
INTRINSIC(unsigned long long)
ltz(v64int8 a, bool sgn) // dynamic sign
{
  unsigned long long cmp;
  bneg_ltz(a, sgn, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a > 0 is fulfilled.
    @param [in] a    Vector a, of type v64int8.
    @returns         Result of: a > 0.
*/
INTRINSIC(unsigned long long)
gtz(v64int8 a) // static sign
{
  unsigned long long cmp;
  abs_gtz(a, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a > 0 is fulfilled.
    @param [in] a    Vector a, of type v64int8.
    @param [in] sgn  Sign flag indicating whether vectors a and b are signed (1)
   or unsigned (0).
    @returns         Result of: a > 0.
*/
INTRINSIC(unsigned long long)
gtz(v64int8 a, bool sgn) // dynamic sign
{
  unsigned long long cmp;
  abs_gtz(a, sgn, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a == 0 is fulfilled.
    @param [in] a    Vector a, of type v64int8.
    @returns         Result of: a == 0.
*/
INTRINSIC(unsigned long long) eqz(v64int8 a) {
  unsigned long long cmp;
  __builtin_aie4_vabs8_512(a, __SIGN_SIGNED, VEQZ, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a == b is fulfilled.
    @param [in] a    Vector a, of type v64int8.
    @param [in] b    Vector b, of type v64int8.
    @returns         Result of: a == b.
*/
INTRINSIC(unsigned long long) eq(v64int8 a, v64int8 b) {
  return eqz(sub(a, b));
}

/**
    @brief Checks for which vector lanes a != b is fulfilled.
    @param [in] a    Vector a, of type v64int8.
    @param [in] b    Vector b, of type v64int8.
    @returns         Result of: a != b.
*/
INTRINSIC(unsigned long long) ne(v64int8 a, v64int8 b) {
  return eq(a, b) ^ 0xffffffffffffffffLL;
}
//! @}

// ------------------------------------------------------------
//! @defgroup intr_gpvectorop_sel_v64int8 select v64int8
//!  Vector selection intrinsics for datatype v64int8
//! @ingroup intr_gpvectorop_sel
//! @{
/**
    @brief Performs lane wise selection between vectors a and b. If a bit of
   *sel* if zero the lane of vector a is selected, else the lane of vector b is
   selected.
    @param [in] a    Vector a, of type v64int8.
    @param [in] b    Vector b, of type v64int8.
    @param [in] sel  Selection condition.
    @returns         Result of the selection.
*/
INTRINSIC(v64int8) sel(v64int8 a, v64int8 b, unsigned long long sel) {
  return __builtin_aie4_vadd8_mask_512(a, b, __SIGN_UNSIGNED, VSEL, sel,
                                       FP32_PAR_ORDER);
}

//! @}
// ------------------------------------------------------------

//! @defgroup intr_gpvectorop_add_v64uint8 add/sub v64uint8
//!  Vector add/sub and related intrinsics for datatype v64uint8
//! @ingroup intr_gpvectorop_add
//! @{
/**
    @brief Performs an addition operation (a+b) between a vector a of type
   v64uint8 and a vector b of type v64uint8.
    @param [in] a    Vector a, of type v64uint8.
    @param [in] b    Vector b, of type v64uint8.
    @returns         Result of addition, of type v64uint8.
*/
INTRINSIC(v64uint8) add(v64uint8 a, v64uint8 b) { return (a + b); }
/**
    @brief Performs a subtraction operation (a-b) between a vector a of type
   v64uint8 and a vector b of type v64uint8.
    @param [in] a    Vector a, of type v64uint8.
    @param [in] b    Vector b, of type v64uint8.
    @returns         Result of subtraction, of type v64uint8.
*/
INTRINSIC(v64uint8) sub(v64uint8 a, v64uint8 b) { return (a - b); }

/**
    @brief Performs vector addition or subtraction. Selection of operation is
   given by *as*. If a bit of *as* is zero an addition is performed on the
   corresponding lane, else a subtraction is performed.
    @param [in] a    Vector a, of type v64uint8.
    @param [in] b    Vector b, of type v64uint8.
    @param [in] as   Selects if addition or subtraction of lane is performed.
    @returns         Result of operation addition or subtraction operation, of
   type v64uint8.
*/
INTRINSIC(v64uint8) addsub(v64uint8 a, v64uint8 b, unsigned long long as) {
  return __builtin_aie4_vadd8_mask_512(a, b, __SIGN_UNSIGNED, VADDSUB, as,
                                       FP32_PAR_ORDER);
}

/**
    @brief Negates vector a and returns the result. Also checks for which vector
   lanes a >= b is fulfilled.
    @param [in]  a    Vector a, of type v64uint8.
    @param [out] cmp  Result of: a > 0.
    @returns          Result of negation.
*/
INTRINSIC(v64uint8) neg_gtz(v64uint8 a, unsigned long long &cmp) {
  return __builtin_aie4_vabs8_512(a, __SIGN_SIGNED, VNEG_GTZ, cmp);
}
/**
    @brief Negates vector a and returns the result.
    @param [in] a    Vector a, of type v64uint8.
    @returns         Result of negation.
*/
INTRINSIC(v64uint8) neg(v64uint8 a) {
  unsigned long long cmp;
  return __builtin_aie4_vabs8_512(a, __SIGN_SIGNED, VNEG_GTZ, cmp);
}
//! @}

//! @defgroup intr_gpvectorop_max_v64uint8 min/max v64uint8
//!  Vector min/max and combined intrinsics for datatype v64uint8
//! @ingroup intr_gpvectorop_max
//! @{

// ------------------------------------------------------------

/**
    @brief Computes the subtraction operation among two vectors of type
   v64uint8. Also performs lane-wise a < b operation.
    @param [in]  a    Vector a, of type v64uint8.
    @param [in]  b    Vector b, of type v64uint8.
    @param [out] cmp  Result of < operation.
    @returns          Result of subtraction, of type v64uint8.
*/
INTRINSIC(v64uint8)
sub_lt(v64uint8 a, v64uint8 b, unsigned long long &cmp) // static sign
{
  return __builtin_aie4_vadd8_512(a, b, __SIGN_UNSIGNED, VSUB_LT,
                                  FP32_PAR_ORDER, cmp);
}
/**
    @brief Computes the subtraction operation among two vectors of type
   v64uint8. Also performs lane-wise a < b operation.
    @param [in]  a    Vector a, of type v64uint8.
    @param [in]  b    Vector b, of type v64uint8.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @param [out] cmp  Result of < operation.
    @returns          Result of subtraction, of type v64uint8.
*/
INTRINSIC(v64uint8)
sub_lt(v64uint8 a, v64uint8 b, bool sgn,
       unsigned long long &cmp) // dynamic sign
{
  return __builtin_aie4_vadd8_512(a, b, (uint1_t)sgn, VSUB_LT, FP32_PAR_ORDER,
                                  cmp);
}

/**
    @brief Computes the subtraction operation among two vectors of type
   v64uint8. Also performs lane-wise a >= b operation.
    @param [in]  a    Vector a, of type v64uint8.
    @param [in]  b    Vector b, of type v64uint8.
    @param [out] cmp  Result of >= operation.
    @returns          Result of subtraction, of type v64uint8.
*/
INTRINSIC(v64uint8)
sub_ge(v64uint8 a, v64uint8 b, unsigned long long &cmp) // static sign
{
  return __builtin_aie4_vadd8_512(a, b, __SIGN_UNSIGNED, VSUB_GE,
                                  FP32_PAR_ORDER, cmp);
}
/**
    @brief Computes the subtraction operation among two vectors of type
   v64uint8. Also performs lane-wise a >= b operation.
    @param [in]  a    Vector a, of type v64uint8.
    @param [in]  b    Vector b, of type v64uint8.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @param [out] cmp  Result of >= operation.
    @returns          Result of subtraction, of type v64uint8.
*/
INTRINSIC(v64uint8)
sub_ge(v64uint8 a, v64uint8 b, bool sgn,
       unsigned long long &cmp) // dynamic sign
{
  return __builtin_aie4_vadd8_512(a, b, (uint1_t)sgn, VSUB_GE, FP32_PAR_ORDER,
                                  cmp);
}

/**
    @brief Computes the maxdiff operation among two vectors of type v64uint8.
   Also performs lane-wise a < b operation.
    @param [in]  a    Vector a, of type v64uint8.
    @param [in]  b    Vector b, of type v64uint8.
    @param [out] cmp  Result of < operation.
    @returns          Result of maxdiff, of type v64uint8.
*/
INTRINSIC(v64uint8)
maxdiff_lt(v64uint8 a, v64uint8 b, unsigned long long &cmp) // static sign
{
  return __builtin_aie4_vadd8_512(a, b, __SIGN_UNSIGNED, VMAXDIFF_LT,
                                  FP32_PAR_ORDER, cmp);
}
/**
    @brief Computes the maxdiff operation among two vectors of type v64uint8.
   Also performs lane-wise a < b operation.
    @param [in]  a    Vector a, of type v64uint8.
    @param [in]  b    Vector b, of type v64uint8.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @param [out] cmp  Result of < operation.
    @returns          Result of maxdiff, of type v64uint8.
*/
INTRINSIC(v64uint8)
maxdiff_lt(v64uint8 a, v64uint8 b, bool sgn,
           unsigned long long &cmp) // dynamic sign
{
  return __builtin_aie4_vadd8_512(a, b, (uint1_t)sgn, VMAXDIFF_LT,
                                  FP32_PAR_ORDER, cmp);
}

/**
    @brief Computes the maxdiff operation among two vectors of type v64uint8.
    @param [in]  a           Vector a, of type v64uint8.
    @param [in]  b           Vector b, of type v64uint8.
    @returns                 Result of maxdiff, of type v64uint8.
*/
INTRINSIC(v64uint8)
maxdiff(v64uint8 a, v64uint8 b) // static sign
{
  unsigned long long cmp;
  return maxdiff_lt(a, b, cmp);
}
/**
    @brief Computes the maxdiff operation among two vectors of type v64uint8.
    @param [in]  a    Vector a, of type v64uint8.
    @param [in]  b    Vector b, of type v64uint8.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @returns          Result of maxdiff, of type v64uint8.
*/
INTRINSIC(v64uint8)
maxdiff(v64uint8 a, v64uint8 b, bool sgn) // dynamic sign
{
  unsigned long long cmp;
  return maxdiff_lt(a, b, sgn, cmp);
}

/**
    @brief Computes the minimum operation among two vectors of type v64uint8.
   Also performs lane-wise a >= b operation.
    @param [in]  a    Vector a, of type v64uint8.
    @param [in]  b    Vector b, of type v64uint8.
    @param [out] cmp  Result of >= operation.
    @returns          Result of minimum, of type v64uint8.
*/
INTRINSIC(v64uint8)
min_ge(v64uint8 a, v64uint8 b, unsigned long long &cmp) // static sign
{
  return __builtin_aie4_vadd8_512(a, b, __SIGN_UNSIGNED, VMIN_GE,
                                  FP32_PAR_ORDER, cmp);
}
/**
    @brief Computes the minimum operation among two vectors of type v64uint8.
   Also performs lane-wise a >= b operation.
    @param [in]  a    Vector a, of type v64uint8.
    @param [in]  b    Vector b, of type v64uint8.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @param [out] cmp  Result of >= operation.
    @returns          Result of minimum, of type v64uint8.
*/
INTRINSIC(v64uint8)
min_ge(v64uint8 a, v64uint8 b, bool sgn,
       unsigned long long &cmp) // dynamic sign
{
  return __builtin_aie4_vadd8_512(a, b, (uint1_t)sgn, VMIN_GE, FP32_PAR_ORDER,
                                  cmp);
}

/**
    @brief Computes the minimum operation among two vectors of type v64uint8.
    @param [in]  a           Vector a, of type v64uint8.
    @param [in]  b           Vector b, of type v64uint8.
    @returns                 Result of minimum, of type v64uint8.
*/
INTRINSIC(v64uint8)
min(v64uint8 a, v64uint8 b) // static sign
{
  unsigned long long cmp;
  return min_ge(a, b, cmp);
}
/**
    @brief Computes the minimum operation among two vectors of type v64uint8.
    @param [in]  a    Vector a, of type v64uint8.
    @param [in]  b    Vector b, of type v64uint8.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @returns          Result of minimum, of type v64uint8.
*/
INTRINSIC(v64uint8)
min(v64uint8 a, v64uint8 b, bool sgn) // dynamic sign
{
  unsigned long long cmp;
  return min_ge(a, b, sgn, cmp);
}

/**
    @brief Computes the maximum operation among two vectors of type v64uint8.
   Also performs lane-wise a < b operation.
    @param [in]  a    Vector a, of type v64uint8.
    @param [in]  b    Vector b, of type v64uint8.
    @param [out] cmp  Result of < operation.
    @returns          Result of maximum, of type v64uint8.
*/
INTRINSIC(v64uint8)
max_lt(v64uint8 a, v64uint8 b, unsigned long long &cmp) // static sign
{
  return __builtin_aie4_vadd8_512(a, b, __SIGN_UNSIGNED, VMAX_LT,
                                  FP32_PAR_ORDER, cmp);
}
/**
    @brief Computes the maximum operation among two vectors of type v64uint8.
   Also performs lane-wise a < b operation.
    @param [in]  a    Vector a, of type v64uint8.
    @param [in]  b    Vector b, of type v64uint8.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @param [out] cmp  Result of < operation.
    @returns          Result of maximum, of type v64uint8.
*/
INTRINSIC(v64uint8)
max_lt(v64uint8 a, v64uint8 b, bool sgn,
       unsigned long long &cmp) // dynamic sign
{
  return __builtin_aie4_vadd8_512(a, b, (uint1_t)sgn, VMAX_LT, FP32_PAR_ORDER,
                                  cmp);
}

/**
    @brief Computes the maximum operation among two vectors of type v64uint8.
    @param [in]  a           Vector a, of type v64uint8.
    @param [in]  b           Vector b, of type v64uint8.
    @returns                 Result of maximum, of type v64uint8.
*/
INTRINSIC(v64uint8)
max(v64uint8 a, v64uint8 b) // static sign
{
  unsigned long long cmp;
  return max_lt(a, b, cmp);
}
/**
    @brief Computes the maximum operation among two vectors of type v64uint8.
    @param [in]  a    Vector a, of type v64uint8.
    @param [in]  b    Vector b, of type v64uint8.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @returns          Result of maximum, of type v64uint8.
*/
INTRINSIC(v64uint8)
max(v64uint8 a, v64uint8 b, bool sgn) // dynamic sign
{
  unsigned long long cmp;
  return max_lt(a, b, sgn, cmp);
}

//! @}

//! @defgroup intr_gpvectorop_logic_v64uint8 bitwise v64uint8
//!  Vector bitwise operations for datatype v64uint8
//! @ingroup intr_gpvectorop_logic

// ------------------------------------------------------------
//! @{

/**
    @brief Performs a bitwise AND operation between a vector a of type v64uint8
   and a vector b of type v64uint8.
    @param [in] a    Vector a, of type v64uint8.
    @param [in] b    Vector b, of type v64uint8.
    @returns         Result of bitwise AND operation, of type v64uint8.
*/
INTRINSIC(v64uint8) band(v64uint8 a, v64uint8 b) { return a & b; }

/**
    @brief Performs a bitwise OR operation between a vector a of type v64uint8
   and a vector b of type v64uint8.
    @param [in] a    Vector a, of type v64uint8.
    @param [in] b    Vector b, of type v64uint8.
    @returns         Result of bitwise OR operation, of type v64uint8.
*/
INTRINSIC(v64uint8) bor(v64uint8 a, v64uint8 b) { return a | b; }

/**
    @brief Performs a bitwise XOR operation between a vector a of type v64uint8
   and a vector b of type v64uint8.
    @param [in] a    Vector a, of type v64uint8.
    @param [in] b    Vector b, of type v64uint8.
    @returns         Result of bitwise XOR operation, of type v64uint8.
*/
INTRINSIC(v64uint8) bxor(v64uint8 a, v64uint8 b) { return a ^ b; }

/**
    @brief Performs bitwise negation of a vector a of type v64uint8. Also checks
   for which vector lanes (a < 0) is fulfilled.
    @param [in]  a    Vector a, of type v64uint8.
    @param [out] cmp  Result of: a < 0.
    @returns          Result of bitwise negation
    @note  Unsigned values never fulfill (a < 0), so cmp will always be set to
   0.
*/
INTRINSIC(v64uint8)
bneg_ltz(v64uint8 a, unsigned long long &cmp) // static sign
{
  v64uint8 r = __builtin_aie4_vabs8_512(a, __SIGN_SIGNED, VBNEG_LTZ, cmp);
  unsigned long long zero_mask{};
  cmp = zero_mask;
  return r;
}

/**
    @brief Performs bitwise negation. Also checks for which vector lanes (a < 0)
   is fulfilled.
    @param [in]  a    Vector a, of type v64uint8.
    @param [in]  sgn  Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @param [out] cmp  Result of: a < 0.
    @returns          Result of bitwise negation.
*/
INTRINSIC(v64uint8)
bneg_ltz(v64uint8 a, bool sgn, unsigned long long &cmp) // dynamic sign
{
  v64uint8 r = __builtin_aie4_vabs8_512(a, __SIGN_SIGNED, VBNEG_LTZ, cmp);
  unsigned long long zero_mask{};
  cmp = sgn ? cmp : zero_mask;
  return r;
}

/**
    @brief Performs bitwise negation of a vector a of type v64uint8.
    @param a    Vector a, of type v64uint8.
    @returns    Result of operation bitwise negation.
*/
INTRINSIC(v64uint8) bneg(v64uint8 a) {
  unsigned long long cmp;
  v64uint8 r = bneg_ltz(a, cmp);
  return r;
}

///! @defgroup intr_gpvectorop_abs_v64uint8 abs v64uint8
//!  Vector absolute value intrinsics for datatype v64uint8
//! @ingroup intr_gpvectorop_abs

// ------------------------------------------------------------
//! @{
/**
    @brief Returns the lane-wise absolute value of a vector a of type v64uint8.
   Also checks for which vector lanes (a > 0) is fulfilled.
    @param [in]  a    Vector a, of type v64uint8.
    @param [out] cmp  Result of: a > 0
    @returns          Result of: abs(a)
*/
INTRINSIC(v64uint8)
abs_gtz(v64uint8 a, unsigned long long &cmp) // static sign
{
  return __builtin_aie4_vabs8_512(a, __SIGN_UNSIGNED, VABS_GTZ, cmp);
}

/**
    @brief Returns the lane-wise absolute value of a vector a of type v64uint8.
   Also checks for which vector lanes (a > 0) is fulfilled.
    @param [in]  a    Vector a, of type v64uint8.
    @param [in]  sgn  Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @param [out] cmp  Result of: a > 0
    @returns          Result of: abs(a)
*/
INTRINSIC(v64uint8)
abs_gtz(v64uint8 a, bool sgn, unsigned long long &cmp) // dynamic sign
{
  return __builtin_aie4_vabs8_512(a, (uint1_t)sgn, VABS_GTZ, cmp);
}

/**
    @brief Returns the lane-wise absolute value of a vector a of type v64uint8.
    @param [in] a    Vector a, of type v64uint8.
    @returns         Result of: abs(a)
*/
INTRINSIC(v64uint8)
abs(v64uint8 a) // static sign
{
  return a;
}

/**
    @brief Returns the lane-wise absolute value of a vector a of type v64uint8.
    @param [in] a    Vector a, of type v64uint8.
    @param [in] sgn  Sign flag indicating whether vector a is signed (1) or
   unsigned (0).
    @returns         Result of: abs(a)
*/
INTRINSIC(v64uint8)
abs(v64uint8 a, bool sgn) // dynamic sign
{
  unsigned long long cmp;
  return abs_gtz(a, sgn, cmp);
}

//! @}

// ------------------------------------------------------------
//! @defgroup intr_gpvectorop_cmp_v64uint8 cmp v64uint8
//!  Vector comparison intrinsics for datatype v64uint8
//! @ingroup intr_gpvectorop_cmp
//! @{
/**
    @brief Checks for which vector lanes a < b is fulfilled.
    @param [in] a    Vector a, of type v64uint8.
    @param [in] b    Vector b, of type v64uint8.
    @returns         Result of: a < b.
*/
INTRINSIC(unsigned long long)
lt(v64uint8 a, v64uint8 b) // static sign
{
  unsigned long long cmp;
  __builtin_aie4_vadd8_512(a, b, __SIGN_UNSIGNED, VLT, FP32_PAR_ORDER, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a >= b is fulfilled.
    @param [in] a    Vector a, of type v64uint8.
    @param [in] b    Vector b, of type v64uint8.
    @returns         Result of: a >= b.
*/
INTRINSIC(unsigned long long)
ge(v64uint8 a, v64uint8 b) // static sign
{
  unsigned long long cmp;
  __builtin_aie4_vadd8_512(a, b, __SIGN_UNSIGNED, VGE, FP32_PAR_ORDER, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a <= b is fulfilled.
    @param [in] a    Vector a, of type v64uint8.
    @param [in] b    Vector b, of type v64uint8.
    @returns         Result of: a <= b.
*/
INTRINSIC(unsigned long long) le(v64uint8 a, v64uint8 b) { return ge(b, a); }

/**
    @brief Checks for which vector lanes a > b is fulfilled.
    @param [in] a    Vector a, of type v64uint8.
    @param [in] b    Vector b, of type v64uint8.
    @returns         Result of: a > b.
*/
INTRINSIC(unsigned long long) gt(v64uint8 a, v64uint8 b) { return lt(b, a); }

/**
    @brief Checks for which vector lanes a < b is fulfilled.
    @param [in] a    Vector a, of type v64uint8.
    @param [in] b    Vector b, of type v64uint8.
    @param [in] sgn  Sign flag indicating whether vectors a and b are signed (1)
   or unsigned (0).
    @returns         Result of: a < b.
*/
INTRINSIC(unsigned long long)
lt(v64uint8 a, v64uint8 b, bool sgn) // dynamic sign
{
  unsigned long long cmp;
  __builtin_aie4_vadd8_512(a, b, (uint1_t)sgn, VLT, FP32_PAR_ORDER, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a >= b is fulfilled.
    @param [in] a    Vector a, of type v64uint8.
    @param [in] b    Vector b, of type v64uint8.
    @param [in] sgn  Sign flag indicating whether vectors a and b are signed (1)
   or unsigned (0).
    @returns         Result of: a >= b.
*/
INTRINSIC(unsigned long long)
ge(v64uint8 a, v64uint8 b, bool sgn) // dynamic sign
{
  unsigned long long cmp;
  __builtin_aie4_vadd8_512(a, b, (uint1_t)sgn, VGE, FP32_PAR_ORDER, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a <= b is fulfilled.
    @param [in] a    Vector a, of type v64uint8.
    @param [in] b    Vector b, of type v64uint8.
    @param [in] sgn  Sign flag indicating whether vectors a and b are signed (1)
   or unsigned (0).
    @returns         Result of: a <= b.
*/
INTRINSIC(unsigned long long) le(v64uint8 a, v64uint8 b, bool sgn) {
  return ge(b, a, sgn);
}
/**
    @brief Checks for which vector lanes a > b is fulfilled.
    @param [in] a    Vector a, of type v64uint8.
    @param [in] b    Vector b, of type v64uint8.
    @param [in] sgn  Sign flag indicating whether vectors a and b are signed (1)
   or unsigned (0).
    @returns         Result of: a > b.
*/
INTRINSIC(unsigned long long) gt(v64uint8 a, v64uint8 b, bool sgn) {
  return lt(b, a, sgn);
}

/**
    @brief Checks for which vector lanes a < 0 is fulfilled.
    @param [in] a    Vector a, of type v64uint8.
    @returns         Result of: a < 0.
*/
INTRINSIC(unsigned long long)
ltz(v64uint8 a) // static sign
{
  unsigned long long cmp;
  bneg_ltz(a, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a < 0 is fulfilled.
    @param [in] a    Vector a, of type v64uint8.
    @param [in] sgn  Sign flag indicating whether vectors a and b are signed (1)
   or unsigned (0).
    @returns         Result of: a < 0.
*/
INTRINSIC(unsigned long long)
ltz(v64uint8 a, bool sgn) // dynamic sign
{
  unsigned long long cmp;
  bneg_ltz(a, sgn, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a > 0 is fulfilled.
    @param [in] a    Vector a, of type v64uint8.
    @returns         Result of: a > 0.
*/
INTRINSIC(unsigned long long)
gtz(v64uint8 a) // static sign
{
  unsigned long long cmp;
  abs_gtz(a, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a > 0 is fulfilled.
    @param [in] a    Vector a, of type v64uint8.
    @param [in] sgn  Sign flag indicating whether vectors a and b are signed (1)
   or unsigned (0).
    @returns         Result of: a > 0.
*/
INTRINSIC(unsigned long long)
gtz(v64uint8 a, bool sgn) // dynamic sign
{
  unsigned long long cmp;
  abs_gtz(a, sgn, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a == 0 is fulfilled.
    @param [in] a    Vector a, of type v64uint8.
    @returns         Result of: a == 0.
*/
INTRINSIC(unsigned long long) eqz(v64uint8 a) {
  unsigned long long cmp;
  __builtin_aie4_vabs8_512(a, __SIGN_SIGNED, VEQZ, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a == b is fulfilled.
    @param [in] a    Vector a, of type v64uint8.
    @param [in] b    Vector b, of type v64uint8.
    @returns         Result of: a == b.
*/
INTRINSIC(unsigned long long) eq(v64uint8 a, v64uint8 b) {
  return eqz(sub(a, b));
}

/**
    @brief Checks for which vector lanes a != b is fulfilled.
    @param [in] a    Vector a, of type v64uint8.
    @param [in] b    Vector b, of type v64uint8.
    @returns         Result of: a != b.
*/
INTRINSIC(unsigned long long) ne(v64uint8 a, v64uint8 b) {
  return eq(a, b) ^ 0xffffffffffffffffLL;
}
//! @}

// ------------------------------------------------------------
//! @defgroup intr_gpvectorop_sel_v64uint8 select v64uint8
//!  Vector selection intrinsics for datatype v64uint8
//! @ingroup intr_gpvectorop_sel
//! @{
/**
    @brief Performs lane wise selection between vectors a and b. If a bit of
   *sel* if zero the lane of vector a is selected, else the lane of vector b is
   selected.
    @param [in] a    Vector a, of type v64uint8.
    @param [in] b    Vector b, of type v64uint8.
    @param [in] sel  Selection condition.
    @returns         Result of the selection.
*/
INTRINSIC(v64uint8) sel(v64uint8 a, v64uint8 b, unsigned long long sel) {
  return __builtin_aie4_vadd8_mask_512(a, b, __SIGN_UNSIGNED, VSEL, sel,
                                       FP32_PAR_ORDER);
}

//! @}
// ------------------------------------------------------------

//! @}

//! @}
// ------------------------------------------------------------

//! @defgroup intr_gpvectorop_add_v32int16 add/sub v32int16
//!  Vector add/sub and related intrinsics for datatype v32int16
//! @ingroup intr_gpvectorop_add
//! @{
/**
    @brief Performs an addition operation (a+b) between a vector a of type
   v32int16 and a vector b of type v32int16.
    @param [in] a    Vector a, of type v32int16.
    @param [in] b    Vector b, of type v32int16.
    @returns         Result of addition, of type v32int16.
*/
INTRINSIC(v32int16) add(v32int16 a, v32int16 b) { return (a + b); }
/**
    @brief Performs a subtraction operation (a-b) between a vector a of type
   v32int16 and a vector b of type v32int16.
    @param [in] a    Vector a, of type v32int16.
    @param [in] b    Vector b, of type v32int16.
    @returns         Result of subtraction, of type v32int16.
*/
INTRINSIC(v32int16) sub(v32int16 a, v32int16 b) { return (a - b); }

/**
    @brief Performs vector addition or subtraction. Selection of operation is
   given by *as*. If a bit of *as* is zero an addition is performed on the
   corresponding lane, else a subtraction is performed.
    @param [in] a    Vector a, of type v32int16.
    @param [in] b    Vector b, of type v32int16.
    @param [in] as   Selects if addition or subtraction of lane is performed.
    @returns         Result of operation addition or subtraction operation, of
   type v32int16.
*/
INTRINSIC(v32int16) addsub(v32int16 a, v32int16 b, unsigned int as) {
  return __builtin_aie4_vadd16_mask_512(a, b, __SIGN_UNSIGNED, VADDSUB, as,
                                        FP32_PAR_ORDER);
}

/**
    @brief Negates vector a and returns the result. Also checks for which vector
   lanes a >= b is fulfilled.
    @param [in]  a    Vector a, of type v32int16.
    @param [out] cmp  Result of: a > 0.
    @returns          Result of negation.
*/
INTRINSIC(v32int16) neg_gtz(v32int16 a, unsigned int &cmp) {
  return __builtin_aie4_vabs16_512(a, __SIGN_SIGNED, VNEG_GTZ, cmp);
}
/**
    @brief Negates vector a and returns the result.
    @param [in] a    Vector a, of type v32int16.
    @returns         Result of negation.
*/
INTRINSIC(v32int16) neg(v32int16 a) {
  unsigned int cmp;
  return __builtin_aie4_vabs16_512(a, __SIGN_SIGNED, VNEG_GTZ, cmp);
}
//! @}

//! @defgroup intr_gpvectorop_max_v32int16 min/max v32int16
//!  Vector min/max and combined intrinsics for datatype v32int16
//! @ingroup intr_gpvectorop_max
//! @{

// ------------------------------------------------------------

/**
    @brief Computes the subtraction operation among two vectors of type
   v32int16. Also performs lane-wise a < b operation.
    @param [in]  a    Vector a, of type v32int16.
    @param [in]  b    Vector b, of type v32int16.
    @param [out] cmp  Result of < operation.
    @returns          Result of subtraction, of type v32int16.
*/
INTRINSIC(v32int16)
sub_lt(v32int16 a, v32int16 b, unsigned int &cmp) // static sign
{
  return __builtin_aie4_vadd16_512(a, b, __SIGN_SIGNED, VSUB_LT, FP32_PAR_ORDER,
                                   cmp);
}
/**
    @brief Computes the subtraction operation among two vectors of type
   v32int16. Also performs lane-wise a < b operation.
    @param [in]  a    Vector a, of type v32int16.
    @param [in]  b    Vector b, of type v32int16.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @param [out] cmp  Result of < operation.
    @returns          Result of subtraction, of type v32int16.
*/
INTRINSIC(v32int16)
sub_lt(v32int16 a, v32int16 b, bool sgn, unsigned int &cmp) // dynamic sign
{
  return __builtin_aie4_vadd16_512(a, b, (uint1_t)sgn, VSUB_LT, FP32_PAR_ORDER,
                                   cmp);
}

/**
    @brief Computes the subtraction operation among two vectors of type
   v32int16. Also performs lane-wise a >= b operation.
    @param [in]  a    Vector a, of type v32int16.
    @param [in]  b    Vector b, of type v32int16.
    @param [out] cmp  Result of >= operation.
    @returns          Result of subtraction, of type v32int16.
*/
INTRINSIC(v32int16)
sub_ge(v32int16 a, v32int16 b, unsigned int &cmp) // static sign
{
  return __builtin_aie4_vadd16_512(a, b, __SIGN_SIGNED, VSUB_GE, FP32_PAR_ORDER,
                                   cmp);
}
/**
    @brief Computes the subtraction operation among two vectors of type
   v32int16. Also performs lane-wise a >= b operation.
    @param [in]  a    Vector a, of type v32int16.
    @param [in]  b    Vector b, of type v32int16.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @param [out] cmp  Result of >= operation.
    @returns          Result of subtraction, of type v32int16.
*/
INTRINSIC(v32int16)
sub_ge(v32int16 a, v32int16 b, bool sgn, unsigned int &cmp) // dynamic sign
{
  return __builtin_aie4_vadd16_512(a, b, (uint1_t)sgn, VSUB_GE, FP32_PAR_ORDER,
                                   cmp);
}

/**
    @brief Computes the maxdiff operation among two vectors of type v32int16.
   Also performs lane-wise a < b operation.
    @param [in]  a    Vector a, of type v32int16.
    @param [in]  b    Vector b, of type v32int16.
    @param [out] cmp  Result of < operation.
    @returns          Result of maxdiff, of type v32int16.
*/
INTRINSIC(v32int16)
maxdiff_lt(v32int16 a, v32int16 b, unsigned int &cmp) // static sign
{
  return __builtin_aie4_vadd16_512(a, b, __SIGN_SIGNED, VMAXDIFF_LT,
                                   FP32_PAR_ORDER, cmp);
}
/**
    @brief Computes the maxdiff operation among two vectors of type v32int16.
   Also performs lane-wise a < b operation.
    @param [in]  a    Vector a, of type v32int16.
    @param [in]  b    Vector b, of type v32int16.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @param [out] cmp  Result of < operation.
    @returns          Result of maxdiff, of type v32int16.
*/
INTRINSIC(v32int16)
maxdiff_lt(v32int16 a, v32int16 b, bool sgn, unsigned int &cmp) // dynamic sign
{
  return __builtin_aie4_vadd16_512(a, b, (uint1_t)sgn, VMAXDIFF_LT,
                                   FP32_PAR_ORDER, cmp);
}

/**
    @brief Computes the maxdiff operation among two vectors of type v32int16.
    @param [in]  a           Vector a, of type v32int16.
    @param [in]  b           Vector b, of type v32int16.
    @returns                 Result of maxdiff, of type v32int16.
*/
INTRINSIC(v32int16)
maxdiff(v32int16 a, v32int16 b) // static sign
{
  unsigned int cmp;
  return maxdiff_lt(a, b, cmp);
}
/**
    @brief Computes the maxdiff operation among two vectors of type v32int16.
    @param [in]  a    Vector a, of type v32int16.
    @param [in]  b    Vector b, of type v32int16.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @returns          Result of maxdiff, of type v32int16.
*/
INTRINSIC(v32int16)
maxdiff(v32int16 a, v32int16 b, bool sgn) // dynamic sign
{
  unsigned int cmp;
  return maxdiff_lt(a, b, sgn, cmp);
}

/**
    @brief Computes the minimum operation among two vectors of type v32int16.
   Also performs lane-wise a >= b operation.
    @param [in]  a    Vector a, of type v32int16.
    @param [in]  b    Vector b, of type v32int16.
    @param [out] cmp  Result of >= operation.
    @returns          Result of minimum, of type v32int16.
*/
INTRINSIC(v32int16)
min_ge(v32int16 a, v32int16 b, unsigned int &cmp) // static sign
{
  return __builtin_aie4_vadd16_512(a, b, __SIGN_SIGNED, VMIN_GE, FP32_PAR_ORDER,
                                   cmp);
}
/**
    @brief Computes the minimum operation among two vectors of type v32int16.
   Also performs lane-wise a >= b operation.
    @param [in]  a    Vector a, of type v32int16.
    @param [in]  b    Vector b, of type v32int16.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @param [out] cmp  Result of >= operation.
    @returns          Result of minimum, of type v32int16.
*/
INTRINSIC(v32int16)
min_ge(v32int16 a, v32int16 b, bool sgn, unsigned int &cmp) // dynamic sign
{
  return __builtin_aie4_vadd16_512(a, b, (uint1_t)sgn, VMIN_GE, FP32_PAR_ORDER,
                                   cmp);
}

/**
    @brief Computes the minimum operation among two vectors of type v32int16.
    @param [in]  a           Vector a, of type v32int16.
    @param [in]  b           Vector b, of type v32int16.
    @returns                 Result of minimum, of type v32int16.
*/
INTRINSIC(v32int16)
min(v32int16 a, v32int16 b) // static sign
{
  unsigned int cmp;
  return min_ge(a, b, cmp);
}
/**
    @brief Computes the minimum operation among two vectors of type v32int16.
    @param [in]  a    Vector a, of type v32int16.
    @param [in]  b    Vector b, of type v32int16.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @returns          Result of minimum, of type v32int16.
*/
INTRINSIC(v32int16)
min(v32int16 a, v32int16 b, bool sgn) // dynamic sign
{
  unsigned int cmp;
  return min_ge(a, b, sgn, cmp);
}

/**
    @brief Computes the maximum operation among two vectors of type v32int16.
   Also performs lane-wise a < b operation.
    @param [in]  a    Vector a, of type v32int16.
    @param [in]  b    Vector b, of type v32int16.
    @param [out] cmp  Result of < operation.
    @returns          Result of maximum, of type v32int16.
*/
INTRINSIC(v32int16)
max_lt(v32int16 a, v32int16 b, unsigned int &cmp) // static sign
{
  return __builtin_aie4_vadd16_512(a, b, __SIGN_SIGNED, VMAX_LT, FP32_PAR_ORDER,
                                   cmp);
}
/**
    @brief Computes the maximum operation among two vectors of type v32int16.
   Also performs lane-wise a < b operation.
    @param [in]  a    Vector a, of type v32int16.
    @param [in]  b    Vector b, of type v32int16.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @param [out] cmp  Result of < operation.
    @returns          Result of maximum, of type v32int16.
*/
INTRINSIC(v32int16)
max_lt(v32int16 a, v32int16 b, bool sgn, unsigned int &cmp) // dynamic sign
{
  return __builtin_aie4_vadd16_512(a, b, (uint1_t)sgn, VMAX_LT, FP32_PAR_ORDER,
                                   cmp);
}

/**
    @brief Computes the maximum operation among two vectors of type v32int16.
    @param [in]  a           Vector a, of type v32int16.
    @param [in]  b           Vector b, of type v32int16.
    @returns                 Result of maximum, of type v32int16.
*/
INTRINSIC(v32int16)
max(v32int16 a, v32int16 b) // static sign
{
  unsigned int cmp;
  return max_lt(a, b, cmp);
}
/**
    @brief Computes the maximum operation among two vectors of type v32int16.
    @param [in]  a    Vector a, of type v32int16.
    @param [in]  b    Vector b, of type v32int16.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @returns          Result of maximum, of type v32int16.
*/
INTRINSIC(v32int16)
max(v32int16 a, v32int16 b, bool sgn) // dynamic sign
{
  unsigned int cmp;
  return max_lt(a, b, sgn, cmp);
}

//! @}

//! @defgroup intr_gpvectorop_logic_v32int16 bitwise v32int16
//!  Vector bitwise operations for datatype v32int16
//! @ingroup intr_gpvectorop_logic

// ------------------------------------------------------------
//! @{

/**
    @brief Performs a bitwise AND operation between a vector a of type v32int16
   and a vector b of type v32int16.
    @param [in] a    Vector a, of type v32int16.
    @param [in] b    Vector b, of type v32int16.
    @returns         Result of bitwise AND operation, of type v32int16.
*/
INTRINSIC(v32int16) band(v32int16 a, v32int16 b) { return a & b; }

/**
    @brief Performs a bitwise OR operation between a vector a of type v32int16
   and a vector b of type v32int16.
    @param [in] a    Vector a, of type v32int16.
    @param [in] b    Vector b, of type v32int16.
    @returns         Result of bitwise OR operation, of type v32int16.
*/
INTRINSIC(v32int16) bor(v32int16 a, v32int16 b) { return a | b; }

/**
    @brief Performs a bitwise XOR operation between a vector a of type v32int16
   and a vector b of type v32int16.
    @param [in] a    Vector a, of type v32int16.
    @param [in] b    Vector b, of type v32int16.
    @returns         Result of bitwise XOR operation, of type v32int16.
*/
INTRINSIC(v32int16) bxor(v32int16 a, v32int16 b) { return a ^ b; }

/**
    @brief Performs bitwise negation of a vector a of type v32int16. Also checks
   for which vector lanes (a < 0) is fulfilled.
    @param [in]  a    Vector a, of type v32int16.
    @param [out] cmp  Result of: a < 0.
    @returns          Result of bitwise negation
*/
INTRINSIC(v32int16)
bneg_ltz(v32int16 a, unsigned int &cmp) // static sign
{
  v32int16 r = __builtin_aie4_vabs16_512(a, __SIGN_SIGNED, VBNEG_LTZ, cmp);
  return r;
}

/**
    @brief Performs bitwise negation. Also checks for which vector lanes (a < 0)
   is fulfilled.
    @param [in]  a    Vector a, of type v32int16.
    @param [in]  sgn  Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @param [out] cmp  Result of: a < 0.
    @returns          Result of bitwise negation.
*/
INTRINSIC(v32int16)
bneg_ltz(v32int16 a, bool sgn, unsigned int &cmp) // dynamic sign
{
  v32int16 r = __builtin_aie4_vabs16_512(a, __SIGN_SIGNED, VBNEG_LTZ, cmp);
  unsigned int zero_mask{};
  cmp = sgn ? cmp : zero_mask;
  return r;
}

/**
    @brief Performs bitwise negation of a vector a of type v32int16.
    @param a    Vector a, of type v32int16.
    @returns    Result of operation bitwise negation.
*/
INTRINSIC(v32int16) bneg(v32int16 a) {
  unsigned int cmp;
  v32int16 r = bneg_ltz(a, cmp);
  return r;
}

///! @defgroup intr_gpvectorop_abs_v32int16 abs v32int16
//!  Vector absolute value intrinsics for datatype v32int16
//! @ingroup intr_gpvectorop_abs

// ------------------------------------------------------------
//! @{
/**
    @brief Returns the lane-wise absolute value of a vector a of type v32int16.
   Also checks for which vector lanes (a > 0) is fulfilled.
    @param [in]  a    Vector a, of type v32int16.
    @param [out] cmp  Result of: a > 0
    @returns          Result of: abs(a)
*/
INTRINSIC(v32int16)
abs_gtz(v32int16 a, unsigned int &cmp) // static sign
{
  return __builtin_aie4_vabs16_512(a, __SIGN_SIGNED, VABS_GTZ, cmp);
}

/**
    @brief Returns the lane-wise absolute value of a vector a of type v32int16.
   Also checks for which vector lanes (a > 0) is fulfilled.
    @param [in]  a    Vector a, of type v32int16.
    @param [in]  sgn  Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @param [out] cmp  Result of: a > 0
    @returns          Result of: abs(a)
*/
INTRINSIC(v32int16)
abs_gtz(v32int16 a, bool sgn, unsigned int &cmp) // dynamic sign
{
  return __builtin_aie4_vabs16_512(a, (uint1_t)sgn, VABS_GTZ, cmp);
}

/**
    @brief Returns the lane-wise absolute value of a vector a of type v32int16.
    @param [in] a    Vector a, of type v32int16.
    @returns         Result of: abs(a)
*/
INTRINSIC(v32int16)
abs(v32int16 a) // static sign
{
  unsigned int cmp;
  return abs_gtz(a, cmp);
}

/**
    @brief Returns the lane-wise absolute value of a vector a of type v32int16.
    @param [in] a    Vector a, of type v32int16.
    @param [in] sgn  Sign flag indicating whether vector a is signed (1) or
   unsigned (0).
    @returns         Result of: abs(a)
*/
INTRINSIC(v32int16)
abs(v32int16 a, bool sgn) // dynamic sign
{
  unsigned int cmp;
  return abs_gtz(a, sgn, cmp);
}

//! @}

// ------------------------------------------------------------
//! @defgroup intr_gpvectorop_cmp_v32int16 cmp v32int16
//!  Vector comparison intrinsics for datatype v32int16
//! @ingroup intr_gpvectorop_cmp
//! @{
/**
    @brief Checks for which vector lanes a < b is fulfilled.
    @param [in] a    Vector a, of type v32int16.
    @param [in] b    Vector b, of type v32int16.
    @returns         Result of: a < b.
*/
INTRINSIC(unsigned int)
lt(v32int16 a, v32int16 b) // static sign
{
  unsigned int cmp;
  __builtin_aie4_vadd16_512(a, b, __SIGN_SIGNED, VLT, FP32_PAR_ORDER, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a >= b is fulfilled.
    @param [in] a    Vector a, of type v32int16.
    @param [in] b    Vector b, of type v32int16.
    @returns         Result of: a >= b.
*/
INTRINSIC(unsigned int)
ge(v32int16 a, v32int16 b) // static sign
{
  unsigned int cmp;
  __builtin_aie4_vadd16_512(a, b, __SIGN_SIGNED, VGE, FP32_PAR_ORDER, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a <= b is fulfilled.
    @param [in] a    Vector a, of type v32int16.
    @param [in] b    Vector b, of type v32int16.
    @returns         Result of: a <= b.
*/
INTRINSIC(unsigned int) le(v32int16 a, v32int16 b) { return ge(b, a); }

/**
    @brief Checks for which vector lanes a > b is fulfilled.
    @param [in] a    Vector a, of type v32int16.
    @param [in] b    Vector b, of type v32int16.
    @returns         Result of: a > b.
*/
INTRINSIC(unsigned int) gt(v32int16 a, v32int16 b) { return lt(b, a); }

/**
    @brief Checks for which vector lanes a < b is fulfilled.
    @param [in] a    Vector a, of type v32int16.
    @param [in] b    Vector b, of type v32int16.
    @param [in] sgn  Sign flag indicating whether vectors a and b are signed (1)
   or unsigned (0).
    @returns         Result of: a < b.
*/
INTRINSIC(unsigned int)
lt(v32int16 a, v32int16 b, bool sgn) // dynamic sign
{
  unsigned int cmp;
  __builtin_aie4_vadd16_512(a, b, (uint1_t)sgn, VLT, FP32_PAR_ORDER, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a >= b is fulfilled.
    @param [in] a    Vector a, of type v32int16.
    @param [in] b    Vector b, of type v32int16.
    @param [in] sgn  Sign flag indicating whether vectors a and b are signed (1)
   or unsigned (0).
    @returns         Result of: a >= b.
*/
INTRINSIC(unsigned int)
ge(v32int16 a, v32int16 b, bool sgn) // dynamic sign
{
  unsigned int cmp;
  __builtin_aie4_vadd16_512(a, b, (uint1_t)sgn, VGE, FP32_PAR_ORDER, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a <= b is fulfilled.
    @param [in] a    Vector a, of type v32int16.
    @param [in] b    Vector b, of type v32int16.
    @param [in] sgn  Sign flag indicating whether vectors a and b are signed (1)
   or unsigned (0).
    @returns         Result of: a <= b.
*/
INTRINSIC(unsigned int) le(v32int16 a, v32int16 b, bool sgn) {
  return ge(b, a, sgn);
}
/**
    @brief Checks for which vector lanes a > b is fulfilled.
    @param [in] a    Vector a, of type v32int16.
    @param [in] b    Vector b, of type v32int16.
    @param [in] sgn  Sign flag indicating whether vectors a and b are signed (1)
   or unsigned (0).
    @returns         Result of: a > b.
*/
INTRINSIC(unsigned int) gt(v32int16 a, v32int16 b, bool sgn) {
  return lt(b, a, sgn);
}

/**
    @brief Checks for which vector lanes a < 0 is fulfilled.
    @param [in] a    Vector a, of type v32int16.
    @returns         Result of: a < 0.
*/
INTRINSIC(unsigned int)
ltz(v32int16 a) // static sign
{
  unsigned int cmp;
  bneg_ltz(a, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a < 0 is fulfilled.
    @param [in] a    Vector a, of type v32int16.
    @param [in] sgn  Sign flag indicating whether vectors a and b are signed (1)
   or unsigned (0).
    @returns         Result of: a < 0.
*/
INTRINSIC(unsigned int)
ltz(v32int16 a, bool sgn) // dynamic sign
{
  unsigned int cmp;
  bneg_ltz(a, sgn, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a > 0 is fulfilled.
    @param [in] a    Vector a, of type v32int16.
    @returns         Result of: a > 0.
*/
INTRINSIC(unsigned int)
gtz(v32int16 a) // static sign
{
  unsigned int cmp;
  abs_gtz(a, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a > 0 is fulfilled.
    @param [in] a    Vector a, of type v32int16.
    @param [in] sgn  Sign flag indicating whether vectors a and b are signed (1)
   or unsigned (0).
    @returns         Result of: a > 0.
*/
INTRINSIC(unsigned int)
gtz(v32int16 a, bool sgn) // dynamic sign
{
  unsigned int cmp;
  abs_gtz(a, sgn, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a == 0 is fulfilled.
    @param [in] a    Vector a, of type v32int16.
    @returns         Result of: a == 0.
*/
INTRINSIC(unsigned int) eqz(v32int16 a) {
  unsigned int cmp;
  __builtin_aie4_vabs16_512(a, __SIGN_SIGNED, VEQZ, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a == b is fulfilled.
    @param [in] a    Vector a, of type v32int16.
    @param [in] b    Vector b, of type v32int16.
    @returns         Result of: a == b.
*/
INTRINSIC(unsigned int) eq(v32int16 a, v32int16 b) { return eqz(sub(a, b)); }

/**
    @brief Checks for which vector lanes a != b is fulfilled.
    @param [in] a    Vector a, of type v32int16.
    @param [in] b    Vector b, of type v32int16.
    @returns         Result of: a != b.
*/
INTRINSIC(unsigned int) ne(v32int16 a, v32int16 b) {
  return eq(a, b) ^ 0xffffffff;
}
//! @}

// ------------------------------------------------------------
//! @defgroup intr_gpvectorop_sel_v32int16 select v32int16
//!  Vector selection intrinsics for datatype v32int16
//! @ingroup intr_gpvectorop_sel
//! @{
/**
    @brief Performs lane wise selection between vectors a and b. If a bit of
   *sel* if zero the lane of vector a is selected, else the lane of vector b is
   selected.
    @param [in] a    Vector a, of type v32int16.
    @param [in] b    Vector b, of type v32int16.
    @param [in] sel  Selection condition.
    @returns         Result of the selection.
*/
INTRINSIC(v32int16) sel(v32int16 a, v32int16 b, unsigned int sel) {
  return __builtin_aie4_vadd16_mask_512(a, b, __SIGN_UNSIGNED, VSEL, sel,
                                        FP32_PAR_ORDER);
}

//! @}
// ------------------------------------------------------------

//! @defgroup intr_gpvectorop_add_v32uint16 add/sub v32uint16
//!  Vector add/sub and related intrinsics for datatype v32uint16
//! @ingroup intr_gpvectorop_add
//! @{
/**
    @brief Performs an addition operation (a+b) between a vector a of type
   v32uint16 and a vector b of type v32uint16.
    @param [in] a    Vector a, of type v32uint16.
    @param [in] b    Vector b, of type v32uint16.
    @returns         Result of addition, of type v32uint16.
*/
INTRINSIC(v32uint16) add(v32uint16 a, v32uint16 b) { return (a + b); }
/**
    @brief Performs a subtraction operation (a-b) between a vector a of type
   v32uint16 and a vector b of type v32uint16.
    @param [in] a    Vector a, of type v32uint16.
    @param [in] b    Vector b, of type v32uint16.
    @returns         Result of subtraction, of type v32uint16.
*/
INTRINSIC(v32uint16) sub(v32uint16 a, v32uint16 b) { return (a - b); }

/**
    @brief Performs vector addition or subtraction. Selection of operation is
   given by *as*. If a bit of *as* is zero an addition is performed on the
   corresponding lane, else a subtraction is performed.
    @param [in] a    Vector a, of type v32uint16.
    @param [in] b    Vector b, of type v32uint16.
    @param [in] as   Selects if addition or subtraction of lane is performed.
    @returns         Result of operation addition or subtraction operation, of
   type v32uint16.
*/
INTRINSIC(v32uint16) addsub(v32uint16 a, v32uint16 b, unsigned int as) {
  return __builtin_aie4_vadd16_mask_512(a, b, __SIGN_UNSIGNED, VADDSUB, as,
                                        FP32_PAR_ORDER);
}

/**
    @brief Negates vector a and returns the result. Also checks for which vector
   lanes a >= b is fulfilled.
    @param [in]  a    Vector a, of type v32uint16.
    @param [out] cmp  Result of: a > 0.
    @returns          Result of negation.
*/
INTRINSIC(v32uint16) neg_gtz(v32uint16 a, unsigned int &cmp) {
  return __builtin_aie4_vabs16_512(a, __SIGN_SIGNED, VNEG_GTZ, cmp);
}
/**
    @brief Negates vector a and returns the result.
    @param [in] a    Vector a, of type v32uint16.
    @returns         Result of negation.
*/
INTRINSIC(v32uint16) neg(v32uint16 a) {
  unsigned int cmp;
  return __builtin_aie4_vabs16_512(a, __SIGN_SIGNED, VNEG_GTZ, cmp);
}
//! @}

//! @defgroup intr_gpvectorop_max_v32uint16 min/max v32uint16
//!  Vector min/max and combined intrinsics for datatype v32uint16
//! @ingroup intr_gpvectorop_max
//! @{

// ------------------------------------------------------------

/**
    @brief Computes the subtraction operation among two vectors of type
   v32uint16. Also performs lane-wise a < b operation.
    @param [in]  a    Vector a, of type v32uint16.
    @param [in]  b    Vector b, of type v32uint16.
    @param [out] cmp  Result of < operation.
    @returns          Result of subtraction, of type v32uint16.
*/
INTRINSIC(v32uint16)
sub_lt(v32uint16 a, v32uint16 b, unsigned int &cmp) // static sign
{
  return __builtin_aie4_vadd16_512(a, b, __SIGN_UNSIGNED, VSUB_LT,
                                   FP32_PAR_ORDER, cmp);
}
/**
    @brief Computes the subtraction operation among two vectors of type
   v32uint16. Also performs lane-wise a < b operation.
    @param [in]  a    Vector a, of type v32uint16.
    @param [in]  b    Vector b, of type v32uint16.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @param [out] cmp  Result of < operation.
    @returns          Result of subtraction, of type v32uint16.
*/
INTRINSIC(v32uint16)
sub_lt(v32uint16 a, v32uint16 b, bool sgn, unsigned int &cmp) // dynamic sign
{
  return __builtin_aie4_vadd16_512(a, b, (uint1_t)sgn, VSUB_LT, FP32_PAR_ORDER,
                                   cmp);
}

/**
    @brief Computes the subtraction operation among two vectors of type
   v32uint16. Also performs lane-wise a >= b operation.
    @param [in]  a    Vector a, of type v32uint16.
    @param [in]  b    Vector b, of type v32uint16.
    @param [out] cmp  Result of >= operation.
    @returns          Result of subtraction, of type v32uint16.
*/
INTRINSIC(v32uint16)
sub_ge(v32uint16 a, v32uint16 b, unsigned int &cmp) // static sign
{
  return __builtin_aie4_vadd16_512(a, b, __SIGN_UNSIGNED, VSUB_GE,
                                   FP32_PAR_ORDER, cmp);
}
/**
    @brief Computes the subtraction operation among two vectors of type
   v32uint16. Also performs lane-wise a >= b operation.
    @param [in]  a    Vector a, of type v32uint16.
    @param [in]  b    Vector b, of type v32uint16.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @param [out] cmp  Result of >= operation.
    @returns          Result of subtraction, of type v32uint16.
*/
INTRINSIC(v32uint16)
sub_ge(v32uint16 a, v32uint16 b, bool sgn, unsigned int &cmp) // dynamic sign
{
  return __builtin_aie4_vadd16_512(a, b, (uint1_t)sgn, VSUB_GE, FP32_PAR_ORDER,
                                   cmp);
}

/**
    @brief Computes the maxdiff operation among two vectors of type v32uint16.
   Also performs lane-wise a < b operation.
    @param [in]  a    Vector a, of type v32uint16.
    @param [in]  b    Vector b, of type v32uint16.
    @param [out] cmp  Result of < operation.
    @returns          Result of maxdiff, of type v32uint16.
*/
INTRINSIC(v32uint16)
maxdiff_lt(v32uint16 a, v32uint16 b, unsigned int &cmp) // static sign
{
  return __builtin_aie4_vadd16_512(a, b, __SIGN_UNSIGNED, VMAXDIFF_LT,
                                   FP32_PAR_ORDER, cmp);
}
/**
    @brief Computes the maxdiff operation among two vectors of type v32uint16.
   Also performs lane-wise a < b operation.
    @param [in]  a    Vector a, of type v32uint16.
    @param [in]  b    Vector b, of type v32uint16.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @param [out] cmp  Result of < operation.
    @returns          Result of maxdiff, of type v32uint16.
*/
INTRINSIC(v32uint16)
maxdiff_lt(v32uint16 a, v32uint16 b, bool sgn,
           unsigned int &cmp) // dynamic sign
{
  return __builtin_aie4_vadd16_512(a, b, (uint1_t)sgn, VMAXDIFF_LT,
                                   FP32_PAR_ORDER, cmp);
}

/**
    @brief Computes the maxdiff operation among two vectors of type v32uint16.
    @param [in]  a           Vector a, of type v32uint16.
    @param [in]  b           Vector b, of type v32uint16.
    @returns                 Result of maxdiff, of type v32uint16.
*/
INTRINSIC(v32uint16)
maxdiff(v32uint16 a, v32uint16 b) // static sign
{
  unsigned int cmp;
  return maxdiff_lt(a, b, cmp);
}
/**
    @brief Computes the maxdiff operation among two vectors of type v32uint16.
    @param [in]  a    Vector a, of type v32uint16.
    @param [in]  b    Vector b, of type v32uint16.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @returns          Result of maxdiff, of type v32uint16.
*/
INTRINSIC(v32uint16)
maxdiff(v32uint16 a, v32uint16 b, bool sgn) // dynamic sign
{
  unsigned int cmp;
  return maxdiff_lt(a, b, sgn, cmp);
}

/**
    @brief Computes the minimum operation among two vectors of type v32uint16.
   Also performs lane-wise a >= b operation.
    @param [in]  a    Vector a, of type v32uint16.
    @param [in]  b    Vector b, of type v32uint16.
    @param [out] cmp  Result of >= operation.
    @returns          Result of minimum, of type v32uint16.
*/
INTRINSIC(v32uint16)
min_ge(v32uint16 a, v32uint16 b, unsigned int &cmp) // static sign
{
  return __builtin_aie4_vadd16_512(a, b, __SIGN_UNSIGNED, VMIN_GE,
                                   FP32_PAR_ORDER, cmp);
}
/**
    @brief Computes the minimum operation among two vectors of type v32uint16.
   Also performs lane-wise a >= b operation.
    @param [in]  a    Vector a, of type v32uint16.
    @param [in]  b    Vector b, of type v32uint16.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @param [out] cmp  Result of >= operation.
    @returns          Result of minimum, of type v32uint16.
*/
INTRINSIC(v32uint16)
min_ge(v32uint16 a, v32uint16 b, bool sgn, unsigned int &cmp) // dynamic sign
{
  return __builtin_aie4_vadd16_512(a, b, (uint1_t)sgn, VMIN_GE, FP32_PAR_ORDER,
                                   cmp);
}

/**
    @brief Computes the minimum operation among two vectors of type v32uint16.
    @param [in]  a           Vector a, of type v32uint16.
    @param [in]  b           Vector b, of type v32uint16.
    @returns                 Result of minimum, of type v32uint16.
*/
INTRINSIC(v32uint16)
min(v32uint16 a, v32uint16 b) // static sign
{
  unsigned int cmp;
  return min_ge(a, b, cmp);
}
/**
    @brief Computes the minimum operation among two vectors of type v32uint16.
    @param [in]  a    Vector a, of type v32uint16.
    @param [in]  b    Vector b, of type v32uint16.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @returns          Result of minimum, of type v32uint16.
*/
INTRINSIC(v32uint16)
min(v32uint16 a, v32uint16 b, bool sgn) // dynamic sign
{
  unsigned int cmp;
  return min_ge(a, b, sgn, cmp);
}

/**
    @brief Computes the maximum operation among two vectors of type v32uint16.
   Also performs lane-wise a < b operation.
    @param [in]  a    Vector a, of type v32uint16.
    @param [in]  b    Vector b, of type v32uint16.
    @param [out] cmp  Result of < operation.
    @returns          Result of maximum, of type v32uint16.
*/
INTRINSIC(v32uint16)
max_lt(v32uint16 a, v32uint16 b, unsigned int &cmp) // static sign
{
  return __builtin_aie4_vadd16_512(a, b, __SIGN_UNSIGNED, VMAX_LT,
                                   FP32_PAR_ORDER, cmp);
}
/**
    @brief Computes the maximum operation among two vectors of type v32uint16.
   Also performs lane-wise a < b operation.
    @param [in]  a    Vector a, of type v32uint16.
    @param [in]  b    Vector b, of type v32uint16.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @param [out] cmp  Result of < operation.
    @returns          Result of maximum, of type v32uint16.
*/
INTRINSIC(v32uint16)
max_lt(v32uint16 a, v32uint16 b, bool sgn, unsigned int &cmp) // dynamic sign
{
  return __builtin_aie4_vadd16_512(a, b, (uint1_t)sgn, VMAX_LT, FP32_PAR_ORDER,
                                   cmp);
}

/**
    @brief Computes the maximum operation among two vectors of type v32uint16.
    @param [in]  a           Vector a, of type v32uint16.
    @param [in]  b           Vector b, of type v32uint16.
    @returns                 Result of maximum, of type v32uint16.
*/
INTRINSIC(v32uint16)
max(v32uint16 a, v32uint16 b) // static sign
{
  unsigned int cmp;
  return max_lt(a, b, cmp);
}
/**
    @brief Computes the maximum operation among two vectors of type v32uint16.
    @param [in]  a    Vector a, of type v32uint16.
    @param [in]  b    Vector b, of type v32uint16.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @returns          Result of maximum, of type v32uint16.
*/
INTRINSIC(v32uint16)
max(v32uint16 a, v32uint16 b, bool sgn) // dynamic sign
{
  unsigned int cmp;
  return max_lt(a, b, sgn, cmp);
}

//! @}

//! @defgroup intr_gpvectorop_logic_v32uint16 bitwise v32uint16
//!  Vector bitwise operations for datatype v32uint16
//! @ingroup intr_gpvectorop_logic

// ------------------------------------------------------------
//! @{

/**
    @brief Performs a bitwise AND operation between a vector a of type v32uint16
   and a vector b of type v32uint16.
    @param [in] a    Vector a, of type v32uint16.
    @param [in] b    Vector b, of type v32uint16.
    @returns         Result of bitwise AND operation, of type v32uint16.
*/
INTRINSIC(v32uint16) band(v32uint16 a, v32uint16 b) { return a & b; }

/**
    @brief Performs a bitwise OR operation between a vector a of type v32uint16
   and a vector b of type v32uint16.
    @param [in] a    Vector a, of type v32uint16.
    @param [in] b    Vector b, of type v32uint16.
    @returns         Result of bitwise OR operation, of type v32uint16.
*/
INTRINSIC(v32uint16) bor(v32uint16 a, v32uint16 b) { return a | b; }

/**
    @brief Performs a bitwise XOR operation between a vector a of type v32uint16
   and a vector b of type v32uint16.
    @param [in] a    Vector a, of type v32uint16.
    @param [in] b    Vector b, of type v32uint16.
    @returns         Result of bitwise XOR operation, of type v32uint16.
*/
INTRINSIC(v32uint16) bxor(v32uint16 a, v32uint16 b) { return a ^ b; }

/**
    @brief Performs bitwise negation of a vector a of type v32uint16. Also
   checks for which vector lanes (a < 0) is fulfilled.
    @param [in]  a    Vector a, of type v32uint16.
    @param [out] cmp  Result of: a < 0.
    @returns          Result of bitwise negation
    @note  Unsigned values never fulfill (a < 0), so cmp will always be set to
   0.
*/
INTRINSIC(v32uint16)
bneg_ltz(v32uint16 a, unsigned int &cmp) // static sign
{
  v32uint16 r = __builtin_aie4_vabs16_512(a, __SIGN_SIGNED, VBNEG_LTZ, cmp);
  unsigned int zero_mask{};
  cmp = zero_mask;
  return r;
}

/**
    @brief Performs bitwise negation. Also checks for which vector lanes (a < 0)
   is fulfilled.
    @param [in]  a    Vector a, of type v32uint16.
    @param [in]  sgn  Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @param [out] cmp  Result of: a < 0.
    @returns          Result of bitwise negation.
*/
INTRINSIC(v32uint16)
bneg_ltz(v32uint16 a, bool sgn, unsigned int &cmp) // dynamic sign
{
  v32uint16 r = __builtin_aie4_vabs16_512(a, __SIGN_SIGNED, VBNEG_LTZ, cmp);
  unsigned int zero_mask{};
  cmp = sgn ? cmp : zero_mask;
  return r;
}

/**
    @brief Performs bitwise negation of a vector a of type v32uint16.
    @param a    Vector a, of type v32uint16.
    @returns    Result of operation bitwise negation.
*/
INTRINSIC(v32uint16) bneg(v32uint16 a) {
  unsigned int cmp;
  v32uint16 r = bneg_ltz(a, cmp);
  return r;
}

///! @defgroup intr_gpvectorop_abs_v32uint16 abs v32uint16
//!  Vector absolute value intrinsics for datatype v32uint16
//! @ingroup intr_gpvectorop_abs

// ------------------------------------------------------------
//! @{
/**
    @brief Returns the lane-wise absolute value of a vector a of type v32uint16.
   Also checks for which vector lanes (a > 0) is fulfilled.
    @param [in]  a    Vector a, of type v32uint16.
    @param [out] cmp  Result of: a > 0
    @returns          Result of: abs(a)
*/
INTRINSIC(v32uint16)
abs_gtz(v32uint16 a, unsigned int &cmp) // static sign
{
  return __builtin_aie4_vabs16_512(a, __SIGN_UNSIGNED, VABS_GTZ, cmp);
}

/**
    @brief Returns the lane-wise absolute value of a vector a of type v32uint16.
   Also checks for which vector lanes (a > 0) is fulfilled.
    @param [in]  a    Vector a, of type v32uint16.
    @param [in]  sgn  Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @param [out] cmp  Result of: a > 0
    @returns          Result of: abs(a)
*/
INTRINSIC(v32uint16)
abs_gtz(v32uint16 a, bool sgn, unsigned int &cmp) // dynamic sign
{
  return __builtin_aie4_vabs16_512(a, (uint1_t)sgn, VABS_GTZ, cmp);
}

/**
    @brief Returns the lane-wise absolute value of a vector a of type v32uint16.
    @param [in] a    Vector a, of type v32uint16.
    @returns         Result of: abs(a)
*/
INTRINSIC(v32uint16)
abs(v32uint16 a) // static sign
{
  return a;
}

/**
    @brief Returns the lane-wise absolute value of a vector a of type v32uint16.
    @param [in] a    Vector a, of type v32uint16.
    @param [in] sgn  Sign flag indicating whether vector a is signed (1) or
   unsigned (0).
    @returns         Result of: abs(a)
*/
INTRINSIC(v32uint16)
abs(v32uint16 a, bool sgn) // dynamic sign
{
  unsigned int cmp;
  return abs_gtz(a, sgn, cmp);
}

//! @}

// ------------------------------------------------------------
//! @defgroup intr_gpvectorop_cmp_v32uint16 cmp v32uint16
//!  Vector comparison intrinsics for datatype v32uint16
//! @ingroup intr_gpvectorop_cmp
//! @{
/**
    @brief Checks for which vector lanes a < b is fulfilled.
    @param [in] a    Vector a, of type v32uint16.
    @param [in] b    Vector b, of type v32uint16.
    @returns         Result of: a < b.
*/
INTRINSIC(unsigned int)
lt(v32uint16 a, v32uint16 b) // static sign
{
  unsigned int cmp;
  __builtin_aie4_vadd16_512(a, b, __SIGN_UNSIGNED, VLT, FP32_PAR_ORDER, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a >= b is fulfilled.
    @param [in] a    Vector a, of type v32uint16.
    @param [in] b    Vector b, of type v32uint16.
    @returns         Result of: a >= b.
*/
INTRINSIC(unsigned int)
ge(v32uint16 a, v32uint16 b) // static sign
{
  unsigned int cmp;
  __builtin_aie4_vadd16_512(a, b, __SIGN_UNSIGNED, VGE, FP32_PAR_ORDER, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a <= b is fulfilled.
    @param [in] a    Vector a, of type v32uint16.
    @param [in] b    Vector b, of type v32uint16.
    @returns         Result of: a <= b.
*/
INTRINSIC(unsigned int) le(v32uint16 a, v32uint16 b) { return ge(b, a); }

/**
    @brief Checks for which vector lanes a > b is fulfilled.
    @param [in] a    Vector a, of type v32uint16.
    @param [in] b    Vector b, of type v32uint16.
    @returns         Result of: a > b.
*/
INTRINSIC(unsigned int) gt(v32uint16 a, v32uint16 b) { return lt(b, a); }

/**
    @brief Checks for which vector lanes a < b is fulfilled.
    @param [in] a    Vector a, of type v32uint16.
    @param [in] b    Vector b, of type v32uint16.
    @param [in] sgn  Sign flag indicating whether vectors a and b are signed (1)
   or unsigned (0).
    @returns         Result of: a < b.
*/
INTRINSIC(unsigned int)
lt(v32uint16 a, v32uint16 b, bool sgn) // dynamic sign
{
  unsigned int cmp;
  __builtin_aie4_vadd16_512(a, b, (uint1_t)sgn, VLT, FP32_PAR_ORDER, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a >= b is fulfilled.
    @param [in] a    Vector a, of type v32uint16.
    @param [in] b    Vector b, of type v32uint16.
    @param [in] sgn  Sign flag indicating whether vectors a and b are signed (1)
   or unsigned (0).
    @returns         Result of: a >= b.
*/
INTRINSIC(unsigned int)
ge(v32uint16 a, v32uint16 b, bool sgn) // dynamic sign
{
  unsigned int cmp;
  __builtin_aie4_vadd16_512(a, b, (uint1_t)sgn, VGE, FP32_PAR_ORDER, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a <= b is fulfilled.
    @param [in] a    Vector a, of type v32uint16.
    @param [in] b    Vector b, of type v32uint16.
    @param [in] sgn  Sign flag indicating whether vectors a and b are signed (1)
   or unsigned (0).
    @returns         Result of: a <= b.
*/
INTRINSIC(unsigned int) le(v32uint16 a, v32uint16 b, bool sgn) {
  return ge(b, a, sgn);
}
/**
    @brief Checks for which vector lanes a > b is fulfilled.
    @param [in] a    Vector a, of type v32uint16.
    @param [in] b    Vector b, of type v32uint16.
    @param [in] sgn  Sign flag indicating whether vectors a and b are signed (1)
   or unsigned (0).
    @returns         Result of: a > b.
*/
INTRINSIC(unsigned int) gt(v32uint16 a, v32uint16 b, bool sgn) {
  return lt(b, a, sgn);
}

/**
    @brief Checks for which vector lanes a < 0 is fulfilled.
    @param [in] a    Vector a, of type v32uint16.
    @returns         Result of: a < 0.
*/
INTRINSIC(unsigned int)
ltz(v32uint16 a) // static sign
{
  unsigned int cmp;
  bneg_ltz(a, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a < 0 is fulfilled.
    @param [in] a    Vector a, of type v32uint16.
    @param [in] sgn  Sign flag indicating whether vectors a and b are signed (1)
   or unsigned (0).
    @returns         Result of: a < 0.
*/
INTRINSIC(unsigned int)
ltz(v32uint16 a, bool sgn) // dynamic sign
{
  unsigned int cmp;
  bneg_ltz(a, sgn, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a > 0 is fulfilled.
    @param [in] a    Vector a, of type v32uint16.
    @returns         Result of: a > 0.
*/
INTRINSIC(unsigned int)
gtz(v32uint16 a) // static sign
{
  unsigned int cmp;
  abs_gtz(a, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a > 0 is fulfilled.
    @param [in] a    Vector a, of type v32uint16.
    @param [in] sgn  Sign flag indicating whether vectors a and b are signed (1)
   or unsigned (0).
    @returns         Result of: a > 0.
*/
INTRINSIC(unsigned int)
gtz(v32uint16 a, bool sgn) // dynamic sign
{
  unsigned int cmp;
  abs_gtz(a, sgn, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a == 0 is fulfilled.
    @param [in] a    Vector a, of type v32uint16.
    @returns         Result of: a == 0.
*/
INTRINSIC(unsigned int) eqz(v32uint16 a) {
  unsigned int cmp;
  __builtin_aie4_vabs16_512(a, __SIGN_SIGNED, VEQZ, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a == b is fulfilled.
    @param [in] a    Vector a, of type v32uint16.
    @param [in] b    Vector b, of type v32uint16.
    @returns         Result of: a == b.
*/
INTRINSIC(unsigned int) eq(v32uint16 a, v32uint16 b) { return eqz(sub(a, b)); }

/**
    @brief Checks for which vector lanes a != b is fulfilled.
    @param [in] a    Vector a, of type v32uint16.
    @param [in] b    Vector b, of type v32uint16.
    @returns         Result of: a != b.
*/
INTRINSIC(unsigned int) ne(v32uint16 a, v32uint16 b) {
  return eq(a, b) ^ 0xffffffff;
}
//! @}

// ------------------------------------------------------------
//! @defgroup intr_gpvectorop_sel_v32uint16 select v32uint16
//!  Vector selection intrinsics for datatype v32uint16
//! @ingroup intr_gpvectorop_sel
//! @{
/**
    @brief Performs lane wise selection between vectors a and b. If a bit of
   *sel* if zero the lane of vector a is selected, else the lane of vector b is
   selected.
    @param [in] a    Vector a, of type v32uint16.
    @param [in] b    Vector b, of type v32uint16.
    @param [in] sel  Selection condition.
    @returns         Result of the selection.
*/
INTRINSIC(v32uint16) sel(v32uint16 a, v32uint16 b, unsigned int sel) {
  return __builtin_aie4_vadd16_mask_512(a, b, __SIGN_UNSIGNED, VSEL, sel,
                                        FP32_PAR_ORDER);
}

//! @}
// ------------------------------------------------------------

//! @}

//! @}
// ------------------------------------------------------------

//! @defgroup intr_gpvectorop_add_v16int32 add/sub v16int32
//!  Vector add/sub and related intrinsics for datatype v16int32
//! @ingroup intr_gpvectorop_add
//! @{
/**
    @brief Performs an addition operation (a+b) between a vector a of type
   v16int32 and a vector b of type v16int32.
    @param [in] a    Vector a, of type v16int32.
    @param [in] b    Vector b, of type v16int32.
    @returns         Result of addition, of type v16int32.
*/
INTRINSIC(v16int32) add(v16int32 a, v16int32 b) { return (a + b); }
/**
    @brief Performs a subtraction operation (a-b) between a vector a of type
   v16int32 and a vector b of type v16int32.
    @param [in] a    Vector a, of type v16int32.
    @param [in] b    Vector b, of type v16int32.
    @returns         Result of subtraction, of type v16int32.
*/
INTRINSIC(v16int32) sub(v16int32 a, v16int32 b) { return (a - b); }

/**
    @brief Performs vector addition or subtraction. Selection of operation is
   given by *as*. If a bit of *as* is zero an addition is performed on the
   corresponding lane, else a subtraction is performed.
    @param [in] a    Vector a, of type v16int32.
    @param [in] b    Vector b, of type v16int32.
    @param [in] as   Selects if addition or subtraction of lane is performed.
    @returns         Result of operation addition or subtraction operation, of
   type v16int32.
*/
INTRINSIC(v16int32) addsub(v16int32 a, v16int32 b, unsigned int as) {
  return __builtin_aie4_vadd32_mask_512(a, b, __SIGN_UNSIGNED, VADDSUB, as,
                                        FP32_PAR_ORDER);
}

/**
    @brief Negates vector a and returns the result. Also checks for which vector
   lanes a >= b is fulfilled.
    @param [in]  a    Vector a, of type v16int32.
    @param [out] cmp  Result of: a > 0.
    @returns          Result of negation.
*/
INTRINSIC(v16int32) neg_gtz(v16int32 a, unsigned int &cmp) {
  return __builtin_aie4_vabs32_512(a, __SIGN_SIGNED, VNEG_GTZ, cmp);
}
/**
    @brief Negates vector a and returns the result.
    @param [in] a    Vector a, of type v16int32.
    @returns         Result of negation.
*/
INTRINSIC(v16int32) neg(v16int32 a) {
  unsigned int cmp;
  return __builtin_aie4_vabs32_512(a, __SIGN_SIGNED, VNEG_GTZ, cmp);
}
//! @}

//! @defgroup intr_gpvectorop_max_v16int32 min/max v16int32
//!  Vector min/max and combined intrinsics for datatype v16int32
//! @ingroup intr_gpvectorop_max
//! @{

// ------------------------------------------------------------

/**
    @brief Computes the subtraction operation among two vectors of type
   v16int32. Also performs lane-wise a < b operation.
    @param [in]  a    Vector a, of type v16int32.
    @param [in]  b    Vector b, of type v16int32.
    @param [out] cmp  Result of < operation.
    @returns          Result of subtraction, of type v16int32.
*/
INTRINSIC(v16int32)
sub_lt(v16int32 a, v16int32 b, unsigned int &cmp) // static sign
{
  return __builtin_aie4_vadd32_512(a, b, __SIGN_SIGNED, VSUB_LT, FP32_PAR_ORDER,
                                   cmp);
}
/**
    @brief Computes the subtraction operation among two vectors of type
   v16int32. Also performs lane-wise a < b operation.
    @param [in]  a    Vector a, of type v16int32.
    @param [in]  b    Vector b, of type v16int32.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @param [out] cmp  Result of < operation.
    @returns          Result of subtraction, of type v16int32.
*/
INTRINSIC(v16int32)
sub_lt(v16int32 a, v16int32 b, bool sgn, unsigned int &cmp) // dynamic sign
{
  return __builtin_aie4_vadd32_512(a, b, (uint1_t)sgn, VSUB_LT, FP32_PAR_ORDER,
                                   cmp);
}

/**
    @brief Computes the subtraction operation among two vectors of type
   v16int32. Also performs lane-wise a >= b operation.
    @param [in]  a    Vector a, of type v16int32.
    @param [in]  b    Vector b, of type v16int32.
    @param [out] cmp  Result of >= operation.
    @returns          Result of subtraction, of type v16int32.
*/
INTRINSIC(v16int32)
sub_ge(v16int32 a, v16int32 b, unsigned int &cmp) // static sign
{
  return __builtin_aie4_vadd32_512(a, b, __SIGN_SIGNED, VSUB_GE, FP32_PAR_ORDER,
                                   cmp);
}
/**
    @brief Computes the subtraction operation among two vectors of type
   v16int32. Also performs lane-wise a >= b operation.
    @param [in]  a    Vector a, of type v16int32.
    @param [in]  b    Vector b, of type v16int32.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @param [out] cmp  Result of >= operation.
    @returns          Result of subtraction, of type v16int32.
*/
INTRINSIC(v16int32)
sub_ge(v16int32 a, v16int32 b, bool sgn, unsigned int &cmp) // dynamic sign
{
  return __builtin_aie4_vadd32_512(a, b, (uint1_t)sgn, VSUB_GE, FP32_PAR_ORDER,
                                   cmp);
}

/**
    @brief Computes the maxdiff operation among two vectors of type v16int32.
   Also performs lane-wise a < b operation.
    @param [in]  a    Vector a, of type v16int32.
    @param [in]  b    Vector b, of type v16int32.
    @param [out] cmp  Result of < operation.
    @returns          Result of maxdiff, of type v16int32.
*/
INTRINSIC(v16int32)
maxdiff_lt(v16int32 a, v16int32 b, unsigned int &cmp) // static sign
{
  return __builtin_aie4_vadd32_512(a, b, __SIGN_SIGNED, VMAXDIFF_LT,
                                   FP32_PAR_ORDER, cmp);
}
/**
    @brief Computes the maxdiff operation among two vectors of type v16int32.
   Also performs lane-wise a < b operation.
    @param [in]  a    Vector a, of type v16int32.
    @param [in]  b    Vector b, of type v16int32.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @param [out] cmp  Result of < operation.
    @returns          Result of maxdiff, of type v16int32.
*/
INTRINSIC(v16int32)
maxdiff_lt(v16int32 a, v16int32 b, bool sgn, unsigned int &cmp) // dynamic sign
{
  return __builtin_aie4_vadd32_512(a, b, (uint1_t)sgn, VMAXDIFF_LT,
                                   FP32_PAR_ORDER, cmp);
}

/**
    @brief Computes the maxdiff operation among two vectors of type v16int32.
    @param [in]  a           Vector a, of type v16int32.
    @param [in]  b           Vector b, of type v16int32.
    @returns                 Result of maxdiff, of type v16int32.
*/
INTRINSIC(v16int32)
maxdiff(v16int32 a, v16int32 b) // static sign
{
  unsigned int cmp;
  return maxdiff_lt(a, b, cmp);
}
/**
    @brief Computes the maxdiff operation among two vectors of type v16int32.
    @param [in]  a    Vector a, of type v16int32.
    @param [in]  b    Vector b, of type v16int32.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @returns          Result of maxdiff, of type v16int32.
*/
INTRINSIC(v16int32)
maxdiff(v16int32 a, v16int32 b, bool sgn) // dynamic sign
{
  unsigned int cmp;
  return maxdiff_lt(a, b, sgn, cmp);
}

/**
    @brief Computes the minimum operation among two vectors of type v16int32.
   Also performs lane-wise a >= b operation.
    @param [in]  a    Vector a, of type v16int32.
    @param [in]  b    Vector b, of type v16int32.
    @param [out] cmp  Result of >= operation.
    @returns          Result of minimum, of type v16int32.
*/
INTRINSIC(v16int32)
min_ge(v16int32 a, v16int32 b, unsigned int &cmp) // static sign
{
  return __builtin_aie4_vadd32_512(a, b, __SIGN_SIGNED, VMIN_GE, FP32_PAR_ORDER,
                                   cmp);
}
/**
    @brief Computes the minimum operation among two vectors of type v16int32.
   Also performs lane-wise a >= b operation.
    @param [in]  a    Vector a, of type v16int32.
    @param [in]  b    Vector b, of type v16int32.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @param [out] cmp  Result of >= operation.
    @returns          Result of minimum, of type v16int32.
*/
INTRINSIC(v16int32)
min_ge(v16int32 a, v16int32 b, bool sgn, unsigned int &cmp) // dynamic sign
{
  return __builtin_aie4_vadd32_512(a, b, (uint1_t)sgn, VMIN_GE, FP32_PAR_ORDER,
                                   cmp);
}

/**
    @brief Computes the minimum operation among two vectors of type v16int32.
    @param [in]  a           Vector a, of type v16int32.
    @param [in]  b           Vector b, of type v16int32.
    @returns                 Result of minimum, of type v16int32.
*/
INTRINSIC(v16int32)
min(v16int32 a, v16int32 b) // static sign
{
  unsigned int cmp;
  return min_ge(a, b, cmp);
}
/**
    @brief Computes the minimum operation among two vectors of type v16int32.
    @param [in]  a    Vector a, of type v16int32.
    @param [in]  b    Vector b, of type v16int32.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @returns          Result of minimum, of type v16int32.
*/
INTRINSIC(v16int32)
min(v16int32 a, v16int32 b, bool sgn) // dynamic sign
{
  unsigned int cmp;
  return min_ge(a, b, sgn, cmp);
}

/**
    @brief Computes the maximum operation among two vectors of type v16int32.
   Also performs lane-wise a < b operation.
    @param [in]  a    Vector a, of type v16int32.
    @param [in]  b    Vector b, of type v16int32.
    @param [out] cmp  Result of < operation.
    @returns          Result of maximum, of type v16int32.
*/
INTRINSIC(v16int32)
max_lt(v16int32 a, v16int32 b, unsigned int &cmp) // static sign
{
  return __builtin_aie4_vadd32_512(a, b, __SIGN_SIGNED, VMAX_LT, FP32_PAR_ORDER,
                                   cmp);
}
/**
    @brief Computes the maximum operation among two vectors of type v16int32.
   Also performs lane-wise a < b operation.
    @param [in]  a    Vector a, of type v16int32.
    @param [in]  b    Vector b, of type v16int32.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @param [out] cmp  Result of < operation.
    @returns          Result of maximum, of type v16int32.
*/
INTRINSIC(v16int32)
max_lt(v16int32 a, v16int32 b, bool sgn, unsigned int &cmp) // dynamic sign
{
  return __builtin_aie4_vadd32_512(a, b, (uint1_t)sgn, VMAX_LT, FP32_PAR_ORDER,
                                   cmp);
}

/**
    @brief Computes the maximum operation among two vectors of type v16int32.
    @param [in]  a           Vector a, of type v16int32.
    @param [in]  b           Vector b, of type v16int32.
    @returns                 Result of maximum, of type v16int32.
*/
INTRINSIC(v16int32)
max(v16int32 a, v16int32 b) // static sign
{
  unsigned int cmp;
  return max_lt(a, b, cmp);
}
/**
    @brief Computes the maximum operation among two vectors of type v16int32.
    @param [in]  a    Vector a, of type v16int32.
    @param [in]  b    Vector b, of type v16int32.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @returns          Result of maximum, of type v16int32.
*/
INTRINSIC(v16int32)
max(v16int32 a, v16int32 b, bool sgn) // dynamic sign
{
  unsigned int cmp;
  return max_lt(a, b, sgn, cmp);
}

//! @}

//! @defgroup intr_gpvectorop_logic_v16int32 bitwise v16int32
//!  Vector bitwise operations for datatype v16int32
//! @ingroup intr_gpvectorop_logic

// ------------------------------------------------------------
//! @{

/**
    @brief Performs a bitwise AND operation between a vector a of type v16int32
   and a vector b of type v16int32.
    @param [in] a    Vector a, of type v16int32.
    @param [in] b    Vector b, of type v16int32.
    @returns         Result of bitwise AND operation, of type v16int32.
*/
INTRINSIC(v16int32) band(v16int32 a, v16int32 b) { return a & b; }

/**
    @brief Performs a bitwise OR operation between a vector a of type v16int32
   and a vector b of type v16int32.
    @param [in] a    Vector a, of type v16int32.
    @param [in] b    Vector b, of type v16int32.
    @returns         Result of bitwise OR operation, of type v16int32.
*/
INTRINSIC(v16int32) bor(v16int32 a, v16int32 b) { return a | b; }

/**
    @brief Performs a bitwise XOR operation between a vector a of type v16int32
   and a vector b of type v16int32.
    @param [in] a    Vector a, of type v16int32.
    @param [in] b    Vector b, of type v16int32.
    @returns         Result of bitwise XOR operation, of type v16int32.
*/
INTRINSIC(v16int32) bxor(v16int32 a, v16int32 b) { return a ^ b; }

/**
    @brief Performs bitwise negation of a vector a of type v16int32. Also checks
   for which vector lanes (a < 0) is fulfilled.
    @param [in]  a    Vector a, of type v16int32.
    @param [out] cmp  Result of: a < 0.
    @returns          Result of bitwise negation
*/
INTRINSIC(v16int32)
bneg_ltz(v16int32 a, unsigned int &cmp) // static sign
{
  v16int32 r = __builtin_aie4_vabs32_512(a, __SIGN_SIGNED, VBNEG_LTZ, cmp);
  return r;
}

/**
    @brief Performs bitwise negation. Also checks for which vector lanes (a < 0)
   is fulfilled.
    @param [in]  a    Vector a, of type v16int32.
    @param [in]  sgn  Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @param [out] cmp  Result of: a < 0.
    @returns          Result of bitwise negation.
*/
INTRINSIC(v16int32)
bneg_ltz(v16int32 a, bool sgn, unsigned int &cmp) // dynamic sign
{
  v16int32 r = __builtin_aie4_vabs32_512(a, __SIGN_SIGNED, VBNEG_LTZ, cmp);
  unsigned int zero_mask{};
  cmp = sgn ? cmp : zero_mask;
  return r;
}

/**
    @brief Performs bitwise negation of a vector a of type v16int32.
    @param a    Vector a, of type v16int32.
    @returns    Result of operation bitwise negation.
*/
INTRINSIC(v16int32) bneg(v16int32 a) {
  unsigned int cmp;
  v16int32 r = bneg_ltz(a, cmp);
  return r;
}

///! @defgroup intr_gpvectorop_abs_v16int32 abs v16int32
//!  Vector absolute value intrinsics for datatype v16int32
//! @ingroup intr_gpvectorop_abs

// ------------------------------------------------------------
//! @{
/**
    @brief Returns the lane-wise absolute value of a vector a of type v16int32.
   Also checks for which vector lanes (a > 0) is fulfilled.
    @param [in]  a    Vector a, of type v16int32.
    @param [out] cmp  Result of: a > 0
    @returns          Result of: abs(a)
*/
INTRINSIC(v16int32)
abs_gtz(v16int32 a, unsigned int &cmp) // static sign
{
  return __builtin_aie4_vabs32_512(a, __SIGN_SIGNED, VABS_GTZ, cmp);
}

/**
    @brief Returns the lane-wise absolute value of a vector a of type v16int32.
   Also checks for which vector lanes (a > 0) is fulfilled.
    @param [in]  a    Vector a, of type v16int32.
    @param [in]  sgn  Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @param [out] cmp  Result of: a > 0
    @returns          Result of: abs(a)
*/
INTRINSIC(v16int32)
abs_gtz(v16int32 a, bool sgn, unsigned int &cmp) // dynamic sign
{
  return __builtin_aie4_vabs32_512(a, (uint1_t)sgn, VABS_GTZ, cmp);
}

/**
    @brief Returns the lane-wise absolute value of a vector a of type v16int32.
    @param [in] a    Vector a, of type v16int32.
    @returns         Result of: abs(a)
*/
INTRINSIC(v16int32)
abs(v16int32 a) // static sign
{
  unsigned int cmp;
  return abs_gtz(a, cmp);
}

/**
    @brief Returns the lane-wise absolute value of a vector a of type v16int32.
    @param [in] a    Vector a, of type v16int32.
    @param [in] sgn  Sign flag indicating whether vector a is signed (1) or
   unsigned (0).
    @returns         Result of: abs(a)
*/
INTRINSIC(v16int32)
abs(v16int32 a, bool sgn) // dynamic sign
{
  unsigned int cmp;
  return abs_gtz(a, sgn, cmp);
}

//! @}

// ------------------------------------------------------------
//! @defgroup intr_gpvectorop_cmp_v16int32 cmp v16int32
//!  Vector comparison intrinsics for datatype v16int32
//! @ingroup intr_gpvectorop_cmp
//! @{
/**
    @brief Checks for which vector lanes a < b is fulfilled.
    @param [in] a    Vector a, of type v16int32.
    @param [in] b    Vector b, of type v16int32.
    @returns         Result of: a < b.
*/
INTRINSIC(unsigned int)
lt(v16int32 a, v16int32 b) // static sign
{
  unsigned int cmp;
  __builtin_aie4_vadd32_512(a, b, __SIGN_SIGNED, VLT, FP32_PAR_ORDER, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a >= b is fulfilled.
    @param [in] a    Vector a, of type v16int32.
    @param [in] b    Vector b, of type v16int32.
    @returns         Result of: a >= b.
*/
INTRINSIC(unsigned int)
ge(v16int32 a, v16int32 b) // static sign
{
  unsigned int cmp;
  __builtin_aie4_vadd32_512(a, b, __SIGN_SIGNED, VGE, FP32_PAR_ORDER, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a <= b is fulfilled.
    @param [in] a    Vector a, of type v16int32.
    @param [in] b    Vector b, of type v16int32.
    @returns         Result of: a <= b.
*/
INTRINSIC(unsigned int) le(v16int32 a, v16int32 b) { return ge(b, a); }

/**
    @brief Checks for which vector lanes a > b is fulfilled.
    @param [in] a    Vector a, of type v16int32.
    @param [in] b    Vector b, of type v16int32.
    @returns         Result of: a > b.
*/
INTRINSIC(unsigned int) gt(v16int32 a, v16int32 b) { return lt(b, a); }

/**
    @brief Checks for which vector lanes a < b is fulfilled.
    @param [in] a    Vector a, of type v16int32.
    @param [in] b    Vector b, of type v16int32.
    @param [in] sgn  Sign flag indicating whether vectors a and b are signed (1)
   or unsigned (0).
    @returns         Result of: a < b.
*/
INTRINSIC(unsigned int)
lt(v16int32 a, v16int32 b, bool sgn) // dynamic sign
{
  unsigned int cmp;
  __builtin_aie4_vadd32_512(a, b, (uint1_t)sgn, VLT, FP32_PAR_ORDER, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a >= b is fulfilled.
    @param [in] a    Vector a, of type v16int32.
    @param [in] b    Vector b, of type v16int32.
    @param [in] sgn  Sign flag indicating whether vectors a and b are signed (1)
   or unsigned (0).
    @returns         Result of: a >= b.
*/
INTRINSIC(unsigned int)
ge(v16int32 a, v16int32 b, bool sgn) // dynamic sign
{
  unsigned int cmp;
  __builtin_aie4_vadd32_512(a, b, (uint1_t)sgn, VGE, FP32_PAR_ORDER, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a <= b is fulfilled.
    @param [in] a    Vector a, of type v16int32.
    @param [in] b    Vector b, of type v16int32.
    @param [in] sgn  Sign flag indicating whether vectors a and b are signed (1)
   or unsigned (0).
    @returns         Result of: a <= b.
*/
INTRINSIC(unsigned int) le(v16int32 a, v16int32 b, bool sgn) {
  return ge(b, a, sgn);
}
/**
    @brief Checks for which vector lanes a > b is fulfilled.
    @param [in] a    Vector a, of type v16int32.
    @param [in] b    Vector b, of type v16int32.
    @param [in] sgn  Sign flag indicating whether vectors a and b are signed (1)
   or unsigned (0).
    @returns         Result of: a > b.
*/
INTRINSIC(unsigned int) gt(v16int32 a, v16int32 b, bool sgn) {
  return lt(b, a, sgn);
}

/**
    @brief Checks for which vector lanes a < 0 is fulfilled.
    @param [in] a    Vector a, of type v16int32.
    @returns         Result of: a < 0.
*/
INTRINSIC(unsigned int)
ltz(v16int32 a) // static sign
{
  unsigned int cmp;
  bneg_ltz(a, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a < 0 is fulfilled.
    @param [in] a    Vector a, of type v16int32.
    @param [in] sgn  Sign flag indicating whether vectors a and b are signed (1)
   or unsigned (0).
    @returns         Result of: a < 0.
*/
INTRINSIC(unsigned int)
ltz(v16int32 a, bool sgn) // dynamic sign
{
  unsigned int cmp;
  bneg_ltz(a, sgn, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a > 0 is fulfilled.
    @param [in] a    Vector a, of type v16int32.
    @returns         Result of: a > 0.
*/
INTRINSIC(unsigned int)
gtz(v16int32 a) // static sign
{
  unsigned int cmp;
  abs_gtz(a, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a > 0 is fulfilled.
    @param [in] a    Vector a, of type v16int32.
    @param [in] sgn  Sign flag indicating whether vectors a and b are signed (1)
   or unsigned (0).
    @returns         Result of: a > 0.
*/
INTRINSIC(unsigned int)
gtz(v16int32 a, bool sgn) // dynamic sign
{
  unsigned int cmp;
  abs_gtz(a, sgn, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a == 0 is fulfilled.
    @param [in] a    Vector a, of type v16int32.
    @returns         Result of: a == 0.
*/
INTRINSIC(unsigned int) eqz(v16int32 a) {
  unsigned int cmp;
  __builtin_aie4_vabs32_512(a, __SIGN_SIGNED, VEQZ, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a == b is fulfilled.
    @param [in] a    Vector a, of type v16int32.
    @param [in] b    Vector b, of type v16int32.
    @returns         Result of: a == b.
*/
INTRINSIC(unsigned int) eq(v16int32 a, v16int32 b) { return eqz(sub(a, b)); }

/**
    @brief Checks for which vector lanes a != b is fulfilled.
    @param [in] a    Vector a, of type v16int32.
    @param [in] b    Vector b, of type v16int32.
    @returns         Result of: a != b.
*/
INTRINSIC(unsigned int) ne(v16int32 a, v16int32 b) {
  return eq(a, b) ^ 0xffffffff;
}
//! @}

// ------------------------------------------------------------
//! @defgroup intr_gpvectorop_sel_v16int32 select v16int32
//!  Vector selection intrinsics for datatype v16int32
//! @ingroup intr_gpvectorop_sel
//! @{
/**
    @brief Performs lane wise selection between vectors a and b. If a bit of
   *sel* if zero the lane of vector a is selected, else the lane of vector b is
   selected.
    @param [in] a    Vector a, of type v16int32.
    @param [in] b    Vector b, of type v16int32.
    @param [in] sel  Selection condition.
    @returns         Result of the selection.
*/
INTRINSIC(v16int32) sel(v16int32 a, v16int32 b, unsigned int sel) {
  return __builtin_aie4_vadd32_mask_512(a, b, __SIGN_UNSIGNED, VSEL, sel,
                                        FP32_PAR_ORDER);
}

//! @}
// ------------------------------------------------------------

//! @defgroup intr_gpvectorop_add_v16uint32 add/sub v16uint32
//!  Vector add/sub and related intrinsics for datatype v16uint32
//! @ingroup intr_gpvectorop_add
//! @{
/**
    @brief Performs an addition operation (a+b) between a vector a of type
   v16uint32 and a vector b of type v16uint32.
    @param [in] a    Vector a, of type v16uint32.
    @param [in] b    Vector b, of type v16uint32.
    @returns         Result of addition, of type v16uint32.
*/
INTRINSIC(v16uint32) add(v16uint32 a, v16uint32 b) { return (a + b); }
/**
    @brief Performs a subtraction operation (a-b) between a vector a of type
   v16uint32 and a vector b of type v16uint32.
    @param [in] a    Vector a, of type v16uint32.
    @param [in] b    Vector b, of type v16uint32.
    @returns         Result of subtraction, of type v16uint32.
*/
INTRINSIC(v16uint32) sub(v16uint32 a, v16uint32 b) { return (a - b); }

/**
    @brief Performs vector addition or subtraction. Selection of operation is
   given by *as*. If a bit of *as* is zero an addition is performed on the
   corresponding lane, else a subtraction is performed.
    @param [in] a    Vector a, of type v16uint32.
    @param [in] b    Vector b, of type v16uint32.
    @param [in] as   Selects if addition or subtraction of lane is performed.
    @returns         Result of operation addition or subtraction operation, of
   type v16uint32.
*/
INTRINSIC(v16uint32) addsub(v16uint32 a, v16uint32 b, unsigned int as) {
  return __builtin_aie4_vadd32_mask_512(a, b, __SIGN_UNSIGNED, VADDSUB, as,
                                        FP32_PAR_ORDER);
}

/**
    @brief Negates vector a and returns the result. Also checks for which vector
   lanes a >= b is fulfilled.
    @param [in]  a    Vector a, of type v16uint32.
    @param [out] cmp  Result of: a > 0.
    @returns          Result of negation.
*/
INTRINSIC(v16uint32) neg_gtz(v16uint32 a, unsigned int &cmp) {
  return __builtin_aie4_vabs32_512(a, __SIGN_SIGNED, VNEG_GTZ, cmp);
}
/**
    @brief Negates vector a and returns the result.
    @param [in] a    Vector a, of type v16uint32.
    @returns         Result of negation.
*/
INTRINSIC(v16uint32) neg(v16uint32 a) {
  unsigned int cmp;
  return __builtin_aie4_vabs32_512(a, __SIGN_SIGNED, VNEG_GTZ, cmp);
}
//! @}

//! @defgroup intr_gpvectorop_max_v16uint32 min/max v16uint32
//!  Vector min/max and combined intrinsics for datatype v16uint32
//! @ingroup intr_gpvectorop_max
//! @{

// ------------------------------------------------------------

/**
    @brief Computes the subtraction operation among two vectors of type
   v16uint32. Also performs lane-wise a < b operation.
    @param [in]  a    Vector a, of type v16uint32.
    @param [in]  b    Vector b, of type v16uint32.
    @param [out] cmp  Result of < operation.
    @returns          Result of subtraction, of type v16uint32.
*/
INTRINSIC(v16uint32)
sub_lt(v16uint32 a, v16uint32 b, unsigned int &cmp) // static sign
{
  return __builtin_aie4_vadd32_512(a, b, __SIGN_UNSIGNED, VSUB_LT,
                                   FP32_PAR_ORDER, cmp);
}
/**
    @brief Computes the subtraction operation among two vectors of type
   v16uint32. Also performs lane-wise a < b operation.
    @param [in]  a    Vector a, of type v16uint32.
    @param [in]  b    Vector b, of type v16uint32.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @param [out] cmp  Result of < operation.
    @returns          Result of subtraction, of type v16uint32.
*/
INTRINSIC(v16uint32)
sub_lt(v16uint32 a, v16uint32 b, bool sgn, unsigned int &cmp) // dynamic sign
{
  return __builtin_aie4_vadd32_512(a, b, (uint1_t)sgn, VSUB_LT, FP32_PAR_ORDER,
                                   cmp);
}

/**
    @brief Computes the subtraction operation among two vectors of type
   v16uint32. Also performs lane-wise a >= b operation.
    @param [in]  a    Vector a, of type v16uint32.
    @param [in]  b    Vector b, of type v16uint32.
    @param [out] cmp  Result of >= operation.
    @returns          Result of subtraction, of type v16uint32.
*/
INTRINSIC(v16uint32)
sub_ge(v16uint32 a, v16uint32 b, unsigned int &cmp) // static sign
{
  return __builtin_aie4_vadd32_512(a, b, __SIGN_UNSIGNED, VSUB_GE,
                                   FP32_PAR_ORDER, cmp);
}
/**
    @brief Computes the subtraction operation among two vectors of type
   v16uint32. Also performs lane-wise a >= b operation.
    @param [in]  a    Vector a, of type v16uint32.
    @param [in]  b    Vector b, of type v16uint32.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @param [out] cmp  Result of >= operation.
    @returns          Result of subtraction, of type v16uint32.
*/
INTRINSIC(v16uint32)
sub_ge(v16uint32 a, v16uint32 b, bool sgn, unsigned int &cmp) // dynamic sign
{
  return __builtin_aie4_vadd32_512(a, b, (uint1_t)sgn, VSUB_GE, FP32_PAR_ORDER,
                                   cmp);
}

/**
    @brief Computes the maxdiff operation among two vectors of type v16uint32.
   Also performs lane-wise a < b operation.
    @param [in]  a    Vector a, of type v16uint32.
    @param [in]  b    Vector b, of type v16uint32.
    @param [out] cmp  Result of < operation.
    @returns          Result of maxdiff, of type v16uint32.
*/
INTRINSIC(v16uint32)
maxdiff_lt(v16uint32 a, v16uint32 b, unsigned int &cmp) // static sign
{
  return __builtin_aie4_vadd32_512(a, b, __SIGN_UNSIGNED, VMAXDIFF_LT,
                                   FP32_PAR_ORDER, cmp);
}
/**
    @brief Computes the maxdiff operation among two vectors of type v16uint32.
   Also performs lane-wise a < b operation.
    @param [in]  a    Vector a, of type v16uint32.
    @param [in]  b    Vector b, of type v16uint32.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @param [out] cmp  Result of < operation.
    @returns          Result of maxdiff, of type v16uint32.
*/
INTRINSIC(v16uint32)
maxdiff_lt(v16uint32 a, v16uint32 b, bool sgn,
           unsigned int &cmp) // dynamic sign
{
  return __builtin_aie4_vadd32_512(a, b, (uint1_t)sgn, VMAXDIFF_LT,
                                   FP32_PAR_ORDER, cmp);
}

/**
    @brief Computes the maxdiff operation among two vectors of type v16uint32.
    @param [in]  a           Vector a, of type v16uint32.
    @param [in]  b           Vector b, of type v16uint32.
    @returns                 Result of maxdiff, of type v16uint32.
*/
INTRINSIC(v16uint32)
maxdiff(v16uint32 a, v16uint32 b) // static sign
{
  unsigned int cmp;
  return maxdiff_lt(a, b, cmp);
}
/**
    @brief Computes the maxdiff operation among two vectors of type v16uint32.
    @param [in]  a    Vector a, of type v16uint32.
    @param [in]  b    Vector b, of type v16uint32.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @returns          Result of maxdiff, of type v16uint32.
*/
INTRINSIC(v16uint32)
maxdiff(v16uint32 a, v16uint32 b, bool sgn) // dynamic sign
{
  unsigned int cmp;
  return maxdiff_lt(a, b, sgn, cmp);
}

/**
    @brief Computes the minimum operation among two vectors of type v16uint32.
   Also performs lane-wise a >= b operation.
    @param [in]  a    Vector a, of type v16uint32.
    @param [in]  b    Vector b, of type v16uint32.
    @param [out] cmp  Result of >= operation.
    @returns          Result of minimum, of type v16uint32.
*/
INTRINSIC(v16uint32)
min_ge(v16uint32 a, v16uint32 b, unsigned int &cmp) // static sign
{
  return __builtin_aie4_vadd32_512(a, b, __SIGN_UNSIGNED, VMIN_GE,
                                   FP32_PAR_ORDER, cmp);
}
/**
    @brief Computes the minimum operation among two vectors of type v16uint32.
   Also performs lane-wise a >= b operation.
    @param [in]  a    Vector a, of type v16uint32.
    @param [in]  b    Vector b, of type v16uint32.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @param [out] cmp  Result of >= operation.
    @returns          Result of minimum, of type v16uint32.
*/
INTRINSIC(v16uint32)
min_ge(v16uint32 a, v16uint32 b, bool sgn, unsigned int &cmp) // dynamic sign
{
  return __builtin_aie4_vadd32_512(a, b, (uint1_t)sgn, VMIN_GE, FP32_PAR_ORDER,
                                   cmp);
}

/**
    @brief Computes the minimum operation among two vectors of type v16uint32.
    @param [in]  a           Vector a, of type v16uint32.
    @param [in]  b           Vector b, of type v16uint32.
    @returns                 Result of minimum, of type v16uint32.
*/
INTRINSIC(v16uint32)
min(v16uint32 a, v16uint32 b) // static sign
{
  unsigned int cmp;
  return min_ge(a, b, cmp);
}
/**
    @brief Computes the minimum operation among two vectors of type v16uint32.
    @param [in]  a    Vector a, of type v16uint32.
    @param [in]  b    Vector b, of type v16uint32.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @returns          Result of minimum, of type v16uint32.
*/
INTRINSIC(v16uint32)
min(v16uint32 a, v16uint32 b, bool sgn) // dynamic sign
{
  unsigned int cmp;
  return min_ge(a, b, sgn, cmp);
}

/**
    @brief Computes the maximum operation among two vectors of type v16uint32.
   Also performs lane-wise a < b operation.
    @param [in]  a    Vector a, of type v16uint32.
    @param [in]  b    Vector b, of type v16uint32.
    @param [out] cmp  Result of < operation.
    @returns          Result of maximum, of type v16uint32.
*/
INTRINSIC(v16uint32)
max_lt(v16uint32 a, v16uint32 b, unsigned int &cmp) // static sign
{
  return __builtin_aie4_vadd32_512(a, b, __SIGN_UNSIGNED, VMAX_LT,
                                   FP32_PAR_ORDER, cmp);
}
/**
    @brief Computes the maximum operation among two vectors of type v16uint32.
   Also performs lane-wise a < b operation.
    @param [in]  a    Vector a, of type v16uint32.
    @param [in]  b    Vector b, of type v16uint32.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @param [out] cmp  Result of < operation.
    @returns          Result of maximum, of type v16uint32.
*/
INTRINSIC(v16uint32)
max_lt(v16uint32 a, v16uint32 b, bool sgn, unsigned int &cmp) // dynamic sign
{
  return __builtin_aie4_vadd32_512(a, b, (uint1_t)sgn, VMAX_LT, FP32_PAR_ORDER,
                                   cmp);
}

/**
    @brief Computes the maximum operation among two vectors of type v16uint32.
    @param [in]  a           Vector a, of type v16uint32.
    @param [in]  b           Vector b, of type v16uint32.
    @returns                 Result of maximum, of type v16uint32.
*/
INTRINSIC(v16uint32)
max(v16uint32 a, v16uint32 b) // static sign
{
  unsigned int cmp;
  return max_lt(a, b, cmp);
}
/**
    @brief Computes the maximum operation among two vectors of type v16uint32.
    @param [in]  a    Vector a, of type v16uint32.
    @param [in]  b    Vector b, of type v16uint32.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @returns          Result of maximum, of type v16uint32.
*/
INTRINSIC(v16uint32)
max(v16uint32 a, v16uint32 b, bool sgn) // dynamic sign
{
  unsigned int cmp;
  return max_lt(a, b, sgn, cmp);
}

//! @}

//! @defgroup intr_gpvectorop_logic_v16uint32 bitwise v16uint32
//!  Vector bitwise operations for datatype v16uint32
//! @ingroup intr_gpvectorop_logic

// ------------------------------------------------------------
//! @{

/**
    @brief Performs a bitwise AND operation between a vector a of type v16uint32
   and a vector b of type v16uint32.
    @param [in] a    Vector a, of type v16uint32.
    @param [in] b    Vector b, of type v16uint32.
    @returns         Result of bitwise AND operation, of type v16uint32.
*/
INTRINSIC(v16uint32) band(v16uint32 a, v16uint32 b) { return a & b; }

/**
    @brief Performs a bitwise OR operation between a vector a of type v16uint32
   and a vector b of type v16uint32.
    @param [in] a    Vector a, of type v16uint32.
    @param [in] b    Vector b, of type v16uint32.
    @returns         Result of bitwise OR operation, of type v16uint32.
*/
INTRINSIC(v16uint32) bor(v16uint32 a, v16uint32 b) { return a | b; }

/**
    @brief Performs a bitwise XOR operation between a vector a of type v16uint32
   and a vector b of type v16uint32.
    @param [in] a    Vector a, of type v16uint32.
    @param [in] b    Vector b, of type v16uint32.
    @returns         Result of bitwise XOR operation, of type v16uint32.
*/
INTRINSIC(v16uint32) bxor(v16uint32 a, v16uint32 b) { return a ^ b; }

/**
    @brief Performs bitwise negation of a vector a of type v16uint32. Also
   checks for which vector lanes (a < 0) is fulfilled.
    @param [in]  a    Vector a, of type v16uint32.
    @param [out] cmp  Result of: a < 0.
    @returns          Result of bitwise negation
    @note  Unsigned values never fulfill (a < 0), so cmp will always be set to
   0.
*/
INTRINSIC(v16uint32)
bneg_ltz(v16uint32 a, unsigned int &cmp) // static sign
{
  v16uint32 r = __builtin_aie4_vabs32_512(a, __SIGN_SIGNED, VBNEG_LTZ, cmp);
  unsigned int zero_mask{};
  cmp = zero_mask;
  return r;
}

/**
    @brief Performs bitwise negation. Also checks for which vector lanes (a < 0)
   is fulfilled.
    @param [in]  a    Vector a, of type v16uint32.
    @param [in]  sgn  Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @param [out] cmp  Result of: a < 0.
    @returns          Result of bitwise negation.
*/
INTRINSIC(v16uint32)
bneg_ltz(v16uint32 a, bool sgn, unsigned int &cmp) // dynamic sign
{
  v16uint32 r = __builtin_aie4_vabs32_512(a, __SIGN_SIGNED, VBNEG_LTZ, cmp);
  unsigned int zero_mask{};
  cmp = sgn ? cmp : zero_mask;
  return r;
}

/**
    @brief Performs bitwise negation of a vector a of type v16uint32.
    @param a    Vector a, of type v16uint32.
    @returns    Result of operation bitwise negation.
*/
INTRINSIC(v16uint32) bneg(v16uint32 a) {
  unsigned int cmp;
  v16uint32 r = bneg_ltz(a, cmp);
  return r;
}

///! @defgroup intr_gpvectorop_abs_v16uint32 abs v16uint32
//!  Vector absolute value intrinsics for datatype v16uint32
//! @ingroup intr_gpvectorop_abs

// ------------------------------------------------------------
//! @{
/**
    @brief Returns the lane-wise absolute value of a vector a of type v16uint32.
   Also checks for which vector lanes (a > 0) is fulfilled.
    @param [in]  a    Vector a, of type v16uint32.
    @param [out] cmp  Result of: a > 0
    @returns          Result of: abs(a)
*/
INTRINSIC(v16uint32)
abs_gtz(v16uint32 a, unsigned int &cmp) // static sign
{
  return __builtin_aie4_vabs32_512(a, __SIGN_UNSIGNED, VABS_GTZ, cmp);
}

/**
    @brief Returns the lane-wise absolute value of a vector a of type v16uint32.
   Also checks for which vector lanes (a > 0) is fulfilled.
    @param [in]  a    Vector a, of type v16uint32.
    @param [in]  sgn  Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @param [out] cmp  Result of: a > 0
    @returns          Result of: abs(a)
*/
INTRINSIC(v16uint32)
abs_gtz(v16uint32 a, bool sgn, unsigned int &cmp) // dynamic sign
{
  return __builtin_aie4_vabs32_512(a, (uint1_t)sgn, VABS_GTZ, cmp);
}

/**
    @brief Returns the lane-wise absolute value of a vector a of type v16uint32.
    @param [in] a    Vector a, of type v16uint32.
    @returns         Result of: abs(a)
*/
INTRINSIC(v16uint32)
abs(v16uint32 a) // static sign
{
  return a;
}

/**
    @brief Returns the lane-wise absolute value of a vector a of type v16uint32.
    @param [in] a    Vector a, of type v16uint32.
    @param [in] sgn  Sign flag indicating whether vector a is signed (1) or
   unsigned (0).
    @returns         Result of: abs(a)
*/
INTRINSIC(v16uint32)
abs(v16uint32 a, bool sgn) // dynamic sign
{
  unsigned int cmp;
  return abs_gtz(a, sgn, cmp);
}

//! @}

// ------------------------------------------------------------
//! @defgroup intr_gpvectorop_cmp_v16uint32 cmp v16uint32
//!  Vector comparison intrinsics for datatype v16uint32
//! @ingroup intr_gpvectorop_cmp
//! @{
/**
    @brief Checks for which vector lanes a < b is fulfilled.
    @param [in] a    Vector a, of type v16uint32.
    @param [in] b    Vector b, of type v16uint32.
    @returns         Result of: a < b.
*/
INTRINSIC(unsigned int)
lt(v16uint32 a, v16uint32 b) // static sign
{
  unsigned int cmp;
  __builtin_aie4_vadd32_512(a, b, __SIGN_UNSIGNED, VLT, FP32_PAR_ORDER, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a >= b is fulfilled.
    @param [in] a    Vector a, of type v16uint32.
    @param [in] b    Vector b, of type v16uint32.
    @returns         Result of: a >= b.
*/
INTRINSIC(unsigned int)
ge(v16uint32 a, v16uint32 b) // static sign
{
  unsigned int cmp;
  __builtin_aie4_vadd32_512(a, b, __SIGN_UNSIGNED, VGE, FP32_PAR_ORDER, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a <= b is fulfilled.
    @param [in] a    Vector a, of type v16uint32.
    @param [in] b    Vector b, of type v16uint32.
    @returns         Result of: a <= b.
*/
INTRINSIC(unsigned int) le(v16uint32 a, v16uint32 b) { return ge(b, a); }

/**
    @brief Checks for which vector lanes a > b is fulfilled.
    @param [in] a    Vector a, of type v16uint32.
    @param [in] b    Vector b, of type v16uint32.
    @returns         Result of: a > b.
*/
INTRINSIC(unsigned int) gt(v16uint32 a, v16uint32 b) { return lt(b, a); }

/**
    @brief Checks for which vector lanes a < b is fulfilled.
    @param [in] a    Vector a, of type v16uint32.
    @param [in] b    Vector b, of type v16uint32.
    @param [in] sgn  Sign flag indicating whether vectors a and b are signed (1)
   or unsigned (0).
    @returns         Result of: a < b.
*/
INTRINSIC(unsigned int)
lt(v16uint32 a, v16uint32 b, bool sgn) // dynamic sign
{
  unsigned int cmp;
  __builtin_aie4_vadd32_512(a, b, (uint1_t)sgn, VLT, FP32_PAR_ORDER, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a >= b is fulfilled.
    @param [in] a    Vector a, of type v16uint32.
    @param [in] b    Vector b, of type v16uint32.
    @param [in] sgn  Sign flag indicating whether vectors a and b are signed (1)
   or unsigned (0).
    @returns         Result of: a >= b.
*/
INTRINSIC(unsigned int)
ge(v16uint32 a, v16uint32 b, bool sgn) // dynamic sign
{
  unsigned int cmp;
  __builtin_aie4_vadd32_512(a, b, (uint1_t)sgn, VGE, FP32_PAR_ORDER, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a <= b is fulfilled.
    @param [in] a    Vector a, of type v16uint32.
    @param [in] b    Vector b, of type v16uint32.
    @param [in] sgn  Sign flag indicating whether vectors a and b are signed (1)
   or unsigned (0).
    @returns         Result of: a <= b.
*/
INTRINSIC(unsigned int) le(v16uint32 a, v16uint32 b, bool sgn) {
  return ge(b, a, sgn);
}
/**
    @brief Checks for which vector lanes a > b is fulfilled.
    @param [in] a    Vector a, of type v16uint32.
    @param [in] b    Vector b, of type v16uint32.
    @param [in] sgn  Sign flag indicating whether vectors a and b are signed (1)
   or unsigned (0).
    @returns         Result of: a > b.
*/
INTRINSIC(unsigned int) gt(v16uint32 a, v16uint32 b, bool sgn) {
  return lt(b, a, sgn);
}

/**
    @brief Checks for which vector lanes a < 0 is fulfilled.
    @param [in] a    Vector a, of type v16uint32.
    @returns         Result of: a < 0.
*/
INTRINSIC(unsigned int)
ltz(v16uint32 a) // static sign
{
  unsigned int cmp;
  bneg_ltz(a, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a < 0 is fulfilled.
    @param [in] a    Vector a, of type v16uint32.
    @param [in] sgn  Sign flag indicating whether vectors a and b are signed (1)
   or unsigned (0).
    @returns         Result of: a < 0.
*/
INTRINSIC(unsigned int)
ltz(v16uint32 a, bool sgn) // dynamic sign
{
  unsigned int cmp;
  bneg_ltz(a, sgn, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a > 0 is fulfilled.
    @param [in] a    Vector a, of type v16uint32.
    @returns         Result of: a > 0.
*/
INTRINSIC(unsigned int)
gtz(v16uint32 a) // static sign
{
  unsigned int cmp;
  abs_gtz(a, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a > 0 is fulfilled.
    @param [in] a    Vector a, of type v16uint32.
    @param [in] sgn  Sign flag indicating whether vectors a and b are signed (1)
   or unsigned (0).
    @returns         Result of: a > 0.
*/
INTRINSIC(unsigned int)
gtz(v16uint32 a, bool sgn) // dynamic sign
{
  unsigned int cmp;
  abs_gtz(a, sgn, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a == 0 is fulfilled.
    @param [in] a    Vector a, of type v16uint32.
    @returns         Result of: a == 0.
*/
INTRINSIC(unsigned int) eqz(v16uint32 a) {
  unsigned int cmp;
  __builtin_aie4_vabs32_512(a, __SIGN_SIGNED, VEQZ, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a == b is fulfilled.
    @param [in] a    Vector a, of type v16uint32.
    @param [in] b    Vector b, of type v16uint32.
    @returns         Result of: a == b.
*/
INTRINSIC(unsigned int) eq(v16uint32 a, v16uint32 b) { return eqz(sub(a, b)); }

/**
    @brief Checks for which vector lanes a != b is fulfilled.
    @param [in] a    Vector a, of type v16uint32.
    @param [in] b    Vector b, of type v16uint32.
    @returns         Result of: a != b.
*/
INTRINSIC(unsigned int) ne(v16uint32 a, v16uint32 b) {
  return eq(a, b) ^ 0xffffffff;
}
//! @}

// ------------------------------------------------------------
//! @defgroup intr_gpvectorop_sel_v16uint32 select v16uint32
//!  Vector selection intrinsics for datatype v16uint32
//! @ingroup intr_gpvectorop_sel
//! @{
/**
    @brief Performs lane wise selection between vectors a and b. If a bit of
   *sel* if zero the lane of vector a is selected, else the lane of vector b is
   selected.
    @param [in] a    Vector a, of type v16uint32.
    @param [in] b    Vector b, of type v16uint32.
    @param [in] sel  Selection condition.
    @returns         Result of the selection.
*/
INTRINSIC(v16uint32) sel(v16uint32 a, v16uint32 b, unsigned int sel) {
  return __builtin_aie4_vadd32_mask_512(a, b, __SIGN_UNSIGNED, VSEL, sel,
                                        FP32_PAR_ORDER);
}

//! @}
// ------------------------------------------------------------

//! @defgroup intr_gpvectorop_max_v32bfloat16 min/max v32bfloat16
//!  Vector min/max and combined intrinsics for datatype v32bfloat16
//! @ingroup intr_gpvectorop_max
//! @{

// ------------------------------------------------------------

/**
    @brief Computes the minimum operation among two vectors of type v32bfloat16.
   Also performs lane-wise a >= b operation.
    @param [in]  a           Vector a, of type v32bfloat16.
    @param [in]  b           Vector b, of type v32bfloat16.
    @param [in]  fp_order    Floating point ordering: FP32_PAR_ORDER (IEEE order
   where +0 = -0) or FP32_TOT_ORDER (total order where +0 > -0).
    @param [out] cmp         Result of >= operation.
    @returns                 Result of minimum, of type v32bfloat16.
*/
INTRINSIC(v32bfloat16)
min_ge(v32bfloat16 a, v32bfloat16 b, uint1_t fp_order,
       unsigned int &cmp) // static sign
{
  return __builtin_aie4_vaddbfloat16_512(a, b, __SIGN_SIGNED, VMIN_GE_BF16,
                                         fp_order, cmp);
}
/**
    @brief Computes the minimum operation among two vectors of type v32bfloat16.
   Also performs lane-wise a >= b operation.
    @param [in]  a    Vector a, of type v32bfloat16.
    @param [in]  b    Vector b, of type v32bfloat16.
    @param [out] cmp  Result of >= operation.
    @returns          Result of minimum, of type v32bfloat16.
*/
INTRINSIC(v32bfloat16) min_ge(v32bfloat16 a, v32bfloat16 b, unsigned int &cmp) {
  return min_ge(a, b, FP32_PAR_ORDER, cmp);
}

/**
    @brief Computes the minimum operation among two vectors of type v32bfloat16.
    @param [in]  a           Vector a, of type v32bfloat16.
    @param [in]  b           Vector b, of type v32bfloat16.
    @param [in]  fp_order    Floating point ordering: FP32_PAR_ORDER (IEEE order
   where +0 = -0) or FP32_TOT_ORDER (total order where +0 > -0).
    @returns                 Result of minimum.
*/
INTRINSIC(v32bfloat16)
min(v32bfloat16 a, v32bfloat16 b, uint1_t fp_order) // static sign
{
  unsigned int cmp;
  return min_ge(a, b, fp_order, cmp);
}
/**
    @brief Computes the minimum operation among two vectors of type v32bfloat16.
    @param [in]  a           Vector a, of type v32bfloat16.
    @param [in]  b           Vector b, of type v32bfloat16.
    @returns                 Result of minimum, of type v32bfloat16.
*/
INTRINSIC(v32bfloat16) min(v32bfloat16 a, v32bfloat16 b) {
  return min(a, b, FP32_PAR_ORDER);
}

/**
    @brief Computes the maximum operation among two vectors of type v32bfloat16.
   Also performs lane-wise a < b operation.
    @param [in]  a           Vector a, of type v32bfloat16.
    @param [in]  b           Vector b, of type v32bfloat16.
    @param [in]  fp_order    Floating point ordering: FP32_PAR_ORDER (IEEE order
   where +0 = -0) or FP32_TOT_ORDER (total order where +0 > -0).
    @param [out] cmp         Result of < operation.
    @returns                 Result of maximum, of type v32bfloat16.
*/
INTRINSIC(v32bfloat16)
max_lt(v32bfloat16 a, v32bfloat16 b, uint1_t fp_order,
       unsigned int &cmp) // static sign
{
  return __builtin_aie4_vaddbfloat16_512(a, b, __SIGN_SIGNED, VMAX_LT_BF16,
                                         fp_order, cmp);
}
/**
    @brief Computes the maximum operation among two vectors of type v32bfloat16.
   Also performs lane-wise a < b operation.
    @param [in]  a    Vector a, of type v32bfloat16.
    @param [in]  b    Vector b, of type v32bfloat16.
    @param [out] cmp  Result of < operation.
    @returns          Result of maximum, of type v32bfloat16.
*/
INTRINSIC(v32bfloat16) max_lt(v32bfloat16 a, v32bfloat16 b, unsigned int &cmp) {
  return max_lt(a, b, FP32_PAR_ORDER, cmp);
}

/**
    @brief Computes the maximum operation among two vectors of type v32bfloat16.
    @param [in]  a           Vector a, of type v32bfloat16.
    @param [in]  b           Vector b, of type v32bfloat16.
    @param [in]  fp_order    Floating point ordering: FP32_PAR_ORDER (IEEE order
   where +0 = -0) or FP32_TOT_ORDER (total order where +0 > -0).
    @returns                 Result of maximum.
*/
INTRINSIC(v32bfloat16)
max(v32bfloat16 a, v32bfloat16 b, uint1_t fp_order) // static sign
{
  unsigned int cmp;
  return max_lt(a, b, fp_order, cmp);
}
/**
    @brief Computes the maximum operation among two vectors of type v32bfloat16.
    @param [in]  a           Vector a, of type v32bfloat16.
    @param [in]  b           Vector b, of type v32bfloat16.
    @returns                 Result of maximum, of type v32bfloat16.
*/
INTRINSIC(v32bfloat16) max(v32bfloat16 a, v32bfloat16 b) {
  return max(a, b, FP32_PAR_ORDER);
}

//! @}

//! @defgroup intr_gpvectorop_logic_v32bfloat16 bitwise v32bfloat16
//!  Vector bitwise operations for datatype v32bfloat16
//! @ingroup intr_gpvectorop_logic

// ------------------------------------------------------------
//! @{

/**
    @brief Performs a bitwise AND operation between a vector a of type
   v32bfloat16 and a vector b of type v32bfloat16.
    @param [in] a    Vector a, of type v32bfloat16.
    @param [in] b    Vector b, of type v32bfloat16.
    @returns         Result of bitwise AND operation, of type v32bfloat16.
*/
INTRINSIC(v32bfloat16) band(v32bfloat16 a, v32bfloat16 b) {
  return __builtin_bit_cast(v16int32, __builtin_bit_cast(v16int32, a) &
                                          __builtin_bit_cast(v16int32, b));
}

/**
    @brief Performs a bitwise OR operation between a vector a of type
   v32bfloat16 and a vector b of type v32bfloat16.
    @param [in] a    Vector a, of type v32bfloat16.
    @param [in] b    Vector b, of type v32bfloat16.
    @returns         Result of bitwise OR operation, of type v32bfloat16.
*/
INTRINSIC(v32bfloat16) bor(v32bfloat16 a, v32bfloat16 b) {
  return __builtin_bit_cast(v16int32, __builtin_bit_cast(v16int32, a) |
                                          __builtin_bit_cast(v16int32, b));
}

/**
    @brief Performs a bitwise XOR operation between a vector a of type
   v32bfloat16 and a vector b of type v32bfloat16.
    @param [in] a    Vector a, of type v32bfloat16.
    @param [in] b    Vector b, of type v32bfloat16.
    @returns         Result of bitwise XOR operation, of type v32bfloat16.
*/
INTRINSIC(v32bfloat16) bxor(v32bfloat16 a, v32bfloat16 b) {
  return __builtin_bit_cast(v16int32, __builtin_bit_cast(v16int32, a) ^
                                          __builtin_bit_cast(v16int32, b));
}

/**
    @brief Performs a bitwise negation operation of a vector a of type
   v32bfloat16.
    @param [in] a    Vector a, of type v32bfloat16.
    @returns         Result of operation bitwise negation.
*/
INTRINSIC(v32bfloat16) bneg(v32bfloat16 a) {
  unsigned int cmp;
  return (v32bfloat16)bneg_ltz((v32int16)a, cmp);
}

///! @defgroup intr_gpvectorop_abs_v32bfloat16 abs v32bfloat16
//!  Vector absolute value intrinsics for datatype v32bfloat16
//! @ingroup intr_gpvectorop_abs

// ------------------------------------------------------------
//! @{
/**
    @brief Returns the lane-wise absolute value of a vector a of type
   v32bfloat16.
    @param [in] a    Vector a, of type v32bfloat16.
    @returns         Result of: abs(a)
*/
INTRINSIC(v32bfloat16) abs(v32bfloat16 a) {
  return band(a, (v32bfloat16)broadcast_to_v32uint16(0x7fff));
}
//! @}

// ------------------------------------------------------------
//! @defgroup intr_gpvectorop_cmp_v32bfloat16 cmp v32bfloat16
//!  Vector comparison intrinsics for datatype v32bfloat16
//! @ingroup intr_gpvectorop_cmp
//! @{
/**
    @brief Checks for which vector lanes a < b is fulfilled.
    @param [in] a         Vector a, of type v32bfloat16.
    @param [in] b         Vector b, of type v32bfloat16.
    @param [in] fp_order  Floating point ordering: FP32_PAR_ORDER (IEEE order
   where +0 = -0) or FP32_TOT_ORDER (total order where +0 > -0).
    @returns              Result of: a < b.
*/
INTRINSIC(unsigned int)
lt(v32bfloat16 a, v32bfloat16 b, uint1_t fp_order) // static sign
{
  unsigned int cmp;
  __builtin_aie4_vaddbfloat16_512(a, b, __SIGN_SIGNED, VLT_BF16, fp_order, cmp);
  return cmp;
}
/**
    @brief Checks for which vector lanes a < b is fulfilled, using
   FP32_PAR_ORDER (IEEE order where +0 = -0) as default value.
    @param [in] a    Vector a, of type v32bfloat16.
    @param [in] b    Vector b, of type v32bfloat16.
    @returns         Result of: a < b.
*/
INTRINSIC(unsigned int) lt(v32bfloat16 a, v32bfloat16 b) {
  return lt(a, b, FP32_PAR_ORDER);
}

/**
    @brief Checks for which vector lanes a >= b is fulfilled.
    @param [in] a         Vector a, of type v32bfloat16.
    @param [in] b         Vector b, of type v32bfloat16.
    @param [in] fp_order  Floating point ordering: FP32_PAR_ORDER (IEEE order
   where +0 = -0) or FP32_TOT_ORDER (total order where +0 > -0).
    @returns              Result of: a >= b.
*/
INTRINSIC(unsigned int)
ge(v32bfloat16 a, v32bfloat16 b, uint1_t fp_order) // static sign
{
  unsigned int cmp;
  __builtin_aie4_vaddbfloat16_512(a, b, __SIGN_SIGNED, VGE_BF16, fp_order, cmp);
  return cmp;
}
/**
    @brief Checks for which vector lanes a >= b is fulfilled, using
   FP32_PAR_ORDER (IEEE order where +0 = -0) as default value.
    @param [in] a    Vector a, of type v32bfloat16.
    @param [in] b    Vector b, of type v32bfloat16.
    @returns         Result of: a >= b.
*/
INTRINSIC(unsigned int) ge(v32bfloat16 a, v32bfloat16 b) {
  return ge(a, b, FP32_PAR_ORDER);
}

/**
    @brief Checks for which vector lanes a <= b is fulfilled.
    @param [in] a    Vector a, of type v32bfloat16.
    @param [in] b    Vector b, of type v32bfloat16.
    @param fp_order  Floating point ordering: FP32_PAR_ORDER (IEEE order where
   +0 = -0) or FP32_TOT_ORDER (total order where +0 > -0).
    @returns         Result of: a <= b.
*/
INTRINSIC(unsigned int) le(v32bfloat16 a, v32bfloat16 b, uint1_t fp_order) {
  return ge(b, a, fp_order);
}
/**
    @brief Checks for which vector lanes a <= b is fulfilled, using
   FP32_PAR_ORDER (IEEE order where +0 = -0) as default value.
    @param [in] a    Vector a, of type v32bfloat16.
    @param [in] b    Vector b, of type v32bfloat16.
    @returns         Result of: a <= b.
*/
INTRINSIC(unsigned int) le(v32bfloat16 a, v32bfloat16 b) {
  return le(a, b, FP32_PAR_ORDER);
}

/**
    @brief Checks for which vector lanes a > b is fulfilled.
    @param [in] a         Vector a, of type v32bfloat16.
    @param [in] b         Vector b, of type v32bfloat16.
    @param [in] fp_order  Floating point ordering: FP32_PAR_ORDER (IEEE order
   where +0 = -0) or FP32_TOT_ORDER (total order where +0 > -0).
    @returns              Result of: a > b.
*/
INTRINSIC(unsigned int) gt(v32bfloat16 a, v32bfloat16 b, uint1_t fp_order) {
  return lt(b, a, fp_order);
}
/**
    @brief Checks for which vector lanes a > b is fulfilled, using
   FP32_PAR_ORDER (IEEE order where +0 = -0) as default value.
    @param [in] a    Vector a, of type v32bfloat16.
    @param [in] b    Vector b, of type v32bfloat16.
    @returns         Result of: a > b.
*/
INTRINSIC(unsigned int) gt(v32bfloat16 a, v32bfloat16 b) {
  return gt(a, b, FP32_PAR_ORDER);
}

/**
    @brief Checks for which vector lanes a < 0 is fulfilled.
    @param [in] a    Vector a, of type v32bfloat16.
    @returns         Result of: a < 0.
*/
INTRINSIC(unsigned int) ltz(v32bfloat16 a) {
  return lt(a, (v32bfloat16)broadcast_to_v32uint16(0x8000u),
            FP32_TOT_ORDER); // a < -0.0f
}

/**
    @brief Checks for which vector lanes a > 0 is fulfilled.
    @param [in] a    Vector a, of type v32bfloat16.
    @returns         Result of: a > 0.
*/
INTRINSIC(unsigned int) gtz(v32bfloat16 a) {
  return gt(a, (v32bfloat16)broadcast_to_v32uint16(0x0000),
            FP32_TOT_ORDER); // a > +0.0f;
}

/**
    @brief Checks for which vector lanes a == 0 is fulfilled.
    @param [in] a    Vector a, of type v32bfloat16.
    @returns         Result of: a == 0.
*/
INTRINSIC(unsigned int) eqz(v32bfloat16 a) {
  unsigned int cmp;
  __builtin_aie4_vabs16_512(abs(a), __SIGN_SIGNED, VEQZ, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a == b is fulfilled.
    @param [in] a         Vector a, of type v32bfloat16.
    @param [in] b         Vector b, of type v32bfloat16.
    @param [in] fp_order  Floating point ordering: FP32_PAR_ORDER (IEEE order
   where +0 = -0) or FP32_TOT_ORDER (total order where +0 > -0).
    @returns              Result of: a == b.
*/
INTRINSIC(unsigned int) eq(v32bfloat16 a, v32bfloat16 b, uint1_t fp_order) {
  return le(a, b, fp_order) & ge(a, b, fp_order);
}

/**
    @brief Checks for which vector lanes a == b is fulfilled, using
   FP32_PAR_ORDER (IEEE order where +0 = -0) as default value.
    @param [in] a    Vector a, of type v32bfloat16.
    @param [in] b    Vector b, of type v32bfloat16.
    @returns         Result of: a == b.
*/
INTRINSIC(unsigned int) eq(v32bfloat16 a, v32bfloat16 b) {
  return eq(a, b, FP32_PAR_ORDER);
}

/**
    @brief Checks for which vector lanes a != b is fulfilled.
    @param [in] a         Vector a, of type v32bfloat16.
    @param [in] b         Vector b, of type v32bfloat16.
    @param [in] fp_order  Floating point ordering: FP32_PAR_ORDER (IEEE order
   where +0 = -0) or FP32_TOT_ORDER (total order where +0 > -0).
    @returns              Result of: a != b.
*/
INTRINSIC(unsigned int) ne(v32bfloat16 a, v32bfloat16 b, uint1_t fp_order) {
  return lt(a, b, fp_order) | gt(a, b, fp_order);
}

/**
    @brief Checks for which vector lanes a != b is fulfilled, using
   FP32_PAR_ORDER (IEEE order where +0 = -0) as default value.
    @param [in] a    Vector a, of type v32bfloat16.
    @param [in] b    Vector b, of type v32bfloat16.
    @returns         Result of: a != b.
*/
INTRINSIC(unsigned int) ne(v32bfloat16 a, v32bfloat16 b) {
  return ne(a, b, FP32_PAR_ORDER);
}

//! @}

// ------------------------------------------------------------
//! @defgroup intr_gpvectorop_sel_v32bfloat16 select v32bfloat16
//!  Vector selection intrinsics for datatype v32bfloat16
//! @ingroup intr_gpvectorop_sel
//! @{
/**
    @brief Performs lane wise selection between vectors a and b. If a bit of
   *sel* if zero the lane of vector a is selected, else the lane of vector b is
   selected.
    @param [in] a    Vector a, of type v32bfloat16.
    @param [in] b    Vector b, of type v32bfloat16.
    @param [in] sel  Selection condition.
    @returns         Result of the selection.
*/
INTRINSIC(v32bfloat16) sel(v32bfloat16 a, v32bfloat16 b, unsigned int sel) {
  return __builtin_aie4_vadd16_mask_512(a, b, __SIGN_UNSIGNED, VSEL, sel,
                                        FP32_PAR_ORDER);
}

//! @}
// ------------------------------------------------------------

//! @defgroup intr_gpvectorop_max_v32float16 min/max v32float16
//!  Vector min/max and combined intrinsics for datatype v32float16
//! @ingroup intr_gpvectorop_max
//! @{

// ------------------------------------------------------------

/**
    @brief Computes the minimum operation among two vectors of type v32float16.
   Also performs lane-wise a >= b operation.
    @param [in]  a           Vector a, of type v32float16.
    @param [in]  b           Vector b, of type v32float16.
    @param [in]  fp_order    Floating point ordering: FP32_PAR_ORDER (IEEE order
   where +0 = -0) or FP32_TOT_ORDER (total order where +0 > -0).
    @param [out] cmp         Result of >= operation.
    @returns                 Result of minimum, of type v32float16.
*/
INTRINSIC(v32float16)
min_ge(v32float16 a, v32float16 b, uint1_t fp_order,
       unsigned int &cmp) // static sign
{
  return __builtin_aie4_vaddfloat16_512(a, b, __SIGN_SIGNED, VMIN_GE_FP16,
                                        fp_order, cmp);
}
/**
    @brief Computes the minimum operation among two vectors of type v32float16.
   Also performs lane-wise a >= b operation.
    @param [in]  a    Vector a, of type v32float16.
    @param [in]  b    Vector b, of type v32float16.
    @param [out] cmp  Result of >= operation.
    @returns          Result of minimum, of type v32float16.
*/
INTRINSIC(v32float16) min_ge(v32float16 a, v32float16 b, unsigned int &cmp) {
  return min_ge(a, b, FP32_PAR_ORDER, cmp);
}

/**
    @brief Computes the minimum operation among two vectors of type v32float16.
    @param [in]  a           Vector a, of type v32float16.
    @param [in]  b           Vector b, of type v32float16.
    @param [in]  fp_order    Floating point ordering: FP32_PAR_ORDER (IEEE order
   where +0 = -0) or FP32_TOT_ORDER (total order where +0 > -0).
    @returns                 Result of minimum.
*/
INTRINSIC(v32float16)
min(v32float16 a, v32float16 b, uint1_t fp_order) // static sign
{
  unsigned int cmp;
  return min_ge(a, b, fp_order, cmp);
}
/**
    @brief Computes the minimum operation among two vectors of type v32float16.
    @param [in]  a           Vector a, of type v32float16.
    @param [in]  b           Vector b, of type v32float16.
    @returns                 Result of minimum, of type v32float16.
*/
INTRINSIC(v32float16) min(v32float16 a, v32float16 b) {
  return min(a, b, FP32_PAR_ORDER);
}

/**
    @brief Computes the maximum operation among two vectors of type v32float16.
   Also performs lane-wise a < b operation.
    @param [in]  a           Vector a, of type v32float16.
    @param [in]  b           Vector b, of type v32float16.
    @param [in]  fp_order    Floating point ordering: FP32_PAR_ORDER (IEEE order
   where +0 = -0) or FP32_TOT_ORDER (total order where +0 > -0).
    @param [out] cmp         Result of < operation.
    @returns                 Result of maximum, of type v32float16.
*/
INTRINSIC(v32float16)
max_lt(v32float16 a, v32float16 b, uint1_t fp_order,
       unsigned int &cmp) // static sign
{
  return __builtin_aie4_vaddfloat16_512(a, b, __SIGN_SIGNED, VMAX_LT_FP16,
                                        fp_order, cmp);
}
/**
    @brief Computes the maximum operation among two vectors of type v32float16.
   Also performs lane-wise a < b operation.
    @param [in]  a    Vector a, of type v32float16.
    @param [in]  b    Vector b, of type v32float16.
    @param [out] cmp  Result of < operation.
    @returns          Result of maximum, of type v32float16.
*/
INTRINSIC(v32float16) max_lt(v32float16 a, v32float16 b, unsigned int &cmp) {
  return max_lt(a, b, FP32_PAR_ORDER, cmp);
}

/**
    @brief Computes the maximum operation among two vectors of type v32float16.
    @param [in]  a           Vector a, of type v32float16.
    @param [in]  b           Vector b, of type v32float16.
    @param [in]  fp_order    Floating point ordering: FP32_PAR_ORDER (IEEE order
   where +0 = -0) or FP32_TOT_ORDER (total order where +0 > -0).
    @returns                 Result of maximum.
*/
INTRINSIC(v32float16)
max(v32float16 a, v32float16 b, uint1_t fp_order) // static sign
{
  unsigned int cmp;
  return max_lt(a, b, fp_order, cmp);
}
/**
    @brief Computes the maximum operation among two vectors of type v32float16.
    @param [in]  a           Vector a, of type v32float16.
    @param [in]  b           Vector b, of type v32float16.
    @returns                 Result of maximum, of type v32float16.
*/
INTRINSIC(v32float16) max(v32float16 a, v32float16 b) {
  return max(a, b, FP32_PAR_ORDER);
}

//! @}

//! @defgroup intr_gpvectorop_logic_v32float16 bitwise v32float16
//!  Vector bitwise operations for datatype v32float16
//! @ingroup intr_gpvectorop_logic

// ------------------------------------------------------------
//! @{

/**
    @brief Performs a bitwise AND operation between a vector a of type
   v32float16 and a vector b of type v32float16.
    @param [in] a    Vector a, of type v32float16.
    @param [in] b    Vector b, of type v32float16.
    @returns         Result of bitwise AND operation, of type v32float16.
*/
INTRINSIC(v32float16) band(v32float16 a, v32float16 b) {
  return __builtin_bit_cast(v16int32, __builtin_bit_cast(v16int32, a) &
                                          __builtin_bit_cast(v16int32, b));
}

/**
    @brief Performs a bitwise OR operation between a vector a of type v32float16
   and a vector b of type v32float16.
    @param [in] a    Vector a, of type v32float16.
    @param [in] b    Vector b, of type v32float16.
    @returns         Result of bitwise OR operation, of type v32float16.
*/
INTRINSIC(v32float16) bor(v32float16 a, v32float16 b) {
  return __builtin_bit_cast(v16int32, __builtin_bit_cast(v16int32, a) |
                                          __builtin_bit_cast(v16int32, b));
}

/**
    @brief Performs a bitwise XOR operation between a vector a of type
   v32float16 and a vector b of type v32float16.
    @param [in] a    Vector a, of type v32float16.
    @param [in] b    Vector b, of type v32float16.
    @returns         Result of bitwise XOR operation, of type v32float16.
*/
INTRINSIC(v32float16) bxor(v32float16 a, v32float16 b) {
  return __builtin_bit_cast(v16int32, __builtin_bit_cast(v16int32, a) ^
                                          __builtin_bit_cast(v16int32, b));
}

/**
    @brief Performs a bitwise negation operation of a vector a of type
   v32float16.
    @param [in] a    Vector a, of type v32float16.
    @returns         Result of operation bitwise negation.
*/
INTRINSIC(v32float16) bneg(v32float16 a) {
  unsigned int cmp;
  return (v32float16)bneg_ltz((v32int16)a, cmp);
}

///! @defgroup intr_gpvectorop_abs_v32float16 abs v32float16
//!  Vector absolute value intrinsics for datatype v32float16
//! @ingroup intr_gpvectorop_abs

// ------------------------------------------------------------
//! @{
/**
    @brief Returns the lane-wise absolute value of a vector a of type
   v32float16.
    @param [in] a    Vector a, of type v32float16.
    @returns         Result of: abs(a)
*/
INTRINSIC(v32float16) abs(v32float16 a) {
  return band(a, (v32float16)broadcast_to_v32uint16(0x7fff));
}
//! @}

// ------------------------------------------------------------
//! @defgroup intr_gpvectorop_cmp_v32float16 cmp v32float16
//!  Vector comparison intrinsics for datatype v32float16
//! @ingroup intr_gpvectorop_cmp
//! @{
/**
    @brief Checks for which vector lanes a < b is fulfilled.
    @param [in] a         Vector a, of type v32float16.
    @param [in] b         Vector b, of type v32float16.
    @param [in] fp_order  Floating point ordering: FP32_PAR_ORDER (IEEE order
   where +0 = -0) or FP32_TOT_ORDER (total order where +0 > -0).
    @returns              Result of: a < b.
*/
INTRINSIC(unsigned int)
lt(v32float16 a, v32float16 b, uint1_t fp_order) // static sign
{
  unsigned int cmp;
  __builtin_aie4_vaddfloat16_512(a, b, __SIGN_SIGNED, VLT_FP16, fp_order, cmp);
  return cmp;
}
/**
    @brief Checks for which vector lanes a < b is fulfilled, using
   FP32_PAR_ORDER (IEEE order where +0 = -0) as default value.
    @param [in] a    Vector a, of type v32float16.
    @param [in] b    Vector b, of type v32float16.
    @returns         Result of: a < b.
*/
INTRINSIC(unsigned int) lt(v32float16 a, v32float16 b) {
  return lt(a, b, FP32_PAR_ORDER);
}

/**
    @brief Checks for which vector lanes a >= b is fulfilled.
    @param [in] a         Vector a, of type v32float16.
    @param [in] b         Vector b, of type v32float16.
    @param [in] fp_order  Floating point ordering: FP32_PAR_ORDER (IEEE order
   where +0 = -0) or FP32_TOT_ORDER (total order where +0 > -0).
    @returns              Result of: a >= b.
*/
INTRINSIC(unsigned int)
ge(v32float16 a, v32float16 b, uint1_t fp_order) // static sign
{
  unsigned int cmp;
  __builtin_aie4_vaddfloat16_512(a, b, __SIGN_SIGNED, VGE_FP16, fp_order, cmp);
  return cmp;
}
/**
    @brief Checks for which vector lanes a >= b is fulfilled, using
   FP32_PAR_ORDER (IEEE order where +0 = -0) as default value.
    @param [in] a    Vector a, of type v32float16.
    @param [in] b    Vector b, of type v32float16.
    @returns         Result of: a >= b.
*/
INTRINSIC(unsigned int) ge(v32float16 a, v32float16 b) {
  return ge(a, b, FP32_PAR_ORDER);
}

/**
    @brief Checks for which vector lanes a <= b is fulfilled.
    @param [in] a    Vector a, of type v32float16.
    @param [in] b    Vector b, of type v32float16.
    @param fp_order  Floating point ordering: FP32_PAR_ORDER (IEEE order where
   +0 = -0) or FP32_TOT_ORDER (total order where +0 > -0).
    @returns         Result of: a <= b.
*/
INTRINSIC(unsigned int) le(v32float16 a, v32float16 b, uint1_t fp_order) {
  return ge(b, a, fp_order);
}
/**
    @brief Checks for which vector lanes a <= b is fulfilled, using
   FP32_PAR_ORDER (IEEE order where +0 = -0) as default value.
    @param [in] a    Vector a, of type v32float16.
    @param [in] b    Vector b, of type v32float16.
    @returns         Result of: a <= b.
*/
INTRINSIC(unsigned int) le(v32float16 a, v32float16 b) {
  return le(a, b, FP32_PAR_ORDER);
}

/**
    @brief Checks for which vector lanes a > b is fulfilled.
    @param [in] a         Vector a, of type v32float16.
    @param [in] b         Vector b, of type v32float16.
    @param [in] fp_order  Floating point ordering: FP32_PAR_ORDER (IEEE order
   where +0 = -0) or FP32_TOT_ORDER (total order where +0 > -0).
    @returns              Result of: a > b.
*/
INTRINSIC(unsigned int) gt(v32float16 a, v32float16 b, uint1_t fp_order) {
  return lt(b, a, fp_order);
}
/**
    @brief Checks for which vector lanes a > b is fulfilled, using
   FP32_PAR_ORDER (IEEE order where +0 = -0) as default value.
    @param [in] a    Vector a, of type v32float16.
    @param [in] b    Vector b, of type v32float16.
    @returns         Result of: a > b.
*/
INTRINSIC(unsigned int) gt(v32float16 a, v32float16 b) {
  return gt(a, b, FP32_PAR_ORDER);
}

/**
    @brief Checks for which vector lanes a < 0 is fulfilled.
    @param [in] a    Vector a, of type v32float16.
    @returns         Result of: a < 0.
*/
INTRINSIC(unsigned int) ltz(v32float16 a) {
  return lt(a, (v32float16)broadcast_to_v32uint16(0x8000u),
            FP32_TOT_ORDER); // a < -0.0f
}

/**
    @brief Checks for which vector lanes a > 0 is fulfilled.
    @param [in] a    Vector a, of type v32float16.
    @returns         Result of: a > 0.
*/
INTRINSIC(unsigned int) gtz(v32float16 a) {
  return gt(a, (v32float16)broadcast_to_v32uint16(0x0000),
            FP32_TOT_ORDER); // a > +0.0f;
}

/**
    @brief Checks for which vector lanes a == 0 is fulfilled.
    @param [in] a    Vector a, of type v32float16.
    @returns         Result of: a == 0.
*/
INTRINSIC(unsigned int) eqz(v32float16 a) {
  unsigned int cmp;
  __builtin_aie4_vabs16_512(abs(a), __SIGN_SIGNED, VEQZ, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a == b is fulfilled.
    @param [in] a         Vector a, of type v32float16.
    @param [in] b         Vector b, of type v32float16.
    @param [in] fp_order  Floating point ordering: FP32_PAR_ORDER (IEEE order
   where +0 = -0) or FP32_TOT_ORDER (total order where +0 > -0).
    @returns              Result of: a == b.
*/
INTRINSIC(unsigned int) eq(v32float16 a, v32float16 b, uint1_t fp_order) {
  return le(a, b, fp_order) & ge(a, b, fp_order);
}

/**
    @brief Checks for which vector lanes a == b is fulfilled, using
   FP32_PAR_ORDER (IEEE order where +0 = -0) as default value.
    @param [in] a    Vector a, of type v32float16.
    @param [in] b    Vector b, of type v32float16.
    @returns         Result of: a == b.
*/
INTRINSIC(unsigned int) eq(v32float16 a, v32float16 b) {
  return eq(a, b, FP32_PAR_ORDER);
}

/**
    @brief Checks for which vector lanes a != b is fulfilled.
    @param [in] a         Vector a, of type v32float16.
    @param [in] b         Vector b, of type v32float16.
    @param [in] fp_order  Floating point ordering: FP32_PAR_ORDER (IEEE order
   where +0 = -0) or FP32_TOT_ORDER (total order where +0 > -0).
    @returns              Result of: a != b.
*/
INTRINSIC(unsigned int) ne(v32float16 a, v32float16 b, uint1_t fp_order) {
  return lt(a, b, fp_order) | gt(a, b, fp_order);
}

/**
    @brief Checks for which vector lanes a != b is fulfilled, using
   FP32_PAR_ORDER (IEEE order where +0 = -0) as default value.
    @param [in] a    Vector a, of type v32float16.
    @param [in] b    Vector b, of type v32float16.
    @returns         Result of: a != b.
*/
INTRINSIC(unsigned int) ne(v32float16 a, v32float16 b) {
  return ne(a, b, FP32_PAR_ORDER);
}

//! @}

// ------------------------------------------------------------
//! @defgroup intr_gpvectorop_sel_v32float16 select v32float16
//!  Vector selection intrinsics for datatype v32float16
//! @ingroup intr_gpvectorop_sel
//! @{
/**
    @brief Performs lane wise selection between vectors a and b. If a bit of
   *sel* if zero the lane of vector a is selected, else the lane of vector b is
   selected.
    @param [in] a    Vector a, of type v32float16.
    @param [in] b    Vector b, of type v32float16.
    @param [in] sel  Selection condition.
    @returns         Result of the selection.
*/
INTRINSIC(v32float16) sel(v32float16 a, v32float16 b, unsigned int sel) {
  return __builtin_aie4_vadd16_mask_512(a, b, __SIGN_UNSIGNED, VSEL, sel,
                                        FP32_PAR_ORDER);
}

//! @}
// ------------------------------------------------------------

//! @defgroup intr_gpvectorop_max_v64float8 min/max v64float8
//!  Vector min/max and combined intrinsics for datatype v64float8
//! @ingroup intr_gpvectorop_max
//! @{

// ------------------------------------------------------------

/**
    @brief Computes the minimum operation among two vectors of type v64float8.
   Also performs lane-wise a >= b operation.
    @param [in]  a           Vector a, of type v64float8.
    @param [in]  b           Vector b, of type v64float8.
    @param [in]  fp_order    Floating point ordering: FP32_PAR_ORDER (IEEE order
   where +0 = -0) or FP32_TOT_ORDER (total order where +0 > -0).
    @param [out] cmp         Result of >= operation.
    @returns                 Result of minimum, of type v64float8.
*/
INTRINSIC(v64float8)
min_ge(v64float8 a, v64float8 b, uint1_t fp_order,
       unsigned long long &cmp) // static sign
{
  v64float8 result;
  result.data = __builtin_aie4_vaddfloat8_512(a.data, b.data, __SIGN_SIGNED,
                                              VMIN_GE_FP8, fp_order, cmp);
  return result;
}
/**
    @brief Computes the minimum operation among two vectors of type v64float8.
   Also performs lane-wise a >= b operation.
    @param [in]  a    Vector a, of type v64float8.
    @param [in]  b    Vector b, of type v64float8.
    @param [out] cmp  Result of >= operation.
    @returns          Result of minimum, of type v64float8.
*/
INTRINSIC(v64float8) min_ge(v64float8 a, v64float8 b, unsigned long long &cmp) {
  return min_ge(a, b, FP32_PAR_ORDER, cmp);
}

/**
    @brief Computes the minimum operation among two vectors of type v64float8.
    @param [in]  a           Vector a, of type v64float8.
    @param [in]  b           Vector b, of type v64float8.
    @param [in]  fp_order    Floating point ordering: FP32_PAR_ORDER (IEEE order
   where +0 = -0) or FP32_TOT_ORDER (total order where +0 > -0).
    @returns                 Result of minimum.
*/
INTRINSIC(v64float8)
min(v64float8 a, v64float8 b, uint1_t fp_order) // static sign
{
  unsigned long long cmp;
  return min_ge(a, b, fp_order, cmp);
}
/**
    @brief Computes the minimum operation among two vectors of type v64float8.
    @param [in]  a           Vector a, of type v64float8.
    @param [in]  b           Vector b, of type v64float8.
    @returns                 Result of minimum, of type v64float8.
*/
INTRINSIC(v64float8) min(v64float8 a, v64float8 b) {
  return min(a, b, FP32_PAR_ORDER);
}

/**
    @brief Computes the maximum operation among two vectors of type v64float8.
   Also performs lane-wise a < b operation.
    @param [in]  a           Vector a, of type v64float8.
    @param [in]  b           Vector b, of type v64float8.
    @param [in]  fp_order    Floating point ordering: FP32_PAR_ORDER (IEEE order
   where +0 = -0) or FP32_TOT_ORDER (total order where +0 > -0).
    @param [out] cmp         Result of < operation.
    @returns                 Result of maximum, of type v64float8.
*/
INTRINSIC(v64float8)
max_lt(v64float8 a, v64float8 b, uint1_t fp_order,
       unsigned long long &cmp) // static sign
{
  v64float8 result;
  result.data = __builtin_aie4_vaddfloat8_512(a.data, b.data, __SIGN_SIGNED,
                                              VMAX_LT_FP8, fp_order, cmp);
  return result;
}
/**
    @brief Computes the maximum operation among two vectors of type v64float8.
   Also performs lane-wise a < b operation.
    @param [in]  a    Vector a, of type v64float8.
    @param [in]  b    Vector b, of type v64float8.
    @param [out] cmp  Result of < operation.
    @returns          Result of maximum, of type v64float8.
*/
INTRINSIC(v64float8) max_lt(v64float8 a, v64float8 b, unsigned long long &cmp) {
  return max_lt(a, b, FP32_PAR_ORDER, cmp);
}

/**
    @brief Computes the maximum operation among two vectors of type v64float8.
    @param [in]  a           Vector a, of type v64float8.
    @param [in]  b           Vector b, of type v64float8.
    @param [in]  fp_order    Floating point ordering: FP32_PAR_ORDER (IEEE order
   where +0 = -0) or FP32_TOT_ORDER (total order where +0 > -0).
    @returns                 Result of maximum.
*/
INTRINSIC(v64float8)
max(v64float8 a, v64float8 b, uint1_t fp_order) // static sign
{
  unsigned long long cmp;
  return max_lt(a, b, fp_order, cmp);
}
/**
    @brief Computes the maximum operation among two vectors of type v64float8.
    @param [in]  a           Vector a, of type v64float8.
    @param [in]  b           Vector b, of type v64float8.
    @returns                 Result of maximum, of type v64float8.
*/
INTRINSIC(v64float8) max(v64float8 a, v64float8 b) {
  return max(a, b, FP32_PAR_ORDER);
}

//! @}

//! @defgroup intr_gpvectorop_logic_v64float8 bitwise v64float8
//!  Vector bitwise operations for datatype v64float8
//! @ingroup intr_gpvectorop_logic

// ------------------------------------------------------------
//! @{

/**
    @brief Performs a bitwise AND operation between a vector a of type v64float8
   and a vector b of type v64float8.
    @param [in] a    Vector a, of type v64float8.
    @param [in] b    Vector b, of type v64float8.
    @returns         Result of bitwise AND operation, of type v64float8.
*/
INTRINSIC(v64float8) band(v64float8 a, v64float8 b) {
  v64float8 result;
  result.data = __builtin_bit_cast(v16int32, a.data & b.data);
  return result;
}

/**
    @brief Performs a bitwise OR operation between a vector a of type v64float8
   and a vector b of type v64float8.
    @param [in] a    Vector a, of type v64float8.
    @param [in] b    Vector b, of type v64float8.
    @returns         Result of bitwise OR operation, of type v64float8.
*/
INTRINSIC(v64float8) bor(v64float8 a, v64float8 b) {
  v64float8 result;
  result.data = __builtin_bit_cast(v16int32, a.data | b.data);
  return result;
}

/**
    @brief Performs a bitwise XOR operation between a vector a of type v64float8
   and a vector b of type v64float8.
    @param [in] a    Vector a, of type v64float8.
    @param [in] b    Vector b, of type v64float8.
    @returns         Result of bitwise XOR operation, of type v64float8.
*/
INTRINSIC(v64float8) bxor(v64float8 a, v64float8 b) {
  v64float8 result;
  result.data = __builtin_bit_cast(v16int32, a.data ^ b.data);
  return result;
}

/**
    @brief Performs a bitwise negation operation of a vector a of type
   v64float8.
    @param [in] a    Vector a, of type v64float8.
    @returns         Result of operation bitwise negation.
*/
INTRINSIC(v64float8) bneg(v64float8 a) {

  v64float8 result;
  unsigned long long cmp;
  result.data = bneg_ltz((v64int8)a.data, cmp);
  return result;
}

///! @defgroup intr_gpvectorop_abs_v64float8 abs v64float8
//!  Vector absolute value intrinsics for datatype v64float8
//! @ingroup intr_gpvectorop_abs

// ------------------------------------------------------------
//! @{
/**
    @brief Returns the lane-wise absolute value of a vector a of type v64float8.
    @param [in] a    Vector a, of type v64float8.
    @returns         Result of: abs(a)
*/
INTRINSIC(v64float8) abs(v64float8 a) {
  return band(a, {broadcast_to_v64uint8(0x7f)});
}
//! @}

// ------------------------------------------------------------
//! @defgroup intr_gpvectorop_cmp_v64float8 cmp v64float8
//!  Vector comparison intrinsics for datatype v64float8
//! @ingroup intr_gpvectorop_cmp
//! @{
/**
    @brief Checks for which vector lanes a < b is fulfilled.
    @param [in] a         Vector a, of type v64float8.
    @param [in] b         Vector b, of type v64float8.
    @param [in] fp_order  Floating point ordering: FP32_PAR_ORDER (IEEE order
   where +0 = -0) or FP32_TOT_ORDER (total order where +0 > -0).
    @returns              Result of: a < b.
*/
INTRINSIC(unsigned long long)
lt(v64float8 a, v64float8 b, uint1_t fp_order) // static sign
{
  unsigned long long cmp;
  __builtin_aie4_vaddfloat8_512(a.data, b.data, __SIGN_SIGNED, VLT_FP8,
                                fp_order, cmp);
  return cmp;
}
/**
    @brief Checks for which vector lanes a < b is fulfilled, using
   FP32_PAR_ORDER (IEEE order where +0 = -0) as default value.
    @param [in] a    Vector a, of type v64float8.
    @param [in] b    Vector b, of type v64float8.
    @returns         Result of: a < b.
*/
INTRINSIC(unsigned long long) lt(v64float8 a, v64float8 b) {
  return lt(a, b, FP32_PAR_ORDER);
}

/**
    @brief Checks for which vector lanes a >= b is fulfilled.
    @param [in] a         Vector a, of type v64float8.
    @param [in] b         Vector b, of type v64float8.
    @param [in] fp_order  Floating point ordering: FP32_PAR_ORDER (IEEE order
   where +0 = -0) or FP32_TOT_ORDER (total order where +0 > -0).
    @returns              Result of: a >= b.
*/
INTRINSIC(unsigned long long)
ge(v64float8 a, v64float8 b, uint1_t fp_order) // static sign
{
  unsigned long long cmp;
  __builtin_aie4_vaddfloat8_512(a.data, b.data, __SIGN_SIGNED, VGE_FP8,
                                fp_order, cmp);
  return cmp;
}
/**
    @brief Checks for which vector lanes a >= b is fulfilled, using
   FP32_PAR_ORDER (IEEE order where +0 = -0) as default value.
    @param [in] a    Vector a, of type v64float8.
    @param [in] b    Vector b, of type v64float8.
    @returns         Result of: a >= b.
*/
INTRINSIC(unsigned long long) ge(v64float8 a, v64float8 b) {
  return ge(a, b, FP32_PAR_ORDER);
}

/**
    @brief Checks for which vector lanes a <= b is fulfilled.
    @param [in] a    Vector a, of type v64float8.
    @param [in] b    Vector b, of type v64float8.
    @param fp_order  Floating point ordering: FP32_PAR_ORDER (IEEE order where
   +0 = -0) or FP32_TOT_ORDER (total order where +0 > -0).
    @returns         Result of: a <= b.
*/
INTRINSIC(unsigned long long) le(v64float8 a, v64float8 b, uint1_t fp_order) {
  return ge(b, a, fp_order);
}
/**
    @brief Checks for which vector lanes a <= b is fulfilled, using
   FP32_PAR_ORDER (IEEE order where +0 = -0) as default value.
    @param [in] a    Vector a, of type v64float8.
    @param [in] b    Vector b, of type v64float8.
    @returns         Result of: a <= b.
*/
INTRINSIC(unsigned long long) le(v64float8 a, v64float8 b) {
  return le(a, b, FP32_PAR_ORDER);
}

/**
    @brief Checks for which vector lanes a > b is fulfilled.
    @param [in] a         Vector a, of type v64float8.
    @param [in] b         Vector b, of type v64float8.
    @param [in] fp_order  Floating point ordering: FP32_PAR_ORDER (IEEE order
   where +0 = -0) or FP32_TOT_ORDER (total order where +0 > -0).
    @returns              Result of: a > b.
*/
INTRINSIC(unsigned long long) gt(v64float8 a, v64float8 b, uint1_t fp_order) {
  return lt(b, a, fp_order);
}
/**
    @brief Checks for which vector lanes a > b is fulfilled, using
   FP32_PAR_ORDER (IEEE order where +0 = -0) as default value.
    @param [in] a    Vector a, of type v64float8.
    @param [in] b    Vector b, of type v64float8.
    @returns         Result of: a > b.
*/
INTRINSIC(unsigned long long) gt(v64float8 a, v64float8 b) {
  return gt(a, b, FP32_PAR_ORDER);
}

/**
    @brief Checks for which vector lanes a < 0 is fulfilled.
    @param [in] a    Vector a, of type v64float8.
    @returns         Result of: a < 0.
*/
INTRINSIC(unsigned long long) ltz(v64float8 a) {
  return lt(a, {broadcast_to_v64uint8(0x80u)}, FP32_TOT_ORDER); // a < -0.0f
}

/**
    @brief Checks for which vector lanes a > 0 is fulfilled.
    @param [in] a    Vector a, of type v64float8.
    @returns         Result of: a > 0.
*/
INTRINSIC(unsigned long long) gtz(v64float8 a) {
  return gt(a, {broadcast_to_v64uint8(0x00)}, FP32_TOT_ORDER); // a > +0.0f;
}

/**
    @brief Checks for which vector lanes a == 0 is fulfilled.
    @param [in] a    Vector a, of type v64float8.
    @returns         Result of: a == 0.
*/
INTRINSIC(unsigned long long) eqz(v64float8 a) {
  unsigned long long cmp;
  __builtin_aie4_vabs8_512((abs(a)).data, __SIGN_SIGNED, VEQZ, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a == b is fulfilled.
    @param [in] a         Vector a, of type v64float8.
    @param [in] b         Vector b, of type v64float8.
    @param [in] fp_order  Floating point ordering: FP32_PAR_ORDER (IEEE order
   where +0 = -0) or FP32_TOT_ORDER (total order where +0 > -0).
    @returns              Result of: a == b.
*/
INTRINSIC(unsigned long long) eq(v64float8 a, v64float8 b, uint1_t fp_order) {
  return le(a, b, fp_order) & ge(a, b, fp_order);
}

/**
    @brief Checks for which vector lanes a == b is fulfilled, using
   FP32_PAR_ORDER (IEEE order where +0 = -0) as default value.
    @param [in] a    Vector a, of type v64float8.
    @param [in] b    Vector b, of type v64float8.
    @returns         Result of: a == b.
*/
INTRINSIC(unsigned long long) eq(v64float8 a, v64float8 b) {
  return eq(a, b, FP32_PAR_ORDER);
}

/**
    @brief Checks for which vector lanes a != b is fulfilled.
    @param [in] a         Vector a, of type v64float8.
    @param [in] b         Vector b, of type v64float8.
    @param [in] fp_order  Floating point ordering: FP32_PAR_ORDER (IEEE order
   where +0 = -0) or FP32_TOT_ORDER (total order where +0 > -0).
    @returns              Result of: a != b.
*/
INTRINSIC(unsigned long long) ne(v64float8 a, v64float8 b, uint1_t fp_order) {
  return lt(a, b, fp_order) | gt(a, b, fp_order);
}

/**
    @brief Checks for which vector lanes a != b is fulfilled, using
   FP32_PAR_ORDER (IEEE order where +0 = -0) as default value.
    @param [in] a    Vector a, of type v64float8.
    @param [in] b    Vector b, of type v64float8.
    @returns         Result of: a != b.
*/
INTRINSIC(unsigned long long) ne(v64float8 a, v64float8 b) {
  return ne(a, b, FP32_PAR_ORDER);
}

//! @}

// ------------------------------------------------------------
//! @defgroup intr_gpvectorop_sel_v64float8 select v64float8
//!  Vector selection intrinsics for datatype v64float8
//! @ingroup intr_gpvectorop_sel
//! @{
/**
    @brief Performs lane wise selection between vectors a and b. If a bit of
   *sel* if zero the lane of vector a is selected, else the lane of vector b is
   selected.
    @param [in] a    Vector a, of type v64float8.
    @param [in] b    Vector b, of type v64float8.
    @param [in] sel  Selection condition.
    @returns         Result of the selection.
*/
INTRINSIC(v64float8) sel(v64float8 a, v64float8 b, unsigned long long sel) {
  v64float8 result;
  result.data = __builtin_aie4_vadd8_mask_512(a.data, b.data, __SIGN_UNSIGNED,
                                              VSEL, sel, FP32_PAR_ORDER);
  return result;
}

//! @}
// ------------------------------------------------------------

//! @defgroup intr_gpvectorop_max_v16float min/max v16float
//!  Vector min/max and combined intrinsics for datatype v16float
//! @ingroup intr_gpvectorop_max
//! @{

// ------------------------------------------------------------

/**
    @brief Computes the minimum operation among two vectors of type v16float.
   Also performs lane-wise a >= b operation.
    @param [in]  a           Vector a, of type v16float.
    @param [in]  b           Vector b, of type v16float.
    @param [in]  fp_order    Floating point ordering: FP32_PAR_ORDER (IEEE order
   where +0 = -0) or FP32_TOT_ORDER (total order where +0 > -0).
    @param [out] cmp         Result of >= operation.
    @returns                 Result of minimum, of type v16float.
*/
INTRINSIC(v16float)
min_ge(v16float a, v16float b, uint1_t fp_order,
       unsigned int &cmp) // static sign
{
  return __builtin_aie4_vaddfloat_512(a, b, __SIGN_SIGNED, VMIN_GE_FP32,
                                      fp_order, cmp);
}
/**
    @brief Computes the minimum operation among two vectors of type v16float.
   Also performs lane-wise a >= b operation.
    @param [in]  a    Vector a, of type v16float.
    @param [in]  b    Vector b, of type v16float.
    @param [out] cmp  Result of >= operation.
    @returns          Result of minimum, of type v16float.
*/
INTRINSIC(v16float) min_ge(v16float a, v16float b, unsigned int &cmp) {
  return min_ge(a, b, FP32_PAR_ORDER, cmp);
}

/**
    @brief Computes the minimum operation among two vectors of type v16float.
    @param [in]  a           Vector a, of type v16float.
    @param [in]  b           Vector b, of type v16float.
    @param [in]  fp_order    Floating point ordering: FP32_PAR_ORDER (IEEE order
   where +0 = -0) or FP32_TOT_ORDER (total order where +0 > -0).
    @returns                 Result of minimum.
*/
INTRINSIC(v16float)
min(v16float a, v16float b, uint1_t fp_order) // static sign
{
  unsigned int cmp;
  return min_ge(a, b, fp_order, cmp);
}
/**
    @brief Computes the minimum operation among two vectors of type v16float.
    @param [in]  a           Vector a, of type v16float.
    @param [in]  b           Vector b, of type v16float.
    @returns                 Result of minimum, of type v16float.
*/
INTRINSIC(v16float) min(v16float a, v16float b) {
  return min(a, b, FP32_PAR_ORDER);
}

/**
    @brief Computes the maximum operation among two vectors of type v16float.
   Also performs lane-wise a < b operation.
    @param [in]  a           Vector a, of type v16float.
    @param [in]  b           Vector b, of type v16float.
    @param [in]  fp_order    Floating point ordering: FP32_PAR_ORDER (IEEE order
   where +0 = -0) or FP32_TOT_ORDER (total order where +0 > -0).
    @param [out] cmp         Result of < operation.
    @returns                 Result of maximum, of type v16float.
*/
INTRINSIC(v16float)
max_lt(v16float a, v16float b, uint1_t fp_order,
       unsigned int &cmp) // static sign
{
  return __builtin_aie4_vaddfloat_512(a, b, __SIGN_SIGNED, VMAX_LT_FP32,
                                      fp_order, cmp);
}
/**
    @brief Computes the maximum operation among two vectors of type v16float.
   Also performs lane-wise a < b operation.
    @param [in]  a    Vector a, of type v16float.
    @param [in]  b    Vector b, of type v16float.
    @param [out] cmp  Result of < operation.
    @returns          Result of maximum, of type v16float.
*/
INTRINSIC(v16float) max_lt(v16float a, v16float b, unsigned int &cmp) {
  return max_lt(a, b, FP32_PAR_ORDER, cmp);
}

/**
    @brief Computes the maximum operation among two vectors of type v16float.
    @param [in]  a           Vector a, of type v16float.
    @param [in]  b           Vector b, of type v16float.
    @param [in]  fp_order    Floating point ordering: FP32_PAR_ORDER (IEEE order
   where +0 = -0) or FP32_TOT_ORDER (total order where +0 > -0).
    @returns                 Result of maximum.
*/
INTRINSIC(v16float)
max(v16float a, v16float b, uint1_t fp_order) // static sign
{
  unsigned int cmp;
  return max_lt(a, b, fp_order, cmp);
}
/**
    @brief Computes the maximum operation among two vectors of type v16float.
    @param [in]  a           Vector a, of type v16float.
    @param [in]  b           Vector b, of type v16float.
    @returns                 Result of maximum, of type v16float.
*/
INTRINSIC(v16float) max(v16float a, v16float b) {
  return max(a, b, FP32_PAR_ORDER);
}

//! @}

//! @defgroup intr_gpvectorop_logic_v16float bitwise v16float
//!  Vector bitwise operations for datatype v16float
//! @ingroup intr_gpvectorop_logic

// ------------------------------------------------------------
//! @{

/**
    @brief Performs a bitwise AND operation between a vector a of type v16float
   and a vector b of type v16float.
    @param [in] a    Vector a, of type v16float.
    @param [in] b    Vector b, of type v16float.
    @returns         Result of bitwise AND operation, of type v16float.
*/
INTRINSIC(v16float) band(v16float a, v16float b) {
  return __builtin_bit_cast(v16int32, __builtin_bit_cast(v16int32, a) &
                                          __builtin_bit_cast(v16int32, b));
}

/**
    @brief Performs a bitwise OR operation between a vector a of type v16float
   and a vector b of type v16float.
    @param [in] a    Vector a, of type v16float.
    @param [in] b    Vector b, of type v16float.
    @returns         Result of bitwise OR operation, of type v16float.
*/
INTRINSIC(v16float) bor(v16float a, v16float b) {
  return __builtin_bit_cast(v16int32, __builtin_bit_cast(v16int32, a) |
                                          __builtin_bit_cast(v16int32, b));
}

/**
    @brief Performs a bitwise XOR operation between a vector a of type v16float
   and a vector b of type v16float.
    @param [in] a    Vector a, of type v16float.
    @param [in] b    Vector b, of type v16float.
    @returns         Result of bitwise XOR operation, of type v16float.
*/
INTRINSIC(v16float) bxor(v16float a, v16float b) {
  return __builtin_bit_cast(v16int32, __builtin_bit_cast(v16int32, a) ^
                                          __builtin_bit_cast(v16int32, b));
}

/**
    @brief Performs a bitwise negation operation of a vector a of type v16float.
    @param [in] a    Vector a, of type v16float.
    @returns         Result of operation bitwise negation.
*/
INTRINSIC(v16float) bneg(v16float a) {
  unsigned int cmp;
  return (v16float)bneg_ltz((v32int16)a, cmp);
}

///! @defgroup intr_gpvectorop_abs_v16float abs v16float
//!  Vector absolute value intrinsics for datatype v16float
//! @ingroup intr_gpvectorop_abs

// ------------------------------------------------------------
//! @{
/**
    @brief Returns the lane-wise absolute value of a vector a of type v16float.
    @param [in] a    Vector a, of type v16float.
    @returns         Result of: abs(a)
*/
INTRINSIC(v16float) abs(v16float a) {
  return band(a, (v16float)broadcast_to_v16uint32(FP32_NAN));
}
//! @}

// ------------------------------------------------------------
//! @defgroup intr_gpvectorop_cmp_v16float cmp v16float
//!  Vector comparison intrinsics for datatype v16float
//! @ingroup intr_gpvectorop_cmp
//! @{
/**
    @brief Checks for which vector lanes a < b is fulfilled.
    @param [in] a         Vector a, of type v16float.
    @param [in] b         Vector b, of type v16float.
    @param [in] fp_order  Floating point ordering: FP32_PAR_ORDER (IEEE order
   where +0 = -0) or FP32_TOT_ORDER (total order where +0 > -0).
    @returns              Result of: a < b.
*/
INTRINSIC(unsigned int)
lt(v16float a, v16float b, uint1_t fp_order) // static sign
{
  unsigned int cmp;
  __builtin_aie4_vaddfloat_512(a, b, __SIGN_SIGNED, VLT_FP32, fp_order, cmp);
  return cmp;
}
/**
    @brief Checks for which vector lanes a < b is fulfilled, using
   FP32_PAR_ORDER (IEEE order where +0 = -0) as default value.
    @param [in] a    Vector a, of type v16float.
    @param [in] b    Vector b, of type v16float.
    @returns         Result of: a < b.
*/
INTRINSIC(unsigned int) lt(v16float a, v16float b) {
  return lt(a, b, FP32_PAR_ORDER);
}

/**
    @brief Checks for which vector lanes a >= b is fulfilled.
    @param [in] a         Vector a, of type v16float.
    @param [in] b         Vector b, of type v16float.
    @param [in] fp_order  Floating point ordering: FP32_PAR_ORDER (IEEE order
   where +0 = -0) or FP32_TOT_ORDER (total order where +0 > -0).
    @returns              Result of: a >= b.
*/
INTRINSIC(unsigned int)
ge(v16float a, v16float b, uint1_t fp_order) // static sign
{
  unsigned int cmp;
  __builtin_aie4_vaddfloat_512(a, b, __SIGN_SIGNED, VGE_FP32, fp_order, cmp);
  return cmp;
}
/**
    @brief Checks for which vector lanes a >= b is fulfilled, using
   FP32_PAR_ORDER (IEEE order where +0 = -0) as default value.
    @param [in] a    Vector a, of type v16float.
    @param [in] b    Vector b, of type v16float.
    @returns         Result of: a >= b.
*/
INTRINSIC(unsigned int) ge(v16float a, v16float b) {
  return ge(a, b, FP32_PAR_ORDER);
}

/**
    @brief Checks for which vector lanes a <= b is fulfilled.
    @param [in] a    Vector a, of type v16float.
    @param [in] b    Vector b, of type v16float.
    @param fp_order  Floating point ordering: FP32_PAR_ORDER (IEEE order where
   +0 = -0) or FP32_TOT_ORDER (total order where +0 > -0).
    @returns         Result of: a <= b.
*/
INTRINSIC(unsigned int) le(v16float a, v16float b, uint1_t fp_order) {
  return ge(b, a, fp_order);
}
/**
    @brief Checks for which vector lanes a <= b is fulfilled, using
   FP32_PAR_ORDER (IEEE order where +0 = -0) as default value.
    @param [in] a    Vector a, of type v16float.
    @param [in] b    Vector b, of type v16float.
    @returns         Result of: a <= b.
*/
INTRINSIC(unsigned int) le(v16float a, v16float b) {
  return le(a, b, FP32_PAR_ORDER);
}

/**
    @brief Checks for which vector lanes a > b is fulfilled.
    @param [in] a         Vector a, of type v16float.
    @param [in] b         Vector b, of type v16float.
    @param [in] fp_order  Floating point ordering: FP32_PAR_ORDER (IEEE order
   where +0 = -0) or FP32_TOT_ORDER (total order where +0 > -0).
    @returns              Result of: a > b.
*/
INTRINSIC(unsigned int) gt(v16float a, v16float b, uint1_t fp_order) {
  return lt(b, a, fp_order);
}
/**
    @brief Checks for which vector lanes a > b is fulfilled, using
   FP32_PAR_ORDER (IEEE order where +0 = -0) as default value.
    @param [in] a    Vector a, of type v16float.
    @param [in] b    Vector b, of type v16float.
    @returns         Result of: a > b.
*/
INTRINSIC(unsigned int) gt(v16float a, v16float b) {
  return gt(a, b, FP32_PAR_ORDER);
}

/**
    @brief Checks for which vector lanes a < 0 is fulfilled.
    @param [in] a    Vector a, of type v16float.
    @returns         Result of: a < 0.
*/
INTRINSIC(unsigned int) ltz(v16float a) {
  return lt(a, (v16float)broadcast_to_v16uint32(0x80000000u),
            FP32_TOT_ORDER); // a < -0.0f
}

/**
    @brief Checks for which vector lanes a > 0 is fulfilled.
    @param [in] a    Vector a, of type v16float.
    @returns         Result of: a > 0.
*/
INTRINSIC(unsigned int) gtz(v16float a) {
  return gt(a, (v16float)broadcast_to_v16uint32(0x00000000),
            FP32_TOT_ORDER); // a > +0.0f;
}

/**
    @brief Checks for which vector lanes a == 0 is fulfilled.
    @param [in] a    Vector a, of type v16float.
    @returns         Result of: a == 0.
*/
INTRINSIC(unsigned int) eqz(v16float a) {
  unsigned int cmp;
  __builtin_aie4_vabs32_512(abs(a), __SIGN_SIGNED, VEQZ, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a == b is fulfilled.
    @param [in] a         Vector a, of type v16float.
    @param [in] b         Vector b, of type v16float.
    @param [in] fp_order  Floating point ordering: FP32_PAR_ORDER (IEEE order
   where +0 = -0) or FP32_TOT_ORDER (total order where +0 > -0).
    @returns              Result of: a == b.
*/
INTRINSIC(unsigned int) eq(v16float a, v16float b, uint1_t fp_order) {
  return le(a, b, fp_order) & ge(a, b, fp_order);
}

/**
    @brief Checks for which vector lanes a == b is fulfilled, using
   FP32_PAR_ORDER (IEEE order where +0 = -0) as default value.
    @param [in] a    Vector a, of type v16float.
    @param [in] b    Vector b, of type v16float.
    @returns         Result of: a == b.
*/
INTRINSIC(unsigned int) eq(v16float a, v16float b) {
  return eq(a, b, FP32_PAR_ORDER);
}

/**
    @brief Checks for which vector lanes a != b is fulfilled.
    @param [in] a         Vector a, of type v16float.
    @param [in] b         Vector b, of type v16float.
    @param [in] fp_order  Floating point ordering: FP32_PAR_ORDER (IEEE order
   where +0 = -0) or FP32_TOT_ORDER (total order where +0 > -0).
    @returns              Result of: a != b.
*/
INTRINSIC(unsigned int) ne(v16float a, v16float b, uint1_t fp_order) {
  return lt(a, b, fp_order) | gt(a, b, fp_order);
}

/**
    @brief Checks for which vector lanes a != b is fulfilled, using
   FP32_PAR_ORDER (IEEE order where +0 = -0) as default value.
    @param [in] a    Vector a, of type v16float.
    @param [in] b    Vector b, of type v16float.
    @returns         Result of: a != b.
*/
INTRINSIC(unsigned int) ne(v16float a, v16float b) {
  return ne(a, b, FP32_PAR_ORDER);
}

//! @}

// ------------------------------------------------------------
//! @defgroup intr_gpvectorop_sel_v16float select v16float
//!  Vector selection intrinsics for datatype v16float
//! @ingroup intr_gpvectorop_sel
//! @{
/**
    @brief Performs lane wise selection between vectors a and b. If a bit of
   *sel* if zero the lane of vector a is selected, else the lane of vector b is
   selected.
    @param [in] a    Vector a, of type v16float.
    @param [in] b    Vector b, of type v16float.
    @param [in] sel  Selection condition.
    @returns         Result of the selection.
*/
INTRINSIC(v16float) sel(v16float a, v16float b, unsigned int sel) {
  return __builtin_aie4_vadd32_mask_512(a, b, __SIGN_UNSIGNED, VSEL, sel,
                                        FP32_PAR_ORDER);
}

//! @}

// 1024b
// ------------------------------------------------------------

//! @defgroup intr_gpvectorop_add_v128int8 add/sub v128int8
//!  Vector add/sub and related intrinsics for datatype v128int8
//! @ingroup intr_gpvectorop_add
//! @{
/**
    @brief Performs an addition operation (a+b) between a vector a of type
   v128int8 and a vector b of type v128int8.
    @param [in] a    Vector a, of type v128int8.
    @param [in] b    Vector b, of type v128int8.
    @returns         Result of addition, of type v128int8.
*/
INTRINSIC(v128int8) add(v128int8 a, v128int8 b) { return (a + b); }
/**
    @brief Performs a subtraction operation (a-b) between a vector a of type
   v128int8 and a vector b of type v128int8.
    @param [in] a    Vector a, of type v128int8.
    @param [in] b    Vector b, of type v128int8.
    @returns         Result of subtraction, of type v128int8.
*/
INTRINSIC(v128int8) sub(v128int8 a, v128int8 b) { return (a - b); }

/**
    @brief Performs vector addition or subtraction. Selection of operation is
   given by *as*. If a bit of *as* is zero an addition is performed on the
   corresponding lane, else a subtraction is performed.
    @param [in] a    Vector a, of type v128int8.
    @param [in] b    Vector b, of type v128int8.
    @param [in] as   Selects if addition or subtraction of lane is performed.
    @returns         Result of operation addition or subtraction operation, of
   type v128int8.
*/
INTRINSIC(v128int8) addsub(v128int8 a, v128int8 b, mask512 as) {
  return __builtin_aie4_vadd8_mask_1024(a, b, __SIGN_UNSIGNED, VADDSUB, as,
                                        FP32_PAR_ORDER);
}

/**
    @brief Negates vector a and returns the result. Also checks for which vector
   lanes a >= b is fulfilled.
    @param [in]  a    Vector a, of type v128int8.
    @param [out] cmp  Result of: a > 0.
    @returns          Result of negation.
*/
INTRINSIC(v128int8) neg_gtz(v128int8 a, mask512 &cmp) {
  return __builtin_aie4_vabs8_1024(a, __SIGN_SIGNED, VNEG_GTZ, cmp);
}
/**
    @brief Negates vector a and returns the result.
    @param [in] a    Vector a, of type v128int8.
    @returns         Result of negation.
*/
INTRINSIC(v128int8) neg(v128int8 a) {
  mask512 cmp;
  return __builtin_aie4_vabs8_1024(a, __SIGN_SIGNED, VNEG_GTZ, cmp);
}
//! @}

//! @defgroup intr_gpvectorop_max_v128int8 min/max v128int8
//!  Vector min/max and combined intrinsics for datatype v128int8
//! @ingroup intr_gpvectorop_max
//! @{

// ------------------------------------------------------------

/**
    @brief Computes the subtraction operation among two vectors of type
   v128int8. Also performs lane-wise a < b operation.
    @param [in]  a    Vector a, of type v128int8.
    @param [in]  b    Vector b, of type v128int8.
    @param [out] cmp  Result of < operation.
    @returns          Result of subtraction, of type v128int8.
*/
INTRINSIC(v128int8)
sub_lt(v128int8 a, v128int8 b, mask512 &cmp) // static sign
{
  return __builtin_aie4_vadd8_1024(a, b, __SIGN_SIGNED, VSUB_LT, FP32_PAR_ORDER,
                                   cmp);
}
/**
    @brief Computes the subtraction operation among two vectors of type
   v128int8. Also performs lane-wise a < b operation.
    @param [in]  a    Vector a, of type v128int8.
    @param [in]  b    Vector b, of type v128int8.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @param [out] cmp  Result of < operation.
    @returns          Result of subtraction, of type v128int8.
*/
INTRINSIC(v128int8)
sub_lt(v128int8 a, v128int8 b, bool sgn, mask512 &cmp) // dynamic sign
{
  return __builtin_aie4_vadd8_1024(a, b, (uint1_t)sgn, VSUB_LT, FP32_PAR_ORDER,
                                   cmp);
}

/**
    @brief Computes the subtraction operation among two vectors of type
   v128int8. Also performs lane-wise a >= b operation.
    @param [in]  a    Vector a, of type v128int8.
    @param [in]  b    Vector b, of type v128int8.
    @param [out] cmp  Result of >= operation.
    @returns          Result of subtraction, of type v128int8.
*/
INTRINSIC(v128int8)
sub_ge(v128int8 a, v128int8 b, mask512 &cmp) // static sign
{
  return __builtin_aie4_vadd8_1024(a, b, __SIGN_SIGNED, VSUB_GE, FP32_PAR_ORDER,
                                   cmp);
}
/**
    @brief Computes the subtraction operation among two vectors of type
   v128int8. Also performs lane-wise a >= b operation.
    @param [in]  a    Vector a, of type v128int8.
    @param [in]  b    Vector b, of type v128int8.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @param [out] cmp  Result of >= operation.
    @returns          Result of subtraction, of type v128int8.
*/
INTRINSIC(v128int8)
sub_ge(v128int8 a, v128int8 b, bool sgn, mask512 &cmp) // dynamic sign
{
  return __builtin_aie4_vadd8_1024(a, b, (uint1_t)sgn, VSUB_GE, FP32_PAR_ORDER,
                                   cmp);
}

/**
    @brief Computes the maxdiff operation among two vectors of type v128int8.
   Also performs lane-wise a < b operation.
    @param [in]  a    Vector a, of type v128int8.
    @param [in]  b    Vector b, of type v128int8.
    @param [out] cmp  Result of < operation.
    @returns          Result of maxdiff, of type v128int8.
*/
INTRINSIC(v128int8)
maxdiff_lt(v128int8 a, v128int8 b, mask512 &cmp) // static sign
{
  return __builtin_aie4_vadd8_1024(a, b, __SIGN_SIGNED, VMAXDIFF_LT,
                                   FP32_PAR_ORDER, cmp);
}
/**
    @brief Computes the maxdiff operation among two vectors of type v128int8.
   Also performs lane-wise a < b operation.
    @param [in]  a    Vector a, of type v128int8.
    @param [in]  b    Vector b, of type v128int8.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @param [out] cmp  Result of < operation.
    @returns          Result of maxdiff, of type v128int8.
*/
INTRINSIC(v128int8)
maxdiff_lt(v128int8 a, v128int8 b, bool sgn, mask512 &cmp) // dynamic sign
{
  return __builtin_aie4_vadd8_1024(a, b, (uint1_t)sgn, VMAXDIFF_LT,
                                   FP32_PAR_ORDER, cmp);
}

/**
    @brief Computes the maxdiff operation among two vectors of type v128int8.
    @param [in]  a           Vector a, of type v128int8.
    @param [in]  b           Vector b, of type v128int8.
    @returns                 Result of maxdiff, of type v128int8.
*/
INTRINSIC(v128int8)
maxdiff(v128int8 a, v128int8 b) // static sign
{
  mask512 cmp;
  return maxdiff_lt(a, b, cmp);
}
/**
    @brief Computes the maxdiff operation among two vectors of type v128int8.
    @param [in]  a    Vector a, of type v128int8.
    @param [in]  b    Vector b, of type v128int8.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @returns          Result of maxdiff, of type v128int8.
*/
INTRINSIC(v128int8)
maxdiff(v128int8 a, v128int8 b, bool sgn) // dynamic sign
{
  mask512 cmp;
  return maxdiff_lt(a, b, sgn, cmp);
}

/**
    @brief Computes the minimum operation among two vectors of type v128int8.
   Also performs lane-wise a >= b operation.
    @param [in]  a    Vector a, of type v128int8.
    @param [in]  b    Vector b, of type v128int8.
    @param [out] cmp  Result of >= operation.
    @returns          Result of minimum, of type v128int8.
*/
INTRINSIC(v128int8)
min_ge(v128int8 a, v128int8 b, mask512 &cmp) // static sign
{
  return __builtin_aie4_vadd8_1024(a, b, __SIGN_SIGNED, VMIN_GE, FP32_PAR_ORDER,
                                   cmp);
}
/**
    @brief Computes the minimum operation among two vectors of type v128int8.
   Also performs lane-wise a >= b operation.
    @param [in]  a    Vector a, of type v128int8.
    @param [in]  b    Vector b, of type v128int8.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @param [out] cmp  Result of >= operation.
    @returns          Result of minimum, of type v128int8.
*/
INTRINSIC(v128int8)
min_ge(v128int8 a, v128int8 b, bool sgn, mask512 &cmp) // dynamic sign
{
  return __builtin_aie4_vadd8_1024(a, b, (uint1_t)sgn, VMIN_GE, FP32_PAR_ORDER,
                                   cmp);
}

/**
    @brief Computes the minimum operation among two vectors of type v128int8.
    @param [in]  a           Vector a, of type v128int8.
    @param [in]  b           Vector b, of type v128int8.
    @returns                 Result of minimum, of type v128int8.
*/
INTRINSIC(v128int8)
min(v128int8 a, v128int8 b) // static sign
{
  mask512 cmp;
  return min_ge(a, b, cmp);
}
/**
    @brief Computes the minimum operation among two vectors of type v128int8.
    @param [in]  a    Vector a, of type v128int8.
    @param [in]  b    Vector b, of type v128int8.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @returns          Result of minimum, of type v128int8.
*/
INTRINSIC(v128int8)
min(v128int8 a, v128int8 b, bool sgn) // dynamic sign
{
  mask512 cmp;
  return min_ge(a, b, sgn, cmp);
}

/**
    @brief Computes the maximum operation among two vectors of type v128int8.
   Also performs lane-wise a < b operation.
    @param [in]  a    Vector a, of type v128int8.
    @param [in]  b    Vector b, of type v128int8.
    @param [out] cmp  Result of < operation.
    @returns          Result of maximum, of type v128int8.
*/
INTRINSIC(v128int8)
max_lt(v128int8 a, v128int8 b, mask512 &cmp) // static sign
{
  return __builtin_aie4_vadd8_1024(a, b, __SIGN_SIGNED, VMAX_LT, FP32_PAR_ORDER,
                                   cmp);
}
/**
    @brief Computes the maximum operation among two vectors of type v128int8.
   Also performs lane-wise a < b operation.
    @param [in]  a    Vector a, of type v128int8.
    @param [in]  b    Vector b, of type v128int8.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @param [out] cmp  Result of < operation.
    @returns          Result of maximum, of type v128int8.
*/
INTRINSIC(v128int8)
max_lt(v128int8 a, v128int8 b, bool sgn, mask512 &cmp) // dynamic sign
{
  return __builtin_aie4_vadd8_1024(a, b, (uint1_t)sgn, VMAX_LT, FP32_PAR_ORDER,
                                   cmp);
}

/**
    @brief Computes the maximum operation among two vectors of type v128int8.
    @param [in]  a           Vector a, of type v128int8.
    @param [in]  b           Vector b, of type v128int8.
    @returns                 Result of maximum, of type v128int8.
*/
INTRINSIC(v128int8)
max(v128int8 a, v128int8 b) // static sign
{
  mask512 cmp;
  return max_lt(a, b, cmp);
}
/**
    @brief Computes the maximum operation among two vectors of type v128int8.
    @param [in]  a    Vector a, of type v128int8.
    @param [in]  b    Vector b, of type v128int8.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @returns          Result of maximum, of type v128int8.
*/
INTRINSIC(v128int8)
max(v128int8 a, v128int8 b, bool sgn) // dynamic sign
{
  mask512 cmp;
  return max_lt(a, b, sgn, cmp);
}

//! @}

//! @defgroup intr_gpvectorop_logic_v128int8 bitwise v128int8
//!  Vector bitwise operations for datatype v128int8
//! @ingroup intr_gpvectorop_logic

// ------------------------------------------------------------
//! @{

/**
    @brief Performs a bitwise AND operation between a vector a of type v128int8
   and a vector b of type v128int8.
    @param [in] a    Vector a, of type v128int8.
    @param [in] b    Vector b, of type v128int8.
    @returns         Result of bitwise AND operation, of type v128int8.
*/
INTRINSIC(v128int8) band(v128int8 a, v128int8 b) { return a & b; }

/**
    @brief Performs a bitwise OR operation between a vector a of type v128int8
   and a vector b of type v128int8.
    @param [in] a    Vector a, of type v128int8.
    @param [in] b    Vector b, of type v128int8.
    @returns         Result of bitwise OR operation, of type v128int8.
*/
INTRINSIC(v128int8) bor(v128int8 a, v128int8 b) { return a | b; }

/**
    @brief Performs a bitwise XOR operation between a vector a of type v128int8
   and a vector b of type v128int8.
    @param [in] a    Vector a, of type v128int8.
    @param [in] b    Vector b, of type v128int8.
    @returns         Result of bitwise XOR operation, of type v128int8.
*/
INTRINSIC(v128int8) bxor(v128int8 a, v128int8 b) { return a ^ b; }

/**
    @brief Performs bitwise negation of a vector a of type v128int8. Also checks
   for which vector lanes (a < 0) is fulfilled.
    @param [in]  a    Vector a, of type v128int8.
    @param [out] cmp  Result of: a < 0.
    @returns          Result of bitwise negation
*/
INTRINSIC(v128int8)
bneg_ltz(v128int8 a, mask512 &cmp) // static sign
{
  v128int8 r = __builtin_aie4_vabs8_1024(a, __SIGN_SIGNED, VBNEG_LTZ, cmp);
  return r;
}

/**
    @brief Performs bitwise negation. Also checks for which vector lanes (a < 0)
   is fulfilled.
    @param [in]  a    Vector a, of type v128int8.
    @param [in]  sgn  Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @param [out] cmp  Result of: a < 0.
    @returns          Result of bitwise negation.
*/
INTRINSIC(v128int8)
bneg_ltz(v128int8 a, bool sgn, mask512 &cmp) // dynamic sign
{
  v128int8 r = __builtin_aie4_vabs8_1024(a, __SIGN_SIGNED, VBNEG_LTZ, cmp);
  mask512 zero_mask{};
  cmp = sgn ? cmp : zero_mask;
  return r;
}

/**
    @brief Performs bitwise negation of a vector a of type v128int8.
    @param a    Vector a, of type v128int8.
    @returns    Result of operation bitwise negation.
*/
INTRINSIC(v128int8) bneg(v128int8 a) {
  mask512 cmp;
  v128int8 r = bneg_ltz(a, cmp);
  return r;
}

///! @defgroup intr_gpvectorop_abs_v128int8 abs v128int8
//!  Vector absolute value intrinsics for datatype v128int8
//! @ingroup intr_gpvectorop_abs

// ------------------------------------------------------------
//! @{
/**
    @brief Returns the lane-wise absolute value of a vector a of type v128int8.
   Also checks for which vector lanes (a > 0) is fulfilled.
    @param [in]  a    Vector a, of type v128int8.
    @param [out] cmp  Result of: a > 0
    @returns          Result of: abs(a)
*/
INTRINSIC(v128int8)
abs_gtz(v128int8 a, mask512 &cmp) // static sign
{
  return __builtin_aie4_vabs8_1024(a, __SIGN_SIGNED, VABS_GTZ, cmp);
}

/**
    @brief Returns the lane-wise absolute value of a vector a of type v128int8.
   Also checks for which vector lanes (a > 0) is fulfilled.
    @param [in]  a    Vector a, of type v128int8.
    @param [in]  sgn  Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @param [out] cmp  Result of: a > 0
    @returns          Result of: abs(a)
*/
INTRINSIC(v128int8)
abs_gtz(v128int8 a, bool sgn, mask512 &cmp) // dynamic sign
{
  return __builtin_aie4_vabs8_1024(a, (uint1_t)sgn, VABS_GTZ, cmp);
}

/**
    @brief Returns the lane-wise absolute value of a vector a of type v128int8.
    @param [in] a    Vector a, of type v128int8.
    @returns         Result of: abs(a)
*/
INTRINSIC(v128int8)
abs(v128int8 a) // static sign
{
  mask512 cmp;
  return abs_gtz(a, cmp);
}

/**
    @brief Returns the lane-wise absolute value of a vector a of type v128int8.
    @param [in] a    Vector a, of type v128int8.
    @param [in] sgn  Sign flag indicating whether vector a is signed (1) or
   unsigned (0).
    @returns         Result of: abs(a)
*/
INTRINSIC(v128int8)
abs(v128int8 a, bool sgn) // dynamic sign
{
  mask512 cmp;
  return abs_gtz(a, sgn, cmp);
}

//! @}

// ------------------------------------------------------------
//! @defgroup intr_gpvectorop_cmp_v128int8 cmp v128int8
//!  Vector comparison intrinsics for datatype v128int8
//! @ingroup intr_gpvectorop_cmp
//! @{
/**
    @brief Checks for which vector lanes a < b is fulfilled.
    @param [in] a    Vector a, of type v128int8.
    @param [in] b    Vector b, of type v128int8.
    @returns         Result of: a < b.
*/
INTRINSIC(mask512)
lt(v128int8 a, v128int8 b) // static sign
{
  mask512 cmp;
  __builtin_aie4_vadd8_1024(a, b, __SIGN_SIGNED, VLT, FP32_PAR_ORDER, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a >= b is fulfilled.
    @param [in] a    Vector a, of type v128int8.
    @param [in] b    Vector b, of type v128int8.
    @returns         Result of: a >= b.
*/
INTRINSIC(mask512)
ge(v128int8 a, v128int8 b) // static sign
{
  mask512 cmp;
  __builtin_aie4_vadd8_1024(a, b, __SIGN_SIGNED, VGE, FP32_PAR_ORDER, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a <= b is fulfilled.
    @param [in] a    Vector a, of type v128int8.
    @param [in] b    Vector b, of type v128int8.
    @returns         Result of: a <= b.
*/
INTRINSIC(mask512) le(v128int8 a, v128int8 b) { return ge(b, a); }

/**
    @brief Checks for which vector lanes a > b is fulfilled.
    @param [in] a    Vector a, of type v128int8.
    @param [in] b    Vector b, of type v128int8.
    @returns         Result of: a > b.
*/
INTRINSIC(mask512) gt(v128int8 a, v128int8 b) { return lt(b, a); }

/**
    @brief Checks for which vector lanes a < b is fulfilled.
    @param [in] a    Vector a, of type v128int8.
    @param [in] b    Vector b, of type v128int8.
    @param [in] sgn  Sign flag indicating whether vectors a and b are signed (1)
   or unsigned (0).
    @returns         Result of: a < b.
*/
INTRINSIC(mask512)
lt(v128int8 a, v128int8 b, bool sgn) // dynamic sign
{
  mask512 cmp;
  __builtin_aie4_vadd8_1024(a, b, (uint1_t)sgn, VLT, FP32_PAR_ORDER, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a >= b is fulfilled.
    @param [in] a    Vector a, of type v128int8.
    @param [in] b    Vector b, of type v128int8.
    @param [in] sgn  Sign flag indicating whether vectors a and b are signed (1)
   or unsigned (0).
    @returns         Result of: a >= b.
*/
INTRINSIC(mask512)
ge(v128int8 a, v128int8 b, bool sgn) // dynamic sign
{
  mask512 cmp;
  __builtin_aie4_vadd8_1024(a, b, (uint1_t)sgn, VGE, FP32_PAR_ORDER, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a <= b is fulfilled.
    @param [in] a    Vector a, of type v128int8.
    @param [in] b    Vector b, of type v128int8.
    @param [in] sgn  Sign flag indicating whether vectors a and b are signed (1)
   or unsigned (0).
    @returns         Result of: a <= b.
*/
INTRINSIC(mask512) le(v128int8 a, v128int8 b, bool sgn) {
  return ge(b, a, sgn);
}
/**
    @brief Checks for which vector lanes a > b is fulfilled.
    @param [in] a    Vector a, of type v128int8.
    @param [in] b    Vector b, of type v128int8.
    @param [in] sgn  Sign flag indicating whether vectors a and b are signed (1)
   or unsigned (0).
    @returns         Result of: a > b.
*/
INTRINSIC(mask512) gt(v128int8 a, v128int8 b, bool sgn) {
  return lt(b, a, sgn);
}

/**
    @brief Checks for which vector lanes a < 0 is fulfilled.
    @param [in] a    Vector a, of type v128int8.
    @returns         Result of: a < 0.
*/
INTRINSIC(mask512)
ltz(v128int8 a) // static sign
{
  mask512 cmp;
  bneg_ltz(a, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a < 0 is fulfilled.
    @param [in] a    Vector a, of type v128int8.
    @param [in] sgn  Sign flag indicating whether vectors a and b are signed (1)
   or unsigned (0).
    @returns         Result of: a < 0.
*/
INTRINSIC(mask512)
ltz(v128int8 a, bool sgn) // dynamic sign
{
  mask512 cmp;
  bneg_ltz(a, sgn, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a > 0 is fulfilled.
    @param [in] a    Vector a, of type v128int8.
    @returns         Result of: a > 0.
*/
INTRINSIC(mask512)
gtz(v128int8 a) // static sign
{
  mask512 cmp;
  abs_gtz(a, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a > 0 is fulfilled.
    @param [in] a    Vector a, of type v128int8.
    @param [in] sgn  Sign flag indicating whether vectors a and b are signed (1)
   or unsigned (0).
    @returns         Result of: a > 0.
*/
INTRINSIC(mask512)
gtz(v128int8 a, bool sgn) // dynamic sign
{
  mask512 cmp;
  abs_gtz(a, sgn, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a == 0 is fulfilled.
    @param [in] a    Vector a, of type v128int8.
    @returns         Result of: a == 0.
*/
INTRINSIC(mask512) eqz(v128int8 a) {
  mask512 cmp;
  __builtin_aie4_vabs8_1024(a, __SIGN_SIGNED, VEQZ, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a == b is fulfilled.
    @param [in] a    Vector a, of type v128int8.
    @param [in] b    Vector b, of type v128int8.
    @returns         Result of: a == b.
*/
INTRINSIC(mask512) eq(v128int8 a, v128int8 b) { return eqz(sub(a, b)); }

/**
    @brief Checks for which vector lanes a != b is fulfilled.
    @param [in] a    Vector a, of type v128int8.
    @param [in] b    Vector b, of type v128int8.
    @returns         Result of: a != b.
*/
INTRINSIC(mask512) ne(v128int8 a, v128int8 b) {
  return eq(a, b) ^ broadcast_to_mask512(-1);
}
//! @}

// ------------------------------------------------------------
//! @defgroup intr_gpvectorop_sel_v128int8 select v128int8
//!  Vector selection intrinsics for datatype v128int8
//! @ingroup intr_gpvectorop_sel
//! @{
/**
    @brief Performs lane wise selection between vectors a and b. If a bit of
   *sel* if zero the lane of vector a is selected, else the lane of vector b is
   selected.
    @param [in] a    Vector a, of type v128int8.
    @param [in] b    Vector b, of type v128int8.
    @param [in] sel  Selection condition.
    @returns         Result of the selection.
*/
INTRINSIC(v128int8) sel(v128int8 a, v128int8 b, mask512 sel) {
  return __builtin_aie4_vadd8_mask_1024(a, b, __SIGN_UNSIGNED, VSEL, sel,
                                        FP32_PAR_ORDER);
}

//! @}
// ------------------------------------------------------------

//! @defgroup intr_gpvectorop_add_v128uint8 add/sub v128uint8
//!  Vector add/sub and related intrinsics for datatype v128uint8
//! @ingroup intr_gpvectorop_add
//! @{
/**
    @brief Performs an addition operation (a+b) between a vector a of type
   v128uint8 and a vector b of type v128uint8.
    @param [in] a    Vector a, of type v128uint8.
    @param [in] b    Vector b, of type v128uint8.
    @returns         Result of addition, of type v128uint8.
*/
INTRINSIC(v128uint8) add(v128uint8 a, v128uint8 b) { return (a + b); }
/**
    @brief Performs a subtraction operation (a-b) between a vector a of type
   v128uint8 and a vector b of type v128uint8.
    @param [in] a    Vector a, of type v128uint8.
    @param [in] b    Vector b, of type v128uint8.
    @returns         Result of subtraction, of type v128uint8.
*/
INTRINSIC(v128uint8) sub(v128uint8 a, v128uint8 b) { return (a - b); }

/**
    @brief Performs vector addition or subtraction. Selection of operation is
   given by *as*. If a bit of *as* is zero an addition is performed on the
   corresponding lane, else a subtraction is performed.
    @param [in] a    Vector a, of type v128uint8.
    @param [in] b    Vector b, of type v128uint8.
    @param [in] as   Selects if addition or subtraction of lane is performed.
    @returns         Result of operation addition or subtraction operation, of
   type v128uint8.
*/
INTRINSIC(v128uint8) addsub(v128uint8 a, v128uint8 b, mask512 as) {
  return __builtin_aie4_vadd8_mask_1024(a, b, __SIGN_UNSIGNED, VADDSUB, as,
                                        FP32_PAR_ORDER);
}

/**
    @brief Negates vector a and returns the result. Also checks for which vector
   lanes a >= b is fulfilled.
    @param [in]  a    Vector a, of type v128uint8.
    @param [out] cmp  Result of: a > 0.
    @returns          Result of negation.
*/
INTRINSIC(v128uint8) neg_gtz(v128uint8 a, mask512 &cmp) {
  return __builtin_aie4_vabs8_1024(a, __SIGN_SIGNED, VNEG_GTZ, cmp);
}
/**
    @brief Negates vector a and returns the result.
    @param [in] a    Vector a, of type v128uint8.
    @returns         Result of negation.
*/
INTRINSIC(v128uint8) neg(v128uint8 a) {
  mask512 cmp;
  return __builtin_aie4_vabs8_1024(a, __SIGN_SIGNED, VNEG_GTZ, cmp);
}
//! @}

//! @defgroup intr_gpvectorop_max_v128uint8 min/max v128uint8
//!  Vector min/max and combined intrinsics for datatype v128uint8
//! @ingroup intr_gpvectorop_max
//! @{

// ------------------------------------------------------------

/**
    @brief Computes the subtraction operation among two vectors of type
   v128uint8. Also performs lane-wise a < b operation.
    @param [in]  a    Vector a, of type v128uint8.
    @param [in]  b    Vector b, of type v128uint8.
    @param [out] cmp  Result of < operation.
    @returns          Result of subtraction, of type v128uint8.
*/
INTRINSIC(v128uint8)
sub_lt(v128uint8 a, v128uint8 b, mask512 &cmp) // static sign
{
  return __builtin_aie4_vadd8_1024(a, b, __SIGN_UNSIGNED, VSUB_LT,
                                   FP32_PAR_ORDER, cmp);
}
/**
    @brief Computes the subtraction operation among two vectors of type
   v128uint8. Also performs lane-wise a < b operation.
    @param [in]  a    Vector a, of type v128uint8.
    @param [in]  b    Vector b, of type v128uint8.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @param [out] cmp  Result of < operation.
    @returns          Result of subtraction, of type v128uint8.
*/
INTRINSIC(v128uint8)
sub_lt(v128uint8 a, v128uint8 b, bool sgn, mask512 &cmp) // dynamic sign
{
  return __builtin_aie4_vadd8_1024(a, b, (uint1_t)sgn, VSUB_LT, FP32_PAR_ORDER,
                                   cmp);
}

/**
    @brief Computes the subtraction operation among two vectors of type
   v128uint8. Also performs lane-wise a >= b operation.
    @param [in]  a    Vector a, of type v128uint8.
    @param [in]  b    Vector b, of type v128uint8.
    @param [out] cmp  Result of >= operation.
    @returns          Result of subtraction, of type v128uint8.
*/
INTRINSIC(v128uint8)
sub_ge(v128uint8 a, v128uint8 b, mask512 &cmp) // static sign
{
  return __builtin_aie4_vadd8_1024(a, b, __SIGN_UNSIGNED, VSUB_GE,
                                   FP32_PAR_ORDER, cmp);
}
/**
    @brief Computes the subtraction operation among two vectors of type
   v128uint8. Also performs lane-wise a >= b operation.
    @param [in]  a    Vector a, of type v128uint8.
    @param [in]  b    Vector b, of type v128uint8.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @param [out] cmp  Result of >= operation.
    @returns          Result of subtraction, of type v128uint8.
*/
INTRINSIC(v128uint8)
sub_ge(v128uint8 a, v128uint8 b, bool sgn, mask512 &cmp) // dynamic sign
{
  return __builtin_aie4_vadd8_1024(a, b, (uint1_t)sgn, VSUB_GE, FP32_PAR_ORDER,
                                   cmp);
}

/**
    @brief Computes the maxdiff operation among two vectors of type v128uint8.
   Also performs lane-wise a < b operation.
    @param [in]  a    Vector a, of type v128uint8.
    @param [in]  b    Vector b, of type v128uint8.
    @param [out] cmp  Result of < operation.
    @returns          Result of maxdiff, of type v128uint8.
*/
INTRINSIC(v128uint8)
maxdiff_lt(v128uint8 a, v128uint8 b, mask512 &cmp) // static sign
{
  return __builtin_aie4_vadd8_1024(a, b, __SIGN_UNSIGNED, VMAXDIFF_LT,
                                   FP32_PAR_ORDER, cmp);
}
/**
    @brief Computes the maxdiff operation among two vectors of type v128uint8.
   Also performs lane-wise a < b operation.
    @param [in]  a    Vector a, of type v128uint8.
    @param [in]  b    Vector b, of type v128uint8.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @param [out] cmp  Result of < operation.
    @returns          Result of maxdiff, of type v128uint8.
*/
INTRINSIC(v128uint8)
maxdiff_lt(v128uint8 a, v128uint8 b, bool sgn, mask512 &cmp) // dynamic sign
{
  return __builtin_aie4_vadd8_1024(a, b, (uint1_t)sgn, VMAXDIFF_LT,
                                   FP32_PAR_ORDER, cmp);
}

/**
    @brief Computes the maxdiff operation among two vectors of type v128uint8.
    @param [in]  a           Vector a, of type v128uint8.
    @param [in]  b           Vector b, of type v128uint8.
    @returns                 Result of maxdiff, of type v128uint8.
*/
INTRINSIC(v128uint8)
maxdiff(v128uint8 a, v128uint8 b) // static sign
{
  mask512 cmp;
  return maxdiff_lt(a, b, cmp);
}
/**
    @brief Computes the maxdiff operation among two vectors of type v128uint8.
    @param [in]  a    Vector a, of type v128uint8.
    @param [in]  b    Vector b, of type v128uint8.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @returns          Result of maxdiff, of type v128uint8.
*/
INTRINSIC(v128uint8)
maxdiff(v128uint8 a, v128uint8 b, bool sgn) // dynamic sign
{
  mask512 cmp;
  return maxdiff_lt(a, b, sgn, cmp);
}

/**
    @brief Computes the minimum operation among two vectors of type v128uint8.
   Also performs lane-wise a >= b operation.
    @param [in]  a    Vector a, of type v128uint8.
    @param [in]  b    Vector b, of type v128uint8.
    @param [out] cmp  Result of >= operation.
    @returns          Result of minimum, of type v128uint8.
*/
INTRINSIC(v128uint8)
min_ge(v128uint8 a, v128uint8 b, mask512 &cmp) // static sign
{
  return __builtin_aie4_vadd8_1024(a, b, __SIGN_UNSIGNED, VMIN_GE,
                                   FP32_PAR_ORDER, cmp);
}
/**
    @brief Computes the minimum operation among two vectors of type v128uint8.
   Also performs lane-wise a >= b operation.
    @param [in]  a    Vector a, of type v128uint8.
    @param [in]  b    Vector b, of type v128uint8.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @param [out] cmp  Result of >= operation.
    @returns          Result of minimum, of type v128uint8.
*/
INTRINSIC(v128uint8)
min_ge(v128uint8 a, v128uint8 b, bool sgn, mask512 &cmp) // dynamic sign
{
  return __builtin_aie4_vadd8_1024(a, b, (uint1_t)sgn, VMIN_GE, FP32_PAR_ORDER,
                                   cmp);
}

/**
    @brief Computes the minimum operation among two vectors of type v128uint8.
    @param [in]  a           Vector a, of type v128uint8.
    @param [in]  b           Vector b, of type v128uint8.
    @returns                 Result of minimum, of type v128uint8.
*/
INTRINSIC(v128uint8)
min(v128uint8 a, v128uint8 b) // static sign
{
  mask512 cmp;
  return min_ge(a, b, cmp);
}
/**
    @brief Computes the minimum operation among two vectors of type v128uint8.
    @param [in]  a    Vector a, of type v128uint8.
    @param [in]  b    Vector b, of type v128uint8.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @returns          Result of minimum, of type v128uint8.
*/
INTRINSIC(v128uint8)
min(v128uint8 a, v128uint8 b, bool sgn) // dynamic sign
{
  mask512 cmp;
  return min_ge(a, b, sgn, cmp);
}

/**
    @brief Computes the maximum operation among two vectors of type v128uint8.
   Also performs lane-wise a < b operation.
    @param [in]  a    Vector a, of type v128uint8.
    @param [in]  b    Vector b, of type v128uint8.
    @param [out] cmp  Result of < operation.
    @returns          Result of maximum, of type v128uint8.
*/
INTRINSIC(v128uint8)
max_lt(v128uint8 a, v128uint8 b, mask512 &cmp) // static sign
{
  return __builtin_aie4_vadd8_1024(a, b, __SIGN_UNSIGNED, VMAX_LT,
                                   FP32_PAR_ORDER, cmp);
}
/**
    @brief Computes the maximum operation among two vectors of type v128uint8.
   Also performs lane-wise a < b operation.
    @param [in]  a    Vector a, of type v128uint8.
    @param [in]  b    Vector b, of type v128uint8.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @param [out] cmp  Result of < operation.
    @returns          Result of maximum, of type v128uint8.
*/
INTRINSIC(v128uint8)
max_lt(v128uint8 a, v128uint8 b, bool sgn, mask512 &cmp) // dynamic sign
{
  return __builtin_aie4_vadd8_1024(a, b, (uint1_t)sgn, VMAX_LT, FP32_PAR_ORDER,
                                   cmp);
}

/**
    @brief Computes the maximum operation among two vectors of type v128uint8.
    @param [in]  a           Vector a, of type v128uint8.
    @param [in]  b           Vector b, of type v128uint8.
    @returns                 Result of maximum, of type v128uint8.
*/
INTRINSIC(v128uint8)
max(v128uint8 a, v128uint8 b) // static sign
{
  mask512 cmp;
  return max_lt(a, b, cmp);
}
/**
    @brief Computes the maximum operation among two vectors of type v128uint8.
    @param [in]  a    Vector a, of type v128uint8.
    @param [in]  b    Vector b, of type v128uint8.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @returns          Result of maximum, of type v128uint8.
*/
INTRINSIC(v128uint8)
max(v128uint8 a, v128uint8 b, bool sgn) // dynamic sign
{
  mask512 cmp;
  return max_lt(a, b, sgn, cmp);
}

//! @}

//! @defgroup intr_gpvectorop_logic_v128uint8 bitwise v128uint8
//!  Vector bitwise operations for datatype v128uint8
//! @ingroup intr_gpvectorop_logic

// ------------------------------------------------------------
//! @{

/**
    @brief Performs a bitwise AND operation between a vector a of type v128uint8
   and a vector b of type v128uint8.
    @param [in] a    Vector a, of type v128uint8.
    @param [in] b    Vector b, of type v128uint8.
    @returns         Result of bitwise AND operation, of type v128uint8.
*/
INTRINSIC(v128uint8) band(v128uint8 a, v128uint8 b) { return a & b; }

/**
    @brief Performs a bitwise OR operation between a vector a of type v128uint8
   and a vector b of type v128uint8.
    @param [in] a    Vector a, of type v128uint8.
    @param [in] b    Vector b, of type v128uint8.
    @returns         Result of bitwise OR operation, of type v128uint8.
*/
INTRINSIC(v128uint8) bor(v128uint8 a, v128uint8 b) { return a | b; }

/**
    @brief Performs a bitwise XOR operation between a vector a of type v128uint8
   and a vector b of type v128uint8.
    @param [in] a    Vector a, of type v128uint8.
    @param [in] b    Vector b, of type v128uint8.
    @returns         Result of bitwise XOR operation, of type v128uint8.
*/
INTRINSIC(v128uint8) bxor(v128uint8 a, v128uint8 b) { return a ^ b; }

/**
    @brief Performs bitwise negation of a vector a of type v128uint8. Also
   checks for which vector lanes (a < 0) is fulfilled.
    @param [in]  a    Vector a, of type v128uint8.
    @param [out] cmp  Result of: a < 0.
    @returns          Result of bitwise negation
    @note  Unsigned values never fulfill (a < 0), so cmp will always be set to
   0.
*/
INTRINSIC(v128uint8)
bneg_ltz(v128uint8 a, mask512 &cmp) // static sign
{
  v128uint8 r = __builtin_aie4_vabs8_1024(a, __SIGN_SIGNED, VBNEG_LTZ, cmp);
  mask512 zero_mask{};
  cmp = zero_mask;
  return r;
}

/**
    @brief Performs bitwise negation. Also checks for which vector lanes (a < 0)
   is fulfilled.
    @param [in]  a    Vector a, of type v128uint8.
    @param [in]  sgn  Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @param [out] cmp  Result of: a < 0.
    @returns          Result of bitwise negation.
*/
INTRINSIC(v128uint8)
bneg_ltz(v128uint8 a, bool sgn, mask512 &cmp) // dynamic sign
{
  v128uint8 r = __builtin_aie4_vabs8_1024(a, __SIGN_SIGNED, VBNEG_LTZ, cmp);
  mask512 zero_mask{};
  cmp = sgn ? cmp : zero_mask;
  return r;
}

/**
    @brief Performs bitwise negation of a vector a of type v128uint8.
    @param a    Vector a, of type v128uint8.
    @returns    Result of operation bitwise negation.
*/
INTRINSIC(v128uint8) bneg(v128uint8 a) {
  mask512 cmp;
  v128uint8 r = bneg_ltz(a, cmp);
  return r;
}

///! @defgroup intr_gpvectorop_abs_v128uint8 abs v128uint8
//!  Vector absolute value intrinsics for datatype v128uint8
//! @ingroup intr_gpvectorop_abs

// ------------------------------------------------------------
//! @{
/**
    @brief Returns the lane-wise absolute value of a vector a of type v128uint8.
   Also checks for which vector lanes (a > 0) is fulfilled.
    @param [in]  a    Vector a, of type v128uint8.
    @param [out] cmp  Result of: a > 0
    @returns          Result of: abs(a)
*/
INTRINSIC(v128uint8)
abs_gtz(v128uint8 a, mask512 &cmp) // static sign
{
  return __builtin_aie4_vabs8_1024(a, __SIGN_UNSIGNED, VABS_GTZ, cmp);
}

/**
    @brief Returns the lane-wise absolute value of a vector a of type v128uint8.
   Also checks for which vector lanes (a > 0) is fulfilled.
    @param [in]  a    Vector a, of type v128uint8.
    @param [in]  sgn  Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @param [out] cmp  Result of: a > 0
    @returns          Result of: abs(a)
*/
INTRINSIC(v128uint8)
abs_gtz(v128uint8 a, bool sgn, mask512 &cmp) // dynamic sign
{
  return __builtin_aie4_vabs8_1024(a, (uint1_t)sgn, VABS_GTZ, cmp);
}

/**
    @brief Returns the lane-wise absolute value of a vector a of type v128uint8.
    @param [in] a    Vector a, of type v128uint8.
    @returns         Result of: abs(a)
*/
INTRINSIC(v128uint8)
abs(v128uint8 a) // static sign
{
  return a;
}

/**
    @brief Returns the lane-wise absolute value of a vector a of type v128uint8.
    @param [in] a    Vector a, of type v128uint8.
    @param [in] sgn  Sign flag indicating whether vector a is signed (1) or
   unsigned (0).
    @returns         Result of: abs(a)
*/
INTRINSIC(v128uint8)
abs(v128uint8 a, bool sgn) // dynamic sign
{
  mask512 cmp;
  return abs_gtz(a, sgn, cmp);
}

//! @}

// ------------------------------------------------------------
//! @defgroup intr_gpvectorop_cmp_v128uint8 cmp v128uint8
//!  Vector comparison intrinsics for datatype v128uint8
//! @ingroup intr_gpvectorop_cmp
//! @{
/**
    @brief Checks for which vector lanes a < b is fulfilled.
    @param [in] a    Vector a, of type v128uint8.
    @param [in] b    Vector b, of type v128uint8.
    @returns         Result of: a < b.
*/
INTRINSIC(mask512)
lt(v128uint8 a, v128uint8 b) // static sign
{
  mask512 cmp;
  __builtin_aie4_vadd8_1024(a, b, __SIGN_UNSIGNED, VLT, FP32_PAR_ORDER, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a >= b is fulfilled.
    @param [in] a    Vector a, of type v128uint8.
    @param [in] b    Vector b, of type v128uint8.
    @returns         Result of: a >= b.
*/
INTRINSIC(mask512)
ge(v128uint8 a, v128uint8 b) // static sign
{
  mask512 cmp;
  __builtin_aie4_vadd8_1024(a, b, __SIGN_UNSIGNED, VGE, FP32_PAR_ORDER, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a <= b is fulfilled.
    @param [in] a    Vector a, of type v128uint8.
    @param [in] b    Vector b, of type v128uint8.
    @returns         Result of: a <= b.
*/
INTRINSIC(mask512) le(v128uint8 a, v128uint8 b) { return ge(b, a); }

/**
    @brief Checks for which vector lanes a > b is fulfilled.
    @param [in] a    Vector a, of type v128uint8.
    @param [in] b    Vector b, of type v128uint8.
    @returns         Result of: a > b.
*/
INTRINSIC(mask512) gt(v128uint8 a, v128uint8 b) { return lt(b, a); }

/**
    @brief Checks for which vector lanes a < b is fulfilled.
    @param [in] a    Vector a, of type v128uint8.
    @param [in] b    Vector b, of type v128uint8.
    @param [in] sgn  Sign flag indicating whether vectors a and b are signed (1)
   or unsigned (0).
    @returns         Result of: a < b.
*/
INTRINSIC(mask512)
lt(v128uint8 a, v128uint8 b, bool sgn) // dynamic sign
{
  mask512 cmp;
  __builtin_aie4_vadd8_1024(a, b, (uint1_t)sgn, VLT, FP32_PAR_ORDER, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a >= b is fulfilled.
    @param [in] a    Vector a, of type v128uint8.
    @param [in] b    Vector b, of type v128uint8.
    @param [in] sgn  Sign flag indicating whether vectors a and b are signed (1)
   or unsigned (0).
    @returns         Result of: a >= b.
*/
INTRINSIC(mask512)
ge(v128uint8 a, v128uint8 b, bool sgn) // dynamic sign
{
  mask512 cmp;
  __builtin_aie4_vadd8_1024(a, b, (uint1_t)sgn, VGE, FP32_PAR_ORDER, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a <= b is fulfilled.
    @param [in] a    Vector a, of type v128uint8.
    @param [in] b    Vector b, of type v128uint8.
    @param [in] sgn  Sign flag indicating whether vectors a and b are signed (1)
   or unsigned (0).
    @returns         Result of: a <= b.
*/
INTRINSIC(mask512) le(v128uint8 a, v128uint8 b, bool sgn) {
  return ge(b, a, sgn);
}
/**
    @brief Checks for which vector lanes a > b is fulfilled.
    @param [in] a    Vector a, of type v128uint8.
    @param [in] b    Vector b, of type v128uint8.
    @param [in] sgn  Sign flag indicating whether vectors a and b are signed (1)
   or unsigned (0).
    @returns         Result of: a > b.
*/
INTRINSIC(mask512) gt(v128uint8 a, v128uint8 b, bool sgn) {
  return lt(b, a, sgn);
}

/**
    @brief Checks for which vector lanes a < 0 is fulfilled.
    @param [in] a    Vector a, of type v128uint8.
    @returns         Result of: a < 0.
*/
INTRINSIC(mask512)
ltz(v128uint8 a) // static sign
{
  mask512 cmp;
  bneg_ltz(a, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a < 0 is fulfilled.
    @param [in] a    Vector a, of type v128uint8.
    @param [in] sgn  Sign flag indicating whether vectors a and b are signed (1)
   or unsigned (0).
    @returns         Result of: a < 0.
*/
INTRINSIC(mask512)
ltz(v128uint8 a, bool sgn) // dynamic sign
{
  mask512 cmp;
  bneg_ltz(a, sgn, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a > 0 is fulfilled.
    @param [in] a    Vector a, of type v128uint8.
    @returns         Result of: a > 0.
*/
INTRINSIC(mask512)
gtz(v128uint8 a) // static sign
{
  mask512 cmp;
  abs_gtz(a, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a > 0 is fulfilled.
    @param [in] a    Vector a, of type v128uint8.
    @param [in] sgn  Sign flag indicating whether vectors a and b are signed (1)
   or unsigned (0).
    @returns         Result of: a > 0.
*/
INTRINSIC(mask512)
gtz(v128uint8 a, bool sgn) // dynamic sign
{
  mask512 cmp;
  abs_gtz(a, sgn, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a == 0 is fulfilled.
    @param [in] a    Vector a, of type v128uint8.
    @returns         Result of: a == 0.
*/
INTRINSIC(mask512) eqz(v128uint8 a) {
  mask512 cmp;
  __builtin_aie4_vabs8_1024(a, __SIGN_SIGNED, VEQZ, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a == b is fulfilled.
    @param [in] a    Vector a, of type v128uint8.
    @param [in] b    Vector b, of type v128uint8.
    @returns         Result of: a == b.
*/
INTRINSIC(mask512) eq(v128uint8 a, v128uint8 b) { return eqz(sub(a, b)); }

/**
    @brief Checks for which vector lanes a != b is fulfilled.
    @param [in] a    Vector a, of type v128uint8.
    @param [in] b    Vector b, of type v128uint8.
    @returns         Result of: a != b.
*/
INTRINSIC(mask512) ne(v128uint8 a, v128uint8 b) {
  return eq(a, b) ^ broadcast_to_mask512(-1);
}
//! @}

// ------------------------------------------------------------
//! @defgroup intr_gpvectorop_sel_v128uint8 select v128uint8
//!  Vector selection intrinsics for datatype v128uint8
//! @ingroup intr_gpvectorop_sel
//! @{
/**
    @brief Performs lane wise selection between vectors a and b. If a bit of
   *sel* if zero the lane of vector a is selected, else the lane of vector b is
   selected.
    @param [in] a    Vector a, of type v128uint8.
    @param [in] b    Vector b, of type v128uint8.
    @param [in] sel  Selection condition.
    @returns         Result of the selection.
*/
INTRINSIC(v128uint8) sel(v128uint8 a, v128uint8 b, mask512 sel) {
  return __builtin_aie4_vadd8_mask_1024(a, b, __SIGN_UNSIGNED, VSEL, sel,
                                        FP32_PAR_ORDER);
}

//! @}
// ------------------------------------------------------------

//! @}

//! @}
// ------------------------------------------------------------

//! @defgroup intr_gpvectorop_add_v64int16 add/sub v64int16
//!  Vector add/sub and related intrinsics for datatype v64int16
//! @ingroup intr_gpvectorop_add
//! @{
/**
    @brief Performs an addition operation (a+b) between a vector a of type
   v64int16 and a vector b of type v64int16.
    @param [in] a    Vector a, of type v64int16.
    @param [in] b    Vector b, of type v64int16.
    @returns         Result of addition, of type v64int16.
*/
INTRINSIC(v64int16) add(v64int16 a, v64int16 b) { return (a + b); }
/**
    @brief Performs a subtraction operation (a-b) between a vector a of type
   v64int16 and a vector b of type v64int16.
    @param [in] a    Vector a, of type v64int16.
    @param [in] b    Vector b, of type v64int16.
    @returns         Result of subtraction, of type v64int16.
*/
INTRINSIC(v64int16) sub(v64int16 a, v64int16 b) { return (a - b); }

/**
    @brief Performs vector addition or subtraction. Selection of operation is
   given by *as*. If a bit of *as* is zero an addition is performed on the
   corresponding lane, else a subtraction is performed.
    @param [in] a    Vector a, of type v64int16.
    @param [in] b    Vector b, of type v64int16.
    @param [in] as   Selects if addition or subtraction of lane is performed.
    @returns         Result of operation addition or subtraction operation, of
   type v64int16.
*/
INTRINSIC(v64int16) addsub(v64int16 a, v64int16 b, unsigned long long as) {
  return __builtin_aie4_vadd16_mask_1024(a, b, __SIGN_UNSIGNED, VADDSUB, as,
                                         FP32_PAR_ORDER);
}

/**
    @brief Negates vector a and returns the result. Also checks for which vector
   lanes a >= b is fulfilled.
    @param [in]  a    Vector a, of type v64int16.
    @param [out] cmp  Result of: a > 0.
    @returns          Result of negation.
*/
INTRINSIC(v64int16) neg_gtz(v64int16 a, unsigned long long &cmp) {
  return __builtin_aie4_vabs16_1024(a, __SIGN_SIGNED, VNEG_GTZ, cmp);
}
/**
    @brief Negates vector a and returns the result.
    @param [in] a    Vector a, of type v64int16.
    @returns         Result of negation.
*/
INTRINSIC(v64int16) neg(v64int16 a) {
  unsigned long long cmp;
  return __builtin_aie4_vabs16_1024(a, __SIGN_SIGNED, VNEG_GTZ, cmp);
}
//! @}

//! @defgroup intr_gpvectorop_max_v64int16 min/max v64int16
//!  Vector min/max and combined intrinsics for datatype v64int16
//! @ingroup intr_gpvectorop_max
//! @{

// ------------------------------------------------------------

/**
    @brief Computes the subtraction operation among two vectors of type
   v64int16. Also performs lane-wise a < b operation.
    @param [in]  a    Vector a, of type v64int16.
    @param [in]  b    Vector b, of type v64int16.
    @param [out] cmp  Result of < operation.
    @returns          Result of subtraction, of type v64int16.
*/
INTRINSIC(v64int16)
sub_lt(v64int16 a, v64int16 b, unsigned long long &cmp) // static sign
{
  return __builtin_aie4_vadd16_1024(a, b, __SIGN_SIGNED, VSUB_LT,
                                    FP32_PAR_ORDER, cmp);
}
/**
    @brief Computes the subtraction operation among two vectors of type
   v64int16. Also performs lane-wise a < b operation.
    @param [in]  a    Vector a, of type v64int16.
    @param [in]  b    Vector b, of type v64int16.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @param [out] cmp  Result of < operation.
    @returns          Result of subtraction, of type v64int16.
*/
INTRINSIC(v64int16)
sub_lt(v64int16 a, v64int16 b, bool sgn,
       unsigned long long &cmp) // dynamic sign
{
  return __builtin_aie4_vadd16_1024(a, b, (uint1_t)sgn, VSUB_LT, FP32_PAR_ORDER,
                                    cmp);
}

/**
    @brief Computes the subtraction operation among two vectors of type
   v64int16. Also performs lane-wise a >= b operation.
    @param [in]  a    Vector a, of type v64int16.
    @param [in]  b    Vector b, of type v64int16.
    @param [out] cmp  Result of >= operation.
    @returns          Result of subtraction, of type v64int16.
*/
INTRINSIC(v64int16)
sub_ge(v64int16 a, v64int16 b, unsigned long long &cmp) // static sign
{
  return __builtin_aie4_vadd16_1024(a, b, __SIGN_SIGNED, VSUB_GE,
                                    FP32_PAR_ORDER, cmp);
}
/**
    @brief Computes the subtraction operation among two vectors of type
   v64int16. Also performs lane-wise a >= b operation.
    @param [in]  a    Vector a, of type v64int16.
    @param [in]  b    Vector b, of type v64int16.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @param [out] cmp  Result of >= operation.
    @returns          Result of subtraction, of type v64int16.
*/
INTRINSIC(v64int16)
sub_ge(v64int16 a, v64int16 b, bool sgn,
       unsigned long long &cmp) // dynamic sign
{
  return __builtin_aie4_vadd16_1024(a, b, (uint1_t)sgn, VSUB_GE, FP32_PAR_ORDER,
                                    cmp);
}

/**
    @brief Computes the maxdiff operation among two vectors of type v64int16.
   Also performs lane-wise a < b operation.
    @param [in]  a    Vector a, of type v64int16.
    @param [in]  b    Vector b, of type v64int16.
    @param [out] cmp  Result of < operation.
    @returns          Result of maxdiff, of type v64int16.
*/
INTRINSIC(v64int16)
maxdiff_lt(v64int16 a, v64int16 b, unsigned long long &cmp) // static sign
{
  return __builtin_aie4_vadd16_1024(a, b, __SIGN_SIGNED, VMAXDIFF_LT,
                                    FP32_PAR_ORDER, cmp);
}
/**
    @brief Computes the maxdiff operation among two vectors of type v64int16.
   Also performs lane-wise a < b operation.
    @param [in]  a    Vector a, of type v64int16.
    @param [in]  b    Vector b, of type v64int16.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @param [out] cmp  Result of < operation.
    @returns          Result of maxdiff, of type v64int16.
*/
INTRINSIC(v64int16)
maxdiff_lt(v64int16 a, v64int16 b, bool sgn,
           unsigned long long &cmp) // dynamic sign
{
  return __builtin_aie4_vadd16_1024(a, b, (uint1_t)sgn, VMAXDIFF_LT,
                                    FP32_PAR_ORDER, cmp);
}

/**
    @brief Computes the maxdiff operation among two vectors of type v64int16.
    @param [in]  a           Vector a, of type v64int16.
    @param [in]  b           Vector b, of type v64int16.
    @returns                 Result of maxdiff, of type v64int16.
*/
INTRINSIC(v64int16)
maxdiff(v64int16 a, v64int16 b) // static sign
{
  unsigned long long cmp;
  return maxdiff_lt(a, b, cmp);
}
/**
    @brief Computes the maxdiff operation among two vectors of type v64int16.
    @param [in]  a    Vector a, of type v64int16.
    @param [in]  b    Vector b, of type v64int16.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @returns          Result of maxdiff, of type v64int16.
*/
INTRINSIC(v64int16)
maxdiff(v64int16 a, v64int16 b, bool sgn) // dynamic sign
{
  unsigned long long cmp;
  return maxdiff_lt(a, b, sgn, cmp);
}

/**
    @brief Computes the minimum operation among two vectors of type v64int16.
   Also performs lane-wise a >= b operation.
    @param [in]  a    Vector a, of type v64int16.
    @param [in]  b    Vector b, of type v64int16.
    @param [out] cmp  Result of >= operation.
    @returns          Result of minimum, of type v64int16.
*/
INTRINSIC(v64int16)
min_ge(v64int16 a, v64int16 b, unsigned long long &cmp) // static sign
{
  return __builtin_aie4_vadd16_1024(a, b, __SIGN_SIGNED, VMIN_GE,
                                    FP32_PAR_ORDER, cmp);
}
/**
    @brief Computes the minimum operation among two vectors of type v64int16.
   Also performs lane-wise a >= b operation.
    @param [in]  a    Vector a, of type v64int16.
    @param [in]  b    Vector b, of type v64int16.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @param [out] cmp  Result of >= operation.
    @returns          Result of minimum, of type v64int16.
*/
INTRINSIC(v64int16)
min_ge(v64int16 a, v64int16 b, bool sgn,
       unsigned long long &cmp) // dynamic sign
{
  return __builtin_aie4_vadd16_1024(a, b, (uint1_t)sgn, VMIN_GE, FP32_PAR_ORDER,
                                    cmp);
}

/**
    @brief Computes the minimum operation among two vectors of type v64int16.
    @param [in]  a           Vector a, of type v64int16.
    @param [in]  b           Vector b, of type v64int16.
    @returns                 Result of minimum, of type v64int16.
*/
INTRINSIC(v64int16)
min(v64int16 a, v64int16 b) // static sign
{
  unsigned long long cmp;
  return min_ge(a, b, cmp);
}
/**
    @brief Computes the minimum operation among two vectors of type v64int16.
    @param [in]  a    Vector a, of type v64int16.
    @param [in]  b    Vector b, of type v64int16.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @returns          Result of minimum, of type v64int16.
*/
INTRINSIC(v64int16)
min(v64int16 a, v64int16 b, bool sgn) // dynamic sign
{
  unsigned long long cmp;
  return min_ge(a, b, sgn, cmp);
}

/**
    @brief Computes the maximum operation among two vectors of type v64int16.
   Also performs lane-wise a < b operation.
    @param [in]  a    Vector a, of type v64int16.
    @param [in]  b    Vector b, of type v64int16.
    @param [out] cmp  Result of < operation.
    @returns          Result of maximum, of type v64int16.
*/
INTRINSIC(v64int16)
max_lt(v64int16 a, v64int16 b, unsigned long long &cmp) // static sign
{
  return __builtin_aie4_vadd16_1024(a, b, __SIGN_SIGNED, VMAX_LT,
                                    FP32_PAR_ORDER, cmp);
}
/**
    @brief Computes the maximum operation among two vectors of type v64int16.
   Also performs lane-wise a < b operation.
    @param [in]  a    Vector a, of type v64int16.
    @param [in]  b    Vector b, of type v64int16.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @param [out] cmp  Result of < operation.
    @returns          Result of maximum, of type v64int16.
*/
INTRINSIC(v64int16)
max_lt(v64int16 a, v64int16 b, bool sgn,
       unsigned long long &cmp) // dynamic sign
{
  return __builtin_aie4_vadd16_1024(a, b, (uint1_t)sgn, VMAX_LT, FP32_PAR_ORDER,
                                    cmp);
}

/**
    @brief Computes the maximum operation among two vectors of type v64int16.
    @param [in]  a           Vector a, of type v64int16.
    @param [in]  b           Vector b, of type v64int16.
    @returns                 Result of maximum, of type v64int16.
*/
INTRINSIC(v64int16)
max(v64int16 a, v64int16 b) // static sign
{
  unsigned long long cmp;
  return max_lt(a, b, cmp);
}
/**
    @brief Computes the maximum operation among two vectors of type v64int16.
    @param [in]  a    Vector a, of type v64int16.
    @param [in]  b    Vector b, of type v64int16.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @returns          Result of maximum, of type v64int16.
*/
INTRINSIC(v64int16)
max(v64int16 a, v64int16 b, bool sgn) // dynamic sign
{
  unsigned long long cmp;
  return max_lt(a, b, sgn, cmp);
}

//! @}

//! @defgroup intr_gpvectorop_logic_v64int16 bitwise v64int16
//!  Vector bitwise operations for datatype v64int16
//! @ingroup intr_gpvectorop_logic

// ------------------------------------------------------------
//! @{

/**
    @brief Performs a bitwise AND operation between a vector a of type v64int16
   and a vector b of type v64int16.
    @param [in] a    Vector a, of type v64int16.
    @param [in] b    Vector b, of type v64int16.
    @returns         Result of bitwise AND operation, of type v64int16.
*/
INTRINSIC(v64int16) band(v64int16 a, v64int16 b) { return a & b; }

/**
    @brief Performs a bitwise OR operation between a vector a of type v64int16
   and a vector b of type v64int16.
    @param [in] a    Vector a, of type v64int16.
    @param [in] b    Vector b, of type v64int16.
    @returns         Result of bitwise OR operation, of type v64int16.
*/
INTRINSIC(v64int16) bor(v64int16 a, v64int16 b) { return a | b; }

/**
    @brief Performs a bitwise XOR operation between a vector a of type v64int16
   and a vector b of type v64int16.
    @param [in] a    Vector a, of type v64int16.
    @param [in] b    Vector b, of type v64int16.
    @returns         Result of bitwise XOR operation, of type v64int16.
*/
INTRINSIC(v64int16) bxor(v64int16 a, v64int16 b) { return a ^ b; }

/**
    @brief Performs bitwise negation of a vector a of type v64int16. Also checks
   for which vector lanes (a < 0) is fulfilled.
    @param [in]  a    Vector a, of type v64int16.
    @param [out] cmp  Result of: a < 0.
    @returns          Result of bitwise negation
*/
INTRINSIC(v64int16)
bneg_ltz(v64int16 a, unsigned long long &cmp) // static sign
{
  v64int16 r = __builtin_aie4_vabs16_1024(a, __SIGN_SIGNED, VBNEG_LTZ, cmp);
  return r;
}

/**
    @brief Performs bitwise negation. Also checks for which vector lanes (a < 0)
   is fulfilled.
    @param [in]  a    Vector a, of type v64int16.
    @param [in]  sgn  Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @param [out] cmp  Result of: a < 0.
    @returns          Result of bitwise negation.
*/
INTRINSIC(v64int16)
bneg_ltz(v64int16 a, bool sgn, unsigned long long &cmp) // dynamic sign
{
  v64int16 r = __builtin_aie4_vabs16_1024(a, __SIGN_SIGNED, VBNEG_LTZ, cmp);
  unsigned long long zero_mask{};
  cmp = sgn ? cmp : zero_mask;
  return r;
}

/**
    @brief Performs bitwise negation of a vector a of type v64int16.
    @param a    Vector a, of type v64int16.
    @returns    Result of operation bitwise negation.
*/
INTRINSIC(v64int16) bneg(v64int16 a) {
  unsigned long long cmp;
  v64int16 r = bneg_ltz(a, cmp);
  return r;
}

///! @defgroup intr_gpvectorop_abs_v64int16 abs v64int16
//!  Vector absolute value intrinsics for datatype v64int16
//! @ingroup intr_gpvectorop_abs

// ------------------------------------------------------------
//! @{
/**
    @brief Returns the lane-wise absolute value of a vector a of type v64int16.
   Also checks for which vector lanes (a > 0) is fulfilled.
    @param [in]  a    Vector a, of type v64int16.
    @param [out] cmp  Result of: a > 0
    @returns          Result of: abs(a)
*/
INTRINSIC(v64int16)
abs_gtz(v64int16 a, unsigned long long &cmp) // static sign
{
  return __builtin_aie4_vabs16_1024(a, __SIGN_SIGNED, VABS_GTZ, cmp);
}

/**
    @brief Returns the lane-wise absolute value of a vector a of type v64int16.
   Also checks for which vector lanes (a > 0) is fulfilled.
    @param [in]  a    Vector a, of type v64int16.
    @param [in]  sgn  Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @param [out] cmp  Result of: a > 0
    @returns          Result of: abs(a)
*/
INTRINSIC(v64int16)
abs_gtz(v64int16 a, bool sgn, unsigned long long &cmp) // dynamic sign
{
  return __builtin_aie4_vabs16_1024(a, (uint1_t)sgn, VABS_GTZ, cmp);
}

/**
    @brief Returns the lane-wise absolute value of a vector a of type v64int16.
    @param [in] a    Vector a, of type v64int16.
    @returns         Result of: abs(a)
*/
INTRINSIC(v64int16)
abs(v64int16 a) // static sign
{
  unsigned long long cmp;
  return abs_gtz(a, cmp);
}

/**
    @brief Returns the lane-wise absolute value of a vector a of type v64int16.
    @param [in] a    Vector a, of type v64int16.
    @param [in] sgn  Sign flag indicating whether vector a is signed (1) or
   unsigned (0).
    @returns         Result of: abs(a)
*/
INTRINSIC(v64int16)
abs(v64int16 a, bool sgn) // dynamic sign
{
  unsigned long long cmp;
  return abs_gtz(a, sgn, cmp);
}

//! @}

// ------------------------------------------------------------
//! @defgroup intr_gpvectorop_cmp_v64int16 cmp v64int16
//!  Vector comparison intrinsics for datatype v64int16
//! @ingroup intr_gpvectorop_cmp
//! @{
/**
    @brief Checks for which vector lanes a < b is fulfilled.
    @param [in] a    Vector a, of type v64int16.
    @param [in] b    Vector b, of type v64int16.
    @returns         Result of: a < b.
*/
INTRINSIC(unsigned long long)
lt(v64int16 a, v64int16 b) // static sign
{
  unsigned long long cmp;
  __builtin_aie4_vadd16_1024(a, b, __SIGN_SIGNED, VLT, FP32_PAR_ORDER, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a >= b is fulfilled.
    @param [in] a    Vector a, of type v64int16.
    @param [in] b    Vector b, of type v64int16.
    @returns         Result of: a >= b.
*/
INTRINSIC(unsigned long long)
ge(v64int16 a, v64int16 b) // static sign
{
  unsigned long long cmp;
  __builtin_aie4_vadd16_1024(a, b, __SIGN_SIGNED, VGE, FP32_PAR_ORDER, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a <= b is fulfilled.
    @param [in] a    Vector a, of type v64int16.
    @param [in] b    Vector b, of type v64int16.
    @returns         Result of: a <= b.
*/
INTRINSIC(unsigned long long) le(v64int16 a, v64int16 b) { return ge(b, a); }

/**
    @brief Checks for which vector lanes a > b is fulfilled.
    @param [in] a    Vector a, of type v64int16.
    @param [in] b    Vector b, of type v64int16.
    @returns         Result of: a > b.
*/
INTRINSIC(unsigned long long) gt(v64int16 a, v64int16 b) { return lt(b, a); }

/**
    @brief Checks for which vector lanes a < b is fulfilled.
    @param [in] a    Vector a, of type v64int16.
    @param [in] b    Vector b, of type v64int16.
    @param [in] sgn  Sign flag indicating whether vectors a and b are signed (1)
   or unsigned (0).
    @returns         Result of: a < b.
*/
INTRINSIC(unsigned long long)
lt(v64int16 a, v64int16 b, bool sgn) // dynamic sign
{
  unsigned long long cmp;
  __builtin_aie4_vadd16_1024(a, b, (uint1_t)sgn, VLT, FP32_PAR_ORDER, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a >= b is fulfilled.
    @param [in] a    Vector a, of type v64int16.
    @param [in] b    Vector b, of type v64int16.
    @param [in] sgn  Sign flag indicating whether vectors a and b are signed (1)
   or unsigned (0).
    @returns         Result of: a >= b.
*/
INTRINSIC(unsigned long long)
ge(v64int16 a, v64int16 b, bool sgn) // dynamic sign
{
  unsigned long long cmp;
  __builtin_aie4_vadd16_1024(a, b, (uint1_t)sgn, VGE, FP32_PAR_ORDER, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a <= b is fulfilled.
    @param [in] a    Vector a, of type v64int16.
    @param [in] b    Vector b, of type v64int16.
    @param [in] sgn  Sign flag indicating whether vectors a and b are signed (1)
   or unsigned (0).
    @returns         Result of: a <= b.
*/
INTRINSIC(unsigned long long) le(v64int16 a, v64int16 b, bool sgn) {
  return ge(b, a, sgn);
}
/**
    @brief Checks for which vector lanes a > b is fulfilled.
    @param [in] a    Vector a, of type v64int16.
    @param [in] b    Vector b, of type v64int16.
    @param [in] sgn  Sign flag indicating whether vectors a and b are signed (1)
   or unsigned (0).
    @returns         Result of: a > b.
*/
INTRINSIC(unsigned long long) gt(v64int16 a, v64int16 b, bool sgn) {
  return lt(b, a, sgn);
}

/**
    @brief Checks for which vector lanes a < 0 is fulfilled.
    @param [in] a    Vector a, of type v64int16.
    @returns         Result of: a < 0.
*/
INTRINSIC(unsigned long long)
ltz(v64int16 a) // static sign
{
  unsigned long long cmp;
  bneg_ltz(a, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a < 0 is fulfilled.
    @param [in] a    Vector a, of type v64int16.
    @param [in] sgn  Sign flag indicating whether vectors a and b are signed (1)
   or unsigned (0).
    @returns         Result of: a < 0.
*/
INTRINSIC(unsigned long long)
ltz(v64int16 a, bool sgn) // dynamic sign
{
  unsigned long long cmp;
  bneg_ltz(a, sgn, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a > 0 is fulfilled.
    @param [in] a    Vector a, of type v64int16.
    @returns         Result of: a > 0.
*/
INTRINSIC(unsigned long long)
gtz(v64int16 a) // static sign
{
  unsigned long long cmp;
  abs_gtz(a, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a > 0 is fulfilled.
    @param [in] a    Vector a, of type v64int16.
    @param [in] sgn  Sign flag indicating whether vectors a and b are signed (1)
   or unsigned (0).
    @returns         Result of: a > 0.
*/
INTRINSIC(unsigned long long)
gtz(v64int16 a, bool sgn) // dynamic sign
{
  unsigned long long cmp;
  abs_gtz(a, sgn, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a == 0 is fulfilled.
    @param [in] a    Vector a, of type v64int16.
    @returns         Result of: a == 0.
*/
INTRINSIC(unsigned long long) eqz(v64int16 a) {
  unsigned long long cmp;
  __builtin_aie4_vabs16_1024(a, __SIGN_SIGNED, VEQZ, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a == b is fulfilled.
    @param [in] a    Vector a, of type v64int16.
    @param [in] b    Vector b, of type v64int16.
    @returns         Result of: a == b.
*/
INTRINSIC(unsigned long long) eq(v64int16 a, v64int16 b) {
  return eqz(sub(a, b));
}

/**
    @brief Checks for which vector lanes a != b is fulfilled.
    @param [in] a    Vector a, of type v64int16.
    @param [in] b    Vector b, of type v64int16.
    @returns         Result of: a != b.
*/
INTRINSIC(unsigned long long) ne(v64int16 a, v64int16 b) {
  return eq(a, b) ^ 0xffffffffffffffffLL;
}
//! @}

// ------------------------------------------------------------
//! @defgroup intr_gpvectorop_sel_v64int16 select v64int16
//!  Vector selection intrinsics for datatype v64int16
//! @ingroup intr_gpvectorop_sel
//! @{
/**
    @brief Performs lane wise selection between vectors a and b. If a bit of
   *sel* if zero the lane of vector a is selected, else the lane of vector b is
   selected.
    @param [in] a    Vector a, of type v64int16.
    @param [in] b    Vector b, of type v64int16.
    @param [in] sel  Selection condition.
    @returns         Result of the selection.
*/
INTRINSIC(v64int16) sel(v64int16 a, v64int16 b, unsigned long long sel) {
  return __builtin_aie4_vadd16_mask_1024(a, b, __SIGN_UNSIGNED, VSEL, sel,
                                         FP32_PAR_ORDER);
}

//! @}
// ------------------------------------------------------------

//! @defgroup intr_gpvectorop_add_v64uint16 add/sub v64uint16
//!  Vector add/sub and related intrinsics for datatype v64uint16
//! @ingroup intr_gpvectorop_add
//! @{
/**
    @brief Performs an addition operation (a+b) between a vector a of type
   v64uint16 and a vector b of type v64uint16.
    @param [in] a    Vector a, of type v64uint16.
    @param [in] b    Vector b, of type v64uint16.
    @returns         Result of addition, of type v64uint16.
*/
INTRINSIC(v64uint16) add(v64uint16 a, v64uint16 b) { return (a + b); }
/**
    @brief Performs a subtraction operation (a-b) between a vector a of type
   v64uint16 and a vector b of type v64uint16.
    @param [in] a    Vector a, of type v64uint16.
    @param [in] b    Vector b, of type v64uint16.
    @returns         Result of subtraction, of type v64uint16.
*/
INTRINSIC(v64uint16) sub(v64uint16 a, v64uint16 b) { return (a - b); }

/**
    @brief Performs vector addition or subtraction. Selection of operation is
   given by *as*. If a bit of *as* is zero an addition is performed on the
   corresponding lane, else a subtraction is performed.
    @param [in] a    Vector a, of type v64uint16.
    @param [in] b    Vector b, of type v64uint16.
    @param [in] as   Selects if addition or subtraction of lane is performed.
    @returns         Result of operation addition or subtraction operation, of
   type v64uint16.
*/
INTRINSIC(v64uint16) addsub(v64uint16 a, v64uint16 b, unsigned long long as) {
  return __builtin_aie4_vadd16_mask_1024(a, b, __SIGN_UNSIGNED, VADDSUB, as,
                                         FP32_PAR_ORDER);
}

/**
    @brief Negates vector a and returns the result. Also checks for which vector
   lanes a >= b is fulfilled.
    @param [in]  a    Vector a, of type v64uint16.
    @param [out] cmp  Result of: a > 0.
    @returns          Result of negation.
*/
INTRINSIC(v64uint16) neg_gtz(v64uint16 a, unsigned long long &cmp) {
  return __builtin_aie4_vabs16_1024(a, __SIGN_SIGNED, VNEG_GTZ, cmp);
}
/**
    @brief Negates vector a and returns the result.
    @param [in] a    Vector a, of type v64uint16.
    @returns         Result of negation.
*/
INTRINSIC(v64uint16) neg(v64uint16 a) {
  unsigned long long cmp;
  return __builtin_aie4_vabs16_1024(a, __SIGN_SIGNED, VNEG_GTZ, cmp);
}
//! @}

//! @defgroup intr_gpvectorop_max_v64uint16 min/max v64uint16
//!  Vector min/max and combined intrinsics for datatype v64uint16
//! @ingroup intr_gpvectorop_max
//! @{

// ------------------------------------------------------------

/**
    @brief Computes the subtraction operation among two vectors of type
   v64uint16. Also performs lane-wise a < b operation.
    @param [in]  a    Vector a, of type v64uint16.
    @param [in]  b    Vector b, of type v64uint16.
    @param [out] cmp  Result of < operation.
    @returns          Result of subtraction, of type v64uint16.
*/
INTRINSIC(v64uint16)
sub_lt(v64uint16 a, v64uint16 b, unsigned long long &cmp) // static sign
{
  return __builtin_aie4_vadd16_1024(a, b, __SIGN_UNSIGNED, VSUB_LT,
                                    FP32_PAR_ORDER, cmp);
}
/**
    @brief Computes the subtraction operation among two vectors of type
   v64uint16. Also performs lane-wise a < b operation.
    @param [in]  a    Vector a, of type v64uint16.
    @param [in]  b    Vector b, of type v64uint16.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @param [out] cmp  Result of < operation.
    @returns          Result of subtraction, of type v64uint16.
*/
INTRINSIC(v64uint16)
sub_lt(v64uint16 a, v64uint16 b, bool sgn,
       unsigned long long &cmp) // dynamic sign
{
  return __builtin_aie4_vadd16_1024(a, b, (uint1_t)sgn, VSUB_LT, FP32_PAR_ORDER,
                                    cmp);
}

/**
    @brief Computes the subtraction operation among two vectors of type
   v64uint16. Also performs lane-wise a >= b operation.
    @param [in]  a    Vector a, of type v64uint16.
    @param [in]  b    Vector b, of type v64uint16.
    @param [out] cmp  Result of >= operation.
    @returns          Result of subtraction, of type v64uint16.
*/
INTRINSIC(v64uint16)
sub_ge(v64uint16 a, v64uint16 b, unsigned long long &cmp) // static sign
{
  return __builtin_aie4_vadd16_1024(a, b, __SIGN_UNSIGNED, VSUB_GE,
                                    FP32_PAR_ORDER, cmp);
}
/**
    @brief Computes the subtraction operation among two vectors of type
   v64uint16. Also performs lane-wise a >= b operation.
    @param [in]  a    Vector a, of type v64uint16.
    @param [in]  b    Vector b, of type v64uint16.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @param [out] cmp  Result of >= operation.
    @returns          Result of subtraction, of type v64uint16.
*/
INTRINSIC(v64uint16)
sub_ge(v64uint16 a, v64uint16 b, bool sgn,
       unsigned long long &cmp) // dynamic sign
{
  return __builtin_aie4_vadd16_1024(a, b, (uint1_t)sgn, VSUB_GE, FP32_PAR_ORDER,
                                    cmp);
}

/**
    @brief Computes the maxdiff operation among two vectors of type v64uint16.
   Also performs lane-wise a < b operation.
    @param [in]  a    Vector a, of type v64uint16.
    @param [in]  b    Vector b, of type v64uint16.
    @param [out] cmp  Result of < operation.
    @returns          Result of maxdiff, of type v64uint16.
*/
INTRINSIC(v64uint16)
maxdiff_lt(v64uint16 a, v64uint16 b, unsigned long long &cmp) // static sign
{
  return __builtin_aie4_vadd16_1024(a, b, __SIGN_UNSIGNED, VMAXDIFF_LT,
                                    FP32_PAR_ORDER, cmp);
}
/**
    @brief Computes the maxdiff operation among two vectors of type v64uint16.
   Also performs lane-wise a < b operation.
    @param [in]  a    Vector a, of type v64uint16.
    @param [in]  b    Vector b, of type v64uint16.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @param [out] cmp  Result of < operation.
    @returns          Result of maxdiff, of type v64uint16.
*/
INTRINSIC(v64uint16)
maxdiff_lt(v64uint16 a, v64uint16 b, bool sgn,
           unsigned long long &cmp) // dynamic sign
{
  return __builtin_aie4_vadd16_1024(a, b, (uint1_t)sgn, VMAXDIFF_LT,
                                    FP32_PAR_ORDER, cmp);
}

/**
    @brief Computes the maxdiff operation among two vectors of type v64uint16.
    @param [in]  a           Vector a, of type v64uint16.
    @param [in]  b           Vector b, of type v64uint16.
    @returns                 Result of maxdiff, of type v64uint16.
*/
INTRINSIC(v64uint16)
maxdiff(v64uint16 a, v64uint16 b) // static sign
{
  unsigned long long cmp;
  return maxdiff_lt(a, b, cmp);
}
/**
    @brief Computes the maxdiff operation among two vectors of type v64uint16.
    @param [in]  a    Vector a, of type v64uint16.
    @param [in]  b    Vector b, of type v64uint16.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @returns          Result of maxdiff, of type v64uint16.
*/
INTRINSIC(v64uint16)
maxdiff(v64uint16 a, v64uint16 b, bool sgn) // dynamic sign
{
  unsigned long long cmp;
  return maxdiff_lt(a, b, sgn, cmp);
}

/**
    @brief Computes the minimum operation among two vectors of type v64uint16.
   Also performs lane-wise a >= b operation.
    @param [in]  a    Vector a, of type v64uint16.
    @param [in]  b    Vector b, of type v64uint16.
    @param [out] cmp  Result of >= operation.
    @returns          Result of minimum, of type v64uint16.
*/
INTRINSIC(v64uint16)
min_ge(v64uint16 a, v64uint16 b, unsigned long long &cmp) // static sign
{
  return __builtin_aie4_vadd16_1024(a, b, __SIGN_UNSIGNED, VMIN_GE,
                                    FP32_PAR_ORDER, cmp);
}
/**
    @brief Computes the minimum operation among two vectors of type v64uint16.
   Also performs lane-wise a >= b operation.
    @param [in]  a    Vector a, of type v64uint16.
    @param [in]  b    Vector b, of type v64uint16.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @param [out] cmp  Result of >= operation.
    @returns          Result of minimum, of type v64uint16.
*/
INTRINSIC(v64uint16)
min_ge(v64uint16 a, v64uint16 b, bool sgn,
       unsigned long long &cmp) // dynamic sign
{
  return __builtin_aie4_vadd16_1024(a, b, (uint1_t)sgn, VMIN_GE, FP32_PAR_ORDER,
                                    cmp);
}

/**
    @brief Computes the minimum operation among two vectors of type v64uint16.
    @param [in]  a           Vector a, of type v64uint16.
    @param [in]  b           Vector b, of type v64uint16.
    @returns                 Result of minimum, of type v64uint16.
*/
INTRINSIC(v64uint16)
min(v64uint16 a, v64uint16 b) // static sign
{
  unsigned long long cmp;
  return min_ge(a, b, cmp);
}
/**
    @brief Computes the minimum operation among two vectors of type v64uint16.
    @param [in]  a    Vector a, of type v64uint16.
    @param [in]  b    Vector b, of type v64uint16.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @returns          Result of minimum, of type v64uint16.
*/
INTRINSIC(v64uint16)
min(v64uint16 a, v64uint16 b, bool sgn) // dynamic sign
{
  unsigned long long cmp;
  return min_ge(a, b, sgn, cmp);
}

/**
    @brief Computes the maximum operation among two vectors of type v64uint16.
   Also performs lane-wise a < b operation.
    @param [in]  a    Vector a, of type v64uint16.
    @param [in]  b    Vector b, of type v64uint16.
    @param [out] cmp  Result of < operation.
    @returns          Result of maximum, of type v64uint16.
*/
INTRINSIC(v64uint16)
max_lt(v64uint16 a, v64uint16 b, unsigned long long &cmp) // static sign
{
  return __builtin_aie4_vadd16_1024(a, b, __SIGN_UNSIGNED, VMAX_LT,
                                    FP32_PAR_ORDER, cmp);
}
/**
    @brief Computes the maximum operation among two vectors of type v64uint16.
   Also performs lane-wise a < b operation.
    @param [in]  a    Vector a, of type v64uint16.
    @param [in]  b    Vector b, of type v64uint16.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @param [out] cmp  Result of < operation.
    @returns          Result of maximum, of type v64uint16.
*/
INTRINSIC(v64uint16)
max_lt(v64uint16 a, v64uint16 b, bool sgn,
       unsigned long long &cmp) // dynamic sign
{
  return __builtin_aie4_vadd16_1024(a, b, (uint1_t)sgn, VMAX_LT, FP32_PAR_ORDER,
                                    cmp);
}

/**
    @brief Computes the maximum operation among two vectors of type v64uint16.
    @param [in]  a           Vector a, of type v64uint16.
    @param [in]  b           Vector b, of type v64uint16.
    @returns                 Result of maximum, of type v64uint16.
*/
INTRINSIC(v64uint16)
max(v64uint16 a, v64uint16 b) // static sign
{
  unsigned long long cmp;
  return max_lt(a, b, cmp);
}
/**
    @brief Computes the maximum operation among two vectors of type v64uint16.
    @param [in]  a    Vector a, of type v64uint16.
    @param [in]  b    Vector b, of type v64uint16.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @returns          Result of maximum, of type v64uint16.
*/
INTRINSIC(v64uint16)
max(v64uint16 a, v64uint16 b, bool sgn) // dynamic sign
{
  unsigned long long cmp;
  return max_lt(a, b, sgn, cmp);
}

//! @}

//! @defgroup intr_gpvectorop_logic_v64uint16 bitwise v64uint16
//!  Vector bitwise operations for datatype v64uint16
//! @ingroup intr_gpvectorop_logic

// ------------------------------------------------------------
//! @{

/**
    @brief Performs a bitwise AND operation between a vector a of type v64uint16
   and a vector b of type v64uint16.
    @param [in] a    Vector a, of type v64uint16.
    @param [in] b    Vector b, of type v64uint16.
    @returns         Result of bitwise AND operation, of type v64uint16.
*/
INTRINSIC(v64uint16) band(v64uint16 a, v64uint16 b) { return a & b; }

/**
    @brief Performs a bitwise OR operation between a vector a of type v64uint16
   and a vector b of type v64uint16.
    @param [in] a    Vector a, of type v64uint16.
    @param [in] b    Vector b, of type v64uint16.
    @returns         Result of bitwise OR operation, of type v64uint16.
*/
INTRINSIC(v64uint16) bor(v64uint16 a, v64uint16 b) { return a | b; }

/**
    @brief Performs a bitwise XOR operation between a vector a of type v64uint16
   and a vector b of type v64uint16.
    @param [in] a    Vector a, of type v64uint16.
    @param [in] b    Vector b, of type v64uint16.
    @returns         Result of bitwise XOR operation, of type v64uint16.
*/
INTRINSIC(v64uint16) bxor(v64uint16 a, v64uint16 b) { return a ^ b; }

/**
    @brief Performs bitwise negation of a vector a of type v64uint16. Also
   checks for which vector lanes (a < 0) is fulfilled.
    @param [in]  a    Vector a, of type v64uint16.
    @param [out] cmp  Result of: a < 0.
    @returns          Result of bitwise negation
    @note  Unsigned values never fulfill (a < 0), so cmp will always be set to
   0.
*/
INTRINSIC(v64uint16)
bneg_ltz(v64uint16 a, unsigned long long &cmp) // static sign
{
  v64uint16 r = __builtin_aie4_vabs16_1024(a, __SIGN_SIGNED, VBNEG_LTZ, cmp);
  unsigned long long zero_mask{};
  cmp = zero_mask;
  return r;
}

/**
    @brief Performs bitwise negation. Also checks for which vector lanes (a < 0)
   is fulfilled.
    @param [in]  a    Vector a, of type v64uint16.
    @param [in]  sgn  Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @param [out] cmp  Result of: a < 0.
    @returns          Result of bitwise negation.
*/
INTRINSIC(v64uint16)
bneg_ltz(v64uint16 a, bool sgn, unsigned long long &cmp) // dynamic sign
{
  v64uint16 r = __builtin_aie4_vabs16_1024(a, __SIGN_SIGNED, VBNEG_LTZ, cmp);
  unsigned long long zero_mask{};
  cmp = sgn ? cmp : zero_mask;
  return r;
}

/**
    @brief Performs bitwise negation of a vector a of type v64uint16.
    @param a    Vector a, of type v64uint16.
    @returns    Result of operation bitwise negation.
*/
INTRINSIC(v64uint16) bneg(v64uint16 a) {
  unsigned long long cmp;
  v64uint16 r = bneg_ltz(a, cmp);
  return r;
}

///! @defgroup intr_gpvectorop_abs_v64uint16 abs v64uint16
//!  Vector absolute value intrinsics for datatype v64uint16
//! @ingroup intr_gpvectorop_abs

// ------------------------------------------------------------
//! @{
/**
    @brief Returns the lane-wise absolute value of a vector a of type v64uint16.
   Also checks for which vector lanes (a > 0) is fulfilled.
    @param [in]  a    Vector a, of type v64uint16.
    @param [out] cmp  Result of: a > 0
    @returns          Result of: abs(a)
*/
INTRINSIC(v64uint16)
abs_gtz(v64uint16 a, unsigned long long &cmp) // static sign
{
  return __builtin_aie4_vabs16_1024(a, __SIGN_UNSIGNED, VABS_GTZ, cmp);
}

/**
    @brief Returns the lane-wise absolute value of a vector a of type v64uint16.
   Also checks for which vector lanes (a > 0) is fulfilled.
    @param [in]  a    Vector a, of type v64uint16.
    @param [in]  sgn  Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @param [out] cmp  Result of: a > 0
    @returns          Result of: abs(a)
*/
INTRINSIC(v64uint16)
abs_gtz(v64uint16 a, bool sgn, unsigned long long &cmp) // dynamic sign
{
  return __builtin_aie4_vabs16_1024(a, (uint1_t)sgn, VABS_GTZ, cmp);
}

/**
    @brief Returns the lane-wise absolute value of a vector a of type v64uint16.
    @param [in] a    Vector a, of type v64uint16.
    @returns         Result of: abs(a)
*/
INTRINSIC(v64uint16)
abs(v64uint16 a) // static sign
{
  return a;
}

/**
    @brief Returns the lane-wise absolute value of a vector a of type v64uint16.
    @param [in] a    Vector a, of type v64uint16.
    @param [in] sgn  Sign flag indicating whether vector a is signed (1) or
   unsigned (0).
    @returns         Result of: abs(a)
*/
INTRINSIC(v64uint16)
abs(v64uint16 a, bool sgn) // dynamic sign
{
  unsigned long long cmp;
  return abs_gtz(a, sgn, cmp);
}

//! @}

// ------------------------------------------------------------
//! @defgroup intr_gpvectorop_cmp_v64uint16 cmp v64uint16
//!  Vector comparison intrinsics for datatype v64uint16
//! @ingroup intr_gpvectorop_cmp
//! @{
/**
    @brief Checks for which vector lanes a < b is fulfilled.
    @param [in] a    Vector a, of type v64uint16.
    @param [in] b    Vector b, of type v64uint16.
    @returns         Result of: a < b.
*/
INTRINSIC(unsigned long long)
lt(v64uint16 a, v64uint16 b) // static sign
{
  unsigned long long cmp;
  __builtin_aie4_vadd16_1024(a, b, __SIGN_UNSIGNED, VLT, FP32_PAR_ORDER, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a >= b is fulfilled.
    @param [in] a    Vector a, of type v64uint16.
    @param [in] b    Vector b, of type v64uint16.
    @returns         Result of: a >= b.
*/
INTRINSIC(unsigned long long)
ge(v64uint16 a, v64uint16 b) // static sign
{
  unsigned long long cmp;
  __builtin_aie4_vadd16_1024(a, b, __SIGN_UNSIGNED, VGE, FP32_PAR_ORDER, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a <= b is fulfilled.
    @param [in] a    Vector a, of type v64uint16.
    @param [in] b    Vector b, of type v64uint16.
    @returns         Result of: a <= b.
*/
INTRINSIC(unsigned long long) le(v64uint16 a, v64uint16 b) { return ge(b, a); }

/**
    @brief Checks for which vector lanes a > b is fulfilled.
    @param [in] a    Vector a, of type v64uint16.
    @param [in] b    Vector b, of type v64uint16.
    @returns         Result of: a > b.
*/
INTRINSIC(unsigned long long) gt(v64uint16 a, v64uint16 b) { return lt(b, a); }

/**
    @brief Checks for which vector lanes a < b is fulfilled.
    @param [in] a    Vector a, of type v64uint16.
    @param [in] b    Vector b, of type v64uint16.
    @param [in] sgn  Sign flag indicating whether vectors a and b are signed (1)
   or unsigned (0).
    @returns         Result of: a < b.
*/
INTRINSIC(unsigned long long)
lt(v64uint16 a, v64uint16 b, bool sgn) // dynamic sign
{
  unsigned long long cmp;
  __builtin_aie4_vadd16_1024(a, b, (uint1_t)sgn, VLT, FP32_PAR_ORDER, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a >= b is fulfilled.
    @param [in] a    Vector a, of type v64uint16.
    @param [in] b    Vector b, of type v64uint16.
    @param [in] sgn  Sign flag indicating whether vectors a and b are signed (1)
   or unsigned (0).
    @returns         Result of: a >= b.
*/
INTRINSIC(unsigned long long)
ge(v64uint16 a, v64uint16 b, bool sgn) // dynamic sign
{
  unsigned long long cmp;
  __builtin_aie4_vadd16_1024(a, b, (uint1_t)sgn, VGE, FP32_PAR_ORDER, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a <= b is fulfilled.
    @param [in] a    Vector a, of type v64uint16.
    @param [in] b    Vector b, of type v64uint16.
    @param [in] sgn  Sign flag indicating whether vectors a and b are signed (1)
   or unsigned (0).
    @returns         Result of: a <= b.
*/
INTRINSIC(unsigned long long) le(v64uint16 a, v64uint16 b, bool sgn) {
  return ge(b, a, sgn);
}
/**
    @brief Checks for which vector lanes a > b is fulfilled.
    @param [in] a    Vector a, of type v64uint16.
    @param [in] b    Vector b, of type v64uint16.
    @param [in] sgn  Sign flag indicating whether vectors a and b are signed (1)
   or unsigned (0).
    @returns         Result of: a > b.
*/
INTRINSIC(unsigned long long) gt(v64uint16 a, v64uint16 b, bool sgn) {
  return lt(b, a, sgn);
}

/**
    @brief Checks for which vector lanes a < 0 is fulfilled.
    @param [in] a    Vector a, of type v64uint16.
    @returns         Result of: a < 0.
*/
INTRINSIC(unsigned long long)
ltz(v64uint16 a) // static sign
{
  unsigned long long cmp;
  bneg_ltz(a, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a < 0 is fulfilled.
    @param [in] a    Vector a, of type v64uint16.
    @param [in] sgn  Sign flag indicating whether vectors a and b are signed (1)
   or unsigned (0).
    @returns         Result of: a < 0.
*/
INTRINSIC(unsigned long long)
ltz(v64uint16 a, bool sgn) // dynamic sign
{
  unsigned long long cmp;
  bneg_ltz(a, sgn, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a > 0 is fulfilled.
    @param [in] a    Vector a, of type v64uint16.
    @returns         Result of: a > 0.
*/
INTRINSIC(unsigned long long)
gtz(v64uint16 a) // static sign
{
  unsigned long long cmp;
  abs_gtz(a, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a > 0 is fulfilled.
    @param [in] a    Vector a, of type v64uint16.
    @param [in] sgn  Sign flag indicating whether vectors a and b are signed (1)
   or unsigned (0).
    @returns         Result of: a > 0.
*/
INTRINSIC(unsigned long long)
gtz(v64uint16 a, bool sgn) // dynamic sign
{
  unsigned long long cmp;
  abs_gtz(a, sgn, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a == 0 is fulfilled.
    @param [in] a    Vector a, of type v64uint16.
    @returns         Result of: a == 0.
*/
INTRINSIC(unsigned long long) eqz(v64uint16 a) {
  unsigned long long cmp;
  __builtin_aie4_vabs16_1024(a, __SIGN_SIGNED, VEQZ, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a == b is fulfilled.
    @param [in] a    Vector a, of type v64uint16.
    @param [in] b    Vector b, of type v64uint16.
    @returns         Result of: a == b.
*/
INTRINSIC(unsigned long long) eq(v64uint16 a, v64uint16 b) {
  return eqz(sub(a, b));
}

/**
    @brief Checks for which vector lanes a != b is fulfilled.
    @param [in] a    Vector a, of type v64uint16.
    @param [in] b    Vector b, of type v64uint16.
    @returns         Result of: a != b.
*/
INTRINSIC(unsigned long long) ne(v64uint16 a, v64uint16 b) {
  return eq(a, b) ^ 0xffffffffffffffffLL;
}
//! @}

// ------------------------------------------------------------
//! @defgroup intr_gpvectorop_sel_v64uint16 select v64uint16
//!  Vector selection intrinsics for datatype v64uint16
//! @ingroup intr_gpvectorop_sel
//! @{
/**
    @brief Performs lane wise selection between vectors a and b. If a bit of
   *sel* if zero the lane of vector a is selected, else the lane of vector b is
   selected.
    @param [in] a    Vector a, of type v64uint16.
    @param [in] b    Vector b, of type v64uint16.
    @param [in] sel  Selection condition.
    @returns         Result of the selection.
*/
INTRINSIC(v64uint16) sel(v64uint16 a, v64uint16 b, unsigned long long sel) {
  return __builtin_aie4_vadd16_mask_1024(a, b, __SIGN_UNSIGNED, VSEL, sel,
                                         FP32_PAR_ORDER);
}

//! @}
// ------------------------------------------------------------

//! @}

//! @}
// ------------------------------------------------------------

//! @defgroup intr_gpvectorop_add_v32int32 add/sub v32int32
//!  Vector add/sub and related intrinsics for datatype v32int32
//! @ingroup intr_gpvectorop_add
//! @{
/**
    @brief Performs an addition operation (a+b) between a vector a of type
   v32int32 and a vector b of type v32int32.
    @param [in] a    Vector a, of type v32int32.
    @param [in] b    Vector b, of type v32int32.
    @returns         Result of addition, of type v32int32.
*/
INTRINSIC(v32int32) add(v32int32 a, v32int32 b) { return (a + b); }
/**
    @brief Performs a subtraction operation (a-b) between a vector a of type
   v32int32 and a vector b of type v32int32.
    @param [in] a    Vector a, of type v32int32.
    @param [in] b    Vector b, of type v32int32.
    @returns         Result of subtraction, of type v32int32.
*/
INTRINSIC(v32int32) sub(v32int32 a, v32int32 b) { return (a - b); }

/**
    @brief Performs vector addition or subtraction. Selection of operation is
   given by *as*. If a bit of *as* is zero an addition is performed on the
   corresponding lane, else a subtraction is performed.
    @param [in] a    Vector a, of type v32int32.
    @param [in] b    Vector b, of type v32int32.
    @param [in] as   Selects if addition or subtraction of lane is performed.
    @returns         Result of operation addition or subtraction operation, of
   type v32int32.
*/
INTRINSIC(v32int32) addsub(v32int32 a, v32int32 b, unsigned int as) {
  return __builtin_aie4_vadd32_mask_1024(a, b, __SIGN_UNSIGNED, VADDSUB, as,
                                         FP32_PAR_ORDER);
}

/**
    @brief Negates vector a and returns the result. Also checks for which vector
   lanes a >= b is fulfilled.
    @param [in]  a    Vector a, of type v32int32.
    @param [out] cmp  Result of: a > 0.
    @returns          Result of negation.
*/
INTRINSIC(v32int32) neg_gtz(v32int32 a, unsigned int &cmp) {
  return __builtin_aie4_vabs32_1024(a, __SIGN_SIGNED, VNEG_GTZ, cmp);
}
/**
    @brief Negates vector a and returns the result.
    @param [in] a    Vector a, of type v32int32.
    @returns         Result of negation.
*/
INTRINSIC(v32int32) neg(v32int32 a) {
  unsigned int cmp;
  return __builtin_aie4_vabs32_1024(a, __SIGN_SIGNED, VNEG_GTZ, cmp);
}
//! @}

//! @defgroup intr_gpvectorop_max_v32int32 min/max v32int32
//!  Vector min/max and combined intrinsics for datatype v32int32
//! @ingroup intr_gpvectorop_max
//! @{

// ------------------------------------------------------------

/**
    @brief Computes the subtraction operation among two vectors of type
   v32int32. Also performs lane-wise a < b operation.
    @param [in]  a    Vector a, of type v32int32.
    @param [in]  b    Vector b, of type v32int32.
    @param [out] cmp  Result of < operation.
    @returns          Result of subtraction, of type v32int32.
*/
INTRINSIC(v32int32)
sub_lt(v32int32 a, v32int32 b, unsigned int &cmp) // static sign
{
  return __builtin_aie4_vadd32_1024(a, b, __SIGN_SIGNED, VSUB_LT,
                                    FP32_PAR_ORDER, cmp);
}
/**
    @brief Computes the subtraction operation among two vectors of type
   v32int32. Also performs lane-wise a < b operation.
    @param [in]  a    Vector a, of type v32int32.
    @param [in]  b    Vector b, of type v32int32.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @param [out] cmp  Result of < operation.
    @returns          Result of subtraction, of type v32int32.
*/
INTRINSIC(v32int32)
sub_lt(v32int32 a, v32int32 b, bool sgn, unsigned int &cmp) // dynamic sign
{
  return __builtin_aie4_vadd32_1024(a, b, (uint1_t)sgn, VSUB_LT, FP32_PAR_ORDER,
                                    cmp);
}

/**
    @brief Computes the subtraction operation among two vectors of type
   v32int32. Also performs lane-wise a >= b operation.
    @param [in]  a    Vector a, of type v32int32.
    @param [in]  b    Vector b, of type v32int32.
    @param [out] cmp  Result of >= operation.
    @returns          Result of subtraction, of type v32int32.
*/
INTRINSIC(v32int32)
sub_ge(v32int32 a, v32int32 b, unsigned int &cmp) // static sign
{
  return __builtin_aie4_vadd32_1024(a, b, __SIGN_SIGNED, VSUB_GE,
                                    FP32_PAR_ORDER, cmp);
}
/**
    @brief Computes the subtraction operation among two vectors of type
   v32int32. Also performs lane-wise a >= b operation.
    @param [in]  a    Vector a, of type v32int32.
    @param [in]  b    Vector b, of type v32int32.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @param [out] cmp  Result of >= operation.
    @returns          Result of subtraction, of type v32int32.
*/
INTRINSIC(v32int32)
sub_ge(v32int32 a, v32int32 b, bool sgn, unsigned int &cmp) // dynamic sign
{
  return __builtin_aie4_vadd32_1024(a, b, (uint1_t)sgn, VSUB_GE, FP32_PAR_ORDER,
                                    cmp);
}

/**
    @brief Computes the maxdiff operation among two vectors of type v32int32.
   Also performs lane-wise a < b operation.
    @param [in]  a    Vector a, of type v32int32.
    @param [in]  b    Vector b, of type v32int32.
    @param [out] cmp  Result of < operation.
    @returns          Result of maxdiff, of type v32int32.
*/
INTRINSIC(v32int32)
maxdiff_lt(v32int32 a, v32int32 b, unsigned int &cmp) // static sign
{
  return __builtin_aie4_vadd32_1024(a, b, __SIGN_SIGNED, VMAXDIFF_LT,
                                    FP32_PAR_ORDER, cmp);
}
/**
    @brief Computes the maxdiff operation among two vectors of type v32int32.
   Also performs lane-wise a < b operation.
    @param [in]  a    Vector a, of type v32int32.
    @param [in]  b    Vector b, of type v32int32.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @param [out] cmp  Result of < operation.
    @returns          Result of maxdiff, of type v32int32.
*/
INTRINSIC(v32int32)
maxdiff_lt(v32int32 a, v32int32 b, bool sgn, unsigned int &cmp) // dynamic sign
{
  return __builtin_aie4_vadd32_1024(a, b, (uint1_t)sgn, VMAXDIFF_LT,
                                    FP32_PAR_ORDER, cmp);
}

/**
    @brief Computes the maxdiff operation among two vectors of type v32int32.
    @param [in]  a           Vector a, of type v32int32.
    @param [in]  b           Vector b, of type v32int32.
    @returns                 Result of maxdiff, of type v32int32.
*/
INTRINSIC(v32int32)
maxdiff(v32int32 a, v32int32 b) // static sign
{
  unsigned int cmp;
  return maxdiff_lt(a, b, cmp);
}
/**
    @brief Computes the maxdiff operation among two vectors of type v32int32.
    @param [in]  a    Vector a, of type v32int32.
    @param [in]  b    Vector b, of type v32int32.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @returns          Result of maxdiff, of type v32int32.
*/
INTRINSIC(v32int32)
maxdiff(v32int32 a, v32int32 b, bool sgn) // dynamic sign
{
  unsigned int cmp;
  return maxdiff_lt(a, b, sgn, cmp);
}

/**
    @brief Computes the minimum operation among two vectors of type v32int32.
   Also performs lane-wise a >= b operation.
    @param [in]  a    Vector a, of type v32int32.
    @param [in]  b    Vector b, of type v32int32.
    @param [out] cmp  Result of >= operation.
    @returns          Result of minimum, of type v32int32.
*/
INTRINSIC(v32int32)
min_ge(v32int32 a, v32int32 b, unsigned int &cmp) // static sign
{
  return __builtin_aie4_vadd32_1024(a, b, __SIGN_SIGNED, VMIN_GE,
                                    FP32_PAR_ORDER, cmp);
}
/**
    @brief Computes the minimum operation among two vectors of type v32int32.
   Also performs lane-wise a >= b operation.
    @param [in]  a    Vector a, of type v32int32.
    @param [in]  b    Vector b, of type v32int32.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @param [out] cmp  Result of >= operation.
    @returns          Result of minimum, of type v32int32.
*/
INTRINSIC(v32int32)
min_ge(v32int32 a, v32int32 b, bool sgn, unsigned int &cmp) // dynamic sign
{
  return __builtin_aie4_vadd32_1024(a, b, (uint1_t)sgn, VMIN_GE, FP32_PAR_ORDER,
                                    cmp);
}

/**
    @brief Computes the minimum operation among two vectors of type v32int32.
    @param [in]  a           Vector a, of type v32int32.
    @param [in]  b           Vector b, of type v32int32.
    @returns                 Result of minimum, of type v32int32.
*/
INTRINSIC(v32int32)
min(v32int32 a, v32int32 b) // static sign
{
  unsigned int cmp;
  return min_ge(a, b, cmp);
}
/**
    @brief Computes the minimum operation among two vectors of type v32int32.
    @param [in]  a    Vector a, of type v32int32.
    @param [in]  b    Vector b, of type v32int32.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @returns          Result of minimum, of type v32int32.
*/
INTRINSIC(v32int32)
min(v32int32 a, v32int32 b, bool sgn) // dynamic sign
{
  unsigned int cmp;
  return min_ge(a, b, sgn, cmp);
}

/**
    @brief Computes the maximum operation among two vectors of type v32int32.
   Also performs lane-wise a < b operation.
    @param [in]  a    Vector a, of type v32int32.
    @param [in]  b    Vector b, of type v32int32.
    @param [out] cmp  Result of < operation.
    @returns          Result of maximum, of type v32int32.
*/
INTRINSIC(v32int32)
max_lt(v32int32 a, v32int32 b, unsigned int &cmp) // static sign
{
  return __builtin_aie4_vadd32_1024(a, b, __SIGN_SIGNED, VMAX_LT,
                                    FP32_PAR_ORDER, cmp);
}
/**
    @brief Computes the maximum operation among two vectors of type v32int32.
   Also performs lane-wise a < b operation.
    @param [in]  a    Vector a, of type v32int32.
    @param [in]  b    Vector b, of type v32int32.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @param [out] cmp  Result of < operation.
    @returns          Result of maximum, of type v32int32.
*/
INTRINSIC(v32int32)
max_lt(v32int32 a, v32int32 b, bool sgn, unsigned int &cmp) // dynamic sign
{
  return __builtin_aie4_vadd32_1024(a, b, (uint1_t)sgn, VMAX_LT, FP32_PAR_ORDER,
                                    cmp);
}

/**
    @brief Computes the maximum operation among two vectors of type v32int32.
    @param [in]  a           Vector a, of type v32int32.
    @param [in]  b           Vector b, of type v32int32.
    @returns                 Result of maximum, of type v32int32.
*/
INTRINSIC(v32int32)
max(v32int32 a, v32int32 b) // static sign
{
  unsigned int cmp;
  return max_lt(a, b, cmp);
}
/**
    @brief Computes the maximum operation among two vectors of type v32int32.
    @param [in]  a    Vector a, of type v32int32.
    @param [in]  b    Vector b, of type v32int32.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @returns          Result of maximum, of type v32int32.
*/
INTRINSIC(v32int32)
max(v32int32 a, v32int32 b, bool sgn) // dynamic sign
{
  unsigned int cmp;
  return max_lt(a, b, sgn, cmp);
}

//! @}

//! @defgroup intr_gpvectorop_logic_v32int32 bitwise v32int32
//!  Vector bitwise operations for datatype v32int32
//! @ingroup intr_gpvectorop_logic

// ------------------------------------------------------------
//! @{

/**
    @brief Performs a bitwise AND operation between a vector a of type v32int32
   and a vector b of type v32int32.
    @param [in] a    Vector a, of type v32int32.
    @param [in] b    Vector b, of type v32int32.
    @returns         Result of bitwise AND operation, of type v32int32.
*/
INTRINSIC(v32int32) band(v32int32 a, v32int32 b) { return a & b; }

/**
    @brief Performs a bitwise OR operation between a vector a of type v32int32
   and a vector b of type v32int32.
    @param [in] a    Vector a, of type v32int32.
    @param [in] b    Vector b, of type v32int32.
    @returns         Result of bitwise OR operation, of type v32int32.
*/
INTRINSIC(v32int32) bor(v32int32 a, v32int32 b) { return a | b; }

/**
    @brief Performs a bitwise XOR operation between a vector a of type v32int32
   and a vector b of type v32int32.
    @param [in] a    Vector a, of type v32int32.
    @param [in] b    Vector b, of type v32int32.
    @returns         Result of bitwise XOR operation, of type v32int32.
*/
INTRINSIC(v32int32) bxor(v32int32 a, v32int32 b) { return a ^ b; }

/**
    @brief Performs bitwise negation of a vector a of type v32int32. Also checks
   for which vector lanes (a < 0) is fulfilled.
    @param [in]  a    Vector a, of type v32int32.
    @param [out] cmp  Result of: a < 0.
    @returns          Result of bitwise negation
*/
INTRINSIC(v32int32)
bneg_ltz(v32int32 a, unsigned int &cmp) // static sign
{
  v32int32 r = __builtin_aie4_vabs32_1024(a, __SIGN_SIGNED, VBNEG_LTZ, cmp);
  return r;
}

/**
    @brief Performs bitwise negation. Also checks for which vector lanes (a < 0)
   is fulfilled.
    @param [in]  a    Vector a, of type v32int32.
    @param [in]  sgn  Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @param [out] cmp  Result of: a < 0.
    @returns          Result of bitwise negation.
*/
INTRINSIC(v32int32)
bneg_ltz(v32int32 a, bool sgn, unsigned int &cmp) // dynamic sign
{
  v32int32 r = __builtin_aie4_vabs32_1024(a, __SIGN_SIGNED, VBNEG_LTZ, cmp);
  unsigned int zero_mask{};
  cmp = sgn ? cmp : zero_mask;
  return r;
}

/**
    @brief Performs bitwise negation of a vector a of type v32int32.
    @param a    Vector a, of type v32int32.
    @returns    Result of operation bitwise negation.
*/
INTRINSIC(v32int32) bneg(v32int32 a) {
  unsigned int cmp;
  v32int32 r = bneg_ltz(a, cmp);
  return r;
}

///! @defgroup intr_gpvectorop_abs_v32int32 abs v32int32
//!  Vector absolute value intrinsics for datatype v32int32
//! @ingroup intr_gpvectorop_abs

// ------------------------------------------------------------
//! @{
/**
    @brief Returns the lane-wise absolute value of a vector a of type v32int32.
   Also checks for which vector lanes (a > 0) is fulfilled.
    @param [in]  a    Vector a, of type v32int32.
    @param [out] cmp  Result of: a > 0
    @returns          Result of: abs(a)
*/
INTRINSIC(v32int32)
abs_gtz(v32int32 a, unsigned int &cmp) // static sign
{
  return __builtin_aie4_vabs32_1024(a, __SIGN_SIGNED, VABS_GTZ, cmp);
}

/**
    @brief Returns the lane-wise absolute value of a vector a of type v32int32.
   Also checks for which vector lanes (a > 0) is fulfilled.
    @param [in]  a    Vector a, of type v32int32.
    @param [in]  sgn  Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @param [out] cmp  Result of: a > 0
    @returns          Result of: abs(a)
*/
INTRINSIC(v32int32)
abs_gtz(v32int32 a, bool sgn, unsigned int &cmp) // dynamic sign
{
  return __builtin_aie4_vabs32_1024(a, (uint1_t)sgn, VABS_GTZ, cmp);
}

/**
    @brief Returns the lane-wise absolute value of a vector a of type v32int32.
    @param [in] a    Vector a, of type v32int32.
    @returns         Result of: abs(a)
*/
INTRINSIC(v32int32)
abs(v32int32 a) // static sign
{
  unsigned int cmp;
  return abs_gtz(a, cmp);
}

/**
    @brief Returns the lane-wise absolute value of a vector a of type v32int32.
    @param [in] a    Vector a, of type v32int32.
    @param [in] sgn  Sign flag indicating whether vector a is signed (1) or
   unsigned (0).
    @returns         Result of: abs(a)
*/
INTRINSIC(v32int32)
abs(v32int32 a, bool sgn) // dynamic sign
{
  unsigned int cmp;
  return abs_gtz(a, sgn, cmp);
}

//! @}

// ------------------------------------------------------------
//! @defgroup intr_gpvectorop_cmp_v32int32 cmp v32int32
//!  Vector comparison intrinsics for datatype v32int32
//! @ingroup intr_gpvectorop_cmp
//! @{
/**
    @brief Checks for which vector lanes a < b is fulfilled.
    @param [in] a    Vector a, of type v32int32.
    @param [in] b    Vector b, of type v32int32.
    @returns         Result of: a < b.
*/
INTRINSIC(unsigned int)
lt(v32int32 a, v32int32 b) // static sign
{
  unsigned int cmp;
  __builtin_aie4_vadd32_1024(a, b, __SIGN_SIGNED, VLT, FP32_PAR_ORDER, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a >= b is fulfilled.
    @param [in] a    Vector a, of type v32int32.
    @param [in] b    Vector b, of type v32int32.
    @returns         Result of: a >= b.
*/
INTRINSIC(unsigned int)
ge(v32int32 a, v32int32 b) // static sign
{
  unsigned int cmp;
  __builtin_aie4_vadd32_1024(a, b, __SIGN_SIGNED, VGE, FP32_PAR_ORDER, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a <= b is fulfilled.
    @param [in] a    Vector a, of type v32int32.
    @param [in] b    Vector b, of type v32int32.
    @returns         Result of: a <= b.
*/
INTRINSIC(unsigned int) le(v32int32 a, v32int32 b) { return ge(b, a); }

/**
    @brief Checks for which vector lanes a > b is fulfilled.
    @param [in] a    Vector a, of type v32int32.
    @param [in] b    Vector b, of type v32int32.
    @returns         Result of: a > b.
*/
INTRINSIC(unsigned int) gt(v32int32 a, v32int32 b) { return lt(b, a); }

/**
    @brief Checks for which vector lanes a < b is fulfilled.
    @param [in] a    Vector a, of type v32int32.
    @param [in] b    Vector b, of type v32int32.
    @param [in] sgn  Sign flag indicating whether vectors a and b are signed (1)
   or unsigned (0).
    @returns         Result of: a < b.
*/
INTRINSIC(unsigned int)
lt(v32int32 a, v32int32 b, bool sgn) // dynamic sign
{
  unsigned int cmp;
  __builtin_aie4_vadd32_1024(a, b, (uint1_t)sgn, VLT, FP32_PAR_ORDER, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a >= b is fulfilled.
    @param [in] a    Vector a, of type v32int32.
    @param [in] b    Vector b, of type v32int32.
    @param [in] sgn  Sign flag indicating whether vectors a and b are signed (1)
   or unsigned (0).
    @returns         Result of: a >= b.
*/
INTRINSIC(unsigned int)
ge(v32int32 a, v32int32 b, bool sgn) // dynamic sign
{
  unsigned int cmp;
  __builtin_aie4_vadd32_1024(a, b, (uint1_t)sgn, VGE, FP32_PAR_ORDER, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a <= b is fulfilled.
    @param [in] a    Vector a, of type v32int32.
    @param [in] b    Vector b, of type v32int32.
    @param [in] sgn  Sign flag indicating whether vectors a and b are signed (1)
   or unsigned (0).
    @returns         Result of: a <= b.
*/
INTRINSIC(unsigned int) le(v32int32 a, v32int32 b, bool sgn) {
  return ge(b, a, sgn);
}
/**
    @brief Checks for which vector lanes a > b is fulfilled.
    @param [in] a    Vector a, of type v32int32.
    @param [in] b    Vector b, of type v32int32.
    @param [in] sgn  Sign flag indicating whether vectors a and b are signed (1)
   or unsigned (0).
    @returns         Result of: a > b.
*/
INTRINSIC(unsigned int) gt(v32int32 a, v32int32 b, bool sgn) {
  return lt(b, a, sgn);
}

/**
    @brief Checks for which vector lanes a < 0 is fulfilled.
    @param [in] a    Vector a, of type v32int32.
    @returns         Result of: a < 0.
*/
INTRINSIC(unsigned int)
ltz(v32int32 a) // static sign
{
  unsigned int cmp;
  bneg_ltz(a, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a < 0 is fulfilled.
    @param [in] a    Vector a, of type v32int32.
    @param [in] sgn  Sign flag indicating whether vectors a and b are signed (1)
   or unsigned (0).
    @returns         Result of: a < 0.
*/
INTRINSIC(unsigned int)
ltz(v32int32 a, bool sgn) // dynamic sign
{
  unsigned int cmp;
  bneg_ltz(a, sgn, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a > 0 is fulfilled.
    @param [in] a    Vector a, of type v32int32.
    @returns         Result of: a > 0.
*/
INTRINSIC(unsigned int)
gtz(v32int32 a) // static sign
{
  unsigned int cmp;
  abs_gtz(a, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a > 0 is fulfilled.
    @param [in] a    Vector a, of type v32int32.
    @param [in] sgn  Sign flag indicating whether vectors a and b are signed (1)
   or unsigned (0).
    @returns         Result of: a > 0.
*/
INTRINSIC(unsigned int)
gtz(v32int32 a, bool sgn) // dynamic sign
{
  unsigned int cmp;
  abs_gtz(a, sgn, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a == 0 is fulfilled.
    @param [in] a    Vector a, of type v32int32.
    @returns         Result of: a == 0.
*/
INTRINSIC(unsigned int) eqz(v32int32 a) {
  unsigned int cmp;
  __builtin_aie4_vabs32_1024(a, __SIGN_SIGNED, VEQZ, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a == b is fulfilled.
    @param [in] a    Vector a, of type v32int32.
    @param [in] b    Vector b, of type v32int32.
    @returns         Result of: a == b.
*/
INTRINSIC(unsigned int) eq(v32int32 a, v32int32 b) { return eqz(sub(a, b)); }

/**
    @brief Checks for which vector lanes a != b is fulfilled.
    @param [in] a    Vector a, of type v32int32.
    @param [in] b    Vector b, of type v32int32.
    @returns         Result of: a != b.
*/
INTRINSIC(unsigned int) ne(v32int32 a, v32int32 b) {
  return eq(a, b) ^ 0xffffffff;
}
//! @}

// ------------------------------------------------------------
//! @defgroup intr_gpvectorop_sel_v32int32 select v32int32
//!  Vector selection intrinsics for datatype v32int32
//! @ingroup intr_gpvectorop_sel
//! @{
/**
    @brief Performs lane wise selection between vectors a and b. If a bit of
   *sel* if zero the lane of vector a is selected, else the lane of vector b is
   selected.
    @param [in] a    Vector a, of type v32int32.
    @param [in] b    Vector b, of type v32int32.
    @param [in] sel  Selection condition.
    @returns         Result of the selection.
*/
INTRINSIC(v32int32) sel(v32int32 a, v32int32 b, unsigned int sel) {
  return __builtin_aie4_vadd32_mask_1024(a, b, __SIGN_UNSIGNED, VSEL, sel,
                                         FP32_PAR_ORDER);
}

//! @}
// ------------------------------------------------------------

//! @defgroup intr_gpvectorop_add_v32uint32 add/sub v32uint32
//!  Vector add/sub and related intrinsics for datatype v32uint32
//! @ingroup intr_gpvectorop_add
//! @{
/**
    @brief Performs an addition operation (a+b) between a vector a of type
   v32uint32 and a vector b of type v32uint32.
    @param [in] a    Vector a, of type v32uint32.
    @param [in] b    Vector b, of type v32uint32.
    @returns         Result of addition, of type v32uint32.
*/
INTRINSIC(v32uint32) add(v32uint32 a, v32uint32 b) { return (a + b); }
/**
    @brief Performs a subtraction operation (a-b) between a vector a of type
   v32uint32 and a vector b of type v32uint32.
    @param [in] a    Vector a, of type v32uint32.
    @param [in] b    Vector b, of type v32uint32.
    @returns         Result of subtraction, of type v32uint32.
*/
INTRINSIC(v32uint32) sub(v32uint32 a, v32uint32 b) { return (a - b); }

/**
    @brief Performs vector addition or subtraction. Selection of operation is
   given by *as*. If a bit of *as* is zero an addition is performed on the
   corresponding lane, else a subtraction is performed.
    @param [in] a    Vector a, of type v32uint32.
    @param [in] b    Vector b, of type v32uint32.
    @param [in] as   Selects if addition or subtraction of lane is performed.
    @returns         Result of operation addition or subtraction operation, of
   type v32uint32.
*/
INTRINSIC(v32uint32) addsub(v32uint32 a, v32uint32 b, unsigned int as) {
  return __builtin_aie4_vadd32_mask_1024(a, b, __SIGN_UNSIGNED, VADDSUB, as,
                                         FP32_PAR_ORDER);
}

/**
    @brief Negates vector a and returns the result. Also checks for which vector
   lanes a >= b is fulfilled.
    @param [in]  a    Vector a, of type v32uint32.
    @param [out] cmp  Result of: a > 0.
    @returns          Result of negation.
*/
INTRINSIC(v32uint32) neg_gtz(v32uint32 a, unsigned int &cmp) {
  return __builtin_aie4_vabs32_1024(a, __SIGN_SIGNED, VNEG_GTZ, cmp);
}
/**
    @brief Negates vector a and returns the result.
    @param [in] a    Vector a, of type v32uint32.
    @returns         Result of negation.
*/
INTRINSIC(v32uint32) neg(v32uint32 a) {
  unsigned int cmp;
  return __builtin_aie4_vabs32_1024(a, __SIGN_SIGNED, VNEG_GTZ, cmp);
}
//! @}

//! @defgroup intr_gpvectorop_max_v32uint32 min/max v32uint32
//!  Vector min/max and combined intrinsics for datatype v32uint32
//! @ingroup intr_gpvectorop_max
//! @{

// ------------------------------------------------------------

/**
    @brief Computes the subtraction operation among two vectors of type
   v32uint32. Also performs lane-wise a < b operation.
    @param [in]  a    Vector a, of type v32uint32.
    @param [in]  b    Vector b, of type v32uint32.
    @param [out] cmp  Result of < operation.
    @returns          Result of subtraction, of type v32uint32.
*/
INTRINSIC(v32uint32)
sub_lt(v32uint32 a, v32uint32 b, unsigned int &cmp) // static sign
{
  return __builtin_aie4_vadd32_1024(a, b, __SIGN_UNSIGNED, VSUB_LT,
                                    FP32_PAR_ORDER, cmp);
}
/**
    @brief Computes the subtraction operation among two vectors of type
   v32uint32. Also performs lane-wise a < b operation.
    @param [in]  a    Vector a, of type v32uint32.
    @param [in]  b    Vector b, of type v32uint32.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @param [out] cmp  Result of < operation.
    @returns          Result of subtraction, of type v32uint32.
*/
INTRINSIC(v32uint32)
sub_lt(v32uint32 a, v32uint32 b, bool sgn, unsigned int &cmp) // dynamic sign
{
  return __builtin_aie4_vadd32_1024(a, b, (uint1_t)sgn, VSUB_LT, FP32_PAR_ORDER,
                                    cmp);
}

/**
    @brief Computes the subtraction operation among two vectors of type
   v32uint32. Also performs lane-wise a >= b operation.
    @param [in]  a    Vector a, of type v32uint32.
    @param [in]  b    Vector b, of type v32uint32.
    @param [out] cmp  Result of >= operation.
    @returns          Result of subtraction, of type v32uint32.
*/
INTRINSIC(v32uint32)
sub_ge(v32uint32 a, v32uint32 b, unsigned int &cmp) // static sign
{
  return __builtin_aie4_vadd32_1024(a, b, __SIGN_UNSIGNED, VSUB_GE,
                                    FP32_PAR_ORDER, cmp);
}
/**
    @brief Computes the subtraction operation among two vectors of type
   v32uint32. Also performs lane-wise a >= b operation.
    @param [in]  a    Vector a, of type v32uint32.
    @param [in]  b    Vector b, of type v32uint32.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @param [out] cmp  Result of >= operation.
    @returns          Result of subtraction, of type v32uint32.
*/
INTRINSIC(v32uint32)
sub_ge(v32uint32 a, v32uint32 b, bool sgn, unsigned int &cmp) // dynamic sign
{
  return __builtin_aie4_vadd32_1024(a, b, (uint1_t)sgn, VSUB_GE, FP32_PAR_ORDER,
                                    cmp);
}

/**
    @brief Computes the maxdiff operation among two vectors of type v32uint32.
   Also performs lane-wise a < b operation.
    @param [in]  a    Vector a, of type v32uint32.
    @param [in]  b    Vector b, of type v32uint32.
    @param [out] cmp  Result of < operation.
    @returns          Result of maxdiff, of type v32uint32.
*/
INTRINSIC(v32uint32)
maxdiff_lt(v32uint32 a, v32uint32 b, unsigned int &cmp) // static sign
{
  return __builtin_aie4_vadd32_1024(a, b, __SIGN_UNSIGNED, VMAXDIFF_LT,
                                    FP32_PAR_ORDER, cmp);
}
/**
    @brief Computes the maxdiff operation among two vectors of type v32uint32.
   Also performs lane-wise a < b operation.
    @param [in]  a    Vector a, of type v32uint32.
    @param [in]  b    Vector b, of type v32uint32.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @param [out] cmp  Result of < operation.
    @returns          Result of maxdiff, of type v32uint32.
*/
INTRINSIC(v32uint32)
maxdiff_lt(v32uint32 a, v32uint32 b, bool sgn,
           unsigned int &cmp) // dynamic sign
{
  return __builtin_aie4_vadd32_1024(a, b, (uint1_t)sgn, VMAXDIFF_LT,
                                    FP32_PAR_ORDER, cmp);
}

/**
    @brief Computes the maxdiff operation among two vectors of type v32uint32.
    @param [in]  a           Vector a, of type v32uint32.
    @param [in]  b           Vector b, of type v32uint32.
    @returns                 Result of maxdiff, of type v32uint32.
*/
INTRINSIC(v32uint32)
maxdiff(v32uint32 a, v32uint32 b) // static sign
{
  unsigned int cmp;
  return maxdiff_lt(a, b, cmp);
}
/**
    @brief Computes the maxdiff operation among two vectors of type v32uint32.
    @param [in]  a    Vector a, of type v32uint32.
    @param [in]  b    Vector b, of type v32uint32.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @returns          Result of maxdiff, of type v32uint32.
*/
INTRINSIC(v32uint32)
maxdiff(v32uint32 a, v32uint32 b, bool sgn) // dynamic sign
{
  unsigned int cmp;
  return maxdiff_lt(a, b, sgn, cmp);
}

/**
    @brief Computes the minimum operation among two vectors of type v32uint32.
   Also performs lane-wise a >= b operation.
    @param [in]  a    Vector a, of type v32uint32.
    @param [in]  b    Vector b, of type v32uint32.
    @param [out] cmp  Result of >= operation.
    @returns          Result of minimum, of type v32uint32.
*/
INTRINSIC(v32uint32)
min_ge(v32uint32 a, v32uint32 b, unsigned int &cmp) // static sign
{
  return __builtin_aie4_vadd32_1024(a, b, __SIGN_UNSIGNED, VMIN_GE,
                                    FP32_PAR_ORDER, cmp);
}
/**
    @brief Computes the minimum operation among two vectors of type v32uint32.
   Also performs lane-wise a >= b operation.
    @param [in]  a    Vector a, of type v32uint32.
    @param [in]  b    Vector b, of type v32uint32.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @param [out] cmp  Result of >= operation.
    @returns          Result of minimum, of type v32uint32.
*/
INTRINSIC(v32uint32)
min_ge(v32uint32 a, v32uint32 b, bool sgn, unsigned int &cmp) // dynamic sign
{
  return __builtin_aie4_vadd32_1024(a, b, (uint1_t)sgn, VMIN_GE, FP32_PAR_ORDER,
                                    cmp);
}

/**
    @brief Computes the minimum operation among two vectors of type v32uint32.
    @param [in]  a           Vector a, of type v32uint32.
    @param [in]  b           Vector b, of type v32uint32.
    @returns                 Result of minimum, of type v32uint32.
*/
INTRINSIC(v32uint32)
min(v32uint32 a, v32uint32 b) // static sign
{
  unsigned int cmp;
  return min_ge(a, b, cmp);
}
/**
    @brief Computes the minimum operation among two vectors of type v32uint32.
    @param [in]  a    Vector a, of type v32uint32.
    @param [in]  b    Vector b, of type v32uint32.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @returns          Result of minimum, of type v32uint32.
*/
INTRINSIC(v32uint32)
min(v32uint32 a, v32uint32 b, bool sgn) // dynamic sign
{
  unsigned int cmp;
  return min_ge(a, b, sgn, cmp);
}

/**
    @brief Computes the maximum operation among two vectors of type v32uint32.
   Also performs lane-wise a < b operation.
    @param [in]  a    Vector a, of type v32uint32.
    @param [in]  b    Vector b, of type v32uint32.
    @param [out] cmp  Result of < operation.
    @returns          Result of maximum, of type v32uint32.
*/
INTRINSIC(v32uint32)
max_lt(v32uint32 a, v32uint32 b, unsigned int &cmp) // static sign
{
  return __builtin_aie4_vadd32_1024(a, b, __SIGN_UNSIGNED, VMAX_LT,
                                    FP32_PAR_ORDER, cmp);
}
/**
    @brief Computes the maximum operation among two vectors of type v32uint32.
   Also performs lane-wise a < b operation.
    @param [in]  a    Vector a, of type v32uint32.
    @param [in]  b    Vector b, of type v32uint32.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @param [out] cmp  Result of < operation.
    @returns          Result of maximum, of type v32uint32.
*/
INTRINSIC(v32uint32)
max_lt(v32uint32 a, v32uint32 b, bool sgn, unsigned int &cmp) // dynamic sign
{
  return __builtin_aie4_vadd32_1024(a, b, (uint1_t)sgn, VMAX_LT, FP32_PAR_ORDER,
                                    cmp);
}

/**
    @brief Computes the maximum operation among two vectors of type v32uint32.
    @param [in]  a           Vector a, of type v32uint32.
    @param [in]  b           Vector b, of type v32uint32.
    @returns                 Result of maximum, of type v32uint32.
*/
INTRINSIC(v32uint32)
max(v32uint32 a, v32uint32 b) // static sign
{
  unsigned int cmp;
  return max_lt(a, b, cmp);
}
/**
    @brief Computes the maximum operation among two vectors of type v32uint32.
    @param [in]  a    Vector a, of type v32uint32.
    @param [in]  b    Vector b, of type v32uint32.
    @param [in] sgn   Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @returns          Result of maximum, of type v32uint32.
*/
INTRINSIC(v32uint32)
max(v32uint32 a, v32uint32 b, bool sgn) // dynamic sign
{
  unsigned int cmp;
  return max_lt(a, b, sgn, cmp);
}

//! @}

//! @defgroup intr_gpvectorop_logic_v32uint32 bitwise v32uint32
//!  Vector bitwise operations for datatype v32uint32
//! @ingroup intr_gpvectorop_logic

// ------------------------------------------------------------
//! @{

/**
    @brief Performs a bitwise AND operation between a vector a of type v32uint32
   and a vector b of type v32uint32.
    @param [in] a    Vector a, of type v32uint32.
    @param [in] b    Vector b, of type v32uint32.
    @returns         Result of bitwise AND operation, of type v32uint32.
*/
INTRINSIC(v32uint32) band(v32uint32 a, v32uint32 b) { return a & b; }

/**
    @brief Performs a bitwise OR operation between a vector a of type v32uint32
   and a vector b of type v32uint32.
    @param [in] a    Vector a, of type v32uint32.
    @param [in] b    Vector b, of type v32uint32.
    @returns         Result of bitwise OR operation, of type v32uint32.
*/
INTRINSIC(v32uint32) bor(v32uint32 a, v32uint32 b) { return a | b; }

/**
    @brief Performs a bitwise XOR operation between a vector a of type v32uint32
   and a vector b of type v32uint32.
    @param [in] a    Vector a, of type v32uint32.
    @param [in] b    Vector b, of type v32uint32.
    @returns         Result of bitwise XOR operation, of type v32uint32.
*/
INTRINSIC(v32uint32) bxor(v32uint32 a, v32uint32 b) { return a ^ b; }

/**
    @brief Performs bitwise negation of a vector a of type v32uint32. Also
   checks for which vector lanes (a < 0) is fulfilled.
    @param [in]  a    Vector a, of type v32uint32.
    @param [out] cmp  Result of: a < 0.
    @returns          Result of bitwise negation
    @note  Unsigned values never fulfill (a < 0), so cmp will always be set to
   0.
*/
INTRINSIC(v32uint32)
bneg_ltz(v32uint32 a, unsigned int &cmp) // static sign
{
  v32uint32 r = __builtin_aie4_vabs32_1024(a, __SIGN_SIGNED, VBNEG_LTZ, cmp);
  unsigned int zero_mask{};
  cmp = zero_mask;
  return r;
}

/**
    @brief Performs bitwise negation. Also checks for which vector lanes (a < 0)
   is fulfilled.
    @param [in]  a    Vector a, of type v32uint32.
    @param [in]  sgn  Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @param [out] cmp  Result of: a < 0.
    @returns          Result of bitwise negation.
*/
INTRINSIC(v32uint32)
bneg_ltz(v32uint32 a, bool sgn, unsigned int &cmp) // dynamic sign
{
  v32uint32 r = __builtin_aie4_vabs32_1024(a, __SIGN_SIGNED, VBNEG_LTZ, cmp);
  unsigned int zero_mask{};
  cmp = sgn ? cmp : zero_mask;
  return r;
}

/**
    @brief Performs bitwise negation of a vector a of type v32uint32.
    @param a    Vector a, of type v32uint32.
    @returns    Result of operation bitwise negation.
*/
INTRINSIC(v32uint32) bneg(v32uint32 a) {
  unsigned int cmp;
  v32uint32 r = bneg_ltz(a, cmp);
  return r;
}

///! @defgroup intr_gpvectorop_abs_v32uint32 abs v32uint32
//!  Vector absolute value intrinsics for datatype v32uint32
//! @ingroup intr_gpvectorop_abs

// ------------------------------------------------------------
//! @{
/**
    @brief Returns the lane-wise absolute value of a vector a of type v32uint32.
   Also checks for which vector lanes (a > 0) is fulfilled.
    @param [in]  a    Vector a, of type v32uint32.
    @param [out] cmp  Result of: a > 0
    @returns          Result of: abs(a)
*/
INTRINSIC(v32uint32)
abs_gtz(v32uint32 a, unsigned int &cmp) // static sign
{
  return __builtin_aie4_vabs32_1024(a, __SIGN_UNSIGNED, VABS_GTZ, cmp);
}

/**
    @brief Returns the lane-wise absolute value of a vector a of type v32uint32.
   Also checks for which vector lanes (a > 0) is fulfilled.
    @param [in]  a    Vector a, of type v32uint32.
    @param [in]  sgn  Sign flag indicating whether vectors a and b are signed
   (1) or unsigned (0).
    @param [out] cmp  Result of: a > 0
    @returns          Result of: abs(a)
*/
INTRINSIC(v32uint32)
abs_gtz(v32uint32 a, bool sgn, unsigned int &cmp) // dynamic sign
{
  return __builtin_aie4_vabs32_1024(a, (uint1_t)sgn, VABS_GTZ, cmp);
}

/**
    @brief Returns the lane-wise absolute value of a vector a of type v32uint32.
    @param [in] a    Vector a, of type v32uint32.
    @returns         Result of: abs(a)
*/
INTRINSIC(v32uint32)
abs(v32uint32 a) // static sign
{
  return a;
}

/**
    @brief Returns the lane-wise absolute value of a vector a of type v32uint32.
    @param [in] a    Vector a, of type v32uint32.
    @param [in] sgn  Sign flag indicating whether vector a is signed (1) or
   unsigned (0).
    @returns         Result of: abs(a)
*/
INTRINSIC(v32uint32)
abs(v32uint32 a, bool sgn) // dynamic sign
{
  unsigned int cmp;
  return abs_gtz(a, sgn, cmp);
}

//! @}

// ------------------------------------------------------------
//! @defgroup intr_gpvectorop_cmp_v32uint32 cmp v32uint32
//!  Vector comparison intrinsics for datatype v32uint32
//! @ingroup intr_gpvectorop_cmp
//! @{
/**
    @brief Checks for which vector lanes a < b is fulfilled.
    @param [in] a    Vector a, of type v32uint32.
    @param [in] b    Vector b, of type v32uint32.
    @returns         Result of: a < b.
*/
INTRINSIC(unsigned int)
lt(v32uint32 a, v32uint32 b) // static sign
{
  unsigned int cmp;
  __builtin_aie4_vadd32_1024(a, b, __SIGN_UNSIGNED, VLT, FP32_PAR_ORDER, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a >= b is fulfilled.
    @param [in] a    Vector a, of type v32uint32.
    @param [in] b    Vector b, of type v32uint32.
    @returns         Result of: a >= b.
*/
INTRINSIC(unsigned int)
ge(v32uint32 a, v32uint32 b) // static sign
{
  unsigned int cmp;
  __builtin_aie4_vadd32_1024(a, b, __SIGN_UNSIGNED, VGE, FP32_PAR_ORDER, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a <= b is fulfilled.
    @param [in] a    Vector a, of type v32uint32.
    @param [in] b    Vector b, of type v32uint32.
    @returns         Result of: a <= b.
*/
INTRINSIC(unsigned int) le(v32uint32 a, v32uint32 b) { return ge(b, a); }

/**
    @brief Checks for which vector lanes a > b is fulfilled.
    @param [in] a    Vector a, of type v32uint32.
    @param [in] b    Vector b, of type v32uint32.
    @returns         Result of: a > b.
*/
INTRINSIC(unsigned int) gt(v32uint32 a, v32uint32 b) { return lt(b, a); }

/**
    @brief Checks for which vector lanes a < b is fulfilled.
    @param [in] a    Vector a, of type v32uint32.
    @param [in] b    Vector b, of type v32uint32.
    @param [in] sgn  Sign flag indicating whether vectors a and b are signed (1)
   or unsigned (0).
    @returns         Result of: a < b.
*/
INTRINSIC(unsigned int)
lt(v32uint32 a, v32uint32 b, bool sgn) // dynamic sign
{
  unsigned int cmp;
  __builtin_aie4_vadd32_1024(a, b, (uint1_t)sgn, VLT, FP32_PAR_ORDER, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a >= b is fulfilled.
    @param [in] a    Vector a, of type v32uint32.
    @param [in] b    Vector b, of type v32uint32.
    @param [in] sgn  Sign flag indicating whether vectors a and b are signed (1)
   or unsigned (0).
    @returns         Result of: a >= b.
*/
INTRINSIC(unsigned int)
ge(v32uint32 a, v32uint32 b, bool sgn) // dynamic sign
{
  unsigned int cmp;
  __builtin_aie4_vadd32_1024(a, b, (uint1_t)sgn, VGE, FP32_PAR_ORDER, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a <= b is fulfilled.
    @param [in] a    Vector a, of type v32uint32.
    @param [in] b    Vector b, of type v32uint32.
    @param [in] sgn  Sign flag indicating whether vectors a and b are signed (1)
   or unsigned (0).
    @returns         Result of: a <= b.
*/
INTRINSIC(unsigned int) le(v32uint32 a, v32uint32 b, bool sgn) {
  return ge(b, a, sgn);
}
/**
    @brief Checks for which vector lanes a > b is fulfilled.
    @param [in] a    Vector a, of type v32uint32.
    @param [in] b    Vector b, of type v32uint32.
    @param [in] sgn  Sign flag indicating whether vectors a and b are signed (1)
   or unsigned (0).
    @returns         Result of: a > b.
*/
INTRINSIC(unsigned int) gt(v32uint32 a, v32uint32 b, bool sgn) {
  return lt(b, a, sgn);
}

/**
    @brief Checks for which vector lanes a < 0 is fulfilled.
    @param [in] a    Vector a, of type v32uint32.
    @returns         Result of: a < 0.
*/
INTRINSIC(unsigned int)
ltz(v32uint32 a) // static sign
{
  unsigned int cmp;
  bneg_ltz(a, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a < 0 is fulfilled.
    @param [in] a    Vector a, of type v32uint32.
    @param [in] sgn  Sign flag indicating whether vectors a and b are signed (1)
   or unsigned (0).
    @returns         Result of: a < 0.
*/
INTRINSIC(unsigned int)
ltz(v32uint32 a, bool sgn) // dynamic sign
{
  unsigned int cmp;
  bneg_ltz(a, sgn, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a > 0 is fulfilled.
    @param [in] a    Vector a, of type v32uint32.
    @returns         Result of: a > 0.
*/
INTRINSIC(unsigned int)
gtz(v32uint32 a) // static sign
{
  unsigned int cmp;
  abs_gtz(a, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a > 0 is fulfilled.
    @param [in] a    Vector a, of type v32uint32.
    @param [in] sgn  Sign flag indicating whether vectors a and b are signed (1)
   or unsigned (0).
    @returns         Result of: a > 0.
*/
INTRINSIC(unsigned int)
gtz(v32uint32 a, bool sgn) // dynamic sign
{
  unsigned int cmp;
  abs_gtz(a, sgn, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a == 0 is fulfilled.
    @param [in] a    Vector a, of type v32uint32.
    @returns         Result of: a == 0.
*/
INTRINSIC(unsigned int) eqz(v32uint32 a) {
  unsigned int cmp;
  __builtin_aie4_vabs32_1024(a, __SIGN_SIGNED, VEQZ, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a == b is fulfilled.
    @param [in] a    Vector a, of type v32uint32.
    @param [in] b    Vector b, of type v32uint32.
    @returns         Result of: a == b.
*/
INTRINSIC(unsigned int) eq(v32uint32 a, v32uint32 b) { return eqz(sub(a, b)); }

/**
    @brief Checks for which vector lanes a != b is fulfilled.
    @param [in] a    Vector a, of type v32uint32.
    @param [in] b    Vector b, of type v32uint32.
    @returns         Result of: a != b.
*/
INTRINSIC(unsigned int) ne(v32uint32 a, v32uint32 b) {
  return eq(a, b) ^ 0xffffffff;
}
//! @}

// ------------------------------------------------------------
//! @defgroup intr_gpvectorop_sel_v32uint32 select v32uint32
//!  Vector selection intrinsics for datatype v32uint32
//! @ingroup intr_gpvectorop_sel
//! @{
/**
    @brief Performs lane wise selection between vectors a and b. If a bit of
   *sel* if zero the lane of vector a is selected, else the lane of vector b is
   selected.
    @param [in] a    Vector a, of type v32uint32.
    @param [in] b    Vector b, of type v32uint32.
    @param [in] sel  Selection condition.
    @returns         Result of the selection.
*/
INTRINSIC(v32uint32) sel(v32uint32 a, v32uint32 b, unsigned int sel) {
  return __builtin_aie4_vadd32_mask_1024(a, b, __SIGN_UNSIGNED, VSEL, sel,
                                         FP32_PAR_ORDER);
}

//! @}
// ------------------------------------------------------------

//! @defgroup intr_gpvectorop_max_v64bfloat16 min/max v64bfloat16
//!  Vector min/max and combined intrinsics for datatype v64bfloat16
//! @ingroup intr_gpvectorop_max
//! @{

// ------------------------------------------------------------

/**
    @brief Computes the minimum operation among two vectors of type v64bfloat16.
   Also performs lane-wise a >= b operation.
    @param [in]  a           Vector a, of type v64bfloat16.
    @param [in]  b           Vector b, of type v64bfloat16.
    @param [in]  fp_order    Floating point ordering: FP32_PAR_ORDER (IEEE order
   where +0 = -0) or FP32_TOT_ORDER (total order where +0 > -0).
    @param [out] cmp         Result of >= operation.
    @returns                 Result of minimum, of type v64bfloat16.
*/
INTRINSIC(v64bfloat16)
min_ge(v64bfloat16 a, v64bfloat16 b, uint1_t fp_order,
       unsigned long long &cmp) // static sign
{
  return __builtin_aie4_vaddbfloat16_1024(a, b, __SIGN_SIGNED, VMIN_GE_BF16,
                                          fp_order, cmp);
}
/**
    @brief Computes the minimum operation among two vectors of type v64bfloat16.
   Also performs lane-wise a >= b operation.
    @param [in]  a    Vector a, of type v64bfloat16.
    @param [in]  b    Vector b, of type v64bfloat16.
    @param [out] cmp  Result of >= operation.
    @returns          Result of minimum, of type v64bfloat16.
*/
INTRINSIC(v64bfloat16)
min_ge(v64bfloat16 a, v64bfloat16 b, unsigned long long &cmp) {
  return min_ge(a, b, FP32_PAR_ORDER, cmp);
}

/**
    @brief Computes the minimum operation among two vectors of type v64bfloat16.
    @param [in]  a           Vector a, of type v64bfloat16.
    @param [in]  b           Vector b, of type v64bfloat16.
    @param [in]  fp_order    Floating point ordering: FP32_PAR_ORDER (IEEE order
   where +0 = -0) or FP32_TOT_ORDER (total order where +0 > -0).
    @returns                 Result of minimum.
*/
INTRINSIC(v64bfloat16)
min(v64bfloat16 a, v64bfloat16 b, uint1_t fp_order) // static sign
{
  unsigned long long cmp;
  return min_ge(a, b, fp_order, cmp);
}
/**
    @brief Computes the minimum operation among two vectors of type v64bfloat16.
    @param [in]  a           Vector a, of type v64bfloat16.
    @param [in]  b           Vector b, of type v64bfloat16.
    @returns                 Result of minimum, of type v64bfloat16.
*/
INTRINSIC(v64bfloat16) min(v64bfloat16 a, v64bfloat16 b) {
  return min(a, b, FP32_PAR_ORDER);
}

/**
    @brief Computes the maximum operation among two vectors of type v64bfloat16.
   Also performs lane-wise a < b operation.
    @param [in]  a           Vector a, of type v64bfloat16.
    @param [in]  b           Vector b, of type v64bfloat16.
    @param [in]  fp_order    Floating point ordering: FP32_PAR_ORDER (IEEE order
   where +0 = -0) or FP32_TOT_ORDER (total order where +0 > -0).
    @param [out] cmp         Result of < operation.
    @returns                 Result of maximum, of type v64bfloat16.
*/
INTRINSIC(v64bfloat16)
max_lt(v64bfloat16 a, v64bfloat16 b, uint1_t fp_order,
       unsigned long long &cmp) // static sign
{
  return __builtin_aie4_vaddbfloat16_1024(a, b, __SIGN_SIGNED, VMAX_LT_BF16,
                                          fp_order, cmp);
}
/**
    @brief Computes the maximum operation among two vectors of type v64bfloat16.
   Also performs lane-wise a < b operation.
    @param [in]  a    Vector a, of type v64bfloat16.
    @param [in]  b    Vector b, of type v64bfloat16.
    @param [out] cmp  Result of < operation.
    @returns          Result of maximum, of type v64bfloat16.
*/
INTRINSIC(v64bfloat16)
max_lt(v64bfloat16 a, v64bfloat16 b, unsigned long long &cmp) {
  return max_lt(a, b, FP32_PAR_ORDER, cmp);
}

/**
    @brief Computes the maximum operation among two vectors of type v64bfloat16.
    @param [in]  a           Vector a, of type v64bfloat16.
    @param [in]  b           Vector b, of type v64bfloat16.
    @param [in]  fp_order    Floating point ordering: FP32_PAR_ORDER (IEEE order
   where +0 = -0) or FP32_TOT_ORDER (total order where +0 > -0).
    @returns                 Result of maximum.
*/
INTRINSIC(v64bfloat16)
max(v64bfloat16 a, v64bfloat16 b, uint1_t fp_order) // static sign
{
  unsigned long long cmp;
  return max_lt(a, b, fp_order, cmp);
}
/**
    @brief Computes the maximum operation among two vectors of type v64bfloat16.
    @param [in]  a           Vector a, of type v64bfloat16.
    @param [in]  b           Vector b, of type v64bfloat16.
    @returns                 Result of maximum, of type v64bfloat16.
*/
INTRINSIC(v64bfloat16) max(v64bfloat16 a, v64bfloat16 b) {
  return max(a, b, FP32_PAR_ORDER);
}

//! @}

//! @defgroup intr_gpvectorop_logic_v64bfloat16 bitwise v64bfloat16
//!  Vector bitwise operations for datatype v64bfloat16
//! @ingroup intr_gpvectorop_logic

// ------------------------------------------------------------
//! @{

/**
    @brief Performs a bitwise AND operation between a vector a of type
   v64bfloat16 and a vector b of type v64bfloat16.
    @param [in] a    Vector a, of type v64bfloat16.
    @param [in] b    Vector b, of type v64bfloat16.
    @returns         Result of bitwise AND operation, of type v64bfloat16.
*/
INTRINSIC(v64bfloat16) band(v64bfloat16 a, v64bfloat16 b) {
  return __builtin_bit_cast(v32int32, __builtin_bit_cast(v32int32, a) &
                                          __builtin_bit_cast(v32int32, b));
}

/**
    @brief Performs a bitwise OR operation between a vector a of type
   v64bfloat16 and a vector b of type v64bfloat16.
    @param [in] a    Vector a, of type v64bfloat16.
    @param [in] b    Vector b, of type v64bfloat16.
    @returns         Result of bitwise OR operation, of type v64bfloat16.
*/
INTRINSIC(v64bfloat16) bor(v64bfloat16 a, v64bfloat16 b) {
  return __builtin_bit_cast(v32int32, __builtin_bit_cast(v32int32, a) |
                                          __builtin_bit_cast(v32int32, b));
}

/**
    @brief Performs a bitwise XOR operation between a vector a of type
   v64bfloat16 and a vector b of type v64bfloat16.
    @param [in] a    Vector a, of type v64bfloat16.
    @param [in] b    Vector b, of type v64bfloat16.
    @returns         Result of bitwise XOR operation, of type v64bfloat16.
*/
INTRINSIC(v64bfloat16) bxor(v64bfloat16 a, v64bfloat16 b) {
  return __builtin_bit_cast(v32int32, __builtin_bit_cast(v32int32, a) ^
                                          __builtin_bit_cast(v32int32, b));
}

/**
    @brief Performs a bitwise negation operation of a vector a of type
   v64bfloat16.
    @param [in] a    Vector a, of type v64bfloat16.
    @returns         Result of operation bitwise negation.
*/
INTRINSIC(v64bfloat16) bneg(v64bfloat16 a) {
  unsigned long long cmp;
  return (v64bfloat16)bneg_ltz((v64int16)a, cmp);
}

///! @defgroup intr_gpvectorop_abs_v64bfloat16 abs v64bfloat16
//!  Vector absolute value intrinsics for datatype v64bfloat16
//! @ingroup intr_gpvectorop_abs

// ------------------------------------------------------------
//! @{
/**
    @brief Returns the lane-wise absolute value of a vector a of type
   v64bfloat16.
    @param [in] a    Vector a, of type v64bfloat16.
    @returns         Result of: abs(a)
*/
INTRINSIC(v64bfloat16) abs(v64bfloat16 a) {
  return band(a, (v64bfloat16)broadcast_to_v64uint16(0x7fff));
}
//! @}

// ------------------------------------------------------------
//! @defgroup intr_gpvectorop_cmp_v64bfloat16 cmp v64bfloat16
//!  Vector comparison intrinsics for datatype v64bfloat16
//! @ingroup intr_gpvectorop_cmp
//! @{
/**
    @brief Checks for which vector lanes a < b is fulfilled.
    @param [in] a         Vector a, of type v64bfloat16.
    @param [in] b         Vector b, of type v64bfloat16.
    @param [in] fp_order  Floating point ordering: FP32_PAR_ORDER (IEEE order
   where +0 = -0) or FP32_TOT_ORDER (total order where +0 > -0).
    @returns              Result of: a < b.
*/
INTRINSIC(unsigned long long)
lt(v64bfloat16 a, v64bfloat16 b, uint1_t fp_order) // static sign
{
  unsigned long long cmp;
  __builtin_aie4_vaddbfloat16_1024(a, b, __SIGN_SIGNED, VLT_BF16, fp_order,
                                   cmp);
  return cmp;
}
/**
    @brief Checks for which vector lanes a < b is fulfilled, using
   FP32_PAR_ORDER (IEEE order where +0 = -0) as default value.
    @param [in] a    Vector a, of type v64bfloat16.
    @param [in] b    Vector b, of type v64bfloat16.
    @returns         Result of: a < b.
*/
INTRINSIC(unsigned long long) lt(v64bfloat16 a, v64bfloat16 b) {
  return lt(a, b, FP32_PAR_ORDER);
}

/**
    @brief Checks for which vector lanes a >= b is fulfilled.
    @param [in] a         Vector a, of type v64bfloat16.
    @param [in] b         Vector b, of type v64bfloat16.
    @param [in] fp_order  Floating point ordering: FP32_PAR_ORDER (IEEE order
   where +0 = -0) or FP32_TOT_ORDER (total order where +0 > -0).
    @returns              Result of: a >= b.
*/
INTRINSIC(unsigned long long)
ge(v64bfloat16 a, v64bfloat16 b, uint1_t fp_order) // static sign
{
  unsigned long long cmp;
  __builtin_aie4_vaddbfloat16_1024(a, b, __SIGN_SIGNED, VGE_BF16, fp_order,
                                   cmp);
  return cmp;
}
/**
    @brief Checks for which vector lanes a >= b is fulfilled, using
   FP32_PAR_ORDER (IEEE order where +0 = -0) as default value.
    @param [in] a    Vector a, of type v64bfloat16.
    @param [in] b    Vector b, of type v64bfloat16.
    @returns         Result of: a >= b.
*/
INTRINSIC(unsigned long long) ge(v64bfloat16 a, v64bfloat16 b) {
  return ge(a, b, FP32_PAR_ORDER);
}

/**
    @brief Checks for which vector lanes a <= b is fulfilled.
    @param [in] a    Vector a, of type v64bfloat16.
    @param [in] b    Vector b, of type v64bfloat16.
    @param fp_order  Floating point ordering: FP32_PAR_ORDER (IEEE order where
   +0 = -0) or FP32_TOT_ORDER (total order where +0 > -0).
    @returns         Result of: a <= b.
*/
INTRINSIC(unsigned long long)
le(v64bfloat16 a, v64bfloat16 b, uint1_t fp_order) {
  return ge(b, a, fp_order);
}
/**
    @brief Checks for which vector lanes a <= b is fulfilled, using
   FP32_PAR_ORDER (IEEE order where +0 = -0) as default value.
    @param [in] a    Vector a, of type v64bfloat16.
    @param [in] b    Vector b, of type v64bfloat16.
    @returns         Result of: a <= b.
*/
INTRINSIC(unsigned long long) le(v64bfloat16 a, v64bfloat16 b) {
  return le(a, b, FP32_PAR_ORDER);
}

/**
    @brief Checks for which vector lanes a > b is fulfilled.
    @param [in] a         Vector a, of type v64bfloat16.
    @param [in] b         Vector b, of type v64bfloat16.
    @param [in] fp_order  Floating point ordering: FP32_PAR_ORDER (IEEE order
   where +0 = -0) or FP32_TOT_ORDER (total order where +0 > -0).
    @returns              Result of: a > b.
*/
INTRINSIC(unsigned long long)
gt(v64bfloat16 a, v64bfloat16 b, uint1_t fp_order) {
  return lt(b, a, fp_order);
}
/**
    @brief Checks for which vector lanes a > b is fulfilled, using
   FP32_PAR_ORDER (IEEE order where +0 = -0) as default value.
    @param [in] a    Vector a, of type v64bfloat16.
    @param [in] b    Vector b, of type v64bfloat16.
    @returns         Result of: a > b.
*/
INTRINSIC(unsigned long long) gt(v64bfloat16 a, v64bfloat16 b) {
  return gt(a, b, FP32_PAR_ORDER);
}

/**
    @brief Checks for which vector lanes a < 0 is fulfilled.
    @param [in] a    Vector a, of type v64bfloat16.
    @returns         Result of: a < 0.
*/
INTRINSIC(unsigned long long) ltz(v64bfloat16 a) {
  return lt(a, (v64bfloat16)broadcast_to_v64uint16(0x8000u),
            FP32_TOT_ORDER); // a < -0.0f
}

/**
    @brief Checks for which vector lanes a > 0 is fulfilled.
    @param [in] a    Vector a, of type v64bfloat16.
    @returns         Result of: a > 0.
*/
INTRINSIC(unsigned long long) gtz(v64bfloat16 a) {
  return gt(a, (v64bfloat16)broadcast_to_v64uint16(0x0000),
            FP32_TOT_ORDER); // a > +0.0f;
}

/**
    @brief Checks for which vector lanes a == 0 is fulfilled.
    @param [in] a    Vector a, of type v64bfloat16.
    @returns         Result of: a == 0.
*/
INTRINSIC(unsigned long long) eqz(v64bfloat16 a) {
  unsigned long long cmp;
  __builtin_aie4_vabs16_1024(abs(a), __SIGN_SIGNED, VEQZ, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a == b is fulfilled.
    @param [in] a         Vector a, of type v64bfloat16.
    @param [in] b         Vector b, of type v64bfloat16.
    @param [in] fp_order  Floating point ordering: FP32_PAR_ORDER (IEEE order
   where +0 = -0) or FP32_TOT_ORDER (total order where +0 > -0).
    @returns              Result of: a == b.
*/
INTRINSIC(unsigned long long)
eq(v64bfloat16 a, v64bfloat16 b, uint1_t fp_order) {
  return le(a, b, fp_order) & ge(a, b, fp_order);
}

/**
    @brief Checks for which vector lanes a == b is fulfilled, using
   FP32_PAR_ORDER (IEEE order where +0 = -0) as default value.
    @param [in] a    Vector a, of type v64bfloat16.
    @param [in] b    Vector b, of type v64bfloat16.
    @returns         Result of: a == b.
*/
INTRINSIC(unsigned long long) eq(v64bfloat16 a, v64bfloat16 b) {
  return eq(a, b, FP32_PAR_ORDER);
}

/**
    @brief Checks for which vector lanes a != b is fulfilled.
    @param [in] a         Vector a, of type v64bfloat16.
    @param [in] b         Vector b, of type v64bfloat16.
    @param [in] fp_order  Floating point ordering: FP32_PAR_ORDER (IEEE order
   where +0 = -0) or FP32_TOT_ORDER (total order where +0 > -0).
    @returns              Result of: a != b.
*/
INTRINSIC(unsigned long long)
ne(v64bfloat16 a, v64bfloat16 b, uint1_t fp_order) {
  return lt(a, b, fp_order) | gt(a, b, fp_order);
}

/**
    @brief Checks for which vector lanes a != b is fulfilled, using
   FP32_PAR_ORDER (IEEE order where +0 = -0) as default value.
    @param [in] a    Vector a, of type v64bfloat16.
    @param [in] b    Vector b, of type v64bfloat16.
    @returns         Result of: a != b.
*/
INTRINSIC(unsigned long long) ne(v64bfloat16 a, v64bfloat16 b) {
  return ne(a, b, FP32_PAR_ORDER);
}

//! @}

// ------------------------------------------------------------
//! @defgroup intr_gpvectorop_sel_v64bfloat16 select v64bfloat16
//!  Vector selection intrinsics for datatype v64bfloat16
//! @ingroup intr_gpvectorop_sel
//! @{
/**
    @brief Performs lane wise selection between vectors a and b. If a bit of
   *sel* if zero the lane of vector a is selected, else the lane of vector b is
   selected.
    @param [in] a    Vector a, of type v64bfloat16.
    @param [in] b    Vector b, of type v64bfloat16.
    @param [in] sel  Selection condition.
    @returns         Result of the selection.
*/
INTRINSIC(v64bfloat16)
sel(v64bfloat16 a, v64bfloat16 b, unsigned long long sel) {
  return __builtin_aie4_vadd16_mask_1024(a, b, __SIGN_UNSIGNED, VSEL, sel,
                                         FP32_PAR_ORDER);
}

//! @}
// ------------------------------------------------------------

//! @defgroup intr_gpvectorop_max_v64float16 min/max v64float16
//!  Vector min/max and combined intrinsics for datatype v64float16
//! @ingroup intr_gpvectorop_max
//! @{

// ------------------------------------------------------------

/**
    @brief Computes the minimum operation among two vectors of type v64float16.
   Also performs lane-wise a >= b operation.
    @param [in]  a           Vector a, of type v64float16.
    @param [in]  b           Vector b, of type v64float16.
    @param [in]  fp_order    Floating point ordering: FP32_PAR_ORDER (IEEE order
   where +0 = -0) or FP32_TOT_ORDER (total order where +0 > -0).
    @param [out] cmp         Result of >= operation.
    @returns                 Result of minimum, of type v64float16.
*/
INTRINSIC(v64float16)
min_ge(v64float16 a, v64float16 b, uint1_t fp_order,
       unsigned long long &cmp) // static sign
{
  return __builtin_aie4_vaddfloat16_1024(a, b, __SIGN_SIGNED, VMIN_GE_FP16,
                                         fp_order, cmp);
}
/**
    @brief Computes the minimum operation among two vectors of type v64float16.
   Also performs lane-wise a >= b operation.
    @param [in]  a    Vector a, of type v64float16.
    @param [in]  b    Vector b, of type v64float16.
    @param [out] cmp  Result of >= operation.
    @returns          Result of minimum, of type v64float16.
*/
INTRINSIC(v64float16)
min_ge(v64float16 a, v64float16 b, unsigned long long &cmp) {
  return min_ge(a, b, FP32_PAR_ORDER, cmp);
}

/**
    @brief Computes the minimum operation among two vectors of type v64float16.
    @param [in]  a           Vector a, of type v64float16.
    @param [in]  b           Vector b, of type v64float16.
    @param [in]  fp_order    Floating point ordering: FP32_PAR_ORDER (IEEE order
   where +0 = -0) or FP32_TOT_ORDER (total order where +0 > -0).
    @returns                 Result of minimum.
*/
INTRINSIC(v64float16)
min(v64float16 a, v64float16 b, uint1_t fp_order) // static sign
{
  unsigned long long cmp;
  return min_ge(a, b, fp_order, cmp);
}
/**
    @brief Computes the minimum operation among two vectors of type v64float16.
    @param [in]  a           Vector a, of type v64float16.
    @param [in]  b           Vector b, of type v64float16.
    @returns                 Result of minimum, of type v64float16.
*/
INTRINSIC(v64float16) min(v64float16 a, v64float16 b) {
  return min(a, b, FP32_PAR_ORDER);
}

/**
    @brief Computes the maximum operation among two vectors of type v64float16.
   Also performs lane-wise a < b operation.
    @param [in]  a           Vector a, of type v64float16.
    @param [in]  b           Vector b, of type v64float16.
    @param [in]  fp_order    Floating point ordering: FP32_PAR_ORDER (IEEE order
   where +0 = -0) or FP32_TOT_ORDER (total order where +0 > -0).
    @param [out] cmp         Result of < operation.
    @returns                 Result of maximum, of type v64float16.
*/
INTRINSIC(v64float16)
max_lt(v64float16 a, v64float16 b, uint1_t fp_order,
       unsigned long long &cmp) // static sign
{
  return __builtin_aie4_vaddfloat16_1024(a, b, __SIGN_SIGNED, VMAX_LT_FP16,
                                         fp_order, cmp);
}
/**
    @brief Computes the maximum operation among two vectors of type v64float16.
   Also performs lane-wise a < b operation.
    @param [in]  a    Vector a, of type v64float16.
    @param [in]  b    Vector b, of type v64float16.
    @param [out] cmp  Result of < operation.
    @returns          Result of maximum, of type v64float16.
*/
INTRINSIC(v64float16)
max_lt(v64float16 a, v64float16 b, unsigned long long &cmp) {
  return max_lt(a, b, FP32_PAR_ORDER, cmp);
}

/**
    @brief Computes the maximum operation among two vectors of type v64float16.
    @param [in]  a           Vector a, of type v64float16.
    @param [in]  b           Vector b, of type v64float16.
    @param [in]  fp_order    Floating point ordering: FP32_PAR_ORDER (IEEE order
   where +0 = -0) or FP32_TOT_ORDER (total order where +0 > -0).
    @returns                 Result of maximum.
*/
INTRINSIC(v64float16)
max(v64float16 a, v64float16 b, uint1_t fp_order) // static sign
{
  unsigned long long cmp;
  return max_lt(a, b, fp_order, cmp);
}
/**
    @brief Computes the maximum operation among two vectors of type v64float16.
    @param [in]  a           Vector a, of type v64float16.
    @param [in]  b           Vector b, of type v64float16.
    @returns                 Result of maximum, of type v64float16.
*/
INTRINSIC(v64float16) max(v64float16 a, v64float16 b) {
  return max(a, b, FP32_PAR_ORDER);
}

//! @}

//! @defgroup intr_gpvectorop_logic_v64float16 bitwise v64float16
//!  Vector bitwise operations for datatype v64float16
//! @ingroup intr_gpvectorop_logic

// ------------------------------------------------------------
//! @{

/**
    @brief Performs a bitwise AND operation between a vector a of type
   v64float16 and a vector b of type v64float16.
    @param [in] a    Vector a, of type v64float16.
    @param [in] b    Vector b, of type v64float16.
    @returns         Result of bitwise AND operation, of type v64float16.
*/
INTRINSIC(v64float16) band(v64float16 a, v64float16 b) {
  return __builtin_bit_cast(v32int32, __builtin_bit_cast(v32int32, a) &
                                          __builtin_bit_cast(v32int32, b));
}

/**
    @brief Performs a bitwise OR operation between a vector a of type v64float16
   and a vector b of type v64float16.
    @param [in] a    Vector a, of type v64float16.
    @param [in] b    Vector b, of type v64float16.
    @returns         Result of bitwise OR operation, of type v64float16.
*/
INTRINSIC(v64float16) bor(v64float16 a, v64float16 b) {
  return __builtin_bit_cast(v32int32, __builtin_bit_cast(v32int32, a) |
                                          __builtin_bit_cast(v32int32, b));
}

/**
    @brief Performs a bitwise XOR operation between a vector a of type
   v64float16 and a vector b of type v64float16.
    @param [in] a    Vector a, of type v64float16.
    @param [in] b    Vector b, of type v64float16.
    @returns         Result of bitwise XOR operation, of type v64float16.
*/
INTRINSIC(v64float16) bxor(v64float16 a, v64float16 b) {
  return __builtin_bit_cast(v32int32, __builtin_bit_cast(v32int32, a) ^
                                          __builtin_bit_cast(v32int32, b));
}

/**
    @brief Performs a bitwise negation operation of a vector a of type
   v64float16.
    @param [in] a    Vector a, of type v64float16.
    @returns         Result of operation bitwise negation.
*/
INTRINSIC(v64float16) bneg(v64float16 a) {
  unsigned long long cmp;
  return (v64float16)bneg_ltz((v64int16)a, cmp);
}

///! @defgroup intr_gpvectorop_abs_v64float16 abs v64float16
//!  Vector absolute value intrinsics for datatype v64float16
//! @ingroup intr_gpvectorop_abs

// ------------------------------------------------------------
//! @{
/**
    @brief Returns the lane-wise absolute value of a vector a of type
   v64float16.
    @param [in] a    Vector a, of type v64float16.
    @returns         Result of: abs(a)
*/
INTRINSIC(v64float16) abs(v64float16 a) {
  return band(a, (v64float16)broadcast_to_v64uint16(0x7fff));
}
//! @}

// ------------------------------------------------------------
//! @defgroup intr_gpvectorop_cmp_v64float16 cmp v64float16
//!  Vector comparison intrinsics for datatype v64float16
//! @ingroup intr_gpvectorop_cmp
//! @{
/**
    @brief Checks for which vector lanes a < b is fulfilled.
    @param [in] a         Vector a, of type v64float16.
    @param [in] b         Vector b, of type v64float16.
    @param [in] fp_order  Floating point ordering: FP32_PAR_ORDER (IEEE order
   where +0 = -0) or FP32_TOT_ORDER (total order where +0 > -0).
    @returns              Result of: a < b.
*/
INTRINSIC(unsigned long long)
lt(v64float16 a, v64float16 b, uint1_t fp_order) // static sign
{
  unsigned long long cmp;
  __builtin_aie4_vaddfloat16_1024(a, b, __SIGN_SIGNED, VLT_FP16, fp_order, cmp);
  return cmp;
}
/**
    @brief Checks for which vector lanes a < b is fulfilled, using
   FP32_PAR_ORDER (IEEE order where +0 = -0) as default value.
    @param [in] a    Vector a, of type v64float16.
    @param [in] b    Vector b, of type v64float16.
    @returns         Result of: a < b.
*/
INTRINSIC(unsigned long long) lt(v64float16 a, v64float16 b) {
  return lt(a, b, FP32_PAR_ORDER);
}

/**
    @brief Checks for which vector lanes a >= b is fulfilled.
    @param [in] a         Vector a, of type v64float16.
    @param [in] b         Vector b, of type v64float16.
    @param [in] fp_order  Floating point ordering: FP32_PAR_ORDER (IEEE order
   where +0 = -0) or FP32_TOT_ORDER (total order where +0 > -0).
    @returns              Result of: a >= b.
*/
INTRINSIC(unsigned long long)
ge(v64float16 a, v64float16 b, uint1_t fp_order) // static sign
{
  unsigned long long cmp;
  __builtin_aie4_vaddfloat16_1024(a, b, __SIGN_SIGNED, VGE_FP16, fp_order, cmp);
  return cmp;
}
/**
    @brief Checks for which vector lanes a >= b is fulfilled, using
   FP32_PAR_ORDER (IEEE order where +0 = -0) as default value.
    @param [in] a    Vector a, of type v64float16.
    @param [in] b    Vector b, of type v64float16.
    @returns         Result of: a >= b.
*/
INTRINSIC(unsigned long long) ge(v64float16 a, v64float16 b) {
  return ge(a, b, FP32_PAR_ORDER);
}

/**
    @brief Checks for which vector lanes a <= b is fulfilled.
    @param [in] a    Vector a, of type v64float16.
    @param [in] b    Vector b, of type v64float16.
    @param fp_order  Floating point ordering: FP32_PAR_ORDER (IEEE order where
   +0 = -0) or FP32_TOT_ORDER (total order where +0 > -0).
    @returns         Result of: a <= b.
*/
INTRINSIC(unsigned long long) le(v64float16 a, v64float16 b, uint1_t fp_order) {
  return ge(b, a, fp_order);
}
/**
    @brief Checks for which vector lanes a <= b is fulfilled, using
   FP32_PAR_ORDER (IEEE order where +0 = -0) as default value.
    @param [in] a    Vector a, of type v64float16.
    @param [in] b    Vector b, of type v64float16.
    @returns         Result of: a <= b.
*/
INTRINSIC(unsigned long long) le(v64float16 a, v64float16 b) {
  return le(a, b, FP32_PAR_ORDER);
}

/**
    @brief Checks for which vector lanes a > b is fulfilled.
    @param [in] a         Vector a, of type v64float16.
    @param [in] b         Vector b, of type v64float16.
    @param [in] fp_order  Floating point ordering: FP32_PAR_ORDER (IEEE order
   where +0 = -0) or FP32_TOT_ORDER (total order where +0 > -0).
    @returns              Result of: a > b.
*/
INTRINSIC(unsigned long long) gt(v64float16 a, v64float16 b, uint1_t fp_order) {
  return lt(b, a, fp_order);
}
/**
    @brief Checks for which vector lanes a > b is fulfilled, using
   FP32_PAR_ORDER (IEEE order where +0 = -0) as default value.
    @param [in] a    Vector a, of type v64float16.
    @param [in] b    Vector b, of type v64float16.
    @returns         Result of: a > b.
*/
INTRINSIC(unsigned long long) gt(v64float16 a, v64float16 b) {
  return gt(a, b, FP32_PAR_ORDER);
}

/**
    @brief Checks for which vector lanes a < 0 is fulfilled.
    @param [in] a    Vector a, of type v64float16.
    @returns         Result of: a < 0.
*/
INTRINSIC(unsigned long long) ltz(v64float16 a) {
  return lt(a, (v64float16)broadcast_to_v64uint16(0x8000u),
            FP32_TOT_ORDER); // a < -0.0f
}

/**
    @brief Checks for which vector lanes a > 0 is fulfilled.
    @param [in] a    Vector a, of type v64float16.
    @returns         Result of: a > 0.
*/
INTRINSIC(unsigned long long) gtz(v64float16 a) {
  return gt(a, (v64float16)broadcast_to_v64uint16(0x0000),
            FP32_TOT_ORDER); // a > +0.0f;
}

/**
    @brief Checks for which vector lanes a == 0 is fulfilled.
    @param [in] a    Vector a, of type v64float16.
    @returns         Result of: a == 0.
*/
INTRINSIC(unsigned long long) eqz(v64float16 a) {
  unsigned long long cmp;
  __builtin_aie4_vabs16_1024(abs(a), __SIGN_SIGNED, VEQZ, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a == b is fulfilled.
    @param [in] a         Vector a, of type v64float16.
    @param [in] b         Vector b, of type v64float16.
    @param [in] fp_order  Floating point ordering: FP32_PAR_ORDER (IEEE order
   where +0 = -0) or FP32_TOT_ORDER (total order where +0 > -0).
    @returns              Result of: a == b.
*/
INTRINSIC(unsigned long long) eq(v64float16 a, v64float16 b, uint1_t fp_order) {
  return le(a, b, fp_order) & ge(a, b, fp_order);
}

/**
    @brief Checks for which vector lanes a == b is fulfilled, using
   FP32_PAR_ORDER (IEEE order where +0 = -0) as default value.
    @param [in] a    Vector a, of type v64float16.
    @param [in] b    Vector b, of type v64float16.
    @returns         Result of: a == b.
*/
INTRINSIC(unsigned long long) eq(v64float16 a, v64float16 b) {
  return eq(a, b, FP32_PAR_ORDER);
}

/**
    @brief Checks for which vector lanes a != b is fulfilled.
    @param [in] a         Vector a, of type v64float16.
    @param [in] b         Vector b, of type v64float16.
    @param [in] fp_order  Floating point ordering: FP32_PAR_ORDER (IEEE order
   where +0 = -0) or FP32_TOT_ORDER (total order where +0 > -0).
    @returns              Result of: a != b.
*/
INTRINSIC(unsigned long long) ne(v64float16 a, v64float16 b, uint1_t fp_order) {
  return lt(a, b, fp_order) | gt(a, b, fp_order);
}

/**
    @brief Checks for which vector lanes a != b is fulfilled, using
   FP32_PAR_ORDER (IEEE order where +0 = -0) as default value.
    @param [in] a    Vector a, of type v64float16.
    @param [in] b    Vector b, of type v64float16.
    @returns         Result of: a != b.
*/
INTRINSIC(unsigned long long) ne(v64float16 a, v64float16 b) {
  return ne(a, b, FP32_PAR_ORDER);
}

//! @}

// ------------------------------------------------------------
//! @defgroup intr_gpvectorop_sel_v64float16 select v64float16
//!  Vector selection intrinsics for datatype v64float16
//! @ingroup intr_gpvectorop_sel
//! @{
/**
    @brief Performs lane wise selection between vectors a and b. If a bit of
   *sel* if zero the lane of vector a is selected, else the lane of vector b is
   selected.
    @param [in] a    Vector a, of type v64float16.
    @param [in] b    Vector b, of type v64float16.
    @param [in] sel  Selection condition.
    @returns         Result of the selection.
*/
INTRINSIC(v64float16) sel(v64float16 a, v64float16 b, unsigned long long sel) {
  return __builtin_aie4_vadd16_mask_1024(a, b, __SIGN_UNSIGNED, VSEL, sel,
                                         FP32_PAR_ORDER);
}

//! @}
// ------------------------------------------------------------

//! @defgroup intr_gpvectorop_max_v128float8 min/max v128float8
//!  Vector min/max and combined intrinsics for datatype v128float8
//! @ingroup intr_gpvectorop_max
//! @{

// ------------------------------------------------------------

/**
    @brief Computes the minimum operation among two vectors of type v128float8.
   Also performs lane-wise a >= b operation.
    @param [in]  a           Vector a, of type v128float8.
    @param [in]  b           Vector b, of type v128float8.
    @param [in]  fp_order    Floating point ordering: FP32_PAR_ORDER (IEEE order
   where +0 = -0) or FP32_TOT_ORDER (total order where +0 > -0).
    @param [out] cmp         Result of >= operation.
    @returns                 Result of minimum, of type v128float8.
*/
INTRINSIC(v128float8)
min_ge(v128float8 a, v128float8 b, uint1_t fp_order,
       mask512 &cmp) // static sign
{
  v128float8 result;
  result.data = __builtin_aie4_vaddfloat8_1024(a.data, b.data, __SIGN_SIGNED,
                                               VMIN_GE_FP8, fp_order, cmp);
  return result;
}
/**
    @brief Computes the minimum operation among two vectors of type v128float8.
   Also performs lane-wise a >= b operation.
    @param [in]  a    Vector a, of type v128float8.
    @param [in]  b    Vector b, of type v128float8.
    @param [out] cmp  Result of >= operation.
    @returns          Result of minimum, of type v128float8.
*/
INTRINSIC(v128float8) min_ge(v128float8 a, v128float8 b, mask512 &cmp) {
  return min_ge(a, b, FP32_PAR_ORDER, cmp);
}

/**
    @brief Computes the minimum operation among two vectors of type v128float8.
    @param [in]  a           Vector a, of type v128float8.
    @param [in]  b           Vector b, of type v128float8.
    @param [in]  fp_order    Floating point ordering: FP32_PAR_ORDER (IEEE order
   where +0 = -0) or FP32_TOT_ORDER (total order where +0 > -0).
    @returns                 Result of minimum.
*/
INTRINSIC(v128float8)
min(v128float8 a, v128float8 b, uint1_t fp_order) // static sign
{
  mask512 cmp;
  return min_ge(a, b, fp_order, cmp);
}
/**
    @brief Computes the minimum operation among two vectors of type v128float8.
    @param [in]  a           Vector a, of type v128float8.
    @param [in]  b           Vector b, of type v128float8.
    @returns                 Result of minimum, of type v128float8.
*/
INTRINSIC(v128float8) min(v128float8 a, v128float8 b) {
  return min(a, b, FP32_PAR_ORDER);
}

/**
    @brief Computes the maximum operation among two vectors of type v128float8.
   Also performs lane-wise a < b operation.
    @param [in]  a           Vector a, of type v128float8.
    @param [in]  b           Vector b, of type v128float8.
    @param [in]  fp_order    Floating point ordering: FP32_PAR_ORDER (IEEE order
   where +0 = -0) or FP32_TOT_ORDER (total order where +0 > -0).
    @param [out] cmp         Result of < operation.
    @returns                 Result of maximum, of type v128float8.
*/
INTRINSIC(v128float8)
max_lt(v128float8 a, v128float8 b, uint1_t fp_order,
       mask512 &cmp) // static sign
{
  v128float8 result;
  result.data = __builtin_aie4_vaddfloat8_1024(a.data, b.data, __SIGN_SIGNED,
                                               VMAX_LT_FP8, fp_order, cmp);
  return result;
}
/**
    @brief Computes the maximum operation among two vectors of type v128float8.
   Also performs lane-wise a < b operation.
    @param [in]  a    Vector a, of type v128float8.
    @param [in]  b    Vector b, of type v128float8.
    @param [out] cmp  Result of < operation.
    @returns          Result of maximum, of type v128float8.
*/
INTRINSIC(v128float8) max_lt(v128float8 a, v128float8 b, mask512 &cmp) {
  return max_lt(a, b, FP32_PAR_ORDER, cmp);
}

/**
    @brief Computes the maximum operation among two vectors of type v128float8.
    @param [in]  a           Vector a, of type v128float8.
    @param [in]  b           Vector b, of type v128float8.
    @param [in]  fp_order    Floating point ordering: FP32_PAR_ORDER (IEEE order
   where +0 = -0) or FP32_TOT_ORDER (total order where +0 > -0).
    @returns                 Result of maximum.
*/
INTRINSIC(v128float8)
max(v128float8 a, v128float8 b, uint1_t fp_order) // static sign
{
  mask512 cmp;
  return max_lt(a, b, fp_order, cmp);
}
/**
    @brief Computes the maximum operation among two vectors of type v128float8.
    @param [in]  a           Vector a, of type v128float8.
    @param [in]  b           Vector b, of type v128float8.
    @returns                 Result of maximum, of type v128float8.
*/
INTRINSIC(v128float8) max(v128float8 a, v128float8 b) {
  return max(a, b, FP32_PAR_ORDER);
}

//! @}

//! @defgroup intr_gpvectorop_logic_v128float8 bitwise v128float8
//!  Vector bitwise operations for datatype v128float8
//! @ingroup intr_gpvectorop_logic

// ------------------------------------------------------------
//! @{

/**
    @brief Performs a bitwise AND operation between a vector a of type
   v128float8 and a vector b of type v128float8.
    @param [in] a    Vector a, of type v128float8.
    @param [in] b    Vector b, of type v128float8.
    @returns         Result of bitwise AND operation, of type v128float8.
*/
INTRINSIC(v128float8) band(v128float8 a, v128float8 b) {
  v128float8 result;
  result.data = __builtin_bit_cast(v32int32, a.data & b.data);
  return result;
}

/**
    @brief Performs a bitwise OR operation between a vector a of type v128float8
   and a vector b of type v128float8.
    @param [in] a    Vector a, of type v128float8.
    @param [in] b    Vector b, of type v128float8.
    @returns         Result of bitwise OR operation, of type v128float8.
*/
INTRINSIC(v128float8) bor(v128float8 a, v128float8 b) {
  v128float8 result;
  result.data = __builtin_bit_cast(v32int32, a.data | b.data);
  return result;
}

/**
    @brief Performs a bitwise XOR operation between a vector a of type
   v128float8 and a vector b of type v128float8.
    @param [in] a    Vector a, of type v128float8.
    @param [in] b    Vector b, of type v128float8.
    @returns         Result of bitwise XOR operation, of type v128float8.
*/
INTRINSIC(v128float8) bxor(v128float8 a, v128float8 b) {
  v128float8 result;
  result.data = __builtin_bit_cast(v32int32, a.data ^ b.data);
  return result;
}

/**
    @brief Performs a bitwise negation operation of a vector a of type
   v128float8.
    @param [in] a    Vector a, of type v128float8.
    @returns         Result of operation bitwise negation.
*/
INTRINSIC(v128float8) bneg(v128float8 a) {

  v128float8 result;
  mask512 cmp;
  result.data = bneg_ltz((v128int8)a.data, cmp);
  return result;
}

///! @defgroup intr_gpvectorop_abs_v128float8 abs v128float8
//!  Vector absolute value intrinsics for datatype v128float8
//! @ingroup intr_gpvectorop_abs

// ------------------------------------------------------------
//! @{
/**
    @brief Returns the lane-wise absolute value of a vector a of type
   v128float8.
    @param [in] a    Vector a, of type v128float8.
    @returns         Result of: abs(a)
*/
INTRINSIC(v128float8) abs(v128float8 a) {
  return band(a, {broadcast_to_v128uint8(0x7f)});
}
//! @}

// ------------------------------------------------------------
//! @defgroup intr_gpvectorop_cmp_v128float8 cmp v128float8
//!  Vector comparison intrinsics for datatype v128float8
//! @ingroup intr_gpvectorop_cmp
//! @{
/**
    @brief Checks for which vector lanes a < b is fulfilled.
    @param [in] a         Vector a, of type v128float8.
    @param [in] b         Vector b, of type v128float8.
    @param [in] fp_order  Floating point ordering: FP32_PAR_ORDER (IEEE order
   where +0 = -0) or FP32_TOT_ORDER (total order where +0 > -0).
    @returns              Result of: a < b.
*/
INTRINSIC(mask512)
lt(v128float8 a, v128float8 b, uint1_t fp_order) // static sign
{
  mask512 cmp;
  __builtin_aie4_vaddfloat8_1024(a.data, b.data, __SIGN_SIGNED, VLT_FP8,
                                 fp_order, cmp);
  return cmp;
}
/**
    @brief Checks for which vector lanes a < b is fulfilled, using
   FP32_PAR_ORDER (IEEE order where +0 = -0) as default value.
    @param [in] a    Vector a, of type v128float8.
    @param [in] b    Vector b, of type v128float8.
    @returns         Result of: a < b.
*/
INTRINSIC(mask512) lt(v128float8 a, v128float8 b) {
  return lt(a, b, FP32_PAR_ORDER);
}

/**
    @brief Checks for which vector lanes a >= b is fulfilled.
    @param [in] a         Vector a, of type v128float8.
    @param [in] b         Vector b, of type v128float8.
    @param [in] fp_order  Floating point ordering: FP32_PAR_ORDER (IEEE order
   where +0 = -0) or FP32_TOT_ORDER (total order where +0 > -0).
    @returns              Result of: a >= b.
*/
INTRINSIC(mask512)
ge(v128float8 a, v128float8 b, uint1_t fp_order) // static sign
{
  mask512 cmp;
  __builtin_aie4_vaddfloat8_1024(a.data, b.data, __SIGN_SIGNED, VGE_FP8,
                                 fp_order, cmp);
  return cmp;
}
/**
    @brief Checks for which vector lanes a >= b is fulfilled, using
   FP32_PAR_ORDER (IEEE order where +0 = -0) as default value.
    @param [in] a    Vector a, of type v128float8.
    @param [in] b    Vector b, of type v128float8.
    @returns         Result of: a >= b.
*/
INTRINSIC(mask512) ge(v128float8 a, v128float8 b) {
  return ge(a, b, FP32_PAR_ORDER);
}

/**
    @brief Checks for which vector lanes a <= b is fulfilled.
    @param [in] a    Vector a, of type v128float8.
    @param [in] b    Vector b, of type v128float8.
    @param fp_order  Floating point ordering: FP32_PAR_ORDER (IEEE order where
   +0 = -0) or FP32_TOT_ORDER (total order where +0 > -0).
    @returns         Result of: a <= b.
*/
INTRINSIC(mask512) le(v128float8 a, v128float8 b, uint1_t fp_order) {
  return ge(b, a, fp_order);
}
/**
    @brief Checks for which vector lanes a <= b is fulfilled, using
   FP32_PAR_ORDER (IEEE order where +0 = -0) as default value.
    @param [in] a    Vector a, of type v128float8.
    @param [in] b    Vector b, of type v128float8.
    @returns         Result of: a <= b.
*/
INTRINSIC(mask512) le(v128float8 a, v128float8 b) {
  return le(a, b, FP32_PAR_ORDER);
}

/**
    @brief Checks for which vector lanes a > b is fulfilled.
    @param [in] a         Vector a, of type v128float8.
    @param [in] b         Vector b, of type v128float8.
    @param [in] fp_order  Floating point ordering: FP32_PAR_ORDER (IEEE order
   where +0 = -0) or FP32_TOT_ORDER (total order where +0 > -0).
    @returns              Result of: a > b.
*/
INTRINSIC(mask512) gt(v128float8 a, v128float8 b, uint1_t fp_order) {
  return lt(b, a, fp_order);
}
/**
    @brief Checks for which vector lanes a > b is fulfilled, using
   FP32_PAR_ORDER (IEEE order where +0 = -0) as default value.
    @param [in] a    Vector a, of type v128float8.
    @param [in] b    Vector b, of type v128float8.
    @returns         Result of: a > b.
*/
INTRINSIC(mask512) gt(v128float8 a, v128float8 b) {
  return gt(a, b, FP32_PAR_ORDER);
}

/**
    @brief Checks for which vector lanes a < 0 is fulfilled.
    @param [in] a    Vector a, of type v128float8.
    @returns         Result of: a < 0.
*/
INTRINSIC(mask512) ltz(v128float8 a) {
  return lt(a, {broadcast_to_v128uint8(0x80u)}, FP32_TOT_ORDER); // a < -0.0f
}

/**
    @brief Checks for which vector lanes a > 0 is fulfilled.
    @param [in] a    Vector a, of type v128float8.
    @returns         Result of: a > 0.
*/
INTRINSIC(mask512) gtz(v128float8 a) {
  return gt(a, {broadcast_to_v128uint8(0x00)}, FP32_TOT_ORDER); // a > +0.0f;
}

/**
    @brief Checks for which vector lanes a == 0 is fulfilled.
    @param [in] a    Vector a, of type v128float8.
    @returns         Result of: a == 0.
*/
INTRINSIC(mask512) eqz(v128float8 a) {
  mask512 cmp;
  __builtin_aie4_vabs8_1024((abs(a)).data, __SIGN_SIGNED, VEQZ, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a == b is fulfilled.
    @param [in] a         Vector a, of type v128float8.
    @param [in] b         Vector b, of type v128float8.
    @param [in] fp_order  Floating point ordering: FP32_PAR_ORDER (IEEE order
   where +0 = -0) or FP32_TOT_ORDER (total order where +0 > -0).
    @returns              Result of: a == b.
*/
INTRINSIC(mask512) eq(v128float8 a, v128float8 b, uint1_t fp_order) {
  return le(a, b, fp_order) & ge(a, b, fp_order);
}

/**
    @brief Checks for which vector lanes a == b is fulfilled, using
   FP32_PAR_ORDER (IEEE order where +0 = -0) as default value.
    @param [in] a    Vector a, of type v128float8.
    @param [in] b    Vector b, of type v128float8.
    @returns         Result of: a == b.
*/
INTRINSIC(mask512) eq(v128float8 a, v128float8 b) {
  return eq(a, b, FP32_PAR_ORDER);
}

/**
    @brief Checks for which vector lanes a != b is fulfilled.
    @param [in] a         Vector a, of type v128float8.
    @param [in] b         Vector b, of type v128float8.
    @param [in] fp_order  Floating point ordering: FP32_PAR_ORDER (IEEE order
   where +0 = -0) or FP32_TOT_ORDER (total order where +0 > -0).
    @returns              Result of: a != b.
*/
INTRINSIC(mask512) ne(v128float8 a, v128float8 b, uint1_t fp_order) {
  return lt(a, b, fp_order) | gt(a, b, fp_order);
}

/**
    @brief Checks for which vector lanes a != b is fulfilled, using
   FP32_PAR_ORDER (IEEE order where +0 = -0) as default value.
    @param [in] a    Vector a, of type v128float8.
    @param [in] b    Vector b, of type v128float8.
    @returns         Result of: a != b.
*/
INTRINSIC(mask512) ne(v128float8 a, v128float8 b) {
  return ne(a, b, FP32_PAR_ORDER);
}

//! @}

// ------------------------------------------------------------
//! @defgroup intr_gpvectorop_sel_v128float8 select v128float8
//!  Vector selection intrinsics for datatype v128float8
//! @ingroup intr_gpvectorop_sel
//! @{
/**
    @brief Performs lane wise selection between vectors a and b. If a bit of
   *sel* if zero the lane of vector a is selected, else the lane of vector b is
   selected.
    @param [in] a    Vector a, of type v128float8.
    @param [in] b    Vector b, of type v128float8.
    @param [in] sel  Selection condition.
    @returns         Result of the selection.
*/
INTRINSIC(v128float8) sel(v128float8 a, v128float8 b, mask512 sel) {
  v128float8 result;
  result.data = __builtin_aie4_vadd8_mask_1024(a.data, b.data, __SIGN_UNSIGNED,
                                               VSEL, sel, FP32_PAR_ORDER);
  return result;
}

//! @}
// ------------------------------------------------------------

//! @defgroup intr_gpvectorop_max_v32float min/max v32float
//!  Vector min/max and combined intrinsics for datatype v32float
//! @ingroup intr_gpvectorop_max
//! @{

// ------------------------------------------------------------

/**
    @brief Computes the minimum operation among two vectors of type v32float.
   Also performs lane-wise a >= b operation.
    @param [in]  a           Vector a, of type v32float.
    @param [in]  b           Vector b, of type v32float.
    @param [in]  fp_order    Floating point ordering: FP32_PAR_ORDER (IEEE order
   where +0 = -0) or FP32_TOT_ORDER (total order where +0 > -0).
    @param [out] cmp         Result of >= operation.
    @returns                 Result of minimum, of type v32float.
*/
INTRINSIC(v32float)
min_ge(v32float a, v32float b, uint1_t fp_order,
       unsigned int &cmp) // static sign
{
  return __builtin_aie4_vaddfloat_1024(a, b, __SIGN_SIGNED, VMIN_GE_FP32,
                                       fp_order, cmp);
}
/**
    @brief Computes the minimum operation among two vectors of type v32float.
   Also performs lane-wise a >= b operation.
    @param [in]  a    Vector a, of type v32float.
    @param [in]  b    Vector b, of type v32float.
    @param [out] cmp  Result of >= operation.
    @returns          Result of minimum, of type v32float.
*/
INTRINSIC(v32float) min_ge(v32float a, v32float b, unsigned int &cmp) {
  return min_ge(a, b, FP32_PAR_ORDER, cmp);
}

/**
    @brief Computes the minimum operation among two vectors of type v32float.
    @param [in]  a           Vector a, of type v32float.
    @param [in]  b           Vector b, of type v32float.
    @param [in]  fp_order    Floating point ordering: FP32_PAR_ORDER (IEEE order
   where +0 = -0) or FP32_TOT_ORDER (total order where +0 > -0).
    @returns                 Result of minimum.
*/
INTRINSIC(v32float)
min(v32float a, v32float b, uint1_t fp_order) // static sign
{
  unsigned int cmp;
  return min_ge(a, b, fp_order, cmp);
}
/**
    @brief Computes the minimum operation among two vectors of type v32float.
    @param [in]  a           Vector a, of type v32float.
    @param [in]  b           Vector b, of type v32float.
    @returns                 Result of minimum, of type v32float.
*/
INTRINSIC(v32float) min(v32float a, v32float b) {
  return min(a, b, FP32_PAR_ORDER);
}

/**
    @brief Computes the maximum operation among two vectors of type v32float.
   Also performs lane-wise a < b operation.
    @param [in]  a           Vector a, of type v32float.
    @param [in]  b           Vector b, of type v32float.
    @param [in]  fp_order    Floating point ordering: FP32_PAR_ORDER (IEEE order
   where +0 = -0) or FP32_TOT_ORDER (total order where +0 > -0).
    @param [out] cmp         Result of < operation.
    @returns                 Result of maximum, of type v32float.
*/
INTRINSIC(v32float)
max_lt(v32float a, v32float b, uint1_t fp_order,
       unsigned int &cmp) // static sign
{
  return __builtin_aie4_vaddfloat_1024(a, b, __SIGN_SIGNED, VMAX_LT_FP32,
                                       fp_order, cmp);
}
/**
    @brief Computes the maximum operation among two vectors of type v32float.
   Also performs lane-wise a < b operation.
    @param [in]  a    Vector a, of type v32float.
    @param [in]  b    Vector b, of type v32float.
    @param [out] cmp  Result of < operation.
    @returns          Result of maximum, of type v32float.
*/
INTRINSIC(v32float) max_lt(v32float a, v32float b, unsigned int &cmp) {
  return max_lt(a, b, FP32_PAR_ORDER, cmp);
}

/**
    @brief Computes the maximum operation among two vectors of type v32float.
    @param [in]  a           Vector a, of type v32float.
    @param [in]  b           Vector b, of type v32float.
    @param [in]  fp_order    Floating point ordering: FP32_PAR_ORDER (IEEE order
   where +0 = -0) or FP32_TOT_ORDER (total order where +0 > -0).
    @returns                 Result of maximum.
*/
INTRINSIC(v32float)
max(v32float a, v32float b, uint1_t fp_order) // static sign
{
  unsigned int cmp;
  return max_lt(a, b, fp_order, cmp);
}
/**
    @brief Computes the maximum operation among two vectors of type v32float.
    @param [in]  a           Vector a, of type v32float.
    @param [in]  b           Vector b, of type v32float.
    @returns                 Result of maximum, of type v32float.
*/
INTRINSIC(v32float) max(v32float a, v32float b) {
  return max(a, b, FP32_PAR_ORDER);
}

//! @}

//! @defgroup intr_gpvectorop_logic_v32float bitwise v32float
//!  Vector bitwise operations for datatype v32float
//! @ingroup intr_gpvectorop_logic

// ------------------------------------------------------------
//! @{

/**
    @brief Performs a bitwise AND operation between a vector a of type v32float
   and a vector b of type v32float.
    @param [in] a    Vector a, of type v32float.
    @param [in] b    Vector b, of type v32float.
    @returns         Result of bitwise AND operation, of type v32float.
*/
INTRINSIC(v32float) band(v32float a, v32float b) {
  return __builtin_bit_cast(v32int32, __builtin_bit_cast(v32int32, a) &
                                          __builtin_bit_cast(v32int32, b));
}

/**
    @brief Performs a bitwise OR operation between a vector a of type v32float
   and a vector b of type v32float.
    @param [in] a    Vector a, of type v32float.
    @param [in] b    Vector b, of type v32float.
    @returns         Result of bitwise OR operation, of type v32float.
*/
INTRINSIC(v32float) bor(v32float a, v32float b) {
  return __builtin_bit_cast(v32int32, __builtin_bit_cast(v32int32, a) |
                                          __builtin_bit_cast(v32int32, b));
}

/**
    @brief Performs a bitwise XOR operation between a vector a of type v32float
   and a vector b of type v32float.
    @param [in] a    Vector a, of type v32float.
    @param [in] b    Vector b, of type v32float.
    @returns         Result of bitwise XOR operation, of type v32float.
*/
INTRINSIC(v32float) bxor(v32float a, v32float b) {
  return __builtin_bit_cast(v32int32, __builtin_bit_cast(v32int32, a) ^
                                          __builtin_bit_cast(v32int32, b));
}

/**
    @brief Performs a bitwise negation operation of a vector a of type v32float.
    @param [in] a    Vector a, of type v32float.
    @returns         Result of operation bitwise negation.
*/
INTRINSIC(v32float) bneg(v32float a) {
  unsigned int cmp;
  return (v32float)bneg_ltz((v32int32)a, cmp);
}

///! @defgroup intr_gpvectorop_abs_v32float abs v32float
//!  Vector absolute value intrinsics for datatype v32float
//! @ingroup intr_gpvectorop_abs

// ------------------------------------------------------------
//! @{
/**
    @brief Returns the lane-wise absolute value of a vector a of type v32float.
    @param [in] a    Vector a, of type v32float.
    @returns         Result of: abs(a)
*/
INTRINSIC(v32float) abs(v32float a) {
  return band(a, (v32float)broadcast_to_v32uint32(FP32_NAN));
}
//! @}

// ------------------------------------------------------------
//! @defgroup intr_gpvectorop_cmp_v32float cmp v32float
//!  Vector comparison intrinsics for datatype v32float
//! @ingroup intr_gpvectorop_cmp
//! @{
/**
    @brief Checks for which vector lanes a < b is fulfilled.
    @param [in] a         Vector a, of type v32float.
    @param [in] b         Vector b, of type v32float.
    @param [in] fp_order  Floating point ordering: FP32_PAR_ORDER (IEEE order
   where +0 = -0) or FP32_TOT_ORDER (total order where +0 > -0).
    @returns              Result of: a < b.
*/
INTRINSIC(unsigned int)
lt(v32float a, v32float b, uint1_t fp_order) // static sign
{
  unsigned int cmp;
  __builtin_aie4_vaddfloat_1024(a, b, __SIGN_SIGNED, VLT_FP32, fp_order, cmp);
  return cmp;
}
/**
    @brief Checks for which vector lanes a < b is fulfilled, using
   FP32_PAR_ORDER (IEEE order where +0 = -0) as default value.
    @param [in] a    Vector a, of type v32float.
    @param [in] b    Vector b, of type v32float.
    @returns         Result of: a < b.
*/
INTRINSIC(unsigned int) lt(v32float a, v32float b) {
  return lt(a, b, FP32_PAR_ORDER);
}

/**
    @brief Checks for which vector lanes a >= b is fulfilled.
    @param [in] a         Vector a, of type v32float.
    @param [in] b         Vector b, of type v32float.
    @param [in] fp_order  Floating point ordering: FP32_PAR_ORDER (IEEE order
   where +0 = -0) or FP32_TOT_ORDER (total order where +0 > -0).
    @returns              Result of: a >= b.
*/
INTRINSIC(unsigned int)
ge(v32float a, v32float b, uint1_t fp_order) // static sign
{
  unsigned int cmp;
  __builtin_aie4_vaddfloat_1024(a, b, __SIGN_SIGNED, VGE_FP32, fp_order, cmp);
  return cmp;
}
/**
    @brief Checks for which vector lanes a >= b is fulfilled, using
   FP32_PAR_ORDER (IEEE order where +0 = -0) as default value.
    @param [in] a    Vector a, of type v32float.
    @param [in] b    Vector b, of type v32float.
    @returns         Result of: a >= b.
*/
INTRINSIC(unsigned int) ge(v32float a, v32float b) {
  return ge(a, b, FP32_PAR_ORDER);
}

/**
    @brief Checks for which vector lanes a <= b is fulfilled.
    @param [in] a    Vector a, of type v32float.
    @param [in] b    Vector b, of type v32float.
    @param fp_order  Floating point ordering: FP32_PAR_ORDER (IEEE order where
   +0 = -0) or FP32_TOT_ORDER (total order where +0 > -0).
    @returns         Result of: a <= b.
*/
INTRINSIC(unsigned int) le(v32float a, v32float b, uint1_t fp_order) {
  return ge(b, a, fp_order);
}
/**
    @brief Checks for which vector lanes a <= b is fulfilled, using
   FP32_PAR_ORDER (IEEE order where +0 = -0) as default value.
    @param [in] a    Vector a, of type v32float.
    @param [in] b    Vector b, of type v32float.
    @returns         Result of: a <= b.
*/
INTRINSIC(unsigned int) le(v32float a, v32float b) {
  return le(a, b, FP32_PAR_ORDER);
}

/**
    @brief Checks for which vector lanes a > b is fulfilled.
    @param [in] a         Vector a, of type v32float.
    @param [in] b         Vector b, of type v32float.
    @param [in] fp_order  Floating point ordering: FP32_PAR_ORDER (IEEE order
   where +0 = -0) or FP32_TOT_ORDER (total order where +0 > -0).
    @returns              Result of: a > b.
*/
INTRINSIC(unsigned int) gt(v32float a, v32float b, uint1_t fp_order) {
  return lt(b, a, fp_order);
}
/**
    @brief Checks for which vector lanes a > b is fulfilled, using
   FP32_PAR_ORDER (IEEE order where +0 = -0) as default value.
    @param [in] a    Vector a, of type v32float.
    @param [in] b    Vector b, of type v32float.
    @returns         Result of: a > b.
*/
INTRINSIC(unsigned int) gt(v32float a, v32float b) {
  return gt(a, b, FP32_PAR_ORDER);
}

/**
    @brief Checks for which vector lanes a < 0 is fulfilled.
    @param [in] a    Vector a, of type v32float.
    @returns         Result of: a < 0.
*/
INTRINSIC(unsigned int) ltz(v32float a) {
  return lt(a, (v32float)broadcast_to_v32uint32(0x80000000u),
            FP32_TOT_ORDER); // a < -0.0f
}

/**
    @brief Checks for which vector lanes a > 0 is fulfilled.
    @param [in] a    Vector a, of type v32float.
    @returns         Result of: a > 0.
*/
INTRINSIC(unsigned int) gtz(v32float a) {
  return gt(a, (v32float)broadcast_to_v32uint32(0x00000000),
            FP32_TOT_ORDER); // a > +0.0f;
}

/**
    @brief Checks for which vector lanes a == 0 is fulfilled.
    @param [in] a    Vector a, of type v32float.
    @returns         Result of: a == 0.
*/
INTRINSIC(unsigned int) eqz(v32float a) {
  unsigned int cmp;
  __builtin_aie4_vabs32_1024(abs(a), __SIGN_SIGNED, VEQZ, cmp);
  return cmp;
}

/**
    @brief Checks for which vector lanes a == b is fulfilled.
    @param [in] a         Vector a, of type v32float.
    @param [in] b         Vector b, of type v32float.
    @param [in] fp_order  Floating point ordering: FP32_PAR_ORDER (IEEE order
   where +0 = -0) or FP32_TOT_ORDER (total order where +0 > -0).
    @returns              Result of: a == b.
*/
INTRINSIC(unsigned int) eq(v32float a, v32float b, uint1_t fp_order) {
  return le(a, b, fp_order) & ge(a, b, fp_order);
}

/**
    @brief Checks for which vector lanes a == b is fulfilled, using
   FP32_PAR_ORDER (IEEE order where +0 = -0) as default value.
    @param [in] a    Vector a, of type v32float.
    @param [in] b    Vector b, of type v32float.
    @returns         Result of: a == b.
*/
INTRINSIC(unsigned int) eq(v32float a, v32float b) {
  return eq(a, b, FP32_PAR_ORDER);
}

/**
    @brief Checks for which vector lanes a != b is fulfilled.
    @param [in] a         Vector a, of type v32float.
    @param [in] b         Vector b, of type v32float.
    @param [in] fp_order  Floating point ordering: FP32_PAR_ORDER (IEEE order
   where +0 = -0) or FP32_TOT_ORDER (total order where +0 > -0).
    @returns              Result of: a != b.
*/
INTRINSIC(unsigned int) ne(v32float a, v32float b, uint1_t fp_order) {
  return lt(a, b, fp_order) | gt(a, b, fp_order);
}

/**
    @brief Checks for which vector lanes a != b is fulfilled, using
   FP32_PAR_ORDER (IEEE order where +0 = -0) as default value.
    @param [in] a    Vector a, of type v32float.
    @param [in] b    Vector b, of type v32float.
    @returns         Result of: a != b.
*/
INTRINSIC(unsigned int) ne(v32float a, v32float b) {
  return ne(a, b, FP32_PAR_ORDER);
}

//! @}

// ------------------------------------------------------------
//! @defgroup intr_gpvectorop_sel_v32float select v32float
//!  Vector selection intrinsics for datatype v32float
//! @ingroup intr_gpvectorop_sel
//! @{
/**
    @brief Performs lane wise selection between vectors a and b. If a bit of
   *sel* if zero the lane of vector a is selected, else the lane of vector b is
   selected.
    @param [in] a    Vector a, of type v32float.
    @param [in] b    Vector b, of type v32float.
    @param [in] sel  Selection condition.
    @returns         Result of the selection.
*/
INTRINSIC(v32float) sel(v32float a, v32float b, unsigned int sel) {
  return __builtin_aie4_vadd32_mask_1024(a, b, __SIGN_UNSIGNED, VSEL, sel,
                                         FP32_PAR_ORDER);
}

//! @}

//! @addtogroup intr_gpvectorop_cmp
//! @{
//! @name Vector min/max and combined intrinsics for datatype v16float
//! @{

/**
    @brief Returns the lane-wise minimum between a vector a of type v16float,
   and the lane-wise absolute value of a vector b of type v16float.
    @param [in] v1    Vector a, of type v16float.
    @param [in] v2    Vector b, of type v16float.
    @returns          Result of operation min(a,abs(b)), of type v16float.
*/
inline v16float min_abs(v16float v1, v16float v2) {
  unsigned int res_cmp = ge(v1, (v16float)abs((v16int32)v2), FP32_PAR_ORDER);
  return (v16float)sel((v16int32)v1, (v16int32)v2, res_cmp);
}

/**
    @brief Returns the lane-wise maximum between a vector a of type v16float,
   and the lane-wise absolute value of a vector b of type v16float.
    @param [in] v1    Vector a, of type v16float.
    @param [in] v2    Vector b, of type v16float.
    @returns          Result of operation max(a,abs(b)), of type v16float.
*/
inline v16float max_abs(v16float v1, v16float v2) {
  unsigned int res_cmp = lt(v1, (v16float)abs((v16int32)v2), FP32_PAR_ORDER);
  return (v16float)sel((v16int32)v1, (v16int32)v2, res_cmp);
}

/**
    @brief Returns the lane-wise comparison of v1.lane >= abs(v2.lane).
    @param [in] v1    Vector a, of type v16float.
    @param [in] v2    Vector b, of type v16float.
    @returns          Result of operation (a>=abs(b)), of type unsigned int.
*/
INTRINSIC(unsigned int) ge_abs(v16float v1, v16float v2) {
  v32bfloat16 a = broadcast_zero_to_v32bfloat16();
  v32bfloat16 b = broadcast_zero_to_v32bfloat16();
  // v16float v3 = (v16float)abs((v16int32)v2);
  // a = insert(a,0,to_v16bfloat16(sub((v16accfloat)v1, (v16accfloat)v3)));
  return (ge(a, b, FP32_PAR_ORDER)) & 0x0000FFFF;
}

/**
    @brief Returns the lane-wise comparison of v1.lane >= abs(v2.lane).
    @param [in] v1    Vector a, of type v16float.
    @param [in] v2    Vector b, of type v16float.
    @returns          Result of operation (a < abs(b)), of type unsigned int.
*/
INTRINSIC(unsigned int) lt_abs(v16float v1, v16float v2) {
  v32bfloat16 a = broadcast_zero_to_v32bfloat16();
  v32bfloat16 b = broadcast_zero_to_v32bfloat16();
  // v16float v3 = (v16float)abs((v16int32)v2);
  // a = insert(a,0,to_v16bfloat16(sub((v16accfloat)v1, (v16accfloat)v3)));
  return lt(a, b, FP32_PAR_ORDER);
}

//! @}

//! @}

#endif // __AIE4_VADD_H__
