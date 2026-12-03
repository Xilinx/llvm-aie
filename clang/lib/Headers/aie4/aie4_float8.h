//===- aie4_float8.h --------------------------------------------*- C++ -*-===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2025 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//

#ifdef __cplusplus
constexpr float8::float8(float f) : data(__builtin_aie4_float_to_fp8(f)) {}
float8::operator float() const {
  return extract_elem(
      extract_v16accfloat(
          mul_elem_32(to_v32float8(concat(insert(undef_v16accfloat(), 0, 1.0f),
                                          undef_v16accfloat())),
                      *this),
          0),
      0);
}
#endif
