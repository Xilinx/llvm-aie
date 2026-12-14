; This file is licensed under the Apache License v2.0 with LLVM Exceptions.
; See https://llvm.org/LICENSE.txt for license information.
; SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
;
; (c) Copyright 2026 Advanced Micro Devices, Inc. or its affiliates
;
; RUN: llc -mtriple=aie4 -O2 -aie-enable-outer-loop-pointer-opt=false -aie-enable-outer-loop-pipelining \
; RUN:     -aie-outer-loop-pipelining-lean-stage0 \
; RUN:     -stop-after=aie-outer-loop-pipeliner -o - %s | FileCheck %s --check-prefixes=CHECK,PEEL
; RUN: llc -mtriple=aie4 -O2 -aie-enable-outer-loop-pointer-opt=false -aie-enable-outer-loop-pipelining \
; RUN:     -aie-outer-loop-pipelining-lean-stage0 -aie-outer-loop-pipelining-speculative \
; RUN:     -stop-after=aie-outer-loop-pipeliner -o - %s | FileCheck %s --check-prefixes=CHECK,SPEC

; Lean stage 0 prefetches the weight row of the next outer iteration. A
; staging insert of that row moves to stage 0 with its load, together with the
; +1 step of its index and the width casts of that step, so that instruction
; selection can still fold load, insert and step into one post-incrementing
; VLDB into the staging matrix.
;
; The insert writes the staging matrix, so it only moves when stage 0 is not
; speculated (PEEL; the last iteration is peeled), and only when no earlier
; side effect of the outer header stays in stage 1. When speculating (SPEC),
; the insert and its index step stay in stage 1 and only the load moves.

declare void @llvm.aie4.insert.staging.bf16.I1024(<64 x bfloat>, i32, i32)
declare void @llvm.aie4.insert.staging.int.I1024(<128 x i8>, i32, i32)
declare void @llvm.aie4.insert.staging.fp8.I1024(<128 x i8>, i32)
declare void @llvm.aie4.insert.staging.sparsity.int32.I1024(ptr)
declare void @llvm.aie4.staging.to.matrix.I32768()
declare void @llvm.set.loop.iterations.i32(i32)
declare i1 @llvm.loop.decrement.i32(i32)

