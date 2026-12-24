//===- aie4_upd_ext.h ------------------------------------------*- C++
//-*-===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2025-2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//

#ifndef __AIE4_UPD_EXT_H__
#define __AIE4_UPD_EXT_H__

// Small vector datatypes
inline unsigned int set_w32(int idx, unsigned int val, unsigned int elems,
                            int step, unsigned int elem_mask) {
  idx = idx & (elems - 1);
  return ((val & elem_mask) << (idx * step));
}

inline mask64 set_w64(int idx, unsigned int val, unsigned int elems, int step,
                      unsigned int elem_mask) {
  idx = idx & (elems - 1);
  return (v2uint32)(((unsigned long long)(val & elem_mask)) << (idx * step));
}

inline unsigned int upd_w32(unsigned int a, int idx, unsigned int val,
                            unsigned int elems, int step,
                            unsigned int elem_mask) {
  idx = idx & (elems - 1);
  unsigned int mask = unsigned(elem_mask) << (idx * step);
  return (a & ~mask) | ((val & elem_mask) << (idx * step));
}

inline mask64 upd_w64(mask64 a_, int idx, unsigned int val, unsigned int elems,
                      int step, unsigned int elem_mask) {
  unsigned long long a = (unsigned long long)(a_);
  idx = idx & (elems - 1);
  unsigned long long mask = ((unsigned long long)(elem_mask)) << (idx * step);
  return (v2uint32)((a & ~mask) |
                    (((unsigned long long)(val & elem_mask)) << (idx * step)));
}

inline int ext_w32(int a, int idx, unsigned int elems, int step,
                   unsigned int elem_mask) {
  idx = idx & (elems - 1);
  return ((a << (32 - (idx + 1) * step)) >> (32 - step));
}

inline int ext_w64(mask64 a_, int idx, unsigned int elems, int step,
                   unsigned int elem_mask) {
  unsigned long long a = (unsigned long long)(a_);
  idx = idx & (elems - 1);
  return ((v2int32)((a >> (idx * step)) & elem_mask))[0];
}

inline unsigned int ext_u32(unsigned int a, int idx, unsigned int elems,
                            int step, unsigned int elem_mask) {
  idx = idx & (elems - 1);
  return (a >> (idx * step)) & elem_mask;
}

inline mask64 ext_u64(mask64 a_, int idx, unsigned int elems, int step,
                      unsigned int elem_mask) {
  unsigned long long a = (unsigned long long)(a_);
  idx = idx & (elems - 1);
  return (v2uint32)((a >> (idx * step)) & elem_mask);
}

inline unsigned int set_v2w4(int idx, unsigned int val) {
  return set_w32(idx, val, 2, 4, 0xf);
}
inline unsigned int set_v4w4(int idx, unsigned int val) {
  return set_w32(idx, val, 4, 4, 0xf);
}
inline unsigned int set_v8w4(int idx, unsigned int val) {
  return set_w32(idx, val, 8, 4, 0xf);
}
inline mask64 set_v16w4(int idx, unsigned int val) {
  return set_w64(idx, val, 16, 4, 0xf);
}

inline unsigned int set_v2w8(int idx, unsigned int val) {
  return set_w32(idx, val, 2, 8, 0xff);
}
inline unsigned int set_v4w8(int idx, unsigned int val) {
  return set_w32(idx, val, 4, 8, 0xff);
}
inline mask64 set_v8w8(int idx, unsigned int val) {
  return set_w64(idx, val, 8, 8, 0xff);
}

inline unsigned int set_v2w16(int idx, unsigned int val) {
  return set_w32(idx, val, 2, 16, 0xffff);
}
inline mask64 set_v4w16(int idx, unsigned int val) {
  return set_w64(idx, val, 4, 16, 0xffff);
}

inline mask64 set_v2w32(int idx, unsigned int val) {
  return set_w64(idx, val, 2, 32, 0xffffffff);
}

inline unsigned int upd_v2w4(unsigned int a, int idx, unsigned int val) {
  return upd_w32(a, idx, val, 2, 4, 0xf);
}
inline unsigned int upd_v4w4(unsigned int a, int idx, unsigned int val) {
  return upd_w32(a, idx, val, 4, 4, 0xf);
}
inline unsigned int upd_v8w4(unsigned int a, int idx, unsigned int val) {
  return upd_w32(a, idx, val, 8, 4, 0xf);
}
inline mask64 upd_v16w4(mask64 a, int idx, unsigned int val) {
  return upd_w64(a, idx, val, 16, 4, 0xf);
}

inline unsigned int upd_v2w8(unsigned int a, int idx, unsigned int val) {
  return upd_w32(a, idx, val, 2, 8, 0xff);
}
inline unsigned int upd_v4w8(unsigned int a, int idx, unsigned int val) {
  return upd_w32(a, idx, val, 4, 8, 0xff);
}
inline mask64 upd_v8w8(mask64 a, int idx, unsigned int val) {
  return upd_w64(a, idx, val, 8, 8, 0xff);
}

inline unsigned int upd_v2w16(unsigned int a, int idx, unsigned int val) {
  return upd_w32(a, idx, val, 2, 16, 0xffff);
}
inline mask64 upd_v4w16(mask64 a, int idx, unsigned int val) {
  return upd_w64(a, idx, val, 4, 16, 0xffff);
}

inline mask64 upd_v2w32(mask64 a, int idx, unsigned int val) {
  return upd_w64(a, idx, val, 2, 32, 0xffffffff);
}

inline int ext_v2w4(unsigned int a, int idx) {
  return ext_w32(a, idx, 2, 4, 0xf);
}
inline int ext_v4w4(unsigned int a, int idx) {
  return ext_w32(a, idx, 4, 4, 0xf);
}
inline int ext_v8w4(unsigned int a, int idx) {
  return ext_w32(a, idx, 8, 4, 0xf);
}
inline int ext_v16w4(mask64 a, int idx) { return ext_w64(a, idx, 16, 4, 0xf); }

inline int ext_v2w8(unsigned int a, int idx) {
  return ext_w32(a, idx, 2, 8, 0xff);
}
inline int ext_v4w8(unsigned int a, int idx) {
  return ext_w32(a, idx, 4, 8, 0xff);
}
inline int ext_v8w8(mask64 a, int idx) { return ext_w64(a, idx, 8, 8, 0xff); }

inline int ext_v2w16(unsigned int a, int idx) {
  return ext_w32(a, idx, 2, 16, 0xffff);
}
inline int ext_v4w16(mask64 a, int idx) {
  return ext_w64(a, idx, 4, 16, 0xffff);
}

inline int ext_v2w32(mask64 a, int idx) {
  return ext_w64(a, idx, 2, 32, 0xffffffff);
}

inline unsigned int ext_v2u4(unsigned int a, int idx) {
  return ext_u32(a, idx, 2, 4, 0xf);
}
inline unsigned int ext_v4u4(unsigned int a, int idx) {
  return ext_u32(a, idx, 4, 4, 0xf);
}
inline unsigned int ext_v8u4(unsigned int a, int idx) {
  return ext_u32(a, idx, 8, 4, 0xf);
}
inline unsigned int ext_v16u4(mask64 a, int idx) {
  return (ext_u64(a, idx, 16, 4, 0xf))[0];
}

inline unsigned int ext_v2u8(unsigned int a, int idx) {
  return ext_u32(a, idx, 2, 8, 0xff);
}
inline unsigned int ext_v4u8(unsigned int a, int idx) {
  return ext_u32(a, idx, 4, 8, 0xff);
}
inline unsigned int ext_v8u8(mask64 a, int idx) {
  return (ext_u64(a, idx, 8, 8, 0xff))[0];
}

inline unsigned int ext_v2u16(unsigned int a, int idx) {
  return ext_u32(a, idx, 2, 16, 0xffff);
}
inline unsigned int ext_v4u16(mask64 a, int idx) {
  return (ext_u64(a, idx, 4, 16, 0xffff))[0];
}

inline unsigned int ext_v2u32(mask64 a, int idx) {
  return (ext_u64(a, idx, 2, 32, 0xffffffff))[0];
}

INTRINSIC(v2int4) set_v2int4(int idx, int val) { return set_v2w4(idx, val); }
INTRINSIC(v4int4) set_v4int4(int idx, int val) {
  return (v4int4)(short)set_v4w4(idx, val);
}
INTRINSIC(v8int4) set_v8int4(int idx, int val) {
  return (v8int4)set_v8w4(idx, val);
}
INTRINSIC(v16int4) set_v16int4(int idx, int val) { return set_v16w4(idx, val); }

INTRINSIC(v2int8) set_v2int8(int idx, int val) {
  return (v2int8)(short)set_v2w8(idx, val);
}
INTRINSIC(v4int8) set_v4int8(int idx, int val) {
  return (v4int8)set_v4w8(idx, val);
}
INTRINSIC(v8int8) set_v8int8(int idx, int val) { return set_v8w8(idx, val); }

INTRINSIC(v2int16) set_v2int16(int idx, int val) {
  return (v2int16)set_v2w16(idx, val);
}
INTRINSIC(v4int16) set_v4int16(int idx, int val) { return set_v4w16(idx, val); }

INTRINSIC(v2int32) set_v2int32(int idx, int val) { return set_v2w32(idx, val); }

INTRINSIC(v2uint4) set_v2uint4(int idx, unsigned int val) {
  return set_v2w4(idx, val);
}
INTRINSIC(v4uint4) set_v4uint4(int idx, unsigned int val) {
  return (v4uint4)(short)set_v4w4(idx, val);
}
INTRINSIC(v8uint4) set_v8uint4(int idx, unsigned int val) {
  return (v8uint4)set_v8w4(idx, val);
}
INTRINSIC(v16uint4) set_v16uint4(int idx, unsigned int val) {
  return set_v16w4(idx, val);
}

INTRINSIC(v2uint8) set_v2uint8(int idx, unsigned int val) {
  return (v2uint8)(short)set_v2w8(idx, val);
}
INTRINSIC(v4uint8) set_v4uint8(int idx, unsigned int val) {
  return (v4uint8)set_v4w8(idx, val);
}
INTRINSIC(v8uint8) set_v8uint8(int idx, unsigned int val) {
  return set_v8w8(idx, val);
}

INTRINSIC(v2uint16) set_v2uint16(int idx, unsigned int val) {
  return (v2uint16)set_v2w16(idx, val);
}
INTRINSIC(v4uint16) set_v4uint16(int idx, unsigned int val) {
  return set_v4w16(idx, val);
}

INTRINSIC(v2uint32) set_v2uint32(int idx, unsigned int val) {
  return set_v2w32(idx, val);
}

INTRINSIC(v2float) set_v2float(int idx, float val) {
  return set_v2w32(idx, __builtin_bit_cast(unsigned int, val));
}

INTRINSIC(v2int4) insert(v2int4 v, int idx, int val) {
  return upd_v2w4(v, idx, val);
}
INTRINSIC(v4int4) insert(v4int4 v, int idx, int val) {
  return (v4int4)(short)upd_v4w4((short)v, idx, val);
}
INTRINSIC(v8int4) insert(v8int4 v, int idx, int val) {
  return (v8int4)upd_v8w4((int)v, idx, val);
}
INTRINSIC(v16int4) insert(v16int4 v, int idx, int val) {
  return upd_v16w4(v, idx, val);
}

INTRINSIC(v2int8) insert(v2int8 v, int idx, int val) {
  return (v2int8)(unsigned short)upd_v2w8((unsigned short)v, idx, val);
}
INTRINSIC(v4int8) insert(v4int8 v, int idx, int val) {
  return (v4int8)upd_v4w8((int)v, idx, val);
}
INTRINSIC(v8int8) insert(v8int8 v, int idx, int val) {
  return upd_v8w8(v, idx, val);
}

INTRINSIC(v2int16) insert(v2int16 v, int idx, int val) {
  return (v2int16)upd_v2w16((int)v, idx, val);
}
INTRINSIC(v4int16) insert(v4int16 v, int idx, int val) {
  return upd_v4w16(v, idx, val);
}

INTRINSIC(v2int32) insert(v2int32 v, int idx, int val) {
  return upd_v2w32(v, idx, val);
}
INTRINSIC(v2float) insert(v2float v, int idx, float val) {
  return upd_v2w32(v, idx, __builtin_bit_cast(unsigned int, val));
}

INTRINSIC(v2uint4) insert(v2uint4 v, int idx, unsigned int val) {
  return upd_v2w4(v, idx, val);
}
INTRINSIC(v4uint4) insert(v4uint4 v, int idx, unsigned int val) {
  return (v4uint4)(short)upd_v4w4((unsigned short)v, idx, val);
}
INTRINSIC(v8uint4) insert(v8uint4 v, int idx, unsigned int val) {
  return (v8uint4)upd_v8w4((unsigned int)v, idx, val);
}
INTRINSIC(v16uint4) insert(v16uint4 v, int idx, unsigned int val) {
  return upd_v16w4(v, idx, val);
}

INTRINSIC(v2uint8) insert(v2uint8 v, int idx, unsigned int val) {
  return (v2uint8)(unsigned short)upd_v2w8((unsigned short)v, idx, val);
}
INTRINSIC(v4uint8) insert(v4uint8 v, int idx, unsigned int val) {
  return (v4uint8)upd_v4w8((unsigned int)v, idx, val);
}
INTRINSIC(v8uint8) insert(v8uint8 v, int idx, unsigned int val) {
  return upd_v8w8(v, idx, val);
}

INTRINSIC(v2uint16) insert(v2uint16 v, int idx, unsigned int val) {
  return (v2uint16)upd_v2w16((unsigned int)v, idx, val);
}
INTRINSIC(v4uint16) insert(v4uint16 v, int idx, unsigned int val) {
  return upd_v4w16(v, idx, val);
}

INTRINSIC(v2uint32) insert(v2uint32 v, int idx, unsigned int val) {
  return upd_v2w32(v, idx, val);
}

INTRINSIC(int) extract_elem(v2int4 v, int idx) { return ext_v2w4(v, idx); }
INTRINSIC(int) extract_elem(v4int4 v, int idx) {
  return ext_v4w4((short)v, idx);
}
INTRINSIC(int) extract_elem(v8int4 v, int idx) { return ext_v8w4((int)v, idx); }
INTRINSIC(int) extract_elem(v16int4 v, int idx) { return ext_v16w4(v, idx); }

INTRINSIC(int) extract_elem(v2int8 v, int idx) {
  return ext_v2w8((short)v, idx);
}
INTRINSIC(int) extract_elem(v4int8 v, int idx) { return ext_v4w8((int)v, idx); }
INTRINSIC(int) extract_elem(v8int8 v, int idx) { return ext_v8w8(v, idx); }

INTRINSIC(int) extract_elem(v2int16 v, int idx) {
  return ext_v2w16((int)v, idx);
}
INTRINSIC(int) extract_elem(v4int16 v, int idx) { return ext_v4w16(v, idx); }

INTRINSIC(int) extract_elem(v2int32 v, int idx) { return ext_v2w32(v, idx); }

INTRINSIC(float) extract_elem(v2float v, int idx) {
  return __builtin_bit_cast(float, ext_v2w32(v, idx));
}

INTRINSIC(unsigned int) extract_elem(v2uint4 v, int idx) {
  return ext_v2u4(v, idx);
}
INTRINSIC(unsigned int) extract_elem(v4uint4 v, int idx) {
  return ext_v4u4((unsigned short)v, idx);
}
INTRINSIC(unsigned int) extract_elem(v8uint4 v, int idx) {
  return ext_v8u4((unsigned int)v, idx);
}
INTRINSIC(unsigned int) extract_elem(v16uint4 v, int idx) {
  return ext_v16u4(v, idx);
}

INTRINSIC(unsigned int) extract_elem(v2uint8 v, int idx) {
  return ext_v2u8((unsigned short)v, idx);
}
INTRINSIC(unsigned int) extract_elem(v4uint8 v, int idx) {
  return ext_v4u8((unsigned int)v, idx);
}
INTRINSIC(unsigned int) extract_elem(v8uint8 v, int idx) {
  return ext_v8u8(v, idx);
}

INTRINSIC(unsigned int) extract_elem(v2uint16 v, int idx) {
  return ext_v2u16((unsigned int)v, idx);
}
INTRINSIC(unsigned int) extract_elem(v4uint16 v, int idx) {
  return ext_v4u16(v, idx);
}

INTRINSIC(unsigned int) extract_elem(v2uint32 v, int idx) {
  return ext_v2u32(v, idx);
}

/** @defgroup intr_scalarop_updext Scalar updates and extracts
  @ingroup intr_scalarop

*/

