//===- aie4_streams.h -----------------------------------------*- C++ -*-===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2025-2026 Advanced Micro Devices, Inc. or its affiliates
//
//===---------------------------------------------------------------------===//

#ifndef __AIE4_STREAMS_H__
#define __AIE4_STREAMS_H__

#define GET_SCD_EN(T, PT)                                                      \
  INTRINSIC(T) get_scd_##T(int en) { return {get_scd_##PT(en)}; }

#define GET_SCD(T)                                                             \
  INTRINSIC(T) get_scd_##T() { return get_scd_##T(1); }

INTRINSIC(v16int32) get_scd_v16int32(int en) {
  return (v16int32)__builtin_aie4_scd_read_vec(en);
}

GET_SCD_EN(v16acc32, v16int32)
GET_SCD_EN(v8acc64, v16int32)
GET_SCD_EN(v16accfloat, v16int32)

[[deprecated("Function 'v16acc32 get_scd(int)' is deprecated. Please use "
             "'v16acc32 get_scd_v16acc32(int)' instead.")]] INTRINSIC(v16acc32)
    get_scd(int en) {
  return get_scd_v16acc32(en);
}
[[deprecated("Function 'v8acc64  getl_scd(int)' is deprecated. Please use "
             "'v8acc64 get_scd_v8acc64(int)' instead.")]] INTRINSIC(v8acc64)
    getl_scd(int en) {
  return get_scd_v8acc64(en);
}
[[deprecated(
    "Function 'v16accfloat getf_scd(int)' is deprecated. Please use "
    "'v16accfloat get_scd_v16accfloat(int)' instead.")]] INTRINSIC(v16accfloat)
    getf_scd(int en) {
  return get_scd_v16accfloat(en);
}

GET_SCD_EN(v512int1, v16int32)
GET_SCD_EN(v512uint1, v16int32)

GET_SCD_EN(v256int2, v16int32)
GET_SCD_EN(v256uint2, v16int32)

GET_SCD_EN(v128int4, v16int32)
GET_SCD_EN(v128uint4, v16int32)

GET_SCD_EN(v64int8, v16int32)
GET_SCD_EN(v64uint8, v16int32)

GET_SCD_EN(v32int16, v16int32)
GET_SCD_EN(v32uint16, v16int32)
GET_SCD_EN(v16uint32, v16int32)

GET_SCD_EN(v32bfloat16, v16int32)
GET_SCD_EN(v16float, v16int32)
GET_SCD_EN(v32float16, v16int32)
#ifdef ME_HAS_FP6_FP4
GET_SCD_EN(v128float4, v16int32)
#endif // ME_HAS_FP6_FP4

GET_SCD(v16acc32)
GET_SCD(v8acc64)
// complex type
// GET_SCD(v4cacc64)
GET_SCD(v16accfloat)

[[deprecated("Function 'v16acc32 get_scd()' is deprecated. Please use "
             "'v16acc32 get_scd_v16acc32()' instead.")]] INTRINSIC(v16acc32)
    get_scd() {
  return get_scd_v16acc32();
}
[[deprecated("Function 'v8acc64  getl_scd()' is deprecated. Please use "
             "'v8acc64 get_scd_v8acc64()' instead.")]] INTRINSIC(v8acc64)
    getl_scd() {
  return get_scd_v8acc64();
}
[[deprecated(
    "Function 'v16accfloat getf_scd()' is deprecated. Please use "
    "'v16accfloat get_scd_v16accfloat()' instead.")]] INTRINSIC(v16accfloat)
    getf_scd() {
  return get_scd_v16accfloat();
}

GET_SCD(v512int1)
GET_SCD(v512uint1)

GET_SCD(v256int2)
GET_SCD(v256uint2)

GET_SCD(v128int4)
GET_SCD(v128uint4)

GET_SCD(v64int8)
GET_SCD(v64uint8)

GET_SCD(v32int16)
GET_SCD(v32uint16)

GET_SCD(v16uint32)

