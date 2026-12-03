//===- aie4intrin.h -------------------------------------------*- C++ -*-===//
//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2025-2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//

#ifndef __AIE4INTRIN_H
#define __AIE4INTRIN_H

#define restrict __restrict

#define INTRINSIC(TYPE)                                                        \
  static __inline__ TYPE __attribute__((__always_inline__, __nodebug__))

// Parameter sign
#define __SIGN_UNSIGNED 0
#define __SIGN_SIGNED 1

#ifndef __AIE4_DEPRECATED_INTRINSICS
#define __AIE4_DEPRECATED_INTRINSICS 1
#elif __AIE4_DEPRECATED_INTRINSICS == 0
#undef __AIE4_DEPRECATED_INTRINSICS
#endif

#include "aie4/aie4_pp.h"
#include "aiebase_chess.h"
#include "aiebase_typedefs.h"
#if __AIEARCH__ == 42
#include "aie4/aie4_version.h"
#endif // __AIEARCH__ == 42
#if __AIEARCH__ == 40
#include "aie4/aie4a_version.h"
#endif // __AIEARCH__ == 40
#ifdef __cplusplus
// clang-format off
#include "aie4/aie4_config.h"
#include "aie4/aie4_undef.h"
#include "aie4/aie4_config.h"
#include "aie4/aie4_defines.h"
#include "aie4/aie4_enums.h"
#include "aie4/aie4_set_mode.h"
#include "aie4/aie4_ups.h"
#include "aie4/aie4_upd_ext.h"
#include "aie4/aie4_cnvt.h"
#include "aie4/aie4_scl2vec.h"
#include "aie4/aie4_vadd.h"
#include "aie4/aie4_addlog.h"
#include "aie4/aie4_cnvf2f.h"
#include "aie4/aie4_locks.h"
#include "aie4/aie4_scalar.h"
#include "aie4/aie4_streams_mem.h"
#include "aie4/aie4_streams.h"
#include "aie4/aie4_pckt_header.h"
#include "aie4/aie4_addr.h"
#include "aie4/aie4_addr_floor.h"
#include "aie4/aie4_mmac_copy.h"
#include "aie4/aie4_mmac_upd_ext.h"
#include "aie4/aie4_vmac.h"
#include "aie4/aie4_srs.h"
#include "aie4/aie4_float_to_int.h"
#include "aie4/aie4_nlf.h"
#include "aie4/aie4_reduce.h"
#include "aie4/aie4_ldst.h"
#include "aie4/aie4_float8.h"
#include "aie4/aie4_aie_api_compat.h"
#include "aie4/aie4_templates.h"
// clang-format on
#endif /* __cplusplus */

// Locks
INTRINSIC(void) event0() { return __builtin_aie4_event(0); }
INTRINSIC(void)
event1() { return __builtin_aie4_event(1); }
INTRINSIC(void)
event_warning() { return __builtin_aie4_event(2); }
INTRINSIC(void)
event_error() { return __builtin_aie4_event(3); }

// Type punning utilities
#ifdef __cplusplus
constexpr inline __attribute__((always_inline)) int32_t as_int32(float a) {
  return __builtin_bit_cast(int32_t, a);
}
constexpr inline __attribute__((always_inline)) long long as_int64(double a) {
  return __builtin_bit_cast(int64_t, a);
}
constexpr inline __attribute__((always_inline)) float as_float(int a) {
  return __builtin_bit_cast(float, a);
}
constexpr inline __attribute__((always_inline)) bfloat16
as_bfloat16(int16_t a) {
  return __builtin_bit_cast(bfloat16, a);
}
constexpr inline __attribute__((always_inline)) float16 as_fp16(int16_t a) {
  return __builtin_bit_cast(float16, a);
}
constexpr inline __attribute__((always_inline)) double as_double(long long a) {
  return __builtin_bit_cast(double, a);
}
#else
INTRINSIC(int32_t) as_int32(float a) { return *(int32_t *)&a; }
INTRINSIC(long long) as_int64(double a) { return *(int64_t *)&a; }
INTRINSIC(float) as_float(int a) { return *(float *)&a; }
INTRINSIC(bfloat16) as_bfloat16(int16_t a) { return *(bfloat16 *)&a; }
INTRINSIC(float16) as_fp16(int16_t a) { return *(float16 *)&a; }
INTRINSIC(double) as_double(long long a) { return *(double *)&a; }
#endif

#if defined(__cplusplus) && !defined(__AIECC__DISABLE_READ_WRITE_TM)
// TM_address_space_start_addr is the start address of Tile Memory (TM)
// (see Table 5-7 Memory Space address ranges for core debug tool in the Arch
// Spec.) TM_offset is the offset between tile memory mapped registers (XRegDB)
// and the requests made via the core processor bus.

// TM_address_space_start_addr = 0x40000;
// TM_Offset = -0x58000;
// Reg_DB_Offset = TM_address_space_start_addr - TM_Offset = 0x98000

// Read/Write for Tile Memory Map
INTRINSIC(uint32) read_tm(uint32 regAddr, uint32 TMAddrSpaceStart = 0x40000) {
  return __builtin_aie4_read_tm((int *)(TMAddrSpaceStart + regAddr - 0x98000));
}
INTRINSIC(void)
write_tm(uint32 regVal, uint32 regAddr, uint32 TMAddrSpaceStart = 0x40000) {
  return __builtin_aie4_write_tm(regVal,
                                 (int *)(TMAddrSpaceStart + regAddr - 0x98000));
}
#endif /* __cplusplus && !(__AIECC__DISABLE_READ_WRITE_TM) */

#if defined(__cplusplus)
extern "C" {
#endif
// FIXME: this belongs to libc's stdio.h
int printf(const char *__restrict, ...);
#if defined(__cplusplus)
}
#endif

// _Float16 math function overloads: resolve ambiguity by promoting to float.
// Without these, calls like std::sqrt(_Float16) are ambiguous between the
// float and long double overloads in libc++.
#if defined(__cplusplus)
namespace std {
inline float sqrt(_Float16 __x) { return __builtin_aie4_sqrtf((float)__x); }
} // namespace std
#endif // __cplusplus

#endif /* __AIE4INTRIN_H */
