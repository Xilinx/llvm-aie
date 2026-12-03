//===-------------------- AIEngine AIE4 intrinsics --------------------------===
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2025-2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//

#ifndef AIE4_SRS_H
#define AIE4_SRS_H

//* Automatically generated file, do not edit! *
//

typedef unsigned int crsat_t;

typedef unsigned int crrnd_t;

INTRINSIC(v32int4) to_v32int4(v32acc32 acc, int shft, int sign) {
  return __builtin_aie4_I128_v32_acc32_srs(acc, shft, sign);
}
INTRINSIC(v32int4)
to_v32int4_conf(v32acc32 acc, int shft, int sign, crsat_t sat, crrnd_t rnd) {
  crsat_t prev_sat = get_sat();
  crrnd_t prev_rnd = get_rnd();
  set_satmode(sat);
  set_rnd(rnd);
  v32int4 r = to_v32int4(acc, shft, sign);
  set_satmode(prev_sat);
  set_rnd(prev_rnd);
  return r;
}
INTRINSIC(v32uint4) to_v32uint4(v32acc32 acc, int shft, int sign) {
  return __builtin_aie4_I128_v32_acc32_srs(acc, shft, sign);
}
INTRINSIC(v32uint4)
to_v32uint4_conf(v32acc32 acc, int shft, int sign, crsat_t sat, crrnd_t rnd) {
  crsat_t prev_sat = get_sat();
  crrnd_t prev_rnd = get_rnd();
  set_satmode(sat);
  set_rnd(rnd);
  v32uint4 r = to_v32uint4(acc, shft, sign);
  set_satmode(prev_sat);
  set_rnd(prev_rnd);
  return r;
}
INTRINSIC(v64int4) to_v64int4(v64acc32 acc, int shft, int sign) {
  return __builtin_aie4_I256_v64_acc32_srs(acc, shft, sign);
}
INTRINSIC(v64int4)
to_v64int4_conf(v64acc32 acc, int shft, int sign, crsat_t sat, crrnd_t rnd) {
  crsat_t prev_sat = get_sat();
  crrnd_t prev_rnd = get_rnd();
  set_satmode(sat);
  set_rnd(rnd);
  v64int4 r = to_v64int4(acc, shft, sign);
  set_satmode(prev_sat);
  set_rnd(prev_rnd);
  return r;
}
INTRINSIC(v64uint4) to_v64uint4(v64acc32 acc, int shft, int sign) {
  return __builtin_aie4_I256_v64_acc32_srs(acc, shft, sign);
}
INTRINSIC(v64uint4)
to_v64uint4_conf(v64acc32 acc, int shft, int sign, crsat_t sat, crrnd_t rnd) {
  crsat_t prev_sat = get_sat();
  crrnd_t prev_rnd = get_rnd();
  set_satmode(sat);
  set_rnd(rnd);
  v64uint4 r = to_v64uint4(acc, shft, sign);
  set_satmode(prev_sat);
  set_rnd(prev_rnd);
  return r;
}

INTRINSIC(v32int8) to_v32int8(v32acc32 acc, int shft, int sign) {
  return __builtin_aie4_I256_v32_acc32_srs(acc, shft, sign);
}
INTRINSIC(v32int8)
to_v32int8_conf(v32acc32 acc, int shft, int sign, crsat_t sat, crrnd_t rnd) {
  crsat_t prev_sat = get_sat();
  crrnd_t prev_rnd = get_rnd();
  set_satmode(sat);
  set_rnd(rnd);
  v32int8 r = to_v32int8(acc, shft, sign);
  set_satmode(prev_sat);
  set_rnd(prev_rnd);
  return r;
}
INTRINSIC(v32uint8) to_v32uint8(v32acc32 acc, int shft, int sign) {
  return __builtin_aie4_I256_v32_acc32_srs(acc, shft, sign);
}
INTRINSIC(v32uint8)
to_v32uint8_conf(v32acc32 acc, int shft, int sign, crsat_t sat, crrnd_t rnd) {
  crsat_t prev_sat = get_sat();
  crrnd_t prev_rnd = get_rnd();
  set_satmode(sat);
  set_rnd(rnd);
  v32uint8 r = to_v32uint8(acc, shft, sign);
  set_satmode(prev_sat);
  set_rnd(prev_rnd);
  return r;
}
INTRINSIC(v64int8) to_v64int8(v64acc32 acc, int shft, int sign) {
  return __builtin_aie4_I512_v64_acc32_srs(acc, shft, sign);
}
INTRINSIC(v64int8)
to_v64int8_conf(v64acc32 acc, int shft, int sign, crsat_t sat, crrnd_t rnd) {
  crsat_t prev_sat = get_sat();
  crrnd_t prev_rnd = get_rnd();
  set_satmode(sat);
  set_rnd(rnd);
  v64int8 r = to_v64int8(acc, shft, sign);
  set_satmode(prev_sat);
  set_rnd(prev_rnd);
  return r;
}
INTRINSIC(v64uint8) to_v64uint8(v64acc32 acc, int shft, int sign) {
  return __builtin_aie4_I512_v64_acc32_srs(acc, shft, sign);
}
INTRINSIC(v64uint8)
to_v64uint8_conf(v64acc32 acc, int shft, int sign, crsat_t sat, crrnd_t rnd) {
  crsat_t prev_sat = get_sat();
  crrnd_t prev_rnd = get_rnd();
  set_satmode(sat);
  set_rnd(rnd);
  v64uint8 r = to_v64uint8(acc, shft, sign);
  set_satmode(prev_sat);
  set_rnd(prev_rnd);
  return r;
}

