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
; A pointer annotated with a memory bank reaches the pass as an address-space
; cast of the PHI. When normalizePhiToLoadBase shifts the PHI by Stride, the
; GEPs on the cast move with it, so their offsets are reduced by Stride like
; those of the GEPs on the PHI itself.
;
; Before (stride = 64):
;   %g1 = gep %cast,  68   ; phi + 68
;   %g2 = gep %cast2, 72   ; phi + 72, through two casts
;   %g3 = gep %g2,     8   ; phi + 80, rooted on g2
;
; After (phi is shifted by 64):
;   %g1 = gep %cast,   4
;   %g2 = gep %cast2,  8
;   %g3 = gep %g2,     8   ; unchanged
;
; FIXME: %g1 and %g2 keep their offsets.

; CHECK-LABEL: define i32 @cast_sibling_gep
; CHECK:       entry:
; CHECK:         %ptr.shifted.init = getelementptr i8, ptr %init, i20 64
; CHECK:       loop:
; CHECK:         %ptr = phi ptr [ %ptr.shifted.init, %entry ], [ %ptr.back, %loop ]
; CHECK:         %g1 = getelementptr inbounds i8, ptr addrspace(5) %cast, i20 68
; CHECK:         %g2 = getelementptr inbounds i8, ptr %cast2, i20 72
; CHECK:         %g3 = getelementptr inbounds i8, ptr %g2, i20 8

define i32 @cast_sibling_gep(ptr %init, i32 %n) {
entry:
  br label %loop

loop:
  %ptr = phi ptr [ %init, %entry ], [ %ptr.next, %loop ]
  %count = phi i32 [ %n, %entry ], [ %count.dec, %loop ]
  %sum = phi i32 [ 0, %entry ], [ %sum.next, %loop ]
  %cast = addrspacecast ptr %ptr to ptr addrspace(5)
  %cast2 = addrspacecast ptr addrspace(5) %cast to ptr
  %g1 = getelementptr inbounds i8, ptr addrspace(5) %cast, i20 68
  %g2 = getelementptr inbounds i8, ptr %cast2, i20 72
  %g3 = getelementptr inbounds i8, ptr %g2, i20 8
  %v1 = load i32, ptr addrspace(5) %g1
  %v2 = load i32, ptr %g2
  %v3 = load i32, ptr %g3
  %v12 = xor i32 %v1, %v2
  %v = xor i32 %v12, %v3
  %sum.next = add i32 %sum, %v
  ; Back-edge GEP (stride = 64)
  %ptr.next = getelementptr inbounds i8, ptr %ptr, i20 64
  %count.dec = add i32 %count, -1
  %cond = icmp ne i32 %count.dec, 0
  br i1 %cond, label %loop, label %exit

exit:
  ret i32 %sum.next
}
