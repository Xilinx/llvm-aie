//===- aie4_templates.h -----------------------------------------*- C++ -*-===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//

#ifndef __AIE4_TEMPLATES_H__
#define __AIE4_TEMPLATES_H__

#ifdef __cplusplus

#define BROADCAST_TO(RET, ARG)                                                 \
  template <> inline RET broadcast_to(ARG v) { return broadcast_to_##RET(v); }

template <class T1, class T2> inline T1 broadcast_to(T2 v);

BROADCAST_TO(v128int4, v2int4)
BROADCAST_TO(v128int4, v4int4)
BROADCAST_TO(v128int4, v8int4)
BROADCAST_TO(v128int4, v16int4)

BROADCAST_TO(v64int8, char)
BROADCAST_TO(v64int8, v2int8)
BROADCAST_TO(v64int8, v4int8)
BROADCAST_TO(v64int8, v8int8)

BROADCAST_TO(v32int16, short)
BROADCAST_TO(v32int16, v2int16)
BROADCAST_TO(v32int16, v4int16)

BROADCAST_TO(v16int32, int)
BROADCAST_TO(v16int32, v2int32)

BROADCAST_TO(v128uint4, v2uint4)
BROADCAST_TO(v128uint4, v4uint4)
BROADCAST_TO(v128uint4, v8uint4)
BROADCAST_TO(v128uint4, v16uint4)

BROADCAST_TO(v64uint8, unsigned char)
BROADCAST_TO(v64uint8, v2uint8)
BROADCAST_TO(v64uint8, v4uint8)
BROADCAST_TO(v64uint8, v8uint8)

BROADCAST_TO(v32uint16, unsigned short)
BROADCAST_TO(v32uint16, v2uint16)
BROADCAST_TO(v32uint16, v4uint16)

BROADCAST_TO(v16uint32, unsigned int)
BROADCAST_TO(v16uint32, v2uint32)

BROADCAST_TO(v32bfloat16, bfloat16)
BROADCAST_TO(v32bfloat16, v2bfloat16)
BROADCAST_TO(v32bfloat16, v4bfloat16)

BROADCAST_TO(v16float, float)

#undef BROADCAST_TO

#define BROADCAST_ONE_TO(RET)                                                  \
  template <> inline RET broadcast_one_to() { return broadcast_one_to_##RET(); }

template <class T> inline T broadcast_one_to();

BROADCAST_ONE_TO(v64int8)
BROADCAST_ONE_TO(v32int16)
BROADCAST_ONE_TO(v16int32)
BROADCAST_ONE_TO(v64uint8)
BROADCAST_ONE_TO(v32uint16)
BROADCAST_ONE_TO(v16uint32)
BROADCAST_ONE_TO(v32bfloat16)

#undef BROADCAST_ONE_TO

#define BROADCAST_ZERO_TO(RET)                                                 \
  template <> inline RET broadcast_zero_to() {                                 \
    return broadcast_zero_to_##RET();                                          \
  }

template <class T> inline T broadcast_zero_to();

BROADCAST_ZERO_TO(v64int8)
BROADCAST_ZERO_TO(v32int16)
BROADCAST_ZERO_TO(v16int32)
BROADCAST_ZERO_TO(v64uint8)
BROADCAST_ZERO_TO(v32uint16)
BROADCAST_ZERO_TO(v16uint32)
BROADCAST_ZERO_TO(v32bfloat16)
BROADCAST_ZERO_TO(v32float16)

#undef BROADCAST_ZERO_TO

template <> inline v64float8 broadcast_zero_to() {
  return __builtin_bit_cast(v64float8, broadcast_zero_to_v64int8());
}

#define EXTRACT3_SUB(RET, ARG)                                                 \
  template <> inline RET extract(ARG v, int idx, int sign) {                   \
    return extract_##RET(v, idx, sign);                                        \
  }
#define EXTRACT3_ELEM(RET, ARG)                                                \
  template <> inline RET extract(ARG v, int idx, int sign) {                   \
    return extract_elem(v, idx, sign);                                         \
  }

template <class T1, class T2> inline T1 extract(T2 v, int idx, int sign);

EXTRACT3_SUB(v2int4, v128int4)
EXTRACT3_SUB(v4int4, v128int4)
EXTRACT3_SUB(v8int4, v128int4)
EXTRACT3_SUB(v16int4, v128int4)

EXTRACT3_ELEM(char, v64int8)
EXTRACT3_SUB(v2int8, v64int8)
EXTRACT3_SUB(v4int8, v64int8)
EXTRACT3_SUB(v8int8, v64int8)

EXTRACT3_ELEM(short, v32int16)
EXTRACT3_SUB(v2int16, v32int16)
EXTRACT3_SUB(v4int16, v32int16)

EXTRACT3_ELEM(int, v16int32)
EXTRACT3_SUB(v2int32, v16int32)

EXTRACT3_SUB(v2uint4, v128uint4)
EXTRACT3_SUB(v4uint4, v128uint4)
EXTRACT3_SUB(v8uint4, v128uint4)
EXTRACT3_SUB(v16uint4, v128uint4)

EXTRACT3_ELEM(unsigned char, v64uint8)
EXTRACT3_SUB(v2uint8, v64uint8)
EXTRACT3_SUB(v4uint8, v64uint8)
EXTRACT3_SUB(v8uint8, v64uint8)

EXTRACT3_ELEM(unsigned short, v32uint16)
EXTRACT3_SUB(v2uint16, v32uint16)
EXTRACT3_SUB(v4uint16, v32uint16)

EXTRACT3_ELEM(unsigned int, v16uint32)
EXTRACT3_SUB(v2uint32, v16uint32)

EXTRACT3_ELEM(bfloat16, v32bfloat16)
EXTRACT3_SUB(v2bfloat16, v32bfloat16)
EXTRACT3_SUB(v4bfloat16, v32bfloat16)

#undef EXTRACT3_SUB
#undef EXTRACT3_ELEM

#define EXTRACT2_SUB(RET, ARG, SIGN)                                           \
  template <> inline RET extract(ARG v, int idx) {                             \
    return extract_##RET(v, idx, SIGN);                                        \
  }
#define EXTRACT2_ELEM(RET, ARG, SIGN)                                          \
  template <> inline RET extract(ARG v, int idx) {                             \
    return extract_elem(v, idx, SIGN);                                         \
  }

template <class T1, class T2> inline T1 extract(T2 v, int idx);

EXTRACT2_SUB(v2int4, v128int4, __SIGN_SIGNED)
EXTRACT2_SUB(v4int4, v128int4, __SIGN_SIGNED)
EXTRACT2_SUB(v8int4, v128int4, __SIGN_SIGNED)
EXTRACT2_SUB(v16int4, v128int4, __SIGN_SIGNED)

EXTRACT2_ELEM(char, v64int8, __SIGN_SIGNED)
EXTRACT2_SUB(v2int8, v64int8, __SIGN_SIGNED)
EXTRACT2_SUB(v4int8, v64int8, __SIGN_SIGNED)
EXTRACT2_SUB(v8int8, v64int8, __SIGN_SIGNED)

EXTRACT2_ELEM(short, v32int16, __SIGN_SIGNED)
EXTRACT2_SUB(v2int16, v32int16, __SIGN_SIGNED)
EXTRACT2_SUB(v4int16, v32int16, __SIGN_SIGNED)

EXTRACT2_ELEM(int, v16int32, __SIGN_SIGNED)
EXTRACT2_SUB(v2int32, v16int32, __SIGN_SIGNED)

EXTRACT2_SUB(v2uint4, v128uint4, __SIGN_UNSIGNED)
EXTRACT2_SUB(v4uint4, v128uint4, __SIGN_UNSIGNED)
EXTRACT2_SUB(v8uint4, v128uint4, __SIGN_UNSIGNED)
EXTRACT2_SUB(v16uint4, v128uint4, __SIGN_UNSIGNED)

EXTRACT2_ELEM(unsigned char, v64uint8, __SIGN_UNSIGNED)
EXTRACT2_SUB(v2uint8, v64uint8, __SIGN_UNSIGNED)
EXTRACT2_SUB(v4uint8, v64uint8, __SIGN_UNSIGNED)
EXTRACT2_SUB(v8uint8, v64uint8, __SIGN_UNSIGNED)

EXTRACT2_ELEM(unsigned short, v32uint16, __SIGN_UNSIGNED)
EXTRACT2_SUB(v2uint16, v32uint16, __SIGN_UNSIGNED)
EXTRACT2_SUB(v4uint16, v32uint16, __SIGN_UNSIGNED)

EXTRACT2_ELEM(unsigned int, v16uint32, __SIGN_UNSIGNED)
EXTRACT2_SUB(v2uint32, v16uint32, __SIGN_UNSIGNED)

EXTRACT2_ELEM(bfloat16, v32bfloat16, __SIGN_SIGNED)
EXTRACT2_SUB(v2bfloat16, v32bfloat16, __SIGN_SIGNED)
EXTRACT2_SUB(v4bfloat16, v32bfloat16, __SIGN_SIGNED)

#undef EXTRACT2_SUB
#undef EXTRACT2_ELEM

template <> inline void *extract(v64int8 v, int idx) {
  return extract_address(v, idx);
}
template <> inline void *extract(v32int16 v, int idx) {
  return extract_address(v, idx);
}
template <> inline void *extract(v16int32 v, int idx) {
  return extract_address(v, idx);
}

template <> inline v16acc32 extract(v32acc32 v, int idx) {
  return extract_v16acc32(v, idx);
}
template <> inline v16acc32 extract(v64acc32 v, int idx) {
  return extract_v16acc32(v, idx);
}
template <> inline v32acc32 extract(v32acc32 v, int idx) { return v; }
template <> inline v32acc32 extract(v64acc32 v, int idx) {
  return extract_v32acc32(v, idx);
}
template <> inline int extract(v16acc32 v, int idx) {
  return extract_elem((v16int32)v, idx, __SIGN_SIGNED);
}
template <> inline int extract(v32acc32 v, int idx) {
  return extract_elem((v16int32)extract_v16acc32(v, idx / 16), idx & 15,
                      __SIGN_SIGNED);
}
template <> inline int extract(v64acc32 v, int idx) {
  return extract_elem((v16int32)extract_v16acc32(v, idx / 16), idx & 15,
                      __SIGN_SIGNED);
}

template <> inline v16accfloat extract(v32accfloat v, int idx) {
  return extract_v16accfloat(v, idx);
}
template <> inline v16accfloat extract(v64accfloat v, int idx) {
  return extract_v16accfloat(v, idx);
}
template <> inline v32accfloat extract(v64accfloat v, int idx) {
  return extract_v32accfloat(v, idx);
}
template <> inline float extract(v32accfloat v, int idx) {
  return extract_elem((v16float)extract_v16accfloat(v, idx / 16), idx & 15,
                      __SIGN_SIGNED);
}
template <> inline float extract(v64accfloat v, int idx) {
  return extract_elem((v16float)extract_v16accfloat(v, idx / 16), idx & 15,
                      __SIGN_SIGNED);
}

#define SHUFFLE(RET, ARG, FN)                                                  \
  template <> inline RET shuffle(ARG b, unsigned int m) { return FN(b, m); }

template <class T1, class T2> inline T1 shuffle(T2 v, unsigned int m);

SHUFFLE(v64int8, int, shuffle_s8)
SHUFFLE(v32int16, int, shuffle_s16)
SHUFFLE(v16int32, int, shuffle_s32)
SHUFFLE(v16int32, v2int32, shuffle_v2s32)
SHUFFLE(v64uint8, unsigned int, shuffle_u8)
SHUFFLE(v32uint16, unsigned int, shuffle_u16)
SHUFFLE(v16uint32, unsigned int, shuffle_u32)
SHUFFLE(v16uint32, v2uint32, shuffle_v2u32)
SHUFFLE(v32bfloat16, bfloat16, shuffle_bfloat16)
SHUFFLE(v16float, float, shuffle_float)

#undef SHUFFLE

#endif // __cplusplus

#endif // __AIE4_TEMPLATES_H__