INTRINSIC(v32int16) to_v32int16(v32acc32 acc, int shft, int sign) {
  return __builtin_aie4_I512_v32_acc32_srs(acc, shft, sign);
}
INTRINSIC(v32int16)
to_v32int16_conf(v32acc32 acc, int shft, int sign, crsat_t sat, crrnd_t rnd) {
  crsat_t prev_sat = get_sat();
  crrnd_t prev_rnd = get_rnd();
  set_satmode(sat);
  set_rnd(rnd);
  v32int16 r = to_v32int16(acc, shft, sign);
  set_satmode(prev_sat);
  set_rnd(prev_rnd);
  return r;
}
INTRINSIC(v32uint16) to_v32uint16(v32acc32 acc, int shft, int sign) {
  return __builtin_aie4_I512_v32_acc32_srs(acc, shft, sign);
}
INTRINSIC(v32uint16)
to_v32uint16_conf(v32acc32 acc, int shft, int sign, crsat_t sat, crrnd_t rnd) {
  crsat_t prev_sat = get_sat();
  crrnd_t prev_rnd = get_rnd();
  set_satmode(sat);
  set_rnd(rnd);
  v32uint16 r = to_v32uint16(acc, shft, sign);
  set_satmode(prev_sat);
  set_rnd(prev_rnd);
  return r;
}
INTRINSIC(v16int16) to_v16int16(v16acc32 acc, int shft, int sign) {
  return __builtin_aie4_I256_v16_acc32_srs(acc, shft, sign);
}
INTRINSIC(v16int16)
to_v16int16_conf(v16acc32 acc, int shft, int sign, crsat_t sat, crrnd_t rnd) {
  crsat_t prev_sat = get_sat();
  crrnd_t prev_rnd = get_rnd();
  set_satmode(sat);
  set_rnd(rnd);
  v16int16 r = to_v16int16(acc, shft, sign);
  set_satmode(prev_sat);
  set_rnd(prev_rnd);
  return r;
}
INTRINSIC(v16uint16) to_v16uint16(v16acc32 acc, int shft, int sign) {
  return __builtin_aie4_I256_v16_acc32_srs(acc, shft, sign);
}
INTRINSIC(v16uint16)
to_v16uint16_conf(v16acc32 acc, int shft, int sign, crsat_t sat, crrnd_t rnd) {
  crsat_t prev_sat = get_sat();
  crrnd_t prev_rnd = get_rnd();
  set_satmode(sat);
  set_rnd(rnd);
  v16uint16 r = to_v16uint16(acc, shft, sign);
  set_satmode(prev_sat);
  set_rnd(prev_rnd);
  return r;
}
INTRINSIC(v64int16) to_v64int16(v64acc32 acc, int shft, int sign) {
  return __builtin_aie4_I1024_v64_acc32_srs(acc, shft, sign);
}
INTRINSIC(v64int16)
to_v64int16_conf(v64acc32 acc, int shft, int sign, crsat_t sat, crrnd_t rnd) {
  crsat_t prev_sat = get_sat();
  crrnd_t prev_rnd = get_rnd();
  set_satmode(sat);
  set_rnd(rnd);
  v64int16 r = to_v64int16(acc, shft, sign);
  set_satmode(prev_sat);
  set_rnd(prev_rnd);
  return r;
}
INTRINSIC(v64uint16) to_v64uint16(v64acc32 acc, int shft, int sign) {
  return __builtin_aie4_I1024_v64_acc32_srs(acc, shft, sign);
}
INTRINSIC(v64uint16)
to_v64uint16_conf(v64acc32 acc, int shft, int sign, crsat_t sat, crrnd_t rnd) {
  crsat_t prev_sat = get_sat();
  crrnd_t prev_rnd = get_rnd();
  set_satmode(sat);
  set_rnd(rnd);
  v64uint16 r = to_v64uint16(acc, shft, sign);
  set_satmode(prev_sat);
  set_rnd(prev_rnd);
  return r;
}

INTRINSIC(v16int8) to_v16int8(v16acc64 acc, int shft, int sign) {
  return __builtin_aie4_I128_v16_acc64_srs(acc, shft, sign);
}
INTRINSIC(v16int8)
to_v16int8_conf(v16acc64 acc, int shft, int sign, crsat_t sat, crrnd_t rnd) {
  crsat_t prev_sat = get_sat();
  crrnd_t prev_rnd = get_rnd();
  set_satmode(sat);
  set_rnd(rnd);
  v16int8 r = to_v16int8(acc, shft, sign);
  set_satmode(prev_sat);
  set_rnd(prev_rnd);
  return r;
}
INTRINSIC(v16uint8) to_v16uint8(v16acc64 acc, int shft, int sign) {
  return __builtin_aie4_I128_v16_acc64_srs(acc, shft, sign);
}
INTRINSIC(v16uint8)
to_v16uint8_conf(v16acc64 acc, int shft, int sign, crsat_t sat, crrnd_t rnd) {
  crsat_t prev_sat = get_sat();
  crrnd_t prev_rnd = get_rnd();
  set_satmode(sat);
  set_rnd(rnd);
  v16uint8 r = to_v16uint8(acc, shft, sign);
  set_satmode(prev_sat);
  set_rnd(prev_rnd);
  return r;
}
INTRINSIC(v32int8) to_v32int8(v32acc64 acc, int shft, int sign) {
  return __builtin_aie4_I256_v32_acc64_srs(acc, shft, sign);
}
INTRINSIC(v32int8)
to_v32int8_conf(v32acc64 acc, int shft, int sign, crsat_t sat, crrnd_t rnd) {
  crsat_t prev_sat = get_sat();
  crrnd_t prev_rnd = get_rnd();
  set_satmode(sat);
  set_rnd(rnd);
  v32int8 r = to_v32int8(acc, shft, sign);
  set_satmode(prev_sat);
  set_rnd(prev_rnd);
  return r;
}
INTRINSIC(v32uint8) to_v32uint8(v32acc64 acc, int shft, int sign) {
  return __builtin_aie4_I256_v32_acc64_srs(acc, shft, sign);
}
INTRINSIC(v32uint8)
to_v32uint8_conf(v32acc64 acc, int shft, int sign, crsat_t sat, crrnd_t rnd) {
  crsat_t prev_sat = get_sat();
  crrnd_t prev_rnd = get_rnd();
  set_satmode(sat);
  set_rnd(rnd);
  v32uint8 r = to_v32uint8(acc, shft, sign);
  set_satmode(prev_sat);
  set_rnd(prev_rnd);
  return r;
}

