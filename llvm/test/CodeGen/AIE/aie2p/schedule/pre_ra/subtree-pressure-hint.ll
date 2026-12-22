; This file is licensed under the Apache License v2.0 with LLVM Exceptions.
; See https://llvm.org/LICENSE.txt for license information.
; SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
;
; (c) Copyright 2026 Advanced Micro Devices, Inc. or its affiliates
;
; llvm.loop.hint.aie-premisched-subtree-pressure enables the subtree
; register-pressure heuristic of the pre-RA scheduler for a loop. Without it,
; the accumulator peak of this loop (reduced from MLLib ReduceSumC8Bf16) causes
; spills. @hinted and @unhinted have the same loop, with and without the hint.
; As for any loop hint, an explicit command-line option wins, and
; --aie-ignore-loop-hints ignores the hint.
;
; RUN: llc -O2 %s -o - | \
; RUN:   FileCheck %s --check-prefixes=HINTED-NOSPILL,UNHINTED-SPILL
; RUN: llc -O2 -aie-premisched-subtree-pressure %s -o - | \
; RUN:   FileCheck %s --check-prefixes=HINTED-NOSPILL,UNHINTED-NOSPILL
; RUN: llc -O2 --aie-premisched-subtree-pressure=false %s -o - | \
; RUN:   FileCheck %s --check-prefixes=HINTED-SPILL,UNHINTED-SPILL
; RUN: llc -O2 --aie-ignore-loop-hints %s -o - | \
; RUN:   FileCheck %s --check-prefixes=HINTED-SPILL,UNHINTED-SPILL

; HINTED-NOSPILL-LABEL: {{^}}hinted:
; HINTED-NOSPILL-NOT:   Folded Spill
; HINTED-NOSPILL-NOT:   Folded Reload
; HINTED-NOSPILL:       .Lfunc_end0:

; HINTED-SPILL-LABEL: {{^}}hinted:
; HINTED-SPILL:       64-byte Folded Spill
; HINTED-SPILL:       64-byte Folded Reload
; HINTED-SPILL:       .Lfunc_end0:

; UNHINTED-NOSPILL-LABEL: unhinted:
; UNHINTED-NOSPILL-NOT:   Folded Spill
; UNHINTED-NOSPILL-NOT:   Folded Reload
; UNHINTED-NOSPILL:       .Lfunc_end1:

; UNHINTED-SPILL-LABEL: unhinted:
; UNHINTED-SPILL:       64-byte Folded Spill
; UNHINTED-SPILL:       64-byte Folded Reload
; UNHINTED-SPILL:       .Lfunc_end1:

target datalayout = "e-m:e-p:20:32-i1:8:32-i8:8:32-i16:16:32-i32:32:32-f32:32:32-i64:32-f64:32-a:0:32-n32"
target triple = "aie2p-none-unknown-elf"

