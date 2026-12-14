//===-------------------- AIEngine AIE4 intrinsics --------------------------===
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2025 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//

#ifndef AIE4_UPS_H
#define AIE4_UPS_H

//* Automatically generated file, do not edit! *
//

typedef unsigned int crsat_t;

INTRINSIC(v8acc64) to_v8acc64(v8int32 a, int shft, int sign) {
  return __builtin_aie4_acc64_v8_I256_ups(a, shft, sign);
}
INTRINSIC(v8acc64) to_v8acc64_conf(v8int32 a, int shft, int sign, crsat_t sat) {
  crsat_t prev_sat = get_sat();
  set_satmode(sat);
  v8acc64 val = to_v8acc64(a, shft, sign);
  set_satmode(prev_sat);
  return val;
}
INTRINSIC(v8acc64) to_v8acc64(v8int32 a, int shft) {
  return to_v8acc64(a, shft, __SIGN_SIGNED);
}
INTRINSIC(v8acc64) to_v8acc64_conf(v8int32 a, int shft, crsat_t sat) {
  crsat_t prev_sat = get_sat();
  set_satmode(sat);
  v8acc64 val = to_v8acc64(a, shft, __SIGN_SIGNED);
  set_satmode(prev_sat);
  return val;
}
INTRINSIC(v8acc64) to_v8acc64(v8uint32 a, int shft, int sign) {
  return __builtin_aie4_acc64_v8_I256_ups(a, shft, sign);
}
INTRINSIC(v8acc64)
to_v8acc64_conf(v8uint32 a, int shft, int sign, crsat_t sat) {
  crsat_t prev_sat = get_sat();
  set_satmode(sat);
  v8acc64 val = to_v8acc64(a, shft, sign);
  set_satmode(prev_sat);
  return val;
}
INTRINSIC(v8acc64) to_v8acc64(v8uint32 a, int shft) {
  return to_v8acc64(a, shft, __SIGN_UNSIGNED);
}
INTRINSIC(v8acc64) to_v8acc64_conf(v8uint32 a, int shft, crsat_t sat) {
  crsat_t prev_sat = get_sat();
  set_satmode(sat);
  v8acc64 val = to_v8acc64(a, shft, __SIGN_UNSIGNED);
  set_satmode(prev_sat);
  return val;
}
INTRINSIC(v16acc32) to_v16acc32(v16int16 a, int shft, int sign) {
  return __builtin_aie4_acc32_v16_I256_ups(a, shft, sign);
}
INTRINSIC(v16acc32)
to_v16acc32_conf(v16int16 a, int shft, int sign, crsat_t sat) {
  crsat_t prev_sat = get_sat();
  set_satmode(sat);
  v16acc32 val = to_v16acc32(a, shft, sign);
  set_satmode(prev_sat);
  return val;
}
INTRINSIC(v16acc32) to_v16acc32(v16int16 a, int shft) {
  return to_v16acc32(a, shft, __SIGN_SIGNED);
}
INTRINSIC(v16acc32) to_v16acc32_conf(v16int16 a, int shft, crsat_t sat) {
  crsat_t prev_sat = get_sat();
  set_satmode(sat);
  v16acc32 val = to_v16acc32(a, shft, __SIGN_SIGNED);
  set_satmode(prev_sat);
  return val;
}
INTRINSIC(v16acc32) to_v16acc32(v16uint16 a, int shft, int sign) {
  return __builtin_aie4_acc32_v16_I256_ups(a, shft, sign);
}
INTRINSIC(v16acc32)
to_v16acc32_conf(v16uint16 a, int shft, int sign, crsat_t sat) {
  crsat_t prev_sat = get_sat();
  set_satmode(sat);
  v16acc32 val = to_v16acc32(a, shft, sign);
  set_satmode(prev_sat);
  return val;
}
INTRINSIC(v16acc32) to_v16acc32(v16uint16 a, int shft) {
  return to_v16acc32(a, shft, __SIGN_UNSIGNED);
}
INTRINSIC(v16acc32) to_v16acc32_conf(v16uint16 a, int shft, crsat_t sat) {
  crsat_t prev_sat = get_sat();
  set_satmode(sat);
  v16acc32 val = to_v16acc32(a, shft, __SIGN_UNSIGNED);
  set_satmode(prev_sat);
  return val;
}

INTRINSIC(v32acc32) to_v32acc32(v32int8 a, int shft, int sign) {
  return __builtin_aie4_acc32_v32_I256_ups(a, shft, sign);
}
INTRINSIC(v32acc32)
to_v32acc32_conf(v32int8 a, int shft, int sign, crsat_t sat) {
  crsat_t prev_sat = get_sat();
  set_satmode(sat);
  v32acc32 val = to_v32acc32(a, shft, sign);
  set_satmode(prev_sat);
  return val;
}
INTRINSIC(v32acc32) to_v32acc32(v32int8 a, int shft) {
  return to_v32acc32(a, shft, __SIGN_SIGNED);
}
INTRINSIC(v32acc32) to_v32acc32_conf(v32int8 a, int shft, crsat_t sat) {
  crsat_t prev_sat = get_sat();
  set_satmode(sat);
  v32acc32 val = to_v32acc32(a, shft, __SIGN_SIGNED);
  set_satmode(prev_sat);
  return val;
}
INTRINSIC(v32acc32) to_v32acc32(v32uint8 a, int shft, int sign) {
  return __builtin_aie4_acc32_v32_I256_ups(a, shft, sign);
}
INTRINSIC(v32acc32)
to_v32acc32_conf(v32uint8 a, int shft, int sign, crsat_t sat) {
  crsat_t prev_sat = get_sat();
  set_satmode(sat);
  v32acc32 val = to_v32acc32(a, shft, sign);
  set_satmode(prev_sat);
  return val;
}
INTRINSIC(v32acc32) to_v32acc32(v32uint8 a, int shft) {
  return to_v32acc32(a, shft, __SIGN_UNSIGNED);
}
INTRINSIC(v32acc32) to_v32acc32_conf(v32uint8 a, int shft, crsat_t sat) {
  crsat_t prev_sat = get_sat();
  set_satmode(sat);
  v32acc32 val = to_v32acc32(a, shft, __SIGN_UNSIGNED);
  set_satmode(prev_sat);
  return val;
}
INTRINSIC(v16acc64) to_v16acc64(v16int16 a, int shft, int sign) {
  return __builtin_aie4_acc64_v16_I256_ups(a, shft, sign);
}
INTRINSIC(v16acc64)
to_v16acc64_conf(v16int16 a, int shft, int sign, crsat_t sat) {
  crsat_t prev_sat = get_sat();
  set_satmode(sat);
  v16acc64 val = to_v16acc64(a, shft, sign);
  set_satmode(prev_sat);
  return val;
}
INTRINSIC(v16acc64) to_v16acc64(v16int16 a, int shft) {
  return to_v16acc64(a, shft, __SIGN_SIGNED);
}
INTRINSIC(v16acc64) to_v16acc64_conf(v16int16 a, int shft, crsat_t sat) {
  crsat_t prev_sat = get_sat();
  set_satmode(sat);
  v16acc64 val = to_v16acc64(a, shft, __SIGN_SIGNED);
  set_satmode(prev_sat);
  return val;
}
INTRINSIC(v16acc64) to_v16acc64(v16uint16 a, int shft, int sign) {
  return __builtin_aie4_acc64_v16_I256_ups(a, shft, sign);
}
INTRINSIC(v16acc64)
to_v16acc64_conf(v16uint16 a, int shft, int sign, crsat_t sat) {
  crsat_t prev_sat = get_sat();
  set_satmode(sat);
  v16acc64 val = to_v16acc64(a, shft, sign);
  set_satmode(prev_sat);
  return val;
}
INTRINSIC(v16acc64) to_v16acc64(v16uint16 a, int shft) {
  return to_v16acc64(a, shft, __SIGN_UNSIGNED);
}
INTRINSIC(v16acc64) to_v16acc64_conf(v16uint16 a, int shft, crsat_t sat) {
  crsat_t prev_sat = get_sat();
  set_satmode(sat);
  v16acc64 val = to_v16acc64(a, shft, __SIGN_UNSIGNED);
  set_satmode(prev_sat);
  return val;
}