GET_SCD(v32bfloat16)
GET_SCD(v16float)
GET_SCD(v32float16)
#ifdef ME_HAS_FP6_FP4
GET_SCD(v128float4)
#endif // ME_HAS_FP6_FP4

INTRINSIC(v32int32) get_scd_v32int32(int en) {
  v32int32 r;
  r = set_v32int32(0, get_scd_v16int32(en));
  r = insert(r, 1, get_scd_v16int32(en));
  return r;
}

GET_SCD_EN(v32acc32, v32int32)
GET_SCD_EN(v16acc64, v32int32)
GET_SCD_EN(v32accfloat, v32int32)

GET_SCD_EN(v1024int1, v32int32)
GET_SCD_EN(v1024uint1, v32int32)

GET_SCD_EN(v512int2, v32int32)
GET_SCD_EN(v512uint2, v32int32)

GET_SCD_EN(v256int4, v32int32)
GET_SCD_EN(v256uint4, v32int32)

GET_SCD_EN(v128int8, v32int32)
GET_SCD_EN(v128uint8, v32int32)

GET_SCD_EN(v64int16, v32int32)
GET_SCD_EN(v64uint16, v32int32)
GET_SCD_EN(v32uint32, v32int32)

GET_SCD_EN(v64bfloat16, v32int32)
GET_SCD_EN(v32float, v32int32)
GET_SCD_EN(v64float16, v32int32)
#ifdef ME_HAS_FP6_FP4
GET_SCD_EN(v256float4, v32int32)
#endif // ME_HAS_FP6_FP4

GET_SCD(v32acc32)
GET_SCD(v16acc64)
GET_SCD(v32accfloat)

GET_SCD(v1024int1)
GET_SCD(v1024uint1)

GET_SCD(v512int2)
GET_SCD(v512uint2)

GET_SCD(v256int4)
GET_SCD(v256uint4)

GET_SCD(v128int8)
GET_SCD(v128uint8)

GET_SCD(v64int16)
GET_SCD(v64uint16)

GET_SCD(v32uint32)

GET_SCD(v64bfloat16)
GET_SCD(v32float)
GET_SCD(v64float16)
#ifdef ME_HAS_FP6_FP4
GET_SCD(v256float4)
#endif // ME_HAS_FP6_FP4

INTRINSIC(v64acc32) get_scd_v64acc32(int en) {
  v64acc32 r;
  r = set_v64acc32(0, get_scd_v16acc32(en));
  r = insert(r, 1, get_scd_v16acc32(en));
  r = insert(r, 2, get_scd_v16acc32(en));
  r = insert(r, 3, get_scd_v16acc32(en));
  return r;
}

GET_SCD_EN(v32acc64, v64acc32)
GET_SCD_EN(v64accfloat, v64acc32)

GET_SCD(v64acc32)
GET_SCD(v32acc64)
GET_SCD(v64accfloat)

#undef GET_SCD
#undef GET_SCD_EN

// MCD
#define PUT_MCD_EN(T, CST)                                                     \
  INTRINSIC(void) put_mcd(T a, int en) {                                       \
    put_mcd(*reinterpret_cast<CST *>(&a), en);                                 \
  }

#define PUT_MCD(T)                                                             \
  INTRINSIC(void) put_mcd(T a) { put_mcd(a, 1); }

INTRINSIC(void) put_mcd(v16int32 a, int en) {
  __builtin_aie4_mcd_write_vec(a, en);
}

PUT_MCD_EN(v16acc32, v16int32)
PUT_MCD_EN(v8acc64, v16int32)
PUT_MCD_EN(v16accfloat, v16int32)

PUT_MCD_EN(v512int1, v16int32)
PUT_MCD_EN(v512uint1, v16int32)
PUT_MCD_EN(v256int2, v16int32)
PUT_MCD_EN(v256uint2, v16int32)
PUT_MCD_EN(v128int4, v16int32)
PUT_MCD_EN(v128uint4, v16int32)
PUT_MCD_EN(v64int8, v16int32)
PUT_MCD_EN(v64uint8, v16int32)
PUT_MCD_EN(v32int16, v16int32)
PUT_MCD_EN(v32uint16, v16int32)
PUT_MCD_EN(v16uint32, v16int32)