INTRINSIC(v16int16) to_v16int16(v16acc64 acc, int shft, int sign) {
  return __builtin_aie4_I256_v16_acc64_srs(acc, shft, sign);
}
INTRINSIC(v16int16)
to_v16int16_conf(v16acc64 acc, int shft, int sign, crsat_t sat, crrnd_t rnd) {
  crsat_t prev_sat = get_sat();
  crrnd_t prev_rnd = get_rnd();
  set_satmode(sat);
  set_rnd(rnd);
  v16int16 r = to_v16int16(acc, shft, sign);
  set_satmode(prev_sat);
  set_rnd(prev_rnd);
  return r;
}
INTRINSIC(v16uint16) to_v16uint16(v16acc64 acc, int shft, int sign) {
  return __builtin_aie4_I256_v16_acc64_srs(acc, shft, sign);
}
INTRINSIC(v16uint16)
to_v16uint16_conf(v16acc64 acc, int shft, int sign, crsat_t sat, crrnd_t rnd) {
  crsat_t prev_sat = get_sat();
  crrnd_t prev_rnd = get_rnd();
  set_satmode(sat);
  set_rnd(rnd);
  v16uint16 r = to_v16uint16(acc, shft, sign);
  set_satmode(prev_sat);
  set_rnd(prev_rnd);
  return r;
}
INTRINSIC(v32int16) to_v32int16(v32acc64 acc, int shft, int sign) {
  return __builtin_aie4_I512_v32_acc64_srs(acc, shft, sign);
}
INTRINSIC(v32int16)
to_v32int16_conf(v32acc64 acc, int shft, int sign, crsat_t sat, crrnd_t rnd) {
  crsat_t prev_sat = get_sat();
  crrnd_t prev_rnd = get_rnd();
  set_satmode(sat);
  set_rnd(rnd);
  v32int16 r = to_v32int16(acc, shft, sign);
  set_satmode(prev_sat);
  set_rnd(prev_rnd);
  return r;
}
INTRINSIC(v32uint16) to_v32uint16(v32acc64 acc, int shft, int sign) {
  return __builtin_aie4_I512_v32_acc64_srs(acc, shft, sign);
}
INTRINSIC(v32uint16)
to_v32uint16_conf(v32acc64 acc, int shft, int sign, crsat_t sat, crrnd_t rnd) {
  crsat_t prev_sat = get_sat();
  crrnd_t prev_rnd = get_rnd();
  set_satmode(sat);
  set_rnd(rnd);
  v32uint16 r = to_v32uint16(acc, shft, sign);
  set_satmode(prev_sat);
  set_rnd(prev_rnd);
  return r;
}
INTRINSIC(v16int32) to_v16int32(v16acc64 acc, int shft, int sign) {
  return __builtin_aie4_I512_v16_acc64_srs(acc, shft, sign);
}
INTRINSIC(v16int32)
to_v16int32_conf(v16acc64 acc, int shft, int sign, crsat_t sat, crrnd_t rnd) {
  crsat_t prev_sat = get_sat();
  crrnd_t prev_rnd = get_rnd();
  set_satmode(sat);
  set_rnd(rnd);
  v16int32 r = to_v16int32(acc, shft, sign);
  set_satmode(prev_sat);
  set_rnd(prev_rnd);
  return r;
}
INTRINSIC(v16uint32) to_v16uint32(v16acc64 acc, int shft, int sign) {
  return __builtin_aie4_I512_v16_acc64_srs(acc, shft, sign);
}
INTRINSIC(v16uint32)
to_v16uint32_conf(v16acc64 acc, int shft, int sign, crsat_t sat, crrnd_t rnd) {
  crsat_t prev_sat = get_sat();
  crrnd_t prev_rnd = get_rnd();
  set_satmode(sat);
  set_rnd(rnd);
  v16uint32 r = to_v16uint32(acc, shft, sign);
  set_satmode(prev_sat);
  set_rnd(prev_rnd);
  return r;
}
INTRINSIC(v8int32) to_v8int32(v8acc64 acc, int shft, int sign) {
  return __builtin_aie4_I256_v8_acc64_srs(acc, shft, sign);
}
INTRINSIC(v8int32)
to_v8int32_conf(v8acc64 acc, int shft, int sign, crsat_t sat, crrnd_t rnd) {
  crsat_t prev_sat = get_sat();
  crrnd_t prev_rnd = get_rnd();
  set_satmode(sat);
  set_rnd(rnd);
  v8int32 r = to_v8int32(acc, shft, sign);
  set_satmode(prev_sat);
  set_rnd(prev_rnd);
  return r;
}
INTRINSIC(v8uint32) to_v8uint32(v8acc64 acc, int shft, int sign) {
  return __builtin_aie4_I256_v8_acc64_srs(acc, shft, sign);
}
INTRINSIC(v8uint32)
to_v8uint32_conf(v8acc64 acc, int shft, int sign, crsat_t sat, crrnd_t rnd) {
  crsat_t prev_sat = get_sat();
  crrnd_t prev_rnd = get_rnd();
  set_satmode(sat);
  set_rnd(rnd);
  v8uint32 r = to_v8uint32(acc, shft, sign);
  set_satmode(prev_sat);
  set_rnd(prev_rnd);
  return r;
}
INTRINSIC(v32int32) to_v32int32(v32acc64 acc, int shft, int sign) {
  return __builtin_aie4_I1024_v32_acc64_srs(acc, shft, sign);
}
INTRINSIC(v32int32)
to_v32int32_conf(v32acc64 acc, int shft, int sign, crsat_t sat, crrnd_t rnd) {
  crsat_t prev_sat = get_sat();
  crrnd_t prev_rnd = get_rnd();
  set_satmode(sat);
  set_rnd(rnd);
  v32int32 r = to_v32int32(acc, shft, sign);
  set_satmode(prev_sat);
  set_rnd(prev_rnd);
  return r;
}
INTRINSIC(v32uint32) to_v32uint32(v32acc64 acc, int shft, int sign) {
  return __builtin_aie4_I1024_v32_acc64_srs(acc, shft, sign);
}
INTRINSIC(v32uint32)
to_v32uint32_conf(v32acc64 acc, int shft, int sign, crsat_t sat, crrnd_t rnd) {
  crsat_t prev_sat = get_sat();
  crrnd_t prev_rnd = get_rnd();
  set_satmode(sat);
  set_rnd(rnd);
  v32uint32 r = to_v32uint32(acc, shft, sign);
  set_satmode(prev_sat);
  set_rnd(prev_rnd);
  return r;
}
INTRINSIC(v32int4) to_v32int4(v32acc32 acc, int shft) {
  return to_v32int4(acc, shft, __SIGN_SIGNED);
}
INTRINSIC(v32uint4) to_v32uint4(v32acc32 acc, int shft) {
  return to_v32uint4(acc, shft, __SIGN_UNSIGNED);
}
INTRINSIC(v64int4) to_v64int4(v64acc32 acc, int shft) {
  return to_v64int4(acc, shft, __SIGN_SIGNED);
}
INTRINSIC(v64uint4) to_v64uint4(v64acc32 acc, int shft) {
  return to_v64uint4(acc, shft, __SIGN_UNSIGNED);
}

INTRINSIC(v32int8) to_v32int8(v32acc32 acc, int shft) {
  return to_v32int8(acc, shft, __SIGN_SIGNED);
}
INTRINSIC(v32uint8) to_v32uint8(v32acc32 acc, int shft) {
  return to_v32uint8(acc, shft, __SIGN_UNSIGNED);
}
INTRINSIC(v64int8) to_v64int8(v64acc32 acc, int shft) {
  return to_v64int8(acc, shft, __SIGN_SIGNED);
}
INTRINSIC(v64uint8) to_v64uint8(v64acc32 acc, int shft) {
  return to_v64uint8(acc, shft, __SIGN_UNSIGNED);
}

INTRINSIC(v32int16) to_v32int16(v32acc32 acc, int shft) {
  return to_v32int16(acc, shft, __SIGN_SIGNED);
}
INTRINSIC(v32uint16) to_v32uint16(v32acc32 acc, int shft) {
  return to_v32uint16(acc, shft, __SIGN_UNSIGNED);
}
INTRINSIC(v16int16) to_v16int16(v16acc32 acc, int shft) {
  return to_v16int16(acc, shft, __SIGN_SIGNED);
}
INTRINSIC(v16uint16) to_v16uint16(v16acc32 acc, int shft) {
  return to_v16uint16(acc, shft, __SIGN_UNSIGNED);
}
INTRINSIC(v64int16) to_v64int16(v64acc32 acc, int shft) {
  return to_v64int16(acc, shft, __SIGN_SIGNED);
}
INTRINSIC(v64uint16) to_v64uint16(v64acc32 acc, int shft) {
  return to_v64uint16(acc, shft, __SIGN_UNSIGNED);
}

INTRINSIC(v16int8) to_v16int8(v16acc64 acc, int shft) {
  return to_v16int8(acc, shft, __SIGN_SIGNED);
}
INTRINSIC(v16uint8) to_v16uint8(v16acc64 acc, int shft) {
  return to_v16uint8(acc, shft, __SIGN_UNSIGNED);
}
INTRINSIC(v32int8) to_v32int8(v32acc64 acc, int shft) {
  return to_v32int8(acc, shft, __SIGN_SIGNED);
}
INTRINSIC(v32uint8) to_v32uint8(v32acc64 acc, int shft) {
  return to_v32uint8(acc, shft, __SIGN_UNSIGNED);
}