INTRINSIC(v16acc64) to_v16acc64(v16int32 a, int shft, int sign) {
  return __builtin_aie4_acc64_v16_I512_ups(a, shft, sign);
}
INTRINSIC(v16acc64)
to_v16acc64_conf(v16int32 a, int shft, int sign, crsat_t sat) {
  crsat_t prev_sat = get_sat();
  set_satmode(sat);
  v16acc64 val = to_v16acc64(a, shft, sign);
  set_satmode(prev_sat);
  return val;
}
INTRINSIC(v16acc64) to_v16acc64(v16int32 a, int shft) {
  return to_v16acc64(a, shft, __SIGN_SIGNED);
}
INTRINSIC(v16acc64) to_v16acc64_conf(v16int32 a, int shft, crsat_t sat) {
  crsat_t prev_sat = get_sat();
  set_satmode(sat);
  v16acc64 val = to_v16acc64(a, shft, __SIGN_SIGNED);
  set_satmode(prev_sat);
  return val;
}
INTRINSIC(v16acc64) to_v16acc64(v16uint32 a, int shft, int sign) {
  return __builtin_aie4_acc64_v16_I512_ups(a, shft, sign);
}
INTRINSIC(v16acc64)
to_v16acc64_conf(v16uint32 a, int shft, int sign, crsat_t sat) {
  crsat_t prev_sat = get_sat();
  set_satmode(sat);
  v16acc64 val = to_v16acc64(a, shft, sign);
  set_satmode(prev_sat);
  return val;
}
INTRINSIC(v16acc64) to_v16acc64(v16uint32 a, int shft) {
  return to_v16acc64(a, shft, __SIGN_UNSIGNED);
}
INTRINSIC(v16acc64) to_v16acc64_conf(v16uint32 a, int shft, crsat_t sat) {
  crsat_t prev_sat = get_sat();
  set_satmode(sat);
  v16acc64 val = to_v16acc64(a, shft, __SIGN_UNSIGNED);
  set_satmode(prev_sat);
  return val;
}
INTRINSIC(v32acc32) to_v32acc32(v32int16 a, int shft, int sign) {
  return __builtin_aie4_acc32_v32_I512_ups(a, shft, sign);
}
INTRINSIC(v32acc32)
to_v32acc32_conf(v32int16 a, int shft, int sign, crsat_t sat) {
  crsat_t prev_sat = get_sat();
  set_satmode(sat);
  v32acc32 val = to_v32acc32(a, shft, sign);
  set_satmode(prev_sat);
  return val;
}
INTRINSIC(v32acc32) to_v32acc32(v32int16 a, int shft) {
  return to_v32acc32(a, shft, __SIGN_SIGNED);
}
INTRINSIC(v32acc32) to_v32acc32_conf(v32int16 a, int shft, crsat_t sat) {
  crsat_t prev_sat = get_sat();
  set_satmode(sat);
  v32acc32 val = to_v32acc32(a, shft, __SIGN_SIGNED);
  set_satmode(prev_sat);
  return val;
}
INTRINSIC(v32acc32) to_v32acc32(v32uint16 a, int shft, int sign) {
  return __builtin_aie4_acc32_v32_I512_ups(a, shft, sign);
}
INTRINSIC(v32acc32)
to_v32acc32_conf(v32uint16 a, int shft, int sign, crsat_t sat) {
  crsat_t prev_sat = get_sat();
  set_satmode(sat);
  v32acc32 val = to_v32acc32(a, shft, sign);
  set_satmode(prev_sat);
  return val;
}
INTRINSIC(v32acc32) to_v32acc32(v32uint16 a, int shft) {
  return to_v32acc32(a, shft, __SIGN_UNSIGNED);
}
INTRINSIC(v32acc32) to_v32acc32_conf(v32uint16 a, int shft, crsat_t sat) {
  crsat_t prev_sat = get_sat();
  set_satmode(sat);
  v32acc32 val = to_v32acc32(a, shft, __SIGN_UNSIGNED);
  set_satmode(prev_sat);
  return val;
}