PUT_MCD_EN(v32bfloat16, v16int32)
PUT_MCD_EN(v16float, v16int32)
PUT_MCD_EN(v32float16, v16int32)
#ifdef ME_HAS_FP6_FP4
PUT_MCD_EN(v128float4, v16int32)
#endif // ME_HAS_FP6_FP4

PUT_MCD(v16acc32)
PUT_MCD(v8acc64)
PUT_MCD(v16accfloat)

PUT_MCD(v512int1)
PUT_MCD(v512uint1)
PUT_MCD(v256int2)
PUT_MCD(v256uint2)
PUT_MCD(v128int4)
PUT_MCD(v128uint4)
PUT_MCD(v64int8)
PUT_MCD(v64uint8)
PUT_MCD(v32int16)
PUT_MCD(v32uint16)

PUT_MCD(v16int32)
PUT_MCD(v16uint32)
PUT_MCD(v32bfloat16)
PUT_MCD(v16float)
PUT_MCD(v32float16)
#ifdef ME_HAS_FP6_FP4
PUT_MCD(v128float4)
#endif // ME_HAS_FP6_FP4

INTRINSIC(void) put_mcd(v32int32 a, int en) {
  put_mcd(extract_v16int32(a, 0), en);
  put_mcd(extract_v16int32(a, 1), en);
}

PUT_MCD_EN(v32acc32, v32int32)
PUT_MCD_EN(v16acc64, v32int32)
PUT_MCD_EN(v32accfloat, v32int32)

PUT_MCD_EN(v1024int1, v32int32)
PUT_MCD_EN(v1024uint1, v32int32)

PUT_MCD_EN(v512int2, v32int32)
PUT_MCD_EN(v512uint2, v32int32)

PUT_MCD_EN(v256int4, v32int32)
PUT_MCD_EN(v256uint4, v32int32)

PUT_MCD_EN(v128int8, v32int32)
PUT_MCD_EN(v128uint8, v32int32)

PUT_MCD_EN(v64int16, v32int32)
PUT_MCD_EN(v64uint16, v32int32)

PUT_MCD_EN(v32uint32, v32int32)

PUT_MCD_EN(v64bfloat16, v32int32)
PUT_MCD_EN(v64float16, v32int32)
PUT_MCD_EN(v32float, v32int32)
#ifdef ME_HAS_FP6_FP4
PUT_MCD_EN(v256float4, v32int32)
#endif // ME_HAS_FP6_FP4

PUT_MCD(v32acc32)
PUT_MCD(v16acc64)
PUT_MCD(v32accfloat)

PUT_MCD(v1024int1)
PUT_MCD(v1024uint1)

PUT_MCD(v512int2)
PUT_MCD(v512uint2)

PUT_MCD(v256int4)
PUT_MCD(v256uint4)

PUT_MCD(v128int8)
PUT_MCD(v128uint8)

PUT_MCD(v64int16)
PUT_MCD(v64uint16)

PUT_MCD(v32int32)
PUT_MCD(v32uint32)

PUT_MCD(v64bfloat16)
PUT_MCD(v64float16)
PUT_MCD(v32float)
#ifdef ME_HAS_FP6_FP4
PUT_MCD(v256float4)
#endif // ME_HAS_FP6_FP4

#undef PUT_MCD
#undef PUT_MCD_EN

// put_ms
#define PUT_MS(T, PT)                                                          \
  INTRINSIC(void) put_ms(T val, int tlast) {                                   \
    put_ms(*reinterpret_cast<PT *>(&val), tlast);                              \
  }                                                                            \
  INTRINSIC(void) put_ms(T val) { put_ms(val, 0); }                            \
  INTRINSIC(void) put_ms(T val, int en, int tlast) { put_ms(val, tlast); }