INTRINSIC(v16int16) to_v16int16(v16acc64 acc, int shft) {
  return to_v16int16(acc, shft, __SIGN_SIGNED);
}
INTRINSIC(v16uint16) to_v16uint16(v16acc64 acc, int shft) {
  return to_v16uint16(acc, shft, __SIGN_UNSIGNED);
}
INTRINSIC(v32int16) to_v32int16(v32acc64 acc, int shft) {
  return to_v32int16(acc, shft, __SIGN_SIGNED);
}
INTRINSIC(v32uint16) to_v32uint16(v32acc64 acc, int shft) {
  return to_v32uint16(acc, shft, __SIGN_UNSIGNED);
}
INTRINSIC(v16int32) to_v16int32(v16acc64 acc, int shft) {
  return to_v16int32(acc, shft, __SIGN_SIGNED);
}
INTRINSIC(v16uint32) to_v16uint32(v16acc64 acc, int shft) {
  return to_v16uint32(acc, shft, __SIGN_UNSIGNED);
}
INTRINSIC(v8int32) to_v8int32(v8acc64 acc, int shft) {
  return to_v8int32(acc, shft, __SIGN_SIGNED);
}
INTRINSIC(v8uint32) to_v8uint32(v8acc64 acc, int shft) {
  return to_v8uint32(acc, shft, __SIGN_UNSIGNED);
}
INTRINSIC(v32int32) to_v32int32(v32acc64 acc, int shft) {
  return to_v32int32(acc, shft, __SIGN_SIGNED);
}
INTRINSIC(v32uint32) to_v32uint32(v32acc64 acc, int shft) {
  return to_v32uint32(acc, shft, __SIGN_UNSIGNED);
}
INTRINSIC(v32int4) to_v32int4(v32int32 acc, int shft, int sign) {
  return __builtin_aie4_I128_v32_acc32_srs(acc, shft, sign);
}
INTRINSIC(v32int4)
to_v32int4_conf(v32int32 acc, int shft, int sign, crsat_t sat, crrnd_t rnd) {
  crsat_t prev_sat = get_sat();
  crrnd_t prev_rnd = get_rnd();
  set_satmode(sat);
  set_rnd(rnd);
  v32int4 r = to_v32int4(acc, shft, sign);
  set_satmode(prev_sat);
  set_rnd(prev_rnd);
  return r;
}
INTRINSIC(v32uint4) to_v32uint4(v32uint32 acc, int shft, int sign) {
  return __builtin_aie4_I128_v32_acc32_srs(acc, shft, sign);
}
INTRINSIC(v32uint4)
to_v32uint4_conf(v32uint32 acc, int shft, int sign, crsat_t sat, crrnd_t rnd) {
  crsat_t prev_sat = get_sat();
  crrnd_t prev_rnd = get_rnd();
  set_satmode(sat);
  set_rnd(rnd);
  v32uint4 r = to_v32uint4(acc, shft, sign);
  set_satmode(prev_sat);
  set_rnd(prev_rnd);
  return r;
}

INTRINSIC(v32int8) to_v32int8(v32int32 acc, int shft, int sign) {
  return __builtin_aie4_I256_v32_acc32_srs(acc, shft, sign);
}
INTRINSIC(v32int8)
to_v32int8_conf(v32int32 acc, int shft, int sign, crsat_t sat, crrnd_t rnd) {
  crsat_t prev_sat = get_sat();
  crrnd_t prev_rnd = get_rnd();
  set_satmode(sat);
  set_rnd(rnd);
  v32int8 r = to_v32int8(acc, shft, sign);
  set_satmode(prev_sat);
  set_rnd(prev_rnd);
  return r;
}
INTRINSIC(v32uint8) to_v32uint8(v32uint32 acc, int shft, int sign) {
  return __builtin_aie4_I256_v32_acc32_srs(acc, shft, sign);
}
INTRINSIC(v32uint8)
to_v32uint8_conf(v32uint32 acc, int shft, int sign, crsat_t sat, crrnd_t rnd) {
  crsat_t prev_sat = get_sat();
  crrnd_t prev_rnd = get_rnd();
  set_satmode(sat);
  set_rnd(rnd);
  v32uint8 r = to_v32uint8(acc, shft, sign);
  set_satmode(prev_sat);
  set_rnd(prev_rnd);
  return r;
}

INTRINSIC(v32int16) to_v32int16(v32int32 acc, int shft, int sign) {
  return __builtin_aie4_I512_v32_acc32_srs(acc, shft, sign);
}
INTRINSIC(v32int16)
to_v32int16_conf(v32int32 acc, int shft, int sign, crsat_t sat, crrnd_t rnd) {
  crsat_t prev_sat = get_sat();
  crrnd_t prev_rnd = get_rnd();
  set_satmode(sat);
  set_rnd(rnd);
  v32int16 r = to_v32int16(acc, shft, sign);
  set_satmode(prev_sat);
  set_rnd(prev_rnd);
  return r;
}
INTRINSIC(v32uint16) to_v32uint16(v32uint32 acc, int shft, int sign) {
  return __builtin_aie4_I512_v32_acc32_srs(acc, shft, sign);
}
INTRINSIC(v32uint16)
to_v32uint16_conf(v32uint32 acc, int shft, int sign, crsat_t sat, crrnd_t rnd) {
  crsat_t prev_sat = get_sat();
  crrnd_t prev_rnd = get_rnd();
  set_satmode(sat);
  set_rnd(rnd);
  v32uint16 r = to_v32uint16(acc, shft, sign);
  set_satmode(prev_sat);
  set_rnd(prev_rnd);
  return r;
}
INTRINSIC(v16int16) to_v16int16(v16int32 acc, int shft, int sign) {
  return __builtin_aie4_I256_v16_acc32_srs(acc, shft, sign);
}
INTRINSIC(v16int16)
to_v16int16_conf(v16int32 acc, int shft, int sign, crsat_t sat, crrnd_t rnd) {
  crsat_t prev_sat = get_sat();
  crrnd_t prev_rnd = get_rnd();
  set_satmode(sat);
  set_rnd(rnd);
  v16int16 r = to_v16int16(acc, shft, sign);
  set_satmode(prev_sat);
  set_rnd(prev_rnd);
  return r;
}
INTRINSIC(v16uint16) to_v16uint16(v16uint32 acc, int shft, int sign) {
  return __builtin_aie4_I256_v16_acc32_srs(acc, shft, sign);
}
INTRINSIC(v16uint16)
to_v16uint16_conf(v16uint32 acc, int shft, int sign, crsat_t sat, crrnd_t rnd) {
  crsat_t prev_sat = get_sat();
  crrnd_t prev_rnd = get_rnd();
  set_satmode(sat);
  set_rnd(rnd);
  v16uint16 r = to_v16uint16(acc, shft, sign);
  set_satmode(prev_sat);
  set_rnd(prev_rnd);
  return r;
}

INTRINSIC(v16int8) to_v16int8(v16int64 acc, int shft, int sign) {
  return __builtin_aie4_I128_v32_acc32_srs(acc, shft, sign);
}
INTRINSIC(v16int8)
to_v16int8_conf(v16int64 acc, int shft, int sign, crsat_t sat, crrnd_t rnd) {
  crsat_t prev_sat = get_sat();
  crrnd_t prev_rnd = get_rnd();
  set_satmode(sat);
  set_rnd(rnd);
  v16int8 r = to_v16int8(acc, shft, sign);
  set_satmode(prev_sat);
  set_rnd(prev_rnd);
  return r;
}
INTRINSIC(v16uint8) to_v16uint8(v16uint64 acc, int shft, int sign) {
  return __builtin_aie4_I128_v32_acc32_srs(acc, shft, sign);
}
INTRINSIC(v16uint8)
to_v16uint8_conf(v16uint64 acc, int shft, int sign, crsat_t sat, crrnd_t rnd) {
  crsat_t prev_sat = get_sat();
  crrnd_t prev_rnd = get_rnd();
  set_satmode(sat);
  set_rnd(rnd);
  v16uint8 r = to_v16uint8(acc, shft, sign);
  set_satmode(prev_sat);
  set_rnd(prev_rnd);
  return r;
}

