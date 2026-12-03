//===-------------------- AIEngine AIE4 intrinsics --------------------------===
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2025-2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//

#ifndef AIE4_SCL2VEC_H
#define AIE4_SCL2VEC_H

#define SHIFTX(T)                                                              \
  INTRINSIC(T) shiftx(T a, T b, int pre, unsigned int shift) {                 \
    return __builtin_aie4_vshift_I512_I512(a, b, pre, shift);                  \
  }

#define SHIFT_BYTES(T)                                                         \
  INTRINSIC(T) shift_bytes(T a, T b, unsigned int shift) {                     \
    return shiftx(a, b, 0, shift);                                             \
  }

#define SHIFT(T, SHIFT)                                                        \
  INTRINSIC(T) shift(T a, T b, unsigned int shift) {                           \
    return shiftx(a, b, 0, shift * SHIFT);                                     \
  }

SHIFTX(v128int4)
SHIFTX(v64int8)
SHIFTX(v32int16)
SHIFTX(v16int32)
SHIFTX(v128uint4)
SHIFTX(v64uint8)
SHIFTX(v32uint16)
SHIFTX(v16uint32)
SHIFTX(v32float16)
SHIFTX(v16float)
SHIFTX(v16accfloat)

INTRINSIC(v32bfloat16)
shiftx(v32bfloat16 a, v32bfloat16 b, int pre, unsigned int shift) {
  return __builtin_aie4_vshift_bf512_bf512(a, b, pre, shift);
}
#ifdef ME_HAS_FP6_FP4
INTRINSIC(v128float4)
shiftx(v128float4 a, v128float4 b, int pre, unsigned int shift) {
  return {__builtin_aie4_vshift_I512_I512(a.data, b.data, pre, shift)};
}
#endif // ME_HAS_FP6_FP4
INTRINSIC(v64float8)
shiftx(v64float8 a, v64float8 b, int pre, unsigned int shift) {
  return {__builtin_aie4_vshift_I512_I512(a.data, b.data, pre, shift)};
}
SHIFT_BYTES(v128int4)
SHIFT_BYTES(v64int8)
SHIFT_BYTES(v32int16)
SHIFT_BYTES(v16int32)
SHIFT_BYTES(v128uint4)
SHIFT_BYTES(v64uint8)
SHIFT_BYTES(v32uint16)
SHIFT_BYTES(v16uint32)
SHIFT_BYTES(v32bfloat16)
SHIFT_BYTES(v32float16)
SHIFT_BYTES(v64float8)
SHIFT_BYTES(v16float)
SHIFT_BYTES(v16accfloat)
#ifdef ME_HAS_FP6_FP4
SHIFT_BYTES(v128float4)
#endif // ME_HAS_FP6_FP4
SHIFT(v64int8, 1)
SHIFT(v32int16, 2)
SHIFT(v16int32, 4)
SHIFT(v64uint8, 1)
SHIFT(v32uint16, 2)
SHIFT(v16uint32, 4)
SHIFT(v32bfloat16, 2)
SHIFT(v32float16, 2)
SHIFT(v64float8, 1)
SHIFT(v16float, 4)
SHIFT(v16accfloat, 4)

#undef SHIFT
#undef SHIFT_BYTES
#undef SHIFTX

template <typename T> inline auto vector_extract(T a, int idx, int sign) {
  return a[idx];
}
template <typename T>
inline decltype(auto) vector_extract64(T a, int idx, int sign) {
  idx *= 2;

  return sign ? (v2int32){a[idx], a[idx + 1]} : (v2uint32){a[idx], a[idx + 1]};
}

INTRINSIC(v2int4) extract_v2int4(v128int4 v, int idx, int sign) {
  return vector_extract(v, idx, sign);
}
INTRINSIC(v4int4) extract_v4int4(v128int4 v, int idx, int sign) {
  return (v4int4)(short)vector_extract((v32int16)v, idx, sign);
}
INTRINSIC(v8int4) extract_v8int4(v128int4 v, int idx, int sign) {
  return (v8int4)vector_extract((v16int32)v, idx, sign);
}
INTRINSIC(v16int4) extract_v16int4(v128int4 v, int idx, int sign) {
  return vector_extract64((v16int32)v, idx, sign);
}
INTRINSIC(mask64) extract_mask64(v128int4 v, int idx, int sign) {
  return (mask64)vector_extract64((v16int32)v, idx, sign);
}
INTRINSIC(char) extract_elem(v64int8 v, int idx, int sign) {
  return vector_extract(v, idx, sign);
}
INTRINSIC(v2int8) extract_v2int8(v64int8 v, int idx, int sign) {
  return (v2int8)(short)vector_extract((v32int16)v, idx, sign);
}
INTRINSIC(v4int8) extract_v4int8(v64int8 v, int idx, int sign) {
  return (v4int8)vector_extract((v16int32)v, idx, sign);
}
INTRINSIC(v8int8) extract_v8int8(v64int8 v, int idx, int sign) {
  return vector_extract64((v16int32)v, idx, sign);
}
INTRINSIC(mask64) extract_mask64(v64int8 v, int idx, int sign) {
  return (mask64)vector_extract64((v16int32)v, idx, sign);
}
INTRINSIC(short) extract_elem(v32int16 v, int idx, int sign) {
  return vector_extract(v, idx, sign);
}
INTRINSIC(v2int16) extract_v2int16(v32int16 v, int idx, int sign) {
  return (v2int16)vector_extract((v16int32)v, idx, sign);
}
INTRINSIC(v4int16) extract_v4int16(v32int16 v, int idx, int sign) {
  return vector_extract64((v16int32)v, idx, sign);
}
INTRINSIC(mask64) extract_mask64(v32int16 v, int idx, int sign) {
  return (mask64)vector_extract64((v16int32)v, idx, sign);
}
INTRINSIC(int) extract_elem(v16int32 v, int idx, int sign) {
  return vector_extract(v, idx, sign);
}
INTRINSIC(v2int32) extract_v2int32(v16int32 v, int idx, int sign) {
  return vector_extract64((v16int32)v, idx, sign);
}
INTRINSIC(mask64) extract_mask64(v16int32 v, int idx, int sign) {
  return (mask64)vector_extract64((v16int32)v, idx, sign);
}
INTRINSIC(v2uint4) extract_v2uint4(v128uint4 v, int idx, int sign) {
  return vector_extract(v, idx, sign);
}
INTRINSIC(v4uint4) extract_v4uint4(v128uint4 v, int idx, int sign) {
  return (v4uint4)(short)vector_extract((v32uint16)v, idx, sign);
}
INTRINSIC(v8uint4) extract_v8uint4(v128uint4 v, int idx, int sign) {
  return (v8uint4)vector_extract((v16uint32)v, idx, sign);
}
INTRINSIC(v16uint4) extract_v16uint4(v128uint4 v, int idx, int sign) {
  return vector_extract64((v16uint32)v, idx, sign);
}
INTRINSIC(mask64) extract_mask64(v128uint4 v, int idx, int sign) {
  return (mask64)vector_extract64((v16uint32)v, idx, sign);
}
INTRINSIC(unsigned char) extract_elem(v64uint8 v, int idx, int sign) {
  return vector_extract(v, idx, sign);
}
INTRINSIC(v2uint8) extract_v2uint8(v64uint8 v, int idx, int sign) {
  return (v2uint8)(short)vector_extract((v32uint16)v, idx, sign);
}
INTRINSIC(v4uint8) extract_v4uint8(v64uint8 v, int idx, int sign) {
  return (v4uint8)vector_extract((v16uint32)v, idx, sign);
}
INTRINSIC(v8uint8) extract_v8uint8(v64uint8 v, int idx, int sign) {
  return vector_extract64((v16uint32)v, idx, sign);
}
INTRINSIC(mask64) extract_mask64(v64uint8 v, int idx, int sign) {
  return (mask64)vector_extract64((v16uint32)v, idx, sign);
}
INTRINSIC(unsigned short) extract_elem(v32uint16 v, int idx, int sign) {
  return vector_extract(v, idx, sign);
}
INTRINSIC(v2uint16) extract_v2uint16(v32uint16 v, int idx, int sign) {
  return (v2uint16)vector_extract((v16uint32)v, idx, sign);
}
INTRINSIC(v4uint16) extract_v4uint16(v32uint16 v, int idx, int sign) {
  return vector_extract64((v16uint32)v, idx, sign);
}
INTRINSIC(mask64) extract_mask64(v32uint16 v, int idx, int sign) {
  return (mask64)vector_extract64((v16uint32)v, idx, sign);
}
INTRINSIC(unsigned int) extract_elem(v16uint32 v, int idx, int sign) {
  return vector_extract(v, idx, sign);
}
INTRINSIC(v2uint32) extract_v2uint32(v16uint32 v, int idx, int sign) {
  return vector_extract64((v16int32)v, idx, sign);
}
INTRINSIC(mask64) extract_mask64(v16uint32 v, int idx, int sign) {
  return (mask64)vector_extract64((v16uint32)v, idx, sign);
}