//!   @name Scalar updates and extracts
INTRINSIC(unsigned long long)
insert(unsigned long long a, int idx, unsigned int b) {
  v2uint32 temp = (v2uint32)a;
  temp[idx] = b;
  return (unsigned long long)temp;
}
INTRINSIC(unsigned long long) set_uint64(int idx, unsigned int b) {
  v2uint32 temp;
  temp[idx] = b;
  return (unsigned long long)temp;
}
INTRINSIC(unsigned int) extract_uint32(unsigned long long a, int idx) {
  v2uint32 temp = (v2uint32)a;
  return temp[idx];
}
INTRINSIC(unsigned long long) concat(unsigned int a, unsigned int b) {
  return insert(set_uint64(a, 0), 1, b);
}

// Helpers of the extract, insert and set primitives below for an index that is
// not a compile-time constant. The index only goes into shift amounts and
// select masks, as branches on it would prevent the surrounding loop from being
// pipelined.

// Rotate a so that its byte at the given offset becomes byte 0.
INTRINSIC(v16int32) rotate_512(v16int32 a, int offset) {
  return __builtin_aie4_vshift_I512_I512(a, a, 0, offset);
}

// Take the lanes of b whose mask bit is set and the other lanes of a.
INTRINSIC(v16int32) select_512(v16int32 a, v16int32 b, unsigned int mask) {
  return __builtin_aie4_vadd32_mask_512(a, b, __SIGN_UNSIGNED, VSEL, mask,
                                        FP32_PAR_ORDER);
}

// Apply the same mask to both halves.
INTRINSIC(v32int32) select_1024(v32int32 a, v32int32 b, unsigned int mask) {
  v16int32 a_lo = __builtin_shufflevector(a, a, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9,
                                          10, 11, 12, 13, 14, 15);
  v16int32 a_hi = __builtin_shufflevector(a, a, 16, 17, 18, 19, 20, 21, 22, 23,
                                          24, 25, 26, 27, 28, 29, 30, 31);
  v16int32 b_lo = __builtin_shufflevector(b, b, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9,
                                          10, 11, 12, 13, 14, 15);
  v16int32 b_hi = __builtin_shufflevector(b, b, 16, 17, 18, 19, 20, 21, 22, 23,
                                          24, 25, 26, 27, 28, 29, 30, 31);
  v16int32 lo = select_512(a_lo, b_lo, mask);
  v16int32 hi = select_512(a_hi, b_hi, mask);
  return __builtin_shufflevector(lo, hi, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11,
                                 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23,
                                 24, 25, 26, 27, 28, 29, 30, 31);
}

// Copy b to all the 128-bit subvectors.
INTRINSIC(v16int32) broadcast_128_512(v4int32 b) {
  v16int32 tmp = __builtin_shufflevector(b, b, 0, 1, 2, 3, -1, -1, -1, -1, -1,
                                         -1, -1, -1, -1, -1, -1, -1);
  return __builtin_aie4_vextract_broadcast128_I512(tmp, 0);
}

// Generic extract primitives
INTRINSIC(v8int32) extract_256_512(v16int32 a, int idx) {
  if (!__builtin_constant_p(idx)) {
    v16int32 tmp = rotate_512(a, (idx & 1) * 32);
    return __builtin_shufflevector(tmp, tmp, 0, 1, 2, 3, 4, 5, 6, 7);
  }
  if (idx % 2 == 0)
    return __builtin_shufflevector(a, a, 0, 1, 2, 3, 4, 5, 6, 7);
  else
    return __builtin_shufflevector(a, a, 8, 9, 10, 11, 12, 13, 14, 15);
}

INTRINSIC(v16int32) extract_512_1024(v32int32 a, int idx) {
  if (!__builtin_constant_p(idx)) {
    v16int32 lo = __builtin_shufflevector(a, a, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9,
                                          10, 11, 12, 13, 14, 15);
    v16int32 hi = __builtin_shufflevector(a, a, 16, 17, 18, 19, 20, 21, 22, 23,
                                          24, 25, 26, 27, 28, 29, 30, 31);
    return select_512(lo, hi, -(idx & 1));
  }
  if (idx % 2 == 0)
    return __builtin_shufflevector(a, a, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11,
                                   12, 13, 14, 15);
  else
    return __builtin_shufflevector(a, a, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25,
                                   26, 27, 28, 29, 30, 31);
}

INTRINSIC(v8int32) extract_256_1024(v32int32 a, int idx) {
  if (!__builtin_constant_p(idx))
    return extract_256_512(extract_512_1024(a, idx >> 1), idx);
  if (idx % 4 == 0)
    return __builtin_shufflevector(a, a, 0, 1, 2, 3, 4, 5, 6, 7);
  if (idx % 4 == 1)
    return __builtin_shufflevector(a, a, 8, 9, 10, 11, 12, 13, 14, 15);
  if (idx % 4 == 2)
    return __builtin_shufflevector(a, a, 16, 17, 18, 19, 20, 21, 22, 23);
  else
    return __builtin_shufflevector(a, a, 24, 25, 26, 27, 28, 29, 30, 31);
}

INTRINSIC(v16acc64) extract_ACC1024_ACC2048(v32acc64 a, int idx) {
  if (!__builtin_constant_p(idx)) {
    v16acc64 lo = __builtin_shufflevector(a, a, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9,
                                          10, 11, 12, 13, 14, 15);
    v16acc64 hi = __builtin_shufflevector(a, a, 16, 17, 18, 19, 20, 21, 22, 23,
                                          24, 25, 26, 27, 28, 29, 30, 31);
    return select_1024(lo, hi, -(idx & 1));
  }
  if (idx % 2 == 0)
    return __builtin_shufflevector(a, a, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11,
                                   12, 13, 14, 15);
  else
    return __builtin_shufflevector(a, a, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25,
                                   26, 27, 28, 29, 30, 31);
}

INTRINSIC(v8acc64) extract_ACC512_ACC2048(v32acc64 a, int idx) {
  if (!__builtin_constant_p(idx))
    return extract_512_1024(extract_ACC1024_ACC2048(a, idx >> 1), idx);
  if (idx % 4 == 0)
    return __builtin_shufflevector(a, a, 0, 1, 2, 3, 4, 5, 6, 7);
  if (idx % 4 == 1)
    return __builtin_shufflevector(a, a, 8, 9, 10, 11, 12, 13, 14, 15);
  if (idx % 4 == 2)
    return __builtin_shufflevector(a, a, 16, 17, 18, 19, 20, 21, 22, 23);
  else
    return __builtin_shufflevector(a, a, 24, 25, 26, 27, 28, 29, 30, 31);
}

// Generic insert primitives
INTRINSIC(v16int32) insert_256_512(v16int32 a, int idx, v8int32 b) {
  if (!__builtin_constant_p(idx)) {
    v16int32 tmp = __builtin_shufflevector(b, b, 0, 1, 2, 3, 4, 5, 6, 7, 0, 1,
                                           2, 3, 4, 5, 6, 7);
    return select_512(a, tmp, 0xffu << ((idx & 1) * 8));
  }
  v8int32 undef;
  v16int32 tmp = __builtin_shufflevector(b, undef, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9,
                                         10, 11, 12, 13, 14, 15);
  if (idx % 2 == 0)
    return __builtin_shufflevector(tmp, a, 0, 1, 2, 3, 4, 5, 6, 7, 24, 25, 26,
                                   27, 28, 29, 30, 31);
  // insert into upper half
  return __builtin_shufflevector(a, tmp, 0, 1, 2, 3, 4, 5, 6, 7, 16, 17, 18, 19,
                                 20, 21, 22, 23);
}

INTRINSIC(v32int32) insert_512_1024(v32int32 a, int idx, v16int32 b) {
  if (!__builtin_constant_p(idx)) {
    v16int32 lo = __builtin_shufflevector(a, a, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9,
                                          10, 11, 12, 13, 14, 15);
    v16int32 hi = __builtin_shufflevector(a, a, 16, 17, 18, 19, 20, 21, 22, 23,
                                          24, 25, 26, 27, 28, 29, 30, 31);
    lo = select_512(b, lo, -(idx & 1));
    hi = select_512(hi, b, -(idx & 1));
    return __builtin_shufflevector(lo, hi, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11,
                                   12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22,
                                   23, 24, 25, 26, 27, 28, 29, 30, 31);
  }
  v16int32 undef;
  v32int32 tmp = __builtin_shufflevector(
      b, undef, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17,
      18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31);
  if (idx % 2 == 0)
    return __builtin_shufflevector(tmp, a, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11,
                                   12, 13, 14, 15, 48, 49, 50, 51, 52, 53, 54,
                                   55, 56, 57, 58, 59, 60, 61, 62, 63);
  // insert into upper half
  return __builtin_shufflevector(a, tmp, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11,
                                 12, 13, 14, 15, 32, 33, 34, 35, 36, 37, 38, 39,
                                 40, 41, 42, 43, 44, 45, 46, 47);
}

INTRINSIC(v32int32) insert_256_1024(v32int32 a, int idx, v8int32 b) {
  if (!__builtin_constant_p(idx)) {
    v16int32 lo = __builtin_shufflevector(a, a, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9,
                                          10, 11, 12, 13, 14, 15);
    v16int32 hi = __builtin_shufflevector(a, a, 16, 17, 18, 19, 20, 21, 22, 23,
                                          24, 25, 26, 27, 28, 29, 30, 31);
    v16int32 tmp = __builtin_shufflevector(b, b, 0, 1, 2, 3, 4, 5, 6, 7, 0, 1,
                                           2, 3, 4, 5, 6, 7);
    unsigned int mask = 0xffu << ((idx & 3) * 8);
    lo = select_512(lo, tmp, mask);
    hi = select_512(hi, tmp, mask >> 16);
    return __builtin_shufflevector(lo, hi, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11,
                                   12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22,
                                   23, 24, 25, 26, 27, 28, 29, 30, 31);
  }
  v8int32 undef_256;
  v16int32 undef_512;
  v16int32 tmp_512 = __builtin_shufflevector(b, undef_256, 0, 1, 2, 3, 4, 5, 6,
                                             7, 8, 9, 10, 11, 12, 13, 14, 15);
  v32int32 tmp_1024 = __builtin_shufflevector(
      tmp_512, undef_512, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15,
      16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31);
  if (idx % 4 == 0)
    return __builtin_shufflevector(tmp_1024, a, 0, 1, 2, 3, 4, 5, 6, 7, 40, 41,
                                   42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52,
                                   53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63);
  if (idx % 4 == 1)
    return __builtin_shufflevector(tmp_1024, a, 32, 33, 34, 35, 36, 37, 38, 39,
                                   0, 1, 2, 3, 4, 5, 6, 7, 48, 49, 50, 51, 52,
                                   53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63);
  if (idx % 4 == 2)
    return __builtin_shufflevector(tmp_1024, a, 32, 33, 34, 35, 36, 37, 38, 39,
                                   40, 41, 42, 43, 44, 45, 46, 47, 0, 1, 2, 3,
                                   4, 5, 6, 7, 56, 57, 58, 59, 60, 61, 62, 63);
  else
    return __builtin_shufflevector(tmp_1024, a, 32, 33, 34, 35, 36, 37, 38, 39,
                                   40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50,
                                   51, 52, 53, 54, 55, 0, 1, 2, 3, 4, 5, 6, 7);
}

// Generic 128-bit insert primitives
INTRINSIC(v8int32) insert_128_256(v8int32 a, int idx, v4int32 b) {
  if (!__builtin_constant_p(idx)) {
    v16int32 tmp = __builtin_shufflevector(a, a, 0, 1, 2, 3, 4, 5, 6, 7, -1, -1,
                                           -1, -1, -1, -1, -1, -1);
    tmp = select_512(tmp, broadcast_128_512(b), 0xfu << ((idx & 1) * 4));
    return __builtin_shufflevector(tmp, tmp, 0, 1, 2, 3, 4, 5, 6, 7);
  }
  v4int32 undef;
  v8int32 tmp = __builtin_shufflevector(b, undef, 0, 1, 2, 3, 4, 5, 6, 7);
  if (idx % 2 == 0)
    return __builtin_shufflevector(tmp, a, 0, 1, 2, 3, 12, 13, 14, 15);
  else
    return __builtin_shufflevector(a, tmp, 0, 1, 2, 3, 8, 9, 10, 11);
}

INTRINSIC(v16int32) insert_128_512(v16int32 a, int idx, v4int32 b) {
  if (!__builtin_constant_p(idx))
    return select_512(a, broadcast_128_512(b), 0xfu << ((idx & 3) * 4));
  v4int32 undef_128;
  v8int32 undef_256;
  v8int32 tmp_256 =
      __builtin_shufflevector(b, undef_128, 0, 1, 2, 3, 4, 5, 6, 7);
  v16int32 tmp_512 = __builtin_shufflevector(
      tmp_256, undef_256, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15);
  if (idx % 4 == 0)
    return __builtin_shufflevector(tmp_512, a, 0, 1, 2, 3, 20, 21, 22, 23, 24,
                                   25, 26, 27, 28, 29, 30, 31);
  if (idx % 4 == 1)
    return __builtin_shufflevector(tmp_512, a, 16, 17, 18, 19, 0, 1, 2, 3, 24,
                                   25, 26, 27, 28, 29, 30, 31);
  if (idx % 4 == 2)
    return __builtin_shufflevector(tmp_512, a, 16, 17, 18, 19, 20, 21, 22, 23,
                                   0, 1, 2, 3, 28, 29, 30, 31);
  else
    return __builtin_shufflevector(tmp_512, a, 16, 17, 18, 19, 20, 21, 22, 23,
                                   24, 25, 26, 27, 0, 1, 2, 3);
}

// Generic 128-bit set primitives
INTRINSIC(v8int32) set_128_256(int idx, v4int32 b) {
  if (!__builtin_constant_p(idx)) {
    // The other subvectors are undefined.
    v16int32 tmp = broadcast_128_512(b);
    return __builtin_shufflevector(tmp, tmp, 0, 1, 2, 3, 4, 5, 6, 7);
  }
  v4int32 tmp;
  if (idx % 2 == 0)
    return __builtin_shufflevector(b, tmp, 0, 1, 2, 3, 4, 5, 6, 7);
  else
    return __builtin_shufflevector(tmp, b, 0, 1, 2, 3, 4, 5, 6, 7);
}

INTRINSIC(v16int32) set_128_512(int idx, v4int32 b) {
  if (!__builtin_constant_p(idx)) {
    // The other subvectors are undefined.
    return broadcast_128_512(b);
  }
  v4int32 tmp;
  v8int32 tmp2;
  v8int32 tmp3;
  if (idx % 4 == 0) {
    tmp2 = __builtin_shufflevector(b, tmp, 0, 1, 2, 3, 4, 5, 6, 7);
    return __builtin_shufflevector(tmp2, tmp3, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10,
                                   11, 12, 13, 14, 15);
  }
  if (idx % 4 == 1) {
    tmp2 = __builtin_shufflevector(tmp, b, 0, 1, 2, 3, 4, 5, 6, 7);
    return __builtin_shufflevector(tmp2, tmp3, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10,
                                   11, 12, 13, 14, 15);
  }
  if (idx % 4 == 2) {
    tmp2 = __builtin_shufflevector(b, tmp, 0, 1, 2, 3, 4, 5, 6, 7);
    return __builtin_shufflevector(tmp3, tmp2, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10,
                                   11, 12, 13, 14, 15);
  } else {
    tmp2 = __builtin_shufflevector(tmp, b, 0, 1, 2, 3, 4, 5, 6, 7);
    return __builtin_shufflevector(tmp3, tmp2, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10,
                                   11, 12, 13, 14, 15);
  }
}
// Generic 128-bit concat primitives
INTRINSIC(v8int32) concat_128_256(v4int32 a0, v4int32 a1) {
  return __builtin_shufflevector(a0, a1, 0, 1, 2, 3, 4, 5, 6, 7);
}
INTRINSIC(v16int32)
concat_128_512(v4int32 a0, v4int32 a1, v4int32 a2, v4int32 a3) {
  v8int32 res_hi;
  v8int32 res_lo;
  res_hi = __builtin_shufflevector(a0, a1, 0, 1, 2, 3, 4, 5, 6, 7);
  res_lo = __builtin_shufflevector(a2, a3, 0, 1, 2, 3, 4, 5, 6, 7);
  return __builtin_shufflevector(res_hi, res_lo, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9,
                                 10, 11, 12, 13, 14, 15);
}

