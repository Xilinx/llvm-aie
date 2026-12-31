;
; This file is licensed under the Apache License v2.0 with LLVM Exceptions.
; See https://llvm.org/LICENSE.txt for license information.
; SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
;
; (c) Copyright 2026 Advanced Micro Devices, Inc. or its affiliates
; RUN: llc -O2 --mtriple=aie2 %s -o - --stop-before=irtranslator | \
; RUN:   FileCheck %s --check-prefixes=CHECK,FCMP-LIBCALL
; RUN: llc -O2 --mtriple=aie2 %s -o - --stop-after=legalizer | \
; RUN:   FileCheck %s --check-prefixes=LEGAL,LEGAL-FCMP-LIBCALL
; RUN: llc -O2 --mtriple=aie2p %s -o - --stop-before=irtranslator | \
; RUN:   FileCheck %s --check-prefixes=CHECK,FCMP-LIBCALL
; RUN: llc -O2 --mtriple=aie2p %s -o - --stop-after=legalizer | \
; RUN:   FileCheck %s --check-prefixes=LEGAL,LEGAL-FCMP-LIBCALL
; RUN: llc -O2 --mtriple=aie2ps %s -o - --stop-before=irtranslator | \
; RUN:   FileCheck %s --check-prefixes=CHECK,FCMP-LIBCALL
; RUN: llc -O2 --mtriple=aie2ps %s -o - --stop-after=legalizer | \
; RUN:   FileCheck %s --check-prefixes=LEGAL,LEGAL-FCMP-LIBCALL
; RUN: llc -O2 --mtriple=aie4 %s -o - --stop-before=irtranslator | \
; RUN:   FileCheck %s --check-prefixes=CHECK,FCMP-NATIVE
; RUN: llc -O2 --mtriple=aie4 %s -o - --stop-after=legalizer | \
; RUN:   FileCheck %s --check-prefixes=LEGAL,LEGAL-FCMP-NATIVE

; Operations that lower inline on every AIE target with hardware loops, even
; though their neighbours are libcalls: scalar f32 add/sub/neg, and integer
; division by a constant power of two, or its negation for sdiv.
; A loop body made only of them must become a zero-overhead loop (CHECK run:
; the hallmark intrinsics), and its legalized body must hold no call (LEGAL
; run: PseudoJL is the AIE call opcode used for libcalls).
;
; The neighbours that still lower to libcalls must keep failing the filter;
; they come first so that every CHECK-NOT region ends at a later label.

; An exact sdiv by a power of two is left to sdiv_by_const, which skips minsize
; functions, so it lowers to __divsi3 there.
; CHECK-LABEL: sdiv_exact_pow2_minsize
; CHECK-NOT: call void @llvm.set.loop.iterations
; LEGAL-LABEL: name: sdiv_exact_pow2_minsize
; LEGAL: PseudoJL &__divsi3
define dso_local i32 @sdiv_exact_pow2_minsize(i32 noundef %n) local_unnamed_addr minsize {
entry:
  br label %for.body

for.body:
  %i = phi i32 [ 0, %entry ], [ %inc, %for.body ]
  %a = phi i32 [ 1024, %entry ], [ %d, %for.body ]
  %d = sdiv exact i32 %a, 4
  %inc = add nuw nsw i32 %i, 1
  %exitcond.not = icmp eq i32 %inc, %n
  br i1 %exitcond.not, label %for.cond.cleanup, label %for.body, !llvm.loop !0

for.cond.cleanup:
  ret i32 %d
}

