; This file is licensed under the Apache License v2.0 with LLVM Exceptions.
; See https://llvm.org/LICENSE.txt for license information.
; SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
;
; (c) Copyright 2026 Advanced Micro Devices, Inc. or its affiliates

; The zero-overhead loop below falls in a loop class that is left to the
; PostPipeliner by default. An explicit II pragma requests software pipelining
; here, but the loop-class heuristic currently rejects the loop before SMS
; runs, so the pragma is ignored.

; Without the pragma, the loop is refused by the pre-pipeliner and handled by
; the PostPipeliner instead.
; RUN: sed -e 's/, !2}/}/' -e '/PRAGMA_II/d' %s \
; RUN:   | llc -mtriple=aie2ps -O2 -o /dev/null -pass-remarks-output=- \
; RUN:     -pass-remarks-filter=pipeliner \
; RUN:   | FileCheck %s --check-prefix=NOPRAGMA

; With the pragma, the loop is still refused by the pre-pipeliner.
; RUN: sed -e 's/PRAGMA_II/16/' %s \
; RUN:   | llc -mtriple=aie2ps -O2 -o /dev/null -pass-remarks-output=- \
; RUN:     -pass-remarks-filter=pipeliner \
; RUN:   | FileCheck %s --check-prefix=PRAGMA

; NOPRAGMA:      Name: canPipelineLoop
; NOPRAGMA-NEXT: Function: post_process
; NOPRAGMA-NEXT: Args:
; NOPRAGMA-NEXT: - String: The loop structure is not supported
; NOPRAGMA-NOT:  Pipelined succesfully!
; NOPRAGMA-NOT:  Pipeliner: prepipeliner
; NOPRAGMA:      Pipeliner: postpipeliner

; PRAGMA:        Name: canPipelineLoop
; PRAGMA-NEXT:   Function: post_process
; PRAGMA-NEXT:   Args:
; PRAGMA-NEXT:   - String: The loop structure is not supported
; PRAGMA-NOT:    Pipelined succesfully!
; PRAGMA-NOT:    Pipeliner: prepipeliner
; PRAGMA:        Pipeliner: postpipeliner