INTRINSIC(v32acc64) insert_ACC1024_ACC2048(v32acc64 a, int idx, v16acc64 b) {
  if (!__builtin_constant_p(idx)) {
    v16acc64 lo = __builtin_shufflevector(a, a, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9,
                                          10, 11, 12, 13, 14, 15);
    v16acc64 hi = __builtin_shufflevector(a, a, 16, 17, 18, 19, 20, 21, 22, 23,
                                          24, 25, 26, 27, 28, 29, 30, 31);
    lo = select_1024(b, lo, -(idx & 1));
    hi = select_1024(hi, b, -(idx & 1));
    return __builtin_shufflevector(lo, hi, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11,
                                   12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22,
                                   23, 24, 25, 26, 27, 28, 29, 30, 31);
  }
  v32acc64 tmp = __builtin_shufflevector(
      b, b, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, -1, -1, -1,
      -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1);
  if (idx % 2 == 0)
    return __builtin_shufflevector(tmp, a, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11,
                                   12, 13, 14, 15, 48, 49, 50, 51, 52, 53, 54,
                                   55, 56, 57, 58, 59, 60, 61, 62, 63);

  // insert into upper half
  return __builtin_shufflevector(a, tmp, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11,
                                 12, 13, 14, 15, 32, 33, 34, 35, 36, 37, 38, 39,
                                 40, 41, 42, 43, 44, 45, 46, 47);
}

INTRINSIC(v32acc64) insert_ACC512_ACC2048(v32acc64 a, int idx, v8acc64 b) {
  if (!__builtin_constant_p(idx)) {
    v8acc64 a0 = __builtin_shufflevector(a, a, 0, 1, 2, 3, 4, 5, 6, 7);
    v8acc64 a1 = __builtin_shufflevector(a, a, 8, 9, 10, 11, 12, 13, 14, 15);
    v8acc64 a2 = __builtin_shufflevector(a, a, 16, 17, 18, 19, 20, 21, 22, 23);
    v8acc64 a3 = __builtin_shufflevector(a, a, 24, 25, 26, 27, 28, 29, 30, 31);
    idx &= 3;
    a0 = select_512(a0, b, -(idx == 0));
    a1 = select_512(a1, b, -(idx == 1));
    a2 = select_512(a2, b, -(idx == 2));
    a3 = select_512(a3, b, -(idx == 3));
    v16acc64 lo = __builtin_shufflevector(a0, a1, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9,
                                          10, 11, 12, 13, 14, 15);
    v16acc64 hi = __builtin_shufflevector(a2, a3, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9,
                                          10, 11, 12, 13, 14, 15);
    return __builtin_shufflevector(lo, hi, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11,
                                   12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22,
                                   23, 24, 25, 26, 27, 28, 29, 30, 31);
  }
  v16acc64 tmp_1024 = __builtin_shufflevector(b, b, 0, 1, 2, 3, 4, 5, 6, 7, -1,
                                              -1, -1, -1, -1, -1, -1, -1);
  v32acc64 tmp_2048 = __builtin_shufflevector(
      tmp_1024, tmp_1024, 0, 1, 2, 3, 4, 5, 6, 7, -1, -1, -1, -1, -1, -1, -1,
      -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1);
  if (idx % 4 == 0)
    return __builtin_shufflevector(tmp_2048, a, 0, 1, 2, 3, 4, 5, 6, 7, 40, 41,
                                   42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52,
                                   53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63);
  if (idx % 4 == 1)
    return __builtin_shufflevector(a, tmp_2048, 0, 1, 2, 3, 4, 5, 6, 7, 32, 33,
                                   34, 35, 36, 37, 38, 39, 16, 17, 18, 19, 20,
                                   21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31);
  if (idx % 4 == 2)
    return __builtin_shufflevector(a, tmp_2048, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9,
                                   10, 11, 12, 13, 14, 15, 32, 33, 34, 35, 36,
                                   37, 38, 39, 24, 25, 26, 27, 28, 29, 30, 31);
  else
    return __builtin_shufflevector(a, tmp_2048, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9,
                                   10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20,
                                   21, 22, 23, 32, 33, 34, 35, 36, 37, 38, 39);
}

// Generic set primitives
INTRINSIC(v16int32) set_256_512(int idx, v8int32 b) {
  if (!__builtin_constant_p(idx)) {
    // The other subvectors are undefined.
    return __builtin_shufflevector(b, b, 0, 1, 2, 3, 4, 5, 6, 7, 0, 1, 2, 3, 4,
                                   5, 6, 7);
  }
  v8int32 tmp;
  if (idx % 2 == 0)
    return __builtin_shufflevector(b, tmp, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11,
                                   12, 13, 14, 15);
  else
    return __builtin_shufflevector(tmp, b, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11,
                                   12, 13, 14, 15);
}

INTRINSIC(v32int32) set_512_1024(int idx, v16int32 b) {
  if (!__builtin_constant_p(idx)) {
    // The other subvectors are undefined.
    return __builtin_shufflevector(b, b, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11,
                                   12, 13, 14, 15, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9,
                                   10, 11, 12, 13, 14, 15);
  }
  v16int32 tmp;
  if (idx % 2 == 0)
    return __builtin_shufflevector(b, tmp, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11,
                                   12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22,
                                   23, 24, 25, 26, 27, 28, 29, 30, 31);
  else
    return __builtin_shufflevector(tmp, b, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11,
                                   12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22,
                                   23, 24, 25, 26, 27, 28, 29, 30, 31);
}

INTRINSIC(v32int32) set_256_1024(int idx, v8int32 b) {
  if (!__builtin_constant_p(idx)) {
    // The other subvectors are undefined.
    return __builtin_shufflevector(b, b, 0, 1, 2, 3, 4, 5, 6, 7, 0, 1, 2, 3, 4,
                                   5, 6, 7, 0, 1, 2, 3, 4, 5, 6, 7, 0, 1, 2, 3,
                                   4, 5, 6, 7);
  }
  v8int32 tmp;
  v16int32 tmp2;
  v16int32 tmp3;
  if (idx % 4 == 0) {
    tmp2 = __builtin_shufflevector(b, tmp, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11,
                                   12, 13, 14, 15);
    return __builtin_shufflevector(tmp2, tmp3, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10,
                                   11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21,
                                   22, 23, 24, 25, 26, 27, 28, 29, 30, 31);
  }
  if (idx % 4 == 1) {
    tmp2 = __builtin_shufflevector(tmp, b, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11,
                                   12, 13, 14, 15);
    return __builtin_shufflevector(tmp2, tmp3, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10,
                                   11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21,
                                   22, 23, 24, 25, 26, 27, 28, 29, 30, 31);
  }
  if (idx % 4 == 2) {
    tmp2 = __builtin_shufflevector(b, tmp, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11,
                                   12, 13, 14, 15);
    return __builtin_shufflevector(tmp3, tmp2, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10,
                                   11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21,
                                   22, 23, 24, 25, 26, 27, 28, 29, 30, 31);
  } else {
    tmp2 = __builtin_shufflevector(tmp, b, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11,
                                   12, 13, 14, 15);
    return __builtin_shufflevector(tmp3, tmp2, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10,
                                   11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21,
                                   22, 23, 24, 25, 26, 27, 28, 29, 30, 31);
  }
}

INTRINSIC(v32acc64) set_ACC1024_ACC2048(int idx, v16acc64 b) {
  if (!__builtin_constant_p(idx)) {
    // The other subvectors are undefined.
    return __builtin_shufflevector(b, b, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11,
                                   12, 13, 14, 15, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9,
                                   10, 11, 12, 13, 14, 15);
  }
  if (idx % 2 == 0)
    return __builtin_shufflevector(b, b, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11,
                                   12, 13, 14, 15, -1, -1, -1, -1, -1, -1, -1,
                                   -1, -1, -1, -1, -1, -1, -1, -1, -1);
  else
    return __builtin_shufflevector(b, b, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
                                   -1, -1, -1, -1, -1, -1, 0, 1, 2, 3, 4, 5, 6,
                                   7, 8, 9, 10, 11, 12, 13, 14, 15);
}

INTRINSIC(v32acc64) set_ACC512_ACC2048(int idx, v8acc64 b) {
  if (!__builtin_constant_p(idx)) {
    // The other subvectors are undefined.
    return __builtin_shufflevector(b, b, 0, 1, 2, 3, 4, 5, 6, 7, 0, 1, 2, 3, 4,
                                   5, 6, 7, 0, 1, 2, 3, 4, 5, 6, 7, 0, 1, 2, 3,
                                   4, 5, 6, 7);
  }
  v16acc64 tmp = __builtin_shufflevector(b, b, 0, 1, 2, 3, 4, 5, 6, 7, -1, -1,
                                         -1, -1, -1, -1, -1, -1);

  if (idx % 4 == 0)
    return __builtin_shufflevector(tmp, tmp, 0, 1, 2, 3, 4, 5, 6, 7, -1, -1, -1,
                                   -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
                                   -1, -1, -1, -1, -1, -1, -1, -1, -1, -1);
  if (idx % 4 == 1)
    return __builtin_shufflevector(tmp, tmp, -1, -1, -1, -1, -1, -1, -1, -1, 0,
                                   1, 2, 3, 4, 5, 6, 7, -1, -1, -1, -1, -1, -1,
                                   -1, -1, -1, -1, -1, -1, -1, -1, -1, -1);
  if (idx % 4 == 2)
    return __builtin_shufflevector(tmp, tmp, -1, -1, -1, -1, -1, -1, -1, -1, -1,
                                   -1, -1, -1, -1, -1, -1, -1, 0, 1, 2, 3, 4, 5,
                                   6, 7, -1, -1, -1, -1, -1, -1, -1, -1);
  else
    return __builtin_shufflevector(tmp, tmp, -1, -1, -1, -1, -1, -1, -1, -1, -1,
                                   -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
                                   -1, -1, -1, -1, 0, 1, 2, 3, 4, 5, 6, 7);
}

// Generic concat primitives
INTRINSIC(v16int32) concat_256_512(v8int32 a0, v8int32 a1) {
  return __builtin_shufflevector(a0, a1, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11,
                                 12, 13, 14, 15);
}

INTRINSIC(v32int32) concat_512_1024(v16int32 a0, v16int32 a1) {
  return __builtin_shufflevector(a0, a1, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11,
                                 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23,
                                 24, 25, 26, 27, 28, 29, 30, 31);
}

INTRINSIC(v32int32)
concat_256_1024(v8int32 a0, v8int32 a1, v8int32 a2, v8int32 a3) {
  v16int32 res_hi;
  v16int32 res_lo;
  res_hi = __builtin_shufflevector(a0, a1, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11,
                                   12, 13, 14, 15);
  res_lo = __builtin_shufflevector(a2, a3, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11,
                                   12, 13, 14, 15);
  return __builtin_shufflevector(res_hi, res_lo, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9,
                                 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21,
                                 22, 23, 24, 25, 26, 27, 28, 29, 30, 31);
}

INTRINSIC(v32acc64) concat_ACC1024_ACC2048(v16acc64 a0, v16acc64 a1) {
  return __builtin_shufflevector(a0, a1, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11,
                                 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23,
                                 24, 25, 26, 27, 28, 29, 30, 31);
}

INTRINSIC(v32acc64)
concat_ACC512_ACC2048(v8acc64 a0, v8acc64 a1, v8acc64 a2, v8acc64 a3) {
  v16acc64 res_hi;
  v16acc64 res_lo;
  res_lo = __builtin_shufflevector(a0, a1, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11,
                                   12, 13, 14, 15);
  res_hi = __builtin_shufflevector(a2, a3, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11,
                                   12, 13, 14, 15);
  return __builtin_shufflevector(res_lo, res_hi, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9,
                                 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21,
                                 22, 23, 24, 25, 26, 27, 28, 29, 30, 31);
}

// Conversions

// v128uint4

INTRINSIC(v64uint4) extract_v64uint4(v128uint4 a, int idx) {
  return extract_256_512(a, idx);
}

INTRINSIC(v128uint4) insert(v128uint4 a, int idx, v64uint4 b) {
  return insert_256_512(a, idx, b);
}

INTRINSIC(v128uint4) set_v128uint4(int idx, v64uint4 b) {
  return set_256_512(idx, b);
}

INTRINSIC(v128uint4) concat(v64uint4 a0, v64uint4 a1) {
  return concat_256_512(a0, a1);
}

// v128int4

INTRINSIC(v64int4) extract_v64int4(v128int4 a, int idx) {
  return extract_256_512(a, idx);
}

INTRINSIC(v128int4) insert(v128int4 a, int idx, v64int4 b) {
  return insert_256_512(a, idx, b);
}

INTRINSIC(v128int4) set_v128int4(int idx, v64int4 b) {
  return set_256_512(idx, b);
}

INTRINSIC(v128int4) concat(v64int4 a0, v64int4 a1) {
  return concat_256_512(a0, a1);
}

// v64uint8

INTRINSIC(v32uint8) extract_v32uint8(v64uint8 a, int idx) {
  return extract_256_512(a, idx);
}

INTRINSIC(v64uint8) insert(v64uint8 a, int idx, v32uint8 b) {
  return insert_256_512(a, idx, b);
}

INTRINSIC(v64uint8) set_v64uint8(int idx, v32uint8 b) {
  return set_256_512(idx, b);
}

INTRINSIC(v64uint8) concat(v32uint8 a0, v32uint8 a1) {
  return concat_256_512(a0, a1);
}

// v64int8

INTRINSIC(v32int8) extract_v32int8(v64int8 a, int idx) {
  return extract_256_512(a, idx);
}

INTRINSIC(v64int8) insert(v64int8 a, int idx, v32int8 b) {
  return insert_256_512(a, idx, b);
}

INTRINSIC(v64int8) set_v64int8(int idx, v32int8 b) {
  return set_256_512(idx, b);
}

INTRINSIC(v64int8) concat(v32int8 a0, v32int8 a1) {
  return concat_256_512(a0, a1);
}

// v256int1

INTRINSIC(v256int1) extract_v256int1(v512int1 a, int idx) {
  return {extract_256_512(a.data, idx)};
}

INTRINSIC(v512int1) set_v512int1(int idx, v256int1 b) {
  return {set_256_512(idx, b.data)};
}

// v256uint1

INTRINSIC(v256uint1) extract_v256uint1(v512uint1 a, int idx) {
  return {extract_256_512(a.data, idx)};
}

INTRINSIC(v512uint1) set_v512uint1(int idx, v256uint1 b) {
  return {set_256_512(idx, b.data)};
}

// v128int2

INTRINSIC(v128int2) extract_v128int2(v256int2 a, int idx) {
  return {extract_256_512(a.data, idx)};
}

INTRINSIC(v256int2) set_v256int2(int idx, v128int2 b) {
  return {set_256_512(idx, b.data)};
}

// v128uint2

INTRINSIC(v128uint2) extract_v128uint2(v256uint2 a, int idx) {
  return {extract_256_512(a.data, idx)};
}

INTRINSIC(v256uint2) set_v256uint2(int idx, v128uint2 b) {
  return {set_256_512(idx, b.data)};
}

// v512int1 (1024-bit)

INTRINSIC(v256int1) extract_v256int1(v1024int1 a, int idx) {
  return {extract_256_1024(a.data, idx)};
}

INTRINSIC(v512int1) extract_v512int1(v1024int1 a, int idx) {
  return {extract_512_1024(a.data, idx)};
}

INTRINSIC(v1024int1) insert(v1024int1 a, int idx, v512int1 b) {
  return {insert_512_1024(a.data, idx, b.data)};
}

INTRINSIC(v1024int1) insert(v1024int1 a, int idx, v256int1 b) {
  return {insert_256_1024(a.data, idx, b.data)};
}

INTRINSIC(v1024int1) set_v1024int1(int idx, v512int1 b) {
  return {set_512_1024(idx, b.data)};
}

INTRINSIC(v1024int1) set_v1024int1(int idx, v256int1 b) {
  return {set_256_1024(idx, b.data)};
}

INTRINSIC(v1024int1) concat(v512int1 a0, v512int1 a1) {
  return {concat_512_1024(a0.data, a1.data)};
}

INTRINSIC(v1024int1)
concat(v256int1 a0, v256int1 a1, v256int1 a2, v256int1 a3) {
  return {concat_256_1024(a0.data, a1.data, a2.data, a3.data)};
}

// v512uint1 (1024-bit)

INTRINSIC(v256uint1) extract_v256uint1(v1024uint1 a, int idx) {
  return {extract_256_1024(a.data, idx)};
}

INTRINSIC(v512uint1) extract_v512uint1(v1024uint1 a, int idx) {
  return {extract_512_1024(a.data, idx)};
}

INTRINSIC(v1024uint1) insert(v1024uint1 a, int idx, v512uint1 b) {
  return {insert_512_1024(a.data, idx, b.data)};
}