INTRINSIC(bfloat16) extract_elem(v32bfloat16 v, int idx, int sign) {
  short elem = vector_extract((v32int16)v, idx, sign);

  return __builtin_bit_cast(bfloat16, elem);
}
INTRINSIC(v2bfloat16) extract_v2bfloat16(v32bfloat16 v, int idx, int sign) {
  int elem = vector_extract((v16int32)v, idx, sign);

  return __builtin_bit_cast(v2bfloat16, elem);
}
INTRINSIC(v4bfloat16) extract_v4bfloat16(v32bfloat16 v, int idx, int sign) {
  v2int32 elem = vector_extract64((v16int32)v, idx, sign);

  return __builtin_bit_cast(v4bfloat16, elem);
}
INTRINSIC(mask64) extract_mask64(v32bfloat16 v, int idx, int sign) {
  return (mask64)vector_extract64((v16int32)v, idx, sign);
}
INTRINSIC(float16) extract_elem(v32float16 v, int idx, int sign) {
  return vector_extract(v, idx, sign);
}
INTRINSIC(v2float16) extract_v2float16(v32float16 v, int idx, int sign) {
  int elem = vector_extract((v16int32)v, idx, sign);

  return __builtin_bit_cast(v2float16, elem);
}
INTRINSIC(v4float16) extract_v4float16(v32float16 v, int idx, int sign) {
  v2int32 elem = vector_extract64((v16int32)v, idx, sign);

  return __builtin_bit_cast(v4float16, elem);
}
INTRINSIC(mask64) extract_mask64(v32float16 v, int idx, int sign) {
  return (mask64)vector_extract64((v16int32)v, idx, sign);
}
INTRINSIC(float8) extract_elem(v64float8 v, int idx, int sign) {
  return {(uint8_t)vector_extract(v.data, idx, sign)};
}
INTRINSIC(v2float8) extract_v2float8(v64float8 v, int idx, int sign) {
  return {(v2int8)(short)vector_extract((v32int16)v.data, idx, sign)};
}
INTRINSIC(v4float8) extract_v4float8(v64float8 v, int idx, int sign) {
  return {vector_extract((v16int32)v.data, idx, sign)};
}
INTRINSIC(v8float8) extract_v8float8(v64float8 v, int idx, int sign) {
  return {vector_extract64((v16int32)v.data, idx, sign)};
}
INTRINSIC(mask64) extract_mask64(v64float8 v, int idx, int sign) {
  return (mask64)vector_extract64((v16int32)v.data, idx, sign);
}

INTRINSIC(float) extract_elem(v16float v, int idx, int sign) {
  return vector_extract(v, idx, sign);
}
INTRINSIC(v2float) extract_v2float(v16float v, int idx, int sign) {
  float elem1 = vector_extract(v, idx, sign);

  float elem2 = vector_extract(v, idx + 1, sign);

  v2float val{elem1, elem2};

  return val;
}

INTRINSIC(float) extract_elem(v16accfloat v, int idx, int sign) {
  return extract_elem((v16float)v, idx, sign);
}
INTRINSIC(v2float) extract_v2float(v16accfloat v, int idx, int sign) {
  return extract_v2float((v16float)v, idx, sign);
}
#define EXTRACT(T, RET, SUFFIX, SIGN)                                          \
  INTRINSIC(RET) extract_##SUFFIX(T v, int idx) {                              \
    return extract_##SUFFIX(v, idx, __SIGN_##SIGN);                            \
  }

EXTRACT(v128int4, v2int4, v2int4, SIGNED)
EXTRACT(v128int4, v4int4, v4int4, SIGNED)
EXTRACT(v128int4, v8int4, v8int4, SIGNED)
EXTRACT(v128int4, v16int4, v16int4, SIGNED)
EXTRACT(v64int8, char, elem, SIGNED)
EXTRACT(v64int8, v2int8, v2int8, SIGNED)
EXTRACT(v64int8, v4int8, v4int8, SIGNED)
EXTRACT(v64int8, v8int8, v8int8, SIGNED)
EXTRACT(v32int16, short, elem, SIGNED)
EXTRACT(v32int16, v2int16, v2int16, SIGNED)
EXTRACT(v32int16, v4int16, v4int16, SIGNED)
EXTRACT(v16int32, int, elem, SIGNED)
EXTRACT(v16int32, v2int32, v2int32, SIGNED)
EXTRACT(v128uint4, v2uint4, v2uint4, UNSIGNED)
EXTRACT(v128uint4, v4uint4, v4uint4, UNSIGNED)
EXTRACT(v128uint4, v8uint4, v8uint4, UNSIGNED)
EXTRACT(v128uint4, v16uint4, v16uint4, UNSIGNED)
EXTRACT(v64uint8, unsigned char, elem, UNSIGNED)
EXTRACT(v64uint8, v2uint8, v2uint8, UNSIGNED)
EXTRACT(v64uint8, v4uint8, v4uint8, UNSIGNED)
EXTRACT(v64uint8, v8uint8, v8uint8, UNSIGNED)
EXTRACT(v32uint16, unsigned short, elem, UNSIGNED)
EXTRACT(v32uint16, v2uint16, v2uint16, UNSIGNED)
EXTRACT(v32uint16, v4uint16, v4uint16, UNSIGNED)
EXTRACT(v16uint32, unsigned int, elem, UNSIGNED)
EXTRACT(v16uint32, v2uint32, v2uint32, UNSIGNED)
EXTRACT(v16float, float, elem, SIGNED)
EXTRACT(v16float, v2float, v2float, SIGNED)
EXTRACT(v16accfloat, float, elem, SIGNED)
EXTRACT(v16accfloat, v2float, v2float, SIGNED)
EXTRACT(v32bfloat16, bfloat16, elem, SIGNED)
EXTRACT(v32bfloat16, v2bfloat16, v2bfloat16, SIGNED)
EXTRACT(v32bfloat16, v4bfloat16, v4bfloat16, SIGNED)
EXTRACT(v32float16, float16, elem, SIGNED)
EXTRACT(v32float16, v2float16, v2float16, SIGNED)
EXTRACT(v32float16, v4float16, v4float16, SIGNED)
EXTRACT(v64float8, float8, elem, SIGNED)
EXTRACT(v64float8, v2float8, v2float8, SIGNED)
EXTRACT(v64float8, v4float8, v4float8, SIGNED)
EXTRACT(v64float8, v8float8, v8float8, SIGNED)

#undef EXTRACT

INTRINSIC(void *) ext_address(v64int8 v, int idx) {
  return (void *)vector_extract(v, idx, __SIGN_UNSIGNED);
}
INTRINSIC(void *) ext_address(v32int16 v, int idx) {
  return (void *)vector_extract(v, idx, __SIGN_UNSIGNED);
}
INTRINSIC(void *) ext_address(v16int32 v, int idx) {
  return (void *)vector_extract(v, idx, __SIGN_UNSIGNED);
}
INTRINSIC(void *) extract_address(v64int8 v, int idx) {
  return ext_address(v, idx);
}
INTRINSIC(void *) extract_address(v32int16 v, int idx) {
  return ext_address(v, idx);
}
INTRINSIC(void *) extract_address(v16int32 v, int idx) {
  return ext_address(v, idx);
}
inline v32int32 vector_broadcast64_1024(v2int32 b) {
  return {b[0], b[1], b[0], b[1], b[0], b[1], b[0], b[1], b[0], b[1], b[0],
          b[1], b[0], b[1], b[0], b[1], b[0], b[1], b[0], b[1], b[0], b[1],
          b[0], b[1], b[0], b[1], b[0], b[1], b[0], b[1], b[0], b[1]};
}
inline v32uint32 vector_broadcast64_1024(v2uint32 b) {
  return {b[0], b[1], b[0], b[1], b[0], b[1], b[0], b[1], b[0], b[1], b[0],
          b[1], b[0], b[1], b[0], b[1], b[0], b[1], b[0], b[1], b[0], b[1],
          b[0], b[1], b[0], b[1], b[0], b[1], b[0], b[1], b[0], b[1]};
}
inline v16int32 vector_broadcast64(v2int32 b) {
  return {b[0], b[1], b[0], b[1], b[0], b[1], b[0], b[1],
          b[0], b[1], b[0], b[1], b[0], b[1], b[0], b[1]};
}
inline v16uint32 vector_broadcast64(v2uint32 b) {
  return {b[0], b[1], b[0], b[1], b[0], b[1], b[0], b[1],
          b[0], b[1], b[0], b[1], b[0], b[1], b[0], b[1]};
}

