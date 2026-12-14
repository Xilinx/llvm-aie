//===-------------------- AIEngine AIE4 intrinsics --------------------------===
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2025-2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//

#ifndef AIE4_LDST_H
#define AIE4_LDST_H

#define PACK(T, RET, SIZE, IN_LINE, OUT_LINE, SIGN)                            \
  INTRINSIC(RET) pack(T v, int sign) {                                         \
    return __builtin_aie4_pack_I##SIZE##_I##OUT_LINE##_I##IN_LINE(v, sign);    \
  }                                                                            \
  INTRINSIC(RET) pack_conf(T v, int sign, crsat_t sat) {                       \
    crsat_t prev_sat = get_sat();                                              \
    set_satmode(sat);                                                          \
    RET val = pack(v, sign);                                                   \
    set_satmode(prev_sat);                                                     \
    return val;                                                                \
  }                                                                            \
  INTRINSIC(RET) pack(T v) { return pack(v, SIGN); }                           \
  INTRINSIC(RET) pack_conf(T v, crsat_t sat) { return pack_conf(v, SIGN, sat); }

PACK(v32int16, v32int8, 512, 16, 8, __SIGN_SIGNED)
PACK(v32uint16, v32uint8, 512, 16, 8, __SIGN_UNSIGNED)
PACK(v64int8, v64int4, 512, 8, 4, __SIGN_SIGNED)
PACK(v64uint8, v64uint4, 512, 8, 4, __SIGN_UNSIGNED)
PACK(v64int16, v64int8, 1024, 16, 8, __SIGN_SIGNED)
PACK(v64uint16, v64uint8, 1024, 16, 8, __SIGN_UNSIGNED)
PACK(v128int8, v128int4, 1024, 8, 4, __SIGN_SIGNED)
PACK(v128uint8, v128uint4, 1024, 8, 4, __SIGN_UNSIGNED)
#undef PACK

#define UNPACK(T, RET, SIZE, IN_LINE, OUT_LINE, SIGN)                          \
  INTRINSIC(RET) to_##RET(T v, uint1_t sign) {                                 \
    return __builtin_aie4_unpack_I##SIZE##_I##OUT_LINE##_I##IN_LINE(v, sign);  \
  }                                                                            \
  INTRINSIC(RET) to_##RET(T v) { return to_##RET(v, SIGN); }

UNPACK(v32int8, v32int16, 512, 8, 16, __SIGN_SIGNED)
UNPACK(v32uint8, v32uint16, 512, 8, 16, __SIGN_UNSIGNED)
UNPACK(v64int4, v64int8, 512, 4, 8, __SIGN_SIGNED)
UNPACK(v64uint4, v64uint8, 512, 4, 8, __SIGN_UNSIGNED)
INTRINSIC(v128int4) to_v128int4(v128int2 v, uint1_t sign) {
  return __builtin_aie4_unpack_I512_I4_I2(v.data, sign);
}
INTRINSIC(v128int4) to_v128int4(v128int2 v) {
  return to_v128int4(v, __SIGN_SIGNED);
}
INTRINSIC(v128uint4) to_v128uint4(v128uint2 v, uint1_t sign) {
  return __builtin_aie4_unpack_I512_I4_I2(v.data, sign);
}
INTRINSIC(v128uint4) to_v128uint4(v128uint2 v) {
  return to_v128uint4(v, __SIGN_UNSIGNED);
}
UNPACK(v64int8, v64int16, 1024, 8, 16, __SIGN_SIGNED)
UNPACK(v64uint8, v64uint16, 1024, 8, 16, __SIGN_UNSIGNED)
UNPACK(v128int4, v128int8, 1024, 4, 8, __SIGN_SIGNED)
UNPACK(v128uint4, v128uint8, 1024, 4, 8, __SIGN_UNSIGNED)
INTRINSIC(v256int4) to_v256int4(v256int2 v, uint1_t sign) {
  return __builtin_aie4_unpack_I1024_I4_I2(v.data, sign);
}
INTRINSIC(v256int4) to_v256int4(v256int2 v) {
  return to_v256int4(v, __SIGN_SIGNED);
}
INTRINSIC(v256uint4) to_v256uint4(v256uint2 v, uint1_t sign) {
  return __builtin_aie4_unpack_I1024_I4_I2(v.data, sign);
}
INTRINSIC(v256uint4) to_v256uint4(v256uint2 v) {
  return to_v256uint4(v, __SIGN_UNSIGNED);
}
INTRINSIC(v256int4) to_v256int4(v256int1 v, uint1_t sign) {
  return __builtin_aie4_unpack_I1024_I4_I1(v.data, sign);
}
INTRINSIC(v256int4) to_v256int4(v256int1 v) {
  return to_v256int4(v, __SIGN_SIGNED);
}
INTRINSIC(v256uint4) to_v256uint4(v256uint1 v, uint1_t sign) {
  return __builtin_aie4_unpack_I1024_I4_I1(v.data, sign);
}
INTRINSIC(v256uint4) to_v256uint4(v256uint1 v) {
  return to_v256uint4(v, __SIGN_UNSIGNED);
}
INTRINSIC(v128int8) to_v128int8(v128int2 v, uint1_t sign) {
  return __builtin_aie4_unpack_I1024_I8_I2(v.data, sign);
}
INTRINSIC(v128int8) to_v128int8(v128int2 v) {
  return to_v128int8(v, __SIGN_SIGNED);
}
INTRINSIC(v128uint8) to_v128uint8(v128uint2 v, uint1_t sign) {
  return __builtin_aie4_unpack_I1024_I8_I2(v.data, sign);
}
INTRINSIC(v128uint8) to_v128uint8(v128uint2 v) {
  return to_v128uint8(v, __SIGN_UNSIGNED);
}
INTRINSIC(v128int8) to_v128int8(v128int1 v, uint1_t sign) {
  return __builtin_aie4_unpack_I1024_I8_I1(v.data, sign);
}
INTRINSIC(v128int8) to_v128int8(v128int1 v) {
  return to_v128int8(v, __SIGN_SIGNED);
}
INTRINSIC(v128uint8) to_v128uint8(v128uint1 v, uint1_t sign) {
  return __builtin_aie4_unpack_I1024_I8_I1(v.data, sign);
}
INTRINSIC(v128uint8) to_v128uint8(v128uint1 v) {
  return to_v128uint8(v, __SIGN_UNSIGNED);
}
#undef UNPACK
#ifdef __AIE4_DEPRECATED_INTRINSICS
[[deprecated("Function 'unpack' is deprecated. Please use the 'to_v32int16' "
             "variant instead.")]]
INTRINSIC(v32int16) unpack(v32int8 v, uint1_t sign) {
  return to_v32int16(v, sign);
}
[[deprecated("Function 'unpack' is deprecated. Please use the 'to_v32uint16' "
             "variant instead.")]]
INTRINSIC(v32uint16) unpack(v32uint8 v, uint1_t sign) {
  return to_v32uint16(v, sign);
}
[[deprecated("Function 'unpack' is deprecated. Please use the 'to_v64int8' "
             "variant instead.")]]
INTRINSIC(v64int8) unpack(v64int4 v, uint1_t sign) {
  return to_v64int8(v, sign);
}
[[deprecated("Function 'unpack' is deprecated. Please use the 'to_v64uint8' "
             "variant instead.")]]
INTRINSIC(v64uint8) unpack(v64uint4 v, uint1_t sign) {
  return to_v64uint8(v, sign);
}
[[deprecated("Function 'unpack' is deprecated. Please use the 'to_v64int16' "
             "variant instead.")]]
INTRINSIC(v64int16) unpack(v64int8 v, uint1_t sign) {
  return to_v64int16(v, sign);
}
[[deprecated("Function 'unpack' is deprecated. Please use the 'to_v64uint16' "
             "variant instead.")]]
INTRINSIC(v64uint16) unpack(v64uint8 v, uint1_t sign) {
  return to_v64uint16(v, sign);
}
[[deprecated("Function 'unpack' is deprecated. Please use the 'to_v128int8' "
             "variant instead.")]]
INTRINSIC(v128int8) unpack(v128int4 v, uint1_t sign) {
  return to_v128int8(v, sign);
}
[[deprecated("Function 'unpack' is deprecated. Please use the 'to_v128uint8' "
             "variant instead.")]]
INTRINSIC(v128uint8) unpack(v128uint4 v, uint1_t sign) {
  return to_v128uint8(v, sign);
}
[[deprecated("Function 'unpack' is deprecated. Please use the 'to_v128int8' "
             "variant instead.")]]
INTRINSIC(v128int8) unpack(v128int1 v, uint1_t sign) {
  return to_v128int8(v, sign);
}
[[deprecated("Function 'unpack' is deprecated. Please use the 'to_v128uint8' "
             "variant instead.")]]
INTRINSIC(v128uint8) unpack(v128uint1 v, uint1_t sign) {
  return to_v128uint8(v, sign);
}
[[deprecated("Function 'unpack_to_v32int16' is deprecated. Please use the "
             "'to_v32int16' variant instead.")]]
INTRINSIC(v32int16) unpack_to_v32int16(v32int8 v, uint1_t sign) {
  return to_v32int16(v, sign);
}
[[deprecated("Function 'unpack_to_v32uint16' is deprecated. Please use the "
             "'to_v32uint16' variant instead.")]]
INTRINSIC(v32uint16) unpack_to_v32uint16(v32uint8 v, uint1_t sign) {
  return to_v32uint16(v, sign);
}
[[deprecated("Function 'unpack_to_v64int8' is deprecated. Please use the "
             "'to_v64int8' variant instead.")]]
INTRINSIC(v64int8) unpack_to_v64int8(v64int4 v, uint1_t sign) {
  return to_v64int8(v, sign);
}
[[deprecated("Function 'unpack_to_v64uint8' is deprecated. Please use the "
             "'to_v64uint8' variant instead.")]]
INTRINSIC(v64uint8) unpack_to_v64uint8(v64uint4 v, uint1_t sign) {
  return to_v64uint8(v, sign);
}
[[deprecated("Function 'unpack_to_v128int4' is deprecated. Please use the "
             "'to_v128int4' variant instead.")]]
INTRINSIC(v128int4) unpack_to_v128int4(v128int2 v, uint1_t sign) {
  return to_v128int4(v, sign);
}
[[deprecated("Function 'unpack_to_v128uint4' is deprecated. Please use the "
             "'to_v128uint4' variant instead.")]]
INTRINSIC(v128uint4) unpack_to_v128uint4(v128uint2 v, uint1_t sign) {
  return to_v128uint4(v, sign);
}
[[deprecated("Function 'unpack_to_v64int16' is deprecated. Please use the "
             "'to_v64int16' variant instead.")]]
INTRINSIC(v64int16) unpack_to_v64int16(v64int8 v, uint1_t sign) {
  return to_v64int16(v, sign);
}
[[deprecated("Function 'unpack_to_v64uint16' is deprecated. Please use the "
             "'to_v64uint16' variant instead.")]]
INTRINSIC(v64uint16) unpack_to_v64uint16(v64uint8 v, uint1_t sign) {
  return to_v64uint16(v, sign);
}
[[deprecated("Function 'unpack_to_v128int8' is deprecated. Please use the "
             "'to_v128int8' variant instead.")]]
INTRINSIC(v128int8) unpack_to_v128int8(v128int4 v, uint1_t sign) {
  return to_v128int8(v, sign);
}
[[deprecated("Function 'unpack_to_v128uint8' is deprecated. Please use the "
             "'to_v128uint8' variant instead.")]]
INTRINSIC(v128uint8) unpack_to_v128uint8(v128uint4 v, uint1_t sign) {
  return to_v128uint8(v, sign);
}
[[deprecated("Function 'unpack_to_v256int4' is deprecated. Please use the "
             "'to_v256int4' variant instead.")]]
INTRINSIC(v256int4) unpack_to_v256int4(v256int2 v, uint1_t sign) {
  return to_v256int4(v, sign);
}
[[deprecated("Function 'unpack_to_v256uint4' is deprecated. Please use the "
             "'to_v256uint4' variant instead.")]]
INTRINSIC(v256uint4) unpack_to_v256uint4(v256uint2 v, uint1_t sign) {
  return to_v256uint4(v, sign);
}
[[deprecated("Function 'unpack_to_v128int8' is deprecated. Please use the "
             "'to_v128int8' variant instead.")]]
INTRINSIC(v128int8) unpack_to_v128int8(v128int2 v, uint1_t sign) {
  return to_v128int8(v, sign);
}
[[deprecated("Function 'unpack_to_v128uint8' is deprecated. Please use the "
             "'to_v128uint8' variant instead.")]]
INTRINSIC(v128uint8) unpack_to_v128uint8(v128uint2 v, uint1_t sign) {
  return to_v128uint8(v, sign);
}
[[deprecated("Function 'unpack_to_v256int4' is deprecated. Please use the "
             "'to_v256int4' variant instead.")]]
INTRINSIC(v256int4) unpack_to_v256int4(v256int1 v, uint1_t sign) {
  return to_v256int4(v, sign);
}
[[deprecated("Function 'unpack_to_v256uint4' is deprecated. Please use the "
             "'to_v256uint4' variant instead.")]]
INTRINSIC(v256uint4) unpack_to_v256uint4(v256uint1 v, uint1_t sign) {
  return to_v256uint4(v, sign);
}
[[deprecated("Function 'unpack_to_v128int8' is deprecated. Please use the "
             "'to_v128int8' variant instead.")]]
INTRINSIC(v128int8) unpack_to_v128int8(v128int1 v, uint1_t sign) {
  return to_v128int8(v, sign);
}
[[deprecated("Function 'unpack_to_v128uint8' is deprecated. Please use the "
             "'to_v128uint8' variant instead.")]]
INTRINSIC(v128uint8) unpack_to_v128uint8(v128uint1 v, uint1_t sign) {
  return to_v128uint8(v, sign);
}
[[deprecated("Function 'unpack' is deprecated. Please use the 'to_v32int16' "
             "variant instead.")]]
INTRINSIC(v32int16) unpack(v32int8 v) {
  return to_v32int16(v, __SIGN_SIGNED);
}
[[deprecated("Function 'unpack' is deprecated. Please use the 'to_v32uint16' "
             "variant instead.")]]
INTRINSIC(v32uint16) unpack(v32uint8 v) {
  return to_v32uint16(v, __SIGN_UNSIGNED);
}
[[deprecated("Function 'unpack' is deprecated. Please use the 'to_v64int8' "
             "variant instead.")]]
INTRINSIC(v64int8) unpack(v64int4 v) {
  return to_v64int8(v, __SIGN_SIGNED);
}
[[deprecated("Function 'unpack' is deprecated. Please use the 'to_v64uint8' "
             "variant instead.")]]
INTRINSIC(v64uint8) unpack(v64uint4 v) {
  return to_v64uint8(v, __SIGN_UNSIGNED);
}
[[deprecated("Function 'unpack' is deprecated. Please use the 'to_v64int16' "
             "variant instead.")]]
