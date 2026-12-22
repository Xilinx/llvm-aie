; This file is licensed under the Apache License v2.0 with LLVM Exceptions.
; See https://llvm.org/LICENSE.txt for license information.
; SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
;
; RUN: llc -mtriple=aie2ps -O2 -stop-after=aie-sink-preheader-loads %s -o - | FileCheck %s
; RUN: llc -mtriple=aie2ps -O2 -stop-after=aie-sink-preheader-loads -aie-sink-preheader-loads-bytes=0 %s -o - \
; RUN:   | FileCheck %s --check-prefix=OFF
;
; Thirteen invariant <64 x i8> loads (832 bytes, more than the 768-byte vector register file) sit in the
; preheader of a loop: they move back next to their uses when the loop only stores to another (noalias)
; object, and stay where LICM put them when the loop may write the loaded memory or the pass is off.

; CHECK-LABEL: @sink_many(
; CHECK:       loop:
; CHECK-COUNT-13: = load <64 x i8>
; CHECK-LABEL: @keep_clobbered(
; CHECK:       loop:
; CHECK-NOT:   = load <64 x i8>
; CHECK:       ret void
; OFF-LABEL:   @sink_many(
; OFF:         loop:
; OFF-NOT:     = load <64 x i8>
; OFF:         ret void

define void @sink_many(ptr noalias %a, ptr noalias %c, i32 %n) {
entry:
  br label %ph
ph:
  %p0 = getelementptr inbounds <64 x i8>, ptr %a, i32 0
  %v0 = load <64 x i8>, ptr %p0, align 64
  %p1 = getelementptr inbounds <64 x i8>, ptr %a, i32 1
  %v1 = load <64 x i8>, ptr %p1, align 64
  %p2 = getelementptr inbounds <64 x i8>, ptr %a, i32 2
  %v2 = load <64 x i8>, ptr %p2, align 64
  %p3 = getelementptr inbounds <64 x i8>, ptr %a, i32 3
  %v3 = load <64 x i8>, ptr %p3, align 64
  %p4 = getelementptr inbounds <64 x i8>, ptr %a, i32 4
  %v4 = load <64 x i8>, ptr %p4, align 64
  %p5 = getelementptr inbounds <64 x i8>, ptr %a, i32 5
  %v5 = load <64 x i8>, ptr %p5, align 64
  %p6 = getelementptr inbounds <64 x i8>, ptr %a, i32 6
  %v6 = load <64 x i8>, ptr %p6, align 64
  %p7 = getelementptr inbounds <64 x i8>, ptr %a, i32 7
  %v7 = load <64 x i8>, ptr %p7, align 64
  %p8 = getelementptr inbounds <64 x i8>, ptr %a, i32 8
  %v8 = load <64 x i8>, ptr %p8, align 64
  %p9 = getelementptr inbounds <64 x i8>, ptr %a, i32 9
  %v9 = load <64 x i8>, ptr %p9, align 64
  %p10 = getelementptr inbounds <64 x i8>, ptr %a, i32 10
  %v10 = load <64 x i8>, ptr %p10, align 64
  %p11 = getelementptr inbounds <64 x i8>, ptr %a, i32 11
  %v11 = load <64 x i8>, ptr %p11, align 64
  %p12 = getelementptr inbounds <64 x i8>, ptr %a, i32 12
  %v12 = load <64 x i8>, ptr %p12, align 64
  br label %loop
loop:
  %i = phi i32 [ 0, %ph ], [ %i.next, %loop ]
  %s0 = add <64 x i8> %v0, %v1
  %s1 = add <64 x i8> %s0, %v2
  %s2 = add <64 x i8> %s1, %v3
  %s3 = add <64 x i8> %s2, %v4
  %s4 = add <64 x i8> %s3, %v5
  %s5 = add <64 x i8> %s4, %v6
  %s6 = add <64 x i8> %s5, %v7
  %s7 = add <64 x i8> %s6, %v8
  %s8 = add <64 x i8> %s7, %v9
  %s9 = add <64 x i8> %s8, %v10
  %s10 = add <64 x i8> %s9, %v11
  %s11 = add <64 x i8> %s10, %v12
  %q = getelementptr inbounds <64 x i8>, ptr %c, i32 %i
  store <64 x i8> %s11, ptr %q, align 64
  %i.next = add i32 %i, 1
  %cmp = icmp slt i32 %i.next, %n
  br i1 %cmp, label %loop, label %exit
exit:
  ret void
}

define void @keep_clobbered(ptr noalias %a, ptr noalias %c, i32 %n) {
entry:
  br label %ph
ph:
  %p0 = getelementptr inbounds <64 x i8>, ptr %a, i32 0
  %v0 = load <64 x i8>, ptr %p0, align 64
  %p1 = getelementptr inbounds <64 x i8>, ptr %a, i32 1
  %v1 = load <64 x i8>, ptr %p1, align 64
  %p2 = getelementptr inbounds <64 x i8>, ptr %a, i32 2
  %v2 = load <64 x i8>, ptr %p2, align 64
  %p3 = getelementptr inbounds <64 x i8>, ptr %a, i32 3
  %v3 = load <64 x i8>, ptr %p3, align 64
  %p4 = getelementptr inbounds <64 x i8>, ptr %a, i32 4
  %v4 = load <64 x i8>, ptr %p4, align 64
  %p5 = getelementptr inbounds <64 x i8>, ptr %a, i32 5
  %v5 = load <64 x i8>, ptr %p5, align 64
  %p6 = getelementptr inbounds <64 x i8>, ptr %a, i32 6
  %v6 = load <64 x i8>, ptr %p6, align 64
  %p7 = getelementptr inbounds <64 x i8>, ptr %a, i32 7
  %v7 = load <64 x i8>, ptr %p7, align 64
  %p8 = getelementptr inbounds <64 x i8>, ptr %a, i32 8
  %v8 = load <64 x i8>, ptr %p8, align 64
  %p9 = getelementptr inbounds <64 x i8>, ptr %a, i32 9
  %v9 = load <64 x i8>, ptr %p9, align 64
  %p10 = getelementptr inbounds <64 x i8>, ptr %a, i32 10
  %v10 = load <64 x i8>, ptr %p10, align 64
  %p11 = getelementptr inbounds <64 x i8>, ptr %a, i32 11
  %v11 = load <64 x i8>, ptr %p11, align 64
  %p12 = getelementptr inbounds <64 x i8>, ptr %a, i32 12
  %v12 = load <64 x i8>, ptr %p12, align 64
  br label %loop
loop:
  %i = phi i32 [ 0, %ph ], [ %i.next, %loop ]
  %s0 = add <64 x i8> %v0, %v1
  %s1 = add <64 x i8> %s0, %v2
  %s2 = add <64 x i8> %s1, %v3
  %s3 = add <64 x i8> %s2, %v4
  %s4 = add <64 x i8> %s3, %v5
  %s5 = add <64 x i8> %s4, %v6
  %s6 = add <64 x i8> %s5, %v7
  %s7 = add <64 x i8> %s6, %v8
  %s8 = add <64 x i8> %s7, %v9
  %s9 = add <64 x i8> %s8, %v10
  %s10 = add <64 x i8> %s9, %v11
  %s11 = add <64 x i8> %s10, %v12
  %q = getelementptr inbounds <64 x i8>, ptr %a, i32 %i
  store <64 x i8> %s11, ptr %q, align 64
  %i.next = add i32 %i, 1
  %cmp = icmp slt i32 %i.next, %n
  br i1 %cmp, label %loop, label %exit
exit:
  ret void
}