define void @post_process(ptr noalias readonly %in, ptr noalias %out, i32 %shuf, i32 %n, i20 %stride, i20 %wrap) {
entry:
  %init = addrspacecast ptr %out to ptr addrspace(7)
  %bias = tail call <32 x float> @llvm.aie2ps.v32bf16.to.v32accfloat(<32 x bfloat> splat (bfloat 0xR3F00))
  call void @llvm.set.loop.iterations.i32(i32 %n)
  br label %loop

loop:
  %pin = phi ptr [ %in, %entry ], [ %pin.next, %loop ]
  %cnt = phi i32 [ 0, %entry ], [ %cnt.next, %loop ]
  %pout = phi ptr addrspace(7) [ %init, %entry ], [ %pout.next, %loop ]
  %a0 = load <32 x float>, ptr %pin, align 64
  %pin1 = getelementptr inbounds nuw i8, ptr %pin, i20 128
  %a1 = load <32 x float>, ptr %pin1, align 64
  %pin.next = getelementptr inbounds nuw i8, ptr %pin, i20 256
  %x0 = tail call <32 x bfloat> @llvm.aie2ps.v32accfloat.to.v32bf16(<32 x float> %a0)
  %x1 = tail call <32 x bfloat> @llvm.aie2ps.v32accfloat.to.v32bf16(<32 x float> %a1)
  %mx0 = tail call { <32 x bfloat>, i32 } @llvm.aie2ps.vmax.ltbfloat16(<32 x bfloat> %x0, <32 x bfloat> splat (bfloat 0xRC080))
  %mx0.v = extractvalue { <32 x bfloat>, i32 } %mx0, 0
  %mn0 = tail call { <32 x bfloat>, i32 } @llvm.aie2ps.vmin.gebfloat16(<32 x bfloat> %mx0.v, <32 x bfloat> splat (bfloat 0xR4080))
  %c0 = extractvalue { <32 x bfloat>, i32 } %mn0, 0
  %c0.i = bitcast <32 x bfloat> %c0 to <16 x i32>
  %abs0.i = and <16 x i32> %c0.i, splat (i32 2147450879)
  %abs0 = bitcast <16 x i32> %abs0.i to <32 x bfloat>
  %m0 = tail call <32 x float> @llvm.aie2ps.bf16.I512.bf16.ACC1024.bf.mul.conf(<32 x bfloat> %abs0, bfloat 0xR3D00, i32 50331708)
  %p0 = tail call <32 x float> @llvm.aie2ps.bf16.I512.bf16.ACC1024.bf.mac.conf(<32 x bfloat> %c0, bfloat 0xR3E80, <32 x float> %bias, i32 50331708)
  %m0.b = tail call <32 x bfloat> @llvm.aie2ps.v32accfloat.to.v32bf16(<32 x float> %m0)
  %q0 = tail call <32 x float> @llvm.aie2ps.bf16.I512.bf16.I512.ACC1024.bf.msc.conf(<32 x bfloat> %m0.b, <32 x bfloat> %c0, <32 x float> %p0, i32 50331708)
  %q0.b = tail call <32 x bfloat> @llvm.aie2ps.v32accfloat.to.v32bf16(<32 x float> %q0)
  %mx1 = tail call { <32 x bfloat>, i32 } @llvm.aie2ps.vmax.ltbfloat16(<32 x bfloat> %x1, <32 x bfloat> splat (bfloat 0xRC080))
  %mx1.v = extractvalue { <32 x bfloat>, i32 } %mx1, 0
  %mn1 = tail call { <32 x bfloat>, i32 } @llvm.aie2ps.vmin.gebfloat16(<32 x bfloat> %mx1.v, <32 x bfloat> splat (bfloat 0xR4080))
  %c1 = extractvalue { <32 x bfloat>, i32 } %mn1, 0
  %c1.i = bitcast <32 x bfloat> %c1 to <16 x i32>
  %abs1.i = and <16 x i32> %c1.i, splat (i32 2147450879)
  %abs1 = bitcast <16 x i32> %abs1.i to <32 x bfloat>
  %m1 = tail call <32 x float> @llvm.aie2ps.bf16.I512.bf16.ACC1024.bf.mul.conf(<32 x bfloat> %abs1, bfloat 0xR3D00, i32 50331708)
  %p1 = tail call <32 x float> @llvm.aie2ps.bf16.I512.bf16.ACC1024.bf.mac.conf(<32 x bfloat> %c1, bfloat 0xR3E80, <32 x float> %bias, i32 50331708)
  %m1.b = tail call <32 x bfloat> @llvm.aie2ps.v32accfloat.to.v32bf16(<32 x float> %m1)
  %q1 = tail call <32 x float> @llvm.aie2ps.bf16.I512.bf16.I512.ACC1024.bf.msc.conf(<32 x bfloat> %m1.b, <32 x bfloat> %c1, <32 x float> %p1, i32 50331708)
  %q1.b = tail call <32 x bfloat> @llvm.aie2ps.v32accfloat.to.v32bf16(<32 x float> %q1)
  %x0.i = bitcast <32 x bfloat> %x0 to <16 x i32>
  %s0.i = tail call <16 x i32> @llvm.aie2ps.vshuffle(<16 x i32> %x0.i, <16 x i32> splat (i32 1065369472), i32 %shuf)
  %s0 = bitcast <16 x i32> %s0.i to <32 x bfloat>
  %x1.i = bitcast <32 x bfloat> %x1 to <16 x i32>
  %s1.i = tail call <16 x i32> @llvm.aie2ps.vshuffle(<16 x i32> %x1.i, <16 x i32> splat (i32 1065369472), i32 %shuf)
  %s1 = bitcast <16 x i32> %s1.i to <32 x bfloat>
  %r0 = tail call <32 x float> @llvm.aie2ps.bf16.I512.bf16.I512.ACC1024.bf.mul.conf(<32 x bfloat> %s0, <32 x bfloat> %q0.b, i32 50331708)
  %r0.b = tail call <32 x bfloat> @llvm.aie2ps.v32accfloat.to.v32bf16(<32 x float> %r0)
  %r1 = tail call <32 x float> @llvm.aie2ps.bf16.I512.bf16.I512.ACC1024.bf.mul.conf(<32 x bfloat> %s1, <32 x bfloat> %q1.b, i32 50331708)
  %r1.b = tail call <32 x bfloat> @llvm.aie2ps.v32accfloat.to.v32bf16(<32 x float> %r1)
  %u0 = tail call <32 x float> @llvm.aie2ps.v32bf16.to.v32accfloat(<32 x bfloat> %r0.b)
  %u0.i = bitcast <32 x float> %u0 to <16 x i64>
  %u1 = tail call <32 x float> @llvm.aie2ps.v32bf16.to.v32accfloat(<32 x bfloat> %r1.b)
  %u1.i = bitcast <32 x float> %u1 to <16 x i64>
  %cat = shufflevector <16 x i64> %u0.i, <16 x i64> %u1.i, <32 x i32> <i32 0, i32 1, i32 2, i32 3, i32 4, i32 5, i32 6, i32 7, i32 8, i32 9, i32 10, i32 11, i32 12, i32 13, i32 14, i32 15, i32 16, i32 17, i32 18, i32 19, i32 20, i32 21, i32 22, i32 23, i32 24, i32 25, i32 26, i32 27, i32 28, i32 29, i32 30, i32 31>
  %cat.f = bitcast <32 x i64> %cat to <64 x float>
  %mx = tail call { <8 x i32>, <2 x i32>, i32, i32 } @llvm.aie2ps.v64accfloat.to.v64mx6(<64 x float> %cat.f)
  %mx.0 = extractvalue { <8 x i32>, <2 x i32>, i32, i32 } %mx, 0
  %mx.1 = extractvalue { <8 x i32>, <2 x i32>, i32, i32 } %mx, 1
  %mx.2 = extractvalue { <8 x i32>, <2 x i32>, i32, i32 } %mx, 2
  %mx.3 = extractvalue { <8 x i32>, <2 x i32>, i32, i32 } %mx, 3
  %push = tail call { ptr addrspace(7), <32 x i32>, i32 } @llvm.aie2ps.fifo.st.push.BFP384.p7.p7(ptr addrspace(7) %pout, <32 x i32> poison, i32 0, <8 x i32> %mx.0, <2 x i32> %mx.1, i32 %mx.2, i32 %mx.3)
  %push.p = extractvalue { ptr addrspace(7), <32 x i32>, i32 } %push, 0
  %push.f = extractvalue { ptr addrspace(7), <32 x i32>, i32 } %push, 1
  %push.n = extractvalue { ptr addrspace(7), <32 x i32>, i32 } %push, 2
  %cnt.t = trunc nuw i32 %cnt to i20
  %flush = tail call { ptr addrspace(7), <32 x i32>, i32, i20 } @llvm.aie2ps.fifo.st.flush.2d.conv.p7.p7(ptr addrspace(7) %push.p, <32 x i32> %push.f, i32 %push.n, i20 %stride, i20 %wrap, i20 %cnt.t, i20 0)
  %pout.next = extractvalue { ptr addrspace(7), <32 x i32>, i32, i20 } %flush, 0
  %cnt.n = extractvalue { ptr addrspace(7), <32 x i32>, i32, i20 } %flush, 3
  %cnt.next = zext i20 %cnt.n to i32
  %cont = call i1 @llvm.loop.decrement.i32(i32 1)
  br i1 %cont, label %loop, label %exit, !llvm.loop !0

exit:
  ret void
}

