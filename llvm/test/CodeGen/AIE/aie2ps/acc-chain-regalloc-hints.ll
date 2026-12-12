; This file is licensed under the Apache License v2.0 with LLVM Exceptions.
; See https://llvm.org/LICENSE.txt for license information.
; SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
;
; (c) Copyright 2026 Advanced Micro Devices, Inc. or its affiliates
; RUN: llc -O2 -mtriple=aie2ps %s --verify-machineinstrs -o - | FileCheck %s

; Eight 2048-bit accumulators -- every ACC2048 register -- in two blocks of four:
; while one block accumulates (16 MACs each), the other is stored and reloaded,
; then the roles swap. A MAC may write another accumulator register than the
; one it reads; if the allocator lets a chain wander, the rotation has to be
; undone at the loop back edge, and with no free accumulator register that goes
; through the stack. The accumulator-chain allocation hints keep every chain in
; one register: no spill, every MAC accumulates in place.
;
; Generated from:
;   #define STEP(c, a, b) c = mac_8x8_8x8(a, b, c)
;   #define BLK(c0, c1, c2, c3, pa, pb) for (int k = 0; k < 8; k++) {
;       v64int8 a0 = (pa)[2 * k], a1 = (pa)[2 * k + 1], b0 = (pb)[2 * k], b1 = (pb)[2 * k + 1];
;       STEP(c0, a0, b0); STEP(c1, a0, b1); STEP(c2, a1, b0); STEP(c3, a1, b1); }
;   void acc8(v64acc32 *__restrict acc, const v64int8 *__restrict pa,
;             const v64int8 *__restrict pb, int n) {
;     v64acc32 x0 = acc[0], x1 = acc[1], x2 = acc[2], x3 = acc[3];
;     v64acc32 y0 = acc[4], y1 = acc[5], y2 = acc[6], y3 = acc[7];
;     for (int i = 0; i < n; i++) {
;       acc[8 * i] = x0; ... acc[8 * i + 3] = x3; x0 = acc[8 * i + 8]; ... x3 = acc[8 * i + 11];
;       BLK(y0, y1, y2, y3, pa, pb)
;       acc[8 * i + 4] = y0; ... y3 = acc[8 * i + 15];
;       BLK(x0, x1, x2, x3, pa + 16, pb + 16)
;       pa += 32; pb += 32;
;     }
;     acc[0] = x0; ... acc[7] = y3;
;   }
; (clang++ --target=aie2ps-none-unknown-elf -O2 -S -emit-llvm)

; CHECK-LABEL: acc8:
; CHECK-NOT:     Folded Spill
; CHECK-NOT:     Folded Reload
; CHECK-COUNT-64: vmac [[ACC:dm[0-7]]], [[ACC]],
; CHECK-NOT:     vmac
; CHECK-NOT:     Folded Spill
; CHECK-NOT:     Folded Reload
; CHECK:         .Lfunc_end0:

define void @acc8(ptr noalias captures(none) %acc, ptr noalias readonly captures(none) %pa, ptr noalias readonly captures(none) %pb, i32 noundef %n) {
entry:
  %0 = load <64 x i32>, ptr %acc, align 64
  %arrayidx1 = getelementptr inbounds nuw i8, ptr %acc, i20 256
  %1 = load <64 x i32>, ptr %arrayidx1, align 64
  %arrayidx2 = getelementptr inbounds nuw i8, ptr %acc, i20 512
  %2 = load <64 x i32>, ptr %arrayidx2, align 64
  %arrayidx3 = getelementptr inbounds nuw i8, ptr %acc, i20 768
  %3 = load <64 x i32>, ptr %arrayidx3, align 64
  %arrayidx4 = getelementptr inbounds nuw i8, ptr %acc, i20 1024
  %4 = load <64 x i32>, ptr %arrayidx4, align 64
  %arrayidx5 = getelementptr inbounds nuw i8, ptr %acc, i20 1280
  %5 = load <64 x i32>, ptr %arrayidx5, align 64
  %arrayidx6 = getelementptr inbounds nuw i8, ptr %acc, i20 1536
  %6 = load <64 x i32>, ptr %arrayidx6, align 64
  %arrayidx7 = getelementptr inbounds nuw i8, ptr %acc, i20 1792
  %7 = load <64 x i32>, ptr %arrayidx7, align 64
  %cmp213 = icmp sgt i32 %n, 0
  br i1 %cmp213, label %for.body, label %for.cond.cleanup

for.cond.cleanup:                                 ; preds = %for.body, %entry
  %y2.0.lcssa = phi <64 x i32> [ %6, %entry ], [ %93, %for.body ]
  %y3.0.lcssa = phi <64 x i32> [ %7, %entry ], [ %95, %for.body ]
  %y1.0.lcssa = phi <64 x i32> [ %5, %entry ], [ %91, %for.body ]
  %y0.0.lcssa = phi <64 x i32> [ %4, %entry ], [ %89, %for.body ]
  %x3.0.lcssa = phi <64 x i32> [ %3, %entry ], [ %159, %for.body ]
  %x2.0.lcssa = phi <64 x i32> [ %2, %entry ], [ %158, %for.body ]
  %x1.0.lcssa = phi <64 x i32> [ %1, %entry ], [ %157, %for.body ]
  %x0.0.lcssa = phi <64 x i32> [ %0, %entry ], [ %156, %for.body ]
  store <64 x i32> %x0.0.lcssa, ptr %acc, align 64
  store <64 x i32> %x1.0.lcssa, ptr %arrayidx1, align 64
  store <64 x i32> %x2.0.lcssa, ptr %arrayidx2, align 64
  store <64 x i32> %x3.0.lcssa, ptr %arrayidx3, align 64
  store <64 x i32> %y0.0.lcssa, ptr %arrayidx4, align 64
  store <64 x i32> %y1.0.lcssa, ptr %arrayidx5, align 64
  store <64 x i32> %y2.0.lcssa, ptr %arrayidx6, align 64
  store <64 x i32> %y3.0.lcssa, ptr %arrayidx7, align 64
  ret void

for.body:                                         ; preds = %entry, %for.body
  %pa.addr.0224 = phi ptr [ %add.ptr100, %for.body ], [ %pa, %entry ]
  %pb.addr.0223 = phi ptr [ %add.ptr101, %for.body ], [ %pb, %entry ]
  %x0.0222 = phi <64 x i32> [ %156, %for.body ], [ %0, %entry ]
  %x1.0221 = phi <64 x i32> [ %157, %for.body ], [ %1, %entry ]
  %x2.0220 = phi <64 x i32> [ %158, %for.body ], [ %2, %entry ]
  %x3.0219 = phi <64 x i32> [ %159, %for.body ], [ %3, %entry ]
  %y0.0218 = phi <64 x i32> [ %89, %for.body ], [ %4, %entry ]
  %y1.0217 = phi <64 x i32> [ %91, %for.body ], [ %5, %entry ]
  %i.0216 = phi i32 [ %inc103, %for.body ], [ 0, %entry ]
  %y3.0215 = phi <64 x i32> [ %95, %for.body ], [ %7, %entry ]
  %y2.0214 = phi <64 x i32> [ %93, %for.body ], [ %6, %entry ]
  %mul = shl nsw i32 %i.0216, 3
  %8 = trunc nsw i32 %mul to i20
  %arrayidx8 = getelementptr inbounds <64 x i32>, ptr %acc, i20 %8
  store <64 x i32> %x0.0222, ptr %arrayidx8, align 64
  %add10 = or disjoint i32 %mul, 1
  %9 = trunc nsw i32 %add10 to i20
  %arrayidx11 = getelementptr inbounds <64 x i32>, ptr %acc, i20 %9
  store <64 x i32> %x1.0221, ptr %arrayidx11, align 64
  %add13 = or disjoint i32 %mul, 2
  %10 = trunc nsw i32 %add13 to i20
  %arrayidx14 = getelementptr inbounds <64 x i32>, ptr %acc, i20 %10
  store <64 x i32> %x2.0220, ptr %arrayidx14, align 64
  %add16 = or disjoint i32 %mul, 3
  %11 = trunc nsw i32 %add16 to i20
  %arrayidx17 = getelementptr inbounds <64 x i32>, ptr %acc, i20 %11
  store <64 x i32> %x3.0219, ptr %arrayidx17, align 64
  %add19 = add nuw nsw i32 %mul, 8
  %12 = trunc nsw i32 %add19 to i20
  %arrayidx20 = getelementptr inbounds <64 x i32>, ptr %acc, i20 %12
  %13 = load <64 x i32>, ptr %arrayidx20, align 64
  %add22 = add nuw nsw i32 %mul, 9
  %14 = trunc nsw i32 %add22 to i20
  %arrayidx23 = getelementptr inbounds <64 x i32>, ptr %acc, i20 %14
  %15 = load <64 x i32>, ptr %arrayidx23, align 64
  %add25 = add nuw nsw i32 %mul, 10
  %16 = trunc nsw i32 %add25 to i20
  %arrayidx26 = getelementptr inbounds <64 x i32>, ptr %acc, i20 %16
  %17 = load <64 x i32>, ptr %arrayidx26, align 64
  %add28 = add nuw nsw i32 %mul, 11
  %18 = trunc nsw i32 %add28 to i20
  %arrayidx29 = getelementptr inbounds <64 x i32>, ptr %acc, i20 %18
  %19 = load <64 x i32>, ptr %arrayidx29, align 64
  %20 = load <32 x i16>, ptr %pa.addr.0224, align 64
  %arrayidx38 = getelementptr inbounds nuw i8, ptr %pa.addr.0224, i20 64
  %21 = load <32 x i16>, ptr %arrayidx38, align 64
  %22 = load <32 x i16>, ptr %pb.addr.0223, align 64
  %arrayidx43 = getelementptr inbounds nuw i8, ptr %pb.addr.0223, i20 64
  %23 = load <32 x i16>, ptr %arrayidx43, align 64
  %24 = tail call noundef <64 x i32> @llvm.aie2ps.I512.I512.ACC2048.mac.conf(<32 x i16> %20, <32 x i16> %22, <64 x i32> %y0.0218, i32 768)
  %25 = tail call noundef <64 x i32> @llvm.aie2ps.I512.I512.ACC2048.mac.conf(<32 x i16> %20, <32 x i16> %23, <64 x i32> %y1.0217, i32 768)
  %26 = tail call noundef <64 x i32> @llvm.aie2ps.I512.I512.ACC2048.mac.conf(<32 x i16> %21, <32 x i16> %22, <64 x i32> %y2.0214, i32 768)
  %27 = tail call noundef <64 x i32> @llvm.aie2ps.I512.I512.ACC2048.mac.conf(<32 x i16> %21, <32 x i16> %23, <64 x i32> %y3.0215, i32 768)
  %arrayidx35.1 = getelementptr inbounds nuw i8, ptr %pa.addr.0224, i20 128
  %28 = load <32 x i16>, ptr %arrayidx35.1, align 64
  %arrayidx38.1 = getelementptr inbounds nuw i8, ptr %pa.addr.0224, i20 192
  %29 = load <32 x i16>, ptr %arrayidx38.1, align 64
  %arrayidx40.1 = getelementptr inbounds nuw i8, ptr %pb.addr.0223, i20 128
  %30 = load <32 x i16>, ptr %arrayidx40.1, align 64
  %arrayidx43.1 = getelementptr inbounds nuw i8, ptr %pb.addr.0223, i20 192
  %31 = load <32 x i16>, ptr %arrayidx43.1, align 64
  %32 = tail call noundef <64 x i32> @llvm.aie2ps.I512.I512.ACC2048.mac.conf(<32 x i16> %28, <32 x i16> %30, <64 x i32> %24, i32 768)
  %33 = tail call noundef <64 x i32> @llvm.aie2ps.I512.I512.ACC2048.mac.conf(<32 x i16> %28, <32 x i16> %31, <64 x i32> %25, i32 768)
  %34 = tail call noundef <64 x i32> @llvm.aie2ps.I512.I512.ACC2048.mac.conf(<32 x i16> %29, <32 x i16> %30, <64 x i32> %26, i32 768)
  %35 = tail call noundef <64 x i32> @llvm.aie2ps.I512.I512.ACC2048.mac.conf(<32 x i16> %29, <32 x i16> %31, <64 x i32> %27, i32 768)
  %arrayidx35.2 = getelementptr inbounds nuw i8, ptr %pa.addr.0224, i20 256
  %36 = load <32 x i16>, ptr %arrayidx35.2, align 64
  %arrayidx38.2 = getelementptr inbounds nuw i8, ptr %pa.addr.0224, i20 320
  %37 = load <32 x i16>, ptr %arrayidx38.2, align 64
  %arrayidx40.2 = getelementptr inbounds nuw i8, ptr %pb.addr.0223, i20 256
  %38 = load <32 x i16>, ptr %arrayidx40.2, align 64
  %arrayidx43.2 = getelementptr inbounds nuw i8, ptr %pb.addr.0223, i20 320
  %39 = load <32 x i16>, ptr %arrayidx43.2, align 64
  %40 = tail call noundef <64 x i32> @llvm.aie2ps.I512.I512.ACC2048.mac.conf(<32 x i16> %36, <32 x i16> %38, <64 x i32> %32, i32 768)
  %41 = tail call noundef <64 x i32> @llvm.aie2ps.I512.I512.ACC2048.mac.conf(<32 x i16> %36, <32 x i16> %39, <64 x i32> %33, i32 768)
  %42 = tail call noundef <64 x i32> @llvm.aie2ps.I512.I512.ACC2048.mac.conf(<32 x i16> %37, <32 x i16> %38, <64 x i32> %34, i32 768)
  %43 = tail call noundef <64 x i32> @llvm.aie2ps.I512.I512.ACC2048.mac.conf(<32 x i16> %37, <32 x i16> %39, <64 x i32> %35, i32 768)
  %arrayidx35.3 = getelementptr inbounds nuw i8, ptr %pa.addr.0224, i20 384
  %44 = load <32 x i16>, ptr %arrayidx35.3, align 64
  %arrayidx38.3 = getelementptr inbounds nuw i8, ptr %pa.addr.0224, i20 448
  %45 = load <32 x i16>, ptr %arrayidx38.3, align 64
  %arrayidx40.3 = getelementptr inbounds nuw i8, ptr %pb.addr.0223, i20 384
  %46 = load <32 x i16>, ptr %arrayidx40.3, align 64
  %arrayidx43.3 = getelementptr inbounds nuw i8, ptr %pb.addr.0223, i20 448
  %47 = load <32 x i16>, ptr %arrayidx43.3, align 64
  %48 = tail call noundef <64 x i32> @llvm.aie2ps.I512.I512.ACC2048.mac.conf(<32 x i16> %44, <32 x i16> %46, <64 x i32> %40, i32 768)
  %49 = tail call noundef <64 x i32> @llvm.aie2ps.I512.I512.ACC2048.mac.conf(<32 x i16> %44, <32 x i16> %47, <64 x i32> %41, i32 768)
  %50 = tail call noundef <64 x i32> @llvm.aie2ps.I512.I512.ACC2048.mac.conf(<32 x i16> %45, <32 x i16> %46, <64 x i32> %42, i32 768)
  %51 = tail call noundef <64 x i32> @llvm.aie2ps.I512.I512.ACC2048.mac.conf(<32 x i16> %45, <32 x i16> %47, <64 x i32> %43, i32 768)
  %arrayidx35.4 = getelementptr inbounds nuw i8, ptr %pa.addr.0224, i20 512
  %52 = load <32 x i16>, ptr %arrayidx35.4, align 64
  %arrayidx38.4 = getelementptr inbounds nuw i8, ptr %pa.addr.0224, i20 576
  %53 = load <32 x i16>, ptr %arrayidx38.4, align 64
  %arrayidx40.4 = getelementptr inbounds nuw i8, ptr %pb.addr.0223, i20 512
  %54 = load <32 x i16>, ptr %arrayidx40.4, align 64
  %arrayidx43.4 = getelementptr inbounds nuw i8, ptr %pb.addr.0223, i20 576
  %55 = load <32 x i16>, ptr %arrayidx43.4, align 64
  %56 = tail call noundef <64 x i32> @llvm.aie2ps.I512.I512.ACC2048.mac.conf(<32 x i16> %52, <32 x i16> %54, <64 x i32> %48, i32 768)
  %57 = tail call noundef <64 x i32> @llvm.aie2ps.I512.I512.ACC2048.mac.conf(<32 x i16> %52, <32 x i16> %55, <64 x i32> %49, i32 768)
  %58 = tail call noundef <64 x i32> @llvm.aie2ps.I512.I512.ACC2048.mac.conf(<32 x i16> %53, <32 x i16> %54, <64 x i32> %50, i32 768)
  %59 = tail call noundef <64 x i32> @llvm.aie2ps.I512.I512.ACC2048.mac.conf(<32 x i16> %53, <32 x i16> %55, <64 x i32> %51, i32 768)
  %arrayidx35.5 = getelementptr inbounds nuw i8, ptr %pa.addr.0224, i20 640
  %60 = load <32 x i16>, ptr %arrayidx35.5, align 64
  %arrayidx38.5 = getelementptr inbounds nuw i8, ptr %pa.addr.0224, i20 704
  %61 = load <32 x i16>, ptr %arrayidx38.5, align 64
  %arrayidx40.5 = getelementptr inbounds nuw i8, ptr %pb.addr.0223, i20 640
  %62 = load <32 x i16>, ptr %arrayidx40.5, align 64
  %arrayidx43.5 = getelementptr inbounds nuw i8, ptr %pb.addr.0223, i20 704
  %63 = load <32 x i16>, ptr %arrayidx43.5, align 64
  %64 = tail call noundef <64 x i32> @llvm.aie2ps.I512.I512.ACC2048.mac.conf(<32 x i16> %60, <32 x i16> %62, <64 x i32> %56, i32 768)
  %65 = tail call noundef <64 x i32> @llvm.aie2ps.I512.I512.ACC2048.mac.conf(<32 x i16> %60, <32 x i16> %63, <64 x i32> %57, i32 768)
  %66 = tail call noundef <64 x i32> @llvm.aie2ps.I512.I512.ACC2048.mac.conf(<32 x i16> %61, <32 x i16> %62, <64 x i32> %58, i32 768)
  %67 = tail call noundef <64 x i32> @llvm.aie2ps.I512.I512.ACC2048.mac.conf(<32 x i16> %61, <32 x i16> %63, <64 x i32> %59, i32 768)
  %arrayidx35.6 = getelementptr inbounds nuw i8, ptr %pa.addr.0224, i20 768
  %68 = load <32 x i16>, ptr %arrayidx35.6, align 64
  %arrayidx38.6 = getelementptr inbounds nuw i8, ptr %pa.addr.0224, i20 832
  %69 = load <32 x i16>, ptr %arrayidx38.6, align 64
  %arrayidx40.6 = getelementptr inbounds nuw i8, ptr %pb.addr.0223, i20 768
  %70 = load <32 x i16>, ptr %arrayidx40.6, align 64
  %arrayidx43.6 = getelementptr inbounds nuw i8, ptr %pb.addr.0223, i20 832
  %71 = load <32 x i16>, ptr %arrayidx43.6, align 64
  %72 = tail call noundef <64 x i32> @llvm.aie2ps.I512.I512.ACC2048.mac.conf(<32 x i16> %68, <32 x i16> %70, <64 x i32> %64, i32 768)
  %73 = tail call noundef <64 x i32> @llvm.aie2ps.I512.I512.ACC2048.mac.conf(<32 x i16> %68, <32 x i16> %71, <64 x i32> %65, i32 768)
  %74 = tail call noundef <64 x i32> @llvm.aie2ps.I512.I512.ACC2048.mac.conf(<32 x i16> %69, <32 x i16> %70, <64 x i32> %66, i32 768)
  %75 = tail call noundef <64 x i32> @llvm.aie2ps.I512.I512.ACC2048.mac.conf(<32 x i16> %69, <32 x i16> %71, <64 x i32> %67, i32 768)
  %arrayidx35.7 = getelementptr inbounds nuw i8, ptr %pa.addr.0224, i20 896
  %76 = load <32 x i16>, ptr %arrayidx35.7, align 64
  %arrayidx38.7 = getelementptr inbounds nuw i8, ptr %pa.addr.0224, i20 960
  %77 = load <32 x i16>, ptr %arrayidx38.7, align 64
  %arrayidx40.7 = getelementptr inbounds nuw i8, ptr %pb.addr.0223, i20 896
  %78 = load <32 x i16>, ptr %arrayidx40.7, align 64
  %arrayidx43.7 = getelementptr inbounds nuw i8, ptr %pb.addr.0223, i20 960
  %79 = load <32 x i16>, ptr %arrayidx43.7, align 64
  %80 = tail call noundef <64 x i32> @llvm.aie2ps.I512.I512.ACC2048.mac.conf(<32 x i16> %76, <32 x i16> %78, <64 x i32> %72, i32 768)
  %81 = tail call noundef <64 x i32> @llvm.aie2ps.I512.I512.ACC2048.mac.conf(<32 x i16> %76, <32 x i16> %79, <64 x i32> %73, i32 768)
  %82 = tail call noundef <64 x i32> @llvm.aie2ps.I512.I512.ACC2048.mac.conf(<32 x i16> %77, <32 x i16> %78, <64 x i32> %74, i32 768)
  %83 = tail call noundef <64 x i32> @llvm.aie2ps.I512.I512.ACC2048.mac.conf(<32 x i16> %77, <32 x i16> %79, <64 x i32> %75, i32 768)
  %add48 = or disjoint i32 %mul, 4
  %84 = trunc nsw i32 %add48 to i20
  %arrayidx49 = getelementptr inbounds <64 x i32>, ptr %acc, i20 %84
  store <64 x i32> %80, ptr %arrayidx49, align 64
  %add51 = or disjoint i32 %mul, 5
  %85 = trunc nsw i32 %add51 to i20
  %arrayidx52 = getelementptr inbounds <64 x i32>, ptr %acc, i20 %85
  store <64 x i32> %81, ptr %arrayidx52, align 64
  %add54 = or disjoint i32 %mul, 6
  %86 = trunc nsw i32 %add54 to i20
  %arrayidx55 = getelementptr inbounds <64 x i32>, ptr %acc, i20 %86
  store <64 x i32> %82, ptr %arrayidx55, align 64
  %add57 = or disjoint i32 %mul, 7
  %87 = trunc nsw i32 %add57 to i20
  %arrayidx58 = getelementptr inbounds <64 x i32>, ptr %acc, i20 %87
  store <64 x i32> %83, ptr %arrayidx58, align 64
  %add60 = add nuw nsw i32 %mul, 12
  %88 = trunc nsw i32 %add60 to i20
  %arrayidx61 = getelementptr inbounds <64 x i32>, ptr %acc, i20 %88
  %89 = load <64 x i32>, ptr %arrayidx61, align 64
  %add63 = add nuw nsw i32 %mul, 13
  %90 = trunc nsw i32 %add63 to i20
  %arrayidx64 = getelementptr inbounds <64 x i32>, ptr %acc, i20 %90
  %91 = load <64 x i32>, ptr %arrayidx64, align 64
  %add66 = add nuw nsw i32 %mul, 14
  %92 = trunc nsw i32 %add66 to i20
  %arrayidx67 = getelementptr inbounds <64 x i32>, ptr %acc, i20 %92
  %93 = load <64 x i32>, ptr %arrayidx67, align 64
  %add69 = add nuw nsw i32 %mul, 15
  %94 = trunc nsw i32 %add69 to i20
  %arrayidx70 = getelementptr inbounds <64 x i32>, ptr %acc, i20 %94
  %95 = load <64 x i32>, ptr %arrayidx70, align 64
  %add.ptr = getelementptr inbounds nuw i8, ptr %pa.addr.0224, i20 1024
  %add.ptr85 = getelementptr inbounds nuw i8, ptr %pb.addr.0223, i20 1024
  %96 = load <32 x i16>, ptr %add.ptr, align 64
  %arrayidx83 = getelementptr inbounds nuw i8, ptr %pa.addr.0224, i20 1088
  %97 = load <32 x i16>, ptr %arrayidx83, align 64
  %98 = load <32 x i16>, ptr %add.ptr85, align 64
  %arrayidx92 = getelementptr inbounds nuw i8, ptr %pb.addr.0223, i20 1088
  %99 = load <32 x i16>, ptr %arrayidx92, align 64
  %100 = tail call noundef <64 x i32> @llvm.aie2ps.I512.I512.ACC2048.mac.conf(<32 x i16> %96, <32 x i16> %98, <64 x i32> %13, i32 768)
  %101 = tail call noundef <64 x i32> @llvm.aie2ps.I512.I512.ACC2048.mac.conf(<32 x i16> %96, <32 x i16> %99, <64 x i32> %15, i32 768)
  %102 = tail call noundef <64 x i32> @llvm.aie2ps.I512.I512.ACC2048.mac.conf(<32 x i16> %97, <32 x i16> %98, <64 x i32> %17, i32 768)
  %103 = tail call noundef <64 x i32> @llvm.aie2ps.I512.I512.ACC2048.mac.conf(<32 x i16> %97, <32 x i16> %99, <64 x i32> %19, i32 768)
  %arrayidx78.1 = getelementptr inbounds nuw i8, ptr %pa.addr.0224, i20 1152
  %104 = load <32 x i16>, ptr %arrayidx78.1, align 64
  %arrayidx83.1 = getelementptr inbounds nuw i8, ptr %pa.addr.0224, i20 1216
  %105 = load <32 x i16>, ptr %arrayidx83.1, align 64
  %arrayidx87.1 = getelementptr inbounds nuw i8, ptr %pb.addr.0223, i20 1152
  %106 = load <32 x i16>, ptr %arrayidx87.1, align 64
  %arrayidx92.1 = getelementptr inbounds nuw i8, ptr %pb.addr.0223, i20 1216
  %107 = load <32 x i16>, ptr %arrayidx92.1, align 64
  %108 = tail call noundef <64 x i32> @llvm.aie2ps.I512.I512.ACC2048.mac.conf(<32 x i16> %104, <32 x i16> %106, <64 x i32> %100, i32 768)
  %109 = tail call noundef <64 x i32> @llvm.aie2ps.I512.I512.ACC2048.mac.conf(<32 x i16> %104, <32 x i16> %107, <64 x i32> %101, i32 768)
  %110 = tail call noundef <64 x i32> @llvm.aie2ps.I512.I512.ACC2048.mac.conf(<32 x i16> %105, <32 x i16> %106, <64 x i32> %102, i32 768)
  %111 = tail call noundef <64 x i32> @llvm.aie2ps.I512.I512.ACC2048.mac.conf(<32 x i16> %105, <32 x i16> %107, <64 x i32> %103, i32 768)
  %arrayidx78.2 = getelementptr inbounds nuw i8, ptr %pa.addr.0224, i20 1280
  %112 = load <32 x i16>, ptr %arrayidx78.2, align 64
  %arrayidx83.2 = getelementptr inbounds nuw i8, ptr %pa.addr.0224, i20 1344
  %113 = load <32 x i16>, ptr %arrayidx83.2, align 64
  %arrayidx87.2 = getelementptr inbounds nuw i8, ptr %pb.addr.0223, i20 1280
  %114 = load <32 x i16>, ptr %arrayidx87.2, align 64
  %arrayidx92.2 = getelementptr inbounds nuw i8, ptr %pb.addr.0223, i20 1344
  %115 = load <32 x i16>, ptr %arrayidx92.2, align 64
  %116 = tail call noundef <64 x i32> @llvm.aie2ps.I512.I512.ACC2048.mac.conf(<32 x i16> %112, <32 x i16> %114, <64 x i32> %108, i32 768)
  %117 = tail call noundef <64 x i32> @llvm.aie2ps.I512.I512.ACC2048.mac.conf(<32 x i16> %112, <32 x i16> %115, <64 x i32> %109, i32 768)
  %118 = tail call noundef <64 x i32> @llvm.aie2ps.I512.I512.ACC2048.mac.conf(<32 x i16> %113, <32 x i16> %114, <64 x i32> %110, i32 768)
  %119 = tail call noundef <64 x i32> @llvm.aie2ps.I512.I512.ACC2048.mac.conf(<32 x i16> %113, <32 x i16> %115, <64 x i32> %111, i32 768)
  %arrayidx78.3 = getelementptr inbounds nuw i8, ptr %pa.addr.0224, i20 1408
  %120 = load <32 x i16>, ptr %arrayidx78.3, align 64
  %arrayidx83.3 = getelementptr inbounds nuw i8, ptr %pa.addr.0224, i20 1472
  %121 = load <32 x i16>, ptr %arrayidx83.3, align 64
  %arrayidx87.3 = getelementptr inbounds nuw i8, ptr %pb.addr.0223, i20 1408
  %122 = load <32 x i16>, ptr %arrayidx87.3, align 64
  %arrayidx92.3 = getelementptr inbounds nuw i8, ptr %pb.addr.0223, i20 1472
  %123 = load <32 x i16>, ptr %arrayidx92.3, align 64
  %124 = tail call noundef <64 x i32> @llvm.aie2ps.I512.I512.ACC2048.mac.conf(<32 x i16> %120, <32 x i16> %122, <64 x i32> %116, i32 768)
  %125 = tail call noundef <64 x i32> @llvm.aie2ps.I512.I512.ACC2048.mac.conf(<32 x i16> %120, <32 x i16> %123, <64 x i32> %117, i32 768)
  %126 = tail call noundef <64 x i32> @llvm.aie2ps.I512.I512.ACC2048.mac.conf(<32 x i16> %121, <32 x i16> %122, <64 x i32> %118, i32 768)
  %127 = tail call noundef <64 x i32> @llvm.aie2ps.I512.I512.ACC2048.mac.conf(<32 x i16> %121, <32 x i16> %123, <64 x i32> %119, i32 768)
  %arrayidx78.4 = getelementptr inbounds nuw i8, ptr %pa.addr.0224, i20 1536
  %128 = load <32 x i16>, ptr %arrayidx78.4, align 64
  %arrayidx83.4 = getelementptr inbounds nuw i8, ptr %pa.addr.0224, i20 1600
  %129 = load <32 x i16>, ptr %arrayidx83.4, align 64
  %arrayidx87.4 = getelementptr inbounds nuw i8, ptr %pb.addr.0223, i20 1536
  %130 = load <32 x i16>, ptr %arrayidx87.4, align 64
  %arrayidx92.4 = getelementptr inbounds nuw i8, ptr %pb.addr.0223, i20 1600
  %131 = load <32 x i16>, ptr %arrayidx92.4, align 64
  %132 = tail call noundef <64 x i32> @llvm.aie2ps.I512.I512.ACC2048.mac.conf(<32 x i16> %128, <32 x i16> %130, <64 x i32> %124, i32 768)
  %133 = tail call noundef <64 x i32> @llvm.aie2ps.I512.I512.ACC2048.mac.conf(<32 x i16> %128, <32 x i16> %131, <64 x i32> %125, i32 768)
  %134 = tail call noundef <64 x i32> @llvm.aie2ps.I512.I512.ACC2048.mac.conf(<32 x i16> %129, <32 x i16> %130, <64 x i32> %126, i32 768)
  %135 = tail call noundef <64 x i32> @llvm.aie2ps.I512.I512.ACC2048.mac.conf(<32 x i16> %129, <32 x i16> %131, <64 x i32> %127, i32 768)
  %arrayidx78.5 = getelementptr inbounds nuw i8, ptr %pa.addr.0224, i20 1664
  %136 = load <32 x i16>, ptr %arrayidx78.5, align 64
  %arrayidx83.5 = getelementptr inbounds nuw i8, ptr %pa.addr.0224, i20 1728
  %137 = load <32 x i16>, ptr %arrayidx83.5, align 64
  %arrayidx87.5 = getelementptr inbounds nuw i8, ptr %pb.addr.0223, i20 1664
  %138 = load <32 x i16>, ptr %arrayidx87.5, align 64
  %arrayidx92.5 = getelementptr inbounds nuw i8, ptr %pb.addr.0223, i20 1728
  %139 = load <32 x i16>, ptr %arrayidx92.5, align 64
  %140 = tail call noundef <64 x i32> @llvm.aie2ps.I512.I512.ACC2048.mac.conf(<32 x i16> %136, <32 x i16> %138, <64 x i32> %132, i32 768)
  %141 = tail call noundef <64 x i32> @llvm.aie2ps.I512.I512.ACC2048.mac.conf(<32 x i16> %136, <32 x i16> %139, <64 x i32> %133, i32 768)
  %142 = tail call noundef <64 x i32> @llvm.aie2ps.I512.I512.ACC2048.mac.conf(<32 x i16> %137, <32 x i16> %138, <64 x i32> %134, i32 768)
  %143 = tail call noundef <64 x i32> @llvm.aie2ps.I512.I512.ACC2048.mac.conf(<32 x i16> %137, <32 x i16> %139, <64 x i32> %135, i32 768)
  %arrayidx78.6 = getelementptr inbounds nuw i8, ptr %pa.addr.0224, i20 1792
  %144 = load <32 x i16>, ptr %arrayidx78.6, align 64
  %arrayidx83.6 = getelementptr inbounds nuw i8, ptr %pa.addr.0224, i20 1856
  %145 = load <32 x i16>, ptr %arrayidx83.6, align 64
  %arrayidx87.6 = getelementptr inbounds nuw i8, ptr %pb.addr.0223, i20 1792
  %146 = load <32 x i16>, ptr %arrayidx87.6, align 64
  %arrayidx92.6 = getelementptr inbounds nuw i8, ptr %pb.addr.0223, i20 1856
  %147 = load <32 x i16>, ptr %arrayidx92.6, align 64
  %148 = tail call noundef <64 x i32> @llvm.aie2ps.I512.I512.ACC2048.mac.conf(<32 x i16> %144, <32 x i16> %146, <64 x i32> %140, i32 768)
  %149 = tail call noundef <64 x i32> @llvm.aie2ps.I512.I512.ACC2048.mac.conf(<32 x i16> %144, <32 x i16> %147, <64 x i32> %141, i32 768)
  %150 = tail call noundef <64 x i32> @llvm.aie2ps.I512.I512.ACC2048.mac.conf(<32 x i16> %145, <32 x i16> %146, <64 x i32> %142, i32 768)
  %151 = tail call noundef <64 x i32> @llvm.aie2ps.I512.I512.ACC2048.mac.conf(<32 x i16> %145, <32 x i16> %147, <64 x i32> %143, i32 768)
  %arrayidx78.7 = getelementptr inbounds nuw i8, ptr %pa.addr.0224, i20 1920
  %152 = load <32 x i16>, ptr %arrayidx78.7, align 64
  %arrayidx83.7 = getelementptr inbounds nuw i8, ptr %pa.addr.0224, i20 1984
  %153 = load <32 x i16>, ptr %arrayidx83.7, align 64
  %arrayidx87.7 = getelementptr inbounds nuw i8, ptr %pb.addr.0223, i20 1920
  %154 = load <32 x i16>, ptr %arrayidx87.7, align 64
  %arrayidx92.7 = getelementptr inbounds nuw i8, ptr %pb.addr.0223, i20 1984
  %155 = load <32 x i16>, ptr %arrayidx92.7, align 64
  %156 = tail call noundef <64 x i32> @llvm.aie2ps.I512.I512.ACC2048.mac.conf(<32 x i16> %152, <32 x i16> %154, <64 x i32> %148, i32 768)
  %157 = tail call noundef <64 x i32> @llvm.aie2ps.I512.I512.ACC2048.mac.conf(<32 x i16> %152, <32 x i16> %155, <64 x i32> %149, i32 768)
  %158 = tail call noundef <64 x i32> @llvm.aie2ps.I512.I512.ACC2048.mac.conf(<32 x i16> %153, <32 x i16> %154, <64 x i32> %150, i32 768)
  %159 = tail call noundef <64 x i32> @llvm.aie2ps.I512.I512.ACC2048.mac.conf(<32 x i16> %153, <32 x i16> %155, <64 x i32> %151, i32 768)
  %add.ptr100 = getelementptr inbounds nuw i8, ptr %pa.addr.0224, i20 2048
  %add.ptr101 = getelementptr inbounds nuw i8, ptr %pb.addr.0223, i20 2048
  %inc103 = add nuw nsw i32 %i.0216, 1
  %exitcond.not = icmp eq i32 %inc103, %n
  br i1 %exitcond.not, label %for.cond.cleanup, label %for.body
}

declare <64 x i32> @llvm.aie2ps.I512.I512.ACC2048.mac.conf(<32 x i16>, <32 x i16>, <64 x i32>, i32)