; Same for an exact udiv, left to udiv_by_const.
; CHECK-LABEL: udiv_exact_pow2_minsize
; CHECK-NOT: call void @llvm.set.loop.iterations
; LEGAL-LABEL: name: udiv_exact_pow2_minsize
; LEGAL: PseudoJL &__udivsi3
define dso_local i32 @udiv_exact_pow2_minsize(i32 noundef %n) local_unnamed_addr minsize {
entry:
  br label %for.body

for.body:
  %i = phi i32 [ 0, %entry ], [ %inc, %for.body ]
  %a = phi i32 [ 1024, %entry ], [ %d, %for.body ]
  %d = udiv exact i32 %a, 8
  %inc = add nuw nsw i32 %i, 1
  %exitcond.not = icmp eq i32 %inc, %n
  br i1 %exitcond.not, label %for.cond.cleanup, label %for.body, !llvm.loop !0

for.cond.cleanup:
  ret i32 %d
}

; srem by a power of two is not expanded and lowers to __modsi3.
; CHECK-LABEL: srem_pow2
; CHECK-NOT: call void @llvm.set.loop.iterations
; LEGAL-LABEL: name: srem_pow2
; LEGAL: PseudoJL &__modsi3
define dso_local i32 @srem_pow2(i32 noundef %n) local_unnamed_addr {
entry:
  br label %for.body

for.body:
  %i = phi i32 [ 0, %entry ], [ %inc, %for.body ]
  %a = phi i32 [ 1000, %entry ], [ %r, %for.body ]
  %r = srem i32 %a, 8
  %inc = add nuw nsw i32 %i, 1
  %exitcond.not = icmp eq i32 %inc, %n
  br i1 %exitcond.not, label %for.cond.cleanup, label %for.body, !llvm.loop !0

for.cond.cleanup:
  ret i32 %r
}

; sdiv by a constant that is not a power of two lowers to __divsi3.
; CHECK-LABEL: sdiv_const
; CHECK-NOT: call void @llvm.set.loop.iterations
; LEGAL-LABEL: name: sdiv_const
; LEGAL: PseudoJL &__divsi3
define dso_local i32 @sdiv_const(i32 noundef %n) local_unnamed_addr {
entry:
  br label %for.body

for.body:
  %i = phi i32 [ 0, %entry ], [ %inc, %for.body ]
  %a = phi i32 [ 1000, %entry ], [ %d, %for.body ]
  %d = sdiv i32 %a, 7
  %inc = add nuw nsw i32 %i, 1
  %exitcond.not = icmp eq i32 %inc, %n
  br i1 %exitcond.not, label %for.cond.cleanup, label %for.body, !llvm.loop !0

for.cond.cleanup:
  ret i32 %d
}

; f32 compares lower to __*sf2 libcalls, except on AIE4, which compares f32
; natively.
; CHECK-LABEL: f32_fcmp
; FCMP-LIBCALL-NOT: call void @llvm.set.loop.iterations
; FCMP-NATIVE: call void @llvm.set.loop.iterations
; LEGAL-LABEL: name: f32_fcmp
; LEGAL-FCMP-LIBCALL: PseudoJL &__ltsf2
; LEGAL-FCMP-NATIVE-NOT: PseudoJL
define dso_local float @f32_fcmp(i32 noundef %n, float %y) local_unnamed_addr {
entry:
  br label %for.body

for.body:
  %i = phi i32 [ 0, %entry ], [ %inc, %for.body ]
  %a = phi float [ 0.000000e+00, %entry ], [ %s, %for.body ]
  %c = fcmp olt float %a, %y
  %s = select i1 %c, float %y, float %a
  %inc = add nuw nsw i32 %i, 1
  %exitcond.not = icmp eq i32 %inc, %n
  br i1 %exitcond.not, label %for.cond.cleanup, label %for.body, !llvm.loop !0

for.cond.cleanup:
  ret float %s
}