INTRINSIC(v64int16) unpack(v64int8 v) {
  return to_v64int16(v, __SIGN_SIGNED);
}
[[deprecated("Function 'unpack' is deprecated. Please use the 'to_v64uint16' "
             "variant instead.")]]
INTRINSIC(v64uint16) unpack(v64uint8 v) {
  return to_v64uint16(v, __SIGN_UNSIGNED);
}
[[deprecated("Function 'unpack' is deprecated. Please use the 'to_v128int8' "
             "variant instead.")]]
INTRINSIC(v128int8) unpack(v128int4 v) {
  return to_v128int8(v, __SIGN_SIGNED);
}
[[deprecated("Function 'unpack' is deprecated. Please use the 'to_v128uint8' "
             "variant instead.")]]
INTRINSIC(v128uint8) unpack(v128uint4 v) {
  return to_v128uint8(v, __SIGN_UNSIGNED);
}
[[deprecated("Function 'unpack' is deprecated. Please use the 'to_v128int8' "
             "variant instead.")]]
INTRINSIC(v128int8) unpack(v128int1 v) {
  return to_v128int8(v, __SIGN_SIGNED);
}
[[deprecated("Function 'unpack' is deprecated. Please use the 'to_v128uint8' "
             "variant instead.")]]
INTRINSIC(v128uint8) unpack(v128uint1 v) {
  return to_v128uint8(v, __SIGN_UNSIGNED);
}
[[deprecated("Function 'unpack_to_v32int16' is deprecated. Please use the "
             "'to_v32int16' variant instead.")]]
INTRINSIC(v32int16) unpack_to_v32int16(v32int8 v) {
  return to_v32int16(v, __SIGN_SIGNED);
}
[[deprecated("Function 'unpack_to_v32uint16' is deprecated. Please use the "
             "'to_v32uint16' variant instead.")]]
INTRINSIC(v32uint16) unpack_to_v32uint16(v32uint8 v) {
  return to_v32uint16(v, __SIGN_UNSIGNED);
}
[[deprecated("Function 'unpack_to_v64int8' is deprecated. Please use the "
             "'to_v64int8' variant instead.")]]
INTRINSIC(v64int8) unpack_to_v64int8(v64int4 v) {
  return to_v64int8(v, __SIGN_SIGNED);
}
[[deprecated("Function 'unpack_to_v64uint8' is deprecated. Please use the "
             "'to_v64uint8' variant instead.")]]
INTRINSIC(v64uint8) unpack_to_v64uint8(v64uint4 v) {
  return to_v64uint8(v, __SIGN_UNSIGNED);
}
[[deprecated("Function 'unpack_to_v128int4' is deprecated. Please use the "
             "'to_v128int4' variant instead.")]]
INTRINSIC(v128int4) unpack_to_v128int4(v128int2 v) {
  return to_v128int4(v, __SIGN_SIGNED);
}
[[deprecated("Function 'unpack_to_v128uint4' is deprecated. Please use the "
             "'to_v128uint4' variant instead.")]]
INTRINSIC(v128uint4) unpack_to_v128uint4(v128uint2 v) {
  return to_v128uint4(v, __SIGN_UNSIGNED);
}
[[deprecated("Function 'unpack_to_v64int16' is deprecated. Please use the "
             "'to_v64int16' variant instead.")]]
INTRINSIC(v64int16) unpack_to_v64int16(v64int8 v) {
  return to_v64int16(v, __SIGN_SIGNED);
}
[[deprecated("Function 'unpack_to_v64uint16' is deprecated. Please use the "
             "'to_v64uint16' variant instead.")]]
INTRINSIC(v64uint16) unpack_to_v64uint16(v64uint8 v) {
  return to_v64uint16(v, __SIGN_UNSIGNED);
}
[[deprecated("Function 'unpack_to_v128int8' is deprecated. Please use the "
             "'to_v128int8' variant instead.")]]
INTRINSIC(v128int8) unpack_to_v128int8(v128int4 v) {
  return to_v128int8(v, __SIGN_SIGNED);
}
[[deprecated("Function 'unpack_to_v128uint8' is deprecated. Please use the "
             "'to_v128uint8' variant instead.")]]
INTRINSIC(v128uint8) unpack_to_v128uint8(v128uint4 v) {
  return to_v128uint8(v, __SIGN_UNSIGNED);
}
[[deprecated("Function 'unpack_to_v256int4' is deprecated. Please use the "
             "'to_v256int4' variant instead.")]]
INTRINSIC(v256int4) unpack_to_v256int4(v256int2 v) {
  return to_v256int4(v, __SIGN_SIGNED);
}
[[deprecated("Function 'unpack_to_v256uint4' is deprecated. Please use the "
             "'to_v256uint4' variant instead.")]]
INTRINSIC(v256uint4) unpack_to_v256uint4(v256uint2 v) {
  return to_v256uint4(v, __SIGN_UNSIGNED);
}
[[deprecated("Function 'unpack_to_v128int8' is deprecated. Please use the "
             "'to_v128int8' variant instead.")]]
INTRINSIC(v128int8) unpack_to_v128int8(v128int2 v) {
  return to_v128int8(v, __SIGN_SIGNED);
}
[[deprecated("Function 'unpack_to_v128uint8' is deprecated. Please use the "
             "'to_v128uint8' variant instead.")]]
INTRINSIC(v128uint8) unpack_to_v128uint8(v128uint2 v) {
  return to_v128uint8(v, __SIGN_UNSIGNED);
}
[[deprecated("Function 'unpack_to_v256int4' is deprecated. Please use the "
             "'to_v256int4' variant instead.")]]
INTRINSIC(v256int4) unpack_to_v256int4(v256int1 v) {
  return to_v256int4(v, __SIGN_SIGNED);
}
[[deprecated("Function 'unpack_to_v256uint4' is deprecated. Please use the "
             "'to_v256uint4' variant instead.")]]
INTRINSIC(v256uint4) unpack_to_v256uint4(v256uint1 v) {
  return to_v256uint4(v, __SIGN_UNSIGNED);
}
[[deprecated("Function 'unpack_to_v128int8' is deprecated. Please use the "
             "'to_v128int8' variant instead.")]]
INTRINSIC(v128int8) unpack_to_v128int8(v128int1 v) {
  return to_v128int8(v, __SIGN_SIGNED);
}
[[deprecated("Function 'unpack_to_v128uint8' is deprecated. Please use the "
             "'to_v128uint8' variant instead.")]]
INTRINSIC(v128uint8) unpack_to_v128uint8(v128uint1 v) {
  return to_v128uint8(v, __SIGN_UNSIGNED);
}
#endif // __AIE4_DEPRECATED_INTRINSICS
#define UNPACK_STREAM(T, RET, SIGN)                                            \
  INTRINSIC(RET) get_ss_##T##_unpack_to_##RET(int idx_ss, uint1_t sign) {      \
    return to_##RET(get_ss_##T(idx_ss), sign);                                 \
  }                                                                            \
  INTRINSIC(RET)                                                               \
  get_ss_##T##_unpack_to_##RET##_rsrca(int idx_ss, uint1_t sign) {             \
    return get_ss_##T##_unpack_to_##RET(idx_ss, sign);                         \
  }                                                                            \
  INTRINSIC(RET)                                                               \
  get_ss_##T##_unpack_to_##RET##_rsrcb(int idx_ss, uint1_t sign) {             \
    return get_ss_##T##_unpack_to_##RET(idx_ss, sign);                         \
  }                                                                            \
  INTRINSIC(RET) get_ss_##T##_unpack_to_##RET(int idx_ss) {                    \
    return to_##RET(get_ss_##T(idx_ss), SIGN);                                 \
  }                                                                            \
  INTRINSIC(RET) get_ss_##T##_unpack_to_##RET##_rsrca(int idx_ss) {            \
    return get_ss_##T##_unpack_to_##RET(idx_ss);                               \
  }                                                                            \
  INTRINSIC(RET) get_ss_##T##_unpack_to_##RET##_rsrcb(int idx_ss) {            \
    return get_ss_##T##_unpack_to_##RET(idx_ss);                               \
  }

#define UNPACK_STREAM_STAGING(T, RET, SIGN)                                    \
  INTRINSIC(void)                                                              \
  get_ss_##T##_unpack_to_##RET##_staging(int idx_ss, uint5_t i,                \
                                         uint2_t mode) {                       \
    insert_staging(to_##RET(get_ss_##T(idx_ss), (uint1_t)mode), i, mode);      \
  }                                                                            \
  INTRINSIC(void)                                                              \
  get_ss_##T##_unpack_to_##RET##_staging_rsrca(int idx_ss, uint5_t i,          \
                                               uint2_t mode) {                 \
    get_ss_##T##_unpack_to_##RET##_staging(idx_ss, i, mode);                   \
  }                                                                            \
  INTRINSIC(void)                                                              \
  get_ss_##T##_unpack_to_##RET##_staging_rsrcb(int idx_ss, uint5_t i,          \
                                               uint2_t mode) {                 \
    get_ss_##T##_unpack_to_##RET##_staging(idx_ss, i, mode);                   \
  }                                                                            \
  INTRINSIC(void)                                                              \
  get_ss_##T##_unpack_to_##RET##_staging(int idx_ss, uint5_t i) {              \
    insert_staging(to_##RET(get_ss_##T(idx_ss), SIGN), i, MMAC_INT8);          \
  }                                                                            \
  INTRINSIC(void)                                                              \
  get_ss_##T##_unpack_to_##RET##_staging_rsrca(int idx_ss, uint5_t i) {        \
    get_ss_##T##_unpack_to_##RET##_staging(idx_ss, i);                         \
  }                                                                            \
  INTRINSIC(void)                                                              \
  get_ss_##T##_unpack_to_##RET##_staging_rsrcb(int idx_ss, uint5_t i) {        \
    get_ss_##T##_unpack_to_##RET##_staging(idx_ss, i);                         \
  }

UNPACK_STREAM(v64int8, v64int16, __SIGN_SIGNED)
UNPACK_STREAM(v64uint8, v64uint16, __SIGN_UNSIGNED)
UNPACK_STREAM(v128int4, v128int8, __SIGN_SIGNED)
UNPACK_STREAM(v128uint4, v128uint8, __SIGN_UNSIGNED)
UNPACK_STREAM(v256int2, v256int4, __SIGN_SIGNED)
UNPACK_STREAM(v256uint2, v256uint4, __SIGN_UNSIGNED)
#undef UNPACK_STREAM
UNPACK_STREAM_STAGING(v128int4, v128int8, __SIGN_SIGNED)
UNPACK_STREAM_STAGING(v128uint4, v128uint8, __SIGN_UNSIGNED)
UNPACK_STREAM_STAGING(v256int2, v256int4, __SIGN_SIGNED)
UNPACK_STREAM_STAGING(v256uint2, v256uint4, __SIGN_UNSIGNED)
#undef UNPACK_STREAM_STAGING

// The FIFO intrinsics accept a pointer to their element type in any of the
// data memory banks below, optionally restrict-qualified. Each intrinsic is a
// single template per element type instead of one overload per bank/restrict
// combination: a huge overload set per name makes parsing this header
// quadratically slow.
template <bool C, typename R> struct __fifo_enable_if {};
template <typename R> struct __fifo_enable_if<true, R> {
  using type = R;
};

template <typename Ptr> struct __fifo_ptr {};
#define __FIFO_PTR(loc)                                                        \
  template <typename E> struct __fifo_ptr<E loc *> {                           \
    using elem = E;                                                            \
    using void_ref = void loc *&;                                              \
    template <typename E2> using rebind = E2 loc *;                            \
  };                                                                           \
  template <typename E> struct __fifo_ptr<E loc *__restrict> {                 \
    using elem = E;                                                            \
    using void_ref = void loc *__restrict &;                                   \
    template <typename E2> using rebind = E2 loc *__restrict;                  \
  };
__FIFO_PTR()
__FIFO_PTR(__aie_dm_resource_a)
__FIFO_PTR(__aie_dm_resource_b)
__FIFO_PTR(__aie_dm_resource_c)
__FIFO_PTR(__aie_dm_resource_d)
__FIFO_PTR(__aie_dm_resource_ab)
__FIFO_PTR(__aie_dm_resource_ac)
__FIFO_PTR(__aie_dm_resource_ad)
__FIFO_PTR(__aie_dm_resource_bc)
__FIFO_PTR(__aie_dm_resource_bd)
__FIFO_PTR(__aie_dm_resource_cd)
#undef __FIFO_PTR

// R if Ptr is a supported FIFO pointer to P, otherwise a substitution failure.
template <typename Ptr, typename P, typename R>
using __fifo_if =
    typename __fifo_enable_if<__is_same(typename __fifo_ptr<Ptr>::elem, P),
                              R>::type;

#ifdef __AIE4_DEPRECATED_INTRINSICS
#define _FIFO_BASIC(T, P, SIZE)                                                \
  template <typename Ptr>                                                      \
  [[deprecated("Use pointer with '_unaligned' suffix.")]] INTRINSIC(auto)      \
      fifo_ld_reset(Ptr &p, fifo_state_t &s)                                   \
          ->__fifo_if<Ptr, P, void> {                                          \
    s.pos = 0;                                                                 \
    sparse_fifo_t &fifo = s.fifo;                                              \
    __builtin_aie4_fifo_ld_fill((typename __fifo_ptr<Ptr>::void_ref)p, fifo,   \
                                s.pos);                                        \
  }                                                                            \
  template <typename Ptr>                                                      \
  [[deprecated("Use pointer with '_unaligned' suffix.")]] INTRINSIC(auto)      \
      fifo_ld_fill(Ptr &p, fifo_state_t &s)                                    \
          ->__fifo_if<Ptr, P, void> {                                          \
    int &pos = s.pos;                                                          \
    sparse_fifo_t &fifo = s.fifo;                                              \
    __builtin_aie4_fifo_ld_fill((typename __fifo_ptr<Ptr>::void_ref)p, fifo,   \
                                s.pos);                                        \
  }                                                                            \
  template <typename Ptr>                                                      \
  [[deprecated("Use pointer with '_unaligned' suffix.")]] INTRINSIC(auto)      \
      fifo_ld_pop(Ptr &p, fifo_state_t &s)                                     \
          ->__fifo_if<Ptr, P, T> {                                             \
    int &pos = s.pos;                                                          \
    sparse_fifo_t &fifo = s.fifo;                                              \
    T r = (T){__builtin_aie4_fifo_ld_pop_##SIZE##_unaligned(                   \
        (typename __fifo_ptr<Ptr>::void_ref)p, fifo, pos)};                    \
    return r;                                                                  \
  }                                                                            \
  template <typename Ptr>                                                      \
  [[deprecated("Use pointer with '_unaligned' suffix.")]] INTRINSIC(auto)      \
      fifo_ld_pop_1d_byte(Ptr &p, fifo_state_t &s, int off)                    \
          ->__fifo_if<Ptr, P, T> {                                             \
    int &pos = s.pos;                                                          \
    sparse_fifo_t &fifo = s.fifo;                                              \
    T r = (T){__builtin_aie4_fifo_ld_pop_1d_##SIZE##_unaligned(                \
        (typename __fifo_ptr<Ptr>::void_ref)p, fifo, pos, off)};               \
    return r;                                                                  \
  }                                                                            \
  template <typename Ptr>                                                      \
  [[deprecated("Use pointer with '_unaligned' suffix.")]] INTRINSIC(auto)      \
      fifo_ld_pop_2d_byte(Ptr &p, fifo_state_t &s, int off, int size1,         \
                          addr_t &count1, int inc1)                            \
          ->__fifo_if<Ptr, P, T> {                                             \
    int &pos = s.pos;                                                          \
    sparse_fifo_t &fifo = s.fifo;                                              \
    T r = (T){__builtin_aie4_fifo_ld_pop_2d_##SIZE##_unaligned(                \
        (typename __fifo_ptr<Ptr>::void_ref)p, fifo, pos, off, size1, count1,  \
        inc1)};                                                                \
    return r;                                                                  \
  }                                                                            \
  template <typename Ptr>                                                      \
  [[deprecated("Use pointer with '_unaligned' suffix.")]] INTRINSIC(auto)      \
      fifo_ld_pop_3d_byte(Ptr &p, fifo_state_t &s, int off, int size1,         \
                          addr_t &count1, int inc1, int size2, addr_t &count2, \
                          int inc2)                                            \
          ->__fifo_if<Ptr, P, T> {                                             \
    int &pos = s.pos;                                                          \
    sparse_fifo_t &fifo = s.fifo;                                              \
    T r = (T){__builtin_aie4_fifo_ld_pop_3d_##SIZE##_unaligned(                \
        (typename __fifo_ptr<Ptr>::void_ref)p, fifo, pos, off, size1, count1,  \
        inc1, size2, count2, inc2)};                                           \
    return r;                                                                  \
  }