INTRINSIC(v64acc32) to_v64acc32(v64int8 a, int shft, int sign) {
  return __builtin_aie4_acc32_v64_I512_ups(a, shft, sign);
}
INTRINSIC(v64acc32)
to_v64acc32_conf(v64int8 a, int shft, int sign, crsat_t sat) {
  crsat_t prev_sat = get_sat();
  set_satmode(sat);
  v64acc32 val = to_v64acc32(a, shft, sign);
  set_satmode(prev_sat);
  return val;
}
INTRINSIC(v64acc32) to_v64acc32(v64int8 a, int shft) {
  return to_v64acc32(a, shft, __SIGN_SIGNED);
}
INTRINSIC(v64acc32) to_v64acc32_conf(v64int8 a, int shft, crsat_t sat) {
  crsat_t prev_sat = get_sat();
  set_satmode(sat);
  v64acc32 val = to_v64acc32(a, shft, __SIGN_SIGNED);
  set_satmode(prev_sat);
  return val;
}
INTRINSIC(v64acc32) to_v64acc32(v64uint8 a, int shft, int sign) {
  return __builtin_aie4_acc32_v64_I512_ups(a, shft, sign);
}
INTRINSIC(v64acc32)
to_v64acc32_conf(v64uint8 a, int shft, int sign, crsat_t sat) {
  crsat_t prev_sat = get_sat();
  set_satmode(sat);
  v64acc32 val = to_v64acc32(a, shft, sign);
  set_satmode(prev_sat);
  return val;
}
INTRINSIC(v64acc32) to_v64acc32(v64uint8 a, int shft) {
  return to_v64acc32(a, shft, __SIGN_UNSIGNED);
}
INTRINSIC(v64acc32) to_v64acc32_conf(v64uint8 a, int shft, crsat_t sat) {
  crsat_t prev_sat = get_sat();
  set_satmode(sat);
  v64acc32 val = to_v64acc32(a, shft, __SIGN_UNSIGNED);
  set_satmode(prev_sat);
  return val;
}
INTRINSIC(v32acc64) to_v32acc64(v32int16 a, int shft, int sign) {
  return __builtin_aie4_acc64_v32_I512_ups(a, shft, sign);
}
INTRINSIC(v32acc64)
to_v32acc64_conf(v32int16 a, int shft, int sign, crsat_t sat) {
  crsat_t prev_sat = get_sat();
  set_satmode(sat);
  v32acc64 val = to_v32acc64(a, shft, sign);
  set_satmode(prev_sat);
  return val;
}
INTRINSIC(v32acc64) to_v32acc64(v32int16 a, int shft) {
  return to_v32acc64(a, shft, __SIGN_SIGNED);
}
INTRINSIC(v32acc64) to_v32acc64_conf(v32int16 a, int shft, crsat_t sat) {
  crsat_t prev_sat = get_sat();
  set_satmode(sat);
  v32acc64 val = to_v32acc64(a, shft, __SIGN_SIGNED);
  set_satmode(prev_sat);
  return val;
}
INTRINSIC(v32acc64) to_v32acc64(v32uint16 a, int shft, int sign) {
  return __builtin_aie4_acc64_v32_I512_ups(a, shft, sign);
}
INTRINSIC(v32acc64)
to_v32acc64_conf(v32uint16 a, int shft, int sign, crsat_t sat) {
  crsat_t prev_sat = get_sat();
  set_satmode(sat);
  v32acc64 val = to_v32acc64(a, shft, sign);
  set_satmode(prev_sat);
  return val;
}
INTRINSIC(v32acc64) to_v32acc64(v32uint16 a, int shft) {
  return to_v32acc64(a, shft, __SIGN_UNSIGNED);
}
INTRINSIC(v32acc64) to_v32acc64_conf(v32uint16 a, int shft, crsat_t sat) {
  crsat_t prev_sat = get_sat();
  set_satmode(sat);
  v32acc64 val = to_v32acc64(a, shft, __SIGN_UNSIGNED);
  set_satmode(prev_sat);
  return val;
}

INTRINSIC(v32acc64) to_v32acc64(v32int32 a, int shft, int sign) {
  return __builtin_aie4_acc64_v32_I1024_ups(a, shft, sign);
}
INTRINSIC(v32acc64)
to_v32acc64_conf(v32int32 a, int shft, int sign, crsat_t sat) {
  crsat_t prev_sat = get_sat();
  set_satmode(sat);
  v32acc64 val = to_v32acc64(a, shft, sign);
  set_satmode(prev_sat);
  return val;
}
INTRINSIC(v32acc64) to_v32acc64(v32int32 a, int shft) {
  return to_v32acc64(a, shft, __SIGN_SIGNED);
}
INTRINSIC(v32acc64) to_v32acc64_conf(v32int32 a, int shft, crsat_t sat) {
  crsat_t prev_sat = get_sat();
  set_satmode(sat);
  v32acc64 val = to_v32acc64(a, shft, __SIGN_SIGNED);
  set_satmode(prev_sat);
  return val;
}
INTRINSIC(v32acc64) to_v32acc64(v32uint32 a, int shft, int sign) {
  return __builtin_aie4_acc64_v32_I1024_ups(a, shft, sign);
}
INTRINSIC(v32acc64)
to_v32acc64_conf(v32uint32 a, int shft, int sign, crsat_t sat) {
  crsat_t prev_sat = get_sat();
  set_satmode(sat);
  v32acc64 val = to_v32acc64(a, shft, sign);
  set_satmode(prev_sat);
  return val;
}
INTRINSIC(v32acc64) to_v32acc64(v32uint32 a, int shft) {
  return to_v32acc64(a, shft, __SIGN_UNSIGNED);
}
INTRINSIC(v32acc64) to_v32acc64_conf(v32uint32 a, int shft, crsat_t sat) {
  crsat_t prev_sat = get_sat();
  set_satmode(sat);
  v32acc64 val = to_v32acc64(a, shft, __SIGN_UNSIGNED);
  set_satmode(prev_sat);
  return val;
}
INTRINSIC(v64acc32) to_v64acc32(v64int16 a, int shft, int sign) {
  return __builtin_aie4_acc32_v64_I1024_ups(a, shft, sign);
}
INTRINSIC(v64acc32)
to_v64acc32_conf(v64int16 a, int shft, int sign, crsat_t sat) {
  crsat_t prev_sat = get_sat();
  set_satmode(sat);
  v64acc32 val = to_v64acc32(a, shft, sign);
  set_satmode(prev_sat);
  return val;
}
INTRINSIC(v64acc32) to_v64acc32(v64int16 a, int shft) {
  return to_v64acc32(a, shft, __SIGN_SIGNED);
}
INTRINSIC(v64acc32) to_v64acc32_conf(v64int16 a, int shft, crsat_t sat) {
  crsat_t prev_sat = get_sat();
  set_satmode(sat);
  v64acc32 val = to_v64acc32(a, shft, __SIGN_SIGNED);
  set_satmode(prev_sat);
  return val;
}
INTRINSIC(v64acc32) to_v64acc32(v64uint16 a, int shft, int sign) {
  return __builtin_aie4_acc32_v64_I1024_ups(a, shft, sign);
}
INTRINSIC(v64acc32)
to_v64acc32_conf(v64uint16 a, int shft, int sign, crsat_t sat) {
  crsat_t prev_sat = get_sat();
  set_satmode(sat);
  v64acc32 val = to_v64acc32(a, shft, sign);
  set_satmode(prev_sat);
  return val;
}
INTRINSIC(v64acc32) to_v64acc32(v64uint16 a, int shft) {
  return to_v64acc32(a, shft, __SIGN_UNSIGNED);
}
INTRINSIC(v64acc32) to_v64acc32_conf(v64uint16 a, int shft, crsat_t sat) {
  crsat_t prev_sat = get_sat();
  set_satmode(sat);
  v64acc32 val = to_v64acc32(a, shft, __SIGN_UNSIGNED);
  set_satmode(prev_sat);
  return val;
}