INTRINSIC(v64int8) broadcast_s8(int b) { return (char)b - v64int8{0}; }
INTRINSIC(v32int16) broadcast_s16(int b) { return (short)b - v32int16{0}; }
INTRINSIC(v16int32) broadcast_s32(int b) { return b - v16int32{0}; }
INTRINSIC(v16int32) broadcast_s64(mask64 b) {
  return vector_broadcast64((v2int32)b);
}
INTRINSIC(v16int32) broadcast_v2s32(v2int32 b) { return vector_broadcast64(b); }
INTRINSIC(v64uint8) broadcast_u8(unsigned int b) {
  return (unsigned char)b - v64uint8{0};
}
INTRINSIC(v32uint16) broadcast_u16(unsigned int b) {
  return (unsigned short)b - v32uint16{0};
}
INTRINSIC(v16uint32) broadcast_u32(unsigned int b) { return b - v16uint32{0}; }
INTRINSIC(v16uint32) broadcast_u64(mask64 b) {
  return vector_broadcast64((v2uint32)b);
}
INTRINSIC(v16uint32) broadcast_v2u32(v2uint32 b) {
  return vector_broadcast64(b);
}
INTRINSIC(v32bfloat16) broadcast_bfloat16(bfloat16 b) {
  return b - v32bfloat16{0};
}
INTRINSIC(v32float16) broadcast_float16(float16 b) {
  short as_short = __builtin_bit_cast(short, b);

  return __builtin_bit_cast(v32float16, broadcast_s16(as_short));
}
INTRINSIC(v64float8) broadcast_float8(float8 b) {
  char as_char = (b.data & 0xFF);

  return {broadcast_s8(as_char)};
}
INTRINSIC(v16float) broadcast_float(float b) {
  int as_int = __builtin_bit_cast(int, b);

  return __builtin_bit_cast(v16float, broadcast_s32(as_int));
}
INTRINSIC(v16accfloat) broadcast_float(accfloat b) {
  int as_int = __builtin_bit_cast(int, b);

  return __builtin_bit_cast(v16accfloat, broadcast_s32(as_int));
}
INTRINSIC(v128int4) broadcast_to_v128int4(v2int4 b) { return b - v128int4{0}; }
INTRINSIC(v128int4) broadcast_to_v128int4(v4int4 b) {
  return broadcast_s16((short)b);
}
INTRINSIC(v128int4) broadcast_to_v128int4(v8int4 b) {
  return broadcast_s32((int)b);
}
INTRINSIC(v128int4) broadcast_to_v128int4(v16int4 b) {
  return vector_broadcast64((v2int32)b);
}
INTRINSIC(v256int4) broadcast_to_v256int4(v2int4 b) { return b - v256int4{0}; }
INTRINSIC(v256int4) broadcast_to_v256int4(v4int4 b) {
  return (short)b - v64int16{0};
}
INTRINSIC(v256int4) broadcast_to_v256int4(v8int4 b) {
  return (int)b - v32int32{0};
}
INTRINSIC(v256int4) broadcast_to_v256int4(v16int4 b) {
  return vector_broadcast64_1024((v2int32)b);
}
INTRINSIC(v64int8) broadcast_to_v64int8(int b) { return (char)b - v64int8{0}; }
INTRINSIC(v64int8) broadcast_to_v64int8(v2int8 b) {
  return broadcast_s16((short)b);
}
INTRINSIC(v64int8) broadcast_to_v64int8(v4int8 b) {
  return broadcast_s32((int)b);
}
INTRINSIC(v64int8) broadcast_to_v64int8(v8int8 b) {
  return vector_broadcast64((v2int32)b);
}
INTRINSIC(v128int8) broadcast_to_v128int8(int b) {
  return (char)b - v128int8{0};
}
INTRINSIC(v128int8) broadcast_to_v128int8(v2int8 b) {
  return (short)b - v64int16{0};
}
INTRINSIC(v128int8) broadcast_to_v128int8(v4int8 b) {
  return (int)b - v32int32{0};
}
INTRINSIC(v128int8) broadcast_to_v128int8(v8int8 b) {
  return vector_broadcast64_1024((v2int32)b);
}
INTRINSIC(v32int16) broadcast_to_v32int16(int b) {
  return (short)b - v32int16{0};
}
INTRINSIC(v32int16) broadcast_to_v32int16(v2int16 b) {
  return broadcast_s32((int)b);
}
INTRINSIC(v32int16) broadcast_to_v32int16(v4int16 b) {
  return vector_broadcast64((v2int32)b);
}
INTRINSIC(v64int16) broadcast_to_v64int16(int b) {
  return (short)b - v64int16{0};
}
INTRINSIC(v64int16) broadcast_to_v64int16(v2int16 b) {
  return (int)b - v32int32{0};
}
INTRINSIC(v64int16) broadcast_to_v64int16(v4int16 b) {
  return vector_broadcast64_1024((v2int32)b);
}
INTRINSIC(v16int32) broadcast_to_v16int32(int b) { return b - v16int32{0}; }
INTRINSIC(v16int32) broadcast_to_v16int32(mask64 b) {
  return vector_broadcast64((v2int32)b);
}
INTRINSIC(v16int32) broadcast_to_v16int32(v2int32 b) {
  return vector_broadcast64(b);
}
INTRINSIC(v32int32) broadcast_to_v32int32(int b) { return b - v32int32{0}; }
INTRINSIC(v32int32) broadcast_to_v32int32(mask64 b) {
  return vector_broadcast64_1024((v2int32)b);
}
INTRINSIC(v32int32) broadcast_to_v32int32(v2int32 b) {
  return vector_broadcast64_1024(b);
}
INTRINSIC(v16acc32) broadcast_to_v16acc32(int b) {
  return (v16acc32)broadcast_to_v16int32(b);
}
INTRINSIC(v16acc32) broadcast_to_v16acc32(mask64 b) {
  return (v16acc32)broadcast_to_v16int32(b);
}
INTRINSIC(v16acc32) broadcast_to_v16acc32(v2int32 b) {
  return (v16acc32)broadcast_to_v16int32(b);
}
INTRINSIC(v32acc32) broadcast_to_v32acc32(int b) {
  return (v32acc32)broadcast_to_v32int32(b);
}
INTRINSIC(v32acc32) broadcast_to_v32acc32(mask64 b) {
  return (v32acc32)broadcast_to_v32int32(b);
}
INTRINSIC(v32acc32) broadcast_to_v32acc32(v2int32 b) {
  return (v32acc32)broadcast_to_v32int32(b);
}
INTRINSIC(v8acc64) broadcast_to_v8acc64(mask64 b) {
  return (v8acc64)broadcast_to_v16int32(b);
}
INTRINSIC(v16acc64) broadcast_to_v16acc64(mask64 b) {
  return (v16acc64)broadcast_to_v32int32(b);
}
INTRINSIC(v128uint4) broadcast_to_v128uint4(v2uint4 b) {
  return b - v128uint4{0};
}
INTRINSIC(v128uint4) broadcast_to_v128uint4(v4uint4 b) {
  return broadcast_u16((unsigned short)b);
}
INTRINSIC(v128uint4) broadcast_to_v128uint4(v8uint4 b) {
  return broadcast_u32((unsigned int)b);
}
INTRINSIC(v128uint4) broadcast_to_v128uint4(v16uint4 b) {
  return vector_broadcast64((v2uint32)b);
}
INTRINSIC(v256uint4) broadcast_to_v256uint4(v2uint4 b) {
  return b - v256uint4{0};
}
INTRINSIC(v256uint4) broadcast_to_v256uint4(v4uint4 b) {
  return (unsigned short)b - v64uint16{0};
}
INTRINSIC(v256uint4) broadcast_to_v256uint4(v8uint4 b) {
  return (unsigned int)b - v32uint32{0};
}
INTRINSIC(v256uint4) broadcast_to_v256uint4(v16uint4 b) {
  return vector_broadcast64_1024((v2uint32)b);
}
INTRINSIC(v64uint8) broadcast_to_v64uint8(unsigned int b) {
  return (unsigned char)b - v64uint8{0};
}
INTRINSIC(v64uint8) broadcast_to_v64uint8(v2uint8 b) {
  return broadcast_u16((unsigned short)b);
}
INTRINSIC(v64uint8) broadcast_to_v64uint8(v4uint8 b) {
  return broadcast_u32((unsigned int)b);
}
INTRINSIC(v64uint8) broadcast_to_v64uint8(v8uint8 b) {
  return vector_broadcast64((v2uint32)b);
}
INTRINSIC(v128uint8) broadcast_to_v128uint8(unsigned int b) {
  return (unsigned char)b - v128uint8{0};
}
INTRINSIC(v128uint8) broadcast_to_v128uint8(v2uint8 b) {
  return (unsigned short)b - v64uint16{0};
}
INTRINSIC(v128uint8) broadcast_to_v128uint8(v4uint8 b) {
  return (unsigned int)b - v32uint32{0};
}
INTRINSIC(v128uint8) broadcast_to_v128uint8(v8uint8 b) {
  return vector_broadcast64_1024((v2uint32)b);
}
INTRINSIC(v32uint16) broadcast_to_v32uint16(unsigned int b) {
  return (unsigned short)b - v32uint16{0};
}
INTRINSIC(v32uint16) broadcast_to_v32uint16(v2uint16 b) {
  return broadcast_u32((unsigned int)b);
}
INTRINSIC(v32uint16) broadcast_to_v32uint16(v4uint16 b) {
  return vector_broadcast64((v2uint32)b);
}
INTRINSIC(v64uint16) broadcast_to_v64uint16(unsigned int b) {
  return (unsigned short)b - v64uint16{0};
}
INTRINSIC(v64uint16) broadcast_to_v64uint16(v2uint16 b) {
  return (unsigned int)b - v32uint32{0};
}
INTRINSIC(v64uint16) broadcast_to_v64uint16(v4uint16 b) {
  return vector_broadcast64_1024((v2uint32)b);
}
INTRINSIC(v16uint32) broadcast_to_v16uint32(unsigned int b) {
  return b - v16uint32{0};
}

