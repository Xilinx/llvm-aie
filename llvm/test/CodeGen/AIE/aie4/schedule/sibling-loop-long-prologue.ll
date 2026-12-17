; This file is licensed under the Apache License v2.0 with LLVM Exceptions.
; See https://llvm.org/LICENSE.txt for license information.
; SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
;
; (c) Copyright 2026 Advanced Micro Devices, Inc. or its affiliates
;
; RUN: llc -O2 -mtriple=aie4 -debug-only=sched-blocks -o /dev/null %s 2>&1 \
; RUN:   | FileCheck %s
; REQUIRES: asserts

; Sibling loop optimization on an outer-loop-pipelined loop whose steady-state
; prologue (200 bundles) is longer than the resource scoreboard window
; (128 cycles). When checking whether leading prologue bundles can be merged
; into the epilogue, the remaining prologue bundles are checked at delta
; I - MergeCount. Only bundles within the conflict horizon can conflict with
; the merged epilogue; checking beyond it indexed outside the scoreboard and
; asserted in AIEHazardRecognizer::checkConflict.
;
; Reduced from a BF16 GEMM kernel with llvm-reduce.

; CHECK: optimizeSiblingLoops: Processing outer loop latch
; CHECK: checkResourceMergeability: EpilogueSize=6 SteadyPrologueSize=200 LastPrologueIterSize=69 MaxMerge=4
; CHECK-NEXT: Trying MergeCount=4
; CHECK-NEXT: Resource mergeability check passed with 4 bundles
; CHECK: Sibling loop optimization complete: moved 4 bundles

define void @long_sibling_prologue(ptr %in) {
entry:
  br label %outer.header

outer.header:
  %outer.iv = phi i32 [ 0, %entry ], [ 1, %outer.latch ]
  %acc.outer = phi <2048 x i32> [ poison, %entry ], [ %acc.pre, %outer.latch ]
  %ld.pre = load <32 x i32>, ptr %in, align 128
  %hi.pre = shufflevector <32 x i32> %ld.pre, <32 x i32> zeroinitializer, <16 x i32> <i32 16, i32 17, i32 18, i32 19, i32 20, i32 21, i32 22, i32 23, i32 24, i32 25, i32 26, i32 27, i32 28, i32 29, i32 30, i32 31>
  %bf.pre = bitcast <16 x i32> %hi.pre to <32 x bfloat>
  %mac.pre = tail call <64 x float> @llvm.aie4.bf16.I512.ACC2048.mmac(<64 x float> zeroinitializer, <32 x bfloat> %bf.pre, i32 0)
  %mac.pre.i = bitcast <64 x float> %mac.pre to <64 x i32>
  %acc.pre = tail call <2048 x i32> @llvm.aie4.m32x64acc32.v64acc32.upd(<2048 x i32> %acc.outer, <64 x i32> %mac.pre.i, i32 0)
  br label %inner

inner:
  %acc.a = phi <2048 x i32> [ poison, %outer.header ], [ %acc.a.next, %inner ]
  %acc.b = phi <2048 x i32> [ %acc.outer, %outer.header ], [ %acc.b.next, %inner ]
  %inner.iv = phi i32 [ 0, %outer.header ], [ 1, %inner ]
  %ld = load <32 x i32>, ptr %in, align 128
  %hi = shufflevector <32 x i32> %ld, <32 x i32> zeroinitializer, <16 x i32> <i32 16, i32 17, i32 18, i32 19, i32 20, i32 21, i32 22, i32 23, i32 24, i32 25, i32 26, i32 27, i32 28, i32 29, i32 30, i32 31>
  %bf = bitcast <16 x i32> %hi to <32 x bfloat>
  %acc.a.next = tail call <2048 x i32> @llvm.aie4.m32x64acc32.v64acc32.upd(<2048 x i32> %acc.a, <64 x i32> zeroinitializer, i32 0)
  %ext = tail call <64 x i32> @llvm.aie4.m32x64acc32.v64acc32.ext(<2048 x i32> %acc.b, i32 0)
  %ext.f = bitcast <64 x i32> %ext to <64 x float>
  %mac = tail call <64 x float> @llvm.aie4.bf16.I512.ACC2048.mmac(<64 x float> %ext.f, <32 x bfloat> %bf, i32 0)
  %mac.i = bitcast <64 x float> %mac to <64 x i32>
  %acc.b.next = tail call <2048 x i32> @llvm.aie4.m32x64acc32.v64acc32.upd(<2048 x i32> %acc.b, <64 x i32> %mac.i, i32 0)
  %inner.done = icmp eq i32 %inner.iv, 1
  br i1 %inner.done, label %outer.latch, label %inner

outer.latch:
  %acc.post = tail call <2048 x i32> @llvm.aie4.m32x64acc32.v64acc32.upd(<2048 x i32> %acc.a, <64 x i32> zeroinitializer, i32 0)
  %outer.iv.next = add i32 %outer.iv, 1
  %outer.done = icmp eq i32 %outer.iv.next, 0
  br i1 %outer.done, label %exit, label %outer.header, !llvm.loop !0

exit:
  ret void
}

declare <64 x float> @llvm.aie4.bf16.I512.ACC2048.mmac(<64 x float>, <32 x bfloat>, i32)
declare <64 x i32> @llvm.aie4.m32x64acc32.v64acc32.ext(<2048 x i32>, i32)
declare <2048 x i32> @llvm.aie4.m32x64acc32.v64acc32.upd(<2048 x i32>, <64 x i32>, i32)

!0 = distinct !{!0, !1, !2, !3}
!1 = !{!"llvm.loop.mustprogress"}
!2 = !{!"llvm.loop.itercount.range", i64 2}
!3 = !{!"llvm.loop.hint.aie-enable-outer-loop-pipelining", i64 1}