INTRINSIC(v8int64) to_v8int64(v8int32 a, int shft, int sign) {
  return __builtin_aie4_acc64_v8_I256_ups(a, shft, sign);
}
INTRINSIC(v8int64) to_v8int64_conf(v8int32 a, int shft, int sign, crsat_t sat) {
  crsat_t prev_sat = get_sat();
  set_satmode(sat);
  v8int64 val = to_v8int64(a, shft, sign);
  set_satmode(prev_sat);
  return val;
}
INTRINSIC(v8int64) to_v8int64(v8int32 a, int shft) {
  return to_v8int64(a, shft, __SIGN_SIGNED);
}
INTRINSIC(v8int64) to_v8int64_conf(v8int32 a, int shft, crsat_t sat) {
  crsat_t prev_sat = get_sat();
  set_satmode(sat);
  v8int64 val = to_v8int64(a, shft, __SIGN_SIGNED);
  set_satmode(prev_sat);
  return val;
}
INTRINSIC(v8uint64) to_v8uint64(v8uint32 a, int shft, int sign) {
  return __builtin_aie4_acc64_v8_I256_ups(a, shft, sign);
}
INTRINSIC(v8uint64)
to_v8uint64_conf(v8uint32 a, int shft, int sign, crsat_t sat) {
  crsat_t prev_sat = get_sat();
  set_satmode(sat);
  v8uint64 val = to_v8uint64(a, shft, sign);
  set_satmode(prev_sat);
  return val;
}
INTRINSIC(v8uint64) to_v8uint64(v8uint32 a, int shft) {
  return to_v8uint64(a, shft, __SIGN_UNSIGNED);
}
INTRINSIC(v8uint64) to_v8uint64_conf(v8uint32 a, int shft, crsat_t sat) {
  crsat_t prev_sat = get_sat();
  set_satmode(sat);
  v8uint64 val = to_v8uint64(a, shft, __SIGN_UNSIGNED);
  set_satmode(prev_sat);
  return val;
}
INTRINSIC(v16int32) to_v16int32(v16int16 a, int shft, int sign) {
  return __builtin_aie4_acc32_v16_I256_ups(a, shft, sign);
}
INTRINSIC(v16int32)
to_v16int32_conf(v16int16 a, int shft, int sign, crsat_t sat) {
  crsat_t prev_sat = get_sat();
  set_satmode(sat);
  v16int32 val = to_v16int32(a, shft, sign);
  set_satmode(prev_sat);
  return val;
}
INTRINSIC(v16int32) to_v16int32(v16int16 a, int shft) {
  return to_v16int32(a, shft, __SIGN_SIGNED);
}
INTRINSIC(v16int32) to_v16int32_conf(v16int16 a, int shft, crsat_t sat) {
  crsat_t prev_sat = get_sat();
  set_satmode(sat);
  v16int32 val = to_v16int32(a, shft, __SIGN_SIGNED);
  set_satmode(prev_sat);
  return val;
}
INTRINSIC(v16uint32) to_v16uint32(v16uint16 a, int shft, int sign) {
  return __builtin_aie4_acc32_v16_I256_ups(a, shft, sign);
}
INTRINSIC(v16uint32)
to_v16uint32_conf(v16uint16 a, int shft, int sign, crsat_t sat) {
  crsat_t prev_sat = get_sat();
  set_satmode(sat);
  v16uint32 val = to_v16uint32(a, shft, sign);
  set_satmode(prev_sat);
  return val;
}
INTRINSIC(v16uint32) to_v16uint32(v16uint16 a, int shft) {
  return to_v16uint32(a, shft, __SIGN_UNSIGNED);
}
INTRINSIC(v16uint32) to_v16uint32_conf(v16uint16 a, int shft, crsat_t sat) {
  crsat_t prev_sat = get_sat();
  set_satmode(sat);
  v16uint32 val = to_v16uint32(a, shft, __SIGN_UNSIGNED);
  set_satmode(prev_sat);
  return val;
}