declare <32 x float> @llvm.aie2ps.v32bf16.to.v32accfloat(<32 x bfloat>)
declare <32 x bfloat> @llvm.aie2ps.v32accfloat.to.v32bf16(<32 x float>)
declare { <32 x bfloat>, i32 } @llvm.aie2ps.vmax.ltbfloat16(<32 x bfloat>, <32 x bfloat>)
declare { <32 x bfloat>, i32 } @llvm.aie2ps.vmin.gebfloat16(<32 x bfloat>, <32 x bfloat>)
declare <32 x float> @llvm.aie2ps.bf16.I512.bf16.ACC1024.bf.mul.conf(<32 x bfloat>, bfloat, i32)
declare <32 x float> @llvm.aie2ps.bf16.I512.bf16.ACC1024.bf.mac.conf(<32 x bfloat>, bfloat, <32 x float>, i32)
declare <32 x float> @llvm.aie2ps.bf16.I512.bf16.I512.ACC1024.bf.msc.conf(<32 x bfloat>, <32 x bfloat>, <32 x float>, i32)
declare <32 x float> @llvm.aie2ps.bf16.I512.bf16.I512.ACC1024.bf.mul.conf(<32 x bfloat>, <32 x bfloat>, i32)
declare <16 x i32> @llvm.aie2ps.vshuffle(<16 x i32>, <16 x i32>, i32)
declare { <8 x i32>, <2 x i32>, i32, i32 } @llvm.aie2ps.v64accfloat.to.v64mx6(<64 x float>)
declare { ptr addrspace(7), <32 x i32>, i32 } @llvm.aie2ps.fifo.st.push.BFP384.p7.p7(ptr addrspace(7), <32 x i32>, i32, <8 x i32>, <2 x i32>, i32, i32)
declare { ptr addrspace(7), <32 x i32>, i32, i20 } @llvm.aie2ps.fifo.st.flush.2d.conv.p7.p7(ptr addrspace(7), <32 x i32>, i32, i20, i20, i20, i20)
declare void @llvm.set.loop.iterations.i32(i32)
declare i1 @llvm.loop.decrement.i32(i32)

!0 = distinct !{!0, !1, !2}
!1 = !{!"llvm.loop.itercount.range", i64 8}
!2 = !{!"llvm.loop.pipeline.initiationinterval", i32 PRAGMA_II}
