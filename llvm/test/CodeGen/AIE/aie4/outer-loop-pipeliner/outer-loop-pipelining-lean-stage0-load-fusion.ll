; This file is licensed under the Apache License v2.0 with LLVM Exceptions.
; See https://llvm.org/LICENSE.txt for license information.
; SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
;
; (c) Copyright 2026 Advanced Micro Devices, Inc. or its affiliates
;
; RUN: llc -mtriple=aie4 -O2 -aie-enable-outer-loop-pointer-opt=false -aie-enable-outer-loop-pipelining \
; RUN:     -aie-outer-loop-pipelining-lean-stage0 \
; RUN:     -stop-after=aie-outer-loop-pipeliner -o - %s | FileCheck %s --check-prefix=LEAN
; RUN: llc -mtriple=aie4 -O2 -aie-enable-outer-loop-pointer-opt=false -aie-enable-outer-loop-pipelining \
; RUN:     -aie-outer-loop-pipelining-lean-stage0 -aie-outer-loop-pipelining-speculative \
; RUN:     -stop-after=aie-outer-loop-pipeliner -o - %s | FileCheck %s --check-prefix=SPEC
; RUN: llc -mtriple=aie4 -O2 -aie-enable-outer-loop-pointer-opt=false -aie-enable-outer-loop-pipelining \
; RUN:     -aie-outer-loop-pipelining-split-prologue=false \
; RUN:     -stop-after=aie-outer-loop-pipeliner -o - %s | FileCheck %s --check-prefix=NOSPLIT

; Two pointer streams feed the inner loop. %a.val is a plain vector load, so
; lean stage 0 prefetches it. %b.val only feeds insert.staging, which AIE4
; fuses with its load into one load-to-staging; lean stage 0 keeps that load in
; stage 1 next to the insert.
;
; Each stream's inner-loop start step is one GEP past the outer pointer PHI.
; %a.start is promoted to stage 0: every top-block access through %a.ptr is in
; stage 0. %b.start stays in stage 1: the stage-1 load of %b.val still
; addresses through %b.ptr, and promoting the step would keep two loop-carried
; copies of the B pointer alive.
;
; With a speculative last iteration, lean stage 0 keeps its previous selection:
; both loads and both start steps are prefetched, and %b.val reaches
; insert.staging through a stage-0 merge PHI.
;
; Without lean stage 0, the side-effecting insert keeps the stage-0 collection
; empty and both start steps are the only stage-0 candidates; they are still
; promoted there.

declare void @llvm.aie4.insert.staging.bf16.I1024(<64 x bfloat>, i32, i32)
declare void @llvm.set.loop.iterations.i32(i32)
declare i1 @llvm.loop.decrement.i32(i32)

define void @lean_stage0_staging_load(ptr %a, ptr %b, ptr %c, i32 %n, i32 %m) {
entry:
  %has.work = icmp ugt i32 %n, 1
  br i1 %has.work, label %outer.header, label %exit

outer.header:
  %i = phi i32 [ 0, %entry ], [ %i.next, %outer.latch ]
  %a.ptr = phi ptr [ %a, %entry ], [ %a.ptr.next, %outer.latch ]
  %b.ptr = phi ptr [ %b, %entry ], [ %b.ptr.next, %outer.latch ]
  %c.ptr = phi ptr [ %c, %entry ], [ %c.ptr.next, %outer.latch ]
  %a.val = load <16 x i32>, ptr %a.ptr, align 64
  %a.start = getelementptr inbounds i8, ptr %a.ptr, i32 64
  %b.val = load <64 x bfloat>, ptr %b.ptr, align 128
  %b.start = getelementptr inbounds i8, ptr %b.ptr, i32 128
  call void @llvm.aie4.insert.staging.bf16.I1024(<64 x bfloat> %b.val, i32 0, i32 2)
  call void @llvm.set.loop.iterations.i32(i32 %m)
  br label %inner.header

inner.header:
  %a.cur = phi ptr [ %a.start, %outer.header ], [ %a.cur.next, %inner.header ]
  %b.cur = phi ptr [ %b.start, %outer.header ], [ %b.cur.next, %inner.header ]
  %acc = phi <16 x i32> [ %a.val, %outer.header ], [ %acc.next, %inner.header ]
  %a.in = load <16 x i32>, ptr %a.cur, align 64
  %acc.next = add <16 x i32> %acc, %a.in
  %a.cur.next = getelementptr inbounds i8, ptr %a.cur, i32 64
  %b.in = load <64 x bfloat>, ptr %b.cur, align 128
  call void @llvm.aie4.insert.staging.bf16.I1024(<64 x bfloat> %b.in, i32 1, i32 2)
  %b.cur.next = getelementptr inbounds i8, ptr %b.cur, i32 128
  %inner.cond = call i1 @llvm.loop.decrement.i32(i32 1)
  br i1 %inner.cond, label %inner.header, label %outer.latch, !llvm.loop !1

outer.latch:
  store <16 x i32> %acc.next, ptr %c.ptr, align 64
  %a.ptr.next = getelementptr inbounds i8, ptr %a.ptr, i32 4096
  %b.ptr.next = getelementptr inbounds i8, ptr %b.ptr, i32 4096
  %c.ptr.next = getelementptr inbounds i8, ptr %c.ptr, i32 64
  %i.next = add nuw i32 %i, 1
  %outer.cond = icmp eq i32 %i.next, %n
  br i1 %outer.cond, label %exit, label %outer.header, !llvm.loop !0

exit:
  ret void
}

