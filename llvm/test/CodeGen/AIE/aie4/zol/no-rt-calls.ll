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

; The following loop bodies contain operations that still lower to a runtime
; libcall on AIE4 (f32 div/rem and every f64 floating-point op). None of them
; must be turned into a zero-overhead loop, so the hallmark intrinsics must not
; appear (CHECK run).
;
; The LEGAL run confirms the reason: after legalization each loop body contains
; a call (PseudoJL is the AIE jump-and-link / call opcode) to the corresponding
; runtime libcall, which is exactly what makes the loop ineligible for a ZOL.

; f32 fdiv -> __divsf3 libcall.
; CHECK-LABEL: f32_fdiv
; CHECK-NOT: llvm.set.loop.iterations
; LEGAL-LABEL: name: f32_fdiv
; LEGAL: PseudoJL &__divsf3
define dso_local float @f32_fdiv(i32 noundef %n, float %y) local_unnamed_addr {
entry:
  br label %for.body

for.body:
  %i.05 = phi i32 [ 0, %entry ], [ %inc, %for.body ]
  %acc = phi float [ 1.000000e+00, %entry ], [ %d, %for.body ]
  %d = fdiv float %acc, %y
  %inc = add nuw nsw i32 %i.05, 1
  %exitcond.not = icmp eq i32 %inc, %n
  br i1 %exitcond.not, label %for.cond.cleanup, label %for.body, !llvm.loop !0

for.cond.cleanup:
  ret float %d
}

; f32 frem -> fmodf libcall.
; CHECK-LABEL: f32_frem
; CHECK-NOT: llvm.set.loop.iterations
; LEGAL-LABEL: name: f32_frem
; LEGAL: PseudoJL &fmodf
define dso_local float @f32_frem(i32 noundef %n, float %y) local_unnamed_addr {
entry:
  br label %for.body

for.body:
  %i.05 = phi i32 [ 0, %entry ], [ %inc, %for.body ]
  %acc = phi float [ 1.000000e+00, %entry ], [ %r, %for.body ]
  %r = frem float %acc, %y
  %inc = add nuw nsw i32 %i.05, 1
  %exitcond.not = icmp eq i32 %inc, %n
  br i1 %exitcond.not, label %for.cond.cleanup, label %for.body, !llvm.loop !0

for.cond.cleanup:
  ret float %r
}

; f64 fadd -> __adddf3 libcall.
; CHECK-LABEL: f64_fadd
; CHECK-NOT: llvm.set.loop.iterations
; LEGAL-LABEL: name: f64_fadd
; LEGAL: PseudoJL &__adddf3
define dso_local double @f64_fadd(i32 noundef %n, double %y) local_unnamed_addr {
entry:
  br label %for.body

for.body:
  %i.05 = phi i32 [ 0, %entry ], [ %inc, %for.body ]
  %acc = phi double [ 0.000000e+00, %entry ], [ %add, %for.body ]
  %add = fadd double %acc, %y
  %inc = add nuw nsw i32 %i.05, 1
  %exitcond.not = icmp eq i32 %inc, %n
  br i1 %exitcond.not, label %for.cond.cleanup, label %for.body, !llvm.loop !0

for.cond.cleanup:
  ret double %add
}

; f64 fmul -> __muldf3 libcall.
; CHECK-LABEL: f64_fmul
; CHECK-NOT: llvm.set.loop.iterations
; LEGAL-LABEL: name: f64_fmul
; LEGAL: PseudoJL &__muldf3
define dso_local double @f64_fmul(i32 noundef %n, double %y) local_unnamed_addr {
entry:
  br label %for.body

for.body:
  %i.05 = phi i32 [ 0, %entry ], [ %inc, %for.body ]
  %acc = phi double [ 1.000000e+00, %entry ], [ %mul, %for.body ]
  %mul = fmul double %acc, %y
  %inc = add nuw nsw i32 %i.05, 1
  %exitcond.not = icmp eq i32 %inc, %n
  br i1 %exitcond.not, label %for.cond.cleanup, label %for.body, !llvm.loop !0

for.cond.cleanup:
  ret double %mul
}

; f64 fcmp -> __ltdf2 libcall.
; CHECK-LABEL: f64_fcmp
; CHECK-NOT: llvm.set.loop.iterations
; LEGAL-LABEL: name: f64_fcmp
; LEGAL: PseudoJL &__ltdf2
define dso_local double @f64_fcmp(i32 noundef %n, double %y) local_unnamed_addr {
entry:
  br label %for.body

for.body:
  %i.05 = phi i32 [ 0, %entry ], [ %inc, %for.body ]
  %acc = phi double [ 0.000000e+00, %entry ], [ %sel, %for.body ]
  %cmp = fcmp olt double %acc, %y
  %sel = select i1 %cmp, double %y, double %acc
  %inc = add nuw nsw i32 %i.05, 1
  %exitcond.not = icmp eq i32 %inc, %n
  br i1 %exitcond.not, label %for.cond.cleanup, label %for.body, !llvm.loop !0

for.cond.cleanup:
  ret double %acc
}

!0 = distinct !{!0, !1, !2}
!1 = !{!"llvm.loop.mustprogress"}
!2 = !{!"llvm.loop.itercount.range", i64 10}