#define _FIFO_FILLX(T, P)                                                      \
  template <typename Ptr>                                                      \
  [[deprecated("Use pointer with '_unaligned' suffix.")]] INTRINSIC(auto)      \
      fifo_ld_fillx(Ptr &p, fifo_state_t &s, int step, int mask)               \
          ->__fifo_if<Ptr, P, void> {                                          \
    int &pos = s.pos;                                                          \
    sparse_fifo_t &fifo = s.fifo;                                              \
    v32int32 &extra = s.extra;                                                 \
    int conf = (step << 7) | mask;                                             \
    __builtin_aie4_fifo_ld_fillx((typename __fifo_ptr<Ptr>::void_ref)p, fifo,  \
                                 pos, extra, conf);                            \
  }                                                                            \
  template <typename Ptr>                                                      \
  [[deprecated("Use pointer with '_unaligned' suffix.")]] INTRINSIC(auto)      \
      fifo_ld_fillx(Ptr &p, fifo_state_t &s)                                   \
          ->__fifo_if<Ptr, P, void> {                                          \
    return fifo_ld_fillx(p, s, 31, 31);                                        \
  }

#define _FIFO_POPX(T, P)                                                       \
  template <typename Ptr>                                                      \
  [[deprecated("Use pointer with '_unaligned' suffix.")]] INTRINSIC(auto)      \
      fifo_ld_popx(Ptr &p, fifo_state_t &s, int step, int mask)                \
          ->__fifo_if<Ptr, P, T> {                                             \
    int &pos = s.pos;                                                          \
    sparse_fifo_t &fifo = s.fifo;                                              \
    int conf = (step << 7) | mask;                                             \
    v32int32 &extra = s.extra;                                                 \
    T r = (T){__builtin_aie4_fifo_ld_popx(                                     \
        (typename __fifo_ptr<Ptr>::void_ref)p, fifo, pos, extra, conf)};       \
    return r;                                                                  \
  }                                                                            \
  template <typename Ptr>                                                      \
  [[deprecated("Use pointer with '_unaligned' suffix.")]] INTRINSIC(auto)      \
      fifo_ld_popx(Ptr &p, fifo_state_t &s)                                    \
          ->__fifo_if<Ptr, P, T> {                                             \
    return fifo_ld_popx(p, s, 31, 31);                                         \
  }                                                                            \
  template <typename Ptr>                                                      \
  [[deprecated("Use pointer with '_unaligned' suffix.")]] INTRINSIC(auto)      \
      fifo_ld_popx_3d_byte(Ptr &p, fifo_state_t &s, int step, int mask,        \
                           int off, int size1, addr_t &count1, int inc1,       \
                           int size2, addr_t &count2, int inc2)                \
          ->__fifo_if<Ptr, P, T> {                                             \
    int &pos = s.pos;                                                          \
    sparse_fifo_t &fifo = s.fifo;                                              \
    int conf = (step << 7) | mask;                                             \
    v32int32 &extra = s.extra;                                                 \
    T r = (T){__builtin_aie4_fifo_ld_popx_3d(                                  \
        (typename __fifo_ptr<Ptr>::void_ref)p, fifo, pos, extra, conf, off,    \
        size1, count1, inc1, size2, count2, inc2)};                            \
    return r;                                                                  \
  }                                                                            \
  template <typename Ptr>                                                      \
  [[deprecated("Use pointer with '_unaligned' suffix.")]] INTRINSIC(auto)      \
      fifo_ld_popx_2d_byte(Ptr &p, fifo_state_t &s, int step, int mask,        \
                           int off, int size1, addr_t &count1, int inc1)       \
          ->__fifo_if<Ptr, P, T> {                                             \
    int &pos = s.pos;                                                          \
    sparse_fifo_t &fifo = s.fifo;                                              \
    int conf = (step << 7) | mask;                                             \
    v32int32 &extra = s.extra;                                                 \
    T r = (T){__builtin_aie4_fifo_ld_popx_2d(                                  \
        (typename __fifo_ptr<Ptr>::void_ref)p, fifo, pos, extra, conf, off,    \
        size1, count1, inc1)};                                                 \
    return r;                                                                  \
  }                                                                            \
  template <typename Ptr>                                                      \
  [[deprecated("Use pointer with '_unaligned' suffix.")]] INTRINSIC(auto)      \
      fifo_ld_popx_1d_byte(Ptr &p, fifo_state_t &s, int step, int mask,        \
                           int off)                                            \
          ->__fifo_if<Ptr, P, T> {                                             \
    int &pos = s.pos;                                                          \
    sparse_fifo_t &fifo = s.fifo;                                              \
    int conf = (step << 7) | mask;                                             \
    v32int32 &extra = s.extra;                                                 \
    T r = (T){__builtin_aie4_fifo_ld_popx_1d(                                  \
        (typename __fifo_ptr<Ptr>::void_ref)p, fifo, pos, extra, conf, off)};  \
    return r;                                                                  \
  }

#define _FIFO2(T, P, SIZE)                                                     \
  _FIFO_BASIC(T, P, SIZE)                                                      \
  _FIFO_FILLX(T, P)                                                            \
  _FIFO_POPX(T, P)

#define _FIFO(T, P, SIZE) _FIFO2(T, P, SIZE)

_FIFO(v128int4, v128int4, 512)
_FIFO(v128uint4, v128uint4, 512)
_FIFO(v64int8, v64int8, 512)
_FIFO(v64uint8, v64uint8, 512)
_FIFO(v32int16, v32int16, 512)
_FIFO(v32uint16, v32uint16, 512)
_FIFO(v16int32, v16int32, 512)
_FIFO(v16uint32, v16uint32, 512)
_FIFO(v64float8, v64float8, 512)
_FIFO(v32bfloat16, v32bfloat16, 512)
#undef _FIFO2

#define _FIFO2(T, P, SIZE) _FIFO_BASIC(T, P, SIZE)

_FIFO(v256int4, v256int4, 1024)
_FIFO(v256uint4, v256uint4, 1024)
_FIFO(v128int8, v128int8, 1024)
_FIFO(v128uint8, v128uint8, 1024)
_FIFO(v64int16, v64int16, 1024)
_FIFO(v64uint16, v64uint16, 1024)
_FIFO(v32int32, v32int32, 1024)
_FIFO(v32uint32, v32uint32, 1024)
_FIFO(v128float8, v128float8, 1024)
_FIFO(v64bfloat16, v64bfloat16, 1024)

#undef _FIFO
#undef _FIFO2
#undef _FIFO_BASIC
#undef _FIFO_FILLX
#undef _FIFO_POPX
#endif // __AIE4_DEPRECATED_INTRINSICS
#define _FIFOS(T, CONV, SIZE)                                                  \
  INTRINSIC(T) fifo_ld_pop_ss_##CONV##to_##T(int idx_ss, fifo_state_t &s) {    \
    int &pos = s.pos;                                                          \
    sparse_fifo_t &fifo = s.fifo;                                              \
    int tmp = s.words;                                                         \
    int &words = tmp;                                                          \
    T r = (T){__builtin_aie4_fifo_ld_pop_ss_##SIZE(idx_ss, fifo, pos, words)}; \
    s.words = words;                                                           \
    return r;                                                                  \
  }                                                                            \
  INTRINSIC(T)                                                                 \
  fifo_ld_pop_ss_rsrca_##CONV##to_##T(int idx_ss, fifo_state_t &s) {           \
    return fifo_ld_pop_ss_##CONV##to_##T(idx_ss, s);                           \
  }                                                                            \
  INTRINSIC(T)                                                                 \
  fifo_ld_pop_ss_rsrcb_##CONV##to_##T(int idx_ss, fifo_state_t &s) {           \
    return fifo_ld_pop_ss_##CONV##to_##T(idx_ss, s);                           \
  }

#define _FIFO_BASIC(T, P, SIZE)                                                \
  template <typename Ptr>                                                      \
  INTRINSIC(auto)                                                              \
  fifo_ld_reset(Ptr &p, fifo_state_t &s)->__fifo_if<Ptr, P, void> {            \
    s.pos = 0;                                                                 \
    sparse_fifo_t &fifo = s.fifo;                                              \
    __builtin_aie4_fifo_ld_fill((typename __fifo_ptr<Ptr>::void_ref)p, fifo,   \
                                s.pos);                                        \
  }                                                                            \
  template <typename Ptr>                                                      \
  INTRINSIC(auto)                                                              \
  fifo_ld_fill(Ptr &p, fifo_state_t &s)->__fifo_if<Ptr, P, void> {             \
    int &pos = s.pos;                                                          \
    sparse_fifo_t &fifo = s.fifo;                                              \
    __builtin_aie4_fifo_ld_fill((typename __fifo_ptr<Ptr>::void_ref)p, fifo,   \
                                s.pos);                                        \
  }                                                                            \
  template <typename Ptr>                                                      \
  INTRINSIC(auto)                                                              \
  fifo_ld_pop(Ptr &p, fifo_state_t &s)->__fifo_if<Ptr, P, T> {                 \
    int &pos = s.pos;                                                          \
    sparse_fifo_t &fifo = s.fifo;                                              \
    T r = (T){__builtin_aie4_fifo_ld_pop_##SIZE##_unaligned(                   \
        (typename __fifo_ptr<Ptr>::void_ref)p, fifo, pos)};                    \
    return r;                                                                  \
  }                                                                            \
  template <typename Ptr>                                                      \
  INTRINSIC(auto)                                                              \
  fifo_ld_pop_1d_byte(Ptr &p, fifo_state_t &s, int off)                        \
      ->__fifo_if<Ptr, P, T> {                                                 \
    int &pos = s.pos;                                                          \
    sparse_fifo_t &fifo = s.fifo;                                              \
    T r = (T){__builtin_aie4_fifo_ld_pop_1d_##SIZE##_unaligned(                \
        (typename __fifo_ptr<Ptr>::void_ref)p, fifo, pos, off)};               \
    return r;                                                                  \
  }                                                                            \
  template <typename Ptr>                                                      \
  INTRINSIC(auto)                                                              \
  fifo_ld_pop_2d_byte(Ptr &p, fifo_state_t &s, int off, int size1,             \
                      addr_t &count1, int inc1)                                \
      ->__fifo_if<Ptr, P, T> {                                                 \
    int &pos = s.pos;                                                          \
    sparse_fifo_t &fifo = s.fifo;                                              \
    T r = (T){__builtin_aie4_fifo_ld_pop_2d_##SIZE##_unaligned(                \
        (typename __fifo_ptr<Ptr>::void_ref)p, fifo, pos, off, size1, count1,  \
        inc1)};                                                                \
    return r;                                                                  \
  }                                                                            \
  template <typename Ptr>                                                      \
  INTRINSIC(auto)                                                              \
  fifo_ld_pop_3d_byte(Ptr &p, fifo_state_t &s, int off, int size1,             \
                      addr_t &count1, int inc1, int size2, addr_t &count2,     \
                      int inc2)                                                \
      ->__fifo_if<Ptr, P, T> {                                                 \
    int &pos = s.pos;                                                          \
    sparse_fifo_t &fifo = s.fifo;                                              \
    T r = (T){__builtin_aie4_fifo_ld_pop_3d_##SIZE##_unaligned(                \
        (typename __fifo_ptr<Ptr>::void_ref)p, fifo, pos, off, size1, count1,  \
        inc1, size2, count2, inc2)};                                           \
    return r;                                                                  \
  }

#define _FIFO_FILLX(T, P)                                                      \
  template <typename Ptr>                                                      \
  INTRINSIC(auto)                                                              \
  fifo_ld_fillx(Ptr &p, fifo_state_t &s, int step, int mask)                   \
      ->__fifo_if<Ptr, P, void> {                                              \
    int &pos = s.pos;                                                          \
    sparse_fifo_t &fifo = s.fifo;                                              \
    v32int32 &extra = s.extra;                                                 \
    int conf = (step << 7) | mask;                                             \
    __builtin_aie4_fifo_ld_fillx((typename __fifo_ptr<Ptr>::void_ref)p, fifo,  \
                                 pos, extra, conf);                            \
  }                                                                            \
  template <typename Ptr>                                                      \
  INTRINSIC(auto)                                                              \
  fifo_ld_fillx(Ptr &p, fifo_state_t &s)->__fifo_if<Ptr, P, void> {            \
    return fifo_ld_fillx(p, s, 31, 31);                                        \
  }

