; This file is licensed under the Apache License v2.0 with LLVM Exceptions.
; See https://llvm.org/LICENSE.txt for license information.
; SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
;
; (c) Copyright 2026 Advanced Micro Devices, Inc. or its affiliates
;
; RUN: llc -mtriple=aie2p -O2 \
; RUN:     -aie-enable-phi-normalization=true \
; RUN:     -aie-enable-post-inc-chain=false \
; RUN:     -stop-after=aie-inner-loop-pointer-optimizer \
; RUN:     -o - %s 2>&1 | FileCheck %s
; RUN: llc -mtriple=aie2ps -O2 \
; RUN:     -aie-enable-phi-normalization=true \
; RUN:     -aie-enable-post-inc-chain=false \
; RUN:     -stop-after=aie-inner-loop-pointer-optimizer \
; RUN:     -o - %s 2>&1 | FileCheck %s
; RUN: llc -mtriple=aie4 -O2 \
; RUN:     -aie-enable-phi-normalization=true \
; RUN:     -aie-enable-post-inc-chain=false \
; RUN:     -stop-after=aie-inner-loop-pointer-optimizer \
; RUN:     -o - %s 2>&1 | FileCheck %s
;
; When normalizePhiToLoadBase shifts the PHI by Stride, a sibling GEP with an
; offset below Stride gets a negative one. As an unsigned number that offset
; wraps, so the GEP loses its nuw.
;
; Before (stride = 8):
;   %g1 = gep nuw %phi,  4
;   %g2 = gep nuw %phi, 68
;
; After (phi is shifted by 8):
;   %g1 = gep     %phi, -4
;   %g2 = gep nuw %phi, 60

; CHECK-LABEL: define i32 @negative_sibling_offset
; CHECK:       entry:
; CHECK:         %ptr.shifted.init = getelementptr i8, ptr %init, i20 8
; CHECK:       loop:
; CHECK:         %ptr = phi ptr [ %ptr.shifted.init, %entry ], [ %ptr.back, %loop ]
; CHECK:         %g1 = getelementptr inbounds i8, ptr %ptr, i20 -4
; CHECK:         %g2 = getelementptr inbounds nuw i8, ptr %ptr, i20 60

define i32 @negative_sibling_offset(ptr %init, i32 %n) {
entry:
  br label %loop

loop:
  %ptr = phi ptr [ %init, %entry ], [ %ptr.next, %loop ]
  %count = phi i32 [ %n, %entry ], [ %count.dec, %loop ]
  %sum = phi i32 [ 0, %entry ], [ %sum.next, %loop ]
  %g1 = getelementptr inbounds nuw i8, ptr %ptr, i20 4
  %g2 = getelementptr inbounds nuw i8, ptr %ptr, i20 68
  %v1 = load i32, ptr %g1
  %v2 = load i32, ptr %g2
  %v = xor i32 %v1, %v2
  %sum.next = add i32 %sum, %v
  ; Back-edge GEP (stride = 8)
  %ptr.next = getelementptr inbounds nuw i8, ptr %ptr, i20 8
  %count.dec = add i32 %count, -1
  %cond = icmp ne i32 %count.dec, 0
  br i1 %cond, label %loop, label %exit

exit:
  ret i32 %sum.next
}