INTRINSIC(v1024uint1) insert(v1024uint1 a, int idx, v256uint1 b) {
  return {insert_256_1024(a.data, idx, b.data)};
}

INTRINSIC(v1024uint1) set_v1024uint1(int idx, v512uint1 b) {
  return {set_512_1024(idx, b.data)};
}

INTRINSIC(v1024uint1) set_v1024uint1(int idx, v256uint1 b) {
  return {set_256_1024(idx, b.data)};
}

INTRINSIC(v1024uint1) concat(v512uint1 a0, v512uint1 a1) {
  return {concat_512_1024(a0.data, a1.data)};
}

INTRINSIC(v1024uint1)
concat(v256uint1 a0, v256uint1 a1, v256uint1 a2, v256uint1 a3) {
  return {concat_256_1024(a0.data, a1.data, a2.data, a3.data)};
}

// v256int2 (from 1024-bit v512int2)

INTRINSIC(v128int2) extract_v128int2(v512int2 a, int idx) {
  return {extract_256_1024(a.data, idx)};
}

INTRINSIC(v256int2) extract_v256int2(v512int2 a, int idx) {
  return {extract_512_1024(a.data, idx)};
}

INTRINSIC(v512int2) insert(v512int2 a, int idx, v256int2 b) {
  return {insert_512_1024(a.data, idx, b.data)};
}

INTRINSIC(v512int2) insert(v512int2 a, int idx, v128int2 b) {
  return {insert_256_1024(a.data, idx, b.data)};
}

INTRINSIC(v512int2) set_v512int2(int idx, v256int2 b) {
  return {set_512_1024(idx, b.data)};
}

INTRINSIC(v512int2) set_v512int2(int idx, v128int2 b) {
  return {set_256_1024(idx, b.data)};
}

INTRINSIC(v512int2) concat(v256int2 a0, v256int2 a1) {
  return {concat_512_1024(a0.data, a1.data)};
}

INTRINSIC(v512int2)
concat(v128int2 a0, v128int2 a1, v128int2 a2, v128int2 a3) {
  return {concat_256_1024(a0.data, a1.data, a2.data, a3.data)};
}

// v256uint2 (from 1024-bit v512uint2)

INTRINSIC(v128uint2) extract_v128uint2(v512uint2 a, int idx) {
  return {extract_256_1024(a.data, idx)};
}

INTRINSIC(v256uint2) extract_v256uint2(v512uint2 a, int idx) {
  return {extract_512_1024(a.data, idx)};
}

INTRINSIC(v512uint2) insert(v512uint2 a, int idx, v256uint2 b) {
  return {insert_512_1024(a.data, idx, b.data)};
}

INTRINSIC(v512uint2) insert(v512uint2 a, int idx, v128uint2 b) {
  return {insert_256_1024(a.data, idx, b.data)};
}

INTRINSIC(v512uint2) set_v512uint2(int idx, v256uint2 b) {
  return {set_512_1024(idx, b.data)};
}

INTRINSIC(v512uint2) set_v512uint2(int idx, v128uint2 b) {
  return {set_256_1024(idx, b.data)};
}

INTRINSIC(v512uint2) concat(v256uint2 a0, v256uint2 a1) {
  return {concat_512_1024(a0.data, a1.data)};
}

INTRINSIC(v512uint2)
concat(v128uint2 a0, v128uint2 a1, v128uint2 a2, v128uint2 a3) {
  return {concat_256_1024(a0.data, a1.data, a2.data, a3.data)};
}

// v512int1 insert/concat from v256 halves

INTRINSIC(v512int1) insert(v512int1 a, int idx, v256int1 b) {
  return {insert_256_512(a.data, idx, b.data)};
}

INTRINSIC(v512int1) concat(v256int1 a0, v256int1 a1) {
  return {concat_256_512(a0.data, a1.data)};
}

INTRINSIC(v512uint1) insert(v512uint1 a, int idx, v256uint1 b) {
  return {insert_256_512(a.data, idx, b.data)};
}

INTRINSIC(v512uint1) concat(v256uint1 a0, v256uint1 a1) {
  return {concat_256_512(a0.data, a1.data)};
}

// v256int2 insert/concat from v128 halves

INTRINSIC(v256int2) insert(v256int2 a, int idx, v128int2 b) {
  return {insert_256_512(a.data, idx, b.data)};
}

INTRINSIC(v256int2) concat(v128int2 a0, v128int2 a1) {
  return {concat_256_512(a0.data, a1.data)};
}

INTRINSIC(v256uint2) insert(v256uint2 a, int idx, v128uint2 b) {
  return {insert_256_512(a.data, idx, b.data)};
}

INTRINSIC(v256uint2) concat(v128uint2 a0, v128uint2 a1) {
  return {concat_256_512(a0.data, a1.data)};
}

// v256int2/v256uint2 insert/concat from v64 quarters + 4-way concat

INTRINSIC(v256int2) insert(v256int2 a, int idx, v64int2 b) {
  return {insert_128_512(a.data, idx, b.data)};
}

INTRINSIC(v256int2)
concat(v64int2 a0, v64int2 a1, v64int2 a2, v64int2 a3) {
  return {concat_128_512(a0.data, a1.data, a2.data, a3.data)};
}

INTRINSIC(v256uint2) insert(v256uint2 a, int idx, v64uint2 b) {
  return {insert_128_512(a.data, idx, b.data)};
}

INTRINSIC(v256uint2)
concat(v64uint2 a0, v64uint2 a1, v64uint2 a2, v64uint2 a3) {
  return {concat_128_512(a0.data, a1.data, a2.data, a3.data)};
}

// v512int1/v512uint1 insert from v128 quarters + 4-way concat

INTRINSIC(v512int1) insert(v512int1 a, int idx, v128int1 b) {
  return {insert_128_512(a.data, idx, b.data)};
}

INTRINSIC(v512int1)
concat(v128int1 a0, v128int1 a1, v128int1 a2, v128int1 a3) {
  return {concat_128_512(a0.data, a1.data, a2.data, a3.data)};
}

INTRINSIC(v512uint1) insert(v512uint1 a, int idx, v128uint1 b) {
  return {insert_128_512(a.data, idx, b.data)};
}

INTRINSIC(v512uint1)
concat(v128uint1 a0, v128uint1 a1, v128uint1 a2, v128uint1 a3) {
  return {concat_128_512(a0.data, a1.data, a2.data, a3.data)};
}

// v128int2/v256int1 insert/concat from 128-bit halves

INTRINSIC(v128int2) insert(v128int2 a, int idx, v64int2 b) {
  return {insert_128_256(a.data, idx, b.data)};
}

INTRINSIC(v128int2) concat(v64int2 a0, v64int2 a1) {
  return {concat_128_256(a0.data, a1.data)};
}

INTRINSIC(v128uint2) insert(v128uint2 a, int idx, v64uint2 b) {
  return {insert_128_256(a.data, idx, b.data)};
}

INTRINSIC(v128uint2) concat(v64uint2 a0, v64uint2 a1) {
  return {concat_128_256(a0.data, a1.data)};
}

INTRINSIC(v256int1) insert(v256int1 a, int idx, v128int1 b) {
  return {insert_128_256(a.data, idx, b.data)};
}

INTRINSIC(v256int1) concat(v128int1 a0, v128int1 a1) {
  return {concat_128_256(a0.data, a1.data)};
}

INTRINSIC(v256uint1) insert(v256uint1 a, int idx, v128uint1 b) {
  return {insert_128_256(a.data, idx, b.data)};
}

INTRINSIC(v256uint1) concat(v128uint1 a0, v128uint1 a1) {
  return {concat_128_256(a0.data, a1.data)};
}

// v32uint16

INTRINSIC(v16uint16) extract_v16uint16(v32uint16 a, int idx) {
  return extract_256_512(a, idx);
}

INTRINSIC(v32uint16) insert(v32uint16 a, int idx, v16uint16 b) {
  return insert_256_512(a, idx, b);
}

INTRINSIC(v32uint16) set_v32uint16(int idx, v16uint16 b) {
  return set_256_512(idx, b);
}

INTRINSIC(v32uint16) concat(v16uint16 a0, v16uint16 a1) {
  return concat_256_512(a0, a1);
}

// v32int16

INTRINSIC(v16int16) extract_v16int16(v32int16 a, int idx) {
  return extract_256_512(a, idx);
}

INTRINSIC(v32int16) insert(v32int16 a, int idx, v16int16 b) {
  return insert_256_512(a, idx, b);
}

INTRINSIC(v32int16) set_v32int16(int idx, v16int16 b) {
  return set_256_512(idx, b);
}

INTRINSIC(v32int16) concat(v16int16 a0, v16int16 a1) {
  return concat_256_512(a0, a1);
}

// v16uint32

INTRINSIC(v8uint32) extract_v8uint32(v16uint32 a, int idx) {
  return extract_256_512(a, idx);
}

INTRINSIC(v16uint32) insert(v16uint32 a, int idx, v8uint32 b) {
  return insert_256_512(a, idx, b);
}

INTRINSIC(v16uint32) set_v16uint32(int idx, v8uint32 b) {
  return set_256_512(idx, b);
}

INTRINSIC(v16uint32) concat(v8uint32 a0, v8uint32 a1) {
  return concat_256_512(a0, a1);
}

// v16int32

INTRINSIC(v8int32) extract_v8int32(v16int32 a, int idx) {
  return extract_256_512(a, idx);
}

INTRINSIC(v16int32) insert(v16int32 a, int idx, v8int32 b) {
  return insert_256_512(a, idx, b);
}

INTRINSIC(v16int32) set_v16int32(int idx, v8int32 b) {
  return set_256_512(idx, b);
}

INTRINSIC(v16int32) concat(v8int32 a0, v8int32 a1) {
  return concat_256_512(a0, a1);
}

// v32bfloat16

INTRINSIC(v16bfloat16) extract_v16bfloat16(v32bfloat16 a, int idx) {
  return extract_256_512(a, idx);
}

INTRINSIC(v32bfloat16) insert(v32bfloat16 a, int idx, v16bfloat16 b) {
  return insert_256_512(a, idx, b);
}

INTRINSIC(v32bfloat16) set_v32bfloat16(int idx, v16bfloat16 b) {
  return set_256_512(idx, b);
}

INTRINSIC(v32bfloat16) concat(v16bfloat16 a0, v16bfloat16 a1) {
  return concat_256_512(a0, a1);
}

// v16float

INTRINSIC(v8float) extract_v8float(v16float a, int idx) {
  return extract_256_512(a, idx);
}

INTRINSIC(v16float) insert(v16float a, int idx, v8float b) {
  return insert_256_512(a, idx, b);
}

INTRINSIC(v16float) set_v16float(int idx, v8float b) {
  return set_256_512(idx, b);
}

INTRINSIC(v16float) concat(v8float a0, v8float a1) {
  return concat_256_512(a0, a1);
}

// v256uint4

INTRINSIC(v64uint4) extract_v64uint4(v256uint4 a, int idx) {
  return extract_256_1024(a, idx);
}

INTRINSIC(v256uint4) insert(v256uint4 a, int idx, v64uint4 b) {
  return insert_256_1024(a, idx, b);
}

INTRINSIC(v256uint4) set_v256uint4(int idx, v64uint4 b) {
  return set_256_1024(idx, b);
}

INTRINSIC(v256uint4)
concat(v64uint4 a0, v64uint4 a1, v64uint4 a2, v64uint4 a3) {
  return concat_256_1024(a0, a1, a2, a3);
}

// v256uint4

INTRINSIC(v128uint4) extract_v128uint4(v256uint4 a, int idx) {
  return extract_512_1024(a, idx);
}

INTRINSIC(v256uint4) insert(v256uint4 a, int idx, v128uint4 b) {
  return insert_512_1024(a, idx, b);
}

INTRINSIC(v256uint4) set_v256uint4(int idx, v128uint4 b) {
  return set_512_1024(idx, b);
}

INTRINSIC(v256uint4) concat(v128uint4 a0, v128uint4 a1) {
  return concat_512_1024(a0, a1);
}

// v256int4

INTRINSIC(v64int4) extract_v64int4(v256int4 a, int idx) {
  return extract_256_1024(a, idx);
}

INTRINSIC(v256int4) insert(v256int4 a, int idx, v64int4 b) {
  return insert_256_1024(a, idx, b);
}

INTRINSIC(v256int4) set_v256int4(int idx, v64int4 b) {
  return set_256_1024(idx, b);
}

INTRINSIC(v256int4) concat(v64int4 a0, v64int4 a1, v64int4 a2, v64int4 a3) {
  return concat_256_1024(a0, a1, a2, a3);
}

// v256int4

INTRINSIC(v128int4) extract_v128int4(v256int4 a, int idx) {
  return extract_512_1024(a, idx);
}

INTRINSIC(v256int4) insert(v256int4 a, int idx, v128int4 b) {
  return insert_512_1024(a, idx, b);
}

INTRINSIC(v256int4) set_v256int4(int idx, v128int4 b) {
  return set_512_1024(idx, b);
}

INTRINSIC(v256int4) concat(v128int4 a0, v128int4 a1) {
  return concat_512_1024(a0, a1);
}

// v128uint8

INTRINSIC(v32uint8) extract_v32uint8(v128uint8 a, int idx) {
  return extract_256_1024(a, idx);
}

INTRINSIC(v128uint8) insert(v128uint8 a, int idx, v32uint8 b) {
  return insert_256_1024(a, idx, b);
}

INTRINSIC(v128uint8) set_v128uint8(int idx, v32uint8 b) {
  return set_256_1024(idx, b);
}

INTRINSIC(v128uint8)
concat(v32uint8 a0, v32uint8 a1, v32uint8 a2, v32uint8 a3) {
  return concat_256_1024(a0, a1, a2, a3);
}

// v128uint8

INTRINSIC(v64uint8) extract_v64uint8(v128uint8 a, int idx) {
  return extract_512_1024(a, idx);
}

INTRINSIC(v128uint8) insert(v128uint8 a, int idx, v64uint8 b) {
  return insert_512_1024(a, idx, b);
}

INTRINSIC(v128uint8) set_v128uint8(int idx, v64uint8 b) {
  return set_512_1024(idx, b);
}

INTRINSIC(v128uint8) concat(v64uint8 a0, v64uint8 a1) {
  return concat_512_1024(a0, a1);
}

// v128int8

INTRINSIC(v32int8) extract_v32int8(v128int8 a, int idx) {
  return extract_256_1024(a, idx);
}

INTRINSIC(v128int8) insert(v128int8 a, int idx, v32int8 b) {
  return insert_256_1024(a, idx, b);
}

INTRINSIC(v128int8) set_v128int8(int idx, v32int8 b) {
  return set_256_1024(idx, b);
}

INTRINSIC(v128int8) concat(v32int8 a0, v32int8 a1, v32int8 a2, v32int8 a3) {
  return concat_256_1024(a0, a1, a2, a3);
}

// v128int8

INTRINSIC(v64int8) extract_v64int8(v128int8 a, int idx) {
  return extract_512_1024(a, idx);
}

INTRINSIC(v128int8) insert(v128int8 a, int idx, v64int8 b) {
  return insert_512_1024(a, idx, b);
}

INTRINSIC(v128int8) set_v128int8(int idx, v64int8 b) {
  return set_512_1024(idx, b);
}

INTRINSIC(v128int8) concat(v64int8 a0, v64int8 a1) {
  return concat_512_1024(a0, a1);
}

// v64uint16

INTRINSIC(v16uint16) extract_v16uint16(v64uint16 a, int idx) {
  return extract_256_1024(a, idx);
}

INTRINSIC(v64uint16) insert(v64uint16 a, int idx, v16uint16 b) {
  return insert_256_1024(a, idx, b);
}

INTRINSIC(v64uint16) set_v64uint16(int idx, v16uint16 b) {
  return set_256_1024(idx, b);
}

INTRINSIC(v64uint16)
concat(v16uint16 a0, v16uint16 a1, v16uint16 a2, v16uint16 a3) {
  return concat_256_1024(a0, a1, a2, a3);
}

// v64uint16

INTRINSIC(v32uint16) extract_v32uint16(v64uint16 a, int idx) {
  return extract_512_1024(a, idx);
}

INTRINSIC(v64uint16) insert(v64uint16 a, int idx, v32uint16 b) {
  return insert_512_1024(a, idx, b);
}

INTRINSIC(v64uint16) set_v64uint16(int idx, v32uint16 b) {
  return set_512_1024(idx, b);
}

INTRINSIC(v64uint16) concat(v32uint16 a0, v32uint16 a1) {
  return concat_512_1024(a0, a1);
}

// v64int16

INTRINSIC(v16int16) extract_v16int16(v64int16 a, int idx) {
  return extract_256_1024(a, idx);
}