define void @hinted(i1 %exitcond196.not) {
entry:
  br label %for.body38.i

for.body38.i:                                     ; preds = %for.body38.i, %entry
  %0 = tail call <64 x float> @llvm.aie2p.ACC2048.accfloat.add.conf(<64 x float> splat (float 1.000000e+00), <64 x float> zeroinitializer, i32 0)
  %shuffle.i.i4.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i192.i = shufflevector <8 x i64> zeroinitializer, <8 x i64> zeroinitializer, <32 x i32> <i32 0, i32 1, i32 2, i32 3, i32 4, i32 5, i32 6, i32 7, i32 8, i32 9, i32 10, i32 11, i32 12, i32 13, i32 14, i32 15, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison>
  %1 = bitcast <32 x i64> %shuffle.i.i4.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i192.i to <64 x float>
  %2 = tail call <64 x float> @llvm.aie2p.ACC2048.accfloat.add.conf(<64 x float> splat (float 0x7FF8000000000000), <64 x float> %1, i32 0)
  %3 = bitcast <64 x float> %2 to <32 x i64>
  %shuffle.i.i5.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i193.i = shufflevector <32 x i64> %3, <32 x i64> zeroinitializer, <16 x i32> <i32 0, i32 1, i32 2, i32 3, i32 4, i32 5, i32 6, i32 7, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison>
  %4 = bitcast <16 x i64> %shuffle.i.i5.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i193.i to <32 x float>
  %5 = shufflevector <32 x float> %4, <32 x float> zeroinitializer, <16 x i32> <i32 0, i32 1, i32 2, i32 3, i32 4, i32 5, i32 6, i32 7, i32 8, i32 9, i32 10, i32 11, i32 12, i32 13, i32 14, i32 15>
  %6 = tail call <16 x bfloat> @llvm.aie2p.v16accfloat.to.v16bf16(<16 x float> %5)
  %.cast.i.i.i.i.i.i.i.i.i195.i = bitcast <16 x bfloat> %6 to <8 x i32>
  %shuffle.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i196.i = shufflevector <8 x i32> %.cast.i.i.i.i.i.i.i.i.i195.i, <8 x i32> zeroinitializer, <16 x i32> <i32 0, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison>
  %7 = bitcast <16 x i32> %shuffle.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i196.i to <32 x bfloat>
  %8 = tail call <64 x float> @llvm.aie2p.ACC2048.accfloat.add.conf(<64 x float> splat (float 1.000000e+00), <64 x float> zeroinitializer, i32 0)
  %9 = bitcast <64 x float> %8 to <32 x i64>
  %shuffle.i.i5.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i250.i = shufflevector <32 x i64> %9, <32 x i64> zeroinitializer, <16 x i32> <i32 0, i32 1, i32 2, i32 3, i32 4, i32 5, i32 6, i32 7, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison>
  %10 = bitcast <16 x i64> %shuffle.i.i5.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i250.i to <32 x i32>
  %shuffle.i.i.i.i.i6.i.i.i.i.i.i.i.i.i.i.i.i.i251.i = shufflevector <32 x i32> %10, <32 x i32> zeroinitializer, <16 x i32> <i32 0, i32 1, i32 2, i32 3, i32 4, i32 5, i32 6, i32 7, i32 8, i32 9, i32 10, i32 11, i32 12, i32 13, i32 14, i32 15>
  %11 = bitcast <16 x i32> %shuffle.i.i.i.i.i6.i.i.i.i.i.i.i.i.i.i.i.i.i251.i to <8 x i64>
  %shuffle.i.i.i.i.i.i3.i.i.i.i.i.i.i.i.i.i.i.i256.i = shufflevector <8 x i64> %11, <8 x i64> zeroinitializer, <32 x i32> <i32 0, i32 1, i32 2, i32 3, i32 4, i32 5, i32 6, i32 7, i32 8, i32 9, i32 10, i32 11, i32 12, i32 13, i32 14, i32 15, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison>
  %12 = bitcast <32 x i64> %shuffle.i.i.i.i.i.i3.i.i.i.i.i.i.i.i.i.i.i.i256.i to <64 x float>
  %13 = tail call <64 x float> @llvm.aie2p.ACC2048.accfloat.add.conf(<64 x float> %12, <64 x float> zeroinitializer, i32 0)
  %14 = bitcast <64 x float> %13 to <32 x i64>
  %shuffle.i.i5.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i258.i = shufflevector <32 x i64> %14, <32 x i64> zeroinitializer, <16 x i32> <i32 0, i32 1, i32 2, i32 3, i32 4, i32 5, i32 6, i32 7, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison>
  %15 = bitcast <16 x i64> %shuffle.i.i5.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i258.i to <32 x float>
  %16 = shufflevector <32 x float> %15, <32 x float> zeroinitializer, <16 x i32> <i32 0, i32 1, i32 2, i32 3, i32 4, i32 5, i32 6, i32 7, i32 8, i32 9, i32 10, i32 11, i32 12, i32 13, i32 14, i32 15>
  %17 = tail call <16 x bfloat> @llvm.aie2p.v16accfloat.to.v16bf16(<16 x float> %16)
  %.cast.i.i.i.i.i.i.i.i.i260.i = bitcast <16 x bfloat> %17 to <8 x i32>
  %shuffle.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i261.i = shufflevector <8 x i32> %.cast.i.i.i.i.i.i.i.i.i260.i, <8 x i32> zeroinitializer, <16 x i32> <i32 0, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison>
  %vecins.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i = shufflevector <32 x bfloat> %7, <32 x bfloat> zeroinitializer, <32 x i32> <i32 0, i32 33, i32 34, i32 35, i32 36, i32 37, i32 38, i32 39, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison>
  %18 = bitcast <32 x bfloat> %vecins.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i to <16 x i32>
  %shuffle11.i.i.i.i.i306.i = shufflevector <16 x i32> %shuffle.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i261.i, <16 x i32> %18, <16 x i32> <i32 16, i32 17, i32 18, i32 19, i32 20, i32 21, i32 22, i32 23, i32 0, i32 1, i32 2, i32 3, i32 poison, i32 poison, i32 poison, i32 poison>
  %19 = bitcast <16 x i32> %shuffle11.i.i.i.i.i306.i to <32 x i16>
  %20 = tail call <32 x i16> @llvm.aie2p.vsel16(<32 x i16> zeroinitializer, <32 x i16> %19, i32 0)
  %21 = bitcast <32 x i16> %20 to <32 x bfloat>
  %22 = bitcast <32 x bfloat> %21 to <16 x i32>
  %shuffle1.i.i.i.i.i.i.i2.i.i.i.i.i.i.i.i.i = shufflevector <16 x i32> %22, <16 x i32> zeroinitializer, <8 x i32> <i32 8, i32 9, i32 10, i32 11, i32 12, i32 13, i32 14, i32 15>
  store <8 x i32> %shuffle1.i.i.i.i.i.i.i2.i.i.i.i.i.i.i.i.i, ptr null, align 32
  br i1 %exitcond196.not, label %if.end45, label %for.body38.i, !llvm.loop !0

if.end45:                                         ; preds = %for.body38.i
  ret void
}