// v1
INTRINSIC(void) put_ms(int val, int tlast) {
  __builtin_aie4_put_ms(val, tlast);
}
INTRINSIC(void) put_ms(int val) { put_ms(val, 0); }
INTRINSIC(void) put_ms(int val, int en, int tlast) { put_ms(val, tlast); }
// v4
INTRINSIC(void) put_ms(v4int32 val, int tlast) {
  __builtin_aie4_put_ms_v4(val, tlast);
}
INTRINSIC(void) put_ms(v4int32 val) { put_ms(val, 0); }
INTRINSIC(void) put_ms(v4int32 val, int en, int tlast) { put_ms(val, tlast); }
// v8
INTRINSIC(void) put_ms(v8int32 val, int tlast) {
  __builtin_aie4_put_ms_v8(val, tlast);
}
INTRINSIC(void) put_ms(v8int32 val) { put_ms(val, 0); }
INTRINSIC(void) put_ms(v8int32 val, int en, int tlast) { put_ms(val, tlast); }
// v16
INTRINSIC(void) put_ms(v16int32 val, int tlast) {
  __builtin_aie4_put_ms_v16(val, tlast);
}
INTRINSIC(void) put_ms(v16int32 val) { put_ms(val, 0); }
INTRINSIC(void) put_ms(v16int32 val, int en, int tlast) { put_ms(val, tlast); }

PUT_MS(v128int1, v4int32)
PUT_MS(v128uint1, v4int32)
PUT_MS(v256int1, v8int32)
PUT_MS(v256uint1, v8int32)
PUT_MS(v512int1, v16int32)
PUT_MS(v512uint1, v16int32)

PUT_MS(v64int2, v4int32)
PUT_MS(v64uint2, v4int32)
PUT_MS(v128int2, v8int32)
PUT_MS(v128uint2, v8int32)
PUT_MS(v256int2, v16int32)
PUT_MS(v256uint2, v16int32)

PUT_MS(v32int4, v4int32)
PUT_MS(v32uint4, v4int32)
PUT_MS(v64int4, v8int32)
PUT_MS(v64uint4, v8int32)
PUT_MS(v128int4, v16int32)
PUT_MS(v128uint4, v16int32)

PUT_MS(v16int8, v4int32)
PUT_MS(v16uint8, v4int32)
PUT_MS(v32int8, v8int32)
PUT_MS(v32uint8, v8int32)
PUT_MS(v64int8, v16int32)
PUT_MS(v64uint8, v16int32)

PUT_MS(v8int16, v4int32)
PUT_MS(v8uint16, v4int32)
PUT_MS(v16int16, v8int32)
PUT_MS(v16uint16, v8int32)
PUT_MS(v32int16, v16int32)
PUT_MS(v32uint16, v16int32)

PUT_MS(v4uint32, v4int32)
PUT_MS(v8uint32, v8int32)
PUT_MS(v16uint32, v16int32)

PUT_MS(v16float8, v4int32)
PUT_MS(v32float8, v8int32)
PUT_MS(v64float8, v16int32)

PUT_MS(v8float16, v4int32)
PUT_MS(v16float16, v8int32)
PUT_MS(v32float16, v16int32)

PUT_MS(v8bfloat16, v4int32)
PUT_MS(v16bfloat16, v8int32)
PUT_MS(v32bfloat16, v16int32)

#ifdef ME_HAS_MX6
// v32mx6
INTRINSIC(void) put_ms(v32mx6 val, int tlast) {
  __builtin_aie4_put_ms_v32mx6(val.mantissaX, val.signXS, val.tileShiftXP,
                               val.exponentXEG, tlast);
}
INTRINSIC(void) put_ms(v32mx6 val) { put_ms(val, 0); }
INTRINSIC(void) put_ms(v32mx6 val, int en, int tlast) { put_ms(val, tlast); }

