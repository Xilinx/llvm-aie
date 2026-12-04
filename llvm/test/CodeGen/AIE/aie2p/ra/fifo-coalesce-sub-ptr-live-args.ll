; This file is licensed under the Apache License v2.0 with LLVM Exceptions.
; See https://llvm.org/LICENSE.txt for license information.
; SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
;
; (c) Copyright 2026 Advanced Micro Devices, Inc. or its affiliates

; RUN: llc -O2 -mtriple=aie2p -verify-machineinstrs %s -o /dev/null

; The pointer of %c is computed in the entry block while the arguments in p0
; and p1 are still live. The register coalescer running after the pre-RA
; scheduler must not coalesce that pointer into the sub_ptr of an ePSRFLdF
; (plfr0 = {p0, lf0, r24}, plfr1 = {p1, lf1, r25}) register: both PLFR
; registers would interfere with physical registers, and register allocation
; would fail with "ran out of registers".

define void @f(ptr %a, ptr %b, ptr addrspace(7) %c, i64 %off) {
entry:
  %c.start = getelementptr [9 x i8], ptr addrspace(7) %c, i64 %off
  %fill = tail call { ptr addrspace(7), <32 x i32>, i32 } @llvm.aie2p.fifo.ld.fill.p7.p7(ptr addrspace(7) %c.start, <32 x i32> zeroinitializer, i32 0)
  %c.p = extractvalue { ptr addrspace(7), <32 x i32>, i32 } %fill, 0
  %c.v = tail call { ptr addrspace(7), <32 x i32>, i32, <64 x i8>, <8 x i8> } @llvm.aie2p.fifo.ld.pop.576.bfp16.p7.p7(ptr addrspace(7) %c.p, <32 x i32> zeroinitializer, i32 0)
  br label %loop

loop:
  %out = phi ptr addrspace(7) [ %c.start, %entry ], [ null, %loop ]
  %b.p = addrspacecast ptr %b to ptr addrspace(6)
  %b.v = tail call { ptr addrspace(6), <32 x i32>, i32, <64 x i8>, <8 x i8> } @llvm.aie2p.fifo.ld.pop.576.bfp16.p6.p6(ptr addrspace(6) %b.p, <32 x i32> zeroinitializer, i32 0)
  %b.x = extractvalue { ptr addrspace(6), <32 x i32>, i32, <64 x i8>, <8 x i8> } %b.v, 3
  %b.e = extractvalue { ptr addrspace(6), <32 x i32>, i32, <64 x i8>, <8 x i8> } %b.v, 4
  %a.p = addrspacecast ptr %a to ptr addrspace(5)
  %a.v = tail call { ptr addrspace(5), <32 x i32>, i32, <64 x i8>, <8 x i8> } @llvm.aie2p.fifo.ld.pop.576.bfp16.p5.p5(ptr addrspace(5) %a.p, <32 x i32> zeroinitializer, i32 0)
  %st = tail call { ptr addrspace(7), <32 x i32>, i32 } @llvm.aie2p.fifo.st.push.576.bfp16.p7.p7(ptr addrspace(7) %out, <64 x i8> %b.x, <8 x i8> %b.e, <32 x i32> zeroinitializer, i32 0)
  br label %loop
}

declare { ptr addrspace(7), <32 x i32>, i32 } @llvm.aie2p.fifo.ld.fill.p7.p7(ptr addrspace(7), <32 x i32>, i32)
declare { ptr addrspace(7), <32 x i32>, i32, <64 x i8>, <8 x i8> } @llvm.aie2p.fifo.ld.pop.576.bfp16.p7.p7(ptr addrspace(7), <32 x i32>, i32)
declare { ptr addrspace(6), <32 x i32>, i32, <64 x i8>, <8 x i8> } @llvm.aie2p.fifo.ld.pop.576.bfp16.p6.p6(ptr addrspace(6), <32 x i32>, i32)
declare { ptr addrspace(5), <32 x i32>, i32, <64 x i8>, <8 x i8> } @llvm.aie2p.fifo.ld.pop.576.bfp16.p5.p5(ptr addrspace(5), <32 x i32>, i32)
declare { ptr addrspace(7), <32 x i32>, i32 } @llvm.aie2p.fifo.st.push.576.bfp16.p7.p7(ptr addrspace(7), <64 x i8>, <8 x i8>, <32 x i32>, i32)
