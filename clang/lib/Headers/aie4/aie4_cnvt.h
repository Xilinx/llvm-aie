//===-------------------- AIEngine AIE4 intrinsics ------------------------===
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2025 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//

#ifndef __AIE4_CNVT_H__
#define __AIE4_CNVT_H__

INTRINSIC(v16acc32) extract_v16acc32(m32x64acc32 m, uint5_t elem, int idx) {
  return extract_v16acc32(__builtin_aie4_m32x64acc32_v64acc32_ext(m, elem),
                          idx);
}

INTRINSIC(v16accfloat)
extract_v16accfloat(m32x64accfloat m, uint5_t elem, int idx) {
  return extract_v16accfloat(__builtin_aie4_m32x64acc32_v64acc32_ext(m, elem),
                             idx);
}

INTRINSIC(v32acc32) extract_v32acc32(m32x64acc32 m, uint5_t elem, int idx) {
  return extract_v32acc32(__builtin_aie4_m32x64acc32_v64acc32_ext(m, elem),
                          idx);
}

INTRINSIC(v32accfloat)
extract_v32accfloat(m32x64accfloat m, uint5_t elem, int idx) {
  return extract_v32accfloat(__builtin_aie4_m32x64acc32_v64acc32_ext(m, elem),
                             idx);
}

INTRINSIC(v64acc32) extract_v64acc32(m32x64acc32 m, uint5_t elem) {
  return __builtin_aie4_m32x64acc32_v64acc32_ext(m, elem);
}

INTRINSIC(v64accfloat) extract_v64accfloat(m32x64accfloat_t m, uint5_t elem) {
  return __builtin_aie4_m32x64acc32_v64acc32_ext(m, elem);
}

INTRINSIC(m32x64acc32) insert(m32x64acc32 m, uint5_t elem, v64acc32 v) {
  return __builtin_aie4_m32x64acc32_v64acc32_upd(m, v, elem);
}

INTRINSIC(m32x64accfloat)
insert(m32x64accfloat m, uint5_t elem, v64accfloat v) {
  return __builtin_aie4_m32x64acc32_v64acc32_upd(m, v, elem);
}

INTRINSIC(m32x64acc32)
insert(m32x64acc32 m, uint5_t elem, int idx, v32acc32 v) {
  v64acc32 val = extract_v64acc32(m, elem);
  val = insert(val, idx, v);
  return __builtin_aie4_m32x64acc32_v64acc32_upd(m, val, elem);
}

INTRINSIC(m32x64accfloat)
insert(m32x64accfloat m, uint5_t elem, int idx, v32accfloat v) {
  v64accfloat val = extract_v64accfloat(m, elem);
  val = insert(val, idx, v);
  return __builtin_aie4_m32x64acc32_v64acc32_upd(m, val, elem);
}

INTRINSIC(m32x64acc32)
insert(m32x64acc32 m, v16acc32 v, uint5_t elem, int idx) {
  v64acc32 val = extract_v64acc32(m, elem);
  val = insert(val, idx, v);
  return __builtin_aie4_m32x64acc32_v64acc32_upd(m, val, elem);
}

INTRINSIC(m32x64accfloat)
insert(m32x64accfloat m, v16accfloat v, uint5_t elem, int idx) {
  v64accfloat val = extract_v64accfloat(m, elem);
  val = insert(val, idx, v);
  return __builtin_aie4_m32x64acc32_v64acc32_upd(m, val, elem);
}

#endif // __AIE4_CNVT_H__
