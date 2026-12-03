; This file is licensed under the Apache License v2.0 with LLVM Exceptions.
; See https://llvm.org/LICENSE.txt for license information.
; SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
;
; (c) Copyright 2026 Advanced Micro Devices, Inc. or its affiliates
; REQUIRES: asserts
; RUN: not --crash llc -O2 -mtriple=aie4 %s -o /dev/null 2>&1 | FileCheck %s

; FIXME: Selecting an MXINT8 conversion of a loaded accumulator asserts:
; RegBankSelect puts the 512-bit halves of the load in the accumulator bank,
; which 512-bit load selection does not support.
; CHECK: 512-bit vectors should be in the Vector Register Bank

define void @mxint8_push_of_loaded_acc(ptr %a, ptr addrspace(14) %p, <64 x i32> %fifo, i32 %avail) {
  %x = load <32 x float>, ptr %a, align 64
  %c = call { i32, i288 } @llvm.aie4.v32accfloat.to.v32mxint8.ebs32(<32 x float> %x, i32 0)
  %m = extractvalue { i32, i288 } %c, 1
  %r = call { ptr addrspace(14), <64 x i32>, i32 } @llvm.aie4.fifo.st.push.MXINT8.288.p14.p14(ptr addrspace(14) %p, i288 %m, <64 x i32> %fifo, i32 %avail)
  ret void
}

declare { i32, i288 } @llvm.aie4.v32accfloat.to.v32mxint8.ebs32(<32 x float>, i32)
declare { ptr addrspace(14), <64 x i32>, i32 } @llvm.aie4.fifo.st.push.MXINT8.288.p14.p14(ptr addrspace(14), i288, <64 x i32>, i32)