; bf16 compares that are unordered, or ord, are widened to f32, and so lower to
; __*sf2 libcalls, except on AIE4.
; CHECK-LABEL: bf16_fcmp_une
; FCMP-LIBCALL-NOT: call void @llvm.set.loop.iterations
; FCMP-NATIVE: call void @llvm.set.loop.iterations
; LEGAL-LABEL: name: bf16_fcmp_une
; LEGAL-FCMP-LIBCALL: PseudoJL &__nesf2
; LEGAL-FCMP-NATIVE-NOT: PseudoJL
define dso_local bfloat @bf16_fcmp_une(ptr noalias %p, i32 noundef %n) local_unnamed_addr {
entry:
  br label %for.body

for.body:
  %i = phi i32 [ 0, %entry ], [ %inc, %for.body ]
  %a = phi bfloat [ 0.000000e+00, %entry ], [ %s, %for.body ]
  %pp = getelementptr inbounds bfloat, ptr %p, i32 %i
  %x = load bfloat, ptr %pp, align 2
  %c = fcmp une bfloat %x, %a
  %s = select i1 %c, bfloat %x, bfloat %a
  %inc = add nuw nsw i32 %i, 1
  %exitcond.not = icmp eq i32 %inc, %n
  br i1 %exitcond.not, label %for.cond.cleanup, label %for.body, !llvm.loop !0

for.cond.cleanup:
  ret bfloat %s
}

; CHECK-LABEL: bf16_fcmp_ult
; FCMP-LIBCALL-NOT: call void @llvm.set.loop.iterations
; FCMP-NATIVE: call void @llvm.set.loop.iterations
; LEGAL-LABEL: name: bf16_fcmp_ult
; LEGAL-FCMP-LIBCALL: PseudoJL &__gesf2
; LEGAL-FCMP-NATIVE-NOT: PseudoJL
define dso_local bfloat @bf16_fcmp_ult(ptr noalias %p, i32 noundef %n) local_unnamed_addr {
entry:
  br label %for.body

for.body:
  %i = phi i32 [ 0, %entry ], [ %inc, %for.body ]
  %a = phi bfloat [ 0.000000e+00, %entry ], [ %s, %for.body ]
  %pp = getelementptr inbounds bfloat, ptr %p, i32 %i
  %x = load bfloat, ptr %pp, align 2
  %c = fcmp ult bfloat %x, %a
  %s = select i1 %c, bfloat %x, bfloat %a
  %inc = add nuw nsw i32 %i, 1
  %exitcond.not = icmp eq i32 %inc, %n
  br i1 %exitcond.not, label %for.cond.cleanup, label %for.body, !llvm.loop !0

for.cond.cleanup:
  ret bfloat %s
}

; CHECK-LABEL: bf16_fcmp_ord
; FCMP-LIBCALL-NOT: call void @llvm.set.loop.iterations
; FCMP-NATIVE: call void @llvm.set.loop.iterations
; LEGAL-LABEL: name: bf16_fcmp_ord
; LEGAL-FCMP-LIBCALL: PseudoJL &__unordsf2
; LEGAL-FCMP-NATIVE-NOT: PseudoJL
define dso_local bfloat @bf16_fcmp_ord(ptr noalias %p, i32 noundef %n) local_unnamed_addr {
entry:
  br label %for.body

for.body:
  %i = phi i32 [ 0, %entry ], [ %inc, %for.body ]
  %a = phi bfloat [ 0.000000e+00, %entry ], [ %s, %for.body ]
  %pp = getelementptr inbounds bfloat, ptr %p, i32 %i
  %x = load bfloat, ptr %pp, align 2
  %c = fcmp ord bfloat %x, %a
  %s = select i1 %c, bfloat %x, bfloat %a
  %inc = add nuw nsw i32 %i, 1
  %exitcond.not = icmp eq i32 %inc, %n
  br i1 %exitcond.not, label %for.cond.cleanup, label %for.body, !llvm.loop !0

for.cond.cleanup:
  ret bfloat %s
}

