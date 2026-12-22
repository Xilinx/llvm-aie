;
; This file is licensed under the Apache License v2.0 with LLVM Exceptions.
; See https://llvm.org/LICENSE.txt for license information.
; SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
;
; (c) Copyright 2026 Advanced Micro Devices, Inc. or its affiliates

; By default a scalar float add or subtract uses a lane of the vector unit.
; With --aie-ieee-scalar-fadd it calls __addsf3 / __subsf3, which round to
; nearest.
; RUN: llc -O2 -mtriple=aie2p %s -o - | FileCheck %s --check-prefix=VEC
; RUN: llc -O2 -mtriple=aie2p --aie-ieee-scalar-fadd %s -o - | FileCheck %s --check-prefix=IEEE
; RUN: llc -O2 -mtriple=aie2 --aie-ieee-scalar-fadd %s -o - | FileCheck %s --check-prefix=IEEE

; VEC-LABEL: fadd_f32:
; VEC: vadd.f
; VEC-NOT: __addsf3
; IEEE-LABEL: fadd_f32:
; IEEE: jl #__addsf3
; IEEE-NOT: vadd.f
define float @fadd_f32(float %x, float %y) {
  %z = fadd float %x, %y
  ret float %z
}

; VEC-LABEL: fsub_f32:
; VEC: vsub.f
; VEC-NOT: __subsf3
; IEEE-LABEL: fsub_f32:
; IEEE: jl #__subsf3
; IEEE-NOT: vsub.f
define float @fsub_f32(float %x, float %y) {
  %z = fsub float %x, %y
  ret float %z
}

; A call must not be in a zero-overhead loop, so with the libcall the loop is
; not made a hardware loop.
; VEC-LABEL: fadd_loop:
; VEC: movxm ls, #.LBB2_
; VEC-NOT: __addsf3
; IEEE-LABEL: fadd_loop:
; IEEE-NOT: movxm ls
; IEEE-NOT: jnzd
; IEEE: jl #__addsf3
; IEEE-NOT: movxm ls
; IEEE-NOT: jnzd
; IEEE: .Lfunc_end2:
define void @fadd_loop(ptr noalias %a, ptr noalias %b, ptr noalias %o) {
entry:
  br label %loop

loop:
  %i = phi i32 [ 0, %entry ], [ %i.next, %loop ]
  %pa = getelementptr inbounds float, ptr %a, i32 %i
  %pb = getelementptr inbounds float, ptr %b, i32 %i
  %po = getelementptr inbounds float, ptr %o, i32 %i
  %x = load float, ptr %pa, align 4
  %y = load float, ptr %pb, align 4
  %z = fadd float %x, %y
  store float %z, ptr %po, align 4
  %i.next = add nuw nsw i32 %i, 1
  %done = icmp eq i32 %i.next, 64
  br i1 %done, label %exit, label %loop

exit:
  ret void
}