INTRINSIC(v16int16) to_v16int16(v16int64 acc, int shft, int sign) {
  return __builtin_aie4_I256_v32_acc32_srs(acc, shft, sign);
}
INTRINSIC(v16int16)
to_v16int16_conf(v16int64 acc, int shft, int sign, crsat_t sat, crrnd_t rnd) {
  crsat_t prev_sat = get_sat();
  crrnd_t prev_rnd = get_rnd();
  set_satmode(sat);
  set_rnd(rnd);
  v16int16 r = to_v16int16(acc, shft, sign);
  set_satmode(prev_sat);
  set_rnd(prev_rnd);
  return r;
}
INTRINSIC(v16uint16) to_v16uint16(v16uint64 acc, int shft, int sign) {
  return __builtin_aie4_I256_v32_acc32_srs(acc, shft, sign);
}
INTRINSIC(v16uint16)
to_v16uint16_conf(v16uint64 acc, int shft, int sign, crsat_t sat, crrnd_t rnd) {
  crsat_t prev_sat = get_sat();
  crrnd_t prev_rnd = get_rnd();
  set_satmode(sat);
  set_rnd(rnd);
  v16uint16 r = to_v16uint16(acc, shft, sign);
  set_satmode(prev_sat);
  set_rnd(prev_rnd);
  return r;
}

INTRINSIC(v16int32) to_v16int32(v16int64 acc, int shft, int sign) {
  return __builtin_aie4_I512_v32_acc32_srs(acc, shft, sign);
}
INTRINSIC(v16int32)
to_v16int32_conf(v16int64 acc, int shft, int sign, crsat_t sat, crrnd_t rnd) {
  crsat_t prev_sat = get_sat();
  crrnd_t prev_rnd = get_rnd();
  set_satmode(sat);
  set_rnd(rnd);
  v16int32 r = to_v16int32(acc, shft, sign);
  set_satmode(prev_sat);
  set_rnd(prev_rnd);
  return r;
}
INTRINSIC(v16uint32) to_v16uint32(v16uint64 acc, int shft, int sign) {
  return __builtin_aie4_I512_v32_acc32_srs(acc, shft, sign);
}
INTRINSIC(v16uint32)
to_v16uint32_conf(v16uint64 acc, int shft, int sign, crsat_t sat, crrnd_t rnd) {
  crsat_t prev_sat = get_sat();
  crrnd_t prev_rnd = get_rnd();
  set_satmode(sat);
  set_rnd(rnd);
  v16uint32 r = to_v16uint32(acc, shft, sign);
  set_satmode(prev_sat);
  set_rnd(prev_rnd);
  return r;
}
INTRINSIC(v8int32) to_v8int32(v8int64 acc, int shft, int sign) {
  return __builtin_aie4_I256_v16_acc32_srs(acc, shft, sign);
}
INTRINSIC(v8int32)
to_v8int32_conf(v8int64 acc, int shft, int sign, crsat_t sat, crrnd_t rnd) {
  crsat_t prev_sat = get_sat();
  crrnd_t prev_rnd = get_rnd();
  set_satmode(sat);
  set_rnd(rnd);
  v8int32 r = to_v8int32(acc, shft, sign);
  set_satmode(prev_sat);
  set_rnd(prev_rnd);
  return r;
}
INTRINSIC(v8uint32) to_v8uint32(v8uint64 acc, int shft, int sign) {
  return __builtin_aie4_I256_v16_acc32_srs(acc, shft, sign);
}
INTRINSIC(v8uint32)
to_v8uint32_conf(v8uint64 acc, int shft, int sign, crsat_t sat, crrnd_t rnd) {
  crsat_t prev_sat = get_sat();
  crrnd_t prev_rnd = get_rnd();
  set_satmode(sat);
  set_rnd(rnd);
  v8uint32 r = to_v8uint32(acc, shft, sign);
  set_satmode(prev_sat);
  set_rnd(prev_rnd);
  return r;
}

INTRINSIC(v32int4) to_v32int4(v32int32 acc, int shft) {
  return to_v32int4(acc, shft, __SIGN_SIGNED);
}
INTRINSIC(v32uint4) to_v32uint4(v32uint32 acc, int shft) {
  return to_v32uint4(acc, shft, __SIGN_UNSIGNED);
}

INTRINSIC(v32int8) to_v32int8(v32int32 acc, int shft) {
  return to_v32int8(acc, shft, __SIGN_SIGNED);
}
INTRINSIC(v32uint8) to_v32uint8(v32uint32 acc, int shft) {
  return to_v32uint8(acc, shft, __SIGN_UNSIGNED);
}

INTRINSIC(v32int16) to_v32int16(v32int32 acc, int shft) {
  return to_v32int16(acc, shft, __SIGN_SIGNED);
}
INTRINSIC(v32uint16) to_v32uint16(v32uint32 acc, int shft) {
  return to_v32uint16(acc, shft, __SIGN_UNSIGNED);
}
INTRINSIC(v16int16) to_v16int16(v16int32 acc, int shft) {
  return to_v16int16(acc, shft, __SIGN_SIGNED);
}
INTRINSIC(v16uint16) to_v16uint16(v16uint32 acc, int shft) {
  return to_v16uint16(acc, shft, __SIGN_UNSIGNED);
}

INTRINSIC(v16int8) to_v16int8(v16int64 acc, int shft) {
  return to_v16int8(acc, shft, __SIGN_SIGNED);
}
INTRINSIC(v16uint8) to_v16uint8(v16uint64 acc, int shft) {
  return to_v16uint8(acc, shft, __SIGN_UNSIGNED);
}

INTRINSIC(v16int16) to_v16int16(v16int64 acc, int shft) {
  return to_v16int16(acc, shft, __SIGN_SIGNED);
}
INTRINSIC(v16uint16) to_v16uint16(v16uint64 acc, int shft) {
  return to_v16uint16(acc, shft, __SIGN_UNSIGNED);
}