#define _FIFO_POPX(T, P)                                                       \
  template <typename Ptr>                                                      \
  INTRINSIC(auto)                                                              \
  fifo_ld_popx(Ptr &p, fifo_state_t &s, int step, int mask)                    \
      ->__fifo_if<Ptr, P, T> {                                                 \
    int &pos = s.pos;                                                          \
    sparse_fifo_t &fifo = s.fifo;                                              \
    int conf = (step << 7) | mask;                                             \
    v32int32 &extra = s.extra;                                                 \
    T r = (T){__builtin_aie4_fifo_ld_popx(                                     \
        (typename __fifo_ptr<Ptr>::void_ref)p, fifo, pos, extra, conf)};       \
    return r;                                                                  \
  }                                                                            \
  template <typename Ptr>                                                      \
  INTRINSIC(auto)                                                              \
  fifo_ld_popx(Ptr &p, fifo_state_t &s)->__fifo_if<Ptr, P, T> {                \
    return fifo_ld_popx(p, s, 31, 31);                                         \
  }                                                                            \
  template <typename Ptr>                                                      \
  INTRINSIC(auto)                                                              \
  fifo_ld_popx_3d_byte(Ptr &p, fifo_state_t &s, int step, int mask, int off,   \
                       int size1, addr_t &count1, int inc1, int size2,         \
                       addr_t &count2, int inc2)                               \
      ->__fifo_if<Ptr, P, T> {                                                 \
    int &pos = s.pos;                                                          \
    sparse_fifo_t &fifo = s.fifo;                                              \
    int conf = (step << 7) | mask;                                             \
    v32int32 &extra = s.extra;                                                 \
    T r = (T){__builtin_aie4_fifo_ld_popx_3d(                                  \
        (typename __fifo_ptr<Ptr>::void_ref)p, fifo, pos, extra, conf, off,    \
        size1, count1, inc1, size2, count2, inc2)};                            \
    return r;                                                                  \
  }                                                                            \
  template <typename Ptr>                                                      \
  INTRINSIC(auto)                                                              \
  fifo_ld_popx_2d_byte(Ptr &p, fifo_state_t &s, int step, int mask, int off,   \
                       int size1, addr_t &count1, int inc1)                    \
      ->__fifo_if<Ptr, P, T> {                                                 \
    int &pos = s.pos;                                                          \
    sparse_fifo_t &fifo = s.fifo;                                              \
    int conf = (step << 7) | mask;                                             \
    v32int32 &extra = s.extra;                                                 \
    T r = (T){__builtin_aie4_fifo_ld_popx_2d(                                  \
        (typename __fifo_ptr<Ptr>::void_ref)p, fifo, pos, extra, conf, off,    \
        size1, count1, inc1)};                                                 \
    return r;                                                                  \
  }                                                                            \
  template <typename Ptr>                                                      \
  INTRINSIC(auto)                                                              \
  fifo_ld_popx_1d_byte(Ptr &p, fifo_state_t &s, int step, int mask, int off)   \
      ->__fifo_if<Ptr, P, T> {                                                 \
    int &pos = s.pos;                                                          \
    sparse_fifo_t &fifo = s.fifo;                                              \
    int conf = (step << 7) | mask;                                             \
    v32int32 &extra = s.extra;                                                 \
    T r = (T){__builtin_aie4_fifo_ld_popx_1d(                                  \
        (typename __fifo_ptr<Ptr>::void_ref)p, fifo, pos, extra, conf, off)};  \
    return r;                                                                  \
  }

#define _FIFO2(T, P, SIZE)                                                     \
  _FIFO_BASIC(T, P, SIZE)                                                      \
  _FIFO_FILLX(T, P)                                                            \
  _FIFO_POPX(T, P)

#define _FIFO(T, P, CONV, SIZE, ...)                                           \
  _FIFOS(T, CONV, SIZE, ##__VA_ARGS__)                                         \
  _FIFO2(T, P, SIZE, ##__VA_ARGS__)

_FIFOS(int, , 32)

_FIFO(v128int4, v128int4_unaligned, , 512)
_FIFO(v128uint4, v128uint4_unaligned, , 512)
_FIFO(v64int8, v64int8_unaligned, , 512)
_FIFO(v64uint8, v64uint8_unaligned, , 512)
_FIFO(v32int16, v32int16_unaligned, , 512)
_FIFO(v32uint16, v32uint16_unaligned, , 512)
_FIFO(v16int32, v16int32_unaligned, , 512)
_FIFO(v16uint32, v16uint32_unaligned, , 512)
_FIFO(v64float8, v64float8_unaligned, , 512)
_FIFO(v32bfloat16, v32bfloat16_unaligned, , 512)
_FIFO(v512int1, v512int1_unaligned, , 512)
_FIFO(v512uint1, v512uint1_unaligned, , 512)
_FIFO(v256int2, v256int2_unaligned, , 512)
_FIFO(v256uint2, v256uint2_unaligned, , 512)
#undef _FIFO2

#define _FIFO2(T, P, SIZE, ...) _FIFO_BASIC(T, P, SIZE, ##__VA_ARGS__)

_FIFO(v256int4, v256int4_unaligned, , 1024)
_FIFO(v256uint4, v256uint4_unaligned, , 1024)
_FIFO(v128int8, v128int8_unaligned, , 1024)
_FIFO(v128uint8, v128uint8_unaligned, , 1024)
_FIFO(v64int16, v64int16_unaligned, , 1024)
_FIFO(v64uint16, v64uint16_unaligned, , 1024)
_FIFO(v32int32, v32int32_unaligned, , 1024)
_FIFO(v32uint32, v32uint32_unaligned, , 1024)
_FIFO(v128float8, v128float8_unaligned, , 1024)
_FIFO(v64bfloat16, v64bfloat16_unaligned, , 1024)
#ifdef ME_HAS_FP6_FP4
_FIFO(v128float8, v128float6_unaligned, v128float6_, 1024)
#endif // ME_HAS_FP6_FP4
#undef _FIFO_BASIC
#undef _FIFOS

#define _FIFOS(T, CONV, SIZE, ...)                                             \
  INTRINSIC(T) fifo_ld_pop_ss_##CONV##to_##T(int idx_ss, fifo_state_t &s) {    \
    int &pos = s.pos;                                                          \
    sparse_fifo_t &fifo = s.fifo;                                              \
    int tmp = s.words;                                                         \
    int &words = tmp;                                                          \
    T r;                                                                       \
    if (__builtin_constant_p(idx_ss == 0)) {                                   \
      __builtin_aie4_fifo_ld_pop_ss_##SIZE(0, fifo, pos, words,                \
                                           ##__VA_ARGS__);                     \
    } else if (__builtin_constant_p(idx_ss == 1)) {                            \
      __builtin_aie4_fifo_ld_pop_ss_##SIZE(1, fifo, pos, words,                \
                                           ##__VA_ARGS__);                     \
    } else {                                                                   \
      __builtin_aie4_fifo_ld_pop_ss_##SIZE(idx_ss, fifo, pos, words,           \
                                           ##__VA_ARGS__);                     \
    }                                                                          \
    s.words = words;                                                           \
    return r;                                                                  \
  }                                                                            \
  INTRINSIC(T)                                                                 \
  fifo_ld_pop_ss_rsrca_##CONV##to_##T(int idx_ss, fifo_state_t &s) {           \
    return fifo_ld_pop_ss_##CONV##to_##T(idx_ss, s);                           \
  }                                                                            \
  INTRINSIC(T)                                                                 \
  fifo_ld_pop_ss_rsrcb_##CONV##to_##T(int idx_ss, fifo_state_t &s) {           \
    return fifo_ld_pop_ss_##CONV##to_##T(idx_ss, s);                           \
  }

#define _FIFO_BASIC(T, P, SIZE, ...)                                           \
  template <typename Ptr>                                                      \
  INTRINSIC(auto)                                                              \
  fifo_ld_reset(Ptr &p, fifo_state_t &s)->__fifo_if<Ptr, P, void> {            \
    s.pos = 0;                                                                 \
    sparse_fifo_t &fifo = s.fifo;                                              \
    __builtin_aie4_fifo_ld_fill((typename __fifo_ptr<Ptr>::void_ref)p, fifo,   \
                                s.pos);                                        \
  }                                                                            \
  template <typename Ptr>                                                      \
  INTRINSIC(auto)                                                              \
  fifo_ld_fill(Ptr &p, fifo_state_t &s)->__fifo_if<Ptr, P, void> {             \
    int &pos = s.pos;                                                          \
    sparse_fifo_t &fifo = s.fifo;                                              \
    __builtin_aie4_fifo_ld_fill((typename __fifo_ptr<Ptr>::void_ref)p, fifo,   \
                                pos);                                          \
  }                                                                            \
  template <typename Ptr>                                                      \
  INTRINSIC(auto)                                                              \
  fifo_ld_pop(Ptr &p, fifo_state_t &s)->__fifo_if<Ptr, P, T> {                 \
    int &pos = s.pos;                                                          \
    sparse_fifo_t &fifo = s.fifo;                                              \
    T r;                                                                       \
    __builtin_aie4_fifo_ld_pop_##SIZE((typename __fifo_ptr<Ptr>::void_ref)p,   \
                                      fifo, pos, ##__VA_ARGS__);               \
    return r;                                                                  \
  }                                                                            \
  template <typename Ptr>                                                      \
  INTRINSIC(auto)                                                              \
  fifo_ld_pop_1d_byte(Ptr &p, fifo_state_t &s, int off)                        \
      ->__fifo_if<Ptr, P, T> {                                                 \
    int &pos = s.pos;                                                          \
    sparse_fifo_t &fifo = s.fifo;                                              \
    T r;                                                                       \
    __builtin_aie4_fifo_ld_pop_1d_##SIZE(                                      \
        (typename __fifo_ptr<Ptr>::void_ref)p, fifo, pos, off, ##__VA_ARGS__); \
    return r;                                                                  \
  }                                                                            \
  template <typename Ptr>                                                      \
  INTRINSIC(auto)                                                              \
  fifo_ld_pop_2d_byte(Ptr &p, fifo_state_t &s, int off, int size1,             \
                      addr_t &count1, int inc1)                                \
      ->__fifo_if<Ptr, P, T> {                                                 \
    int &pos = s.pos;                                                          \
    sparse_fifo_t &fifo = s.fifo;                                              \
    T r;                                                                       \
    __builtin_aie4_fifo_ld_pop_2d_##SIZE(                                      \
        (typename __fifo_ptr<Ptr>::void_ref)p, fifo, pos, off, size1, count1,  \
        inc1, ##__VA_ARGS__);                                                  \
    return r;                                                                  \
  }                                                                            \
  template <typename Ptr>                                                      \
  INTRINSIC(auto)                                                              \
  fifo_ld_pop_3d_byte(Ptr &p, fifo_state_t &s, int off, int size1,             \
                      addr_t &count1, int inc1, int size2, addr_t &count2,     \
                      int inc2)                                                \
      ->__fifo_if<Ptr, P, T> {                                                 \
    int &pos = s.pos;                                                          \
    sparse_fifo_t &fifo = s.fifo;                                              \
    T r;                                                                       \
    __builtin_aie4_fifo_ld_pop_3d_##SIZE(                                      \
        (typename __fifo_ptr<Ptr>::void_ref)p, fifo, pos, off, size1, count1,  \
        inc1, size2, count2, inc2, ##__VA_ARGS__);                             \
    return r;                                                                  \
  }

#ifdef ME_HAS_MX_OCP
_FIFO(v128mxint8_ebs32, v128mxint8_ebs32_unaligned, , MXINT8_1152,
      UNPACK_OUT_V128MXINT8(r))
_FIFO(v128mxint8_ebs16, v128mxint8_ebs16_unaligned, , MXINT8_EBS8_1152,
      UNPACK_OUT_V128MXINT8(r))
_FIFO(v128mxint8_ebs8, v128mxint8_ebs8_unaligned, , MXINT8_EBS8_1152,
      UNPACK_OUT_V128MXINT8(r))
_FIFO(v128mxfp8, v128mxfp8_unaligned, , MXFP8_1056, UNPACK_OUT_V128MXFP(r))
_FIFO(v128mxfp8, v128mxfp6_unaligned, v128mxfp6_, MXFP6_800,
      UNPACK_OUT_V128MXFP(r))
_FIFO(v128mxfp8, v128mxfp4_unaligned, v128mxfp4_, MXFP4_544,
      UNPACK_OUT_V128MXFP(r))
_FIFOS(v128mxint8, , MXINT8_1152, UNPACK_OUT_V128MXINT8(r))
_FIFOS(v128bfp16, , MXINT8_EBS8_1152, UNPACK_OUT_V128MXINT8(r))
#endif

#ifdef ME_HAS_MX6
_FIFO(v256mx6, v256mx6_unaligned, , MX6_1536, UNPACK_OUT_V256MX6(r))
_FIFO(v256mx6b, v256mx6b_unaligned, , MX6_1536, UNPACK_OUT_V256MX6(r))
#endif

#undef _FIFO
#undef _FIFO2
#undef _FIFOS
#undef _FIFO_BASIC

INTRINSIC(void) fifo_ld_reset_ss_512b(int idx_ss, fifo_state_t &s) {
  s.pos = 0 << 9;
  int &pos = s.pos;
  sparse_fifo_t &fifo = s.fifo;
  int tmp = s.words;
  int &words = tmp;
  __builtin_aie4_fifo_fill_ss(idx_ss, fifo, pos, words);
  s.words = words;
}

INTRINSIC(void) fifo_ld_reset_ss_512b_rsrca(int idx_ss, fifo_state_t &s) {
  fifo_ld_reset_ss_512b(idx_ss, s);
}

INTRINSIC(void) fifo_ld_reset_ss_512b_rsrcb(int idx_ss, fifo_state_t &s) {
  fifo_ld_reset_ss_512b(idx_ss, s);
}

INTRINSIC(void) fifo_ld_reset_ss_1k(int idx_ss, fifo_state_t &s) {
  s.pos = 2 << 9;
  int &pos = s.pos;
  sparse_fifo_t &fifo = s.fifo;
  int tmp = s.words;
  int &words = tmp;
  __builtin_aie4_fifo_fill_ss(idx_ss, fifo, pos, words);
  s.words = words;
}

INTRINSIC(void) fifo_ld_reset_ss_1k_rsrca(int idx_ss, fifo_state_t &s) {
  fifo_ld_reset_ss_1k(idx_ss, s);
}

INTRINSIC(void) fifo_ld_reset_ss_1k_rsrcb(int idx_ss, fifo_state_t &s) {
  fifo_ld_reset_ss_1k(idx_ss, s);
}
INTRINSIC(void) fifo_ld_fill_ss(int idx_ss, fifo_state_t &s) {
  int &pos = s.pos;
  sparse_fifo_t &fifo = s.fifo;
  int tmp = s.words;
  int &words = tmp;
  __builtin_aie4_fifo_fill_ss(idx_ss, fifo, pos, words);
  s.words = words;
}

INTRINSIC(void) fifo_ld_fill_ss_rsrca(int idx_ss, fifo_state_t &s) {
  fifo_ld_fill_ss(idx_ss, s);
}