INTRINSIC(v64int16) insert(v64int16 a, int idx, v16int16 b) {
  return insert_256_1024(a, idx, b);
}

INTRINSIC(v64int16) set_v64int16(int idx, v16int16 b) {
  return set_256_1024(idx, b);
}

INTRINSIC(v64int16) concat(v16int16 a0, v16int16 a1, v16int16 a2, v16int16 a3) {
  return concat_256_1024(a0, a1, a2, a3);
}

// v64int16

INTRINSIC(v32int16) extract_v32int16(v64int16 a, int idx) {
  return extract_512_1024(a, idx);
}

INTRINSIC(v64int16) insert(v64int16 a, int idx, v32int16 b) {
  return insert_512_1024(a, idx, b);
}

INTRINSIC(v64int16) set_v64int16(int idx, v32int16 b) {
  return set_512_1024(idx, b);
}

INTRINSIC(v64int16) concat(v32int16 a0, v32int16 a1) {
  return concat_512_1024(a0, a1);
}

// v32uint32

INTRINSIC(v8uint32) extract_v8uint32(v32uint32 a, int idx) {
  return extract_256_1024(a, idx);
}

INTRINSIC(v32uint32) insert(v32uint32 a, int idx, v8uint32 b) {
  return insert_256_1024(a, idx, b);
}

INTRINSIC(v32uint32) set_v32uint32(int idx, v8uint32 b) {
  return set_256_1024(idx, b);
}

INTRINSIC(v32uint32)
concat(v8uint32 a0, v8uint32 a1, v8uint32 a2, v8uint32 a3) {
  return concat_256_1024(a0, a1, a2, a3);
}

// v32uint32

INTRINSIC(v16uint32) extract_v16uint32(v32uint32 a, int idx) {
  return extract_512_1024(a, idx);
}

INTRINSIC(v32uint32) insert(v32uint32 a, int idx, v16uint32 b) {
  return insert_512_1024(a, idx, b);
}

INTRINSIC(v32uint32) set_v32uint32(int idx, v16uint32 b) {
  return set_512_1024(idx, b);
}

INTRINSIC(v32uint32) concat(v16uint32 a0, v16uint32 a1) {
  return concat_512_1024(a0, a1);
}

// v32int32

INTRINSIC(v8int32) extract_v8int32(v32int32 a, int idx) {
  return extract_256_1024(a, idx);
}

INTRINSIC(v32int32) insert(v32int32 a, int idx, v8int32 b) {
  return insert_256_1024(a, idx, b);
}

INTRINSIC(v32int32) set_v32int32(int idx, v8int32 b) {
  return set_256_1024(idx, b);
}

INTRINSIC(v32int32) concat(v8int32 a0, v8int32 a1, v8int32 a2, v8int32 a3) {
  return concat_256_1024(a0, a1, a2, a3);
}

// v32int32

INTRINSIC(v16int32) extract_v16int32(v32int32 a, int idx) {
  return extract_512_1024(a, idx);
}

INTRINSIC(v32int32) insert(v32int32 a, int idx, v16int32 b) {
  return insert_512_1024(a, idx, b);
}

INTRINSIC(v32int32) set_v32int32(int idx, v16int32 b) {
  return set_512_1024(idx, b);
}

INTRINSIC(v32int32) concat(v16int32 a0, v16int32 a1) {
  return concat_512_1024(a0, a1);
}

// v64bfloat16

INTRINSIC(v16bfloat16) extract_v16bfloat16(v64bfloat16 a, int idx) {
  return extract_256_1024(a, idx);
}

INTRINSIC(v64bfloat16) insert(v64bfloat16 a, int idx, v16bfloat16 b) {
  return insert_256_1024(a, idx, b);
}

INTRINSIC(v64bfloat16) set_v64bfloat16(int idx, v16bfloat16 b) {
  return set_256_1024(idx, b);
}

INTRINSIC(v64bfloat16)
concat(v16bfloat16 a0, v16bfloat16 a1, v16bfloat16 a2, v16bfloat16 a3) {
  return concat_256_1024(a0, a1, a2, a3);
}

// v64bfloat16

INTRINSIC(v32bfloat16) extract_v32bfloat16(v64bfloat16 a, int idx) {
  return extract_512_1024(a, idx);
}

INTRINSIC(v64bfloat16) insert(v64bfloat16 a, int idx, v32bfloat16 b) {
  return insert_512_1024(a, idx, b);
}

INTRINSIC(v64bfloat16) set_v64bfloat16(int idx, v32bfloat16 b) {
  return set_512_1024(idx, b);
}

INTRINSIC(v64bfloat16) concat(v32bfloat16 a0, v32bfloat16 a1) {
  return concat_512_1024(a0, a1);
}

// v32accfloat

INTRINSIC(v16accfloat) extract_v16accfloat(v32accfloat a, int idx) {
  return extract_512_1024(a, idx);
}

INTRINSIC(v32accfloat) insert(v32accfloat a, int idx, v16accfloat b) {
  return insert_512_1024(a, idx, b);
}

INTRINSIC(v32accfloat) set_v32accfloat(int idx, v16accfloat b) {
  return set_512_1024(idx, b);
}

INTRINSIC(v32accfloat) concat(v16accfloat a0, v16accfloat a1) {
  return concat_512_1024(a0, a1);
}

// v32float

INTRINSIC(v8float) extract_v8float(v32float a, int idx) {
  return extract_256_1024(a, idx);
}

INTRINSIC(v32float) insert(v32float a, int idx, v8float b) {
  return insert_256_1024(a, idx, b);
}

INTRINSIC(v32float) set_v32float(int idx, v8float b) {
  return set_256_1024(idx, b);
}

INTRINSIC(v32float) concat(v8float a0, v8float a1, v8float a2, v8float a3) {
  return concat_256_1024(a0, a1, a2, a3);
}

// v32float

INTRINSIC(v16float) extract_v16float(v32float a, int idx) {
  return extract_512_1024(a, idx);
}

INTRINSIC(v32float) insert(v32float a, int idx, v16float b) {
  return insert_512_1024(a, idx, b);
}

INTRINSIC(v32float) set_v32float(int idx, v16float b) {
  return set_512_1024(idx, b);
}

INTRINSIC(v32float) concat(v16float a0, v16float a1) {
  return concat_512_1024(a0, a1);
}

// v32acc32

INTRINSIC(v16acc32) extract_v16acc32(v32acc32 a, int idx) {
  return extract_512_1024(a, idx);
}

INTRINSIC(v32acc32) insert(v32acc32 a, int idx, v16acc32 b) {
  return insert_512_1024(a, idx, b);
}

INTRINSIC(v32acc32) set_v32acc32(int idx, v16acc32 b) {
  return set_512_1024(idx, b);
}

INTRINSIC(v32acc32) concat(v16acc32 a0, v16acc32 a1) {
  return concat_512_1024(a0, a1);
}

// v16acc64

INTRINSIC(v8acc64) extract_v8acc64(v16acc64 a, int idx) {
  return extract_512_1024(a, idx);
}

INTRINSIC(v16acc64) insert(v16acc64 a, int idx, v8acc64 b) {
  return insert_512_1024(a, idx, b);
}

INTRINSIC(v16acc64) set_v16acc64(int idx, v8acc64 b) {
  return set_512_1024(idx, b);
}

INTRINSIC(v16acc64) concat(v8acc64 a0, v8acc64 a1) {
  return concat_512_1024(a0, a1);
}

// v64accfloat

INTRINSIC(v16accfloat) extract_v16accfloat(v64accfloat a, int idx) {
  return extract_ACC512_ACC2048(a, idx);
}

INTRINSIC(v64accfloat) insert(v64accfloat a, int idx, v16accfloat b) {
  return insert_ACC512_ACC2048(a, idx, b);
}

INTRINSIC(v64accfloat) set_v64accfloat(int idx, v16accfloat b) {
  return set_ACC512_ACC2048(idx, b);
}

INTRINSIC(v64accfloat)
concat(v16accfloat a0, v16accfloat a1, v16accfloat a2, v16accfloat a3) {
  return concat_ACC512_ACC2048(a0, a1, a2, a3);
}

// v64accfloat

INTRINSIC(v32accfloat) extract_v32accfloat(v64accfloat a, int idx) {
  return extract_ACC1024_ACC2048(a, idx);
}

INTRINSIC(v64accfloat) insert(v64accfloat a, int idx, v32accfloat b) {
  return insert_ACC1024_ACC2048(a, idx, b);
}

INTRINSIC(v64accfloat) set_v64accfloat(int idx, v32accfloat b) {
  return set_ACC1024_ACC2048(idx, b);
}

INTRINSIC(v64accfloat) concat(v32accfloat a0, v32accfloat a1) {
  return concat_ACC1024_ACC2048(a0, a1);
}

// v64acc32

INTRINSIC(v16acc32) extract_v16acc32(v64acc32 a, int idx) {
  return extract_ACC512_ACC2048(a, idx);
}

INTRINSIC(v64acc32) insert(v64acc32 a, int idx, v16acc32 b) {
  return insert_ACC512_ACC2048(a, idx, b);
}

INTRINSIC(v64acc32) set_v64acc32(int idx, v16acc32 b) {
  return set_ACC512_ACC2048(idx, b);
}

INTRINSIC(v64acc32) concat(v16acc32 a0, v16acc32 a1, v16acc32 a2, v16acc32 a3) {
  return concat_ACC512_ACC2048(a0, a1, a2, a3);
}

// v64acc32

INTRINSIC(v32acc32) extract_v32acc32(v64acc32 a, int idx) {
  return extract_ACC1024_ACC2048(a, idx);
}

INTRINSIC(v64acc32) insert(v64acc32 a, int idx, v32acc32 b) {
  return insert_ACC1024_ACC2048(a, idx, b);
}

INTRINSIC(v64acc32) set_v64acc32(int idx, v32acc32 b) {
  return set_ACC1024_ACC2048(idx, b);
}

INTRINSIC(v64acc32) concat(v32acc32 a0, v32acc32 a1) {
  return concat_ACC1024_ACC2048(a0, a1);
}

// v32acc64

INTRINSIC(v8acc64) extract_v8acc64(v32acc64 a, int idx) {
  return extract_ACC512_ACC2048(a, idx);
}

INTRINSIC(v32acc64) insert(v32acc64 a, int idx, v8acc64 b) {
  return insert_ACC512_ACC2048(a, idx, b);
}

INTRINSIC(v32acc64) set_v32acc64(int idx, v8acc64 b) {
  return set_ACC512_ACC2048(idx, b);
}

INTRINSIC(v32acc64) concat(v8acc64 a0, v8acc64 a1, v8acc64 a2, v8acc64 a3) {
  return concat_ACC512_ACC2048(a0, a1, a2, a3);
}

// v32acc64

INTRINSIC(v16acc64) extract_v16acc64(v32acc64 a, int idx) {
  return extract_ACC1024_ACC2048(a, idx);
}

INTRINSIC(v32acc64) insert(v32acc64 a, int idx, v16acc64 b) {
  return insert_ACC1024_ACC2048(a, idx, b);
}

INTRINSIC(v32acc64) set_v32acc64(int idx, v16acc64 b) {
  return set_ACC1024_ACC2048(idx, b);
}

INTRINSIC(v32acc64) concat(v16acc64 a0, v16acc64 a1) {
  return concat_ACC1024_ACC2048(a0, a1);
}

// Generic 128-bit extract primitives
INTRINSIC(v4int32) extract_128_256(v8int32 a, int idx) {
  if (!__builtin_constant_p(idx)) {
    v16int32 tmp = __builtin_shufflevector(a, a, 0, 1, 2, 3, 4, 5, 6, 7, -1, -1,
                                           -1, -1, -1, -1, -1, -1);
    tmp = rotate_512(tmp, (idx & 1) * 16);
    return __builtin_shufflevector(tmp, tmp, 0, 1, 2, 3);
  }
  if (idx % 2 == 0)
    return __builtin_shufflevector(a, a, 0, 1, 2, 3);
  else
    return __builtin_shufflevector(a, a, 4, 5, 6, 7);
}

INTRINSIC(v4int32) extract_128_512(v16int32 a, int idx) {
  if (!__builtin_constant_p(idx)) {
    v16int32 tmp = rotate_512(a, (idx & 3) * 16);
    return __builtin_shufflevector(tmp, tmp, 0, 1, 2, 3);
  }
  if (idx % 4 == 0)
    return __builtin_shufflevector(a, a, 0, 1, 2, 3);
  if (idx % 4 == 1)
    return __builtin_shufflevector(a, a, 4, 5, 6, 7);
  if (idx % 4 == 2)
    return __builtin_shufflevector(a, a, 8, 9, 10, 11);
  else
    return __builtin_shufflevector(a, a, 12, 13, 14, 15);
}

