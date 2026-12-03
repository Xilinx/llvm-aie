//===- aie4_config.h --------------------------------------------*- C++ -*-===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2025 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//

#ifndef __AIE4_CONFIG_H__
#define __AIE4_CONFIG_H__

#if __AIEARCH__ == 42
#define ME_HAS_MX_OCP
#define ME_HAS_FP6_FP4
#define ME_HAS_STOCHASTIC_ROUNDING
#define ME_HAS_BF16_MMAC
#define ME_HAS_ZB_UNPACK
// #define ME_HAS_MX6
#define ME_HAS_I4
// #define ME_HAS_2S_COMP_I4
#else
#define ME_HAS_MX6
#define ME_HAS_I4
#endif

#if defined(ME_HAS_MX_OCP)
#define IS_AIE4B 1
#else
#define IS_AIE4B 0
#endif

#if defined(ME_HAS_STOCHASTIC_ROUNDING)
#define ME_HAS_STOCHASTIC_ROUNDING_val 1
#else
#define ME_HAS_STOCHASTIC_ROUNDING_val 0
#endif

#if defined(ME_HAS_BF16_MMAC)
#define ME_HAS_BF16_MMAC_val 1
#else
#define ME_HAS_BF16_MMAC_val 0
#endif

#if defined(ME_HAS_FP6_FP4)
#define ME_HAS_FP6_FP4_val 1
#else
#define ME_HAS_FP6_FP4_val 0
#endif

#if defined(ME_HAS_MX_OCP)
#define ME_HAS_MX_OCP_val 1
#else
#define ME_HAS_MX_OCP_val 0
#endif

#if defined(ME_HAS_MX6)
#define ME_HAS_MX6_val 1
#else
#define ME_HAS_MX6_val 0
#endif

#if defined(ME_HAS_I4)
#define ME_HAS_I4_val 1
#else
#define ME_HAS_I4_val 0
#endif

#if defined(ME_HAS_2S_COMP_I4)
#define ME_HAS_2S_COMP_I4_val 1
#else
#define ME_HAS_2S_COMP_I4_val 0
#endif

#if defined(ME_HAS_STOCHASTIC_ROUNDING)
#define ME_HAS_STOCHASTIC_ROUNDING_val 1
#else
#define ME_HAS_STOCHASTIC_ROUNDING_val 0
#endif

#define ME_HAS_TRACE_WEIGHTS_WRITES

#define CSA_HW 0
#define DETAILED_PSA_HW 0

#define MAX_COMPR 10

#endif // __AIE4_CONFIG_H__
