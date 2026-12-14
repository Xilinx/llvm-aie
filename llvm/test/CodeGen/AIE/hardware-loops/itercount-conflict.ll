; This file is licensed under the Apache License v2.0 with LLVM Exceptions.
; See https://llvm.org/LICENSE.txt for license information.
; SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
;
; (c) Copyright 2026 Advanced Micro Devices, Inc. or its affiliates

; RUN: llc -mtriple=aie2 -stop-after=hardware-loops %s -o /dev/null 2>&1 | FileCheck %s

; A declared minimum iteration count that the loop provably cannot reach is a
; false promise. Report it instead of silently trusting either number.

; CHECK-COUNT-2: warning: {{.*}}loop iteration count metadata [100, inf] excludes the provable trip count (4)

define void @min_above_provable(ptr %p) {
entry:
  br label %loop

loop:
  %i = phi i32 [ 0, %entry ], [ %next, %loop ]
  %addr = getelementptr i32, ptr %p, i32 %i
  store i32 %i, ptr %addr, align 4
  %next = add nuw nsw i32 %i, 1
  %done = icmp eq i32 %next, 4
  br i1 %done, label %exit, label %loop, !llvm.loop !0

exit:
  ret void
}

; CHECK-COUNT-2: warning: {{.*}}loop iteration count metadata [2, 3] excludes the provable trip count (4)

define void @max_below_provable(ptr %p) {
entry:
  br label %loop

loop:
  %i = phi i32 [ 0, %entry ], [ %next, %loop ]
  %addr = getelementptr i32, ptr %p, i32 %i
  store i32 %i, ptr %addr, align 4
  %next = add nuw nsw i32 %i, 1
  %done = icmp eq i32 %next, 4
  br i1 %done, label %exit, label %loop, !llvm.loop !2

exit:
  ret void
}

; A range that contains the provable count is consistent and is silently
; replaced by the exact one. Nothing further is reported, which pins that a
; conflict warns once per pass run; this says nothing about a loop queried
; again by a later pass.

; CHECK-NOT: warning:

define void @range_contains_provable(ptr %p) {
entry:
  br label %loop

loop:
  %i = phi i32 [ 0, %entry ], [ %next, %loop ]
  %addr = getelementptr i32, ptr %p, i32 %i
  store i32 %i, ptr %addr, align 4
  %next = add nuw nsw i32 %i, 1
  %done = icmp eq i32 %next, 4
  br i1 %done, label %exit, label %loop, !llvm.loop !4

exit:
  ret void
}

!0 = distinct !{!0, !1}
!1 = !{!"llvm.loop.itercount.range", i32 100}
!2 = distinct !{!2, !3}
!3 = !{!"llvm.loop.itercount.range", i32 2, i32 3}
!4 = distinct !{!4, !5}
!5 = !{!"llvm.loop.itercount.range", i32 2, i32 8}