#define DIAGNOSE_EXTRACT_IDX(MAX)                                              \
  __attribute__((diagnose_if(idx < 0 || idx > MAX,                             \
                             "index out of range [0," #MAX "]", "error")))

INTRINSIC(v32uint4)
extract_v32uint4(v128uint4 a, int idx) DIAGNOSE_EXTRACT_IDX(3) {
  return extract_128_512(a, idx);
}

INTRINSIC(v32int4)
extract_v32int4(v128int4 a, int idx) DIAGNOSE_EXTRACT_IDX(3) {
  return extract_128_512(a, idx);
}

INTRINSIC(v16uint8)
extract_v16uint8(v64uint8 a, int idx) DIAGNOSE_EXTRACT_IDX(3) {
  return extract_128_512(a, idx);
}

INTRINSIC(v16int8) extract_v16int8(v64int8 a, int idx) DIAGNOSE_EXTRACT_IDX(3) {
  return extract_128_512(a, idx);
}

INTRINSIC(v8uint16)
extract_v8uint16(v32uint16 a, int idx) DIAGNOSE_EXTRACT_IDX(3) {
  return extract_128_512(a, idx);
}

INTRINSIC(v8int16)
extract_v8int16(v32int16 a, int idx) DIAGNOSE_EXTRACT_IDX(3) {
  return extract_128_512(a, idx);
}

INTRINSIC(v4uint32)
extract_v4uint32(v16uint32 a, int idx) DIAGNOSE_EXTRACT_IDX(3) {
  return extract_128_512(a, idx);
}

INTRINSIC(v4int32)
extract_v4int32(v16int32 a, int idx) DIAGNOSE_EXTRACT_IDX(3) {
  return extract_128_512(a, idx);
}

INTRINSIC(v128int1)
extract_v128int1(v512int1 a, int idx) DIAGNOSE_EXTRACT_IDX(3) {
  return {extract_128_512(a.data, idx)};
}

INTRINSIC(v128uint1)
extract_v128uint1(v512uint1 a, int idx) DIAGNOSE_EXTRACT_IDX(3) {
  return {extract_128_512(a.data, idx)};
}

INTRINSIC(v64int2)
extract_v64int2(v256int2 a, int idx) DIAGNOSE_EXTRACT_IDX(3) {
  return {extract_128_512(a.data, idx)};
}

INTRINSIC(v64uint2)
extract_v64uint2(v256uint2 a, int idx) DIAGNOSE_EXTRACT_IDX(3) {
  return {extract_128_512(a.data, idx)};
}

INTRINSIC(v8bfloat16)
extract_v8bfloat16(v32bfloat16 a, int idx) DIAGNOSE_EXTRACT_IDX(3) {
  return extract_128_512(a, idx);
}

INTRINSIC(v4float)
extract_v4float(v16float a, int idx) DIAGNOSE_EXTRACT_IDX(3) {
  return extract_128_512(a, idx);
}

INTRINSIC(v128uint4)
set_v128uint4(int idx, v32uint4 a) DIAGNOSE_EXTRACT_IDX(3) {
  return set_128_512(idx, a);
}

INTRINSIC(v128int4) set_v128int4(int idx, v32int4 a) DIAGNOSE_EXTRACT_IDX(3) {
  return set_128_512(idx, a);
}

INTRINSIC(v64uint8) set_v64uint8(int idx, v16uint8 a) DIAGNOSE_EXTRACT_IDX(3) {
  return set_128_512(idx, a);
}

INTRINSIC(v64int8) set_v64int8(int idx, v16int8 a) DIAGNOSE_EXTRACT_IDX(3) {
  return set_128_512(idx, a);
}

INTRINSIC(v512int1)
set_v512int1(int idx, v128int1 a) DIAGNOSE_EXTRACT_IDX(3) {
  return {set_128_512(idx, a.data)};
}

INTRINSIC(v512uint1)
set_v512uint1(int idx, v128uint1 a) DIAGNOSE_EXTRACT_IDX(3) {
  return {set_128_512(idx, a.data)};
}

INTRINSIC(v256int2) set_v256int2(int idx, v64int2 a) DIAGNOSE_EXTRACT_IDX(3) {
  return {set_128_512(idx, a.data)};
}

INTRINSIC(v256uint2)
set_v256uint2(int idx, v64uint2 a) DIAGNOSE_EXTRACT_IDX(3) {
  return {set_128_512(idx, a.data)};
}

INTRINSIC(v32uint16)
set_v32uint16(int idx, v8uint16 a) DIAGNOSE_EXTRACT_IDX(3) {
  return set_128_512(idx, a);
}

INTRINSIC(v32int16) set_v32int16(int idx, v8int16 a) DIAGNOSE_EXTRACT_IDX(3) {
  return set_128_512(idx, a);
}

INTRINSIC(v16uint32)
set_v16uint32(int idx, v4uint32 a) DIAGNOSE_EXTRACT_IDX(3) {
  return set_128_512(idx, a);
}

INTRINSIC(v16int32) set_v16int32(int idx, v4int32 a) DIAGNOSE_EXTRACT_IDX(3) {
  return set_128_512(idx, a);
}

INTRINSIC(v32bfloat16)
set_v32bfloat16(int idx, v8bfloat16 a) DIAGNOSE_EXTRACT_IDX(3) {
  return set_128_512(idx, a);
}

INTRINSIC(v16float) set_v16float(int idx, v4float a) DIAGNOSE_EXTRACT_IDX(3) {
  return set_128_512(idx, a);
}

INTRINSIC(v32uint4)
extract_v32uint4(v64uint4 a, int idx) DIAGNOSE_EXTRACT_IDX(1) {
  return extract_128_256(a, idx);
}

INTRINSIC(v32int4) extract_v32int4(v64int4 a, int idx) DIAGNOSE_EXTRACT_IDX(1) {
  return extract_128_256(a, idx);
}

INTRINSIC(v16uint8)
extract_v16uint8(v32uint8 a, int idx) DIAGNOSE_EXTRACT_IDX(1) {
  return extract_128_256(a, idx);
}

INTRINSIC(v16int8) extract_v16int8(v32int8 a, int idx) DIAGNOSE_EXTRACT_IDX(1) {
  return extract_128_256(a, idx);
}

INTRINSIC(v8uint16)
extract_v8uint16(v16uint16 a, int idx) DIAGNOSE_EXTRACT_IDX(1) {
  return extract_128_256(a, idx);
}

INTRINSIC(v8int16)
extract_v8int16(v16int16 a, int idx) DIAGNOSE_EXTRACT_IDX(1) {
  return extract_128_256(a, idx);
}

INTRINSIC(v4uint32)
extract_v4uint32(v8uint32 a, int idx) DIAGNOSE_EXTRACT_IDX(1) {
  return extract_128_256(a, idx);
}

INTRINSIC(v4int32) extract_v4int32(v8int32 a, int idx) DIAGNOSE_EXTRACT_IDX(1) {
  return extract_128_256(a, idx);
}

INTRINSIC(v128int1)
extract_v128int1(v256int1 a, int idx) DIAGNOSE_EXTRACT_IDX(1) {
  return {extract_128_256(a.data, idx)};
}

INTRINSIC(v128uint1)
extract_v128uint1(v256uint1 a, int idx) DIAGNOSE_EXTRACT_IDX(1) {
  return {extract_128_256(a.data, idx)};
}

INTRINSIC(v64int2)
extract_v64int2(v128int2 a, int idx) DIAGNOSE_EXTRACT_IDX(1) {
  return {extract_128_256(a.data, idx)};
}

INTRINSIC(v64uint2)
extract_v64uint2(v128uint2 a, int idx) DIAGNOSE_EXTRACT_IDX(1) {
  return {extract_128_256(a.data, idx)};
}

INTRINSIC(v8bfloat16)
extract_v8bfloat16(v16bfloat16 a, int idx) DIAGNOSE_EXTRACT_IDX(1) {
  return extract_128_256(a, idx);
}

INTRINSIC(v4float) extract_v4float(v8float a, int idx) DIAGNOSE_EXTRACT_IDX(1) {
  return extract_128_256(a, idx);
}

INTRINSIC(v64uint4) set_v64uint4(int idx, v32uint4 a) DIAGNOSE_EXTRACT_IDX(1) {
  return set_128_256(idx, a);
}
INTRINSIC(v64int4) set_v64int4(int idx, v32int4 a) DIAGNOSE_EXTRACT_IDX(1) {
  return set_128_256(idx, a);
}
INTRINSIC(v32uint8) set_v32uint8(int idx, v16uint8 a) DIAGNOSE_EXTRACT_IDX(1) {
  return set_128_256(idx, a);
}
INTRINSIC(v32int8) set_v32int8(int idx, v16int8 a) DIAGNOSE_EXTRACT_IDX(1) {
  return set_128_256(idx, a);
}
INTRINSIC(v16uint16)
set_v16uint16(int idx, v8uint16 a) DIAGNOSE_EXTRACT_IDX(1) {
  return set_128_256(idx, a);
}
INTRINSIC(v16int16) set_v16int16(int idx, v8int16 a) DIAGNOSE_EXTRACT_IDX(1) {
  return set_128_256(idx, a);
}
INTRINSIC(v8uint32) set_v8uint32(int idx, v4uint32 a) DIAGNOSE_EXTRACT_IDX(1) {
  return set_128_256(idx, a);
}
INTRINSIC(v256int1) set_v256int1(int idx, v128int1 a) DIAGNOSE_EXTRACT_IDX(1) {
  return {set_128_256(idx, a.data)};
}
INTRINSIC(v256uint1)
set_v256uint1(int idx, v128uint1 a) DIAGNOSE_EXTRACT_IDX(1) {
  return {set_128_256(idx, a.data)};
}
INTRINSIC(v128int2) set_v128int2(int idx, v64int2 a) DIAGNOSE_EXTRACT_IDX(1) {
  return {set_128_256(idx, a.data)};
}
INTRINSIC(v128uint2)
set_v128uint2(int idx, v64uint2 a) DIAGNOSE_EXTRACT_IDX(1) {
  return {set_128_256(idx, a.data)};
}
INTRINSIC(v8int32) set_v8int32(int idx, v4int32 a) DIAGNOSE_EXTRACT_IDX(1) {
  return set_128_256(idx, a);
}
INTRINSIC(v16bfloat16)
set_v16bfloat16(int idx, v8bfloat16 a) DIAGNOSE_EXTRACT_IDX(1) {
  return set_128_256(idx, a);
}
INTRINSIC(v8float) set_v8float(int idx, v4float a) DIAGNOSE_EXTRACT_IDX(1) {
  return set_128_256(idx, a);
}

INTRINSIC(v128uint4)
insert(v128uint4 v, int idx, v32uint4 b) DIAGNOSE_EXTRACT_IDX(3) {
  return insert_128_512(v, idx, b);
}
INTRINSIC(v128int4)
insert(v128int4 v, int idx, v32int4 b) DIAGNOSE_EXTRACT_IDX(3) {
  return insert_128_512(v, idx, b);
}
INTRINSIC(v64uint8)
insert(v64uint8 v, int idx, v16uint8 b) DIAGNOSE_EXTRACT_IDX(3) {
  return insert_128_512(v, idx, b);
}
INTRINSIC(v64int8)
insert(v64int8 v, int idx, v16int8 b) DIAGNOSE_EXTRACT_IDX(3) {
  return insert_128_512(v, idx, b);
}
INTRINSIC(v32uint16)
insert(v32uint16 v, int idx, v8uint16 b) DIAGNOSE_EXTRACT_IDX(3) {
  return insert_128_512(v, idx, b);
}
INTRINSIC(v32int16)
insert(v32int16 v, int idx, v8int16 b) DIAGNOSE_EXTRACT_IDX(3) {
  return insert_128_512(v, idx, b);
}
INTRINSIC(v16uint32)
insert(v16uint32 v, int idx, v4uint32 b) DIAGNOSE_EXTRACT_IDX(3) {
  return insert_128_512(v, idx, b);
}
INTRINSIC(v16int32)
insert(v16int32 v, int idx, v4int32 b) DIAGNOSE_EXTRACT_IDX(3) {
  return insert_128_512(v, idx, b);
}
INTRINSIC(v32bfloat16)
insert(v32bfloat16 v, int idx, v8bfloat16 b) DIAGNOSE_EXTRACT_IDX(3) {
  return insert_128_512(v, idx, b);
}
INTRINSIC(v16float)
insert(v16float v, int idx, v4float b) DIAGNOSE_EXTRACT_IDX(3) {
  return insert_128_512(v, idx, b);
}

INTRINSIC(v64uint4)
insert(v64uint4 a, int idx, v32uint4 b) DIAGNOSE_EXTRACT_IDX(1) {
  return insert_128_256(a, idx, b);
}
INTRINSIC(v64int4)
insert(v64int4 a, int idx, v32int4 b) DIAGNOSE_EXTRACT_IDX(1) {
  return insert_128_256(a, idx, b);
}
INTRINSIC(v32uint8)
insert(v32uint8 a, int idx, v16uint8 b) DIAGNOSE_EXTRACT_IDX(1) {
  return insert_128_256(a, idx, b);
}
INTRINSIC(v32int8)
insert(v32int8 a, int idx, v16int8 b) DIAGNOSE_EXTRACT_IDX(1) {
  return insert_128_256(a, idx, b);
}
INTRINSIC(v16uint16)
insert(v16uint16 a, int idx, v8uint16 b) DIAGNOSE_EXTRACT_IDX(1) {
  return insert_128_256(a, idx, b);
}
INTRINSIC(v16int16)
insert(v16int16 a, int idx, v8int16 b) DIAGNOSE_EXTRACT_IDX(1) {
  return insert_128_256(a, idx, b);
}
INTRINSIC(v8uint32)
insert(v8uint32 a, int idx, v4uint32 b) DIAGNOSE_EXTRACT_IDX(1) {
  return insert_128_256(a, idx, b);
}
INTRINSIC(v8int32)
insert(v8int32 a, int idx, v4int32 b) DIAGNOSE_EXTRACT_IDX(1) {
  return insert_128_256(a, idx, b);
}
INTRINSIC(v16bfloat16)
insert(v16bfloat16 a, int idx, v8bfloat16 b) DIAGNOSE_EXTRACT_IDX(1) {
  return insert_128_256(a, idx, b);
}
INTRINSIC(v8float)
insert(v8float a, int idx, v4float b) DIAGNOSE_EXTRACT_IDX(1) {
  return insert_128_256(a, idx, b);
}

INTRINSIC(v128uint4)
concat(v32uint4 v0, v32uint4 v1, v32uint4 v2, v32uint4 v3) {
  return concat_128_512(v0, v1, v2, v3);
}
INTRINSIC(v128int4) concat(v32int4 v0, v32int4 v1, v32int4 v2, v32int4 v3) {
  return concat_128_512(v0, v1, v2, v3);
}
INTRINSIC(v64uint8) concat(v16uint8 v0, v16uint8 v1, v16uint8 v2, v16uint8 v3) {
  return concat_128_512(v0, v1, v2, v3);
}
INTRINSIC(v64int8) concat(v16int8 v0, v16int8 v1, v16int8 v2, v16int8 v3) {
  return concat_128_512(v0, v1, v2, v3);
}
INTRINSIC(v32uint16)
concat(v8uint16 v0, v8uint16 v1, v8uint16 v2, v8uint16 v3) {
  return concat_128_512(v0, v1, v2, v3);
}
INTRINSIC(v32int16) concat(v8int16 v0, v8int16 v1, v8int16 v2, v8int16 v3) {
  return concat_128_512(v0, v1, v2, v3);
}
INTRINSIC(v16uint32)
concat(v4uint32 v0, v4uint32 v1, v4uint32 v2, v4uint32 v3) {
  return concat_128_512(v0, v1, v2, v3);
}
INTRINSIC(v16int32) concat(v4int32 v0, v4int32 v1, v4int32 v2, v4int32 v3) {
  return concat_128_512(v0, v1, v2, v3);
}
INTRINSIC(v32bfloat16)
concat(v8bfloat16 v0, v8bfloat16 v1, v8bfloat16 v2, v8bfloat16 v3) {
  return concat_128_512(v0, v1, v2, v3);
}
INTRINSIC(v16float) concat(v4float v0, v4float v1, v4float v2, v4float v3) {
  return concat_128_512(v0, v1, v2, v3);
}

INTRINSIC(v64uint4) concat(v32uint4 v0, v32uint4 v1) {
  return concat_128_256(v0, v1);
}
INTRINSIC(v64int4) concat(v32int4 v0, v32int4 v1) {
  return concat_128_256(v0, v1);
}
INTRINSIC(v32uint8) concat(v16uint8 v0, v16uint8 v1) {
  return concat_128_256(v0, v1);
}
INTRINSIC(v32int8) concat(v16int8 v0, v16int8 v1) {
  return concat_128_256(v0, v1);
}
INTRINSIC(v16uint16) concat(v8uint16 v0, v8uint16 v1) {
  return concat_128_256(v0, v1);
}
INTRINSIC(v16int16) concat(v8int16 v0, v8int16 v1) {
  return concat_128_256(v0, v1);
}
INTRINSIC(v8uint32) concat(v4uint32 v0, v4uint32 v1) {
  return concat_128_256(v0, v1);
}
INTRINSIC(v8int32) concat(v4int32 v0, v4int32 v1) {
  return concat_128_256(v0, v1);
}
INTRINSIC(v16bfloat16) concat(v8bfloat16 v0, v8bfloat16 v1) {
  return concat_128_256(v0, v1);
}
INTRINSIC(v8float) concat(v4float v0, v4float v1) {
  return concat_128_256(v0, v1);
}

// Conversions
// v8accfloat
INTRINSIC(v8accfloat) extract_v8accfloat(v16accfloat a, int idx) {
  return (v8accfloat)extract_v8int32((v16int32)a, idx);
}

INTRINSIC(v16accfloat) insert(v16accfloat a, int idx, v8accfloat b) {
  return (v16accfloat)insert((v16int32)a, idx, (v8int32)b);
}

INTRINSIC(v16accfloat) set_v16accfloat(int idx, v8accfloat b) {
  return (v16accfloat)set_v16int32(idx, (v8int32)b);
}

INTRINSIC(v16accfloat) concat(v8accfloat a, v8accfloat b) {
  return (v16accfloat)concat((v8int32)a, (v8int32)b);
}
// v8acc32
INTRINSIC(v8acc32) extract_v8acc32(v16acc32 a, int idx) {
  return (v8acc32)extract_v8int32((v16int32)a, idx);
}

INTRINSIC(v16acc32) insert(v16acc32 a, int idx, v8acc32 b) {
  return (v16acc32)insert((v16int32)a, idx, (v8int32)b);
}

INTRINSIC(v16acc32) set_v16acc32(int idx, v8acc32 b) {
  return (v16acc32)set_v16int32(idx, (v8int32)b);
}

INTRINSIC(v16acc32) concat(v8acc32 a, v8acc32 b) {
  return (v16acc32)concat((v8int32)a, (v8int32)b);
}
// v4acc64
INTRINSIC(v4acc64) extract_v4acc64(v8acc64 a, int idx) {
  return (v4acc64)extract_v8int32((v16int32)a, idx);
}

INTRINSIC(v8acc64) insert(v8acc64 a, int idx, v4acc64 b) {
  return (v8acc64)insert((v16int32)a, idx, (v8int32)b);
}

INTRINSIC(v8acc64) set_v8acc64(int idx, v4acc64 b) {
  return (v8acc64)set_v16int32(idx, (v8int32)b);
}

INTRINSIC(v8acc64) concat(v4acc64 a, v4acc64 b) {
  return (v8acc64)concat((v8int32)a, (v8int32)b);
}
// v8accfloat
INTRINSIC(v8accfloat) extract_v8accfloat(v32accfloat a, int idx) {
  return (v8accfloat)extract_v8int32((v32int32)a, idx);
}

INTRINSIC(v32accfloat) insert(v32accfloat a, int idx, v8accfloat b) {
  return (v32accfloat)insert((v32int32)a, idx, (v8int32)b);
}

INTRINSIC(v32accfloat) set_v32accfloat(int idx, v8accfloat b) {
  return (v32accfloat)set_v32int32(idx, (v8int32)b);
}

INTRINSIC(v32accfloat)
concat(v8accfloat a, v8accfloat b, v8accfloat c, v8accfloat d) {
  return (v32accfloat)concat((v8int32)a, (v8int32)b, (v8int32)c, (v8int32)d);
}
// v8acc32
INTRINSIC(v8acc32) extract_v8acc32(v32acc32 a, int idx) {
  return (v8acc32)extract_v8int32((v32int32)a, idx);
}

INTRINSIC(v32acc32) insert(v32acc32 a, int idx, v8acc32 b) {
  return (v32acc32)insert((v32int32)a, idx, (v8int32)b);
}

INTRINSIC(v32acc32) set_v32acc32(int idx, v8acc32 b) {
  return (v32acc32)set_v32int32(idx, (v8int32)b);
}

INTRINSIC(v32acc32) concat(v8acc32 a, v8acc32 b, v8acc32 c, v8acc32 d) {
  return (v32acc32)concat((v8int32)a, (v8int32)b, (v8int32)c, (v8int32)d);
}
// v4acc64
INTRINSIC(v4acc64) extract_v4acc64(v16acc64 a, int idx) {
  return (v4acc64)extract_v8int32((v32int32)a, idx);
}

INTRINSIC(v16acc64) insert(v16acc64 a, int idx, v4acc64 b) {
  return (v16acc64)insert((v32int32)a, idx, (v8int32)b);
}

INTRINSIC(v16acc64) set_v16acc64(int idx, v4acc64 b) {
  return (v16acc64)set_v32int32(idx, (v8int32)b);
}

INTRINSIC(v16acc64) concat(v4acc64 a, v4acc64 b, v4acc64 c, v4acc64 d) {
  return (v16acc64)concat((v8int32)a, (v8int32)b, (v8int32)c, (v8int32)d);
}

// v64float8

INTRINSIC(v32float8) extract_v32float8(v64float8 a, int idx) {
  return {extract_256_512(a.data, idx)};
}

INTRINSIC(v64float8) insert(v64float8 a, int idx, v32float8 b) {
  return {insert_256_512(a.data, idx, b.data)};
}

INTRINSIC(v64float8) set_v64float8(int idx, v32float8 b) {
  return {set_256_512(idx, b.data)};
}

INTRINSIC(v64float8) concat(v32float8 a0, v32float8 a1) {
  return {concat_256_512(a0.data, a1.data)};
}

#ifdef ME_HAS_FP6_FP4
// v128float4

INTRINSIC(v64float4) extract_v64float4(v128float4 a, int idx) {
  return {extract_256_512(a.data, idx)};
}

INTRINSIC(v128float4) insert(v128float4 a, int idx, v64float4 b) {
  return {insert_256_512(a.data, idx, b.data)};
}

INTRINSIC(v128float4) set_v128float4(int idx, v64float4 b) {
  return {set_256_512(idx, b.data)};
}

INTRINSIC(v128float4) concat(v64float4 a0, v64float4 a1) {
  return {concat_256_512(a0.data, a1.data)};
}
#endif // ME_HAS_FP6_FP4

// v32float16

INTRINSIC(v16float16) extract_v16float16(v32float16 a, int idx) {
  return extract_256_512(a, idx);
}

INTRINSIC(v32float16) insert(v32float16 a, int idx, v16float16 b) {
  return insert_256_512(a, idx, b);
}

INTRINSIC(v32float16) set_v32float16(int idx, v16float16 b) {
  return set_256_512(idx, b);
}

INTRINSIC(v32float16) concat(v16float16 a0, v16float16 a1) {
  return concat_256_512(a0, a1);
}

// v64float16

INTRINSIC(v16float16) extract_v16float16(v64float16 a, int idx) {
  return extract_256_1024(a, idx);
}

INTRINSIC(v64float16) insert(v64float16 a, int idx, v16float16 b) {
  return insert_256_1024(a, idx, b);
}

INTRINSIC(v64float16) set_v64float16(int idx, v16float16 b) {
  return set_256_1024(idx, b);
}

INTRINSIC(v64float16)
concat(v16float16 a0, v16float16 a1, v16float16 a2, v16float16 a3) {
  return concat_256_1024(a0, a1, a2, a3);
}

// v128float8

INTRINSIC(v32float8) extract_v32float8(v128float8 a, int idx) {
  return {extract_256_1024(a.data, idx)};
}

INTRINSIC(v128float8) insert(v128float8 a, int idx, v32float8 b) {
  return {insert_256_1024(a.data, idx, b.data)};
}

INTRINSIC(v128float8) set_v128float8(int idx, v32float8 b) {
  return {set_256_1024(idx, b.data)};
}

INTRINSIC(v128float8)
concat(v32float8 a0, v32float8 a1, v32float8 a2, v32float8 a3) {
  return {concat_256_1024(a0.data, a1.data, a2.data, a3.data)};
}

// v128float8

INTRINSIC(v64float8) extract_v64float8(v128float8 a, int idx) {
  return {extract_512_1024(a.data, idx)};
}

INTRINSIC(v128float8) insert(v128float8 a, int idx, v64float8 b) {
  return {insert_512_1024(a.data, idx, b.data)};
}

INTRINSIC(v128float8) set_v128float8(int idx, v64float8 b) {
  return {set_512_1024(idx, b.data)};
}

INTRINSIC(v128float8) concat(v64float8 a0, v64float8 a1) {
  return {concat_512_1024(a0.data, a1.data)};
}

#ifdef ME_HAS_FP6_FP4
// v256float4

INTRINSIC(v64float4) extract_v64float4(v256float4 a, int idx) {
  return {extract_256_1024(a.data, idx)};
}

INTRINSIC(v256float4) insert(v256float4 a, int idx, v64float4 b) {
  return {insert_256_1024(a.data, idx, b.data)};
}

INTRINSIC(v256float4) set_v256float4(int idx, v64float4 b) {
  return {set_256_1024(idx, b.data)};
}

INTRINSIC(v256float4)
concat(v64float4 a0, v64float4 a1, v64float4 a2, v64float4 a3) {
  return {concat_256_1024(a0.data, a1.data, a2.data, a3.data)};
}

// v256float4

INTRINSIC(v128float4) extract_v128float4(v256float4 a, int idx) {
  return {extract_512_1024(a.data, idx)};
}

INTRINSIC(v256float4) insert(v256float4 a, int idx, v128float4 b) {
  return {insert_512_1024(a.data, idx, b.data)};
}

INTRINSIC(v256float4) set_v256float4(int idx, v128float4 b) {
  return {set_512_1024(idx, b.data)};
}

INTRINSIC(v256float4) concat(v128float4 a0, v128float4 a1) {
  return {concat_512_1024(a0.data, a1.data)};
}

#endif // ME_HAS_FP6_FP4

// v64float16

INTRINSIC(v32float16) extract_v32float16(v64float16 a, int idx) {
  return extract_512_1024(a, idx);
}

INTRINSIC(v64float16) insert(v64float16 a, int idx, v32float16 b) {
  return insert_512_1024(a, idx, b);
}

INTRINSIC(v64float16) set_v64float16(int idx, v32float16 b) {
  return set_512_1024(idx, b);
}

INTRINSIC(v64float16) concat(v32float16 a0, v32float16 a1) {
  return concat_512_1024(a0, a1);
}

INTRINSIC(v8float16)
extract_v8float16(v32float16 a, int idx) { return extract_128_512(a, idx); }

INTRINSIC(v32float16)
set_v32float16(int idx, v8float16 a) { return set_128_512(idx, a); }

INTRINSIC(v8float16)
extract_v8float16(v16float16 a, int idx) { return extract_128_256(a, idx); }

INTRINSIC(v16float16)
set_v16float16(int idx, v8float16 a) { return set_128_256(idx, a); }

INTRINSIC(v32float16)
insert(v32float16 v, int idx, v8float16 b) { return insert_128_512(v, idx, b); }

INTRINSIC(v16float16)
insert(v16float16 a, int idx, v8float16 b) { return insert_128_256(a, idx, b); }

INTRINSIC(v32float16)
concat(v8float16 v0, v8float16 v1, v8float16 v2, v8float16 v3) {
  return concat_128_512(v0, v1, v2, v3);
}
INTRINSIC(v16float16) concat(v8float16 v0, v8float16 v1) {
  return concat_128_256(v0, v1);
}

INTRINSIC(v16float8)
extract_v16float8(v64float8 a, int idx) {
  return {extract_128_512(a.data, idx)};
}

INTRINSIC(v16float8)
extract_v16float8(v32float8 a, int idx) {
  return {extract_128_256(a.data, idx)};
}

INTRINSIC(v64float8) set_v64float8(int idx, v16float8 a) {
  return {set_128_512(idx, a.data)};
}
INTRINSIC(v32float8) set_v32float8(int idx, v16float8 a) {
  return {set_128_256(idx, a.data)};
}

// v64float8

INTRINSIC(v64float8) insert(v64float8 a, int idx, v16float8 b) {
  return {insert_128_512(a.data, idx, b.data)};
}

INTRINSIC(v64float8)
concat(v16float8 a0, v16float8 a1, v16float8 a2, v16float8 a3) {
  return {concat_128_512(a0.data, a1.data, a2.data, a3.data)};
}

// v32float8

INTRINSIC(v32float8) insert(v32float8 a, int idx, v16float8 b) {
  return {insert_128_256(a.data, idx, b.data)};
}

INTRINSIC(v32float8)
concat(v16float8 a0, v16float8 a1) {
  return {concat_128_256(a0.data, a1.data)};
}

#ifdef ME_HAS_FP6_FP4

INTRINSIC(v32float4)
extract_v32float4(v128float4 a, int idx) {
  return {extract_128_512(a.data, idx)};
}

INTRINSIC(v32float4)
extract_v32float4(v64float4 a, int idx) {
  return {extract_128_256(a.data, idx)};
}

INTRINSIC(v128float4) set_v128float4(int idx, v32float4 a) {
  return {set_128_512(idx, a.data)};
}
INTRINSIC(v64float4) set_v64float4(int idx, v32float4 a) {
  return {set_128_256(idx, a.data)};
}

// v128float4

INTRINSIC(v128float4) insert(v128float4 a, int idx, v32float4 b) {
  return {insert_128_512(a.data, idx, b.data)};
}

INTRINSIC(v128float4)
concat(v32float4 a0, v32float4 a1, v32float4 a2, v32float4 a3) {
  return {concat_128_512(a0.data, a1.data, a2.data, a3.data)};
}

// v64float4

INTRINSIC(v64float4) insert(v64float4 a, int idx, v32float4 b) {
  return {insert_128_256(a.data, idx, b.data)};
}

INTRINSIC(v64float4)
concat(v32float4 a0, v32float4 a1) {
  return {concat_128_256(a0.data, a1.data)};
}
#endif // ME_HAS_FP6_FP4

#ifdef ME_HAS_MX6

#define UPD_EXT_MX6(TYPE)                                                      \
  INTRINSIC(v128##TYPE) insert(v128##TYPE ex, int idx, v64##TYPE x) {          \
    if (idx == 0) {                                                            \
      return {x.mantissaX,   x.signXS,   x.tileShiftXP,   x.exponentXEG,       \
              ex.mantissaX1, ex.signXS1, ex.tileShiftXP1, ex.exponentXEG1};    \
    } else if (idx == 1) {                                                     \
      return {ex.mantissaX0, ex.signXS0, ex.tileShiftXP0, ex.exponentXEG0,     \
              x.mantissaX,   x.signXS,   x.tileShiftXP,   x.exponentXEG};      \
    }                                                                          \
  }                                                                            \
                                                                               \
  INTRINSIC(v128##TYPE) set_v128##TYPE(int idx, v64##TYPE x) {                 \
    v128##TYPE s;                                                              \
    if (idx == 0) {                                                            \
      return {x.mantissaX,  x.signXS,  x.tileShiftXP,  x.exponentXEG,          \
              s.mantissaX1, s.signXS1, s.tileShiftXP1, s.exponentXEG1};        \
    } else if (idx == 1) {                                                     \
      return {s.mantissaX0, s.signXS0, s.tileShiftXP0, s.exponentXEG0,         \
              x.mantissaX,  x.signXS,  x.tileShiftXP,  x.exponentXEG};         \
    }                                                                          \
  }                                                                            \
                                                                               \
  INTRINSIC(v64##TYPE) extract_v64##TYPE(v128##TYPE ey, int idx) {             \
    if (idx == 0) {                                                            \
      return {ey.mantissaX0, ey.signXS0, ey.tileShiftXP0, ey.exponentXEG0};    \
    } else if (idx == 1) {                                                     \
      return {ey.mantissaX1, ey.signXS1, ey.tileShiftXP1, ey.exponentXEG1};    \
    }                                                                          \
  }                                                                            \
                                                                               \
  INTRINSIC(v256##TYPE) insert(v256##TYPE ex, int idx, v128##TYPE x) {         \
    if (idx == 0) {                                                            \
      ex.mantissaX0 = x.mantissaX0;                                            \
      ex.signXS0 = x.signXS0;                                                  \
      ex.tileShiftXP0 = x.tileShiftXP0;                                        \
      ex.exponentXEG0 = x.exponentXEG0;                                        \
      ex.mantissaX1 = x.mantissaX1;                                            \
      ex.signXS1 = x.signXS1;                                                  \
      ex.tileShiftXP1 = x.tileShiftXP1;                                        \
      ex.exponentXEG1 = x.exponentXEG1;                                        \
    } else if (idx == 1) {                                                     \
      ex.mantissaX2 = x.mantissaX0;                                            \
      ex.signXS2 = x.signXS0;                                                  \
      ex.tileShiftXP2 = x.tileShiftXP0;                                        \
      ex.exponentXEG2 = x.exponentXEG0;                                        \
      ex.mantissaX3 = x.mantissaX1;                                            \
      ex.signXS3 = x.signXS1;                                                  \
      ex.tileShiftXP3 = x.tileShiftXP1;                                        \
      ex.exponentXEG3 = x.exponentXEG1;                                        \
    }                                                                          \
    return ex;                                                                 \
  }                                                                            \
                                                                               \
  INTRINSIC(v256##TYPE) insert(v256##TYPE x, int idx, v64##TYPE a) {           \
    if (idx == 0) {                                                            \
      x.mantissaX0 = a.mantissaX;                                              \
      x.signXS0 = a.signXS;                                                    \
      x.tileShiftXP0 = a.tileShiftXP;                                          \
      x.exponentXEG0 = a.exponentXEG;                                          \
    } else if (idx == 1) {                                                     \
      x.mantissaX1 = a.mantissaX;                                              \
      x.signXS1 = a.signXS;                                                    \
      x.tileShiftXP1 = a.tileShiftXP;                                          \
      x.exponentXEG1 = a.exponentXEG;                                          \
    } else if (idx == 2) {                                                     \
      x.mantissaX2 = a.mantissaX;                                              \
      x.signXS2 = a.signXS;                                                    \
      x.tileShiftXP2 = a.tileShiftXP;                                          \
      x.exponentXEG2 = a.exponentXEG;                                          \
    } else {                                                                   \
      x.mantissaX3 = a.mantissaX;                                              \
      x.signXS3 = a.signXS;                                                    \
      x.tileShiftXP3 = a.tileShiftXP;                                          \
      x.exponentXEG3 = a.exponentXEG;                                          \
    }                                                                          \
    return x;                                                                  \
  }                                                                            \
                                                                               \
  INTRINSIC(v256##TYPE) set_v256##TYPE(int idx, v128##TYPE x) {                \
    v256##TYPE s;                                                              \
    if (idx == 0) {                                                            \
      s.mantissaX0 = x.mantissaX0;                                             \
      s.signXS0 = x.signXS0;                                                   \
      s.tileShiftXP0 = x.tileShiftXP0;                                         \
      s.exponentXEG0 = x.exponentXEG0;                                         \
      s.mantissaX1 = x.mantissaX1;                                             \
      s.signXS1 = x.signXS1;                                                   \
      s.tileShiftXP1 = x.tileShiftXP1;                                         \
      s.exponentXEG1 = x.exponentXEG1;                                         \
    } else if (idx == 1) {                                                     \
      s.mantissaX2 = x.mantissaX0;                                             \
      s.signXS2 = x.signXS0;                                                   \
      s.tileShiftXP2 = x.tileShiftXP0;                                         \
      s.exponentXEG2 = x.exponentXEG0;                                         \
      s.mantissaX3 = x.mantissaX1;                                             \
      s.signXS3 = x.signXS1;                                                   \
      s.tileShiftXP3 = x.tileShiftXP1;                                         \
      s.exponentXEG3 = x.exponentXEG1;                                         \
    }                                                                          \
    return s;                                                                  \
  }                                                                            \
                                                                               \
  INTRINSIC(v128##TYPE) extract_v128##TYPE(v256##TYPE ey, int idx) {           \
    if (idx == 0) {                                                            \
      return {ey.mantissaX0, ey.signXS0, ey.tileShiftXP0, ey.exponentXEG0,     \
              ey.mantissaX1, ey.signXS1, ey.tileShiftXP1, ey.exponentXEG1};    \
    } else if (idx == 1) {                                                     \
      return {ey.mantissaX2, ey.signXS2, ey.tileShiftXP2, ey.exponentXEG2,     \
              ey.mantissaX3, ey.signXS3, ey.tileShiftXP3, ey.exponentXEG3};    \
    }                                                                          \
  }                                                                            \
                                                                               \
  INTRINSIC(v256##TYPE) set_v256##TYPE(int idx, v64##TYPE x) {                 \
    v256##TYPE s;                                                              \
    if (idx == 0) {                                                            \
      s.mantissaX0 = x.mantissaX;                                              \
      s.signXS0 = x.signXS;                                                    \
      s.tileShiftXP0 = x.tileShiftXP;                                          \
      s.exponentXEG0 = x.exponentXEG;                                          \
    } else if (idx == 1) {                                                     \
      s.mantissaX1 = x.mantissaX;                                              \
      s.signXS1 = x.signXS;                                                    \
      s.tileShiftXP1 = x.tileShiftXP;                                          \
      s.exponentXEG1 = x.exponentXEG;                                          \
    } else if (idx == 2) {                                                     \
      s.mantissaX2 = x.mantissaX;                                              \
      s.signXS2 = x.signXS;                                                    \
      s.tileShiftXP2 = x.tileShiftXP;                                          \
      s.exponentXEG2 = x.exponentXEG;                                          \
    } else {                                                                   \
      s.mantissaX3 = x.mantissaX;                                              \
      s.signXS3 = x.signXS;                                                    \
      s.tileShiftXP3 = x.tileShiftXP;                                          \
      s.exponentXEG3 = x.exponentXEG;                                          \
    }                                                                          \
    return s;                                                                  \
  }

UPD_EXT_MX6(mx6)
UPD_EXT_MX6(mx6b)
#endif // ME_HAS_MX6

#ifdef ME_HAS_MX_OCP
#define EXTRACT_MX(T1, T2)                                                     \
  INTRINSIC(T1)                                                                \
  extract_##T1(T2 ey, int idx) {                                               \
    if (idx == 0)                                                              \
      return ey.l;                                                             \
    return ey.h;                                                               \
  }

EXTRACT_MX(v64mxint8_ebs8, v128mxint8_ebs8)
EXTRACT_MX(v64mxint8_ebs16, v128mxint8_ebs16)
EXTRACT_MX(v64mxint8_ebs32, v128mxint8_ebs32)
EXTRACT_MX(v64mxfp8, v128mxfp8)
EXTRACT_MX(v64mxfp6, v128mxfp6)
EXTRACT_MX(v64mxfp4, v128mxfp4)
EXTRACT_MX(v64mxint8, v128mxint8)
EXTRACT_MX(v64bfp16, v128bfp16)

/* Extract v32 from v64 - uses .l and .h struct members */
#define EXTRACT_MX_V32(T1, T2)                                                 \
  INTRINSIC(T1)                                                                \
  extract_##T1(T2 ey, int idx) {                                               \
    if (idx == 0)                                                              \
      return ey.l;                                                             \
    return ey.h;                                                               \
  }

EXTRACT_MX_V32(v32mxint8_ebs8, v64mxint8_ebs8)
EXTRACT_MX_V32(v32mxint8_ebs16, v64mxint8_ebs16)
EXTRACT_MX_V32(v32mxint8_ebs32, v64mxint8_ebs32)
EXTRACT_MX_V32(v32mxfp8, v64mxfp8)
EXTRACT_MX_V32(v32mxfp6, v64mxfp6)
EXTRACT_MX_V32(v32mxfp4, v64mxfp4)

/* Insert v32 into v64 - uses .l and .h struct members */
#define INSERT_MX_V64_V32(T1, T2)                                              \
  INTRINSIC(T1)                                                                \
  insert(T1 v, int idx, T2 vsub) {                                             \
    T1 ret;                                                                    \
    if (idx == 0) {                                                            \
      ret.l = vsub;                                                            \
      ret.h = v.h;                                                             \
    } else {                                                                   \
      ret.l = v.l;                                                             \
      ret.h = vsub;                                                            \
    }                                                                          \
    return ret;                                                                \
  }

INSERT_MX_V64_V32(v64mxint8_ebs8, v32mxint8_ebs8)
INSERT_MX_V64_V32(v64mxint8_ebs16, v32mxint8_ebs16)
INSERT_MX_V64_V32(v64mxint8_ebs32, v32mxint8_ebs32)
INSERT_MX_V64_V32(v64mxfp8, v32mxfp8)
INSERT_MX_V64_V32(v64mxfp6, v32mxfp6)
INSERT_MX_V64_V32(v64mxfp4, v32mxfp4)

#define INSERT_MX_V128_V64(T1, T2)                                             \
  INTRINSIC(T1)                                                                \
  insert(T1 v, int idx, T2 vsub) {                                             \
    T1 ret;                                                                    \
    if (idx == 0) {                                                            \
      ret.l = vsub;                                                            \
      ret.h = v.h;                                                             \
    } else {                                                                   \
      ret.l = v.l;                                                             \
      ret.h = vsub;                                                            \
    }                                                                          \
    return ret;                                                                \
  }

INSERT_MX_V128_V64(v128mxint8_ebs8, v64mxint8_ebs8)
INSERT_MX_V128_V64(v128mxint8_ebs16, v64mxint8_ebs16)
INSERT_MX_V128_V64(v128mxint8_ebs32, v64mxint8_ebs32)
INSERT_MX_V128_V64(v128mxfp8, v64mxfp8)
INSERT_MX_V128_V64(v128mxfp6, v64mxfp6)
INSERT_MX_V128_V64(v128mxfp4, v64mxfp4)

#define INSERT_MX_V128_V32(T1, T2, T64)                                        \
  INTRINSIC(T1)                                                                \
  insert(T1 v, int idx, T2 vsub) {                                             \
    T1 ret;                                                                    \
    if (idx == 0) {                                                            \
      ret.l = insert(v.l, 0, vsub);                                            \
      ret.h = v.h;                                                             \
    } else if (idx == 1) {                                                     \
      ret.l = insert(v.l, 1, vsub);                                            \
      ret.h = v.h;                                                             \
    } else if (idx == 2) {                                                     \
      ret.l = v.l;                                                             \
      ret.h = insert(v.h, 0, vsub);                                            \
    } else {                                                                   \
      ret.l = v.l;                                                             \
      ret.h = insert(v.h, 1, vsub);                                            \
    }                                                                          \
    return ret;                                                                \
  }

INSERT_MX_V128_V32(v128mxint8_ebs8, v32mxint8_ebs8, v64mxint8_ebs8)
INSERT_MX_V128_V32(v128mxint8_ebs16, v32mxint8_ebs16, v64mxint8_ebs16)
INSERT_MX_V128_V32(v128mxint8_ebs32, v32mxint8_ebs32, v64mxint8_ebs32)
INSERT_MX_V128_V32(v128mxfp8, v32mxfp8, v64mxfp8)
INSERT_MX_V128_V32(v128mxfp6, v32mxfp6, v64mxfp6)
INSERT_MX_V128_V32(v128mxfp4, v32mxfp4, v64mxfp4)

#define SET_MX_V64_V32(T1, T2)                                                 \
  INTRINSIC(T1)                                                                \
  set_##T1(int idx, T2 vsub) {                                                 \
    T1 ret;                                                                    \
    T1 undefValue;                                                             \
    if (idx == 0) {                                                            \
      ret.l = vsub;                                                            \
      ret.h = undefValue.h;                                                    \
    } else {                                                                   \
      ret.l = undefValue.l;                                                    \
      ret.h = vsub;                                                            \
    }                                                                          \
    return ret;                                                                \
  }