INTRINSIC(v16int32) to_v16int32(v16int64 acc, int shft) {
  return to_v16int32(acc, shft, __SIGN_SIGNED);
}
INTRINSIC(v16uint32) to_v16uint32(v16uint64 acc, int shft) {
  return to_v16uint32(acc, shft, __SIGN_UNSIGNED);
}
INTRINSIC(v8int32) to_v8int32(v8int64 acc, int shft) {
  return to_v8int32(acc, shft, __SIGN_SIGNED);
}
INTRINSIC(v8uint32) to_v8uint32(v8uint64 acc, int shft) {
  return to_v8uint32(acc, shft, __SIGN_UNSIGNED);
}
#ifdef ME_HAS_MX6
INTRINSIC(v64mx6) to_v64mx6(v64accfloat a) {
  v64mx6 res;
  __builtin_aie4_v64accfloat_to_v64mx6(
      a, (v8int32 &)res.mantissaX, (v2int32 &)res.signXS,
      (int32 &)res.tileShiftXP, (int32 &)res.exponentXEG);
  return res;
}
INTRINSIC(v64mx6) to_v64mx6_conf(v64accfloat a, crrnd_t rnd) {
  crrnd_t prev_rnd = get_rnd();
  set_rnd(rnd);
  v64mx6 r = to_v64mx6(a);
  set_rnd(prev_rnd);
  return r;
}
INTRINSIC(v64mx6b) to_v64mx6b(v64accfloat a) {
  v64mx6b res;
  __builtin_aie4_v64accfloat_to_v64mx6b(
      a, (v8int32 &)res.mantissaX, (v2int32 &)res.signXS,
      (int32 &)res.tileShiftXP, (int32 &)res.exponentXEG);
  return res;
}
INTRINSIC(v64mx6b) to_v64mx6b_conf(v64accfloat a, crrnd_t rnd) {
  crrnd_t prev_rnd = get_rnd();
  set_rnd(rnd);
  v64mx6b r = to_v64mx6b(a);
  set_rnd(prev_rnd);
  return r;
}
INTRINSIC(v32mx6) to_v32mx6(v32accfloat a) {
  v32mx6 res;
  __builtin_aie4_v32accfloat_to_v32mx6(
      a, (v4int32 &)res.mantissaX, (int32 &)res.signXS,
      (int16_t &)res.tileShiftXP, (int16_t &)res.exponentXEG);
  return res;
}
INTRINSIC(v32mx6) to_v32mx6_conf(v32accfloat a, crrnd_t rnd) {
  crrnd_t prev_rnd = get_rnd();
  set_rnd(rnd);
  v32mx6 r = to_v32mx6(a);
  set_rnd(prev_rnd);
  return r;
}
INTRINSIC(v32mx6b) to_v32mx6b(v32accfloat a) {
  v32mx6b res;
  __builtin_aie4_v32accfloat_to_v32mx6b(
      a, (v4int32 &)res.mantissaX, (int32 &)res.signXS,
      (int16_t &)res.tileShiftXP, (int16_t &)res.exponentXEG);
  return res;
}
INTRINSIC(v32mx6b) to_v32mx6b_conf(v32accfloat a, crrnd_t rnd) {
  crrnd_t prev_rnd = get_rnd();
  set_rnd(rnd);
  v32mx6b r = to_v32mx6b(a);
  set_rnd(prev_rnd);
  return r;
}
#endif // ME_HAS_MX6
INTRINSIC(v16bfloat16) to_v16bfloat16(v16accfloat a) {
  return __builtin_aie4_v16accfloat_to_v16bfloat16((v16accfloat)a);
}
INTRINSIC(v16bfloat16) to_v16bfloat16_conf(v16accfloat a, crrnd_t rnd) {
  crrnd_t prev_rnd = get_rnd();
  set_rnd(rnd);
  v16bfloat16 r = to_v16bfloat16(a);
  set_rnd(prev_rnd);
  return r;
}
INTRINSIC(v32bfloat16) to_v32bfloat16(v32accfloat a) {
  return __builtin_aie4_v32accfloat_to_v32bfloat16((v32accfloat)a);
}
INTRINSIC(v32bfloat16) to_v32bfloat16_conf(v32accfloat a, crrnd_t rnd) {
  crrnd_t prev_rnd = get_rnd();
  set_rnd(rnd);
  v32bfloat16 r = to_v32bfloat16(a);
  set_rnd(prev_rnd);
  return r;
}
INTRINSIC(v64bfloat16) to_v64bfloat16(v64accfloat a) {
  return __builtin_aie4_v64accfloat_to_v64bfloat16((v64accfloat)a);
}
INTRINSIC(v64bfloat16) to_v64bfloat16_conf(v64accfloat a, crrnd_t rnd) {
  crrnd_t prev_rnd = get_rnd();
  set_rnd(rnd);
  v64bfloat16 r = to_v64bfloat16(a);
  set_rnd(prev_rnd);
  return r;
}

INTRINSIC(v16float16) to_v16float16(v16accfloat a) {
  return __builtin_aie4_v16accfloat_to_v16float16((v16accfloat)a);
}
INTRINSIC(v16float16) to_v16float16_conf(v16accfloat a, crrnd_t rnd) {
  crrnd_t prev_rnd = get_rnd();
  set_rnd(rnd);
  v16float16 r = to_v16float16(a);
  set_rnd(prev_rnd);
  return r;
}
INTRINSIC(v32float16) to_v32float16(v32accfloat a) {
  return __builtin_aie4_v32accfloat_to_v32float16((v32accfloat)a);
}
INTRINSIC(v32float16) to_v32float16_conf(v32accfloat a, crrnd_t rnd) {
  crrnd_t prev_rnd = get_rnd();
  set_rnd(rnd);
  v32float16 r = to_v32float16(a);
  set_rnd(prev_rnd);
  return r;
}
INTRINSIC(v64float16) to_v64float16(v64accfloat a) {
  return __builtin_aie4_v64accfloat_to_v64float16((v64accfloat)a);
}
INTRINSIC(v64float16) to_v64float16_conf(v64accfloat a, crrnd_t rnd) {
  crrnd_t prev_rnd = get_rnd();
  set_rnd(rnd);
  v64float16 r = to_v64float16(a);
  set_rnd(prev_rnd);
  return r;
}

INTRINSIC(v16bfloat16) to_v16bfloat16(v16float a) {
  return __builtin_aie4_v16accfloat_to_v16bfloat16((v16accfloat)a);
}
INTRINSIC(v16bfloat16) to_v16bfloat16_conf(v16float a, crrnd_t rnd) {
  crrnd_t prev_rnd = get_rnd();
  set_rnd(rnd);
  v16bfloat16 r = to_v16bfloat16(a);
  set_rnd(prev_rnd);
  return r;
}
INTRINSIC(v32bfloat16) to_v32bfloat16(v32float a) {
  return __builtin_aie4_v32accfloat_to_v32bfloat16((v32accfloat)a);
}
INTRINSIC(v32bfloat16) to_v32bfloat16_conf(v32float a, crrnd_t rnd) {
  crrnd_t prev_rnd = get_rnd();
  set_rnd(rnd);
  v32bfloat16 r = to_v32bfloat16(a);
  set_rnd(prev_rnd);
  return r;
}
INTRINSIC(v64bfloat16) to_v64bfloat16(v64float a) {
  return __builtin_aie4_v64accfloat_to_v64bfloat16((v64accfloat)a);
}
INTRINSIC(v64bfloat16) to_v64bfloat16_conf(v64float a, crrnd_t rnd) {
  crrnd_t prev_rnd = get_rnd();
  set_rnd(rnd);
  v64bfloat16 r = to_v64bfloat16(a);
  set_rnd(prev_rnd);
  return r;
}