INTRINSIC(void) fifo_ld_fill_ss_rsrcb(int idx_ss, fifo_state_t &s) {
  fifo_ld_fill_ss(idx_ss, s);
}
// Stream POP + Unpack (v128int1 -> v128int8 (8x), v128int2 -> v128int8 (4x),
// v256int1 -> v256int4 (4x))
#define _FIFO_UNPACK(RET, T, UNPACK, SIGN, MODE)                               \
  INTRINSIC(RET)                                                               \
  fifo_ld_pop_ss_unpack_##T##_to_##RET(int idx_ss, fifo_state_t &s) {          \
    int &pos = s.pos;                                                          \
    sparse_fifo_t &fifo = s.fifo;                                              \
    int tmp = s.words;                                                         \
    int &words = tmp;                                                          \
    RET r = __builtin_aie4_fifo_ld_pop_ss_unpack_##UNPACK(idx_ss, SIGN, fifo,  \
                                                          pos, words);         \
    s.words = words;                                                           \
    return r;                                                                  \
  }                                                                            \
  INTRINSIC(RET)                                                               \
  fifo_ld_pop_ss_rsrca_unpack_##T##_to_##RET(int idx_ss, fifo_state_t &s) {    \
    return fifo_ld_pop_ss_unpack_##T##_to_##RET(idx_ss, s);                    \
  }                                                                            \
  INTRINSIC(RET)                                                               \
  fifo_ld_pop_ss_rsrcb_unpack_##T##_to_##RET(int idx_ss, fifo_state_t &s) {    \
    return fifo_ld_pop_ss_unpack_##T##_to_##RET(idx_ss, s);                    \
  }                                                                            \
  INTRINSIC(RET)                                                               \
  fifo_ld_pop_ss_unpack_##T##_to_##RET(int idx_ss, fifo_state_t &s,            \
                                       int sign) {                             \
    int &pos = s.pos;                                                          \
    sparse_fifo_t &fifo = s.fifo;                                              \
    int tmp = s.words;                                                         \
    int &words = tmp;                                                          \
    RET r = __builtin_aie4_fifo_ld_pop_ss_unpack_##UNPACK(idx_ss, sign, fifo,  \
                                                          pos, words);         \
    s.words = words;                                                           \
    return r;                                                                  \
  }                                                                            \
  INTRINSIC(RET)                                                               \
  fifo_ld_pop_ss_rsrca_unpack_##T##_to_##RET(int idx_ss, fifo_state_t &s,      \
                                             int sign) {                       \
    return fifo_ld_pop_ss_unpack_##T##_to_##RET(idx_ss, s, sign);              \
  }                                                                            \
  INTRINSIC(RET)                                                               \
  fifo_ld_pop_ss_rsrcb_unpack_##T##_to_##RET(int idx_ss, fifo_state_t &s,      \
                                             int sign) {                       \
    return fifo_ld_pop_ss_unpack_##T##_to_##RET(idx_ss, s, sign);              \
  }                                                                            \
  INTRINSIC(void)                                                              \
  fifo_ld_pop_ss_unpack_##T##_to_##RET##_staging(int idx_ss, fifo_state_t &s,  \
                                                 uint5_t idx) {                \
    int &pos = s.pos;                                                          \
    sparse_fifo_t &fifo = s.fifo;                                              \
    int tmp = s.words;                                                         \
    int &words = tmp;                                                          \
    RET z = __builtin_aie4_fifo_ld_pop_ss_unpack_##UNPACK(idx_ss, SIGN, fifo,  \
                                                          pos, words);         \
    s.words = words;                                                           \
    insert_staging(z, idx, (uint2_t)MODE);                                     \
  }                                                                            \
  INTRINSIC(void)                                                              \
  fifo_ld_pop_ss_rsrca_unpack_##T##_to_##RET##_staging(                        \
      int idx_ss, fifo_state_t &s, uint5_t idx) {                              \
    fifo_ld_pop_ss_unpack_##T##_to_##RET##_staging(idx_ss, s, idx);            \
  }                                                                            \
  INTRINSIC(void)                                                              \
  fifo_ld_pop_ss_rsrcb_unpack_##T##_to_##RET##_staging(                        \
      int idx_ss, fifo_state_t &s, uint5_t idx) {                              \
    fifo_ld_pop_ss_unpack_##T##_to_##RET##_staging(idx_ss, s, idx);            \
  }                                                                            \
  INTRINSIC(void)                                                              \
  fifo_ld_pop_ss_unpack_##T##_to_##RET##_staging(int idx_ss, fifo_state_t &s,  \
                                                 uint5_t idx, uint2_t mode) {  \
    int &pos = s.pos;                                                          \
    sparse_fifo_t &fifo = s.fifo;                                              \
    int tmp = s.words;                                                         \
    int &words = tmp;                                                          \
    RET z = __builtin_aie4_fifo_ld_pop_ss_unpack_##UNPACK(idx_ss, SIGN, fifo,  \
                                                          pos, words);         \
    s.words = words;                                                           \
    insert_staging(z, idx, (uint2_t)mode);                                     \
  }                                                                            \
  INTRINSIC(void)                                                              \
  fifo_ld_pop_ss_rsrca_unpack_##T##_to_##RET##_staging(                        \
      int idx_ss, fifo_state_t &s, uint5_t idx, uint2_t mode) {                \
    fifo_ld_pop_ss_unpack_##T##_to_##RET##_staging(idx_ss, s, idx, mode);      \
  }                                                                            \
  INTRINSIC(void)                                                              \
  fifo_ld_pop_ss_rsrcb_unpack_##T##_to_##RET##_staging(                        \
      int idx_ss, fifo_state_t &s, uint5_t idx, uint2_t mode) {                \
    fifo_ld_pop_ss_unpack_##T##_to_##RET##_staging(idx_ss, s, idx, mode);      \
  }

_FIFO_UNPACK(v256int4, v256int1, 4x, __SIGN_SIGNED, MMAC_INT4)
_FIFO_UNPACK(v256uint4, v256uint1, 4x, __SIGN_UNSIGNED, MMAC_UINT4)
_FIFO_UNPACK(v128int8, v128int2, 4x, __SIGN_SIGNED, MMAC_INT8)
_FIFO_UNPACK(v128uint8, v128uint2, 4x, __SIGN_UNSIGNED, MMAC_UINT8)
_FIFO_UNPACK(v128int8, v128int1, 8x, __SIGN_SIGNED, MMAC_INT8)
_FIFO_UNPACK(v128uint8, v128uint1, 8x, __SIGN_UNSIGNED, MMAC_UINT8)

#define _FIFO2(T, P, SIZE, ...)                                                \
  template <typename Ptr>                                                      \
  INTRINSIC(auto)                                                              \
  fifo_st_reset(Ptr &p, T v, fifo_state_t &s)->__fifo_if<Ptr, P, void> {       \
    s.pos = 0;                                                                 \
    sparse_fifo_t &fifo = s.fifo;                                              \
    __builtin_aie4_fifo_st_push_##SIZE((typename __fifo_ptr<Ptr>::void_ref)p,  \
                                       ##__VA_ARGS__, fifo, s.pos);            \
  }                                                                            \
  template <typename Ptr>                                                      \
  INTRINSIC(auto)                                                              \
  fifo_st_push(Ptr &p, T v, fifo_state_t &s)->__fifo_if<Ptr, P, void> {        \
    int &pos = s.pos;                                                          \
    sparse_fifo_t &fifo = s.fifo;                                              \
    __builtin_aie4_fifo_st_push_##SIZE((typename __fifo_ptr<Ptr>::void_ref)p,  \
                                       ##__VA_ARGS__, fifo, pos);              \
  }                                                                            \
  template <typename Ptr>                                                      \
  INTRINSIC(auto)                                                              \
  fifo_st_flush(Ptr &p, fifo_state_t &s)->__fifo_if<Ptr, P, void> {            \
    int &pos = s.pos;                                                          \
    sparse_fifo_t &fifo = s.fifo;                                              \
    __builtin_aie4_fifo_st_flush((typename __fifo_ptr<Ptr>::void_ref)p, fifo,  \
                                 pos);                                         \
  }                                                                            \
  template <typename Ptr>                                                      \
  INTRINSIC(auto)                                                              \
  fifo_st_flush_1d_byte(Ptr &p, fifo_state_t &s, int off)                      \
      ->__fifo_if<Ptr, P, void> {                                              \
    int &pos = s.pos;                                                          \
    sparse_fifo_t &fifo = s.fifo;                                              \
    __builtin_aie4_fifo_st_flush_1d_byte(                                      \
        (typename __fifo_ptr<Ptr>::void_ref)p, fifo, pos, off);                \
  }                                                                            \
  template <typename Ptr>                                                      \
  INTRINSIC(auto)                                                              \
  fifo_st_flush_2d_byte(Ptr &p, fifo_state_t &s, int off, int size1,           \
                        addr_t &count1, int inc1)                              \
      ->__fifo_if<Ptr, P, void> {                                              \
    int &pos = s.pos;                                                          \
    sparse_fifo_t &fifo = s.fifo;                                              \
    __builtin_aie4_fifo_st_flush_2d_byte(                                      \
        (typename __fifo_ptr<Ptr>::void_ref)p, fifo, pos, off, size1, count1,  \
        inc1);                                                                 \
  }                                                                            \
  template <typename Ptr>                                                      \
  INTRINSIC(auto)                                                              \
  fifo_st_flush_3d_byte(Ptr &p, fifo_state_t &s, int off, int size1,           \
                        addr_t &count1, int inc1, int size2, addr_t &count2,   \
                        int inc2)                                              \
      ->__fifo_if<Ptr, P, void> {                                              \
    int &pos = s.pos;                                                          \
    sparse_fifo_t &fifo = s.fifo;                                              \
    __builtin_aie4_fifo_st_flush_3d_byte(                                      \
        (typename __fifo_ptr<Ptr>::void_ref)p, fifo, pos, off, size1, count1,  \
        inc1, size2, count2, inc2);                                            \
  }                                                                            \
  template <typename Ptr>                                                      \
  INTRINSIC(auto)                                                              \
  fifo_st_flush_bare(Ptr &p, fifo_state_t &s)->__fifo_if<Ptr, P, void> {       \
    int &pos = s.pos;                                                          \
    sparse_fifo_t &fifo = s.fifo;                                              \
    __builtin_aie4_fifo_st_flush((typename __fifo_ptr<Ptr>::void_ref)p, fifo,  \
                                 pos);                                         \
  }                                                                            \
  template <typename Ptr>                                                      \
  INTRINSIC(auto)                                                              \
  fifo_st_flush_bare_1d_byte(Ptr &p, fifo_state_t &s, int off)                 \
      ->__fifo_if<Ptr, P, void> {                                              \
    int &pos = s.pos;                                                          \
    sparse_fifo_t &fifo = s.fifo;                                              \
    __builtin_aie4_fifo_st_flush_1d_byte(                                      \
        (typename __fifo_ptr<Ptr>::void_ref)p, fifo, pos, off);                \
  }                                                                            \
  template <typename Ptr>                                                      \
  INTRINSIC(auto)                                                              \
  fifo_st_flush_bare_2d_byte(Ptr &p, fifo_state_t &s, int off, int size1,      \
                             addr_t &count1, int inc1)                         \
      ->__fifo_if<Ptr, P, void> {                                              \
    int &pos = s.pos;                                                          \
    sparse_fifo_t &fifo = s.fifo;                                              \
    __builtin_aie4_fifo_st_flush_2d_byte(                                      \
        (typename __fifo_ptr<Ptr>::void_ref)p, fifo, pos, off, size1, count1,  \
        inc1);                                                                 \
  }                                                                            \
  template <typename Ptr>                                                      \
  INTRINSIC(auto)                                                              \
  fifo_st_flush_bare_3d_byte(Ptr &p, fifo_state_t &s, int off, int size1,      \
                             addr_t &count1, int inc1, int size2,              \
                             addr_t &count2, int inc2)                         \
      ->__fifo_if<Ptr, P, void> {                                              \
    int &pos = s.pos;                                                          \
    sparse_fifo_t &fifo = s.fifo;                                              \
    __builtin_aie4_fifo_st_flush_3d_byte(                                      \
        (typename __fifo_ptr<Ptr>::void_ref)p, fifo, pos, off, size1, count1,  \
        inc1, size2, count2, inc2);                                            \
  }                                                                            \
  template <typename Ptr>                                                      \
  INTRINSIC(auto)                                                              \
  fifo_st_flush_conv(Ptr &p, fifo_state_t &s)->__fifo_if<Ptr, P, void> {       \
    int &pos = s.pos;                                                          \
    sparse_fifo_t &fifo = s.fifo;                                              \
    __builtin_aie4_fifo_st_flush_conv((typename __fifo_ptr<Ptr>::void_ref)p,   \
                                      fifo, pos);                              \
  }                                                                            \
  template <typename Ptr>                                                      \
  INTRINSIC(auto)                                                              \
  fifo_st_flush_conv_1d_byte(Ptr &p, fifo_state_t &s, int off)                 \
      ->__fifo_if<Ptr, P, void> {                                              \
    int &pos = s.pos;                                                          \
    sparse_fifo_t &fifo = s.fifo;                                              \
    __builtin_aie4_fifo_st_flush_conv_1d_byte(                                 \
        (typename __fifo_ptr<Ptr>::void_ref)p, fifo, pos, off);                \
  }                                                                            \
  template <typename Ptr>                                                      \
  INTRINSIC(auto)                                                              \
  fifo_st_flush_conv_2d_byte(Ptr &p, fifo_state_t &s, int off, int size1,      \
                             addr_t &count1, int inc1)                         \
      ->__fifo_if<Ptr, P, void> {                                              \
    int &pos = s.pos;                                                          \
    sparse_fifo_t &fifo = s.fifo;                                              \
    __builtin_aie4_fifo_st_flush_conv_2d_byte(                                 \
        (typename __fifo_ptr<Ptr>::void_ref)p, fifo, pos, off, size1, count1,  \
        inc1);                                                                 \
  }                                                                            \
  template <typename Ptr>                                                      \
  INTRINSIC(auto)                                                              \
  fifo_st_flush_conv_3d_byte(Ptr &p, fifo_state_t &s, int off, int size1,      \
                             addr_t &count1, int inc1, int size2,              \
                             addr_t &count2, int inc2)                         \
      ->__fifo_if<Ptr, P, void> {                                              \
    int &pos = s.pos;                                                          \
    sparse_fifo_t &fifo = s.fifo;                                              \
    __builtin_aie4_fifo_st_flush_conv_3d_byte(                                 \
        (typename __fifo_ptr<Ptr>::void_ref)p, fifo, pos, off, size1, count1,  \
        inc1, size2, count2, inc2);                                            \
  }

#define _FIFO(a, b, SIZE, ...) _FIFO2(a, b, SIZE, ##__VA_ARGS__)

INTRINSIC(void) fifo_st_reset(fifo_state_t &s) { s.pos = 0; }

_FIFO(v256int4, v256int4_unaligned, 1024, v)
_FIFO(v256uint4, v256uint4_unaligned, 1024, v)
_FIFO(v128int8, v128int8_unaligned, 1024, v)
_FIFO(v128uint8, v128uint8_unaligned, 1024, v)
_FIFO(v64int16, v64int16_unaligned, 1024, v)
_FIFO(v64uint16, v64uint16_unaligned, 1024, v)
_FIFO(v32int32, v32int32_unaligned, 1024, v)
_FIFO(v32uint32, v32uint32_unaligned, 1024, v)
_FIFO(v128float8, v128float8_unaligned, 1024, v.data)
_FIFO(v64bfloat16, v64bfloat16_unaligned, 1024, v)

