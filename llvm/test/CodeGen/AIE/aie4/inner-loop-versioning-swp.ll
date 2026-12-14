; This file is licensed under the Apache License v2.0 with LLVM Exceptions.
; See https://llvm.org/LICENSE.txt for license information.
; SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
;
; (c) Copyright 2026 Advanced Micro Devices, Inc. or its affiliates
;
; End-to-end on AIE4: a versioned loop that the post-pipeliner can schedule gets
; its guard threshold patched with the required stage count. The threshold is a
; dedicated side-effecting multi-slot pseudo (so MachineCSE never merges sibling
; guards' placeholders); the post-RA scheduler materializes it into a concrete
; scalar move. Without patching, the placeholder would stay at -1.
;
; Unlike the aie2 and aie2ps variants, this loop is recurrence-bound on AIE4
; (RecMII 16 against ResMII 7), so the whole body fits in a single stage: the
; patched threshold is 1 and neither copy peels. What this pins down for AIE4 is
; the plumbing, i.e. that the intrinsic reaches the pseudo and the pseudo is
; patched with the stage count and materialized. The threshold/peel coupling for
; NStages >= 2 is covered by the aie2 and aie2ps variants.
;
; RUN: llc -mtriple=aie4 -O2 -aie-force-postpipeliner %s -o - | FileCheck %s

; CHECK-LABEL: versioned:
; The guard block holds the patched threshold (the stage count) and the unsigned
; trip-count compare selecting the pipelined vs fallback copy. The threshold is a
; small positive constant materialized into a scalar register (a mov, no
; slot-blocking movxm), and the compare tests the trip count against it.
; CHECK: mov [[THR:r[0-9]+]], #[[NSTAGES:[1-9][0-9]*]]
; CHECK: ltu r{{[0-9]+}}, r{{[0-9]+}}, [[THR]]
; The low-trip-count (fallback) copy runs the loop verbatim: its ZOL count is
; unpeeled.
; CHECK-LABEL: %loop.ph
; CHECK: add.nc lc, r{{[0-9]+}}, #0
; The high-trip-count copy peels NStages-1 stages from its ZOL count. NStages is
; 1 here, so the adjustment is 0.
; CHECK-LABEL: %loop.ph.lver.high
; CHECK: add.nc lc, r{{[0-9]+}}, #0

define void @versioned(ptr noalias %a, ptr noalias %b, i32 %n) {
entry:
  br label %loop
loop:
  %i = phi i32 [ 0, %entry ], [ %i.next, %loop ]
  %pa = getelementptr i32, ptr %a, i32 %i
  %x = load i32, ptr %pa, align 4
  %m1 = mul i32 %x, %x
  %m2 = mul i32 %m1, %x
  %m3 = add i32 %m2, %m1
  %m4 = xor i32 %m3, %x
  %pb = getelementptr i32, ptr %b, i32 %i
  store i32 %m4, ptr %pb, align 4
  %i.next = add i32 %i, 1
  %c = icmp slt i32 %i.next, %n
  br i1 %c, label %loop, label %exit, !llvm.loop !0
exit:
  ret void
}

!0 = distinct !{!0, !1}
!1 = !{!"llvm.loop.hint.aie-loop-versioning", i64 1}