INTRINSIC(v32int32) to_v32int32(v32int8 a, int shft, int sign) {
  return __builtin_aie4_acc32_v32_I256_ups(a, shft, sign);
}
INTRINSIC(v32int32)
to_v32int32_conf(v32int8 a, int shft, int sign, crsat_t sat) {
  crsat_t prev_sat = get_sat();
  set_satmode(sat);
  v32int32 val = to_v32int32(a, shft, sign);
  set_satmode(prev_sat);
  return val;
}
INTRINSIC(v32int32) to_v32int32(v32int8 a, int shft) {
  return to_v32int32(a, shft, __SIGN_SIGNED);
}
INTRINSIC(v32int32) to_v32int32_conf(v32int8 a, int shft, crsat_t sat) {
  crsat_t prev_sat = get_sat();
  set_satmode(sat);
  v32int32 val = to_v32int32(a, shft, __SIGN_SIGNED);
  set_satmode(prev_sat);
  return val;
}
INTRINSIC(v32uint32) to_v32uint32(v32uint8 a, int shft, int sign) {
  return __builtin_aie4_acc32_v32_I256_ups(a, shft, sign);
}
INTRINSIC(v32uint32)
to_v32uint32_conf(v32uint8 a, int shft, int sign, crsat_t sat) {
  crsat_t prev_sat = get_sat();
  set_satmode(sat);
  v32uint32 val = to_v32uint32(a, shft, sign);
  set_satmode(prev_sat);
  return val;
}
INTRINSIC(v32uint32) to_v32uint32(v32uint8 a, int shft) {
  return to_v32uint32(a, shft, __SIGN_UNSIGNED);
}
INTRINSIC(v32uint32) to_v32uint32_conf(v32uint8 a, int shft, crsat_t sat) {
  crsat_t prev_sat = get_sat();
  set_satmode(sat);
  v32uint32 val = to_v32uint32(a, shft, __SIGN_UNSIGNED);
  set_satmode(prev_sat);
  return val;
}
INTRINSIC(v16int64) to_v16int64(v16int16 a, int shft, int sign) {
  return __builtin_aie4_acc64_v16_I256_ups(a, shft, sign);
}
INTRINSIC(v16int64)
to_v16int64_conf(v16int16 a, int shft, int sign, crsat_t sat) {
  crsat_t prev_sat = get_sat();
  set_satmode(sat);
  v16int64 val = to_v16int64(a, shft, sign);
  set_satmode(prev_sat);
  return val;
}
INTRINSIC(v16int64) to_v16int64(v16int16 a, int shft) {
  return to_v16int64(a, shft, __SIGN_SIGNED);
}
INTRINSIC(v16int64) to_v16int64_conf(v16int16 a, int shft, crsat_t sat) {
  crsat_t prev_sat = get_sat();
  set_satmode(sat);
  v16int64 val = to_v16int64(a, shft, __SIGN_SIGNED);
  set_satmode(prev_sat);
  return val;
}
INTRINSIC(v16uint64) to_v16uint64(v16uint16 a, int shft, int sign) {
  return __builtin_aie4_acc64_v16_I256_ups(a, shft, sign);
}
INTRINSIC(v16uint64)
to_v16uint64_conf(v16uint16 a, int shft, int sign, crsat_t sat) {
  crsat_t prev_sat = get_sat();
  set_satmode(sat);
  v16uint64 val = to_v16uint64(a, shft, sign);
  set_satmode(prev_sat);
  return val;
}
INTRINSIC(v16uint64) to_v16uint64(v16uint16 a, int shft) {
  return to_v16uint64(a, shft, __SIGN_UNSIGNED);
}
INTRINSIC(v16uint64) to_v16uint64_conf(v16uint16 a, int shft, crsat_t sat) {
  crsat_t prev_sat = get_sat();
  set_satmode(sat);
  v16uint64 val = to_v16uint64(a, shft, __SIGN_UNSIGNED);
  set_satmode(prev_sat);
  return val;
}

INTRINSIC(v16int64) to_v16int64(v16int32 a, int shft, int sign) {
  return __builtin_aie4_acc64_v16_I512_ups(a, shft, sign);
}
INTRINSIC(v16int64)
to_v16int64_conf(v16int32 a, int shft, int sign, crsat_t sat) {
  crsat_t prev_sat = get_sat();
  set_satmode(sat);
  v16int64 val = to_v16int64(a, shft, sign);
  set_satmode(prev_sat);
  return val;
}
INTRINSIC(v16int64) to_v16int64(v16int32 a, int shft) {
  return to_v16int64(a, shft, __SIGN_SIGNED);
}
INTRINSIC(v16int64) to_v16int64_conf(v16int32 a, int shft, crsat_t sat) {
  crsat_t prev_sat = get_sat();
  set_satmode(sat);
  v16int64 val = to_v16int64(a, shft, __SIGN_SIGNED);
  set_satmode(prev_sat);
  return val;
}
INTRINSIC(v16uint64) to_v16uint64(v16uint32 a, int shft, int sign) {
  return __builtin_aie4_acc64_v16_I512_ups(a, shft, sign);
}
INTRINSIC(v16uint64)
to_v16uint64_conf(v16uint32 a, int shft, int sign, crsat_t sat) {
  crsat_t prev_sat = get_sat();
  set_satmode(sat);
  v16uint64 val = to_v16uint64(a, shft, sign);
  set_satmode(prev_sat);
  return val;
}
INTRINSIC(v16uint64) to_v16uint64(v16uint32 a, int shft) {
  return to_v16uint64(a, shft, __SIGN_UNSIGNED);
}
INTRINSIC(v16uint64) to_v16uint64_conf(v16uint32 a, int shft, crsat_t sat) {
  crsat_t prev_sat = get_sat();
  set_satmode(sat);
  v16uint64 val = to_v16uint64(a, shft, __SIGN_UNSIGNED);
  set_satmode(prev_sat);
  return val;
}
INTRINSIC(v32int32) to_v32int32(v32int16 a, int shft, int sign) {
  return __builtin_aie4_acc32_v32_I512_ups(a, shft, sign);
}
INTRINSIC(v32int32)
to_v32int32_conf(v32int16 a, int shft, int sign, crsat_t sat) {
  crsat_t prev_sat = get_sat();
  set_satmode(sat);
  v32int32 val = to_v32int32(a, shft, sign);
  set_satmode(prev_sat);
  return val;
}
INTRINSIC(v32int32) to_v32int32(v32int16 a, int shft) {
  return to_v32int32(a, shft, __SIGN_SIGNED);
}
INTRINSIC(v32int32) to_v32int32_conf(v32int16 a, int shft, crsat_t sat) {
  crsat_t prev_sat = get_sat();
  set_satmode(sat);
  v32int32 val = to_v32int32(a, shft, __SIGN_SIGNED);
  set_satmode(prev_sat);
  return val;
}
INTRINSIC(v32uint32) to_v32uint32(v32uint16 a, int shft, int sign) {
  return __builtin_aie4_acc32_v32_I512_ups(a, shft, sign);
}
INTRINSIC(v32uint32)
to_v32uint32_conf(v32uint16 a, int shft, int sign, crsat_t sat) {
  crsat_t prev_sat = get_sat();
  set_satmode(sat);
  v32uint32 val = to_v32uint32(a, shft, sign);
  set_satmode(prev_sat);
  return val;
}
INTRINSIC(v32uint32) to_v32uint32(v32uint16 a, int shft) {
  return to_v32uint32(a, shft, __SIGN_UNSIGNED);
}
INTRINSIC(v32uint32) to_v32uint32_conf(v32uint16 a, int shft, crsat_t sat) {
  crsat_t prev_sat = get_sat();
  set_satmode(sat);
  v32uint32 val = to_v32uint32(a, shft, __SIGN_UNSIGNED);
  set_satmode(prev_sat);
  return val;
}
[[deprecated("Function 'lups' is deprecated. Please use the 'to_v8acc64' "
             "variant instead.")]] INTRINSIC(v8acc64)
    lups(v8int32 a, int shft, int sign) {
  return to_v8acc64(a, shft, sign);
}
[[deprecated("Function 'lups_conf' is deprecated. Please use the "
             "'to_v8acc64_conf' variant instead.")]] INTRINSIC(v8acc64)
    lups_conf(v8int32 a, int shft, int sign, crsat_t sat) {
  return to_v8acc64_conf(a, shft, sign, sat);
}
[[deprecated("Function 'lups' is deprecated. Please use the 'to_v8acc64' "
             "variant instead.")]] INTRINSIC(v8acc64)
    lups(v8int32 a, int shft) {
  return to_v8acc64(a, shft);
}
[[deprecated("Function 'lups_conf' is deprecated. Please use the "
             "'to_v8acc64_conf' variant instead.")]] INTRINSIC(v8acc64)
    lups_conf(v8int32 a, int shft, crsat_t sat) {
  return to_v8acc64_conf(a, shft, sat);
}