; A 5-bit index kept in an i8, as the GEMM kernels do.
; CHECK-LABEL: define void @index_i5_in_i8(
; CHECK-LABEL: stage0.top:
; CHECK:         load <64 x bfloat>
; PEEL-NEXT:     zext i8
; PEEL-NEXT:     call void @llvm.aie4.insert.staging.bf16.I1024
; PEEL-NEXT:     trunc i8 {{.*}} to i5
; PEEL-NEXT:     add i5 {{.*}}, 1
; PEEL-NEXT:     zext i5 {{.*}} to i8
; SPEC-NOT:      @llvm.aie4.insert.staging
; CHECK:         br label %steady.stage1.top
; CHECK-LABEL: steady.stage1.top:
; PEEL-NOT:      @llvm.aie4.insert.staging
; PEEL-NOT:      add i5
; SPEC:          call void @llvm.aie4.insert.staging.bf16.I1024
; SPEC:          add i5 {{.*}}, 1
; CHECK:         br label
; CHECK-LABEL: steady.stage1.bottom.and.stage0.top:
; CHECK:         call void @llvm.aie4.staging.to.matrix.I32768()
; CHECK:         load <64 x bfloat>
; PEEL:          call void @llvm.aie4.insert.staging.bf16.I1024
; PEEL:          add i5 {{.*}}, 1
; SPEC-NOT:      @llvm.aie4.insert.staging
; CHECK:         br
; PEEL-LABEL:  lastiter.stage1.top:
; PEEL-NOT:      @llvm.aie4.insert.staging
; PEEL:          br label
; SPEC-NOT:    lastiter
; CHECK-LABEL: exit:
define void @index_i5_in_i8(ptr %w, ptr %a, ptr %c, i32 %n, i32 %m) {
entry:
  %has.work = icmp ugt i32 %n, 1
  br i1 %has.work, label %outer.header, label %exit

outer.header:
  %i = phi i32 [ 0, %entry ], [ %i.next, %outer.latch ]
  %w.ptr = phi ptr [ %w, %entry ], [ %w.ptr.next, %outer.latch ]
  %iw = phi i8 [ 0, %entry ], [ %iw.next, %outer.latch ]
  %c.ptr = phi ptr [ %c, %entry ], [ %c.ptr.next, %outer.latch ]
  %row = load <64 x bfloat>, ptr %w.ptr, align 128
  %idx = zext i8 %iw to i32
  call void @llvm.aie4.insert.staging.bf16.I1024(<64 x bfloat> %row, i32 %idx, i32 2)
  %iw.narrow = trunc i8 %iw to i5
  %iw.inc = add i5 %iw.narrow, 1
  %iw.next = zext i5 %iw.inc to i8
  %w.ptr.next = getelementptr inbounds i8, ptr %w.ptr, i32 128
  call void @llvm.set.loop.iterations.i32(i32 %m)
  br label %inner.header

inner.header:
  %acc = phi i32 [ 0, %outer.header ], [ %acc.next, %inner.header ]
  %a.val = load i32, ptr %a, align 4
  %acc.next = add i32 %acc, %a.val
  %inner.cond = call i1 @llvm.loop.decrement.i32(i32 1)
  br i1 %inner.cond, label %inner.header, label %outer.latch, !llvm.loop !1

outer.latch:
  call void @llvm.aie4.staging.to.matrix.I32768()
  store i32 %acc.next, ptr %c.ptr, align 4
  %c.ptr.next = getelementptr inbounds i32, ptr %c.ptr, i32 1
  %i.next = add nuw i32 %i, 1
  %outer.cond = icmp eq i32 %i.next, %n
  br i1 %outer.cond, label %exit, label %outer.header, !llvm.loop !0

exit:
  ret void
}

; An i32 index stepped without width casts. The int staging insert is handled
; like the bf16 one.
; CHECK-LABEL: define void @index_i32(
; CHECK-LABEL: stage0.top:
; CHECK:         load <128 x i8>
; PEEL-NEXT:     call void @llvm.aie4.insert.staging.int.I1024
; PEEL-NEXT:     add i32 {{.*}}, 1
; SPEC-NOT:      @llvm.aie4.insert.staging
; CHECK:         br label %steady.stage1.top
; CHECK-LABEL: steady.stage1.top:
; PEEL-NOT:      @llvm.aie4.insert.staging
; SPEC:          call void @llvm.aie4.insert.staging.int.I1024
; CHECK:         br label
; CHECK-LABEL: exit:
define void @index_i32(ptr %w, ptr %a, ptr %c, i32 %n, i32 %m, i32 %iw0) {
entry:
  %has.work = icmp ugt i32 %n, 1
  br i1 %has.work, label %outer.header, label %exit

outer.header:
  %i = phi i32 [ 0, %entry ], [ %i.next, %outer.latch ]
  %w.ptr = phi ptr [ %w, %entry ], [ %w.ptr.next, %outer.latch ]
  %iw = phi i32 [ %iw0, %entry ], [ %iw.next, %outer.latch ]
  %c.ptr = phi ptr [ %c, %entry ], [ %c.ptr.next, %outer.latch ]
  %row = load <128 x i8>, ptr %w.ptr, align 128
  call void @llvm.aie4.insert.staging.int.I1024(<128 x i8> %row, i32 %iw, i32 2)
  %iw.next = add i32 %iw, 1
  %w.ptr.next = getelementptr inbounds i8, ptr %w.ptr, i32 128
  call void @llvm.set.loop.iterations.i32(i32 %m)
  br label %inner.header

inner.header:
  %acc = phi i32 [ 0, %outer.header ], [ %acc.next, %inner.header ]
  %a.val = load i32, ptr %a, align 4
  %acc.next = add i32 %acc, %a.val
  %inner.cond = call i1 @llvm.loop.decrement.i32(i32 1)
  br i1 %inner.cond, label %inner.header, label %outer.latch, !llvm.loop !1

outer.latch:
  call void @llvm.aie4.staging.to.matrix.I32768()
  store i32 %acc.next, ptr %c.ptr, align 4
  %c.ptr.next = getelementptr inbounds i32, ptr %c.ptr, i32 1
  %i.next = add nuw i32 %i, 1
  %outer.cond = icmp eq i32 %i.next, %n
  br i1 %outer.cond, label %exit, label %outer.header, !llvm.loop !0

exit:
  ret void
}

; A step other than +1 is not folded into the insert, so it stays in stage 1.
; The fp8 insert has no mode operand.
; CHECK-LABEL: define void @step_by_two(
; CHECK-LABEL: stage0.top:
; CHECK:         load <128 x i8>
; PEEL-NEXT:     call void @llvm.aie4.insert.staging.fp8.I1024
; CHECK-NOT:     add i32
; CHECK:         br label %steady.stage1.top
; CHECK-LABEL: steady.stage1.top:
; PEEL-NOT:      @llvm.aie4.insert.staging
; SPEC:          call void @llvm.aie4.insert.staging.fp8.I1024
; CHECK:         add i32 {{.*}}, 2
; CHECK:         br label
; CHECK-LABEL: exit:
define void @step_by_two(ptr %w, ptr %a, ptr %c, i32 %n, i32 %m, i32 %iw0) {
entry:
  %has.work = icmp ugt i32 %n, 1
  br i1 %has.work, label %outer.header, label %exit

outer.header:
  %i = phi i32 [ 0, %entry ], [ %i.next, %outer.latch ]
  %w.ptr = phi ptr [ %w, %entry ], [ %w.ptr.next, %outer.latch ]
  %iw = phi i32 [ %iw0, %entry ], [ %iw.next, %outer.latch ]
  %c.ptr = phi ptr [ %c, %entry ], [ %c.ptr.next, %outer.latch ]
  %row = load <128 x i8>, ptr %w.ptr, align 128
  call void @llvm.aie4.insert.staging.fp8.I1024(<128 x i8> %row, i32 %iw)
  %iw.next = add i32 %iw, 2
  %w.ptr.next = getelementptr inbounds i8, ptr %w.ptr, i32 128
  call void @llvm.set.loop.iterations.i32(i32 %m)
  br label %inner.header

inner.header:
  %acc = phi i32 [ 0, %outer.header ], [ %acc.next, %inner.header ]
  %a.val = load i32, ptr %a, align 4
  %acc.next = add i32 %acc, %a.val
  %inner.cond = call i1 @llvm.loop.decrement.i32(i32 1)
  br i1 %inner.cond, label %inner.header, label %outer.latch, !llvm.loop !1

outer.latch:
  call void @llvm.aie4.staging.to.matrix.I32768()
  store i32 %acc.next, ptr %c.ptr, align 4
  %c.ptr.next = getelementptr inbounds i32, ptr %c.ptr, i32 1
  %i.next = add nuw i32 %i, 1
  %outer.cond = icmp eq i32 %i.next, %n
  br i1 %outer.cond, label %exit, label %outer.header, !llvm.loop !0

exit:
  ret void
}

; Two rows inserted at constant indices: both inserts move, in order, and
; there is no index step to move with them.
; CHECK-LABEL: define void @two_rows_constant_index(
; CHECK-LABEL: stage0.top:
; PEEL:          call void @llvm.aie4.insert.staging.bf16.I1024(<64 x bfloat> {{.*}}, i32 0, i32 2)
; PEEL:          call void @llvm.aie4.insert.staging.bf16.I1024(<64 x bfloat> {{.*}}, i32 1, i32 2)
; SPEC-NOT:      @llvm.aie4.insert.staging
; CHECK:         br label %steady.stage1.top
; CHECK-LABEL: steady.stage1.top:
; PEEL-NOT:      @llvm.aie4.insert.staging
; SPEC:          call void @llvm.aie4.insert.staging.bf16.I1024(<64 x bfloat> {{.*}}, i32 0, i32 2)
; SPEC:          call void @llvm.aie4.insert.staging.bf16.I1024(<64 x bfloat> {{.*}}, i32 1, i32 2)
; CHECK:         br label
; CHECK-LABEL: exit:
define void @two_rows_constant_index(ptr %w, ptr %a, ptr %c, i32 %n, i32 %m) {
entry:
  %has.work = icmp ugt i32 %n, 1
  br i1 %has.work, label %outer.header, label %exit

outer.header:
  %i = phi i32 [ 0, %entry ], [ %i.next, %outer.latch ]
  %w.ptr = phi ptr [ %w, %entry ], [ %w.ptr.next, %outer.latch ]
  %c.ptr = phi ptr [ %c, %entry ], [ %c.ptr.next, %outer.latch ]
  %row0 = load <64 x bfloat>, ptr %w.ptr, align 128
  call void @llvm.aie4.insert.staging.bf16.I1024(<64 x bfloat> %row0, i32 0, i32 2)
  %w.ptr.1 = getelementptr inbounds i8, ptr %w.ptr, i32 128
  %row1 = load <64 x bfloat>, ptr %w.ptr.1, align 128
  call void @llvm.aie4.insert.staging.bf16.I1024(<64 x bfloat> %row1, i32 1, i32 2)
  %w.ptr.next = getelementptr inbounds i8, ptr %w.ptr, i32 256
  call void @llvm.set.loop.iterations.i32(i32 %m)
  br label %inner.header

inner.header:
  %acc = phi i32 [ 0, %outer.header ], [ %acc.next, %inner.header ]
  %a.val = load i32, ptr %a, align 4
  %acc.next = add i32 %acc, %a.val
  %inner.cond = call i1 @llvm.loop.decrement.i32(i32 1)
  br i1 %inner.cond, label %inner.header, label %outer.latch, !llvm.loop !1

outer.latch:
  call void @llvm.aie4.staging.to.matrix.I32768()
  store i32 %acc.next, ptr %c.ptr, align 4
  %c.ptr.next = getelementptr inbounds i32, ptr %c.ptr, i32 1
  %i.next = add nuw i32 %i, 1
  %outer.cond = icmp eq i32 %i.next, %n
  br i1 %outer.cond, label %exit, label %outer.header, !llvm.loop !0

exit:
  ret void
}

; The staging matrix is transferred at the start of the outer header. Moving
; the insert to stage 0 would run it before that transfer, so the insert and
; its index step stay in stage 1; only the load moves.
; CHECK-LABEL: define void @after_staging_to_matrix(
; CHECK-LABEL: stage0.top:
; CHECK:         load <64 x bfloat>
; CHECK-NOT:     @llvm.aie4.insert.staging
; CHECK-NOT:     add i32
; CHECK:         br label %steady.stage1.top
; CHECK-LABEL: steady.stage1.top:
; CHECK:         call void @llvm.aie4.staging.to.matrix.I32768()
; CHECK:         call void @llvm.aie4.insert.staging.bf16.I1024
; CHECK:         add i32 {{.*}}, 1
; CHECK:         br label
; CHECK-LABEL: exit:
define void @after_staging_to_matrix(ptr %w, ptr %a, ptr %c, i32 %n, i32 %m, i32 %iw0) {
entry:
  %has.work = icmp ugt i32 %n, 1
  br i1 %has.work, label %outer.header, label %exit

outer.header:
  %i = phi i32 [ 0, %entry ], [ %i.next, %outer.latch ]
  %w.ptr = phi ptr [ %w, %entry ], [ %w.ptr.next, %outer.latch ]
  %iw = phi i32 [ %iw0, %entry ], [ %iw.next, %outer.latch ]
  %c.ptr = phi ptr [ %c, %entry ], [ %c.ptr.next, %outer.latch ]
  call void @llvm.aie4.staging.to.matrix.I32768()
  %row = load <64 x bfloat>, ptr %w.ptr, align 128
  call void @llvm.aie4.insert.staging.bf16.I1024(<64 x bfloat> %row, i32 %iw, i32 2)
  %iw.next = add i32 %iw, 1
  %w.ptr.next = getelementptr inbounds i8, ptr %w.ptr, i32 128
  call void @llvm.set.loop.iterations.i32(i32 %m)
  br label %inner.header

inner.header:
  %acc = phi i32 [ 0, %outer.header ], [ %acc.next, %inner.header ]
  %a.val = load i32, ptr %a, align 4
  %acc.next = add i32 %acc, %a.val
  %inner.cond = call i1 @llvm.loop.decrement.i32(i32 1)
  br i1 %inner.cond, label %inner.header, label %outer.latch, !llvm.loop !1

outer.latch:
  store i32 %acc.next, ptr %c.ptr, align 4
  %c.ptr.next = getelementptr inbounds i32, ptr %c.ptr, i32 1
  %i.next = add nuw i32 %i, 1
  %outer.cond = icmp eq i32 %i.next, %n
  br i1 %outer.cond, label %exit, label %outer.header, !llvm.loop !0

exit:
  ret void
}

; The row is also used outside the insert, so it is not inserted straight from
; its load; the insert stays in stage 1.
; CHECK-LABEL: define void @row_with_other_user(
; CHECK-LABEL: stage0.top:
; CHECK:         load <64 x bfloat>
; CHECK-NOT:     @llvm.aie4.insert.staging
; CHECK:         br label %steady.stage1.top
; CHECK-LABEL: steady.stage1.top:
; CHECK:         call void @llvm.aie4.insert.staging.bf16.I1024
; CHECK:         br label
; CHECK-LABEL: exit:
define void @row_with_other_user(ptr %w, ptr %a, ptr %c, i32 %n, i32 %m, i32 %iw0) {
entry:
  %has.work = icmp ugt i32 %n, 1
  br i1 %has.work, label %outer.header, label %exit

outer.header:
  %i = phi i32 [ 0, %entry ], [ %i.next, %outer.latch ]
  %w.ptr = phi ptr [ %w, %entry ], [ %w.ptr.next, %outer.latch ]
  %iw = phi i32 [ %iw0, %entry ], [ %iw.next, %outer.latch ]
  %c.ptr = phi ptr [ %c, %entry ], [ %c.ptr.next, %outer.latch ]
  %row = load <64 x bfloat>, ptr %w.ptr, align 128
  call void @llvm.aie4.insert.staging.bf16.I1024(<64 x bfloat> %row, i32 %iw, i32 2)
  %iw.next = add i32 %iw, 1
  %first = extractelement <64 x bfloat> %row, i32 0
  %first.bits = bitcast bfloat %first to i16
  %first.ext = zext i16 %first.bits to i32
  %w.ptr.next = getelementptr inbounds i8, ptr %w.ptr, i32 128
  call void @llvm.set.loop.iterations.i32(i32 %m)
  br label %inner.header

inner.header:
  %acc = phi i32 [ %first.ext, %outer.header ], [ %acc.next, %inner.header ]
  %a.val = load i32, ptr %a, align 4
  %acc.next = add i32 %acc, %a.val
  %inner.cond = call i1 @llvm.loop.decrement.i32(i32 1)
  br i1 %inner.cond, label %inner.header, label %outer.latch, !llvm.loop !1

outer.latch:
  call void @llvm.aie4.staging.to.matrix.I32768()
  store i32 %acc.next, ptr %c.ptr, align 4
  %c.ptr.next = getelementptr inbounds i32, ptr %c.ptr, i32 1
  %i.next = add nuw i32 %i, 1
  %outer.cond = icmp eq i32 %i.next, %n
  br i1 %outer.cond, label %exit, label %outer.header, !llvm.loop !0

exit:
  ret void
}

; The sparsity staging insert takes a pointer and is not fused with a load:
; it is not a lean stage-0 intrinsic and stays in stage 1.
; CHECK-LABEL: define void @sparsity_insert(
; CHECK-LABEL: stage0.top:
; CHECK:         load ptr
; CHECK-NOT:     @llvm.aie4.insert.staging
; CHECK:         br label %steady.stage1.top
; CHECK-LABEL: steady.stage1.top:
; CHECK:         call void @llvm.aie4.insert.staging.sparsity.int32.I1024
; CHECK:         br label
; CHECK-LABEL: exit:
define void @sparsity_insert(ptr %w, ptr %a, ptr %c, i32 %n, i32 %m) {
entry:
  %has.work = icmp ugt i32 %n, 1
  br i1 %has.work, label %outer.header, label %exit

outer.header:
  %i = phi i32 [ 0, %entry ], [ %i.next, %outer.latch ]
  %w.ptr = phi ptr [ %w, %entry ], [ %w.ptr.next, %outer.latch ]
  %c.ptr = phi ptr [ %c, %entry ], [ %c.ptr.next, %outer.latch ]
  %mask.ptr = load ptr, ptr %w.ptr, align 4
  call void @llvm.aie4.insert.staging.sparsity.int32.I1024(ptr %mask.ptr)
  %w.ptr.next = getelementptr inbounds i8, ptr %w.ptr, i32 4
  call void @llvm.set.loop.iterations.i32(i32 %m)
  br label %inner.header

inner.header:
  %acc = phi i32 [ 0, %outer.header ], [ %acc.next, %inner.header ]
  %a.val = load i32, ptr %a, align 4
  %acc.next = add i32 %acc, %a.val
  %inner.cond = call i1 @llvm.loop.decrement.i32(i32 1)
  br i1 %inner.cond, label %inner.header, label %outer.latch, !llvm.loop !1

outer.latch:
  call void @llvm.aie4.staging.to.matrix.I32768()
  store i32 %acc.next, ptr %c.ptr, align 4
  %c.ptr.next = getelementptr inbounds i32, ptr %c.ptr, i32 1
  %i.next = add nuw i32 %i, 1
  %outer.cond = icmp eq i32 %i.next, %n
  br i1 %outer.cond, label %exit, label %outer.header, !llvm.loop !0

exit:
  ret void
}

!0 = distinct !{!0, !2, !3}
!1 = distinct !{!1, !2}
!2 = !{!"llvm.loop.mustprogress"}
!3 = !{!"llvm.loop.itercount.range", i32 2}