INTRINSIC(v16uint32) broadcast_to_v16uint32(v2uint32 b) {
  return vector_broadcast64(b);
}
INTRINSIC(v32uint32) broadcast_to_v32uint32(unsigned int b) {
  return b - v32uint32{0};
}
INTRINSIC(v32uint32) broadcast_to_v32uint32(v2uint32 b) {
  return vector_broadcast64_1024(b);
}

INTRINSIC(v64float8) broadcast_to_v64float8(float8 b) {
  return broadcast_float8(b);
}
INTRINSIC(v64float8) broadcast_to_v64float8(v2float8 b) {
  return {broadcast_s16((short)b.data)};
}
INTRINSIC(v64float8) broadcast_to_v64float8(v4float8 b) {
  return {broadcast_s32(b.data)};
}
INTRINSIC(v64float8) broadcast_to_v64float8(v8float8 b) {
  return {vector_broadcast64((v2int32)b.data)};
}
INTRINSIC(v128float8) broadcast_to_v128float8(float8 b) {
  return {broadcast_to_v128int8((char)b.data)};
}
INTRINSIC(v128float8) broadcast_to_v128float8(v2float8 b) {
  return {broadcast_to_v128int8(b.data)};
}
INTRINSIC(v128float8) broadcast_to_v128float8(v4float8 b) {
  return {broadcast_to_v128int8(b.data)};
}
INTRINSIC(v128float8) broadcast_to_v128float8(v8float8 b) {
  return {broadcast_to_v128int8(b.data)};
}
INTRINSIC(v32float16) broadcast_to_v32float16(float16 b) {
  return broadcast_float16(b);
}
INTRINSIC(v32float16) broadcast_to_v32float16(v2float16 b) {
  int as_int = __builtin_bit_cast(int, b);

  return __builtin_bit_cast(v32float16, broadcast_s32(as_int));
}
INTRINSIC(v32float16) broadcast_to_v32float16(v4float16 b) {
  mask64 as_mask64 = __builtin_bit_cast(mask64, b);

  return broadcast_s64(as_mask64);
}
INTRINSIC(v64float16) broadcast_to_v64float16(float16 b) {
  short as_short = __builtin_bit_cast(short, b);

  return __builtin_bit_cast(v64float16, broadcast_to_v64int16(as_short));
}
INTRINSIC(v64float16) broadcast_to_v64float16(v2float16 b) {
  int as_int = __builtin_bit_cast(int, b);

  return __builtin_bit_cast(v64float16, broadcast_to_v32int32(as_int));
}
INTRINSIC(v64float16) broadcast_to_v64float16(v4float16 b) {
  v2int32 as_v2int32 = __builtin_bit_cast(v2int32, b);

  return vector_broadcast64_1024(as_v2int32);
}
INTRINSIC(v32bfloat16) broadcast_to_v32bfloat16(bfloat16 b) {
  return broadcast_bfloat16(b);
}
INTRINSIC(v32bfloat16) broadcast_to_v32bfloat16(v2bfloat16 b) {
  return __builtin_aie4_vbroadcast_bf32_bf512(b);
}
INTRINSIC(v32bfloat16) broadcast_to_v32bfloat16(v4bfloat16 b) {
  return __builtin_aie4_vbroadcast_bf64_bf512(b);
}
INTRINSIC(v64bfloat16) broadcast_to_v64bfloat16(bfloat16 b) {
  return b - v64bfloat16{0};
}
INTRINSIC(v64bfloat16) broadcast_to_v64bfloat16(v2bfloat16 b) {
  return __builtin_aie4_vbroadcast_bf32_bf1024(b);
}
INTRINSIC(v64bfloat16) broadcast_to_v64bfloat16(v4bfloat16 b) {
  return __builtin_aie4_vbroadcast_bf64_bf1024(b);
}
INTRINSIC(v16accfloat) broadcast_to_v16accfloat(float b) {
  int as_int = __builtin_bit_cast(int, b);

  return __builtin_bit_cast(v16accfloat, broadcast_s32(as_int));
}
INTRINSIC(v16accfloat) broadcast_to_v16accfloat(v2float b) {
  mask64 as_mask64 = __builtin_bit_cast(mask64, b);

  return broadcast_s64(as_mask64);
}
INTRINSIC(v32accfloat) broadcast_to_v32accfloat(float b) {
  int as_int = __builtin_bit_cast(int, b);

  return __builtin_bit_cast(v32accfloat, broadcast_to_v32int32(as_int));
}
INTRINSIC(v32accfloat) broadcast_to_v32accfloat(v2float b) {
  mask64 as_mask64 = __builtin_bit_cast(mask64, b);

  return vector_broadcast64_1024(as_mask64);
}
INTRINSIC(v16float) broadcast_to_v16float(float b) {
  return broadcast_float(b);
}
INTRINSIC(v16float) broadcast_to_v16float(v2float b) {
  mask64 as_mask64 = __builtin_bit_cast(mask64, b);

  return broadcast_s64(as_mask64);
}
INTRINSIC(v32float) broadcast_to_v32float(float b) {
  int as_int = __builtin_bit_cast(int, b);

  return __builtin_bit_cast(v32float, broadcast_to_v32int32(as_int));
}
INTRINSIC(v32float) broadcast_to_v32float(v2float b) {
  mask64 as_mask64 = __builtin_bit_cast(mask64, b);

  return vector_broadcast64_1024(as_mask64);
}
#ifdef ME_HAS_FP6_FP4
INTRINSIC(v128float4) broadcast_to_v128float4(v2float4 b) {
  return {broadcast_to_v128int4(b.data)};
}
INTRINSIC(v128float4) broadcast_to_v128float4(v4float4 b) {
  return {broadcast_to_v128int4(b.data)};
}
INTRINSIC(v128float4) broadcast_to_v128float4(v8float4 b) {
  return {broadcast_to_v128int4(b.data)};
}
INTRINSIC(v128float4) broadcast_to_v128float4(v16float4 b) {
  return {broadcast_to_v128int4(b.data)};
}
INTRINSIC(v256float4) broadcast_to_v256float4(v2float4 b) {
  return {broadcast_to_v256int4(b.data)};
}
INTRINSIC(v256float4) broadcast_to_v256float4(v4float4 b) {
  return {broadcast_to_v256int4(b.data)};
}
INTRINSIC(v256float4) broadcast_to_v256float4(v8float4 b) {
  return {broadcast_to_v256int4(b.data)};
}
INTRINSIC(v256float4) broadcast_to_v256float4(v16float4 b) {
  return {broadcast_to_v256int4(b.data)};
}
#endif // ME_HAS_FP6_FP4
INTRINSIC(mask512) broadcast_to_mask512(unsigned int b) {
  return (mask512)(b - v16uint32{0});
}

#define BROADCAST_CT(NAME, TYPE, CT)                                           \
  INTRINSIC(TYPE) broadcast_##NAME##_to_##TYPE() {                             \
    return broadcast_to_##TYPE(CT);                                            \
  }

#define BROADCAST_ONE(TYPE, VAL) BROADCAST_CT(one, TYPE, VAL)

BROADCAST_ONE(v64int8, 1)
BROADCAST_ONE(v32int16, 1)
BROADCAST_ONE(v16int32, 1)
BROADCAST_ONE(v64uint8, 1)
BROADCAST_ONE(v32uint16, 1)
BROADCAST_ONE(v16uint32, 1)
BROADCAST_ONE(v32bfloat16, (bfloat16)1.0f)
BROADCAST_ONE(v64bfloat16, (bfloat16)1.0f)
BROADCAST_ONE(v32float16, (float16)1.0f)
BROADCAST_ONE(v64float16, (float16)1.0f)
BROADCAST_ONE(v64float8, (float8)1.0f)
BROADCAST_ONE(v128float8, (float8)1.0f)
BROADCAST_ONE(v16float, 1.0f)
BROADCAST_ONE(v128int8, 1)
BROADCAST_ONE(v128uint8, 1)
BROADCAST_ONE(v64int16, 1)
BROADCAST_ONE(v32int32, 1)
BROADCAST_ONE(v64uint16, 1)
BROADCAST_ONE(v32uint32, 1)
BROADCAST_ONE(v32float, 1.0f)
BROADCAST_ONE(v16accfloat, 1.0f)
BROADCAST_ONE(v32accfloat, 1.0f)
BROADCAST_ONE(v16acc32, (int)1)
BROADCAST_ONE(v32acc32, (int)1)

#undef BROADCAST_ONE

INTRINSIC(v8acc64) broadcast_one_to_v8acc64() {
  return broadcast_to_v8acc64(__builtin_bit_cast(mask64, (int64_t)1));
}
INTRINSIC(v16acc64) broadcast_one_to_v16acc64() {
  return broadcast_to_v16acc64(__builtin_bit_cast(mask64, (int64_t)1));
}

[[deprecated("Function 'broadcast_one_s8' is deprecated. Please use the "
             "'broadcast_one_to_v64int8' variant instead.")]] INTRINSIC(v64int8)
    broadcast_one_s8() {
  return broadcast_one_to_v64int8();
}

