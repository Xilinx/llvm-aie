//===- aie4_aie_api_compat.h ------------------------------------*- C++-*-===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2025-2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//

#ifndef __AIE4_AIE_API_COMPAT_H
#define __AIE4_AIE_API_COMPAT_H

struct int1 {
  bool data;
};

#ifdef ME_HAS_MX6
struct v256mx6b_sparse_unaligned {};
//! @addtogroup group_datatype_scalar_mx Microscaling data-types
//! @ingroup group_datatype_scalar
//! @{
//! @brief Shared exponent (formerly block floating-point or bfp) 5-bit mantissa
//! (EBS16)
struct mx6 {
  char m[10];
  char exp;
  char p;
}; // 12 bytes
//! @brief Shared exponent (formerly block floating-point or bfp) 5-bit mantissa
//! (EBS32)
struct mx6b {
  char m[20];
  char exp[2];
  char p[2];
}; // 24 bytes
//! @}
#endif

#ifdef ME_HAS_MX_OCP
//! @addtogroup group_datatype_scalar_mx_ocp Scalar microscaling data-types OCP
//! @ingroup group_datatype_scalar
//! @{
//! @brief MXFP8 scalar datatype (EBS32)
struct mxint8_ebs32 {
  char m[32];
  char exp;
}; // 33 bytes
//! @brief MXFP8 scalar datatype (EBS16)
struct mxint8_ebs16 {
  char m[32];
  char exp[2];
}; // 34 bytes
//! @brief MXFP8 scalar datatype (EBS8)
struct mxint8_ebs8 {
  char m[32];
  char exp[4];
}; // 36 bytes
//! @brief MXFP8 scalar datatype
struct mxfp8 {
  char m[32];
  char exp;
}; // 33 bytes
//! @brief MXFP6 scalar datatype
struct mxfp6 {
  char m[25];
}; // 25 bytes
//! @brief MXFP4 scalar datatype
struct mxfp4 {
  char m[17];
}; // 17 bytes

typedef mxint8_ebs32 mxint8;
typedef mxint8_ebs8 bfp16;
//! @}
#endif // ME_HAS_MX_OCP

struct acc16 {};
struct acc24 {};
struct acc40 {};
struct acc56 {};

struct v128uint16_sparse {};
struct v256uint8_sparse {};
struct v512uint4_sparse {};

struct v128int16_sparse {};
struct v256int8_sparse {};
struct v512int4_sparse {};

struct v256bfp16ebs16_sparse {};
struct v256bfp16ebs8_sparse {};
struct v128bfp16ebs16_sparse {};
struct v128bfp16ebs8_sparse {};
struct v64bfp16ebs16_sparse {};
struct v64bfp16ebs8_sparse {};

struct v128bfloat8_sparse {};
struct v256bfloat8_sparse {};
struct v128float8_sparse {};
struct v256float8_sparse {};
struct v128bfloat16_sparse {};
struct v64float16_sparse {};
struct v128float16_sparse {};
struct v64bfloat16_sparse_unaligned {};
struct v64float16_sparse_unaligned {};
struct v128bfloat8_sparse_unaligned {};
struct v256bfloat8_sparse_unaligned {};
struct v128float8_sparse_unaligned {};
struct v256float8_sparse_unaligned {};
struct v128bfloat16_sparse_unaligned {};
struct v128float16_sparse_unaligned {};

#if __AIEARCH__ == 40
#include "aie4/aie4a_aie_api_compat.h"
#endif // __AIEARCH__ == 40
#if __AIEARCH__ == 42
#include "aie4/aie4b_aie_api_compat.h"
#endif // __AIEARCH__ == 42

#endif // __AIE4_AIE_API_COMPAT_H
