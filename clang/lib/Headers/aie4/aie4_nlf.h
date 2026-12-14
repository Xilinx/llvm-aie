//===-------------------- AIEngine AIE4 intrinsics ------------------------===
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2025 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//

#ifndef __AIE4_NLF_H__
#define __AIE4_NLF_H__

INTRINSIC(float) _sqrtf(float a) { return __builtin_aie4_sqrtf(a); }

INTRINSIC(int) sqrt(int a, int sft1, int sft2) {
  return float2fix(_sqrtf(fix2float(a, sft1)), sft2);
}

INTRINSIC(float) invsqrt(float a) { return __builtin_aie4_invsqrt(a); }

INTRINSIC(int) invsqrt(int a, int sft1, int sft2) {
  return float2fix(invsqrt(fix2float(a, sft1)), sft2);
}

INTRINSIC(float) inv(float a) { return __builtin_aie4_inv(a); }

INTRINSIC(int) inv(int a, int sft1, int sft2) {
  return float2fix(inv(fix2float(a, sft1)), sft2);
}

INTRINSIC(v32bfloat16) tanh(v32accfloat e) { return __builtin_aie4_tanh(e); }

INTRINSIC(bfloat16) _tanh(float a_) {
  v32accfloat a = broadcast_to_v32accfloat(a_);
  v32bfloat16 v_ = __builtin_aie4_tanh(a);
  bfloat16 v = extract_elem(v_, 0);
  return v;
}

INTRINSIC(v32bfloat16) exp2_hw(v32accfloat a) { return __builtin_aie4_exp2(a); }

INTRINSIC(v32bfloat16) exp2(v32accfloat a) {
  v32accfloat c = broadcast_to_v32accfloat((895.001f));
  v32accfloat b = add(a, c);
  v32bfloat16 v = __builtin_aie4_exp2(b);
  return v;
}

INTRINSIC(bfloat16) _exp2(float a_) {
  v32accfloat c = broadcast_to_v32accfloat((895.001f));
  v32accfloat a = broadcast_to_v32accfloat(a_);
  v32accfloat b = add(a, c);
  v32bfloat16 v_ = __builtin_aie4_exp2(b);
  bfloat16 v = extract_elem(v_, 0);
  return v;
}

INTRINSIC(v32accfloat) exp2_bf20_hw(v32accfloat a) {
  return __builtin_aie4_exp2_bf20(a);
}

INTRINSIC(v32accfloat) exp2_bf20(v32accfloat a) {
  v32accfloat c = broadcast_to_v32accfloat((895.001f));
  v32accfloat b = add(a, c);
  v32accfloat v = __builtin_aie4_exp2_bf20(b);
  return v;
}

INTRINSIC(float) _exp2_bf20(float a_) {
  v32accfloat c = broadcast_to_v32accfloat((895.001f));
  v32accfloat a = broadcast_to_v32accfloat(a_);
  v32accfloat b = add(a, c);
  v32accfloat v_ = __builtin_aie4_exp2_bf20(b);
  float v = extract_elem(extract_v16float((v32float)v_, 0), 0);
  return v;
}

INTRINSIC(v32bfloat16) exp(v32accfloat a) {
  v32accfloat c = broadcast_to_v32accfloat((895.001f));
  float inv_ln2 = 1.442695021629333496093750f; // 1/ln(2)
  v32float v_cnst = broadcast_to_v32float(inv_ln2);
  v32accfloat mul = (v32float)a * v_cnst;
  v32accfloat b = add(mul, c);
  v32bfloat16 v = __builtin_aie4_exp2(b);
  return v;
}

INTRINSIC(v32bfloat16) exp(v32accfloat a, float scale) {
  v32accfloat c = broadcast_to_v32accfloat((895.001f));
  float inv_ln2 = 1.442695021629333496093750f; // 1/ln(2)
  float scaled_inv_ln2 = inv_ln2 * scale;
  v32float v_cnst = broadcast_to_v32float(scaled_inv_ln2);
  v32accfloat mul = a * v_cnst;
  v32accfloat b = add(mul, c);
  v32bfloat16 v = __builtin_aie4_exp2(b);
  return v;
}

INTRINSIC(v32bfloat16) exp(v32acc32 a, float scale) {
  v32accfloat c = broadcast_to_v32accfloat((895.001f));
  float inv_ln2 = 1.442695021629333496093750f; // 1/ln(2)
  float scaled_inv_ln2 = inv_ln2 * scale;
  v32float v_cnst = broadcast_to_v32float(scaled_inv_ln2);
  v32accfloat mul = (v32float)a * v_cnst;
  v32accfloat b = add(mul, c);
  v32bfloat16 v = __builtin_aie4_exp2(b);
  return v;
}
#endif // __AIE4_NLF_H__
