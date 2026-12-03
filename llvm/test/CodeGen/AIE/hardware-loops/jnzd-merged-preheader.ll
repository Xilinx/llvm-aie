;
; This file is licensed under the Apache License v2.0 with LLVM Exceptions.
; See https://llvm.org/LICENSE.txt for license information.
; SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
;
; (c) Copyright 2026 Advanced Micro Devices, Inc. or its affiliates
; RUN: not --crash llc -O2 -mtriple=aie2ps %s -o /dev/null 2>&1 | FileCheck %s
; RUN: not --crash llc -O2 -mtriple=aie4 %s -o /dev/null 2>&1 | FileCheck %s

; The JNZD loop %jnzd.header is nested in %outer, whose header only holds PHIs.
; Early tail duplication copies %outer into its predecessors and deletes it, so
; the back edge of %outer lands on %jnzd.header. MachineLoopInfo then merges
; both loops into one with two latches, the JNZD latch and %outer.latch, and
; the hardware loop lowering leaves the JNZD pseudos in place.

; CHECK: LLVM ERROR: AIE Loops: JNZD loop in %bb.{{[0-9]+}} of f could not be lowered

define void @f(i1 %c) {
entry:
  br label %outer

outer:
  br label %jnzd.header

outer.latch:
  store volatile i32 0, ptr null
  br label %outer

jnzd.header:
  %i = phi i32 [ 0, %outer ], [ %inc, %jnzd.latch ]
  br label %inner

inner:
  br i1 %c, label %jnzd.latch, label %inner

jnzd.latch:
  %inc = add i32 %i, 1
  %done = icmp eq i32 %inc, 0
  br i1 %done, label %outer.latch, label %jnzd.header
}