_FIFO(v128int4, v128int4_unaligned, 512, v)
_FIFO(v128uint4, v128uint4_unaligned, 512, v)
_FIFO(v64int8, v64int8_unaligned, 512, v)
_FIFO(v64uint8, v64uint8_unaligned, 512, v)
_FIFO(v32int16, v32int16_unaligned, 512, v)
_FIFO(v32uint16, v32uint16_unaligned, 512, v)
_FIFO(v16int32, v16int32_unaligned, 512, v)
_FIFO(v16uint32, v16uint32_unaligned, 512, v)
_FIFO(v64float8, v64float8_unaligned, 512, v.data)
_FIFO(v32bfloat16, v32bfloat16_unaligned, 512, v)
_FIFO(v512int1, v512int1_unaligned, 512, v.data)
_FIFO(v512uint1, v512uint1_unaligned, 512, v.data)
_FIFO(v256int2, v256int2_unaligned, 512, v.data)
_FIFO(v256uint2, v256uint2_unaligned, 512, v.data)

#ifdef ME_HAS_MX6
_FIFO(v64mx6, v64mx6_unaligned, MX6_384, v.mantissaX, v.signXS, v.tileShiftXP,
      v.exponentXEG)
_FIFO(v64mx6b, v64mx6b_unaligned, MX6_384, v.mantissaX, v.signXS, v.tileShiftXP,
      v.exponentXEG)
_FIFO(v32mx6, v32mx6_unaligned, MX6_192, v.mantissaX, v.signXS, v.tileShiftXP,
      v.exponentXEG)
_FIFO(v32mx6b, v32mx6b_unaligned, MX6_192, v.mantissaX, v.signXS, v.tileShiftXP,
      v.exponentXEG)
#endif
#ifdef ME_HAS_MX_OCP
_FIFO(v64mxint8_ebs8, v64mxint8_ebs8_unaligned, MXINT8_576, UNPACK_V64MXINT8(v))
_FIFO(v64mxint8_ebs16, v64mxint8_ebs16_unaligned, MXINT8_576,
      UNPACK_V64MXINT8(v))
_FIFO(v64mxint8_ebs32, v64mxint8_ebs32_unaligned, MXINT8_576,
      UNPACK_V64MXINT8(v))
_FIFO(v64mxfp8, v64mxfp8_unaligned, MXFP8_528, UNPACK_V64MXFP(v))
_FIFO(v32mxint8_ebs32, v32mxint8_ebs32_unaligned, MXINT8_288,
      UNPACK_V32MXINT8(v))
_FIFO(v32mxint8_ebs16, v32mxint8_ebs16_unaligned, MXINT8_288,
      UNPACK_V32MXINT8(v))
_FIFO(v32mxint8_ebs8, v32mxint8_ebs8_unaligned, MXINT8_288, UNPACK_V32MXINT8(v))
_FIFO(v32mxfp8, v32mxfp8_unaligned, MXFP8_264, UNPACK_V32MXFP(v))
_FIFO(v64mxfp6, v64mxfp6_unaligned, MXFP6_400, UNPACK_V64MXFP(v))
_FIFO(v32mxfp6, v32mxfp6_unaligned, MXFP6_200, UNPACK_V32MXFP(v))
_FIFO(v64mxfp4, v64mxfp4_unaligned, MXFP4_272, UNPACK_V64MXFP(v))
_FIFO(v32mxfp4, v32mxfp4_unaligned, MXFP4_136, UNPACK_V32MXFP(v))
_FIFO(v32float6, v32float6_unaligned, FP6_192, v.data)
_FIFO(v64float6, v64float6_unaligned, FP6_384, v.data)
#endif

#undef _FIFO2
#ifdef __AIE4_DEPRECATED_INTRINSICS
#define _FIFO2(T, P, SIZE, ...)                                                \
  template <typename Ptr>                                                      \
  [[deprecated("Use pointer with '_unaligned' suffix.")]] INTRINSIC(auto)      \
      fifo_st_reset(Ptr &p, T v, fifo_state_t &s)                              \
          ->__fifo_if<Ptr, P, void> {                                          \
    s.pos = 0;                                                                 \
    sparse_fifo_t &fifo = s.fifo;                                              \
    __builtin_aie4_fifo_st_push_##SIZE((typename __fifo_ptr<Ptr>::void_ref)p,  \
                                       ##__VA_ARGS__, fifo, s.pos);            \
  }                                                                            \
  template <typename Ptr>                                                      \
  [[deprecated("Use pointer with '_unaligned' suffix.")]] INTRINSIC(auto)      \
      fifo_st_push(Ptr &p, T v, fifo_state_t &s)                               \
          ->__fifo_if<Ptr, P, void> {                                          \
    int &pos = s.pos;                                                          \
    sparse_fifo_t &fifo = s.fifo;                                              \
    __builtin_aie4_fifo_st_push_##SIZE((typename __fifo_ptr<Ptr>::void_ref)p,  \
                                       ##__VA_ARGS__, fifo, pos);              \
  }                                                                            \
  template <typename Ptr>                                                      \
  [[deprecated("Use pointer with '_unaligned' suffix.")]] INTRINSIC(auto)      \
      fifo_st_flush(Ptr &p, fifo_state_t &s)                                   \
          ->__fifo_if<Ptr, P, void> {                                          \
    int &pos = s.pos;                                                          \
    sparse_fifo_t &fifo = s.fifo;                                              \
    __builtin_aie4_fifo_st_flush((typename __fifo_ptr<Ptr>::void_ref)p, fifo,  \
                                 pos);                                         \
  }                                                                            \
  template <typename Ptr>                                                      \
  [[deprecated("Use pointer with '_unaligned' suffix.")]] INTRINSIC(auto)      \
      fifo_st_flush_1d_byte(Ptr &p, fifo_state_t &s, int off)                  \
          ->__fifo_if<Ptr, P, void> {                                          \
    int &pos = s.pos;                                                          \
    sparse_fifo_t &fifo = s.fifo;                                              \
    __builtin_aie4_fifo_st_flush_1d_byte(                                      \
        (typename __fifo_ptr<Ptr>::void_ref)p, fifo, pos, off);                \
  }                                                                            \
  template <typename Ptr>                                                      \
  [[deprecated("Use pointer with '_unaligned' suffix.")]] INTRINSIC(auto)      \
      fifo_st_flush_2d_byte(Ptr &p, fifo_state_t &s, int off, int size1,       \
                            addr_t &count1, int inc1)                          \
          ->__fifo_if<Ptr, P, void> {                                          \
    int &pos = s.pos;                                                          \
    sparse_fifo_t &fifo = s.fifo;                                              \
    __builtin_aie4_fifo_st_flush_2d_byte(                                      \
        (typename __fifo_ptr<Ptr>::void_ref)p, fifo, pos, off, size1, count1,  \
        inc1);                                                                 \
  }                                                                            \
  template <typename Ptr>                                                      \
  [[deprecated("Use pointer with '_unaligned' suffix.")]] INTRINSIC(auto)      \
      fifo_st_flush_3d_byte(Ptr &p, fifo_state_t &s, int off, int size1,       \
                            addr_t &count1, int inc1, int size2,               \
                            addr_t &count2, int inc2)                          \
          ->__fifo_if<Ptr, P, void> {                                          \
    int &pos = s.pos;                                                          \
    sparse_fifo_t &fifo = s.fifo;                                              \
    __builtin_aie4_fifo_st_flush_3d_byte(                                      \
        (typename __fifo_ptr<Ptr>::void_ref)p, fifo, pos, off, size1, count1,  \
        inc1, size2, count2, inc2);                                            \
  }                                                                            \
  template <typename Ptr>                                                      \
  [[deprecated("Use pointer with '_unaligned' suffix.")]] INTRINSIC(auto)      \
      fifo_st_flush_bare(Ptr &p, fifo_state_t &s)                              \
          ->__fifo_if<Ptr, P, void> {                                          \
    int &pos = s.pos;                                                          \
    sparse_fifo_t &fifo = s.fifo;                                              \
    __builtin_aie4_fifo_st_flush((typename __fifo_ptr<Ptr>::void_ref)p, fifo,  \
                                 pos);                                         \
  }                                                                            \
  template <typename Ptr>                                                      \
  [[deprecated("Use pointer with '_unaligned' suffix.")]] INTRINSIC(auto)      \
      fifo_st_flush_bare_1d_byte(Ptr &p, fifo_state_t &s, int off)             \
          ->__fifo_if<Ptr, P, void> {                                          \
    int &pos = s.pos;                                                          \
    sparse_fifo_t &fifo = s.fifo;                                              \
    __builtin_aie4_fifo_st_flush_1d_byte(                                      \
        (typename __fifo_ptr<Ptr>::void_ref)p, fifo, pos, off);                \
  }                                                                            \
  template <typename Ptr>                                                      \
  [[deprecated("Use pointer with '_unaligned' suffix.")]] INTRINSIC(auto)      \
      fifo_st_flush_bare_2d_byte(Ptr &p, fifo_state_t &s, int off, int size1,  \
                                 addr_t &count1, int inc1)                     \
          ->__fifo_if<Ptr, P, void> {                                          \
    int &pos = s.pos;                                                          \
    sparse_fifo_t &fifo = s.fifo;                                              \
    __builtin_aie4_fifo_st_flush_2d_byte(                                      \
        (typename __fifo_ptr<Ptr>::void_ref)p, fifo, pos, off, size1, count1,  \
        inc1);                                                                 \
  }                                                                            \
  template <typename Ptr>                                                      \
  [[deprecated("Use pointer with '_unaligned' suffix.")]] INTRINSIC(auto)      \
      fifo_st_flush_bare_3d_byte(Ptr &p, fifo_state_t &s, int off, int size1,  \
                                 addr_t &count1, int inc1, int size2,          \
                                 addr_t &count2, int inc2)                     \
          ->__fifo_if<Ptr, P, void> {                                          \
    int &pos = s.pos;                                                          \
    sparse_fifo_t &fifo = s.fifo;                                              \
    __builtin_aie4_fifo_st_flush_3d_byte(                                      \
        (typename __fifo_ptr<Ptr>::void_ref)p, fifo, pos, off, size1, count1,  \
        inc1, size2, count2, inc2);                                            \
  }                                                                            \
  template <typename Ptr>                                                      \
  [[deprecated("Use pointer with '_unaligned' suffix.")]] INTRINSIC(auto)      \
      fifo_st_flush_conv(Ptr &p, fifo_state_t &s)                              \
          ->__fifo_if<Ptr, P, void> {                                          \
    int &pos = s.pos;                                                          \
    sparse_fifo_t &fifo = s.fifo;                                              \
    __builtin_aie4_fifo_st_flush_conv((typename __fifo_ptr<Ptr>::void_ref)p,   \
                                      fifo, pos);                              \
  }                                                                            \
  template <typename Ptr>                                                      \
  [[deprecated("Use pointer with '_unaligned' suffix.")]] INTRINSIC(auto)      \
      fifo_st_flush_conv_1d_byte(Ptr &p, fifo_state_t &s, int off)             \
          ->__fifo_if<Ptr, P, void> {                                          \
    int &pos = s.pos;                                                          \
    sparse_fifo_t &fifo = s.fifo;                                              \
    __builtin_aie4_fifo_st_flush_conv_1d_byte(                                 \
        (typename __fifo_ptr<Ptr>::void_ref)p, fifo, pos, off);                \
  }                                                                            \
  template <typename Ptr>                                                      \
  [[deprecated("Use pointer with '_unaligned' suffix.")]] INTRINSIC(auto)      \
      fifo_st_flush_conv_2d_byte(Ptr &p, fifo_state_t &s, int off, int size1,  \
                                 addr_t &count1, int inc1)                     \
          ->__fifo_if<Ptr, P, void> {                                          \
    int &pos = s.pos;                                                          \
    sparse_fifo_t &fifo = s.fifo;                                              \
    __builtin_aie4_fifo_st_flush_conv_2d_byte(                                 \
        (typename __fifo_ptr<Ptr>::void_ref)p, fifo, pos, off, size1, count1,  \
        inc1);                                                                 \
  }                                                                            \
  template <typename Ptr>                                                      \
  [[deprecated("Use pointer with '_unaligned' suffix.")]] INTRINSIC(auto)      \
      fifo_st_flush_conv_3d_byte(Ptr &p, fifo_state_t &s, int off, int size1,  \
                                 addr_t &count1, int inc1, int size2,          \
                                 addr_t &count2, int inc2)                     \
          ->__fifo_if<Ptr, P, void> {                                          \
    int &pos = s.pos;                                                          \
    sparse_fifo_t &fifo = s.fifo;                                              \
    __builtin_aie4_fifo_st_flush_conv_3d_byte(                                 \
        (typename __fifo_ptr<Ptr>::void_ref)p, fifo, pos, off, size1, count1,  \
        inc1, size2, count2, inc2);                                            \
  }

_FIFO(v256int4, v256int4, 1024, v)
_FIFO(v256uint4, v256uint4, 1024, v)
_FIFO(v128int8, v128int8, 1024, v)
_FIFO(v128uint8, v128uint8, 1024, v)
_FIFO(v64int16, v64int16, 1024, v)
_FIFO(v64uint16, v64uint16, 1024, v)
_FIFO(v32int32, v32int32, 1024, v)
_FIFO(v32uint32, v32uint32, 1024, v)
_FIFO(v128float8, v128float8, 1024, v.data)
_FIFO(v64bfloat16, v64bfloat16, 1024, v)

_FIFO(v128int4, v128int4, 512, v)
_FIFO(v128uint4, v128uint4, 512, v)
_FIFO(v64int8, v64int8, 512, v)
_FIFO(v64uint8, v64uint8, 512, v)
_FIFO(v32int16, v32int16, 512, v)
_FIFO(v32uint16, v32uint16, 512, v)
_FIFO(v16int32, v16int32, 512, v)
_FIFO(v16uint32, v16uint32, 512, v)
_FIFO(v64float8, v64float8, 512, v.data)
_FIFO(v32bfloat16, v32bfloat16, 512, v)
#undef _FIFO2
#endif // __AIE4_DEPRECATED_INTRINSICS
#undef _FIFO