// v32mx6b
INTRINSIC(void) put_ms(v32mx6b val, int tlast) {
  __builtin_aie4_put_ms_v32mx6(val.mantissaX, val.signXS, val.tileShiftXP,
                               val.exponentXEG, tlast);
}
INTRINSIC(void) put_ms(v32mx6b val) { put_ms(val, 0); }
INTRINSIC(void) put_ms(v32mx6b val, int en, int tlast) { put_ms(val, tlast); }

// v64mx6
INTRINSIC(void) put_ms(v64mx6 val, int tlast) {
  __builtin_aie4_put_ms_v64mx6(val.mantissaX, val.signXS, val.tileShiftXP,
                               val.exponentXEG, tlast);
}
INTRINSIC(void) put_ms(v64mx6 val) { put_ms(val, 0); }
INTRINSIC(void) put_ms(v64mx6 val, int en, int tlast) { put_ms(val, tlast); }

// v64mx6b
INTRINSIC(void) put_ms(v64mx6b val, int tlast) {
  __builtin_aie4_put_ms_v64mx6(val.mantissaX, val.signXS, val.tileShiftXP,
                               val.exponentXEG, tlast);
}
INTRINSIC(void) put_ms(v64mx6b val) { put_ms(val, 0); }
INTRINSIC(void) put_ms(v64mx6b val, int en, int tlast) { put_ms(val, tlast); }
#endif

#ifdef ME_HAS_FP6_FP4
PUT_MS(v64float4, v8int32)
PUT_MS(v128float4, v16int32)
// v32float4
INTRINSIC(void) put_ms(v32float4 val, int tlast) { put_ms(val.data, tlast); }
INTRINSIC(void) put_ms(v32float4 val) { put_ms(val, 0); }
// v32float6
INTRINSIC(void) put_ms(v32float6 val, int tlast) { put_ms(val.data, tlast); }
INTRINSIC(void) put_ms(v32float6 val) { put_ms(val, 0); }
#endif // ME_HAS_FP6_FP4
#undef PUT_MS

#ifdef ME_HAS_MX_OCP

#define PUT_MS(T, MD_IN)                                                       \
  INTRINSIC(void) put_ms(T val, int tlast) {                                   \
    __builtin_aie4_put_ms_v32mxfp_i264(val.data, tlast, MD_IN);                \
  }                                                                            \
  INTRINSIC(void) put_ms(T val) { put_ms(val, 0); }

PUT_MS(v32mxfp8, OCP_MXFP8)
PUT_MS(v32mxfp6, OCP_MXFP6)
PUT_MS(v32mxfp4, OCP_MXFP4)
#undef PUT_MS

#define PUT_MS_MXF(T, MD_IN)                                                   \
  INTRINSIC(void) put_ms_##T(v32accfloat val, int tlast) {                     \
    __builtin_aie4_put_ms_mxf(val, tlast, MD_IN);                              \
  }                                                                            \
  INTRINSIC(void) put_ms_##T(v32accfloat val) { put_ms_##T(val, 0); }

PUT_MS_MXF(v32mxfp8, OCP_MXFP8)
PUT_MS_MXF(v32mxfp6, OCP_MXFP6)
PUT_MS_MXF(v32mxfp4, OCP_MXFP4)
#undef PUT_MS_MXF

#define PUT_MS_MXI(T, EBS_IN)                                                  \
  INTRINSIC(void) put_ms_##T(v32accfloat val, int tlast) {                     \
    __builtin_aie4_put_ms_mxi(val, tlast, EBS_IN);                             \
  }                                                                            \
  INTRINSIC(void) put_ms_##T(v32accfloat val) { put_ms_##T(val, 0); }

PUT_MS_MXI(v32mxint8_ebs8, OCP_EBS8)
PUT_MS_MXI(v32mxint8_ebs16, OCP_EBS16)
PUT_MS_MXI(v32mxint8_ebs32, OCP_EBS32)
#undef PUT_MS_MXI

#endif

#endif // __AIE4_STREAMS_H__
