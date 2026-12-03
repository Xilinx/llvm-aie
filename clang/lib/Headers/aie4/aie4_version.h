//===- aie4_version.h ------------------------------------------*- C++ -*-===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2025-2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//

#ifndef __AIE4_VERSION_H__
#define __AIE4_VERSION_H__

#define __AIE4__
#define __AIE4B__
#define __AIE_ARCH__ 42
#define __AIE_ARCH_NAME__ AIE4
#define __AIE_ARCH_NAME_STR__ "AIE4"
#define __AIE_MODEL_VERSION__ 10000
#define __AIE_ARCH_MODEL_VERSION__ 42010000
#define __AIE_MODEL_VERSION_NAME_STR__ "aie4b_arch_r1p0"

#define __AIE_ARCH_MODEL_VERSION__LABEL                                        \
  __AIE_ARCH_MODEL_VERSION__##__AIE_ARCH_MODEL_VERSION__

#endif // __AIE4_VERSION_H__
