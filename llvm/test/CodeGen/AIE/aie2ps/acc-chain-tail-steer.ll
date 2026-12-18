; This file is licensed under the Apache License v2.0 with LLVM Exceptions.
; See https://llvm.org/LICENSE.txt for license information.
; SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
;
; RUN: llc -mtriple=aie2ps -O2 %s -o - | FileCheck %s
; RUN: llc -mtriple=aie2ps -O2 -aie2ps-acc-tail-steer=false %s -o - | FileCheck %s --check-prefix=NOSTEER
;
; A 2 x 4 int8 matmul block (eight 2048-bit accumulators, every dm register) with a software-pipelined K loop
; inside a loop over blocks. The last MAC of each chain feeds only the stores of C. Without the steering, the
; allocator gives one such tail the register of a chain whose epilogue MACs are not allocated yet; that chain
; then finds its register taken and one accumulator goes through the stack around the write-back.
;
; CHECK-LABEL: mm_i8_2x4:
; CHECK-NOT:   vst{{.*}}bm{{.*}}[sp
; CHECK:       ret lr
; NOSTEER-LABEL: mm_i8_2x4:
; NOSTEER:     vst{{.*}}bm{{.*}}[sp
target datalayout = "e-m:e-p:20:32-i1:8:32-i8:8:32-i16:16:32-i32:32:32-f32:32:32-i64:32-f64:32-a:0:32-n32"
target triple = "aie2ps-none-unknown-elf"

; Function Attrs: mustprogress nofree noinline norecurse nosync nounwind memory(argmem: readwrite, inaccessiblemem: readwrite)
define dso_local void @mm_i8_2x4(ptr noalias readonly captures(none) %a, ptr noalias readonly captures(none) %b, ptr noalias writeonly captures(none) %c) local_unnamed_addr #0 {
entry:
  tail call void @llvm.experimental.noalias.scope.decl(metadata !6)
  tail call void @llvm.experimental.noalias.scope.decl(metadata !9)
  tail call void @llvm.experimental.noalias.scope.decl(metadata !11)
  br label %for.cond1.preheader.i

for.cond1.preheader.i:                            ; preds = %for.cond.cleanup3.i, %entry
  %cmp.i = phi i1 [ true, %entry ], [ false, %for.cond.cleanup3.i ]
  %z.0254.i = phi i32 [ 0, %entry ], [ 2, %for.cond.cleanup3.i ]
  %mul5.i = mul nuw nsw i32 %z.0254.i, 1536
  %idx.ext.i = trunc nuw nsw i32 %mul5.i to i20
  %add.ptr.i = getelementptr inbounds nuw i8, ptr %a, i20 %idx.ext.i
  %add.ptr6.i = getelementptr inbounds nuw i8, ptr %add.ptr.i, i20 1536
  %0 = load <64 x i8>, ptr %add.ptr.i, align 64, !tbaa !13, !alias.scope !6, !noalias !14
  %1 = load <64 x i8>, ptr %add.ptr6.i, align 64, !tbaa !13, !alias.scope !6, !noalias !21
  %2 = shl nuw nsw i32 %z.0254.i, 9
  br label %for.body4.i

for.cond.cleanup3.i:                              ; preds = %for.cond.cleanup22.i
  br i1 %cmp.i, label %for.cond1.preheader.i, label %_ZL14mm_i8_2x4_implILj32ELj192ELj64ELb0EEvPKaS1_Pi.exit, !llvm.loop !28

for.body4.i:                                      ; preds = %for.cond.cleanup22.i, %for.cond1.preheader.i
  %cmp2.i = phi i1 [ true, %for.cond1.preheader.i ], [ false, %for.cond.cleanup22.i ]
  %j.0253.i = phi i32 [ 0, %for.cond1.preheader.i ], [ 256, %for.cond.cleanup22.i ]
  %idx.ext8.i = trunc nuw nsw i32 %j.0253.i to i20
  %add.ptr9.i = getelementptr inbounds nuw i8, ptr %b, i20 %idx.ext8.i
  %3 = load <64 x i8>, ptr %add.ptr9.i, align 64, !tbaa !13, !alias.scope !9, !noalias !30
  %add.ptr10.i = getelementptr inbounds nuw i8, ptr %add.ptr9.i, i20 64
  %4 = load <64 x i8>, ptr %add.ptr10.i, align 64, !tbaa !13, !alias.scope !9, !noalias !37
  %add.ptr11.i = getelementptr inbounds nuw i8, ptr %add.ptr9.i, i20 128
  %5 = load <64 x i8>, ptr %add.ptr11.i, align 64, !tbaa !13, !alias.scope !9, !noalias !44
  %add.ptr12.i = getelementptr inbounds nuw i8, ptr %add.ptr9.i, i20 192
  %6 = load <64 x i8>, ptr %add.ptr12.i, align 64, !tbaa !13, !alias.scope !9, !noalias !51
  %7 = tail call noundef <64 x i32> @llvm.aie2ps.I512.I512.ACC2048.mul.conf(<64 x i8> %0, <64 x i8> %3, i32 768)
  %8 = tail call noundef <64 x i32> @llvm.aie2ps.I512.I512.ACC2048.mul.conf(<64 x i8> %0, <64 x i8> %4, i32 768)
  %9 = tail call noundef <64 x i32> @llvm.aie2ps.I512.I512.ACC2048.mul.conf(<64 x i8> %0, <64 x i8> %5, i32 768)
  %10 = tail call noundef <64 x i32> @llvm.aie2ps.I512.I512.ACC2048.mul.conf(<64 x i8> %0, <64 x i8> %6, i32 768)
  %11 = tail call noundef <64 x i32> @llvm.aie2ps.I512.I512.ACC2048.mul.conf(<64 x i8> %1, <64 x i8> %3, i32 768)
  %12 = tail call noundef <64 x i32> @llvm.aie2ps.I512.I512.ACC2048.mul.conf(<64 x i8> %1, <64 x i8> %4, i32 768)
  %13 = tail call noundef <64 x i32> @llvm.aie2ps.I512.I512.ACC2048.mul.conf(<64 x i8> %1, <64 x i8> %5, i32 768)
  %14 = tail call noundef <64 x i32> @llvm.aie2ps.I512.I512.ACC2048.mul.conf(<64 x i8> %1, <64 x i8> %6, i32 768)
  br label %for.body23.i

for.cond.cleanup22.i:                             ; preds = %for.body23.i
  %c13.sroa.0.0.i = bitcast <64 x i32> %28 to <32 x i64>
  %c12.sroa.0.0.i = bitcast <64 x i32> %27 to <32 x i64>
  %c11.sroa.0.0.i = bitcast <64 x i32> %26 to <32 x i64>
  %c10.sroa.0.0.i = bitcast <64 x i32> %25 to <32 x i64>
  %c03.sroa.0.0.i = bitcast <64 x i32> %24 to <32 x i64>
  %c02.sroa.0.0.i = bitcast <64 x i32> %23 to <32 x i64>
  %c01.sroa.0.0.i = bitcast <64 x i32> %22 to <32 x i64>
  %c00.sroa.0.0.i = bitcast <64 x i32> %21 to <32 x i64>
  %mul35.i = or disjoint i32 %j.0253.i, %2
  %idx.ext36.i = trunc nuw nsw i32 %mul35.i to i20
  %add.ptr37.i = getelementptr inbounds nuw i32, ptr %c, i20 %idx.ext36.i
  %add.ptr38.i = getelementptr inbounds nuw i8, ptr %add.ptr37.i, i20 2048
  %shuffle.i.i.i.i.i.i.i.i.i.i.i.i.i.i = shufflevector <32 x i64> %c00.sroa.0.0.i, <32 x i64> poison, <8 x i32> <i32 0, i32 1, i32 2, i32 3, i32 4, i32 5, i32 6, i32 7>
  %shuffle4.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i = shufflevector <32 x i64> %c00.sroa.0.0.i, <32 x i64> poison, <8 x i32> <i32 8, i32 9, i32 10, i32 11, i32 12, i32 13, i32 14, i32 15>
  %shuffle9.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i = shufflevector <32 x i64> %c00.sroa.0.0.i, <32 x i64> poison, <8 x i32> <i32 16, i32 17, i32 18, i32 19, i32 20, i32 21, i32 22, i32 23>
  %shuffle10.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i = shufflevector <32 x i64> %c00.sroa.0.0.i, <32 x i64> poison, <8 x i32> <i32 24, i32 25, i32 26, i32 27, i32 28, i32 29, i32 30, i32 31>
  store <8 x i64> %shuffle.i.i.i.i.i.i.i.i.i.i.i.i.i.i, ptr %add.ptr37.i, align 64, !tbaa !13, !alias.scope !11, !noalias !58
  %arrayidx.i.i.i.i.i.i.i.i.i.i.i = getelementptr inbounds nuw i8, ptr %add.ptr37.i, i20 64
  store <8 x i64> %shuffle4.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i, ptr %arrayidx.i.i.i.i.i.i.i.i.i.i.i, align 64, !tbaa !13, !alias.scope !11, !noalias !58
  %arrayidx.i.i2.i.i.i.i.i.i.i.i.i.i = getelementptr inbounds nuw i8, ptr %add.ptr37.i, i20 128
  store <8 x i64> %shuffle9.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i, ptr %arrayidx.i.i2.i.i.i.i.i.i.i.i.i.i, align 64, !tbaa !13, !alias.scope !11, !noalias !58
  %arrayidx.i.i2.i.i.i.i.i.i.i.i.i.i.i = getelementptr inbounds nuw i8, ptr %add.ptr37.i, i20 192
  store <8 x i64> %shuffle10.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i, ptr %arrayidx.i.i2.i.i.i.i.i.i.i.i.i.i.i, align 64, !tbaa !13, !alias.scope !11, !noalias !58
  %add.ptr40.i = getelementptr inbounds nuw i8, ptr %add.ptr37.i, i20 256
  %shuffle.i.i.i.i.i.i.i.i.i.i.i.i.i119.i = shufflevector <32 x i64> %c01.sroa.0.0.i, <32 x i64> poison, <8 x i32> <i32 0, i32 1, i32 2, i32 3, i32 4, i32 5, i32 6, i32 7>
  %shuffle4.i.i.i.i.i.i.i.i.i.i.i.i.i.i120.i = shufflevector <32 x i64> %c01.sroa.0.0.i, <32 x i64> poison, <8 x i32> <i32 8, i32 9, i32 10, i32 11, i32 12, i32 13, i32 14, i32 15>
  %shuffle9.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i122.i = shufflevector <32 x i64> %c01.sroa.0.0.i, <32 x i64> poison, <8 x i32> <i32 16, i32 17, i32 18, i32 19, i32 20, i32 21, i32 22, i32 23>
  %shuffle10.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i124.i = shufflevector <32 x i64> %c01.sroa.0.0.i, <32 x i64> poison, <8 x i32> <i32 24, i32 25, i32 26, i32 27, i32 28, i32 29, i32 30, i32 31>
  store <8 x i64> %shuffle.i.i.i.i.i.i.i.i.i.i.i.i.i119.i, ptr %add.ptr40.i, align 64, !tbaa !13, !alias.scope !11, !noalias !58
  %arrayidx.i.i.i.i.i.i.i.i.i.i127.i = getelementptr inbounds nuw i8, ptr %add.ptr37.i, i20 320
  store <8 x i64> %shuffle4.i.i.i.i.i.i.i.i.i.i.i.i.i.i120.i, ptr %arrayidx.i.i.i.i.i.i.i.i.i.i127.i, align 64, !tbaa !13, !alias.scope !11, !noalias !58
  %arrayidx.i.i2.i.i.i.i.i.i.i.i.i129.i = getelementptr inbounds nuw i8, ptr %add.ptr37.i, i20 384
  store <8 x i64> %shuffle9.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i122.i, ptr %arrayidx.i.i2.i.i.i.i.i.i.i.i.i129.i, align 64, !tbaa !13, !alias.scope !11, !noalias !58
  %arrayidx.i.i2.i.i.i.i.i.i.i.i.i.i131.i = getelementptr inbounds nuw i8, ptr %add.ptr37.i, i20 448
  store <8 x i64> %shuffle10.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i124.i, ptr %arrayidx.i.i2.i.i.i.i.i.i.i.i.i.i131.i, align 64, !tbaa !13, !alias.scope !11, !noalias !58
  %add.ptr43.i = getelementptr inbounds nuw i8, ptr %add.ptr37.i, i20 512
  %shuffle.i.i.i.i.i.i.i.i.i.i.i.i.i132.i = shufflevector <32 x i64> %c02.sroa.0.0.i, <32 x i64> poison, <8 x i32> <i32 0, i32 1, i32 2, i32 3, i32 4, i32 5, i32 6, i32 7>
  %shuffle4.i.i.i.i.i.i.i.i.i.i.i.i.i.i133.i = shufflevector <32 x i64> %c02.sroa.0.0.i, <32 x i64> poison, <8 x i32> <i32 8, i32 9, i32 10, i32 11, i32 12, i32 13, i32 14, i32 15>
  %shuffle9.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i135.i = shufflevector <32 x i64> %c02.sroa.0.0.i, <32 x i64> poison, <8 x i32> <i32 16, i32 17, i32 18, i32 19, i32 20, i32 21, i32 22, i32 23>
  %shuffle10.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i137.i = shufflevector <32 x i64> %c02.sroa.0.0.i, <32 x i64> poison, <8 x i32> <i32 24, i32 25, i32 26, i32 27, i32 28, i32 29, i32 30, i32 31>
  store <8 x i64> %shuffle.i.i.i.i.i.i.i.i.i.i.i.i.i132.i, ptr %add.ptr43.i, align 64, !tbaa !13, !alias.scope !11, !noalias !58
  %arrayidx.i.i.i.i.i.i.i.i.i.i140.i = getelementptr inbounds nuw i8, ptr %add.ptr37.i, i20 576
  store <8 x i64> %shuffle4.i.i.i.i.i.i.i.i.i.i.i.i.i.i133.i, ptr %arrayidx.i.i.i.i.i.i.i.i.i.i140.i, align 64, !tbaa !13, !alias.scope !11, !noalias !58
  %arrayidx.i.i2.i.i.i.i.i.i.i.i.i142.i = getelementptr inbounds nuw i8, ptr %add.ptr37.i, i20 640
  store <8 x i64> %shuffle9.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i135.i, ptr %arrayidx.i.i2.i.i.i.i.i.i.i.i.i142.i, align 64, !tbaa !13, !alias.scope !11, !noalias !58
  %arrayidx.i.i2.i.i.i.i.i.i.i.i.i.i144.i = getelementptr inbounds nuw i8, ptr %add.ptr37.i, i20 704
  store <8 x i64> %shuffle10.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i137.i, ptr %arrayidx.i.i2.i.i.i.i.i.i.i.i.i.i144.i, align 64, !tbaa !13, !alias.scope !11, !noalias !58
  %add.ptr46.i = getelementptr inbounds nuw i8, ptr %add.ptr37.i, i20 768
  %shuffle.i.i.i.i.i.i.i.i.i.i.i.i.i145.i = shufflevector <32 x i64> %c03.sroa.0.0.i, <32 x i64> poison, <8 x i32> <i32 0, i32 1, i32 2, i32 3, i32 4, i32 5, i32 6, i32 7>
  %shuffle4.i.i.i.i.i.i.i.i.i.i.i.i.i.i146.i = shufflevector <32 x i64> %c03.sroa.0.0.i, <32 x i64> poison, <8 x i32> <i32 8, i32 9, i32 10, i32 11, i32 12, i32 13, i32 14, i32 15>
  %shuffle9.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i148.i = shufflevector <32 x i64> %c03.sroa.0.0.i, <32 x i64> poison, <8 x i32> <i32 16, i32 17, i32 18, i32 19, i32 20, i32 21, i32 22, i32 23>
  %shuffle10.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i150.i = shufflevector <32 x i64> %c03.sroa.0.0.i, <32 x i64> poison, <8 x i32> <i32 24, i32 25, i32 26, i32 27, i32 28, i32 29, i32 30, i32 31>
  store <8 x i64> %shuffle.i.i.i.i.i.i.i.i.i.i.i.i.i145.i, ptr %add.ptr46.i, align 64, !tbaa !13, !alias.scope !11, !noalias !58
  %arrayidx.i.i.i.i.i.i.i.i.i.i153.i = getelementptr inbounds nuw i8, ptr %add.ptr37.i, i20 832
  store <8 x i64> %shuffle4.i.i.i.i.i.i.i.i.i.i.i.i.i.i146.i, ptr %arrayidx.i.i.i.i.i.i.i.i.i.i153.i, align 64, !tbaa !13, !alias.scope !11, !noalias !58
  %arrayidx.i.i2.i.i.i.i.i.i.i.i.i155.i = getelementptr inbounds nuw i8, ptr %add.ptr37.i, i20 896
  store <8 x i64> %shuffle9.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i148.i, ptr %arrayidx.i.i2.i.i.i.i.i.i.i.i.i155.i, align 64, !tbaa !13, !alias.scope !11, !noalias !58
  %arrayidx.i.i2.i.i.i.i.i.i.i.i.i.i157.i = getelementptr inbounds nuw i8, ptr %add.ptr37.i, i20 960
  store <8 x i64> %shuffle10.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i150.i, ptr %arrayidx.i.i2.i.i.i.i.i.i.i.i.i.i157.i, align 64, !tbaa !13, !alias.scope !11, !noalias !58
  %shuffle.i.i.i.i.i.i.i.i.i.i.i.i.i158.i = shufflevector <32 x i64> %c10.sroa.0.0.i, <32 x i64> poison, <8 x i32> <i32 0, i32 1, i32 2, i32 3, i32 4, i32 5, i32 6, i32 7>
  %shuffle4.i.i.i.i.i.i.i.i.i.i.i.i.i.i159.i = shufflevector <32 x i64> %c10.sroa.0.0.i, <32 x i64> poison, <8 x i32> <i32 8, i32 9, i32 10, i32 11, i32 12, i32 13, i32 14, i32 15>
  %shuffle9.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i161.i = shufflevector <32 x i64> %c10.sroa.0.0.i, <32 x i64> poison, <8 x i32> <i32 16, i32 17, i32 18, i32 19, i32 20, i32 21, i32 22, i32 23>
  %shuffle10.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i163.i = shufflevector <32 x i64> %c10.sroa.0.0.i, <32 x i64> poison, <8 x i32> <i32 24, i32 25, i32 26, i32 27, i32 28, i32 29, i32 30, i32 31>
  store <8 x i64> %shuffle.i.i.i.i.i.i.i.i.i.i.i.i.i158.i, ptr %add.ptr38.i, align 64, !tbaa !13, !alias.scope !11, !noalias !58
  %arrayidx.i.i.i.i.i.i.i.i.i.i166.i = getelementptr inbounds nuw i8, ptr %add.ptr37.i, i20 2112
  store <8 x i64> %shuffle4.i.i.i.i.i.i.i.i.i.i.i.i.i.i159.i, ptr %arrayidx.i.i.i.i.i.i.i.i.i.i166.i, align 64, !tbaa !13, !alias.scope !11, !noalias !58
  %arrayidx.i.i2.i.i.i.i.i.i.i.i.i168.i = getelementptr inbounds nuw i8, ptr %add.ptr37.i, i20 2176
  store <8 x i64> %shuffle9.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i161.i, ptr %arrayidx.i.i2.i.i.i.i.i.i.i.i.i168.i, align 64, !tbaa !13, !alias.scope !11, !noalias !58
  %arrayidx.i.i2.i.i.i.i.i.i.i.i.i.i170.i = getelementptr inbounds nuw i8, ptr %add.ptr37.i, i20 2240
  store <8 x i64> %shuffle10.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i163.i, ptr %arrayidx.i.i2.i.i.i.i.i.i.i.i.i.i170.i, align 64, !tbaa !13, !alias.scope !11, !noalias !58
  %add.ptr51.i = getelementptr inbounds nuw i8, ptr %add.ptr37.i, i20 2304
  %shuffle.i.i.i.i.i.i.i.i.i.i.i.i.i171.i = shufflevector <32 x i64> %c11.sroa.0.0.i, <32 x i64> poison, <8 x i32> <i32 0, i32 1, i32 2, i32 3, i32 4, i32 5, i32 6, i32 7>
  %shuffle4.i.i.i.i.i.i.i.i.i.i.i.i.i.i172.i = shufflevector <32 x i64> %c11.sroa.0.0.i, <32 x i64> poison, <8 x i32> <i32 8, i32 9, i32 10, i32 11, i32 12, i32 13, i32 14, i32 15>
  %shuffle9.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i174.i = shufflevector <32 x i64> %c11.sroa.0.0.i, <32 x i64> poison, <8 x i32> <i32 16, i32 17, i32 18, i32 19, i32 20, i32 21, i32 22, i32 23>
  %shuffle10.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i176.i = shufflevector <32 x i64> %c11.sroa.0.0.i, <32 x i64> poison, <8 x i32> <i32 24, i32 25, i32 26, i32 27, i32 28, i32 29, i32 30, i32 31>
  store <8 x i64> %shuffle.i.i.i.i.i.i.i.i.i.i.i.i.i171.i, ptr %add.ptr51.i, align 64, !tbaa !13, !alias.scope !11, !noalias !58
  %arrayidx.i.i.i.i.i.i.i.i.i.i179.i = getelementptr inbounds nuw i8, ptr %add.ptr37.i, i20 2368
  store <8 x i64> %shuffle4.i.i.i.i.i.i.i.i.i.i.i.i.i.i172.i, ptr %arrayidx.i.i.i.i.i.i.i.i.i.i179.i, align 64, !tbaa !13, !alias.scope !11, !noalias !58
  %arrayidx.i.i2.i.i.i.i.i.i.i.i.i181.i = getelementptr inbounds nuw i8, ptr %add.ptr37.i, i20 2432
  store <8 x i64> %shuffle9.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i174.i, ptr %arrayidx.i.i2.i.i.i.i.i.i.i.i.i181.i, align 64, !tbaa !13, !alias.scope !11, !noalias !58
  %arrayidx.i.i2.i.i.i.i.i.i.i.i.i.i183.i = getelementptr inbounds nuw i8, ptr %add.ptr37.i, i20 2496
  store <8 x i64> %shuffle10.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i176.i, ptr %arrayidx.i.i2.i.i.i.i.i.i.i.i.i.i183.i, align 64, !tbaa !13, !alias.scope !11, !noalias !58
  %add.ptr54.i = getelementptr inbounds nuw i8, ptr %add.ptr37.i, i20 2560
  %shuffle.i.i.i.i.i.i.i.i.i.i.i.i.i184.i = shufflevector <32 x i64> %c12.sroa.0.0.i, <32 x i64> poison, <8 x i32> <i32 0, i32 1, i32 2, i32 3, i32 4, i32 5, i32 6, i32 7>
  %shuffle4.i.i.i.i.i.i.i.i.i.i.i.i.i.i185.i = shufflevector <32 x i64> %c12.sroa.0.0.i, <32 x i64> poison, <8 x i32> <i32 8, i32 9, i32 10, i32 11, i32 12, i32 13, i32 14, i32 15>
  %shuffle9.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i187.i = shufflevector <32 x i64> %c12.sroa.0.0.i, <32 x i64> poison, <8 x i32> <i32 16, i32 17, i32 18, i32 19, i32 20, i32 21, i32 22, i32 23>
  %shuffle10.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i189.i = shufflevector <32 x i64> %c12.sroa.0.0.i, <32 x i64> poison, <8 x i32> <i32 24, i32 25, i32 26, i32 27, i32 28, i32 29, i32 30, i32 31>
  store <8 x i64> %shuffle.i.i.i.i.i.i.i.i.i.i.i.i.i184.i, ptr %add.ptr54.i, align 64, !tbaa !13, !alias.scope !11, !noalias !58
  %arrayidx.i.i.i.i.i.i.i.i.i.i192.i = getelementptr inbounds nuw i8, ptr %add.ptr37.i, i20 2624
  store <8 x i64> %shuffle4.i.i.i.i.i.i.i.i.i.i.i.i.i.i185.i, ptr %arrayidx.i.i.i.i.i.i.i.i.i.i192.i, align 64, !tbaa !13, !alias.scope !11, !noalias !58
  %arrayidx.i.i2.i.i.i.i.i.i.i.i.i194.i = getelementptr inbounds nuw i8, ptr %add.ptr37.i, i20 2688
  store <8 x i64> %shuffle9.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i187.i, ptr %arrayidx.i.i2.i.i.i.i.i.i.i.i.i194.i, align 64, !tbaa !13, !alias.scope !11, !noalias !58
  %arrayidx.i.i2.i.i.i.i.i.i.i.i.i.i196.i = getelementptr inbounds nuw i8, ptr %add.ptr37.i, i20 2752
  store <8 x i64> %shuffle10.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i189.i, ptr %arrayidx.i.i2.i.i.i.i.i.i.i.i.i.i196.i, align 64, !tbaa !13, !alias.scope !11, !noalias !58
  %add.ptr57.i = getelementptr inbounds nuw i8, ptr %add.ptr37.i, i20 2816
  %shuffle.i.i.i.i.i.i.i.i.i.i.i.i.i197.i = shufflevector <32 x i64> %c13.sroa.0.0.i, <32 x i64> poison, <8 x i32> <i32 0, i32 1, i32 2, i32 3, i32 4, i32 5, i32 6, i32 7>
  %shuffle4.i.i.i.i.i.i.i.i.i.i.i.i.i.i198.i = shufflevector <32 x i64> %c13.sroa.0.0.i, <32 x i64> poison, <8 x i32> <i32 8, i32 9, i32 10, i32 11, i32 12, i32 13, i32 14, i32 15>
  %shuffle9.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i200.i = shufflevector <32 x i64> %c13.sroa.0.0.i, <32 x i64> poison, <8 x i32> <i32 16, i32 17, i32 18, i32 19, i32 20, i32 21, i32 22, i32 23>
  %shuffle10.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i202.i = shufflevector <32 x i64> %c13.sroa.0.0.i, <32 x i64> poison, <8 x i32> <i32 24, i32 25, i32 26, i32 27, i32 28, i32 29, i32 30, i32 31>
  store <8 x i64> %shuffle.i.i.i.i.i.i.i.i.i.i.i.i.i197.i, ptr %add.ptr57.i, align 64, !tbaa !13, !alias.scope !11, !noalias !58
  %arrayidx.i.i.i.i.i.i.i.i.i.i205.i = getelementptr inbounds nuw i8, ptr %add.ptr37.i, i20 2880
  store <8 x i64> %shuffle4.i.i.i.i.i.i.i.i.i.i.i.i.i.i198.i, ptr %arrayidx.i.i.i.i.i.i.i.i.i.i205.i, align 64, !tbaa !13, !alias.scope !11, !noalias !58
  %arrayidx.i.i2.i.i.i.i.i.i.i.i.i207.i = getelementptr inbounds nuw i8, ptr %add.ptr37.i, i20 2944
  store <8 x i64> %shuffle9.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i200.i, ptr %arrayidx.i.i2.i.i.i.i.i.i.i.i.i207.i, align 64, !tbaa !13, !alias.scope !11, !noalias !58
  %arrayidx.i.i2.i.i.i.i.i.i.i.i.i.i209.i = getelementptr inbounds nuw i8, ptr %add.ptr37.i, i20 3008
  store <8 x i64> %shuffle10.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i.i202.i, ptr %arrayidx.i.i2.i.i.i.i.i.i.i.i.i.i209.i, align 64, !tbaa !13, !alias.scope !11, !noalias !58
  br i1 %cmp2.i, label %for.body4.i, label %for.cond.cleanup3.i, !llvm.loop !59

for.body23.i:                                     ; preds = %for.body23.i, %for.body4.i
  %k.0252.i = phi i32 [ 1, %for.body4.i ], [ %inc.i, %for.body23.i ]
  %c00.sroa.0.0.in251.i = phi <64 x i32> [ %7, %for.body4.i ], [ %21, %for.body23.i ]
  %c01.sroa.0.0.in250.i = phi <64 x i32> [ %8, %for.body4.i ], [ %22, %for.body23.i ]
  %c02.sroa.0.0.in249.i = phi <64 x i32> [ %9, %for.body4.i ], [ %23, %for.body23.i ]
  %c03.sroa.0.0.in248.i = phi <64 x i32> [ %10, %for.body4.i ], [ %24, %for.body23.i ]
  %c10.sroa.0.0.in247.i = phi <64 x i32> [ %11, %for.body4.i ], [ %25, %for.body23.i ]
  %c11.sroa.0.0.in246.i = phi <64 x i32> [ %12, %for.body4.i ], [ %26, %for.body23.i ]
  %c12.sroa.0.0.in245.i = phi <64 x i32> [ %13, %for.body4.i ], [ %27, %for.body23.i ]
  %c13.sroa.0.0.in244.i = phi <64 x i32> [ %14, %for.body4.i ], [ %28, %for.body23.i ]
  %mul24.i = shl nuw nsw i32 %k.0252.i, 6
  %idx.ext25.i = trunc nuw nsw i32 %mul24.i to i20
  %add.ptr26.i = getelementptr inbounds nuw i8, ptr %add.ptr.i, i20 %idx.ext25.i
  %add.ptr29.i = getelementptr inbounds nuw i8, ptr %add.ptr6.i, i20 %idx.ext25.i
  %mul31.i = shl nuw nsw i32 %k.0252.i, 9
  %idx.ext32.i = trunc nuw nsw i32 %mul31.i to i20
  %add.ptr33.i = getelementptr inbounds nuw i8, ptr %add.ptr9.i, i20 %idx.ext32.i
  tail call void @llvm.experimental.noalias.scope.decl(metadata !60)
  tail call void @llvm.experimental.noalias.scope.decl(metadata !63)
  tail call void @llvm.experimental.noalias.scope.decl(metadata !65)
  %15 = load <32 x i16>, ptr %add.ptr26.i, align 64, !tbaa !13, !alias.scope !67, !noalias !68
  %16 = load <32 x i16>, ptr %add.ptr29.i, align 64, !tbaa !13, !alias.scope !75, !noalias !76
  %17 = load <32 x i16>, ptr %add.ptr33.i, align 64, !tbaa !13, !alias.scope !83, !noalias !84
  %add.ptr.i.i = getelementptr inbounds nuw i8, ptr %add.ptr33.i, i20 64
  %18 = load <32 x i16>, ptr %add.ptr.i.i, align 64, !tbaa !13, !alias.scope !83, !noalias !91
  %add.ptr1.i.i = getelementptr inbounds nuw i8, ptr %add.ptr33.i, i20 128
  %19 = load <32 x i16>, ptr %add.ptr1.i.i, align 64, !tbaa !13, !alias.scope !83, !noalias !98
  %add.ptr2.i.i = getelementptr inbounds nuw i8, ptr %add.ptr33.i, i20 192
  %20 = load <32 x i16>, ptr %add.ptr2.i.i, align 64, !tbaa !13, !alias.scope !83, !noalias !105
  %21 = tail call noundef <64 x i32> @llvm.aie2ps.I512.I512.ACC2048.mac.conf(<32 x i16> %15, <32 x i16> %17, <64 x i32> %c00.sroa.0.0.in251.i, i32 768)
  %22 = tail call noundef <64 x i32> @llvm.aie2ps.I512.I512.ACC2048.mac.conf(<32 x i16> %15, <32 x i16> %18, <64 x i32> %c01.sroa.0.0.in250.i, i32 768)
  %23 = tail call noundef <64 x i32> @llvm.aie2ps.I512.I512.ACC2048.mac.conf(<32 x i16> %15, <32 x i16> %19, <64 x i32> %c02.sroa.0.0.in249.i, i32 768)
  %24 = tail call noundef <64 x i32> @llvm.aie2ps.I512.I512.ACC2048.mac.conf(<32 x i16> %15, <32 x i16> %20, <64 x i32> %c03.sroa.0.0.in248.i, i32 768)
  %25 = tail call noundef <64 x i32> @llvm.aie2ps.I512.I512.ACC2048.mac.conf(<32 x i16> %16, <32 x i16> %17, <64 x i32> %c10.sroa.0.0.in247.i, i32 768)
  %26 = tail call noundef <64 x i32> @llvm.aie2ps.I512.I512.ACC2048.mac.conf(<32 x i16> %16, <32 x i16> %18, <64 x i32> %c11.sroa.0.0.in246.i, i32 768)
  %27 = tail call noundef <64 x i32> @llvm.aie2ps.I512.I512.ACC2048.mac.conf(<32 x i16> %16, <32 x i16> %19, <64 x i32> %c12.sroa.0.0.in245.i, i32 768)
  %28 = tail call noundef <64 x i32> @llvm.aie2ps.I512.I512.ACC2048.mac.conf(<32 x i16> %16, <32 x i16> %20, <64 x i32> %c13.sroa.0.0.in244.i, i32 768)
  %inc.i = add nuw nsw i32 %k.0252.i, 1
  %exitcond.not.i = icmp eq i32 %inc.i, 24
  br i1 %exitcond.not.i, label %for.cond.cleanup22.i, label %for.body23.i, !llvm.loop !112

_ZL14mm_i8_2x4_implILj32ELj192ELj64ELb0EEvPKaS1_Pi.exit: ; preds = %for.cond.cleanup3.i
  ret void
}

; Function Attrs: nocallback nofree nosync nounwind willreturn memory(none)
declare <64 x i32> @llvm.aie2ps.I512.I512.ACC2048.mul.conf(<64 x i8>, <64 x i8>, i32) #1

; Function Attrs: nocallback nofree nosync nounwind willreturn memory(none)
declare <64 x i32> @llvm.aie2ps.I512.I512.ACC2048.mac.conf(<32 x i16>, <32 x i16>, <64 x i32>, i32) #1

; Function Attrs: nocallback nofree nosync nounwind willreturn memory(inaccessiblemem: readwrite)
declare void @llvm.experimental.noalias.scope.decl(metadata) #2

attributes #0 = { mustprogress nofree noinline norecurse nosync nounwind memory(argmem: readwrite, inaccessiblemem: readwrite) "no-builtin-memcpy" "no-builtin-memmove" "no-builtin-memset" "no-trapping-math"="true" "stack-protector-buffer-size"="8" }
attributes #1 = { nocallback nofree nosync nounwind willreturn memory(none) }
attributes #2 = { nocallback nofree nosync nounwind willreturn memory(inaccessiblemem: readwrite) }

!llvm.module.flags = !{!0}
!llvm.ident = !{!1}
!llvm.errno.tbaa = !{!2}

!0 = !{i32 1, !"wchar_size", i32 4}
!1 = !{!"clang version 22.0.0git (https://github.com/Xilinx/llvm-aie.git f09f544d0130215320e353682b2ac62f7ff8226a)"}
!2 = !{!3, !3, i64 0}
!3 = !{!"int", !4, i64 0}
!4 = !{!"omnipotent char", !5, i64 0}
!5 = !{!"Simple C++ TBAA"}
!6 = !{!7}
!7 = distinct !{!7, !8, !"_ZL14mm_i8_2x4_implILj32ELj192ELj64ELb0EEvPKaS1_Pi: %pA"}
!8 = distinct !{!8, !"_ZL14mm_i8_2x4_implILj32ELj192ELj64ELb0EEvPKaS1_Pi"}
!9 = !{!10}
!10 = distinct !{!10, !8, !"_ZL14mm_i8_2x4_implILj32ELj192ELj64ELb0EEvPKaS1_Pi: %pB"}
!11 = !{!12}
!12 = distinct !{!12, !8, !"_ZL14mm_i8_2x4_implILj32ELj192ELj64ELb0EEvPKaS1_Pi: %pC"}
!13 = !{!4, !4, i64 0}
!14 = !{!15, !17, !19, !10, !12}
!15 = distinct !{!15, !16, !"_ZN3aie6detail18load_vector_helperIaLj64EL15aie_dm_resource0EE3runEPKa: %agg.result"}
!16 = distinct !{!16, !"_ZN3aie6detail18load_vector_helperIaLj64EL15aie_dm_resource0EE3runEPKa"}
!17 = distinct !{!17, !18, !"_ZN3aie6detail11load_vectorILj64EL15aie_dm_resource0EaEEDaPKT1_: %agg.result"}
!18 = distinct !{!18, !"_ZN3aie6detail11load_vectorILj64EL15aie_dm_resource0EaEEDaPKT1_"}
!19 = distinct !{!19, !20, !"_ZN3aie6load_vILj64EL15aie_dm_resource0ETkNS_21DecoratedElemBaseTypeEaEENS_6vectorIN22aie_dm_resource_removeIT1_E4typeEXT_EEEPKS4_: %agg.result"}
!20 = distinct !{!20, !"_ZN3aie6load_vILj64EL15aie_dm_resource0ETkNS_21DecoratedElemBaseTypeEaEENS_6vectorIN22aie_dm_resource_removeIT1_E4typeEXT_EEEPKS4_"}
!21 = !{!22, !24, !26, !10, !12}
!22 = distinct !{!22, !23, !"_ZN3aie6detail18load_vector_helperIaLj64EL15aie_dm_resource0EE3runEPKa: %agg.result"}
!23 = distinct !{!23, !"_ZN3aie6detail18load_vector_helperIaLj64EL15aie_dm_resource0EE3runEPKa"}
!24 = distinct !{!24, !25, !"_ZN3aie6detail11load_vectorILj64EL15aie_dm_resource0EaEEDaPKT1_: %agg.result"}
!25 = distinct !{!25, !"_ZN3aie6detail11load_vectorILj64EL15aie_dm_resource0EaEEDaPKT1_"}
!26 = distinct !{!26, !27, !"_ZN3aie6load_vILj64EL15aie_dm_resource0ETkNS_21DecoratedElemBaseTypeEaEENS_6vectorIN22aie_dm_resource_removeIT1_E4typeEXT_EEEPKS4_: %agg.result"}
!27 = distinct !{!27, !"_ZN3aie6load_vILj64EL15aie_dm_resource0ETkNS_21DecoratedElemBaseTypeEaEENS_6vectorIN22aie_dm_resource_removeIT1_E4typeEXT_EEEPKS4_"}
!28 = distinct !{!28, !29}
!29 = !{!"llvm.loop.mustprogress"}
!30 = !{!31, !33, !35, !7, !12}
!31 = distinct !{!31, !32, !"_ZN3aie6detail18load_vector_helperIaLj64EL15aie_dm_resource0EE3runEPKa: %agg.result"}
!32 = distinct !{!32, !"_ZN3aie6detail18load_vector_helperIaLj64EL15aie_dm_resource0EE3runEPKa"}
!33 = distinct !{!33, !34, !"_ZN3aie6detail11load_vectorILj64EL15aie_dm_resource0EaEEDaPKT1_: %agg.result"}
!34 = distinct !{!34, !"_ZN3aie6detail11load_vectorILj64EL15aie_dm_resource0EaEEDaPKT1_"}
!35 = distinct !{!35, !36, !"_ZN3aie6load_vILj64EL15aie_dm_resource0ETkNS_21DecoratedElemBaseTypeEaEENS_6vectorIN22aie_dm_resource_removeIT1_E4typeEXT_EEEPKS4_: %agg.result"}
!36 = distinct !{!36, !"_ZN3aie6load_vILj64EL15aie_dm_resource0ETkNS_21DecoratedElemBaseTypeEaEENS_6vectorIN22aie_dm_resource_removeIT1_E4typeEXT_EEEPKS4_"}
!37 = !{!38, !40, !42, !7, !12}
!38 = distinct !{!38, !39, !"_ZN3aie6detail18load_vector_helperIaLj64EL15aie_dm_resource0EE3runEPKa: %agg.result"}
!39 = distinct !{!39, !"_ZN3aie6detail18load_vector_helperIaLj64EL15aie_dm_resource0EE3runEPKa"}
!40 = distinct !{!40, !41, !"_ZN3aie6detail11load_vectorILj64EL15aie_dm_resource0EaEEDaPKT1_: %agg.result"}
!41 = distinct !{!41, !"_ZN3aie6detail11load_vectorILj64EL15aie_dm_resource0EaEEDaPKT1_"}
!42 = distinct !{!42, !43, !"_ZN3aie6load_vILj64EL15aie_dm_resource0ETkNS_21DecoratedElemBaseTypeEaEENS_6vectorIN22aie_dm_resource_removeIT1_E4typeEXT_EEEPKS4_: %agg.result"}
!43 = distinct !{!43, !"_ZN3aie6load_vILj64EL15aie_dm_resource0ETkNS_21DecoratedElemBaseTypeEaEENS_6vectorIN22aie_dm_resource_removeIT1_E4typeEXT_EEEPKS4_"}
!44 = !{!45, !47, !49, !7, !12}
!45 = distinct !{!45, !46, !"_ZN3aie6detail18load_vector_helperIaLj64EL15aie_dm_resource0EE3runEPKa: %agg.result"}
!46 = distinct !{!46, !"_ZN3aie6detail18load_vector_helperIaLj64EL15aie_dm_resource0EE3runEPKa"}
!47 = distinct !{!47, !48, !"_ZN3aie6detail11load_vectorILj64EL15aie_dm_resource0EaEEDaPKT1_: %agg.result"}
!48 = distinct !{!48, !"_ZN3aie6detail11load_vectorILj64EL15aie_dm_resource0EaEEDaPKT1_"}
!49 = distinct !{!49, !50, !"_ZN3aie6load_vILj64EL15aie_dm_resource0ETkNS_21DecoratedElemBaseTypeEaEENS_6vectorIN22aie_dm_resource_removeIT1_E4typeEXT_EEEPKS4_: %agg.result"}
!50 = distinct !{!50, !"_ZN3aie6load_vILj64EL15aie_dm_resource0ETkNS_21DecoratedElemBaseTypeEaEENS_6vectorIN22aie_dm_resource_removeIT1_E4typeEXT_EEEPKS4_"}
!51 = !{!52, !54, !56, !7, !12}
!52 = distinct !{!52, !53, !"_ZN3aie6detail18load_vector_helperIaLj64EL15aie_dm_resource0EE3runEPKa: %agg.result"}
!53 = distinct !{!53, !"_ZN3aie6detail18load_vector_helperIaLj64EL15aie_dm_resource0EE3runEPKa"}
!54 = distinct !{!54, !55, !"_ZN3aie6detail11load_vectorILj64EL15aie_dm_resource0EaEEDaPKT1_: %agg.result"}
!55 = distinct !{!55, !"_ZN3aie6detail11load_vectorILj64EL15aie_dm_resource0EaEEDaPKT1_"}
!56 = distinct !{!56, !57, !"_ZN3aie6load_vILj64EL15aie_dm_resource0ETkNS_21DecoratedElemBaseTypeEaEENS_6vectorIN22aie_dm_resource_removeIT1_E4typeEXT_EEEPKS4_: %agg.result"}
!57 = distinct !{!57, !"_ZN3aie6load_vILj64EL15aie_dm_resource0ETkNS_21DecoratedElemBaseTypeEaEENS_6vectorIN22aie_dm_resource_removeIT1_E4typeEXT_EEEPKS4_"}
!58 = !{!7, !10}
!59 = distinct !{!59, !29}
!60 = !{!61}
!61 = distinct !{!61, !62, !"_ZL14mm_i8_2x4_stepPKaS0_S0_RN3aie4mmulILj8ELj8ELj8Eaa7accautoLNS1_15accum_ownershipE0EEES6_S6_S6_S6_S6_S6_S6_: %pa0"}
!62 = distinct !{!62, !"_ZL14mm_i8_2x4_stepPKaS0_S0_RN3aie4mmulILj8ELj8ELj8Eaa7accautoLNS1_15accum_ownershipE0EEES6_S6_S6_S6_S6_S6_S6_"}
!63 = !{!64}
!64 = distinct !{!64, !62, !"_ZL14mm_i8_2x4_stepPKaS0_S0_RN3aie4mmulILj8ELj8ELj8Eaa7accautoLNS1_15accum_ownershipE0EEES6_S6_S6_S6_S6_S6_S6_: %pa1"}
!65 = !{!66}
!66 = distinct !{!66, !62, !"_ZL14mm_i8_2x4_stepPKaS0_S0_RN3aie4mmulILj8ELj8ELj8Eaa7accautoLNS1_15accum_ownershipE0EEES6_S6_S6_S6_S6_S6_S6_: %bk"}
!67 = !{!61, !7}
!68 = !{!69, !71, !73, !64, !66, !10, !12}
!69 = distinct !{!69, !70, !"_ZN3aie6detail18load_vector_helperIaLj64EL15aie_dm_resource0EE3runEPKa: %agg.result"}
!70 = distinct !{!70, !"_ZN3aie6detail18load_vector_helperIaLj64EL15aie_dm_resource0EE3runEPKa"}
!71 = distinct !{!71, !72, !"_ZN3aie6detail11load_vectorILj64EL15aie_dm_resource0EaEEDaPKT1_: %agg.result"}
!72 = distinct !{!72, !"_ZN3aie6detail11load_vectorILj64EL15aie_dm_resource0EaEEDaPKT1_"}
!73 = distinct !{!73, !74, !"_ZN3aie6load_vILj64EL15aie_dm_resource0ETkNS_21DecoratedElemBaseTypeEaEENS_6vectorIN22aie_dm_resource_removeIT1_E4typeEXT_EEEPKS4_: %agg.result"}
!74 = distinct !{!74, !"_ZN3aie6load_vILj64EL15aie_dm_resource0ETkNS_21DecoratedElemBaseTypeEaEENS_6vectorIN22aie_dm_resource_removeIT1_E4typeEXT_EEEPKS4_"}
!75 = !{!64, !7}
!76 = !{!77, !79, !81, !61, !66, !10, !12}
!77 = distinct !{!77, !78, !"_ZN3aie6detail18load_vector_helperIaLj64EL15aie_dm_resource0EE3runEPKa: %agg.result"}
!78 = distinct !{!78, !"_ZN3aie6detail18load_vector_helperIaLj64EL15aie_dm_resource0EE3runEPKa"}
!79 = distinct !{!79, !80, !"_ZN3aie6detail11load_vectorILj64EL15aie_dm_resource0EaEEDaPKT1_: %agg.result"}
!80 = distinct !{!80, !"_ZN3aie6detail11load_vectorILj64EL15aie_dm_resource0EaEEDaPKT1_"}
!81 = distinct !{!81, !82, !"_ZN3aie6load_vILj64EL15aie_dm_resource0ETkNS_21DecoratedElemBaseTypeEaEENS_6vectorIN22aie_dm_resource_removeIT1_E4typeEXT_EEEPKS4_: %agg.result"}
!82 = distinct !{!82, !"_ZN3aie6load_vILj64EL15aie_dm_resource0ETkNS_21DecoratedElemBaseTypeEaEENS_6vectorIN22aie_dm_resource_removeIT1_E4typeEXT_EEEPKS4_"}
!83 = !{!66, !10}
!84 = !{!85, !87, !89, !61, !64, !7, !12}
!85 = distinct !{!85, !86, !"_ZN3aie6detail18load_vector_helperIaLj64EL15aie_dm_resource0EE3runEPKa: %agg.result"}
!86 = distinct !{!86, !"_ZN3aie6detail18load_vector_helperIaLj64EL15aie_dm_resource0EE3runEPKa"}
!87 = distinct !{!87, !88, !"_ZN3aie6detail11load_vectorILj64EL15aie_dm_resource0EaEEDaPKT1_: %agg.result"}
!88 = distinct !{!88, !"_ZN3aie6detail11load_vectorILj64EL15aie_dm_resource0EaEEDaPKT1_"}
!89 = distinct !{!89, !90, !"_ZN3aie6load_vILj64EL15aie_dm_resource0ETkNS_21DecoratedElemBaseTypeEaEENS_6vectorIN22aie_dm_resource_removeIT1_E4typeEXT_EEEPKS4_: %agg.result"}
!90 = distinct !{!90, !"_ZN3aie6load_vILj64EL15aie_dm_resource0ETkNS_21DecoratedElemBaseTypeEaEENS_6vectorIN22aie_dm_resource_removeIT1_E4typeEXT_EEEPKS4_"}
!91 = !{!92, !94, !96, !61, !64, !7, !12}
!92 = distinct !{!92, !93, !"_ZN3aie6detail18load_vector_helperIaLj64EL15aie_dm_resource0EE3runEPKa: %agg.result"}
!93 = distinct !{!93, !"_ZN3aie6detail18load_vector_helperIaLj64EL15aie_dm_resource0EE3runEPKa"}
!94 = distinct !{!94, !95, !"_ZN3aie6detail11load_vectorILj64EL15aie_dm_resource0EaEEDaPKT1_: %agg.result"}
!95 = distinct !{!95, !"_ZN3aie6detail11load_vectorILj64EL15aie_dm_resource0EaEEDaPKT1_"}
!96 = distinct !{!96, !97, !"_ZN3aie6load_vILj64EL15aie_dm_resource0ETkNS_21DecoratedElemBaseTypeEaEENS_6vectorIN22aie_dm_resource_removeIT1_E4typeEXT_EEEPKS4_: %agg.result"}
!97 = distinct !{!97, !"_ZN3aie6load_vILj64EL15aie_dm_resource0ETkNS_21DecoratedElemBaseTypeEaEENS_6vectorIN22aie_dm_resource_removeIT1_E4typeEXT_EEEPKS4_"}
!98 = !{!99, !101, !103, !61, !64, !7, !12}
!99 = distinct !{!99, !100, !"_ZN3aie6detail18load_vector_helperIaLj64EL15aie_dm_resource0EE3runEPKa: %agg.result"}
!100 = distinct !{!100, !"_ZN3aie6detail18load_vector_helperIaLj64EL15aie_dm_resource0EE3runEPKa"}
!101 = distinct !{!101, !102, !"_ZN3aie6detail11load_vectorILj64EL15aie_dm_resource0EaEEDaPKT1_: %agg.result"}
!102 = distinct !{!102, !"_ZN3aie6detail11load_vectorILj64EL15aie_dm_resource0EaEEDaPKT1_"}
!103 = distinct !{!103, !104, !"_ZN3aie6load_vILj64EL15aie_dm_resource0ETkNS_21DecoratedElemBaseTypeEaEENS_6vectorIN22aie_dm_resource_removeIT1_E4typeEXT_EEEPKS4_: %agg.result"}
!104 = distinct !{!104, !"_ZN3aie6load_vILj64EL15aie_dm_resource0ETkNS_21DecoratedElemBaseTypeEaEENS_6vectorIN22aie_dm_resource_removeIT1_E4typeEXT_EEEPKS4_"}
!105 = !{!106, !108, !110, !61, !64, !7, !12}
!106 = distinct !{!106, !107, !"_ZN3aie6detail18load_vector_helperIaLj64EL15aie_dm_resource0EE3runEPKa: %agg.result"}
!107 = distinct !{!107, !"_ZN3aie6detail18load_vector_helperIaLj64EL15aie_dm_resource0EE3runEPKa"}
!108 = distinct !{!108, !109, !"_ZN3aie6detail11load_vectorILj64EL15aie_dm_resource0EaEEDaPKT1_: %agg.result"}
!109 = distinct !{!109, !"_ZN3aie6detail11load_vectorILj64EL15aie_dm_resource0EaEEDaPKT1_"}
!110 = distinct !{!110, !111, !"_ZN3aie6load_vILj64EL15aie_dm_resource0ETkNS_21DecoratedElemBaseTypeEaEENS_6vectorIN22aie_dm_resource_removeIT1_E4typeEXT_EEEPKS4_: %agg.result"}
!111 = distinct !{!111, !"_ZN3aie6load_vILj64EL15aie_dm_resource0ETkNS_21DecoratedElemBaseTypeEaEENS_6vectorIN22aie_dm_resource_removeIT1_E4typeEXT_EEEPKS4_"}
!112 = distinct !{!112, !29, !113}
!113 = !{!"llvm.loop.itercount.range", i64 8}