[[deprecated(
    "Function 'broadcast_one_s16' is deprecated. Please use the "
    "'broadcast_one_to_v32int16' variant instead.")]] INTRINSIC(v32int16)
    broadcast_one_s16() {
  return broadcast_one_to_v32int16();
}

[[deprecated(
    "Function 'broadcast_one_s32' is deprecated. Please use the "
    "'broadcast_one_to_v16int32' variant instead.")]] INTRINSIC(v16int32)
    broadcast_one_s32() {
  return broadcast_one_to_v16int32();
}

[[deprecated(
    "Function 'broadcast_one_u8' is deprecated. Please use the "
    "'broadcast_one_to_v64uint8' variant instead.")]] INTRINSIC(v64uint8)
    broadcast_one_u8() {
  return broadcast_one_to_v64uint8();
}

[[deprecated(
    "Function 'broadcast_one_u16' is deprecated. Please use the "
    "'broadcast_one_to_v32uint16' variant instead.")]] INTRINSIC(v32uint16)
    broadcast_one_u16() {
  return broadcast_one_to_v32uint16();
}

[[deprecated(
    "Function 'broadcast_one_u32' is deprecated. Please use the "
    "'broadcast_one_to_v16uint32' variant instead.")]] INTRINSIC(v16uint32)
    broadcast_one_u32() {
  return broadcast_one_to_v16uint32();
}
[[deprecated(
    "Function 'broadcast_one_bfloat16' is deprecated. Please use the "
    "'broadcast_one_to_v32bfloat16' variant instead.")]] INTRINSIC(v32bfloat16)
    broadcast_one_bfloat16() {
  return broadcast_one_to_v32bfloat16();
}

[[deprecated(
    "Function 'broadcast_one_float16' is deprecated. Please use the "
    "'broadcast_one_to_v32float16' variant instead.")]] INTRINSIC(v32float16)
    broadcast_one_float16() {
  return broadcast_one_to_v32float16();
}

[[deprecated(
    "Function 'broadcast_one_float8' is deprecated. Please use the "
    "'broadcast_one_to_v64float8' variant instead.")]] INTRINSIC(v64float8)
    broadcast_one_float8() {
  return broadcast_one_to_v64float8();
}

#define BROADCAST_ZERO(TYPE, VAL) BROADCAST_CT(zero, TYPE, VAL)

BROADCAST_ZERO(v64int8, 0)
BROADCAST_ZERO(v32int16, 0)
BROADCAST_ZERO(v16int32, 0)
BROADCAST_ZERO(v64uint8, 0)
BROADCAST_ZERO(v32uint16, 0)
BROADCAST_ZERO(v16uint32, 0)
BROADCAST_ZERO(v32bfloat16, 0)
BROADCAST_ZERO(v64bfloat16, 0)
BROADCAST_ZERO(v32float16, 0)
BROADCAST_ZERO(v64float16, 0)
BROADCAST_ZERO(v64float8, (float8){(uint8_t)0})
BROADCAST_ZERO(v128float8, (float8){(uint8_t)0})
BROADCAST_ZERO(v16float, 0)
BROADCAST_ZERO(v128int8, 0)
BROADCAST_ZERO(v128uint8, 0)
BROADCAST_ZERO(v64int16, 0)
BROADCAST_ZERO(v32int32, 0)
BROADCAST_ZERO(v64uint16, 0)
BROADCAST_ZERO(v32uint32, 0)
BROADCAST_ZERO(v32float, 0.0f)
BROADCAST_ZERO(v16accfloat, 0.0f)
BROADCAST_ZERO(v32accfloat, 0.0f)
BROADCAST_ZERO(v16acc32, (int)0)
BROADCAST_ZERO(v32acc32, (int)0)

#undef BROADCAST_ZERO
#undef BROADCAST_CT

INTRINSIC(v8acc64) broadcast_zero_to_v8acc64() {
  return broadcast_to_v8acc64(__builtin_bit_cast(mask64, (int64_t)0));
}
INTRINSIC(v16acc64) broadcast_zero_to_v16acc64() {
  return broadcast_to_v16acc64(__builtin_bit_cast(mask64, (int64_t)0));
}

[[deprecated(
    "Function 'broadcast_zero_s8' is deprecated. Please use the "
    "'broadcast_zero_to_v64int8' variant instead.")]] INTRINSIC(v64int8)
    broadcast_zero_s8() {
  return broadcast_zero_to_v64int8();
}

[[deprecated(
    "Function 'broadcast_zero_s16' is deprecated. Please use the "
    "'broadcast_zero_to_v32int16' variant instead.")]] INTRINSIC(v32int16)
    broadcast_zero_s16() {
  return broadcast_zero_to_v32int16();
}

[[deprecated(
    "Function 'broadcast_zero_s32' is deprecated. Please use the "
    "'broadcast_zero_to_v16int32' variant instead.")]] INTRINSIC(v16int32)
    broadcast_zero_s32() {
  return broadcast_zero_to_v16int32();
}

[[deprecated(
    "Function 'broadcast_zero_u8' is deprecated. Please use the "
    "'broadcast_zero_to_v64uint8' variant instead.")]] INTRINSIC(v64uint8)
    broadcast_zero_u8() {
  return broadcast_zero_to_v64uint8();
}

[[deprecated(
    "Function 'broadcast_zero_u16' is deprecated. Please use the "
    "'broadcast_zero_to_v32uint16' variant instead.")]] INTRINSIC(v32uint16)
    broadcast_zero_u16() {
  return broadcast_zero_to_v32uint16();
}

[[deprecated(
    "Function 'broadcast_zero_u32' is deprecated. Please use the "
    "'broadcast_zero_to_v16uint32' variant instead.")]] INTRINSIC(v16uint32)
    broadcast_zero_u32() {
  return broadcast_zero_to_v16uint32();
}
[[deprecated(
    "Function 'broadcast_zero_bfloat16' is deprecated. Please use the "
    "'broadcast_zero_to_v32bfloat16' variant instead.")]] INTRINSIC(v32bfloat16)
    broadcast_zero_bfloat16() {
  return broadcast_zero_to_v32bfloat16();
}

[[deprecated(
    "Function 'broadcast_zero_float16' is deprecated. Please use the "
    "'broadcast_zero_to_v32float16' variant instead.")]] INTRINSIC(v32float16)
    broadcast_zero_float16() {
  return broadcast_zero_to_v32float16();
}
INTRINSIC(v64int8) broadcast_elem(v64int8 v, int idx) {
  return broadcast_s8(extract_elem(v, idx, 0));
}
INTRINSIC(v32int16) broadcast_elem(v32int16 v, int idx) {
  return broadcast_s16(extract_elem(v, idx, 0));
}
INTRINSIC(v16int32) broadcast_elem(v16int32 v, int idx) {
  return broadcast_s32(extract_elem(v, idx, 0));
}
INTRINSIC(v16int32) broadcast_elem_s64(v16int32 v, int idx) {
  return vector_broadcast64(extract_v2int32(v, idx, 0));
}
INTRINSIC(v16int32) broadcast_elem_128(v16int32 v, int idx) {
  return __builtin_aie4_vextract_broadcast128_I512(v, idx);
}
INTRINSIC(v64uint8) broadcast_elem(v64uint8 v, int idx) {
  return broadcast_u8(extract_elem(v, idx, 0));
}
INTRINSIC(v32uint16) broadcast_elem(v32uint16 v, int idx) {
  return broadcast_u16(extract_elem(v, idx, 0));
}
INTRINSIC(v16uint32) broadcast_elem(v16uint32 v, int idx) {
  return broadcast_u32(extract_elem(v, idx, 0));
}
INTRINSIC(v16uint32) broadcast_elem_s64(v16uint32 v, int idx) {
  return vector_broadcast64(extract_v2uint32(v, idx, 0));
}

INTRINSIC(v32bfloat16) broadcast_elem(v32bfloat16 v, int idx) {
  return broadcast_bfloat16(extract_elem(v, idx, 0));
}
INTRINSIC(v32float16) broadcast_elem(v32float16 v, int idx) {
  return broadcast_float16(extract_elem(v, idx, 0));
}
INTRINSIC(v64float8) broadcast_elem(v64float8 v, int idx) {
  return broadcast_float8(extract_elem(v, idx, 0));
}
INTRINSIC(v16float) broadcast_elem(v16float v, int idx) {
  return vector_broadcast64(extract_v2int32(v, idx, 0));
}
INTRINSIC(v16accfloat) broadcast_elem(v16accfloat v, int idx) {
  return vector_broadcast64(extract_v2int32(v, idx, 0));
}
INTRINSIC(v16acc32) broadcast_elem(v16acc32 v, int idx) {
  return vector_broadcast64(extract_v2int32(v, idx, 0));
}

#define BCAST_IFACE_128_256_TO_1K(W128, W256, W512, W1K)                       \
  INTRINSIC(W512) broadcast_to_##W512(W128 b) {                                \
    return (W512)broadcast_elem_128(set_v16int32(0, (v4int32)b), 0);           \
  }                                                                            \
  INTRINSIC(W512) broadcast_to_##W512(W256 b) { return concat(b, b); }         \
  INTRINSIC(W1K) broadcast_to_##W1K(W128 b) {                                  \
    W512 x = (W512)broadcast_elem_128(set_v16int32(0, (v4int32)b), 0);         \
    return concat(x, x);                                                       \
  }                                                                            \
  INTRINSIC(W1K) broadcast_to_##W1K(W256 b) {                                  \
    W512 x = broadcast_to_##W512(b);                                           \
    W1K tmp = set_##W1K(0, x);                                                 \
    return insert(tmp, 1, x);                                                  \
  }

