; This file is licensed under the Apache License v2.0 with LLVM Exceptions.
; See https://llvm.org/LICENSE.txt for license information.
; SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
;
; (c) Copyright 2026 Advanced Micro Devices, Inc. or its affiliates
; RUN: split-file %s %t
; RUN: llc -mtriple=aie4 -O2 %t/fp6_store.ll -o - | FileCheck %s --check-prefix=FP6
; RUN: llc -mtriple=aie4 -O2 %t/mxint8_call.ll -o - | FileCheck %s --check-prefix=MXINT8
; RUN: llc -mtriple=aie4 -O2 %t/fp6_other_block.ll -stop-after=instruction-select -o - \
; RUN:   | FileCheck %s --check-prefix=FP6-BLOCK

; The FP6 and MXINT8.288 pushes fuse with their conversion at the push. When
; the push cannot move up to an access of the conversion flags in between,
; across a store or a call, or from another block, the access runs before the
; conversion sets them (TODO).

; FP6: mov {{r[0-9]+}}, srf2fflags
; FP6: vst.push.192.conv.fp6.fp32
; FP6-BLOCK: COPY $srf2fflags
; FP6-BLOCK: VST_PUSH_192_CONV_fp6_fp32
; MXINT8: jl #ext
; MXINT8: vst.push.288.conv.mxint8.fp32

;--- fp6_store.ll
; A read of the conversion flags, then a store that the push cannot cross.
define void @f(ptr addrspace(14) %p, <32 x float> %acc, i32 %scale, <64 x i32> %fifo, i32 %avail, ptr %q) {
  %conv = call <32 x i8> @llvm.aie4.v32accfloat.to.v32float6(<32 x float> %acc, i32 %scale)
  %st = call i32 @llvm.aie4.get.status.reg(i32 5)
  store i32 %st, ptr %q, align 4
  %data = bitcast <32 x i8> %conv to <8 x i32>
  %r = call { ptr addrspace(14), <64 x i32>, i32 } @llvm.aie4.fifo.st.push.FP6.192.p14.p14(ptr addrspace(14) %p, <8 x i32> %data, <64 x i32> %fifo, i32 %avail)
  ret void
}
declare <32 x i8> @llvm.aie4.v32accfloat.to.v32float6(<32 x float>, i32)
declare i32 @llvm.aie4.get.status.reg(i32)
declare { ptr addrspace(14), <64 x i32>, i32 } @llvm.aie4.fifo.st.push.FP6.192.p14.p14(ptr addrspace(14), <8 x i32>, <64 x i32>, i32)

;--- mxint8_call.ll
; A call, which may read or clear the conversion flags.
define void @f(ptr addrspace(14) %p, <32 x float> %acc, <64 x i32> %fifo, i32 %avail) {
  %conv = call { i32, i288 } @llvm.aie4.v32accfloat.to.v32mxint8.ebs32(<32 x float> %acc, i32 0)
  %data = extractvalue { i32, i288 } %conv, 1
  call void @ext()
  %r = call { ptr addrspace(14), <64 x i32>, i32 } @llvm.aie4.fifo.st.push.MXINT8.288.p14.p14(ptr addrspace(14) %p, i288 %data, <64 x i32> %fifo, i32 %avail)
  ret void
}
declare void @ext()
declare { i32, i288 } @llvm.aie4.v32accfloat.to.v32mxint8.ebs32(<32 x float>, i32)
declare { ptr addrspace(14), <64 x i32>, i32 } @llvm.aie4.fifo.st.push.MXINT8.288.p14.p14(ptr addrspace(14), i288, <64 x i32>, i32)

;--- fp6_other_block.ll
; A read of the conversion flags in another block.
define i32 @f(ptr addrspace(14) %p, <32 x float> %acc, i32 %scale, <64 x i32> %fifo, i32 %avail, i1 %c) {
entry:
  %conv = call <32 x i8> @llvm.aie4.v32accfloat.to.v32float6(<32 x float> %acc, i32 %scale)
  br i1 %c, label %read, label %push
read:
  %st = call i32 @llvm.aie4.get.status.reg(i32 5)
  br label %push
push:
  %s = phi i32 [ 0, %entry ], [ %st, %read ]
  %data = bitcast <32 x i8> %conv to <8 x i32>
  %r = call { ptr addrspace(14), <64 x i32>, i32 } @llvm.aie4.fifo.st.push.FP6.192.p14.p14(ptr addrspace(14) %p, <8 x i32> %data, <64 x i32> %fifo, i32 %avail)
  ret i32 %s
}
declare <32 x i8> @llvm.aie4.v32accfloat.to.v32float6(<32 x float>, i32)
declare i32 @llvm.aie4.get.status.reg(i32)
declare { ptr addrspace(14), <64 x i32>, i32 } @llvm.aie4.fifo.st.push.FP6.192.p14.p14(ptr addrspace(14), <8 x i32>, <64 x i32>, i32)