[[deprecated("Function 'lups' is deprecated. Please use the 'to_v8acc64' "
             "variant instead.")]] INTRINSIC(v8acc64)
    lups(v8uint32 a, int shft, int sign) {
  return to_v8acc64(a, shft, sign);
}
[[deprecated("Function 'lups_conf' is deprecated. Please use the "
             "'to_v8acc64_conf' variant instead.")]] INTRINSIC(v8acc64)
    lups_conf(v8uint32 a, int shft, int sign, crsat_t sat) {
  return to_v8acc64_conf(a, shft, sign, sat);
}
[[deprecated("Function 'lups' is deprecated. Please use the 'to_v8acc64' "
             "variant instead.")]] INTRINSIC(v8acc64)
    lups(v8uint32 a, int shft) {
  return to_v8acc64(a, shft);
}
[[deprecated("Function 'lups_conf' is deprecated. Please use the "
             "'to_v8acc64_conf' variant instead.")]] INTRINSIC(v8acc64)
    lups_conf(v8uint32 a, int shft, crsat_t sat) {
  return to_v8acc64_conf(a, shft, sat);
}

[[deprecated("Function 'sups' is deprecated. Please use the 'to_v16acc32' "
             "variant instead.")]] INTRINSIC(v16acc32)
    sups(v16int16 a, int shft, int sign) {
  return to_v16acc32(a, shft, sign);
}
[[deprecated("Function 'sups_conf' is deprecated. Please use the "
             "'to_v16acc32_conf' variant instead.")]] INTRINSIC(v16acc32)
    sups_conf(v16int16 a, int shft, int sign, crsat_t sat) {
  return to_v16acc32_conf(a, shft, sign, sat);
}
[[deprecated("Function 'sups' is deprecated. Please use the 'to_v16acc32' "
             "variant instead.")]] INTRINSIC(v16acc32)
    sups(v16int16 a, int shft) {
  return to_v16acc32(a, shft);
}
[[deprecated("Function 'sups_conf' is deprecated. Please use the "
             "'to_v16acc32_conf' variant instead.")]] INTRINSIC(v16acc32)
    sups_conf(v16int16 a, int shft, crsat_t sat) {
  return to_v16acc32_conf(a, shft, sat);
}

[[deprecated("Function 'sups' is deprecated. Please use the 'to_v16acc32' "
             "variant instead.")]] INTRINSIC(v16acc32)
    sups(v16uint16 a, int shft, int sign) {
  return to_v16acc32(a, shft, sign);
}
[[deprecated("Function 'sups_conf' is deprecated. Please use the "
             "'to_v16acc32_conf' variant instead.")]] INTRINSIC(v16acc32)
    sups_conf(v16uint16 a, int shft, int sign, crsat_t sat) {
  return to_v16acc32_conf(a, shft, sign, sat);
}
[[deprecated("Function 'sups' is deprecated. Please use the 'to_v16acc32' "
             "variant instead.")]] INTRINSIC(v16acc32)
    sups(v16uint16 a, int shft) {
  return to_v16acc32(a, shft);
}
[[deprecated("Function 'sups_conf' is deprecated. Please use the "
             "'to_v16acc32_conf' variant instead.")]] INTRINSIC(v16acc32)
    sups_conf(v16uint16 a, int shft, crsat_t sat) {
  return to_v16acc32_conf(a, shft, sat);
}
[[deprecated("Function 'sups' is deprecated. Please use the 'to_v32acc32' "
             "variant instead.")]] INTRINSIC(v32acc32)
    sups(v32int8 a, int shft, int sign) {
  return to_v32acc32(a, shft, sign);
}
[[deprecated("Function 'sups_conf' is deprecated. Please use the "
             "'to_v32acc32_conf' variant instead.")]] INTRINSIC(v32acc32)
    sups_conf(v32int8 a, int shft, int sign, crsat_t sat) {
  return to_v32acc32_conf(a, shft, sign, sat);
}
[[deprecated("Function 'sups' is deprecated. Please use the 'to_v32acc32' "
             "variant instead.")]] INTRINSIC(v32acc32)
    sups(v32int8 a, int shft) {
  return to_v32acc32(a, shft);
}
[[deprecated("Function 'sups_conf' is deprecated. Please use the "
             "'to_v32acc32_conf' variant instead.")]] INTRINSIC(v32acc32)
    sups_conf(v32int8 a, int shft, crsat_t sat) {
  return to_v32acc32_conf(a, shft, sat);
}

[[deprecated("Function 'sups' is deprecated. Please use the 'to_v32acc32' "
             "variant instead.")]] INTRINSIC(v32acc32)
    sups(v32uint8 a, int shft, int sign) {
  return to_v32acc32(a, shft, sign);
}
[[deprecated("Function 'sups_conf' is deprecated. Please use the "
             "'to_v32acc32_conf' variant instead.")]] INTRINSIC(v32acc32)
    sups_conf(v32uint8 a, int shft, int sign, crsat_t sat) {
  return to_v32acc32_conf(a, shft, sign, sat);
}
[[deprecated("Function 'sups' is deprecated. Please use the 'to_v32acc32' "
             "variant instead.")]] INTRINSIC(v32acc32)
    sups(v32uint8 a, int shft) {
  return to_v32acc32(a, shft);
}
[[deprecated("Function 'sups_conf' is deprecated. Please use the "
             "'to_v32acc32_conf' variant instead.")]] INTRINSIC(v32acc32)
    sups_conf(v32uint8 a, int shft, crsat_t sat) {
  return to_v32acc32_conf(a, shft, sat);
}