INTRINSIC(v16float16) to_v16float16(v16float a) {
  return __builtin_aie4_v16accfloat_to_v16float16((v16accfloat)a);
}
INTRINSIC(v16float16) to_v16float16_conf(v16float a, crrnd_t rnd) {
  crrnd_t prev_rnd = get_rnd();
  set_rnd(rnd);
  v16float16 r = to_v16float16(a);
  set_rnd(prev_rnd);
  return r;
}
INTRINSIC(v32float16) to_v32float16(v32float a) {
  return __builtin_aie4_v32accfloat_to_v32float16((v32accfloat)a);
}
INTRINSIC(v32float16) to_v32float16_conf(v32float a, crrnd_t rnd) {
  crrnd_t prev_rnd = get_rnd();
  set_rnd(rnd);
  v32float16 r = to_v32float16(a);
  set_rnd(prev_rnd);
  return r;
}
INTRINSIC(v64float16) to_v64float16(v64float a) {
  return __builtin_aie4_v64accfloat_to_v64float16((v64accfloat)a);
}
INTRINSIC(v64float16) to_v64float16_conf(v64float a, crrnd_t rnd) {
  crrnd_t prev_rnd = get_rnd();
  set_rnd(rnd);
  v64float16 r = to_v64float16(a);
  set_rnd(prev_rnd);
  return r;
}
INTRINSIC(v32float8) to_v32float8(v32accfloat a, uint6_t shft) {
  return {__builtin_aie4_v32accfloat_to_v32float8((v32accfloat)a, shft)};
}
INTRINSIC(v32float8)
to_v32float8_conf(v32accfloat a, uint6_t shft, crrnd_t rnd) {
  crrnd_t prev_rnd = get_rnd();
  set_rnd(rnd);
  v32float8 r = to_v32float8(a, shft);
  set_rnd(prev_rnd);
  return r;
}
INTRINSIC(v32float8) to_v32float8(v32accfloat a) { return to_v32float8(a, 0); }
INTRINSIC(v32float8) to_v32float8_conf(v32accfloat a, crrnd_t rnd) {
  return to_v32float8_conf(a, 0, rnd);
}
INTRINSIC(v64float8) to_v64float8(v64accfloat a, uint6_t shft) {
  return {__builtin_aie4_v64accfloat_to_v64float8((v64accfloat)a, shft)};
}
INTRINSIC(v64float8)
to_v64float8_conf(v64accfloat a, uint6_t shft, crrnd_t rnd) {
  crrnd_t prev_rnd = get_rnd();
  set_rnd(rnd);
  v64float8 r = to_v64float8(a, shft);
  set_rnd(prev_rnd);
  return r;
}
INTRINSIC(v64float8) to_v64float8(v64accfloat a) { return to_v64float8(a, 0); }
INTRINSIC(v64float8) to_v64float8_conf(v64accfloat a, crrnd_t rnd) {
  return to_v64float8_conf(a, 0, rnd);
}
INTRINSIC(v64float8) to_v64float8(v64float16 a) {
  return {__builtin_aie4_v64float16_to_v64float8((v64float16)a)};
}
INTRINSIC(v64float8)
to_v64float8_conf(v64float16 a, crrnd_t rnd) {
  crrnd_t prev_rnd = get_rnd();
  set_rnd(rnd);
  v64float8 r = to_v64float8(a);
  set_rnd(prev_rnd);
  return r;
}
INTRINSIC(v64float8) to_v64float8(v64bfloat16 a, uint6_t shft) {
  return {__builtin_aie4_v64bfloat16_to_v64float8((v64bfloat16)a, shft)};
}
INTRINSIC(v64float8)
to_v64float8_conf(v64bfloat16 a, uint6_t shft, crrnd_t rnd) {
  crrnd_t prev_rnd = get_rnd();
  set_rnd(rnd);
  v64float8 r = to_v64float8(a, shft);
  set_rnd(prev_rnd);
  return r;
}
INTRINSIC(v64float8) to_v64float8(v64bfloat16 a) { return to_v64float8(a, 0); }
INTRINSIC(v64float8) to_v64float8_conf(v64bfloat16 a, crrnd_t rnd) {
  return to_v64float8_conf(a, 0, rnd);
}

INTRINSIC(v32float8) to_v32float8(v32float a, uint6_t shft) {
  return {__builtin_aie4_v32accfloat_to_v32float8((v32accfloat)a, shft)};
}
INTRINSIC(v32float8) to_v32float8_conf(v32float a, uint6_t shft, crrnd_t rnd) {
  crrnd_t prev_rnd = get_rnd();
  set_rnd(rnd);
  v32float8 r = to_v32float8(a, shft);
  set_rnd(prev_rnd);
  return r;
}
INTRINSIC(v32float8) to_v32float8(v32float a) { return to_v32float8(a, 0); }
INTRINSIC(v32float8) to_v32float8_conf(v32float a, crrnd_t rnd) {
  return to_v32float8_conf(a, 0, rnd);
}
INTRINSIC(v64float8) to_v64float8(v64float a, uint6_t shft) {
  return {__builtin_aie4_v64accfloat_to_v64float8((v64accfloat)a, shft)};
}
INTRINSIC(v64float8) to_v64float8_conf(v64float a, uint6_t shft, crrnd_t rnd) {
  crrnd_t prev_rnd = get_rnd();
  set_rnd(rnd);
  v64float8 r = to_v64float8(a, shft);
  set_rnd(prev_rnd);
  return r;
}
INTRINSIC(v64float8) to_v64float8(v64float a) { return to_v64float8(a, 0); }
INTRINSIC(v64float8) to_v64float8_conf(v64float a, crrnd_t rnd) {
  return to_v64float8_conf(a, 0, rnd);
}
#ifdef ME_HAS_FP6_FP4
INTRINSIC(v32float4) to_v32float4(v32accfloat a, uint6_t shft) {
  v32int8 res = {__builtin_aie4_v32accfloat_to_v32float4((v32accfloat)a, shft)};
  return {extract_128_256(res, 0)};
}
INTRINSIC(v32float4)
to_v32float4_conf(v32accfloat a, uint6_t shft, crrnd_t rnd) {
  crrnd_t prev_rnd = get_rnd();
  set_rnd(rnd);
  v32float4 r = to_v32float4(a, shft);
  set_rnd(prev_rnd);
  return r;
}
INTRINSIC(v32float4) to_v32float4(v32accfloat a) { return to_v32float4(a, 0); }
INTRINSIC(v32float4) to_v32float4_conf(v32accfloat a, crrnd_t rnd) {
  return to_v32float4_conf(a, 0, rnd);
}
INTRINSIC(v64float4) to_v64float4(v64accfloat a, uint6_t shft) {
  return {__builtin_aie4_v64accfloat_to_v64float4((v64accfloat)a, shft)};
}
INTRINSIC(v64float4)
to_v64float4_conf(v64accfloat a, uint6_t shft, crrnd_t rnd) {
  crrnd_t prev_rnd = get_rnd();
  set_rnd(rnd);
  v64float4 r = to_v64float4(a, shft);
  set_rnd(prev_rnd);
  return r;
}
INTRINSIC(v64float4) to_v64float4(v64accfloat a) { return to_v64float4(a, 0); }
INTRINSIC(v64float4) to_v64float4_conf(v64accfloat a, crrnd_t rnd) {
  return to_v64float4_conf(a, 0, rnd);
}
INTRINSIC(v32float6) to_v32float6(v32accfloat a, uint6_t shft) {
  return {__builtin_aie4_v32accfloat_to_v32float6(a, shft)};
}
INTRINSIC(v32float6) to_v32float6(v32accfloat a) { return to_v32float6(a, 0); }
INTRINSIC(v64float6) to_v64float6(v64accfloat a, uint6_t shft) {
  return {__builtin_aie4_v64accfloat_to_v64float6(a, shft)};
}
INTRINSIC(v64float6) to_v64float6(v64accfloat a) { return to_v64float6(a, 0); }
#endif // ME_HAS_FP6_FP4

#ifdef ME_HAS_MX_OCP
// MX OCP type conversions - builtins output _BitInt types directly
INTRINSIC(v32mxint8_ebs32) to_v32mxint8_ebs32(v32accfloat a, unsigned int &e) {
  v32mxint8_ebs32 res;
  __builtin_aie4_v32accfloat_to_v32mxint8_ebs32(a, e, res.data);
  return res;
}
INTRINSIC(v32mxint8_ebs32) to_v32mxint8_ebs32(v32accfloat a) {
  unsigned int e = 0;
  return to_v32mxint8_ebs32(a, e);
}
INTRINSIC(v64mxint8_ebs32) to_v64mxint8_ebs32(v64accfloat a, v2uint32 &e) {
  v64mxint8_ebs32 res;
  __builtin_aie4_v64accfloat_to_v64mxint8_ebs32(a, e, res.l.data, res.h.data);
  return res;
}
INTRINSIC(v64mxint8_ebs32) to_v64mxint8_ebs32(v64accfloat a) {
  v2uint32 e = (v2uint32){0, 0};
  return to_v64mxint8_ebs32(a, e);
}