SET_MX_V64_V32(v64mxint8_ebs8, v32mxint8_ebs8)
SET_MX_V64_V32(v64mxint8_ebs16, v32mxint8_ebs16)
SET_MX_V64_V32(v64mxint8_ebs32, v32mxint8_ebs32)
SET_MX_V64_V32(v64mxfp8, v32mxfp8)
SET_MX_V64_V32(v64mxfp6, v32mxfp6)
SET_MX_V64_V32(v64mxfp4, v32mxfp4)

#define SET_MX_V128_V64(T1, T2)                                                \
  INTRINSIC(T1)                                                                \
  set_##T1(int idx, T2 vsub) {                                                 \
    T1 ret;                                                                    \
    T1 undefValue;                                                             \
    if (idx == 0) {                                                            \
      ret.l = vsub;                                                            \
      ret.h = undefValue.h;                                                    \
    } else {                                                                   \
      ret.l = undefValue.l;                                                    \
      ret.h = vsub;                                                            \
    }                                                                          \
    return ret;                                                                \
  }

SET_MX_V128_V64(v128mxint8_ebs8, v64mxint8_ebs8)
SET_MX_V128_V64(v128mxint8_ebs16, v64mxint8_ebs16)
SET_MX_V128_V64(v128mxint8_ebs32, v64mxint8_ebs32)
SET_MX_V128_V64(v128mxfp8, v64mxfp8)
SET_MX_V128_V64(v128mxfp6, v64mxfp6)
SET_MX_V128_V64(v128mxfp4, v64mxfp4)

