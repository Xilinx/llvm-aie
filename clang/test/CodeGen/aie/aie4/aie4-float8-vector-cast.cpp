//===- aie4-float8-vector-cast.cpp ------------------------------*- C++ -*-===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//

// RUN: %clang %s --target=aie4 -nostdlibinc -fsyntax-only -ferror-limit=0 \
// RUN:   -Xclang -verify -Xclang -verify-ignore-unexpected=note
// RUN: %clang %s --target=aie4a -nostdlibinc -fsyntax-only -ferror-limit=0 \
// RUN:   -Xclang -verify -Xclang -verify-ignore-unexpected=note

v2int8 test_v2float8_to_v2int8(v2float8 a) {
  // expected-error@+1 {{cannot convert 'v2float8' to 'v2int8'}}
  return (v2int8)a;
}

v2float8 test_v2uint8_to_v2float8(v2uint8 a) {
  // expected-error@+1 {{no matching conversion for C-style cast from 'v2uint8'}}
  return (v2float8)a;
}

v2int32 test_v8float8_to_v2int32(v8float8 a) {
  // expected-error@+1 {{cannot convert 'v8float8' to 'v2int32'}}
  return (v2int32)a;
}

v8float8 test_v4int16_to_v8float8(v4int16 a) {
  // expected-error@+1 {{no matching conversion for C-style cast from 'v4int16'}}
  return (v8float8)a;
}

v4int32 test_v16float8_to_v4int32(v16float8 a) {
  // expected-error@+1 {{cannot convert 'v16float8' to 'v4int32'}}
  return (v4int32)a;
}

v16float8 test_v8bfloat16_to_v16float8(v8bfloat16 a) {
  // expected-error@+1 {{no matching conversion for C-style cast from 'v8bfloat16'}}
  return (v16float8)a;
}

v16bfloat16 test_v32float8_to_v16bfloat16(v32float8 a) {
  // expected-error@+1 {{cannot convert 'v32float8' to 'v16bfloat16'}}
  return (v16bfloat16)a;
}

v32float8 test_v8float_to_v32float8(v8float a) {
  // expected-error@+1 {{no matching conversion for C-style cast from 'v8float'}}
  return (v32float8)a;
}

v16int32 test_v64float8_to_v16int32(v64float8 a) {
  // expected-error@+1 {{cannot convert 'v64float8' to 'v16int32'}}
  return (v16int32)a;
}

v64float8 test_v16int32_to_v64float8(v16int32 a) {
  // expected-error@+1 {{no matching conversion for C-style cast from 'v16int32'}}
  return (v64float8)a;
}

v64int8 test_v64float8_to_v64int8(v64float8 a) {
  return (v64int8)a;
}

v64float8 test_v64uint8_to_v64float8(v64uint8 a) {
  // expected-error@+1 {{no matching conversion for C-style cast from 'v64uint8'}}
  return (v64float8)a;
}

v32bfloat16 test_v64float8_to_v32bfloat16(v64float8 a) {
  // expected-error@+1 {{cannot convert 'v64float8' to 'v32bfloat16'}}
  return (v32bfloat16)a;
}

v64float8 test_v16float_to_v64float8(v16float a) {
  // expected-error@+1 {{no matching conversion for C-style cast from 'v16float'}}
  return (v64float8)a;
}

v128int8 test_v128float8_to_v128int8(v128float8 a) {
  // expected-error@+1 {{cannot convert 'v128float8' to 'v128int8'}}
  return (v128int8)a;
}

v64int16 test_v128float8_to_v64int16(v128float8 a) {
  return (v64int16)a;
}

v32float test_v128float8_to_v32float(v128float8 a) {
  // expected-error@+1 {{cannot convert 'v128float8' to 'v32float'}}
  return (v32float)a;
}

v128float8 test_v64bfloat16_to_v128float8(v64bfloat16 a) {
  // expected-error@+1 {{no matching conversion for C-style cast from 'v64bfloat16'}}
  return (v128float8)a;
}

v64acc32 test_v256float8_to_v64acc32(v256float8 a) {
  // expected-error@+1 {{cannot convert 'v256float8' to 'v64acc32'}}
  return (v64acc32)a;
}

v256float8 test_v64int32_to_v256float8(v64int32 a) {
  // expected-error@+1 {{no matching conversion for C-style cast from 'v64int32'}}
  return (v256float8)a;
}

constexpr v16int32 c_int = {0x04030201};
// expected-error@+1 {{no matching conversion for C-style cast from 'const v16int32'}}
constexpr v64float8 c_fp8 = (v64float8)c_int;
// expected-error@+1 {{cannot convert 'const v64float8' to 'v16int32'}}
static_assert(((v16int32)c_fp8)[0] == 0x04030201, "");
