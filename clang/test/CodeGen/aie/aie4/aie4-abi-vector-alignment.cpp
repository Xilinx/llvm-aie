//===- aie4-abi-vector-alignment.cpp ----------------------------*- C++ -*-===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2023-2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//
// RUN: %clang -target aie4 -nostdlibinc -fsyntax-only %s -o -

#define VECTOR_ALIGN_32 32
#define VECTOR_ALIGN_64 64
#define VECTOR_ALIGN_128 128

// 256-bit vector
_Static_assert(__alignof(v4int64) == VECTOR_ALIGN_32);
_Static_assert(__alignof(v4uint64) == VECTOR_ALIGN_32);

// 512-bit vector
_Static_assert(__alignof(v8int64) == VECTOR_ALIGN_64);
_Static_assert(__alignof(v8uint64) == VECTOR_ALIGN_64);

// 1024-bit vector
_Static_assert(__alignof(v16int64) == VECTOR_ALIGN_128);
_Static_assert(__alignof(v16uint64) == VECTOR_ALIGN_128);