// Unaligned FIFO Stores with conversion
#define FIFO_ST_CONV(T, V)                                                     \
  INTRINSIC(void)                                                              \
  fifo_st_push_conv_##V##T(V##T##_unaligned *&p, V##accfloat v,                \
                           fifo_state_t &s) {                                  \
    fifo_st_push(p, to_##V##T(v), s);                                          \
  }                                                                            \
  INTRINSIC(void)                                                              \
  fifo_st_reset_conv_##V##T(V##T##_unaligned *&p, V##accfloat v,               \
                            fifo_state_t &s) {                                 \
    fifo_st_reset(p, to_##V##T(v), s);                                         \
  }

#ifdef ME_HAS_MX6
FIFO_ST_CONV(mx6, v32);
FIFO_ST_CONV(mx6, v64);
FIFO_ST_CONV(mx6b, v32);
FIFO_ST_CONV(mx6b, v64);
#endif

#ifdef ME_HAS_MX_OCP
FIFO_ST_CONV(mxint8_ebs32, v32);
FIFO_ST_CONV(mxint8_ebs32, v64);
FIFO_ST_CONV(mxint8_ebs16, v32);
FIFO_ST_CONV(mxint8_ebs16, v64);
FIFO_ST_CONV(mxint8_ebs8, v32);
FIFO_ST_CONV(mxint8_ebs8, v64);
FIFO_ST_CONV(mxint8, v32);
FIFO_ST_CONV(mxint8, v64);
FIFO_ST_CONV(bfp16, v32);
FIFO_ST_CONV(bfp16, v64);
FIFO_ST_CONV(mxfp8, v32);
FIFO_ST_CONV(mxfp8, v64);
FIFO_ST_CONV(mxfp6, v32);
FIFO_ST_CONV(mxfp6, v64);
FIFO_ST_CONV(mxfp4, v32);
FIFO_ST_CONV(mxfp4, v64);
#endif

#define FIFO_ST_CONV_FLOAT(T, V)                                               \
  INTRINSIC(void)                                                              \
  fifo_st_push_conv_##V##T(V##T##_unaligned *&p, V##accfloat v,                \
                           fifo_state_t &s) {                                  \
    fifo_st_push(p, to_##V##T(v), s);                                          \
  }                                                                            \
  INTRINSIC(void)                                                              \
  fifo_st_reset_conv_##V##T(V##T##_unaligned *&p, V##accfloat v,               \
                            fifo_state_t &s) {                                 \
    fifo_st_reset(p, to_##V##T(v), s);                                         \
  }                                                                            \
  INTRINSIC(void)                                                              \
  fifo_st_push_conv_##V##T(V##T##_unaligned *&p, V##accfloat v, uint6_t shft,  \
                           fifo_state_t &s) {                                  \
    fifo_st_push(p, to_##V##T(v, shft), s);                                    \
  }                                                                            \
  INTRINSIC(void)                                                              \
  fifo_st_reset_conv_##V##T(V##T##_unaligned *&p, V##accfloat v, uint6_t shft, \
                            fifo_state_t &s) {                                 \
    fifo_st_reset(p, to_##V##T(v, shft), s);                                   \
  }

#ifdef ME_HAS_FP6_FP4
FIFO_ST_CONV_FLOAT(float6, v32);
FIFO_ST_CONV_FLOAT(float6, v64);
#endif

INTRINSIC(void) insert_staging(v64bfloat16 a, uint5_t i, int mode) {
  __builtin_aie4_insert_staging_bf16_I1024(a, i, mode);
}

#define FIFO_LD_Z_RES(TA, TB, MODE)                                            \
  template <typename Ptr>                                                      \
  INTRINSIC(auto)                                                              \
  fifo_ld_pop_staging(Ptr &pC, fifo_state_t &s, unsigned int idx)              \
      ->__fifo_if<Ptr, TB##_unaligned, void> {                                 \
    TA z = fifo_ld_pop(pC, s);                                                 \
    insert_staging(z, idx, (uint2_t)MODE);                                     \
  }                                                                            \
  template <typename Ptr>                                                      \
  INTRINSIC(auto)                                                              \
  fifo_ld_pop_1d_byte_staging(Ptr &pC, fifo_state_t &s, int off,               \
                              unsigned int idx)                                \
      ->__fifo_if<Ptr, TB##_unaligned, void> {                                 \
    TA z = fifo_ld_pop_1d_byte(pC, s, off);                                    \
    insert_staging(z, idx, (uint2_t)MODE);                                     \
  }                                                                            \
  template <typename Ptr>                                                      \
  INTRINSIC(auto)                                                              \
  fifo_ld_pop_2d_byte_staging(Ptr &pC, fifo_state_t &s, int off, int size1,    \
                              addr_t &count1, int inc1, unsigned int idx)      \
      ->__fifo_if<Ptr, TB##_unaligned, void> {                                 \
    TA z = fifo_ld_pop_2d_byte(pC, s, off, size1, count1, inc1);               \
    insert_staging(z, idx, (uint2_t)MODE);                                     \
  }                                                                            \
  template <typename Ptr>                                                      \
  INTRINSIC(auto)                                                              \
  fifo_ld_pop_3d_byte_staging(Ptr &pC, fifo_state_t &s, int off, int size1,    \
                              addr_t &count1, int inc1, int size2,             \
                              addr_t &count2, int inc2, unsigned int idx)      \
      ->__fifo_if<Ptr, TB##_unaligned, void> {                                 \
    TA z = fifo_ld_pop_3d_byte(pC, s, off, size1, count1, inc1, size2, count2, \
                               inc2);                                          \
    insert_staging(z, idx, (uint2_t)MODE);                                     \
  }

#define FIFO_LD_Z_2_RES(TA, TB, TC, MODE)                                      \
  template <typename Ptr>                                                      \
  INTRINSIC(auto)                                                              \
  fifo_ld_pop_staging(Ptr &pC, fifo_state_t &s, unsigned int idx)              \
      ->__fifo_if<Ptr, TB, void> {                                             \
    typename __fifo_ptr<Ptr>::template rebind<TC> pD =                         \
        (typename __fifo_ptr<Ptr>::template rebind<TC>)pC;                     \
    TA z = fifo_ld_pop(pD, s);                                                 \
    pC = (Ptr)pD;                                                              \
    insert_staging(z, idx);                                                    \
  }                                                                            \
  template <typename Ptr>                                                      \
  INTRINSIC(auto)                                                              \
  fifo_ld_pop_1d_byte_staging(Ptr &pC, fifo_state_t &s, int off,               \
                              unsigned int idx)                                \
      ->__fifo_if<Ptr, TB, void> {                                             \
    typename __fifo_ptr<Ptr>::template rebind<TC> pD =                         \
        (typename __fifo_ptr<Ptr>::template rebind<TC>)pC;                     \
    TA z = fifo_ld_pop_1d_byte(pD, s, off);                                    \
    pC = (Ptr)pD;                                                              \
    insert_staging(z, idx);                                                    \
  }                                                                            \
  template <typename Ptr>                                                      \
  INTRINSIC(auto)                                                              \
  fifo_ld_pop_2d_byte_staging(Ptr &pC, fifo_state_t &s, int off, int size1,    \
                              addr_t &count1, int inc1, unsigned int idx)      \
      ->__fifo_if<Ptr, TB, void> {                                             \
    typename __fifo_ptr<Ptr>::template rebind<TC> pD =                         \
        (typename __fifo_ptr<Ptr>::template rebind<TC>)pC;                     \
    TA z = fifo_ld_pop_2d_byte(pD, s, off, size1, count1, inc1);               \
    pC = (Ptr)pD;                                                              \
    insert_staging(z, idx);                                                    \
  }                                                                            \
  template <typename Ptr>                                                      \
  INTRINSIC(auto)                                                              \
  fifo_ld_pop_3d_byte_staging(Ptr &pC, fifo_state_t &s, int off, int size1,    \
                              addr_t &count1, int inc1, int size2,             \
                              addr_t &count2, int inc2, unsigned int idx)      \
      ->__fifo_if<Ptr, TB, void> {                                             \
    typename __fifo_ptr<Ptr>::template rebind<TC> pD =                         \
        (typename __fifo_ptr<Ptr>::template rebind<TC>)pC;                     \
    TA z = fifo_ld_pop_3d_byte(pD, s, off, size1, count1, inc1, size2, count2, \
                               inc2);                                          \
    pC = (Ptr)pD;                                                              \
    insert_staging(z, idx);                                                    \
  }

#define FIFO_LD_ZZ(TA, TB, MODE) FIFO_LD_Z_RES(TA, TB, MODE)

#define FIFO_LD_ZZ_2(TA, TB, TC, MODE, ...)                                    \
  FIFO_LD_Z_2_RES(TA, TB, TC, MODE, ##__VA_ARGS__)

FIFO_LD_ZZ(v128int8, v128int8, MMAC_INT8)
FIFO_LD_ZZ(v128uint8, v128uint8, MMAC_UINT8)
FIFO_LD_ZZ(v64bfloat16, v64bfloat16, MMAC_INT8)
#ifdef ME_HAS_I4
FIFO_LD_ZZ(v256int4, v256int4, MMAC_INT4)
FIFO_LD_ZZ(v256uint4, v256uint4, MMAC_UINT4)
#endif
#undef FIFO_LD_Z_RES

#define FIFO_LD_Z_RES(TA, TB, MODE)                                            \
  template <typename Ptr>                                                      \
  INTRINSIC(auto)                                                              \
  fifo_ld_pop_staging(Ptr &pC, fifo_state_t &s, unsigned int idx, int mode)    \
      ->__fifo_if<Ptr, TB##_unaligned, void> {                                 \
    TA z = fifo_ld_pop(pC, s);                                                 \
    insert_staging(z, idx, (uint2_t)mode);                                     \
  }                                                                            \
  template <typename Ptr>                                                      \
  INTRINSIC(auto)                                                              \
  fifo_ld_pop_1d_byte_staging(Ptr &pC, fifo_state_t &s, int off,               \
                              unsigned int idx, int mode)                      \
      ->__fifo_if<Ptr, TB##_unaligned, void> {                                 \
    TA z = fifo_ld_pop_1d_byte(pC, s, off);                                    \
    insert_staging(z, idx, (uint2_t)mode);                                     \
  }                                                                            \
  template <typename Ptr>                                                      \
  INTRINSIC(auto)                                                              \
  fifo_ld_pop_2d_byte_staging(Ptr &pC, fifo_state_t &s, int off, int size1,    \
                              addr_t &count1, int inc1, unsigned int idx,      \
                              int mode)                                        \
      ->__fifo_if<Ptr, TB##_unaligned, void> {                                 \
    TA z = fifo_ld_pop_2d_byte(pC, s, off, size1, count1, inc1);               \
    insert_staging(z, idx, (uint2_t)mode);                                     \
  }                                                                            \
  template <typename Ptr>                                                      \
  INTRINSIC(auto)                                                              \
  fifo_ld_pop_3d_byte_staging(                                                 \
      Ptr &pC, fifo_state_t &s, int off, int size1, addr_t &count1, int inc1,  \
      int size2, addr_t &count2, int inc2, unsigned int idx, int mode)         \
      ->__fifo_if<Ptr, TB##_unaligned, void> {                                 \
    TA z = fifo_ld_pop_3d_byte(pC, s, off, size1, count1, inc1, size2, count2, \
                               inc2);                                          \
    insert_staging(z, idx, (uint2_t)mode);                                     \
  }

FIFO_LD_ZZ(v128int8, v128int8, )
FIFO_LD_ZZ(v128uint8, v128uint8, )
#ifdef ME_HAS_I4
FIFO_LD_ZZ(v256int4, v256int4, )
FIFO_LD_ZZ(v256uint4, v256uint4, )
#endif
#undef FIFO_LD_Z_RES

#define FIFO_LD_Z_RES(TA, TB, MODE)                                            \
  template <typename Ptr>                                                      \
  INTRINSIC(auto)                                                              \
  fifo_ld_pop_staging(Ptr &pC, fifo_state_t &s, unsigned int idx)              \
      ->__fifo_if<Ptr, TB##_unaligned, void> {                                 \
    TA z = fifo_ld_pop(pC, s);                                                 \
    insert_staging(z, idx);                                                    \
  }                                                                            \
  template <typename Ptr>                                                      \
  INTRINSIC(auto)                                                              \
  fifo_ld_pop_1d_byte_staging(Ptr &pC, fifo_state_t &s, int off,               \
                              unsigned int idx)                                \
      ->__fifo_if<Ptr, TB##_unaligned, void> {                                 \
    TA z = fifo_ld_pop_1d_byte(pC, s, off);                                    \
    insert_staging(z, idx);                                                    \
  }                                                                            \
  template <typename Ptr>                                                      \
  INTRINSIC(auto)                                                              \
  fifo_ld_pop_2d_byte_staging(Ptr &pC, fifo_state_t &s, int off, int size1,    \
                              addr_t &count1, int inc1, unsigned int idx)      \
      ->__fifo_if<Ptr, TB##_unaligned, void> {                                 \
    TA z = fifo_ld_pop_2d_byte(pC, s, off, size1, count1, inc1);               \
    insert_staging(z, idx);                                                    \
  }                                                                            \
  template <typename Ptr>                                                      \
  INTRINSIC(auto)                                                              \
  fifo_ld_pop_3d_byte_staging(Ptr &pC, fifo_state_t &s, int off, int size1,    \
                              addr_t &count1, int inc1, int size2,             \
                              addr_t &count2, int inc2, unsigned int idx)      \
      ->__fifo_if<Ptr, TB##_unaligned, void> {                                 \
    TA z = fifo_ld_pop_3d_byte(pC, s, off, size1, count1, inc1, size2, count2, \
                               inc2);                                          \
    insert_staging(z, idx);                                                    \
  }

FIFO_LD_ZZ(v128float8, v128float8, )
#ifdef ME_HAS_FP6_FP4
FIFO_LD_ZZ_2(v128float8_z, v128float6_unaligned, v128float6_z_unaligned, )
#endif
#undef FIFO_LD_Z_2_RES
#define FIFO_LD_Z_2_RES(TA, TB, TC, SIZE, ...)                                 \
  template <typename Ptr>                                                      \
  INTRINSIC(auto)                                                              \
  fifo_ld_pop_staging(Ptr &pC, fifo_state_t &s, unsigned int idx)              \
      ->__fifo_if<Ptr, TB, void> {                                             \
    typename __fifo_ptr<Ptr>::template rebind<TC> pD =                         \
        (typename __fifo_ptr<Ptr>::template rebind<TC>)pC;                     \
    TA z = fifo_ld_pop(pD, s);                                                 \
    pC = (Ptr)pD;                                                              \
    __builtin_aie4_insert_staging_##SIZE(__VA_ARGS__, idx);                    \
  }                                                                            \
  template <typename Ptr>                                                      \
  INTRINSIC(auto)                                                              \
  fifo_ld_pop_1d_byte_staging(Ptr &pC, fifo_state_t &s, int off,               \
                              unsigned int idx)                                \
      ->__fifo_if<Ptr, TB, void> {                                             \
    typename __fifo_ptr<Ptr>::template rebind<TC> pD =                         \
        (typename __fifo_ptr<Ptr>::template rebind<TC>)pC;                     \
    TA z = fifo_ld_pop_1d_byte(pD, s, off);                                    \
    pC = (Ptr)pD;                                                              \
    __builtin_aie4_insert_staging_##SIZE(__VA_ARGS__, idx);                    \
  }                                                                            \
  template <typename Ptr>                                                      \
  INTRINSIC(auto)                                                              \
  fifo_ld_pop_2d_byte_staging(Ptr &pC, fifo_state_t &s, int off, int size1,    \
                              addr_t &count1, int inc1, unsigned int idx)      \
      ->__fifo_if<Ptr, TB, void> {                                             \
    typename __fifo_ptr<Ptr>::template rebind<TC> pD =                         \
        (typename __fifo_ptr<Ptr>::template rebind<TC>)pC;                     \
    TA z = fifo_ld_pop_2d_byte(pD, s, off, size1, count1, inc1);               \
    pC = (Ptr)pD;                                                              \
    __builtin_aie4_insert_staging_##SIZE(__VA_ARGS__, idx);                    \
  }                                                                            \
  template <typename Ptr>                                                      \
  INTRINSIC(auto)                                                              \
  fifo_ld_pop_3d_byte_staging(Ptr &pC, fifo_state_t &s, int off, int size1,    \
                              addr_t &count1, int inc1, int size2,             \
                              addr_t &count2, int inc2, unsigned int idx)      \
      ->__fifo_if<Ptr, TB, void> {                                             \
    typename __fifo_ptr<Ptr>::template rebind<TC> pD =                         \
        (typename __fifo_ptr<Ptr>::template rebind<TC>)pC;                     \
    TA z = fifo_ld_pop_3d_byte(pD, s, off, size1, count1, inc1, size2, count2, \
                               inc2);                                          \
    pC = (Ptr)pD;                                                              \
    __builtin_aie4_insert_staging_##SIZE(__VA_ARGS__, idx);                    \
  }