[[deprecated("Function 'lups' is deprecated. Please use the 'to_v16acc64' "
             "variant instead.")]] INTRINSIC(v16acc64)
    lups(v16int16 a, int shft, int sign) {
  return to_v16acc64(a, shft, sign);
}
[[deprecated("Function 'lups_conf' is deprecated. Please use the "
             "'to_v16acc64_conf' variant instead.")]] INTRINSIC(v16acc64)
    lups_conf(v16int16 a, int shft, int sign, crsat_t sat) {
  return to_v16acc64_conf(a, shft, sign, sat);
}
[[deprecated("Function 'lups' is deprecated. Please use the 'to_v16acc64' "
             "variant instead.")]] INTRINSIC(v16acc64)
    lups(v16int16 a, int shft) {
  return to_v16acc64(a, shft);
}
[[deprecated("Function 'lups_conf' is deprecated. Please use the "
             "'to_v16acc64_conf' variant instead.")]] INTRINSIC(v16acc64)
    lups_conf(v16int16 a, int shft, crsat_t sat) {
  return to_v16acc64_conf(a, shft, sat);
}

[[deprecated("Function 'lups' is deprecated. Please use the 'to_v16acc64' "
             "variant instead.")]] INTRINSIC(v16acc64)
    lups(v16uint16 a, int shft, int sign) {
  return to_v16acc64(a, shft, sign);
}
[[deprecated("Function 'lups_conf' is deprecated. Please use the "
             "'to_v16acc64_conf' variant instead.")]] INTRINSIC(v16acc64)
    lups_conf(v16uint16 a, int shft, int sign, crsat_t sat) {
  return to_v16acc64_conf(a, shft, sign, sat);
}
[[deprecated("Function 'lups' is deprecated. Please use the 'to_v16acc64' "
             "variant instead.")]] INTRINSIC(v16acc64)
    lups(v16uint16 a, int shft) {
  return to_v16acc64(a, shft);
}
[[deprecated("Function 'lups_conf' is deprecated. Please use the "
             "'to_v16acc64_conf' variant instead.")]] INTRINSIC(v16acc64)
    lups_conf(v16uint16 a, int shft, crsat_t sat) {
  return to_v16acc64_conf(a, shft, sat);
}
[[deprecated("Function 'lups' is deprecated. Please use the 'to_v16acc64' "
             "variant instead.")]] INTRINSIC(v16acc64)
    lups(v16int32 a, int shft, int sign) {
  return to_v16acc64(a, shft, sign);
}
[[deprecated("Function 'lups_conf' is deprecated. Please use the "
             "'to_v16acc64_conf' variant instead.")]] INTRINSIC(v16acc64)
    lups_conf(v16int32 a, int shft, int sign, crsat_t sat) {
  return to_v16acc64_conf(a, shft, sign, sat);
}
[[deprecated("Function 'lups' is deprecated. Please use the 'to_v16acc64' "
             "variant instead.")]] INTRINSIC(v16acc64)
    lups(v16int32 a, int shft) {
  return to_v16acc64(a, shft);
}
[[deprecated("Function 'lups_conf' is deprecated. Please use the "
             "'to_v16acc64_conf' variant instead.")]] INTRINSIC(v16acc64)
    lups_conf(v16int32 a, int shft, crsat_t sat) {
  return to_v16acc64_conf(a, shft, sat);
}

[[deprecated("Function 'lups' is deprecated. Please use the 'to_v16acc64' "
             "variant instead.")]] INTRINSIC(v16acc64)
    lups(v16uint32 a, int shft, int sign) {
  return to_v16acc64(a, shft, sign);
}
[[deprecated("Function 'lups_conf' is deprecated. Please use the "
             "'to_v16acc64_conf' variant instead.")]] INTRINSIC(v16acc64)
    lups_conf(v16uint32 a, int shft, int sign, crsat_t sat) {
  return to_v16acc64_conf(a, shft, sign, sat);
}
[[deprecated("Function 'lups' is deprecated. Please use the 'to_v16acc64' "
             "variant instead.")]] INTRINSIC(v16acc64)
    lups(v16uint32 a, int shft) {
  return to_v16acc64(a, shft);
}
[[deprecated("Function 'lups_conf' is deprecated. Please use the "
             "'to_v16acc64_conf' variant instead.")]] INTRINSIC(v16acc64)
    lups_conf(v16uint32 a, int shft, crsat_t sat) {
  return to_v16acc64_conf(a, shft, sat);
}

[[deprecated("Function 'sups' is deprecated. Please use the 'to_v32acc32' "
             "variant instead.")]] INTRINSIC(v32acc32)
    sups(v32int16 a, int shft, int sign) {
  return to_v32acc32(a, shft, sign);
}
[[deprecated("Function 'sups_conf' is deprecated. Please use the "
             "'to_v32acc32_conf' variant instead.")]] INTRINSIC(v32acc32)
    sups_conf(v32int16 a, int shft, int sign, crsat_t sat) {
  return to_v32acc32_conf(a, shft, sign, sat);
}
[[deprecated("Function 'sups' is deprecated. Please use the 'to_v32acc32' "
             "variant instead.")]] INTRINSIC(v32acc32)
    sups(v32int16 a, int shft) {
  return to_v32acc32(a, shft);
}
[[deprecated("Function 'sups_conf' is deprecated. Please use the "
             "'to_v32acc32_conf' variant instead.")]] INTRINSIC(v32acc32)
    sups_conf(v32int16 a, int shft, crsat_t sat) {
  return to_v32acc32_conf(a, shft, sat);
}