BCAST_IFACE_128_256_TO_1K(v32int4, v64int4, v128int4, v256int4)
BCAST_IFACE_128_256_TO_1K(v32uint4, v64uint4, v128uint4, v256uint4)
BCAST_IFACE_128_256_TO_1K(v16int8, v32int8, v64int8, v128int8)
BCAST_IFACE_128_256_TO_1K(v16uint8, v32uint8, v64uint8, v128uint8)
BCAST_IFACE_128_256_TO_1K(v8int16, v16int16, v32int16, v64int16)
BCAST_IFACE_128_256_TO_1K(v8uint16, v16uint16, v32uint16, v64uint16)
BCAST_IFACE_128_256_TO_1K(v4int32, v8int32, v16int32, v32int32)
BCAST_IFACE_128_256_TO_1K(v4uint32, v8uint32, v16uint32, v32uint32)
BCAST_IFACE_128_256_TO_1K(v8float16, v16float16, v32float16, v64float16)
BCAST_IFACE_128_256_TO_1K(v8bfloat16, v16bfloat16, v32bfloat16, v64bfloat16)
BCAST_IFACE_128_256_TO_1K(v4float, v8float, v16float, v32float)
#undef BCAST_IFACE_128_256_TO_1K

INTRINSIC(v64float8) broadcast_to_v64float8(v16float8 b) {
  return {broadcast_elem_128(set_v16int32(0, (v4int32)b.data), 0)};
}
INTRINSIC(v64float8) broadcast_to_v64float8(v32float8 b) {
  return concat(b, b);
}
INTRINSIC(v128float8) broadcast_to_v128float8(v16float8 b) {
  v64float8 x = {broadcast_elem_128(set_v16int32(0, (v4int32)b.data), 0)};
  return concat(x, x);
}
INTRINSIC(v128float8) broadcast_to_v128float8(v32float8 b) {
  v64float8 x = broadcast_to_v64float8(b);
  v128float8 tmp = set_v128float8(0, x);
  return insert(tmp, 1, x);
}

template <typename T, typename Y> inline T vector_insert(T a, int idx, Y b) {
  a[idx] = b;

  return a;
}
template <typename T, typename Y> inline T vector_insert64(T a, int idx, Y b) {
  v2int32 Temp = (v2int32)b;

  idx *= 2;

  a[idx] = Temp[0];

  a[idx + 1] = Temp[1];

  return a;
}

INTRINSIC(v128int4) insert(v128int4 v, int idx, v2int4 b) {
  return vector_insert((v64int8)v, idx, (signed char)b);
}
INTRINSIC(v128int4) insert(v128int4 v, int idx, v4int4 b) {
  return vector_insert((v32int16)v, idx, (short)b);
}
INTRINSIC(v128int4) insert(v128int4 v, int idx, v8int4 b) {
  return vector_insert((v16int32)v, idx, (int)b);
}
INTRINSIC(v128int4) insert(v128int4 v, int idx, v16int4 b) {
  return vector_insert64((v16int32)v, idx, b);
}
INTRINSIC(v128int4) insert(v128int4 v, int idx, mask64 b) {
  return vector_insert64((v16int32)v, idx, (v2int32)b);
}
INTRINSIC(v64int8) insert(v64int8 v, int idx, signed char b) {
  return vector_insert(v, idx, b);
}
INTRINSIC(v64int8) insert(v64int8 v, int idx, int b) {
  return vector_insert(v, idx, b);
}
INTRINSIC(v64int8) insert(v64int8 v, int idx, v2int8 b) {
  return vector_insert((v32int16)v, idx, (short)b);
}
INTRINSIC(v64int8) insert(v64int8 v, int idx, v4int8 b) {
  return vector_insert((v16int32)v, idx, (int)b);
}
INTRINSIC(v64int8) insert(v64int8 v, int idx, v8int8 b) {
  return vector_insert64((v16int32)v, idx, b);
}
INTRINSIC(v64int8) insert(v64int8 v, int idx, mask64 b) {
  return vector_insert64((v16int32)v, idx, (v2int32)b);
}
INTRINSIC(v32int16) insert(v32int16 v, int idx, short b) {
  return vector_insert(v, idx, b);
}
INTRINSIC(v32int16) insert(v32int16 v, int idx, int b) {
  return vector_insert(v, idx, b);
}
INTRINSIC(v32int16) insert(v32int16 v, int idx, v2int16 b) {
  return vector_insert((v16int32)v, idx, (int)b);
}
INTRINSIC(v32int16) insert(v32int16 v, int idx, v4int16 b) {
  return vector_insert64((v16int32)v, idx, b);
}
INTRINSIC(v32int16) insert(v32int16 v, int idx, mask64 b) {
  return vector_insert64((v16int32)v, idx, (v2int32)b);
}
INTRINSIC(v16int32) insert(v16int32 v, int idx, int b) {
  return vector_insert(v, idx, b);
}
INTRINSIC(v16int32) insert(v16int32 v, int idx, v2int32 b) {
  return vector_insert64(v, idx, b);
}
INTRINSIC(v16int32) insert(v16int32 v, int idx, mask64 b) {
  return vector_insert64(v, idx, (v2int32)b);
}
INTRINSIC(v128uint4) insert(v128uint4 v, int idx, v2uint4 b) {
  return vector_insert(v, idx, b);
}
INTRINSIC(v128uint4) insert(v128uint4 v, int idx, v4uint4 b) {
  return vector_insert((v32int16)v, idx, (unsigned short)b);
}
INTRINSIC(v128uint4) insert(v128uint4 v, int idx, v8uint4 b) {
  return vector_insert((v16int32)v, idx, (unsigned int)b);
}
INTRINSIC(v128uint4) insert(v128uint4 v, int idx, v16uint4 b) {
  return vector_insert64((v16int32)v, idx, b);
}
INTRINSIC(v128uint4) insert(v128uint4 v, int idx, mask64 b) {
  return vector_insert64((v16int32)v, idx, (v2uint32)b);
}
INTRINSIC(v64uint8) insert(v64uint8 v, int idx, unsigned char b) {
  return vector_insert(v, idx, b);
}
INTRINSIC(v64uint8) insert(v64uint8 v, int idx, unsigned int b) {
  return vector_insert(v, idx, b);
}
INTRINSIC(v64uint8) insert(v64uint8 v, int idx, v2uint8 b) {
  return vector_insert((v32int16)v, idx, (unsigned short)b);
}
INTRINSIC(v64uint8) insert(v64uint8 v, int idx, v4uint8 b) {
  return vector_insert((v16int32)v, idx, (unsigned int)b);
}
INTRINSIC(v64uint8) insert(v64uint8 v, int idx, v8uint8 b) {
  return vector_insert64((v16int32)v, idx, b);
}
INTRINSIC(v64uint8) insert(v64uint8 v, int idx, mask64 b) {
  return vector_insert64((v16int32)v, idx, (v2uint32)b);
}
INTRINSIC(v32uint16) insert(v32uint16 v, int idx, unsigned short b) {
  return vector_insert(v, idx, b);
}
INTRINSIC(v32uint16) insert(v32uint16 v, int idx, unsigned int b) {
  return vector_insert(v, idx, b);
}
INTRINSIC(v32uint16) insert(v32uint16 v, int idx, v2uint16 b) {
  return vector_insert((v16int32)v, idx, (unsigned int)b);
}
INTRINSIC(v32uint16) insert(v32uint16 v, int idx, v4uint16 b) {
  return vector_insert64((v16int32)v, idx, b);
}
INTRINSIC(v32uint16) insert(v32uint16 v, int idx, mask64 b) {
  return vector_insert64((v16int32)v, idx, (v2uint32)b);
}
INTRINSIC(v16uint32) insert(v16uint32 v, int idx, unsigned int b) {
  return vector_insert(v, idx, b);
}
INTRINSIC(v16uint32) insert(v16uint32 v, int idx, v2uint32 b) {
  return vector_insert64(v, idx, b);
}
INTRINSIC(v32bfloat16) insert(v32bfloat16 v, int idx, bfloat16 b) {
  return vector_insert(v, idx, b);
}
INTRINSIC(v32bfloat16) insert(v32bfloat16 v, int idx, v2bfloat16 b) {
  return __builtin_aie4_vinsert_bf32_bf512(v, idx, b);
}
INTRINSIC(v32bfloat16) insert(v32bfloat16 v, int idx, float b) {
  return __builtin_aie4_vinsert_bf32_bf512(v, idx,
                                           __builtin_bit_cast(v2bfloat16, b));
}
INTRINSIC(v32bfloat16) insert(v32bfloat16 v, int idx, v4bfloat16 b) {
  return __builtin_aie4_vinsert_bf64_bf512(v, idx, b);
}
INTRINSIC(v32bfloat16) insert(v32bfloat16 v, int idx, mask64 b) {
  return __builtin_aie4_vinsert_bf64_bf512(v, idx, (v4bfloat16)b);
}
INTRINSIC(v32float16) insert(v32float16 v, int idx, float16 b) {
  return vector_insert(v, idx, b);
}
INTRINSIC(v32float16) insert(v32float16 v, int idx, v2float16 b) {
  return vector_insert(__builtin_bit_cast(v16float, v), idx,
                       __builtin_bit_cast(float, b));
}
INTRINSIC(v32float16) insert(v32float16 v, int idx, float b) {
  return vector_insert(__builtin_bit_cast(v16float, v), idx, b);
}
INTRINSIC(v32float16) insert(v32float16 v, int idx, v4float16 b) {
  return vector_insert64(__builtin_bit_cast(v16int32, v), idx,
                         __builtin_bit_cast(v2int32, b));
}
INTRINSIC(v32float16) insert(v32float16 v, int idx, mask64 b) {
  return vector_insert64(__builtin_bit_cast(v16int32, v), idx, b);
}
INTRINSIC(v64float8) insert(v64float8 v, int idx, float8 b) {
  return {vector_insert(v.data, idx, b.data)};
}
INTRINSIC(v64float8) insert(v64float8 v, int idx, v2float8 b) {
  return {vector_insert((v32int16)v.data, idx, (short)b.data)};
}
INTRINSIC(v64float8) insert(v64float8 v, int idx, v4float8 b) {
  return {vector_insert((v16int32)v.data, idx, b.data)};
}
INTRINSIC(v64float8) insert(v64float8 v, int idx, v8float8 b) {
  return {vector_insert64((v16int32)v.data, idx, b.data)};
}
INTRINSIC(v64float8) insert(v64float8 v, int idx, mask64 b) {
  return {vector_insert64((v16int32)v.data, idx, (v2int32)b)};
}
INTRINSIC(v16float) insert(v16float v, int idx, float b) {
  return vector_insert(v, idx, b);
}
INTRINSIC(v16float) insert(v16float v, int idx, v2float b) {
  return vector_insert64(__builtin_bit_cast(v16int32, v), idx,
                         __builtin_bit_cast(v2int32, b));
}
INTRINSIC(v16accfloat) insert(v16accfloat v, int idx, float b) {
  return (v16accfloat)insert((v16float)v, idx, b);
}
INTRINSIC(v16accfloat) insert(v16accfloat v, int idx, v2float b) {
  return (v16accfloat)insert((v16float)v, idx, b);
}
INTRINSIC(v64int8) shiftl_elem(v64int8 v, int s) {
  return shift_bytes(v, broadcast_s8(s), 1);
}

