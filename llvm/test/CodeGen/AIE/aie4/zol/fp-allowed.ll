;
; This file is licensed under the Apache License v2.0 with LLVM Exceptions.
; See https://llvm.org/LICENSE.txt for license information.
; SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
;
; (c) Copyright 2026 Advanced Micro Devices, Inc. or its affiliates
; RUN: llc -O2 --mtriple=aie4 %s -o - --stop-before=irtranslator | \
; RUN:   FileCheck %s
; RUN: llc -O2 --mtriple=aie4 %s -o - --stop-after=legalizer | \
; RUN:   FileCheck %s --check-prefix=LEGAL

; On AIE4 scalar f32 floating-point operations lower to native instructions
; (add.f / sub.f / mul.f / eq.f / lt.f / ge.f ...) instead of libcalls, so a
; loop body that only contains them is a valid zero-overhead loop. We check
; that a ZOL was formed by looking for the hallmark intrinsics.
;
; The LEGAL run goes one step further and checks that after legalization each
; loop body still contains no call (PseudoJL is the AIE jump-and-link / call
; opcode used for runtime libcalls such as __mulsf3, __eqsf2, fmodf), which
; would otherwise break the ZOL.

; CHECK-LABEL: f32_fadd
; CHECK: llvm.set.loop.iterations
; CHECK: llvm.loop.decrement
; LEGAL-LABEL: name: f32_fadd
; LEGAL-NOT: PseudoJL

define dso_local float @f32_fadd(i32 noundef %n) local_unnamed_addr {
entry:
  br label %for.body

for.body:
  %i.05 = phi i32 [ 0, %entry ], [ %inc, %for.body ]
  %a = phi float [ 0.000000e+00, %entry ], [ %add, %for.body ]
  %add = fadd float %a, 1.000000e+00
  %inc = add nuw nsw i32 %i.05, 1
  %exitcond.not = icmp eq i32 %inc, %n
  br i1 %exitcond.not, label %for.cond.cleanup, label %for.body, !llvm.loop !0

for.cond.cleanup:
  ret float %a
}

; CHECK-LABEL: f32_fsub
; CHECK: llvm.set.loop.iterations
; CHECK: llvm.loop.decrement
; LEGAL-LABEL: name: f32_fsub
; LEGAL-NOT: PseudoJL

define dso_local float @f32_fsub(i32 noundef %n) local_unnamed_addr {
entry:
  br label %for.body

for.body:
  %i.05 = phi i32 [ 0, %entry ], [ %inc, %for.body ]
  %a = phi float [ 1.000000e+00, %entry ], [ %sub, %for.body ]
  %sub = fsub float %a, 1.000000e+00
  %inc = add nuw nsw i32 %i.05, 1
  %exitcond.not = icmp eq i32 %inc, %n
  br i1 %exitcond.not, label %for.cond.cleanup, label %for.body, !llvm.loop !0

for.cond.cleanup:
  ret float %a
}

; CHECK-LABEL: f32_fmul
; CHECK: llvm.set.loop.iterations
; CHECK: llvm.loop.decrement
; LEGAL-LABEL: name: f32_fmul
; LEGAL-NOT: PseudoJL

define dso_local float @f32_fmul(i32 noundef %n) local_unnamed_addr {
entry:
  br label %for.body

for.body:
  %i.05 = phi i32 [ 0, %entry ], [ %inc, %for.body ]
  %p = phi float [ 1.000000e+00, %entry ], [ %mul, %for.body ]
  %mul = fmul float %p, 1.500000e+00
  %inc = add nuw nsw i32 %i.05, 1
  %exitcond.not = icmp eq i32 %inc, %n
  br i1 %exitcond.not, label %for.cond.cleanup, label %for.body, !llvm.loop !0

for.cond.cleanup:
  ret float %p
}

; CHECK-LABEL: f32_fneg
; CHECK: llvm.set.loop.iterations
; CHECK: llvm.loop.decrement
; LEGAL-LABEL: name: f32_fneg
; LEGAL-NOT: PseudoJL

define dso_local float @f32_fneg(i32 noundef %n) local_unnamed_addr {
entry:
  br label %for.body

for.body:
  %i.05 = phi i32 [ 0, %entry ], [ %inc, %for.body ]
  %v = phi float [ 1.000000e+00, %entry ], [ %neg, %for.body ]
  %neg = fneg float %v
  %inc = add nuw nsw i32 %i.05, 1
  %exitcond.not = icmp eq i32 %inc, %n
  br i1 %exitcond.not, label %for.cond.cleanup, label %for.body, !llvm.loop !0

for.cond.cleanup:
  ret float %v
}