define void @unhinted(i1 %exitcond196.not) {
entry:
  br label %for.body38.i

for.body38.i:                                     ; preds = %for.body38.i, %entry
  %0 = tail call <64 x float> @llvm.aie2p.ACC2048.accfloat.add.conf(<64 x float> splat (float 1.000000e+00), <64 x float> zeroinitializer, i32 0)
  %shuffle.i.i4.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i192.i = shufflevector <8 x i64> zeroinitializer, <8 x i64> zeroinitializer, <32 x i32> <i32 0, i32 1, i32 2, i32 3, i32 4, i32 5, i32 6, i32 7, i32 8, i32 9, i32 10, i32 11, i32 12, i32 13, i32 14, i32 15, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison>
  %1 = bitcast <32 x i64> %shuffle.i.i4.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i192.i to <64 x float>
  %2 = tail call <64 x float> @llvm.aie2p.ACC2048.accfloat.add.conf(<64 x float> splat (float 0x7FF8000000000000), <64 x float> %1, i32 0)
  %3 = bitcast <64 x float> %2 to <32 x i64>
  %shuffle.i.i5.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i193.i = shufflevector <32 x i64> %3, <32 x i64> zeroinitializer, <16 x i32> <i32 0, i32 1, i32 2, i32 3, i32 4, i32 5, i32 6, i32 7, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison>
  %4 = bitcast <16 x i64> %shuffle.i.i5.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i193.i to <32 x float>
  %5 = shufflevector <32 x float> %4, <32 x float> zeroinitializer, <16 x i32> <i32 0, i32 1, i32 2, i32 3, i32 4, i32 5, i32 6, i32 7, i32 8, i32 9, i32 10, i32 11, i32 12, i32 13, i32 14, i32 15>
  %6 = tail call <16 x bfloat> @llvm.aie2p.v16accfloat.to.v16bf16(<16 x float> %5)
  %.cast.i.i.i.i.i.i.i.i.i195.i = bitcast <16 x bfloat> %6 to <8 x i32>
  %shuffle.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i196.i = shufflevector <8 x i32> %.cast.i.i.i.i.i.i.i.i.i195.i, <8 x i32> zeroinitializer, <16 x i32> <i32 0, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison>
  %7 = bitcast <16 x i32> %shuffle.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i196.i to <32 x bfloat>
  %8 = tail call <64 x float> @llvm.aie2p.ACC2048.accfloat.add.conf(<64 x float> splat (float 1.000000e+00), <64 x float> zeroinitializer, i32 0)
  %9 = bitcast <64 x float> %8 to <32 x i64>
  %shuffle.i.i5.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i250.i = shufflevector <32 x i64> %9, <32 x i64> zeroinitializer, <16 x i32> <i32 0, i32 1, i32 2, i32 3, i32 4, i32 5, i32 6, i32 7, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison>
  %10 = bitcast <16 x i64> %shuffle.i.i5.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i250.i to <32 x i32>
  %shuffle.i.i.i.i.i6.i.i.i.i.i.i.i.i.i.i.i.i.i251.i = shufflevector <32 x i32> %10, <32 x i32> zeroinitializer, <16 x i32> <i32 0, i32 1, i32 2, i32 3, i32 4, i32 5, i32 6, i32 7, i32 8, i32 9, i32 10, i32 11, i32 12, i32 13, i32 14, i32 15>
  %11 = bitcast <16 x i32> %shuffle.i.i.i.i.i6.i.i.i.i.i.i.i.i.i.i.i.i.i251.i to <8 x i64>
  %shuffle.i.i.i.i.i.i3.i.i.i.i.i.i.i.i.i.i.i.i256.i = shufflevector <8 x i64> %11, <8 x i64> zeroinitializer, <32 x i32> <i32 0, i32 1, i32 2, i32 3, i32 4, i32 5, i32 6, i32 7, i32 8, i32 9, i32 10, i32 11, i32 12, i32 13, i32 14, i32 15, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison>
  %12 = bitcast <32 x i64> %shuffle.i.i.i.i.i.i3.i.i.i.i.i.i.i.i.i.i.i.i256.i to <64 x float>
  %13 = tail call <64 x float> @llvm.aie2p.ACC2048.accfloat.add.conf(<64 x float> %12, <64 x float> zeroinitializer, i32 0)
  %14 = bitcast <64 x float> %13 to <32 x i64>
  %shuffle.i.i5.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i258.i = shufflevector <32 x i64> %14, <32 x i64> zeroinitializer, <16 x i32> <i32 0, i32 1, i32 2, i32 3, i32 4, i32 5, i32 6, i32 7, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison>
  %15 = bitcast <16 x i64> %shuffle.i.i5.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i258.i to <32 x float>
  %16 = shufflevector <32 x float> %15, <32 x float> zeroinitializer, <16 x i32> <i32 0, i32 1, i32 2, i32 3, i32 4, i32 5, i32 6, i32 7, i32 8, i32 9, i32 10, i32 11, i32 12, i32 13, i32 14, i32 15>
  %17 = tail call <16 x bfloat> @llvm.aie2p.v16accfloat.to.v16bf16(<16 x float> %16)
  %.cast.i.i.i.i.i.i.i.i.i260.i = bitcast <16 x bfloat> %17 to <8 x i32>
  %shuffle.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i261.i = shufflevector <8 x i32> %.cast.i.i.i.i.i.i.i.i.i260.i, <8 x i32> zeroinitializer, <16 x i32> <i32 0, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison>
  %vecins.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i = shufflevector <32 x bfloat> %7, <32 x bfloat> zeroinitializer, <32 x i32> <i32 0, i32 33, i32 34, i32 35, i32 36, i32 37, i32 38, i32 39, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison, i32 poison>
  %18 = bitcast <32 x bfloat> %vecins.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i to <16 x i32>
  %shuffle11.i.i.i.i.i306.i = shufflevector <16 x i32> %shuffle.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i261.i, <16 x i32> %18, <16 x i32> <i32 16, i32 17, i32 18, i32 19, i32 20, i32 21, i32 22, i32 23, i32 0, i32 1, i32 2, i32 3, i32 poison, i32 poison, i32 poison, i32 poison>
  %19 = bitcast <16 x i32> %shuffle11.i.i.i.i.i306.i to <32 x i16>
  %20 = tail call <32 x i16> @llvm.aie2p.vsel16(<32 x i16> zeroinitializer, <32 x i16> %19, i32 0)
  %21 = bitcast <32 x i16> %20 to <32 x bfloat>
  %22 = bitcast <32 x bfloat> %21 to <16 x i32>
  %shuffle1.i.i.i.i.i.i.i2.i.i.i.i.i.i.i.i.i = shufflevector <16 x i32> %22, <16 x i32> zeroinitializer, <8 x i32> <i32 8, i32 9, i32 10, i32 11, i32 12, i32 13, i32 14, i32 15>
  store <8 x i32> %shuffle1.i.i.i.i.i.i.i2.i.i.i.i.i.i.i.i.i, ptr null, align 32
  br i1 %exitcond196.not, label %if.end45, label %for.body38.i, !llvm.loop !4

if.end45:                                         ; preds = %for.body38.i
  ret void
}

; Function Attrs: nocallback nofree nosync nounwind willreturn memory(inaccessiblemem: read)
declare <64 x float> @llvm.aie2p.ACC2048.accfloat.add.conf(<64 x float>, <64 x float>, i32) #0

; Function Attrs: nocallback nofree nosync nounwind willreturn memory(inaccessiblemem: read)
declare <16 x bfloat> @llvm.aie2p.v16accfloat.to.v16bf16(<16 x float>) #0

; Function Attrs: nocallback nofree nosync nounwind willreturn memory(none)
declare <32 x i16> @llvm.aie2p.vsel16(<32 x i16>, <32 x i16>, i32) #1

attributes #0 = { nocallback nofree nosync nounwind willreturn memory(inaccessiblemem: read) }
attributes #1 = { nocallback nofree nosync nounwind willreturn memory(none) }

!0 = distinct !{!0, !1, !2, !3}
!1 = !{!"llvm.loop.mustprogress"}
!2 = !{!"llvm.loop.itercount.range", i64 4}
!3 = !{!"llvm.loop.hint.aie-premisched-subtree-pressure", i64 1}
!4 = distinct !{!4, !1, !2}