; LEAN-LABEL: stage0.top:
; LEAN-NEXT:    [[A_VAL:%.*]] = load <16 x i32>, ptr %a, align 64
; LEAN-NEXT:    [[A_START:%.*]] = getelementptr inbounds i8, ptr %a, i32 64
; LEAN-NOT:     load
; LEAN-NOT:     getelementptr
; LEAN:         br label %steady.stage1.top
; LEAN-LABEL: steady.stage1.top:
; LEAN:         [[B_PTR:%.*]] = phi ptr {{.*}}[ %b, %stage0.top ]
; LEAN:         [[A_START_PHI:%.*]] = phi ptr [ [[A_START]], %stage0.top ]
; LEAN-NOT:     load <16 x i32>
; LEAN:         [[B_VAL:%.*]] = load <64 x bfloat>, ptr [[B_PTR]], align 128
; LEAN-NEXT:    [[B_START:%.*]] = getelementptr inbounds i8, ptr [[B_PTR]], i32 128
; LEAN-NEXT:    call void @llvm.aie4.insert.staging.bf16.I1024(<64 x bfloat> [[B_VAL]], i32 0, i32 2)
; LEAN-LABEL: steady.stage1.inner.inner.header:
; LEAN-NEXT:    phi ptr [ [[A_START_PHI]], %steady.stage1.top ]
; LEAN-NEXT:    phi ptr [ [[B_START]], %steady.stage1.top ]

; SPEC-LABEL: stage0.top:
; SPEC-NEXT:    [[A_VAL:%.*]] = load <16 x i32>, ptr %a, align 64
; SPEC-NEXT:    [[A_START:%.*]] = getelementptr inbounds i8, ptr %a, i32 64
; SPEC-NEXT:    [[B_VAL:%.*]] = load <64 x bfloat>, ptr %b, align 128
; SPEC-NEXT:    [[B_START:%.*]] = getelementptr inbounds i8, ptr %b, i32 128
; SPEC-NOT:     load
; SPEC-NOT:     getelementptr
; SPEC:         br label %steady.stage1.top
; SPEC-LABEL: steady.stage1.top:
; SPEC:         [[A_START_PHI:%.*]] = phi ptr [ [[A_START]], %stage0.top ]
; SPEC-NEXT:    [[B_VAL_PHI:%.*]] = phi <64 x bfloat> [ [[B_VAL]], %stage0.top ]
; SPEC-NEXT:    [[B_START_PHI:%.*]] = phi ptr [ [[B_START]], %stage0.top ]
; SPEC-NOT:     load
; SPEC:         call void @llvm.aie4.insert.staging.bf16.I1024(<64 x bfloat> [[B_VAL_PHI]], i32 0, i32 2)
; SPEC-LABEL: steady.stage1.inner.inner.header:
; SPEC-NEXT:    phi ptr [ [[A_START_PHI]], %steady.stage1.top ]
; SPEC-NEXT:    phi ptr [ [[B_START_PHI]], %steady.stage1.top ]
; SPEC-NOT:     lastiter

; NOSPLIT-LABEL: stage0.top:
; NOSPLIT-NEXT:    [[A_START:%.*]] = getelementptr inbounds i8, ptr %a, i32 64
; NOSPLIT-NEXT:    [[B_START:%.*]] = getelementptr inbounds i8, ptr %b, i32 128
; NOSPLIT-NOT:     load
; NOSPLIT:         br label %steady.stage1.top
; NOSPLIT-LABEL: steady.stage1.top:
; NOSPLIT:         load <16 x i32>
; NOSPLIT:         load <64 x bfloat>
; NOSPLIT-NOT:     getelementptr inbounds i8, ptr {{.*}}, i32 128
; NOSPLIT:         call void @llvm.aie4.insert.staging.bf16.I1024

!0 = distinct !{!0, !2, !3}
!1 = distinct !{!1, !2}
!2 = !{!"llvm.loop.mustprogress"}
!3 = !{!"llvm.loop.itercount.range", i32 2}