; The other bf16 compares use vge.bf16 or vlt.bf16, or eq.f and the like on AIE4.
; CHECK-LABEL: bf16_fcmp_olt
; CHECK: call void @llvm.set.loop.iterations
; CHECK: call i1 @llvm.loop.decrement
; LEGAL-LABEL: name: bf16_fcmp_olt
; LEGAL-NOT: PseudoJL
define dso_local bfloat @bf16_fcmp_olt(ptr noalias %p, i32 noundef %n) local_unnamed_addr {
entry:
  br label %for.body

for.body:
  %i = phi i32 [ 0, %entry ], [ %inc, %for.body ]
  %a = phi bfloat [ 0.000000e+00, %entry ], [ %s, %for.body ]
  %pp = getelementptr inbounds bfloat, ptr %p, i32 %i
  %x = load bfloat, ptr %pp, align 2
  %c = fcmp olt bfloat %x, %a
  %s = select i1 %c, bfloat %x, bfloat %a
  %inc = add nuw nsw i32 %i, 1
  %exitcond.not = icmp eq i32 %inc, %n
  br i1 %exitcond.not, label %for.cond.cleanup, label %for.body, !llvm.loop !0

for.cond.cleanup:
  ret bfloat %s
}

; CHECK-LABEL: f32_fadd
; CHECK: call void @llvm.set.loop.iterations
; CHECK: call i1 @llvm.loop.decrement
; LEGAL-LABEL: name: f32_fadd
; LEGAL-NOT: PseudoJL
define dso_local float @f32_fadd(i32 noundef %n) local_unnamed_addr {
entry:
  br label %for.body

for.body:
  %i = phi i32 [ 0, %entry ], [ %inc, %for.body ]
  %a = phi float [ 0.000000e+00, %entry ], [ %add, %for.body ]
  %add = fadd float %a, 1.000000e+00
  %inc = add nuw nsw i32 %i, 1
  %exitcond.not = icmp eq i32 %inc, %n
  br i1 %exitcond.not, label %for.cond.cleanup, label %for.body, !llvm.loop !0

for.cond.cleanup:
  ret float %add
}

; CHECK-LABEL: f32_fsub
; CHECK: call void @llvm.set.loop.iterations
; CHECK: call i1 @llvm.loop.decrement
; LEGAL-LABEL: name: f32_fsub
; LEGAL-NOT: PseudoJL
define dso_local float @f32_fsub(i32 noundef %n) local_unnamed_addr {
entry:
  br label %for.body

for.body:
  %i = phi i32 [ 0, %entry ], [ %inc, %for.body ]
  %a = phi float [ 1.000000e+00, %entry ], [ %sub, %for.body ]
  %sub = fsub float %a, 1.000000e+00
  %inc = add nuw nsw i32 %i, 1
  %exitcond.not = icmp eq i32 %inc, %n
  br i1 %exitcond.not, label %for.cond.cleanup, label %for.body, !llvm.loop !0

for.cond.cleanup:
  ret float %sub
}

; CHECK-LABEL: f32_fneg
; CHECK: call void @llvm.set.loop.iterations
; CHECK: call i1 @llvm.loop.decrement
; LEGAL-LABEL: name: f32_fneg
; LEGAL-NOT: PseudoJL
define dso_local void @f32_fneg(ptr noalias %p, ptr noalias %q, i32 noundef %n) local_unnamed_addr {
entry:
  br label %for.body

for.body:
  %i = phi i32 [ 0, %entry ], [ %inc, %for.body ]
  %pp = getelementptr inbounds float, ptr %p, i32 %i
  %x = load float, ptr %pp, align 4
  %neg = fneg float %x
  %qq = getelementptr inbounds float, ptr %q, i32 %i
  store float %neg, ptr %qq, align 4
  %inc = add nuw nsw i32 %i, 1
  %exitcond.not = icmp eq i32 %inc, %n
  br i1 %exitcond.not, label %for.cond.cleanup, label %for.body, !llvm.loop !0

for.cond.cleanup:
  ret void
}

