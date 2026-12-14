; This file is licensed under the Apache License v2.0 with LLVM Exceptions.
; See https://llvm.org/LICENSE.txt for license information.
; SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
;
; (c) Copyright 2026 Advanced Micro Devices, Inc. or its affiliates
;
; RUN: llc -mtriple=aie2ps -O2 -aie-enable-outer-loop-pipelining \
; RUN:     -aie-outer-loop-pipelining-mode=first \
; RUN:     -stop-after=machine-sink -o - %s | FileCheck %s --check-prefix=FIRST
; RUN: llc -mtriple=aie2ps -O2 -aie-enable-outer-loop-pipelining \
; RUN:     -aie-outer-loop-pipelining-mode=last \
; RUN:     -stop-after=machine-sink -o - %s | FileCheck %s --check-prefix=LAST
;
; The address of the outer JNZD target is materialized ahead of the peeled
; inner loop in peel-first mode, leaving the first iteration's epilogue
; (firstiter.stage0.bottom) free of it. Peel-last keeps it in the steady
; loop preheader.

; FIRST-LABEL: name: jnzd_target
; FIRST:       bb.{{[0-9]+}}.firstiter.stage0.top:
; FIRST:         [[ADDR:%[0-9]+]]:ep_as_32bit = MOVXM_lng_cg %bb.[[TOP:[0-9]+]]
; FIRST:       bb.{{[0-9]+}}.steady.stage0.bottom:
; FIRST:         LoopJNZ {{%[0-9]+}}, [[ADDR]]
; FIRST:       bb.{{[0-9]+}}.firstiter.stage0.bottom:
; FIRST-NOT:     MOVXM_lng_cg
; FIRST:       bb.{{[0-9]+}}.lastiter.stage1.bottom:

; LAST-LABEL: name: jnzd_target
; LAST:       bb.{{[0-9]+}}.stage0.top:
; LAST-NOT:   {{^  bb\.}}
; LAST:         [[ADDR:%[0-9]+]]:ep_as_32bit = MOVXM_lng_cg
; LAST:       bb.{{[0-9]+}}.steady.stage1.bottom.and.stage0.top:
; LAST:         LoopJNZ {{%[0-9]+}}, [[ADDR]]

declare void @llvm.set.loop.iterations.i32(i32)
declare i1 @llvm.loop.decrement.i32(i32)

define void @jnzd_target(ptr noalias %src, ptr noalias %dst, i32 %N, i32 %M) {
entry:
  %cmp = icmp sgt i32 %N, 1
  br i1 %cmp, label %outer.header, label %exit

outer.header:
  %i = phi i32 [ 0, %entry ], [ %i.next, %outer.latch ]
  %src.ptr = phi ptr [ %src, %entry ], [ %src.next, %outer.latch ]
  %dst.ptr = phi ptr [ %dst, %entry ], [ %dst.next, %outer.latch ]
  %val = load i32, ptr %src.ptr, align 4
  call void @llvm.set.loop.iterations.i32(i32 %M)
  br label %inner.header

inner.header:
  %acc = phi i32 [ 0, %outer.header ], [ %acc.next, %inner.header ]
  %acc.next = add i32 %acc, %val
  %inner.cond = call i1 @llvm.loop.decrement.i32(i32 1)
  br i1 %inner.cond, label %inner.header, label %outer.latch, !llvm.loop !1

outer.latch:
  %result = phi i32 [ %acc.next, %inner.header ]
  store i32 %result, ptr %dst.ptr, align 4
  %src.next = getelementptr inbounds i32, ptr %src.ptr, i32 1
  %dst.next = getelementptr inbounds i32, ptr %dst.ptr, i32 1
  %i.next = add nuw i32 %i, 1
  %outer.cond = icmp eq i32 %i.next, %N
  br i1 %outer.cond, label %exit, label %outer.header, !llvm.loop !0

exit:
  ret void
}

!0 = distinct !{!0, !2, !3}
!1 = distinct !{!1, !2}
!2 = !{!"llvm.loop.mustprogress"}
!3 = !{!"llvm.loop.itercount.range", i32 2}
