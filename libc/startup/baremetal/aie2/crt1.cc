//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2024-2026 Advanced Micro Devices, Inc. or its affiliates

#if __AIEARCH__ == 20
#include "aiev2intrin.h"
#elif __AIEARCH__ == 21
#include "aie2pintrin.h"
#elif __AIEARCH__ == 22
#include "aie2psintrin.h"
#elif __AIEARCH__ == 40 || __AIEARCH__ == 42
#include "aie4intrin.h"
#else
#error "Unsupported __AIEARCH__ version"
#endif

extern "C" {
extern int main(int, char **);
void _Exit(int) { done(); }
void _main_init() { _Exit(main(0, nullptr)); }
}