#ifdef ME_HAS_MX6
FIFO_LD_ZZ_2(v256mx6_z, v256mx6_unaligned, v256mx6_z_unaligned, MX6_1536,
             UNPACK_V256MX6(z))
FIFO_LD_ZZ_2(v256mx6b_z, v256mx6b_unaligned, v256mx6b_z_unaligned, MX6_1536,
             UNPACK_V256MX6(z))
#endif
#ifdef ME_HAS_MX_OCP
FIFO_LD_ZZ_2(v128mxint8_ebs8_z, v128mxint8_ebs8_unaligned,
             v128mxint8_ebs8_z_unaligned, MXINT_1152, UNPACK_V128MXINT8(z))
FIFO_LD_ZZ_2(v128mxint8_ebs16_z, v128mxint8_ebs16_unaligned,
             v128mxint8_ebs16_z_unaligned, MXINT_1152, UNPACK_V128MXINT8(z))
FIFO_LD_ZZ_2(v128mxint8_ebs32_z, v128mxint8_ebs32_unaligned,
             v128mxint8_ebs32_z_unaligned, MXINT_1152, UNPACK_V128MXINT8(z))
FIFO_LD_ZZ_2(v128mxfp8_z, v128mxfp8_unaligned, v128mxfp8_z_unaligned, MXFP_1056,
             UNPACK_V128MXFP(z))
FIFO_LD_ZZ_2(v128mxfp8_z, v128mxfp6_unaligned, v128mxfp6_z_unaligned, MXFP_1056,
             UNPACK_V128MXFP(z))
FIFO_LD_ZZ_2(v128mxfp8_z, v128mxfp4_unaligned, v128mxfp4_z_unaligned, MXFP_1056,
             UNPACK_V128MXFP(z))
#endif

// Streams

#define FIFO_LD_SS_Z(T, CONV, T_NAME, CONV_NAME, MODE)                         \
  INTRINSIC(void)                                                              \
  fifo_ld_pop_ss_##CONV_NAME##to_##T_NAME##_staging(                           \
      int idx_ss, fifo_state_t &s, unsigned int idx) {                         \
    T z = fifo_ld_pop_ss_##CONV##to_##T(idx_ss, s);                            \
    insert_staging(z, idx, (uint2_t)MODE);                                     \
  }                                                                            \
  INTRINSIC(void)                                                              \
  fifo_ld_pop_ss_rsrca_##CONV_NAME##to_##T_NAME##_staging(                     \
      int idx_ss, fifo_state_t &s, unsigned int idx) {                         \
    fifo_ld_pop_ss_##CONV_NAME##to_##T_NAME##_staging(idx_ss, s, idx);         \
  }                                                                            \
  INTRINSIC(void)                                                              \
  fifo_ld_pop_ss_rsrcb_##CONV_NAME##to_##T_NAME##_staging(                     \
      int idx_ss, fifo_state_t &s, unsigned int idx) {                         \
    fifo_ld_pop_ss_##CONV_NAME##to_##T_NAME##_staging(idx_ss, s, idx);         \
  }

FIFO_LD_SS_Z(v128int8, , v128int8, , MMAC_INT8)
FIFO_LD_SS_Z(v128uint8, , v128uint8, , MMAC_UINT8)
FIFO_LD_SS_Z(v64bfloat16, , v64bfloat16, , MMAC_INT8)
#ifdef ME_HAS_I4
FIFO_LD_SS_Z(v256int4, , v256int4, , MMAC_INT4)
FIFO_LD_SS_Z(v256uint4, , v256uint4, , MMAC_UINT4)
#endif
#undef FIFO_LD_SS_Z

#define FIFO_LD_SS_Z(T, CONV, T_NAME, CONV_NAME, MODE)                         \
  INTRINSIC(void)                                                              \
  fifo_ld_pop_ss_##CONV_NAME##to_##T_NAME##_staging(                           \
      int idx_ss, fifo_state_t &s, unsigned int idx, int mode) {               \
    T z = fifo_ld_pop_ss_##CONV##to_##T(idx_ss, s);                            \
    insert_staging(z, idx, (uint2_t)mode);                                     \
  }                                                                            \
  INTRINSIC(void)                                                              \
  fifo_ld_pop_ss_rsrca_##CONV_NAME##to_##T_NAME##_staging(                     \
      int idx_ss, fifo_state_t &s, unsigned int idx, int mode) {               \
    fifo_ld_pop_ss_##CONV_NAME##to_##T_NAME##_staging(idx_ss, s, idx, mode);   \
  }                                                                            \
  INTRINSIC(void)                                                              \
  fifo_ld_pop_ss_rsrcb_##CONV_NAME##to_##T_NAME##_staging(                     \
      int idx_ss, fifo_state_t &s, unsigned int idx, int mode) {               \
    fifo_ld_pop_ss_##CONV_NAME##to_##T_NAME##_staging(idx_ss, s, idx, mode);   \
  }
FIFO_LD_SS_Z(v128int8, , v128int8, , )
FIFO_LD_SS_Z(v128uint8, , v128uint8, , )
#ifdef ME_HAS_I4
FIFO_LD_SS_Z(v256int4, , v256int4, , )
FIFO_LD_SS_Z(v256uint4, , v256uint4, , )
#endif
#undef FIFO_LD_SS_Z

#define FIFO_LD_SS_Z(T, CONV, T_NAME, CONV_NAME, SIZE, ...)                    \
  INTRINSIC(void)                                                              \
  fifo_ld_pop_ss_##CONV_NAME##to_##T_NAME##_staging(                           \
      int idx_ss, fifo_state_t &s, unsigned int idx) {                         \
    T z = fifo_ld_pop_ss_##CONV_NAME##to_##T_NAME(idx_ss, s);                  \
    __builtin_aie4_insert_staging_##SIZE(__VA_ARGS__);                         \
  }                                                                            \
  INTRINSIC(void)                                                              \
  fifo_ld_pop_ss_rsrca_##CONV_NAME##to_##T_NAME##_staging(                     \
      int idx_ss, fifo_state_t &s, unsigned int idx) {                         \
    fifo_ld_pop_ss_##CONV_NAME##to_##T_NAME##_staging(idx_ss, s, idx);         \
  }                                                                            \
  INTRINSIC(void)                                                              \
  fifo_ld_pop_ss_rsrcb_##CONV_NAME##to_##T_NAME##_staging(                     \
      int idx_ss, fifo_state_t &s, unsigned int idx) {                         \
    fifo_ld_pop_ss_##CONV_NAME##to_##T_NAME##_staging(idx_ss, s, idx);         \
  }

FIFO_LD_SS_Z(v128float8, , v128float8, , fp8_I1024, z.data, idx)
#ifdef ME_HAS_FP6_FP4
FIFO_LD_SS_Z(v128float8_z, v128float6_z_, v128float8, v128float6_, fp8_I1024,
             z.data, idx)
#endif
#ifdef ME_HAS_MX6
FIFO_LD_SS_Z(v256mx6_z, , v256mx6, , MX6_1536, UNPACK_V256MX6_IDX(z, idx))
FIFO_LD_SS_Z(v256mx6b_z, , v256mx6b, , MX6_1536, UNPACK_V256MX6_IDX(z, idx))
#endif
#ifdef ME_HAS_MX_OCP
FIFO_LD_SS_Z(v128mxint8_ebs32_z, , v128mxint8_ebs32, , MXINT_1152,
             UNPACK_V128MXINT8_IDX(z, idx))
FIFO_LD_SS_Z(v128mxint8_ebs16_z, , v128mxint8_ebs16, , MXINT_1152,
             UNPACK_V128MXINT8_IDX(z, idx))
FIFO_LD_SS_Z(v128mxint8_ebs8_z, , v128mxint8_ebs8, , MXINT_1152,
             UNPACK_V128MXINT8_IDX(z, idx))
FIFO_LD_SS_Z(v128mxfp8_z, , v128mxfp8, , MXFP_1056, UNPACK_V128MXFP_IDX(z, idx))
FIFO_LD_SS_Z(v128mxfp8_z, v128mxfp6_, v128mxfp8, v128mxfp6_, MXFP_1056,
             UNPACK_V128MXFP_IDX(z, idx))
FIFO_LD_SS_Z(v128mxfp8_z, v128mxfp4_, v128mxfp8, v128mxfp4_, MXFP_1056,
             UNPACK_V128MXFP_IDX(z, idx))
#endif
#undef FIFO_LD_SS_Z
#ifdef __AIE4_DEPRECATED_INTRINSICS
#define FIFO_LD_SS_Z(T, CONV, T_NAME, CONV_NAME, SIZE, ...)                    \
  [[deprecated("Use intrinsic name and application type without "              \
               "'_z'.")]] INTRINSIC(void)                                      \
      fifo_ld_pop_ss_##CONV##to_##T##_staging(int idx_ss, fifo_state_t &s,     \
                                              unsigned int idx) {              \
    T z = fifo_ld_pop_ss_##CONV_NAME##to_##T_NAME(idx_ss, s);                  \
    __builtin_aie4_insert_staging_##SIZE(__VA_ARGS__);                         \
  }                                                                            \
  [[deprecated("Use intrinsic name and application type without "              \
               "'_z'.")]] INTRINSIC(void)                                      \
      fifo_ld_pop_ss_rsrca_##CONV##to_##T##_staging(                           \
          int idx_ss, fifo_state_t &s, unsigned int idx) {                     \
    fifo_ld_pop_ss_##CONV##to_##T##_staging(idx_ss, s, idx);                   \
  }                                                                            \
  [[deprecated("Use intrinsic name and application type without "              \
               "'_z'.")]] INTRINSIC(void)                                      \
      fifo_ld_pop_ss_rsrcb_##CONV##to_##T##_staging(                           \
          int idx_ss, fifo_state_t &s, unsigned int idx) {                     \
    fifo_ld_pop_ss_##CONV##to_##T##_staging(idx_ss, s, idx);                   \
  }

#ifdef ME_HAS_MX6
FIFO_LD_SS_Z(v256mx6_z, , v256mx6, , MX6_1536, UNPACK_V256MX6_IDX(z, idx))
FIFO_LD_SS_Z(v256mx6b_z, , v256mx6b, , MX6_1536, UNPACK_V256MX6_IDX(z, idx))
#endif
#ifdef ME_HAS_FP6_FP4
FIFO_LD_SS_Z(v128float8_z, v128float6_z_, v128float8, v128float6_, fp8_I1024,
             z.data, idx)
#endif
#ifdef ME_HAS_MX_OCP
FIFO_LD_SS_Z(v128mxint8_ebs8_z, , v128mxint8_ebs8, , MXINT_1152,
             UNPACK_V128MXINT8_IDX(z, idx))
FIFO_LD_SS_Z(v128mxint8_ebs16_z, , v128mxint8_ebs16, , MXINT_1152,
             UNPACK_V128MXINT8_IDX(z, idx))
FIFO_LD_SS_Z(v128mxint8_ebs32_z, , v128mxint8_ebs32, , MXINT_1152,
             UNPACK_V128MXINT8_IDX(z, idx))
FIFO_LD_SS_Z(v128mxfp8_z, , v128mxfp8, , MXFP_1056, UNPACK_V128MXFP_IDX(z, idx))
FIFO_LD_SS_Z(v128mxfp8_z, v128mxfp6_z_, v128mxfp8, v128mxfp6_, MXFP_1056,
             UNPACK_V128MXFP_IDX(z, idx))
FIFO_LD_SS_Z(v128mxfp8_z, v128mxfp4_z_, v128mxfp8, v128mxfp4_, MXFP_1056,
             UNPACK_V128MXFP_IDX(z, idx))

[[deprecated("Use intrinsic name without '_z'.")]] INTRINSIC(void)
    fifo_ld_pop_ss_to_v128mxint8_z_staging(int idx_ss, fifo_state_t &s,
                                           unsigned int j) {
  fifo_ld_pop_ss_to_v128mxint8_ebs32_staging(idx_ss, s, j);
}
[[deprecated("Use intrinsic name without '_z'.")]] INTRINSIC(void)
    fifo_ld_pop_ss_rsrca_to_v128mxint8_z_staging(int idx_ss, fifo_state_t &s,
                                                 unsigned int j) {
  fifo_ld_pop_ss_to_v128mxint8_z_staging(idx_ss, s, j);
}
[[deprecated("Use intrinsic name without '_z'.")]] INTRINSIC(void)
    fifo_ld_pop_ss_rsrcb_to_v128mxint8_z_staging(int idx_ss, fifo_state_t &s,
                                                 unsigned int j) {
  fifo_ld_pop_ss_to_v128mxint8_z_staging(idx_ss, s, j);
}
[[deprecated("Use intrinsic name without '_z'.")]] INTRINSIC(void)
    fifo_ld_pop_ss_to_v128bfp16_z_staging(int idx_ss, fifo_state_t &s,
                                          unsigned int j) {
  fifo_ld_pop_ss_to_v128mxint8_ebs8_staging(idx_ss, s, j);
}
[[deprecated("Use intrinsic name without '_z'.")]] INTRINSIC(void)
    fifo_ld_pop_ss_rsrca_to_v128bfp16_z_staging(int idx_ss, fifo_state_t &s,
                                                unsigned int j) {
  fifo_ld_pop_ss_to_v128bfp16_z_staging(idx_ss, s, j);
}
[[deprecated("Use intrinsic name without '_z'.")]] INTRINSIC(void)
    fifo_ld_pop_ss_rsrcb_to_v128bfp16_z_staging(int idx_ss, fifo_state_t &s,
                                                unsigned int j) {
  fifo_ld_pop_ss_to_v128bfp16_z_staging(idx_ss, s, j);
}
#endif // ME_HAS_MX_OCP
#endif // __AIE4_DEPRECATED_INTRINSICS

#endif // AIE4_LDST_H