INTRINSIC(v32mxfp8) to_v32mxfp8(v32accfloat a, unsigned int &e) {
  v32mxfp8 res;
  __builtin_aie4_v32accfloat_to_v32mxfp8(a, e, res.data);
  return res;
}
INTRINSIC(v32mxfp8) to_v32mxfp8(v32accfloat a) {
  unsigned int e = 0;
  return to_v32mxfp8(a, e);
}
INTRINSIC(v32mxfp6) to_v32mxfp6(v32accfloat a, unsigned int &e) {
  v32mxfp6 res;
  __builtin_aie4_v32accfloat_to_v32mxfp6(a, e, res.data);
  return res;
}
INTRINSIC(v32mxfp6) to_v32mxfp6(v32accfloat a) {
  unsigned int e = 0;
  return to_v32mxfp6(a, e);
}
INTRINSIC(v32mxfp4) to_v32mxfp4(v32accfloat a, unsigned int &e) {
  v32mxfp4 res;
  __builtin_aie4_v32accfloat_to_v32mxfp4(a, e, res.data);
  return res;
}
INTRINSIC(v32mxfp4) to_v32mxfp4(v32accfloat a) {
  unsigned int e = 0;
  return to_v32mxfp4(a, e);
}
INTRINSIC(v64mxfp8) to_v64mxfp8(v64accfloat a, v2uint32 &e) {
  v64mxfp8 res;
  __builtin_aie4_v64accfloat_to_v64mxfp8(a, e, res.l.data, res.h.data);
  return res;
}
INTRINSIC(v64mxfp8) to_v64mxfp8(v64accfloat a) {
  v2uint32 e = (v2uint32){0, 0};
  return to_v64mxfp8(a, e);
}
INTRINSIC(v64mxfp6) to_v64mxfp6(v64accfloat a, v2uint32 &e) {
  v64mxfp6 res;
  __builtin_aie4_v64accfloat_to_v64mxfp6(a, e, res.l.data, res.h.data);
  return res;
}
INTRINSIC(v64mxfp6) to_v64mxfp6(v64accfloat a) {
  v2uint32 e = (v2uint32){0, 0};
  return to_v64mxfp6(a, e);
}
INTRINSIC(v64mxfp4) to_v64mxfp4(v64accfloat a, v2uint32 &e) {
  v64mxfp4 res;
  __builtin_aie4_v64accfloat_to_v64mxfp4(a, e, res.l.data, res.h.data);
  return res;
}
INTRINSIC(v64mxfp4) to_v64mxfp4(v64accfloat a) {
  v2uint32 e = (v2uint32){0, 0};
  return to_v64mxfp4(a, e);
}

INTRINSIC(v64mxint8) to_v64mxint8(v64accfloat a, v2uint32 &e) {
  return to_v64mxint8_ebs32(a, e);
}
INTRINSIC(v32mxint8) to_v32mxint8(v32accfloat a, unsigned int &e) {
  return to_v32mxint8_ebs32(a, e);
}
INTRINSIC(v32mxint8_ebs16) to_v32mxint8_ebs16(v32accfloat a, unsigned int &e) {
  v32mxint8_ebs16 res;
  __builtin_aie4_v32accfloat_to_v32mxint8_ebs16(a, e, res.data);
  return res;
}
INTRINSIC(v32mxint8_ebs16) to_v32mxint8_ebs16(v32accfloat a) {
  unsigned int e = 0;
  return to_v32mxint8_ebs16(a, e);
}
INTRINSIC(v64mxint8_ebs16) to_v64mxint8_ebs16(v64accfloat a, v2uint32 &e) {
  v64mxint8_ebs16 res;
  __builtin_aie4_v64accfloat_to_v64mxint8_ebs16(a, e, res.l.data, res.h.data);
  return res;
}
INTRINSIC(v64mxint8_ebs16) to_v64mxint8_ebs16(v64accfloat a) {
  v2uint32 e = (v2uint32){0, 0};
  return to_v64mxint8_ebs16(a, e);
}

INTRINSIC(v32mxint8_ebs8) to_v32mxint8_ebs8(v32accfloat a, unsigned int &e) {
  v32mxint8_ebs8 res;
  __builtin_aie4_v32accfloat_to_v32mxint8_ebs8(a, e, res.data);
  return res;
}
INTRINSIC(v32mxint8_ebs8) to_v32mxint8_ebs8(v32accfloat a) {
  unsigned int e = 0;
  return to_v32mxint8_ebs8(a, e);
}
INTRINSIC(v64mxint8_ebs8) to_v64mxint8_ebs8(v64accfloat a, v2uint32 &e) {
  v64mxint8_ebs8 res;
  __builtin_aie4_v64accfloat_to_v64mxint8_ebs8(a, e, res.l.data, res.h.data);
  return res;
}
INTRINSIC(v64mxint8_ebs8) to_v64mxint8_ebs8(v64accfloat a) {
  v2uint32 e = (v2uint32){0, 0};
  return to_v64mxint8_ebs8(a, e);
}

INTRINSIC(v32mxint8) to_v32mxint8(v32accfloat a) {
  return to_v32mxint8_ebs32(a);
}

INTRINSIC(v32bfp16) to_v32bfp16(v32accfloat a) { return to_v32mxint8_ebs8(a); }

INTRINSIC(v64mxint8) to_v64mxint8(v64accfloat a) {
  return to_v64mxint8_ebs32(a);
}

INTRINSIC(v64bfp16) to_v64bfp16(v64accfloat a) { return to_v64mxint8_ebs8(a); }
INTRINSIC(unsigned int) max_exp_v32mxint8(v32accfloat a) {
  return __builtin_aie4_max_exp_v32mxint8_v32accfloat(a);
}
INTRINSIC(v2uint32) max_exp_v64mxint8(v64accfloat a) {
  return __builtin_aie4_max_exp_v64mxint8_v64accfloat(a);
}
INTRINSIC(unsigned int) max_exp_v32mxfp8(v32accfloat a) {
  return __builtin_aie4_max_exp_v32mxfp8_v32accfloat(a);
}
INTRINSIC(unsigned int) max_exp_v32mxfp6(v32accfloat a) {
  return __builtin_aie4_max_exp_v32mxfp6_v32accfloat(a);
}
INTRINSIC(unsigned int) max_exp_v32mxfp4(v32accfloat a) {
  return __builtin_aie4_max_exp_v32mxfp4_v32accfloat(a);
}
INTRINSIC(v2uint32) max_exp_v64mxfp8(v64accfloat a) {
  return __builtin_aie4_max_exp_v64mxfp8_v64accfloat(a);
}
INTRINSIC(v2uint32) max_exp_v64mxfp6(v64accfloat a) {
  return __builtin_aie4_max_exp_v64mxfp6_v64accfloat(a);
}
INTRINSIC(v2uint32) max_exp_v64mxfp4(v64accfloat a) {
  return __builtin_aie4_max_exp_v64mxfp4_v64accfloat(a);
}
#endif // ME_HAS_MX_OCP

#endif // AIE4_SRS_H