#define SET_MX_V128_V32(T1, T2, T64)                                           \
  INTRINSIC(T1)                                                                \
  set_##T1(int idx, T2 vsub) {                                                 \
    T1 ret;                                                                    \
    T1 undefValue;                                                             \
    if (idx == 0) {                                                            \
      ret.l = set_##T64(0, vsub);                                              \
      ret.h = undefValue.h;                                                    \
    } else if (idx == 1) {                                                     \
      ret.l = set_##T64(1, vsub);                                              \
      ret.h = undefValue.h;                                                    \
    } else if (idx == 2) {                                                     \
      ret.l = undefValue.l;                                                    \
      ret.h = set_##T64(0, vsub);                                              \
    } else {                                                                   \
      ret.l = undefValue.l;                                                    \
      ret.h = set_##T64(1, vsub);                                              \
    }                                                                          \
    return ret;                                                                \
  }

SET_MX_V128_V32(v128mxint8_ebs8, v32mxint8_ebs8, v64mxint8_ebs8)
SET_MX_V128_V32(v128mxint8_ebs16, v32mxint8_ebs16, v64mxint8_ebs16)
SET_MX_V128_V32(v128mxint8_ebs32, v32mxint8_ebs32, v64mxint8_ebs32)
SET_MX_V128_V32(v128mxfp8, v32mxfp8, v64mxfp8)
SET_MX_V128_V32(v128mxfp6, v32mxfp6, v64mxfp6)
SET_MX_V128_V32(v128mxfp4, v32mxfp4, v64mxfp4)

#define INSERT_MX_MAGNITUDE_V64(T1, T2, BUILTIN)                               \
  INTRINSIC(T1) insert(T1 a, T2 b) {                                           \
    T1 ret;                                                                    \
    BUILTIN(ret.l.data, ret.h.data, b, a.l.data, a.h.data);                    \
    return ret;                                                                \
  }

INSERT_MX_MAGNITUDE_V64(v64mxint8_ebs8, v64int8,
                        __builtin_aie4_insert_magnitude_v64mxint8)
INSERT_MX_MAGNITUDE_V64(v64mxint8_ebs16, v64int8,
                        __builtin_aie4_insert_magnitude_v64mxint8)
INSERT_MX_MAGNITUDE_V64(v64mxint8_ebs32, v64int8,
                        __builtin_aie4_insert_magnitude_v64mxint8)

#define INSERT_MX_MAGNITUDE_V64_FP(T1, T2, BUILTIN)                            \
  INTRINSIC(T1) insert(T1 a, T2 b) {                                           \
    T1 ret;                                                                    \
    BUILTIN(ret.l.data, ret.h.data, b.data, a.l.data, a.h.data);               \
    return ret;                                                                \
  }

INSERT_MX_MAGNITUDE_V64_FP(v64mxfp8, v64float8,
                           __builtin_aie4_insert_magnitude_v64mxfp8)
INSERT_MX_MAGNITUDE_V64_FP(v64mxfp6, v64float8,
                           __builtin_aie4_insert_magnitude_v64mxfp6)
INSERT_MX_MAGNITUDE_V64_FP(v64mxfp4, v64float8,
                           __builtin_aie4_insert_magnitude_v64mxfp4)

#define INSERT_MX_MAGNITUDE_V128(T1, T2, BUILTIN)                              \
  INTRINSIC(T1) insert(T1 a, T2 b) {                                           \
    T1 ret;                                                                    \
    BUILTIN(ret.l.l.data, ret.l.h.data, ret.h.l.data, ret.h.h.data, b,         \
            a.l.l.data, a.l.h.data, a.h.l.data, a.h.h.data);                   \
    return ret;                                                                \
  }

INSERT_MX_MAGNITUDE_V128(v128mxint8_ebs8, v128int8,
                         __builtin_aie4_insert_magnitude_v128mxint8)
INSERT_MX_MAGNITUDE_V128(v128mxint8_ebs16, v128int8,
                         __builtin_aie4_insert_magnitude_v128mxint8)
INSERT_MX_MAGNITUDE_V128(v128mxint8_ebs32, v128int8,
                         __builtin_aie4_insert_magnitude_v128mxint8)

#define INSERT_MX_MAGNITUDE_V128_FP(T1, T2, BUILTIN)                           \
  INTRINSIC(T1) insert(T1 a, T2 b) {                                           \
    T1 ret;                                                                    \
    BUILTIN(ret.l.l.data, ret.l.h.data, ret.h.l.data, ret.h.h.data, b.data,    \
            a.l.l.data, a.l.h.data, a.h.l.data, a.h.h.data);                   \
    return ret;                                                                \
  }

INSERT_MX_MAGNITUDE_V128_FP(v128mxfp8, v128float8,
                            __builtin_aie4_insert_magnitude_v128mxfp8)
INSERT_MX_MAGNITUDE_V128_FP(v128mxfp6, v128float8,
                            __builtin_aie4_insert_magnitude_v128mxfp6)
INSERT_MX_MAGNITUDE_V128_FP(v128mxfp4, v128float8,
                            __builtin_aie4_insert_magnitude_v128mxfp4)

// Insert exponent into v64 mx types
#define INSERT_MX_EXPONENT_V64(T1, T2, BUILTIN)                                \
  INTRINSIC(T1) insert(T1 a, T2 b) {                                           \
    T1 ret;                                                                    \
    BUILTIN(ret.l.data, ret.h.data, b, a.l.data, a.h.data);                    \
    return ret;                                                                \
  }

INSERT_MX_EXPONENT_V64(v64mxint8_ebs8, v8uint8,
                       __builtin_aie4_insert_exponent_v64mxint8)
INSERT_MX_EXPONENT_V64(v64mxint8_ebs16, v8uint8,
                       __builtin_aie4_insert_exponent_v64mxint8)
INSERT_MX_EXPONENT_V64(v64mxint8_ebs32, v8uint8,
                       __builtin_aie4_insert_exponent_v64mxint8)
INSERT_MX_EXPONENT_V64(v64mxfp8, v2uint8,
                       __builtin_aie4_insert_exponent_v64mxfp8)
INSERT_MX_EXPONENT_V64(v64mxfp6, v2uint8,
                       __builtin_aie4_insert_exponent_v64mxfp6)
INSERT_MX_EXPONENT_V64(v64mxfp4, v2uint8,
                       __builtin_aie4_insert_exponent_v64mxfp4)

// Insert exponent into v128 mxfp types
#define INSERT_MX_EXPONENT_V128_FP(T1, T2, BUILTIN)                            \
  INTRINSIC(T1) insert(T1 a, T2 b) {                                           \
    T1 ret;                                                                    \
    BUILTIN(ret.l.l.data, ret.l.h.data, ret.h.l.data, ret.h.h.data, b,         \
            a.l.l.data, a.l.h.data, a.h.l.data, a.h.h.data);                   \
    return ret;                                                                \
  }

INSERT_MX_EXPONENT_V128_FP(v128mxfp8, v4uint8,
                           __builtin_aie4_insert_exponent_v128mxfp8)
INSERT_MX_EXPONENT_V128_FP(v128mxfp6, v4uint8,
                           __builtin_aie4_insert_exponent_v128mxfp6)
INSERT_MX_EXPONENT_V128_FP(v128mxfp4, v4uint8,
                           __builtin_aie4_insert_exponent_v128mxfp4)

#endif // ME_HAS_MX_OCP

#endif // __AIE4_UPD_EXT_H__
