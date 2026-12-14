//===- q-registers.s --------------------------------------------*- C++ -*-===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//
// Each of q0..q3 keeps its own encoding through the assembler and disassembler.
// RUN: llvm-mc -triple aie2p %s -o %t -filetype=obj
// RUN: llvm-objdump --triple=aie2p -d %t --no-print-imm-hex | FileCheck %s

// CHECK: 98 27 00 00 lda q0, [p0, dj0]
// CHECK: 98 27 01 00 lda q1, [p0, dj0]
// CHECK: 98 27 02 00 lda q2, [p0, dj0]
// CHECK: 98 27 03 00 lda q3, [p0, dj0]
lda q0, [p0, dj0]
lda q1, [p0, dj0]
lda q2, [p0, dj0]
lda q3, [p0, dj0]

// CHECK: st q0, [p0, dj0]
// CHECK: st q1, [p0, dj0]
// CHECK: st q2, [p0, dj0]
// CHECK: st q3, [p0, dj0]
st q0, [p0, dj0]
st q1, [p0, dj0]
st q2, [p0, dj0]
st q3, [p0, dj0]

// CHECK: vmov q0, wl0
// CHECK: vmov q1, wl0
// CHECK: vmov q2, wl0
// CHECK: vmov q3, wl0
vmov q0, wl0
vmov q1, wl0
vmov q2, wl0
vmov q3, wl0

// CHECK: vmov wl0, q0
// CHECK: vmov wl0, q1
// CHECK: vmov wl0, q2
// CHECK: vmov wl0, q3
vmov wl0, q0
vmov wl0, q1
vmov wl0, q2
vmov wl0, q3

// CHECK: vmov q0, q1
// CHECK: vmov q1, q2
// CHECK: vmov q2, q3
// CHECK: vmov q3, q0
vmov q0, q1
vmov q1, q2
vmov q2, q3
vmov q3, q0