[[deprecated("Function 'sups' is deprecated. Please use the 'to_v32acc32' "
             "variant instead.")]] INTRINSIC(v32acc32)
    sups(v32uint16 a, int shft, int sign) {
  return to_v32acc32(a, shft, sign);
}
[[deprecated("Function 'sups_conf' is deprecated. Please use the "
             "'to_v32acc32_conf' variant instead.")]] INTRINSIC(v32acc32)
    sups_conf(v32uint16 a, int shft, int sign, crsat_t sat) {
  return to_v32acc32_conf(a, shft, sign, sat);
}
[[deprecated("Function 'sups' is deprecated. Please use the 'to_v32acc32' "
             "variant instead.")]] INTRINSIC(v32acc32)
    sups(v32uint16 a, int shft) {
  return to_v32acc32(a, shft);
}
[[deprecated("Function 'sups_conf' is deprecated. Please use the "
             "'to_v32acc32_conf' variant instead.")]] INTRINSIC(v32acc32)
    sups_conf(v32uint16 a, int shft, crsat_t sat) {
  return to_v32acc32_conf(a, shft, sat);
}
[[deprecated("Function 'sups' is deprecated. Please use the 'to_v64acc32' "
             "variant instead.")]] INTRINSIC(v64acc32)
    sups(v64int8 a, int shft, int sign) {
  return to_v64acc32(a, shft, sign);
}
[[deprecated("Function 'sups_conf' is deprecated. Please use the "
             "'to_v64acc32_conf' variant instead.")]] INTRINSIC(v64acc32)
    sups_conf(v64int8 a, int shft, int sign, crsat_t sat) {
  return to_v64acc32_conf(a, shft, sign, sat);
}
[[deprecated("Function 'sups' is deprecated. Please use the 'to_v64acc32' "
             "variant instead.")]] INTRINSIC(v64acc32)
    sups(v64int8 a, int shft) {
  return to_v64acc32(a, shft);
}
[[deprecated("Function 'sups_conf' is deprecated. Please use the "
             "'to_v64acc32_conf' variant instead.")]] INTRINSIC(v64acc32)
    sups_conf(v64int8 a, int shft, crsat_t sat) {
  return to_v64acc32_conf(a, shft, sat);
}

[[deprecated("Function 'sups' is deprecated. Please use the 'to_v64acc32' "
             "variant instead.")]] INTRINSIC(v64acc32)
    sups(v64uint8 a, int shft, int sign) {
  return to_v64acc32(a, shft, sign);
}
[[deprecated("Function 'sups_conf' is deprecated. Please use the "
             "'to_v64acc32_conf' variant instead.")]] INTRINSIC(v64acc32)
    sups_conf(v64uint8 a, int shft, int sign, crsat_t sat) {
  return to_v64acc32_conf(a, shft, sign, sat);
}
[[deprecated("Function 'sups' is deprecated. Please use the 'to_v64acc32' "
             "variant instead.")]] INTRINSIC(v64acc32)
    sups(v64uint8 a, int shft) {
  return to_v64acc32(a, shft);
}
[[deprecated("Function 'sups_conf' is deprecated. Please use the "
             "'to_v64acc32_conf' variant instead.")]] INTRINSIC(v64acc32)
    sups_conf(v64uint8 a, int shft, crsat_t sat) {
  return to_v64acc32_conf(a, shft, sat);
}

[[deprecated("Function 'lups' is deprecated. Please use the 'to_v32acc64' "
             "variant instead.")]] INTRINSIC(v32acc64)
    lups(v32int16 a, int shft, int sign) {
  return to_v32acc64(a, shft, sign);
}
[[deprecated("Function 'lups_conf' is deprecated. Please use the "
             "'to_v32acc64_conf' variant instead.")]] INTRINSIC(v32acc64)
    lups_conf(v32int16 a, int shft, int sign, crsat_t sat) {
  return to_v32acc64_conf(a, shft, sign, sat);
}
[[deprecated("Function 'lups' is deprecated. Please use the 'to_v32acc64' "
             "variant instead.")]] INTRINSIC(v32acc64)
    lups(v32int16 a, int shft) {
  return to_v32acc64(a, shft);
}
[[deprecated("Function 'lups_conf' is deprecated. Please use the "
             "'to_v32acc64_conf' variant instead.")]] INTRINSIC(v32acc64)
    lups_conf(v32int16 a, int shft, crsat_t sat) {
  return to_v32acc64_conf(a, shft, sat);
}

[[deprecated("Function 'lups' is deprecated. Please use the 'to_v32acc64' "
             "variant instead.")]] INTRINSIC(v32acc64)
    lups(v32uint16 a, int shft, int sign) {
  return to_v32acc64(a, shft, sign);
}
[[deprecated("Function 'lups_conf' is deprecated. Please use the "
             "'to_v32acc64_conf' variant instead.")]] INTRINSIC(v32acc64)
    lups_conf(v32uint16 a, int shft, int sign, crsat_t sat) {
  return to_v32acc64_conf(a, shft, sign, sat);
}
[[deprecated("Function 'lups' is deprecated. Please use the 'to_v32acc64' "
             "variant instead.")]] INTRINSIC(v32acc64)
    lups(v32uint16 a, int shft) {
  return to_v32acc64(a, shft);
}
[[deprecated("Function 'lups_conf' is deprecated. Please use the "
             "'to_v32acc64_conf' variant instead.")]] INTRINSIC(v32acc64)
    lups_conf(v32uint16 a, int shft, crsat_t sat) {
  return to_v32acc64_conf(a, shft, sat);
}
INTRINSIC(v32accfloat) to_v32accfloat(v32bfloat16 a) {
  return __builtin_aie4_v32bf16_to_v32accfloat(a);
}

[[deprecated("Function 'ups' is deprecated. Please use the 'to_v32accfloat' "
             "variant instead.")]] INTRINSIC(v32accfloat) ups(v32bfloat16 a) {
  return to_v32accfloat(a);
}

INTRINSIC(v64accfloat) to_v64accfloat(v64bfloat16 a) {
  return __builtin_aie4_v64bf16_to_v64accfloat(a);
}

INTRINSIC(v32accfloat) to_v32accfloat(v32float16 a) {
  return __builtin_aie4_v32float16_to_v32accfloat(a);
}

INTRINSIC(v64accfloat) to_v64accfloat(v64float16 a) {
  return __builtin_aie4_v64float16_to_v64accfloat(a);
}
#ifdef ME_HAS_FP6_FP4
INTRINSIC(v128float8) to_v128float8(v128float4 a) {
  return {__builtin_aie4_v128float4_to_v128float8(a.data)};
}
#endif // ME_HAS_FP6_FP4
INTRINSIC(v32accfloat) to_v32accfloat(v16float a) {
  return __builtin_aie4_v16float_to_v32accfloat(a);
}
[[deprecated("Function 'ups' is deprecated. Please use the 'to_v16float' "
             "variant instead.")]] INTRINSIC(v32accfloat) ups(v16float a) {
  return to_v32accfloat(a);
}

#endif // AIE4_UPS_H
