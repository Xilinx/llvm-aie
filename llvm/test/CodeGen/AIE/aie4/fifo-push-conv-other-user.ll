;
; This file is licensed under the Apache License v2.0 with LLVM Exceptions.
; See https://llvm.org/LICENSE.txt for license information.
; SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
;
; (c) Copyright 2026 Advanced Micro Devices, Inc. or its affiliates
; RUN: split-file %s %t
; RUN: not llc -mtriple=aie4 -O2 %t/fp6.ll -o /dev/null 2>&1 | FileCheck %s --check-prefix=FP6
; RUN: not llc -mtriple=aie4 -O2 %t/mxint8_exponent.ll -o /dev/null 2>&1 | FileCheck %s --check-prefix=MXINT8
; RUN: not llc -mtriple=aie4 -O2 %t/mxint8_mantissa.ll -o /dev/null 2>&1 | FileCheck %s --check-prefix=MXINT8

; The FP6 and MXINT8.288 pushes have no instruction of their own: they fuse
; with their conversion. A conversion with another user, or an MXINT8
; conversion whose exponent is used, cannot fuse, so the push fails selection.

; FP6: LLVM ERROR: cannot select: {{.*}}intrinsic(@llvm.aie4.fifo.st.push.FP6.192)
; MXINT8: LLVM ERROR: cannot select: {{.*}}intrinsic(@llvm.aie4.fifo.st.push.MXINT8.288)

;--- fp6.ll
define void @f(ptr addrspace(14) %p, <32 x float> %acc, i32 %scale, <64 x i32> %fifo, i32 %avail, ptr %q) {
  %conv = call <32 x i8> @llvm.aie4.v32accfloat.to.v32float6(<32 x float> %acc, i32 %scale)
  store <32 x i8> %conv, ptr %q, align 32
  %data = bitcast <32 x i8> %conv to <8 x i32>
  %r = call { ptr addrspace(14), <64 x i32>, i32 } @llvm.aie4.fifo.st.push.FP6.192.p14.p14(ptr addrspace(14) %p, <8 x i32> %data, <64 x i32> %fifo, i32 %avail)
  ret void
}
declare <32 x i8> @llvm.aie4.v32accfloat.to.v32float6(<32 x float>, i32)
declare { ptr addrspace(14), <64 x i32>, i32 } @llvm.aie4.fifo.st.push.FP6.192.p14.p14(ptr addrspace(14), <8 x i32>, <64 x i32>, i32)

;--- mxint8_exponent.ll
define i32 @f(ptr addrspace(14) %p, <32 x float> %acc, <64 x i32> %fifo, i32 %avail) {
  %conv = call { i32, i288 } @llvm.aie4.v32accfloat.to.v32mxint8.ebs32(<32 x float> %acc, i32 0)
  %exp = extractvalue { i32, i288 } %conv, 0
  %data = extractvalue { i32, i288 } %conv, 1
  %r = call { ptr addrspace(14), <64 x i32>, i32 } @llvm.aie4.fifo.st.push.MXINT8.288.p14.p14(ptr addrspace(14) %p, i288 %data, <64 x i32> %fifo, i32 %avail)
  ret i32 %exp
}
declare { i32, i288 } @llvm.aie4.v32accfloat.to.v32mxint8.ebs32(<32 x float>, i32)
declare { ptr addrspace(14), <64 x i32>, i32 } @llvm.aie4.fifo.st.push.MXINT8.288.p14.p14(ptr addrspace(14), i288, <64 x i32>, i32)

;--- mxint8_mantissa.ll
define void @f(ptr addrspace(14) %p, <32 x float> %acc, <64 x i32> %fifo, i32 %avail) {
  %conv = call { i32, i288 } @llvm.aie4.v32accfloat.to.v32mxint8.ebs32(<32 x float> %acc, i32 0)
  %data = extractvalue { i32, i288 } %conv, 1
  %r = call { ptr addrspace(14), <64 x i32>, i32 } @llvm.aie4.fifo.st.push.MXINT8.288.p14.p14(ptr addrspace(14) %p, i288 %data, <64 x i32> %fifo, i32 %avail)
  %p2 = extractvalue { ptr addrspace(14), <64 x i32>, i32 } %r, 0
  %f2 = extractvalue { ptr addrspace(14), <64 x i32>, i32 } %r, 1
  %a2 = extractvalue { ptr addrspace(14), <64 x i32>, i32 } %r, 2
  %r2 = call { ptr addrspace(14), <64 x i32>, i32 } @llvm.aie4.fifo.st.push.MXINT8.288.p14.p14(ptr addrspace(14) %p2, i288 %data, <64 x i32> %f2, i32 %a2)
  ret void
}
declare { i32, i288 } @llvm.aie4.v32accfloat.to.v32mxint8.ebs32(<32 x float>, i32)
declare { ptr addrspace(14), <64 x i32>, i32 } @llvm.aie4.fifo.st.push.MXINT8.288.p14.p14(ptr addrspace(14), i288, <64 x i32>, i32)