; Ordered f32 compares select directly to native eq.f / ne.f / lt.f / ge.f.

; CHECK-LABEL: f32_fcmp_oeq
; CHECK: llvm.set.loop.iterations
; CHECK: llvm.loop.decrement
; LEGAL-LABEL: name: f32_fcmp_oeq
; LEGAL-NOT: PseudoJL

define dso_local float @f32_fcmp_oeq(i32 noundef %n, float %y) local_unnamed_addr {
entry:
  br label %for.body

for.body:
  %i.05 = phi i32 [ 0, %entry ], [ %inc, %for.body ]
  %acc = phi float [ 0.000000e+00, %entry ], [ %sel, %for.body ]
  %cmp = fcmp oeq float %acc, %y
  %sel = select i1 %cmp, float %y, float %acc
  %inc = add nuw nsw i32 %i.05, 1
  %exitcond.not = icmp eq i32 %inc, %n
  br i1 %exitcond.not, label %for.cond.cleanup, label %for.body, !llvm.loop !0

for.cond.cleanup:
  ret float %acc
}

; CHECK-LABEL: f32_fcmp_olt
; CHECK: llvm.set.loop.iterations
; CHECK: llvm.loop.decrement
; LEGAL-LABEL: name: f32_fcmp_olt
; LEGAL-NOT: PseudoJL

define dso_local float @f32_fcmp_olt(i32 noundef %n, float %y) local_unnamed_addr {
entry:
  br label %for.body

for.body:
  %i.05 = phi i32 [ 0, %entry ], [ %inc, %for.body ]
  %acc = phi float [ 0.000000e+00, %entry ], [ %sel, %for.body ]
  %cmp = fcmp olt float %acc, %y
  %sel = select i1 %cmp, float %y, float %acc
  %inc = add nuw nsw i32 %i.05, 1
  %exitcond.not = icmp eq i32 %inc, %n
  br i1 %exitcond.not, label %for.cond.cleanup, label %for.body, !llvm.loop !0

for.cond.cleanup:
  ret float %acc
}

; Unordered f32 compares expand to native fcmp + NaN checks (no libcall), so
; they are also valid inside a ZOL on AIE4.

; CHECK-LABEL: f32_fcmp_ueq
; CHECK: llvm.set.loop.iterations
; CHECK: llvm.loop.decrement
; LEGAL-LABEL: name: f32_fcmp_ueq
; LEGAL-NOT: PseudoJL

define dso_local float @f32_fcmp_ueq(i32 noundef %n, float %y) local_unnamed_addr {
entry:
  br label %for.body

for.body:
  %i.05 = phi i32 [ 0, %entry ], [ %inc, %for.body ]
  %acc = phi float [ 0.000000e+00, %entry ], [ %sel, %for.body ]
  %cmp = fcmp ueq float %acc, %y
  %sel = select i1 %cmp, float %y, float %acc
  %inc = add nuw nsw i32 %i.05, 1
  %exitcond.not = icmp eq i32 %inc, %n
  br i1 %exitcond.not, label %for.cond.cleanup, label %for.body, !llvm.loop !0

for.cond.cleanup:
  ret float %acc
}

; CHECK-LABEL: f32_fcmp_uno
; CHECK: llvm.set.loop.iterations
; CHECK: llvm.loop.decrement
; LEGAL-LABEL: name: f32_fcmp_uno
; LEGAL-NOT: PseudoJL

define dso_local float @f32_fcmp_uno(i32 noundef %n, float %y) local_unnamed_addr {
entry:
  br label %for.body

for.body:
  %i.05 = phi i32 [ 0, %entry ], [ %inc, %for.body ]
  %acc = phi float [ 0.000000e+00, %entry ], [ %sel, %for.body ]
  %cmp = fcmp uno float %acc, %y
  %sel = select i1 %cmp, float %y, float %acc
  %inc = add nuw nsw i32 %i.05, 1
  %exitcond.not = icmp eq i32 %inc, %n
  br i1 %exitcond.not, label %for.cond.cleanup, label %for.body, !llvm.loop !0

for.cond.cleanup:
  ret float %acc
}

!0 = distinct !{!0, !1, !2}
!1 = !{!"llvm.loop.mustprogress"}
!2 = !{!"llvm.loop.itercount.range", i64 10}