; CHECK-LABEL: sdiv_pow2
; CHECK: call void @llvm.set.loop.iterations
; CHECK: call i1 @llvm.loop.decrement
; LEGAL-LABEL: name: sdiv_pow2
; LEGAL-NOT: PseudoJL
define dso_local i32 @sdiv_pow2(i32 noundef %n) local_unnamed_addr {
entry:
  br label %for.body

for.body:
  %i = phi i32 [ 0, %entry ], [ %inc, %for.body ]
  %a = phi i32 [ 1000, %entry ], [ %d, %for.body ]
  %d = sdiv i32 %a, 4
  %inc = add nuw nsw i32 %i, 1
  %exitcond.not = icmp eq i32 %inc, %n
  br i1 %exitcond.not, label %for.cond.cleanup, label %for.body, !llvm.loop !0

for.cond.cleanup:
  ret i32 %d
}

; CHECK-LABEL: sdiv_neg_pow2
; CHECK: call void @llvm.set.loop.iterations
; CHECK: call i1 @llvm.loop.decrement
; LEGAL-LABEL: name: sdiv_neg_pow2
; LEGAL-NOT: PseudoJL
define dso_local i32 @sdiv_neg_pow2(i32 noundef %n) local_unnamed_addr {
entry:
  br label %for.body

for.body:
  %i = phi i32 [ 0, %entry ], [ %inc, %for.body ]
  %a = phi i32 [ 1000, %entry ], [ %d, %for.body ]
  %d = sdiv i32 %a, -8
  %inc = add nuw nsw i32 %i, 1
  %exitcond.not = icmp eq i32 %inc, %n
  br i1 %exitcond.not, label %for.cond.cleanup, label %for.body, !llvm.loop !0

for.cond.cleanup:
  ret i32 %d
}

; sdiv_by_pow2 fires regardless of minsize, unlike the exact case above.
; CHECK-LABEL: sdiv_pow2_minsize
; CHECK: call void @llvm.set.loop.iterations
; CHECK: call i1 @llvm.loop.decrement
; LEGAL-LABEL: name: sdiv_pow2_minsize
; LEGAL-NOT: PseudoJL
define dso_local i32 @sdiv_pow2_minsize(i32 noundef %n) local_unnamed_addr minsize {
entry:
  br label %for.body

for.body:
  %i = phi i32 [ 0, %entry ], [ %inc, %for.body ]
  %a = phi i32 [ 1000, %entry ], [ %d, %for.body ]
  %d = sdiv i32 %a, 4
  %inc = add nuw nsw i32 %i, 1
  %exitcond.not = icmp eq i32 %inc, %n
  br i1 %exitcond.not, label %for.cond.cleanup, label %for.body, !llvm.loop !0

for.cond.cleanup:
  ret i32 %d
}

; udiv by a power of two is normally an lshr by the time it reaches codegen,
; but the combiner expands it as well.
; CHECK-LABEL: udiv_pow2
; CHECK: call void @llvm.set.loop.iterations
; CHECK: call i1 @llvm.loop.decrement
; LEGAL-LABEL: name: udiv_pow2
; LEGAL-NOT: PseudoJL
define dso_local i32 @udiv_pow2(i32 noundef %n) local_unnamed_addr {
entry:
  br label %for.body

for.body:
  %i = phi i32 [ 0, %entry ], [ %inc, %for.body ]
  %a = phi i32 [ 1000, %entry ], [ %d, %for.body ]
  %d = udiv i32 %a, 16
  %inc = add nuw nsw i32 %i, 1
  %exitcond.not = icmp eq i32 %inc, %n
  br i1 %exitcond.not, label %for.cond.cleanup, label %for.body, !llvm.loop !0

for.cond.cleanup:
  ret i32 %d
}

!0 = distinct !{!0, !1, !2}
!1 = !{!"llvm.loop.mustprogress"}
!2 = !{!"llvm.loop.itercount.range", i64 10}
