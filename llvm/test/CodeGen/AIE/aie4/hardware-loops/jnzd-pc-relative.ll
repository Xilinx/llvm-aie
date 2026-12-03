; This file is licensed under the Apache License v2.0 with LLVM Exceptions.
; See https://llvm.org/LICENSE.txt for license information.
; SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
;
; (c) Copyright 2026 Advanced Micro Devices, Inc. or its affiliates

; RUN: llc -mtriple=aie4 -O2 -verify-machineinstrs \
; RUN:   -enable-aie-zero-overhead-loops=false -aie4-pcrel-jnzd=false %s -o - \
; RUN:   | FileCheck %s --check-prefix=ABS
; RUN: llc -mtriple=aie4 -O2 -verify-machineinstrs \
; RUN:   -enable-aie-zero-overhead-loops=false %s -o - | FileCheck %s --check-prefix=PCREL
; RUN: llc -mtriple=aie4 -O2 -verify-machineinstrs \
; RUN:   -enable-aie-zero-overhead-loops=false %s -filetype=obj -o %t
; RUN: llvm-objdump --triple=aie4 -dr %t | FileCheck %s --check-prefix=OBJ

; jnzd can reach its loop header either through a pointer register or as a
; PC-relative displacement. The pointer form costs a movxm to materialize the
; address plus a pointer register held live across the whole loop, so the
; PC-relative form is used whenever it is available.

define void @loop(ptr %p, ptr %q, i32 %n) {
entry:
  br label %body

body:
  %i = phi i32 [ 0, %entry ], [ %i.next, %body ]
  %acc = phi i32 [ 0, %entry ], [ %sum, %body ]
  %pa = getelementptr i32, ptr %p, i32 %i
  %a = load i32, ptr %pa, align 4
  %m1 = mul i32 %a, 3
  %m2 = add i32 %m1, 7
  %m3 = xor i32 %m2, 15
  %m4 = shl i32 %m3, 2
  %sum = add i32 %acc, %m4
  %pb = getelementptr i32, ptr %q, i32 %i
  store i32 %sum, ptr %pb, align 4
  %i.next = add nuw nsw i32 %i, 1
  %done = icmp eq i32 %i.next, %n
  br i1 %done, label %exit, label %body, !llvm.loop !0

exit:
  ret void
}

; The pointer form burns a movxm and an eP register.
; ABS: movxm [[PTR:p[0-9]+]], #.LBB0_1
; ABS: jnzd {{r[0-9]+}}, {{r[0-9]+}}, [[PTR]]

; The PC-relative form needs neither.
; PCREL-NOT: movxm {{p[0-9]+}}, #.LBB0_1
; PCREL: jnzd {{r[0-9]+}}, {{r[0-9]+}}, pc[#.LBB0_1]

; The backward displacement is resolved by the assembler, so nothing is left
; for the linker. 0x74 - 0x34 == 0x40, the loop header checked just above.
; OBJ:      40: {{.*}} lshl
; OBJ:      74: {{.*}} jnzd {{r[0-9]+}}, {{r[0-9]+}}, pc[#-0x34]
; OBJ-NOT:  R_AIE_

!0 = distinct !{!0, !1}
!1 = !{!"llvm.loop.itercount.range", i32 8}