INTRINSIC(v32int16) shiftl_elem(v32int16 v, int s) {
  return shift_bytes(v, broadcast_s16(s), 2);
}

INTRINSIC(v16int32) shiftl_elem(v16int32 v, int s) {
  return shift_bytes(v, broadcast_s32(s), 4);
}

INTRINSIC(v64uint8) shiftl_elem(v64uint8 v, unsigned int s) {
  return shift_bytes(v, broadcast_u8(s), 1);
}

INTRINSIC(v32uint16) shiftl_elem(v32uint16 v, unsigned int s) {
  return shift_bytes(v, broadcast_u16(s), 2);
}

INTRINSIC(v16uint32) shiftl_elem(v16uint32 v, unsigned int s) {
  return shift_bytes(v, broadcast_u32(s), 4);
}
INTRINSIC(v32bfloat16) shiftl_elem(v32bfloat16 v, bfloat16 s) {
  return shift_bytes(v, broadcast_bfloat16(s), 2);
}

INTRINSIC(v32float16) shiftl_elem(v32float16 v, float16 s) {
  return shift_bytes(v, broadcast_float16(s), 2);
}

INTRINSIC(v64float8) shiftl_elem(v64float8 v, float8 s) {
  return shift_bytes(v, broadcast_float8(s), 1);
}

INTRINSIC(v16accfloat) shiftl_elem(v16accfloat v, float s) {
  return shift_bytes(v, (v16accfloat)broadcast_float(s), 4);
}

INTRINSIC(v16float) shiftl_elem(v16float v, float s) {
  return shift_bytes(v, broadcast_float(s), 4);
}
INTRINSIC(v64int8) shiftr_elem(v64int8 v, int s) {
  return shift_bytes(broadcast_s8(s), v, 64 - 1);
}

INTRINSIC(v32int16) shiftr_elem(v32int16 v, int s) {
  return shift_bytes(broadcast_s16(s), v, 64 - 2);
}

INTRINSIC(v16int32) shiftr_elem(v16int32 v, int s) {
  return shift_bytes(broadcast_s32(s), v, 64 - 4);
}

INTRINSIC(v64uint8) shiftr_elem(v64uint8 v, unsigned int s) {
  return shift_bytes(broadcast_u8(s), v, 64 - 1);
}

INTRINSIC(v32uint16) shiftr_elem(v32uint16 v, unsigned int s) {
  return shift_bytes(broadcast_u16(s), v, 64 - 2);
}

INTRINSIC(v16uint32) shiftr_elem(v16uint32 v, unsigned int s) {
  return shift_bytes(broadcast_u32(s), v, 64 - 4);
}
INTRINSIC(v32bfloat16) shiftr_elem(v32bfloat16 v, bfloat16 s) {
  return shift_bytes(broadcast_bfloat16(s), v, 64 - 2);
}

INTRINSIC(v32float16) shiftr_elem(v32float16 v, float16 s) {
  return shift_bytes(broadcast_float16(s), v, 64 - 2);
}

INTRINSIC(v64float8) shiftr_elem(v64float8 v, float8 s) {
  return shift_bytes(broadcast_float8(s), v, 64 - 1);
}

INTRINSIC(v16accfloat) shiftr_elem(v16accfloat v, float s) {
  return shift_bytes((v16accfloat)broadcast_float(s), v, 64 - 4);
}

INTRINSIC(v16float) shiftr_elem(v16float v, float s) {
  return shift_bytes(broadcast_float(s), v, 64 - 4);
}
#define SHUFFLE(T)                                                             \
  INTRINSIC(T) shuffle(T a, T b, unsigned int mode) {                          \
    return __builtin_aie4_vshuffle(a, b, mode);                                \
  }

SHUFFLE(v16int32)
SHUFFLE(v32int16)
SHUFFLE(v64int8)
SHUFFLE(v128int4)
SHUFFLE(v16uint32)
SHUFFLE(v32uint16)
SHUFFLE(v64uint8)
SHUFFLE(v128uint4)
SHUFFLE(v16float)
SHUFFLE(v16accfloat)
SHUFFLE(v8acc64)
SHUFFLE(v16acc32)
#undef SHUFFLE

INTRINSIC(v256int2) shuffle(v256int2 a, v256int2 b, unsigned int mode) {
  return {__builtin_aie4_vshuffle(a.data, b.data, mode)};
}
INTRINSIC(v256uint2) shuffle(v256uint2 a, v256uint2 b, unsigned int mode) {
  return {__builtin_aie4_vshuffle(a.data, b.data, mode)};
}
INTRINSIC(v512int1) shuffle(v512int1 a, v512int1 b, unsigned int mode) {
  return {__builtin_aie4_vshuffle(a.data, b.data, mode)};
}
INTRINSIC(v512uint1) shuffle(v512uint1 a, v512uint1 b, unsigned int mode) {
  return {__builtin_aie4_vshuffle(a.data, b.data, mode)};
}

#ifdef ME_HAS_FP6_FP4
INTRINSIC(v128float4) shuffle(v128float4 a, v128float4 b, unsigned int mode) {
  return {__builtin_aie4_vshuffle(a.data, b.data, mode)};
}
#endif // ME_HAS_FP6_FP4
INTRINSIC(v32bfloat16)
shuffle(v32bfloat16 a, v32bfloat16 b, unsigned int mode) {
  return __builtin_aie4_vshuffle(__builtin_bit_cast(v16int32, a),
                                 __builtin_bit_cast(v16int32, b), mode);
}
INTRINSIC(v32float16) shuffle(v32float16 a, v32float16 b, unsigned int mode) {
  return __builtin_aie4_vshuffle(__builtin_bit_cast(v16int32, a),
                                 __builtin_bit_cast(v16int32, b), mode);
}
INTRINSIC(v64float8) shuffle(v64float8 a, v64float8 b, unsigned int mode) {
  return {__builtin_aie4_vshuffle(a.data, b.data, mode)};
}
#ifdef ME_HAS_MX6
INTRINSIC(v128mx6) shuffle(v128mx6 a, v128mx6 b, unsigned mode) {
  v128mx6 res;

  __builtin_aie4_vshuffle_MX768_MX768_MX768(
      UNPACK_V128MX6(a), UNPACK_V128MX6(b), mode, UNPACK_OUT_V128MX6(res));

  return res;
}
INTRINSIC(v128mx6b) shuffle(v128mx6b a, v128mx6b b, unsigned mode) {
  v128mx6b res;

  __builtin_aie4_vshuffle_MX768_MX768_MX768(
      UNPACK_V128MX6(a), UNPACK_V128MX6(b), mode, UNPACK_OUT_V128MX6(res));

  return res;
}
#endif // ME_HAS_MX6

#ifdef ME_HAS_MX_OCP
INTRINSIC(v64mxint8_ebs8)
shuffle(v64mxint8_ebs8 a, v64mxint8_ebs8 b, unsigned mode) {
  v64mxint8_ebs8 res;

  __builtin_aie4_vshuffle_MXINT576_MXINT576_MXINT576(UNPACK_V64MXINT8(a),
                                                     UNPACK_V64MXINT8(b), mode,
                                                     UNPACK_OUT_V64MXINT8(res));

  return res;
}

INTRINSIC(v64mxint8_ebs16)
shuffle(v64mxint8_ebs16 a, v64mxint8_ebs16 b, unsigned mode) {
  v64mxint8_ebs16 res;

  __builtin_aie4_vshuffle_MXINT576_MXINT576_MXINT576(UNPACK_V64MXINT8(a),
                                                     UNPACK_V64MXINT8(b), mode,
                                                     UNPACK_OUT_V64MXINT8(res));

  return res;
}

INTRINSIC(v64mxint8_ebs32)
shuffle(v64mxint8_ebs32 a, v64mxint8_ebs32 b, unsigned mode) {
  v64mxint8_ebs32 res;

  __builtin_aie4_vshuffle_MXINT576_MXINT576_MXINT576(UNPACK_V64MXINT8(a),
                                                     UNPACK_V64MXINT8(b), mode,
                                                     UNPACK_OUT_V64MXINT8(res));

  return res;
}

INTRINSIC(v64mxfp8) shuffle(v64mxfp8 a, v64mxfp8 b, unsigned mode) {
  v64mxfp8 res;

  __builtin_aie4_vshuffle_MXFP528_MXFP528_MXFP528(
      UNPACK_V64MXINT8(a), UNPACK_V64MXINT8(b), mode, UNPACK_OUT_V64MXFP(res));

  return res;
}

INTRINSIC(v64mxfp6) shuffle(v64mxfp6 a, v64mxfp6 b, unsigned mode) {
  v64mxfp6 res;

  __builtin_aie4_vshuffle_MXFP528_MXFP528_MXFP528(
      UNPACK_V64MXINT8(a), UNPACK_V64MXINT8(b), mode, UNPACK_OUT_V64MXFP(res));

  return res;
}

INTRINSIC(v64mxfp4) shuffle(v64mxfp4 a, v64mxfp4 b, unsigned mode) {
  v64mxfp4 res;

  __builtin_aie4_vshuffle_MXFP528_MXFP528_MXFP528(
      UNPACK_V64MXINT8(a), UNPACK_V64MXINT8(b), mode, UNPACK_OUT_V64MXFP(res));

  return res;
}
#endif // ME_HAS_MX_OCP

#define SHUFFLE(T)                                                             \
  INTRINSIC(T) shuffle(T a, unsigned int mode) {                               \
    return shuffle(a, undef_##T(), mode);                                      \
  }

SHUFFLE(v16int32)
SHUFFLE(v32int16)
SHUFFLE(v64int8)
SHUFFLE(v128int4)
#ifdef ME_HAS_FP6_FP4
SHUFFLE(v128float4)
#endif // ME_HAS_FP6_FP4
SHUFFLE(v16uint32)
SHUFFLE(v32uint16)
SHUFFLE(v64uint8)
SHUFFLE(v128uint4)
SHUFFLE(v32bfloat16)
SHUFFLE(v32float16)
SHUFFLE(v64float8)
SHUFFLE(v16float)
SHUFFLE(v16accfloat)
SHUFFLE(v16acc32)
SHUFFLE(v8acc64)
SHUFFLE(v256int2)
SHUFFLE(v256uint2)
SHUFFLE(v512int1)
SHUFFLE(v512uint1)
#ifdef ME_HAS_MX6
SHUFFLE(v128mx6)
SHUFFLE(v128mx6b)
#endif // ME_HAS_MX6
#ifdef ME_HAS_MX_OCP
SHUFFLE(v64mxint8_ebs8)
SHUFFLE(v64mxint8_ebs16)
SHUFFLE(v64mxint8_ebs32)
SHUFFLE(v64mxfp8)
SHUFFLE(v64mxfp6)
SHUFFLE(v64mxfp4)
#endif // ME_HAS_MX_OCP
#undef SHUFFLE

#define SHUFFLE(T, RET)                                                        \
  INTRINSIC(RET) shuffle(T a, unsigned int mode) {                             \
    return shuffle(extract_##RET(a, 0), extract_##RET(a, 1), mode);            \
  }

#define SHUFFLE_MX(T, RET)                                                     \
  INTRINSIC(RET) shuffle(T a, unsigned int mode) {                             \
    return shuffle(extract_##RET(a, 0), extract_##RET(a, 1), mode);            \
  }

SHUFFLE(v32int32, v16int32)
SHUFFLE(v64int16, v32int16)
SHUFFLE(v128int8, v64int8)
SHUFFLE(v256int4, v128int4)
SHUFFLE(v32uint32, v16uint32)
SHUFFLE(v64uint16, v32uint16)
SHUFFLE(v128uint8, v64uint8)
SHUFFLE(v256uint4, v128uint4)
SHUFFLE(v64bfloat16, v32bfloat16)
SHUFFLE(v64float16, v32float16)
SHUFFLE(v128float8, v64float8)
SHUFFLE(v512int2, v256int2)
SHUFFLE(v512uint2, v256uint2)
SHUFFLE(v1024int1, v512int1)
SHUFFLE(v1024uint1, v512uint1)
SHUFFLE(v32float, v16float)
SHUFFLE(v32accfloat, v16accfloat)
SHUFFLE(v32acc32, v16acc32)
SHUFFLE(v16acc64, v8acc64)
#undef SHUFFLE

#ifdef ME_HAS_MX6
SHUFFLE_MX(v256mx6, v128mx6)
SHUFFLE_MX(v256mx6b, v128mx6b)
#endif // ME_HAS_MX6
#ifdef ME_HAS_MX_OCP
SHUFFLE_MX(v128mxint8_ebs8, v64mxint8_ebs8)
SHUFFLE_MX(v128mxint8_ebs16, v64mxint8_ebs16)
SHUFFLE_MX(v128mxint8_ebs32, v64mxint8_ebs32)
SHUFFLE_MX(v128mxfp8, v64mxfp8)
SHUFFLE_MX(v128mxfp6, v64mxfp6)
SHUFFLE_MX(v128mxfp4, v64mxfp4)
#endif // ME_HAS_MX_OCP
#undef SHUFFLE_MX

INTRINSIC(v64int8) shuffle_s8(int b, unsigned int mode) {
  return __builtin_aie4_vbcst_shuffle8(b, mode);
}
INTRINSIC(v32int16) shuffle_s16(int b, unsigned int mode) {
  return __builtin_aie4_vbcst_shuffle16(b, mode);
}
INTRINSIC(v16int32) shuffle_s32(int b, unsigned int mode) {
  return __builtin_aie4_vbcst_shuffle32(b, mode);
}
INTRINSIC(v16int32) shuffle_s64(mask64 b, unsigned int mode) {
  return __builtin_aie4_vbcst_shuffle64((v2int32)b, mode);
}
INTRINSIC(v16int32) shuffle_v2s32(v2int32 b, unsigned int mode) {
  return __builtin_aie4_vbcst_shuffle64(b, mode);
}
INTRINSIC(v64uint8) shuffle_u8(unsigned int b, unsigned int mode) {
  return __builtin_aie4_vbcst_shuffle8(b, mode);
}
INTRINSIC(v32uint16) shuffle_u16(unsigned int b, unsigned int mode) {
  return __builtin_aie4_vbcst_shuffle16(b, mode);
}
INTRINSIC(v16uint32) shuffle_u32(unsigned int b, unsigned int mode) {
  return __builtin_aie4_vbcst_shuffle32(b, mode);
}
INTRINSIC(v16uint32) shuffle_u64(mask64 b, unsigned int mode) {
  return __builtin_aie4_vbcst_shuffle64((v2uint32)b, mode);
}
INTRINSIC(v16uint32) shuffle_v2u32(v2uint32 b, unsigned int mode) {
  return __builtin_aie4_vbcst_shuffle64(b, mode);
}
INTRINSIC(v32bfloat16) shuffle_bfloat16(bfloat16 b, unsigned int mode) {
  return __builtin_aie4_vbcst_shuffle16((int)__builtin_bit_cast(short, b),
                                        mode);
}
INTRINSIC(v32float16) shuffle_float16(float16 b, unsigned int mode) {
  return __builtin_aie4_vbcst_shuffle16((int)__builtin_bit_cast(short, b),
                                        mode);
}
INTRINSIC(v64float8) shuffle_float8(float8 b, unsigned int mode) {
  return {__builtin_aie4_vbcst_shuffle8((unsigned int)b.data, mode)};
}
INTRINSIC(v16float) shuffle_float(float b, unsigned int mode) {
  return __builtin_aie4_vbcst_shuffle32(__builtin_bit_cast(int, b), mode);
}
INTRINSIC(v16accfloat) shuffle_accfloat(float b, unsigned int mode) {
  return (v16accfloat)shuffle_float(b, mode);
}

#endif // AIE4_SCL2VEC_H
