;
; This file is licensed under the Apache License v2.0 with LLVM Exceptions.
; See https://llvm.org/LICENSE.txt for license information.
; SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
;
; (c) Copyright 2026 Advanced Micro Devices, Inc. or its affiliates
; RUN: opt -mtriple=aie4 -print-all-alias-modref-info -disable-output -passes=aa-eval < %s 2>&1  | FileCheck %s


; Coverage: verify AA for every single fifo load/store intrinsic, under
; the assumption that load and store operate on different (noalias) pointers.
; The final load/store pair must be NoAlias since both chains started from
; different noalias base pointers.

; CHECK-LABEL: coverageTestConcurrentLoadStore
; CHECK: NoAlias:      i32* %L.0, i32* %S.0

; Function Attrs: mustprogress noinline
define weak_odr dso_local void @coverageTestConcurrentLoadStore(ptr noalias %in, ptr noalias %out) local_unnamed_addr #0 {
entry:
  br label %bb.exit

bb.exit:
  ; ---- LD FILL ----
  %ld_fill.0 = call { ptr, <64 x i32>, i32 } @llvm.aie4.fifo.ld.fill(ptr %in, <64 x i32> zeroinitializer, i32 0)
  %ld_fill.ptr = extractvalue { ptr, <64 x i32>, i32 } %ld_fill.0, 0

  ; ---- LD POP 512 unaligned ----
  %ld_pop512.0 = call { <64 x i8>, ptr, <64 x i32>, i32 } @llvm.aie4.fifo.ld.pop.512.unaligned(ptr %ld_fill.ptr, <64 x i32> zeroinitializer, i32 0)
  %ld_pop512.ptr = extractvalue { <64 x i8>, ptr, <64 x i32>, i32 } %ld_pop512.0, 1

  ; ---- LD POP 512 1d unaligned ----
  %ld_pop512_1d.0 = call { <64 x i8>, ptr, <64 x i32>, i32 } @llvm.aie4.fifo.ld.pop.1d.512.unaligned(ptr %ld_pop512.ptr, <64 x i32> zeroinitializer, i32 0, i20 0)
  %ld_pop512_1d.ptr = extractvalue { <64 x i8>, ptr, <64 x i32>, i32 } %ld_pop512_1d.0, 1

  ; ---- LD POP 512 2d unaligned ----
  %ld_pop512_2d.0 = call { <64 x i8>, ptr, <64 x i32>, i32, i20 } @llvm.aie4.fifo.ld.pop.2d.512.unaligned(ptr %ld_pop512_1d.ptr, <64 x i32> zeroinitializer, i32 0, i20 0, i20 0, i20 0, i20 0)
  %ld_pop512_2d.ptr = extractvalue { <64 x i8>, ptr, <64 x i32>, i32, i20 } %ld_pop512_2d.0, 1

  ; ---- LD POP 512 3d unaligned ----
  %ld_pop512_3d.0 = call { <64 x i8>, ptr, <64 x i32>, i32, i20, i20 } @llvm.aie4.fifo.ld.pop.3d.512.unaligned(ptr %ld_pop512_2d.ptr, <64 x i32> zeroinitializer, i32 0, i20 0, i20 0, i20 0, i20 0, i20 0, i20 0, i20 0)
  %ld_pop512_3d.ptr = extractvalue { <64 x i8>, ptr, <64 x i32>, i32, i20, i20 } %ld_pop512_3d.0, 1

  ; ---- LD POP 1024 unaligned ----
  %ld_pop1024.0 = call { <128 x i8>, ptr, <64 x i32>, i32 } @llvm.aie4.fifo.ld.pop.1024.unaligned(ptr %ld_pop512_3d.ptr, <64 x i32> zeroinitializer, i32 0)
  %ld_pop1024.ptr = extractvalue { <128 x i8>, ptr, <64 x i32>, i32 } %ld_pop1024.0, 1

  ; ---- LD POP 1024 1d unaligned ----
  %ld_pop1024_1d.0 = call { <128 x i8>, ptr, <64 x i32>, i32 } @llvm.aie4.fifo.ld.pop.1d.1024.unaligned(ptr %ld_pop1024.ptr, <64 x i32> zeroinitializer, i32 0, i20 0)
  %ld_pop1024_1d.ptr = extractvalue { <128 x i8>, ptr, <64 x i32>, i32 } %ld_pop1024_1d.0, 1

  ; ---- LD POP 1024 2d unaligned ----
  %ld_pop1024_2d.0 = call { <128 x i8>, ptr, <64 x i32>, i32, i20 } @llvm.aie4.fifo.ld.pop.2d.1024.unaligned(ptr %ld_pop1024_1d.ptr, <64 x i32> zeroinitializer, i32 0, i20 0, i20 0, i20 0, i20 0)
  %ld_pop1024_2d.ptr = extractvalue { <128 x i8>, ptr, <64 x i32>, i32, i20 } %ld_pop1024_2d.0, 1

  ; ---- LD POP 1024 3d unaligned ----
  %ld_pop1024_3d.0 = call { <128 x i8>, ptr, <64 x i32>, i32, i20, i20 } @llvm.aie4.fifo.ld.pop.3d.1024.unaligned(ptr %ld_pop1024_2d.ptr, <64 x i32> zeroinitializer, i32 0, i20 0, i20 0, i20 0, i20 0, i20 0, i20 0, i20 0)
  %ld_pop1024_3d.ptr = extractvalue { <128 x i8>, ptr, <64 x i32>, i32, i20, i20 } %ld_pop1024_3d.0, 1

  ; ---- LD FILLX ----
  %ld_fillx.0 = call { ptr, <64 x i32>, i32, <32 x i32> } @llvm.aie4.fifo.ld.fillx(ptr %ld_pop1024_3d.ptr, <64 x i32> zeroinitializer, i32 0, <32 x i32> zeroinitializer, i32 0)
  %ld_fillx.ptr = extractvalue { ptr, <64 x i32>, i32, <32 x i32> } %ld_fillx.0, 0

  ; ---- LD POPX ----
  %ld_popx.0 = call { <64 x i8>, ptr, <64 x i32>, i32, <32 x i32> } @llvm.aie4.fifo.ld.popx(ptr %ld_fillx.ptr, <64 x i32> zeroinitializer, i32 0, <32 x i32> zeroinitializer, i32 0)
  %ld_popx.ptr = extractvalue { <64 x i8>, ptr, <64 x i32>, i32, <32 x i32> } %ld_popx.0, 1

  ; ---- LD POPX 1d ----
  %ld_popx_1d.0 = call { <64 x i8>, ptr, <64 x i32>, i32, <32 x i32> } @llvm.aie4.fifo.ld.popx.1d(ptr %ld_popx.ptr, <64 x i32> zeroinitializer, i32 0, <32 x i32> zeroinitializer, i32 0, i20 0)
  %ld_popx_1d.ptr = extractvalue { <64 x i8>, ptr, <64 x i32>, i32, <32 x i32> } %ld_popx_1d.0, 1

  ; ---- LD POPX 2d ----
  %ld_popx_2d.0 = call { <64 x i8>, ptr, <64 x i32>, i32, <32 x i32>, i20 } @llvm.aie4.fifo.ld.popx.2d(ptr %ld_popx_1d.ptr, <64 x i32> zeroinitializer, i32 0, <32 x i32> zeroinitializer, i32 0, i20 0, i20 0, i20 0, i20 0)
  %ld_popx_2d.ptr = extractvalue { <64 x i8>, ptr, <64 x i32>, i32, <32 x i32>, i20 } %ld_popx_2d.0, 1

  ; ---- LD POPX 3d ----
  %ld_popx_3d.0 = call { <64 x i8>, ptr, <64 x i32>, i32, <32 x i32>, i20, i20 } @llvm.aie4.fifo.ld.popx.3d(ptr %ld_popx_2d.ptr, <64 x i32> zeroinitializer, i32 0, <32 x i32> zeroinitializer, i32 0, i20 0, i20 0, i20 0, i20 0, i20 0, i20 0, i20 0)
  %ld_popx_3d.ptr = extractvalue { <64 x i8>, ptr, <64 x i32>, i32, <32 x i32>, i20, i20 } %ld_popx_3d.0, 1

  ; ---- LD POP MXINT8 1152 ----
  %ld_mxint8.0 = call { ptr, <64 x i32>, i32, i288, i288, i288, i288 } @llvm.aie4.fifo.ld.pop.MXINT8.1152(ptr %ld_popx_3d.ptr, <64 x i32> zeroinitializer, i32 0)
  %ld_mxint8.ptr = extractvalue { ptr, <64 x i32>, i32, i288, i288, i288, i288 } %ld_mxint8.0, 0

  ; ---- LD POP MXINT8 1152 1d ----
  %ld_mxint8_1d.0 = call { ptr, <64 x i32>, i32, i288, i288, i288, i288 } @llvm.aie4.fifo.ld.pop.1d.MXINT8.1152(ptr %ld_mxint8.ptr, <64 x i32> zeroinitializer, i32 0, i20 0)
  %ld_mxint8_1d.ptr = extractvalue { ptr, <64 x i32>, i32, i288, i288, i288, i288 } %ld_mxint8_1d.0, 0

  ; ---- LD POP MXINT8 1152 2d ----
  %ld_mxint8_2d.0 = call { ptr, <64 x i32>, i32, i20, i288, i288, i288, i288 } @llvm.aie4.fifo.ld.pop.2d.MXINT8.1152(ptr %ld_mxint8_1d.ptr, <64 x i32> zeroinitializer, i32 0, i20 0, i20 0, i20 0, i20 0)
  %ld_mxint8_2d.ptr = extractvalue { ptr, <64 x i32>, i32, i20, i288, i288, i288, i288 } %ld_mxint8_2d.0, 0

  ; ---- LD POP MXINT8 1152 3d ----
  %ld_mxint8_3d.0 = call { ptr, <64 x i32>, i32, i20, i20, i288, i288, i288, i288 } @llvm.aie4.fifo.ld.pop.3d.MXINT8.1152(ptr %ld_mxint8_2d.ptr, <64 x i32> zeroinitializer, i32 0, i20 0, i20 0, i20 0, i20 0, i20 0, i20 0, i20 0)
  %ld_mxint8_3d.ptr = extractvalue { ptr, <64 x i32>, i32, i20, i20, i288, i288, i288, i288 } %ld_mxint8_3d.0, 0

  ; ---- LD POP MXFP8 1056 ----
  %ld_mxfp8.0 = call { ptr, <64 x i32>, i32, i264, i264, i264, i264 } @llvm.aie4.fifo.ld.pop.MXFP8.1056(ptr %ld_mxint8_3d.ptr, <64 x i32> zeroinitializer, i32 0)
  %ld_mxfp8.ptr = extractvalue { ptr, <64 x i32>, i32, i264, i264, i264, i264 } %ld_mxfp8.0, 0

  ; ---- LD POP MXFP8 1056 1d ----
  %ld_mxfp8_1d.0 = call { ptr, <64 x i32>, i32, i264, i264, i264, i264 } @llvm.aie4.fifo.ld.pop.1d.MXFP8.1056(ptr %ld_mxfp8.ptr, <64 x i32> zeroinitializer, i32 0, i20 0)
  %ld_mxfp8_1d.ptr = extractvalue { ptr, <64 x i32>, i32, i264, i264, i264, i264 } %ld_mxfp8_1d.0, 0

  ; ---- LD POP MXFP8 1056 2d ----
  %ld_mxfp8_2d.0 = call { ptr, <64 x i32>, i32, i20, i264, i264, i264, i264 } @llvm.aie4.fifo.ld.pop.2d.MXFP8.1056(ptr %ld_mxfp8_1d.ptr, <64 x i32> zeroinitializer, i32 0, i20 0, i20 0, i20 0, i20 0)
  %ld_mxfp8_2d.ptr = extractvalue { ptr, <64 x i32>, i32, i20, i264, i264, i264, i264 } %ld_mxfp8_2d.0, 0

  ; ---- LD POP MXFP8 1056 3d ----
  %ld_mxfp8_3d.0 = call { ptr, <64 x i32>, i32, i20, i20, i264, i264, i264, i264 } @llvm.aie4.fifo.ld.pop.3d.MXFP8.1056(ptr %ld_mxfp8_2d.ptr, <64 x i32> zeroinitializer, i32 0, i20 0, i20 0, i20 0, i20 0, i20 0, i20 0, i20 0)
  %ld_mxfp8_3d.ptr = extractvalue { ptr, <64 x i32>, i32, i20, i20, i264, i264, i264, i264 } %ld_mxfp8_3d.0, 0

  ; ---- LD POP MX6 1536 ----
  %ld_mx6.0 = call { ptr, <64 x i32>, i32, <8 x i32>, <8 x i32>, <8 x i32>, <8 x i32>, <2 x i32>, <2 x i32>, <2 x i32>, <2 x i32>, i32, i32, i32, i32, i32, i32, i32, i32 } @llvm.aie4.fifo.ld.pop.MX6.1536(ptr %ld_mxfp8_3d.ptr, <64 x i32> zeroinitializer, i32 0)
  %ld_mx6.ptr = extractvalue { ptr, <64 x i32>, i32, <8 x i32>, <8 x i32>, <8 x i32>, <8 x i32>, <2 x i32>, <2 x i32>, <2 x i32>, <2 x i32>, i32, i32, i32, i32, i32, i32, i32, i32 } %ld_mx6.0, 0

  ; ---- LD POP MX6 1536 1d ----
  %ld_mx6_1d.0 = call { ptr, <64 x i32>, i32, <8 x i32>, <8 x i32>, <8 x i32>, <8 x i32>, <2 x i32>, <2 x i32>, <2 x i32>, <2 x i32>, i32, i32, i32, i32, i32, i32, i32, i32 } @llvm.aie4.fifo.ld.pop.1d.MX6.1536(ptr %ld_mx6.ptr, <64 x i32> zeroinitializer, i32 0, i20 0)
  %ld_mx6_1d.ptr = extractvalue { ptr, <64 x i32>, i32, <8 x i32>, <8 x i32>, <8 x i32>, <8 x i32>, <2 x i32>, <2 x i32>, <2 x i32>, <2 x i32>, i32, i32, i32, i32, i32, i32, i32, i32 } %ld_mx6_1d.0, 0

  ; ---- LD POP MX6 1536 2d ----
  %ld_mx6_2d.0 = call { ptr, <64 x i32>, i32, i20, <8 x i32>, <8 x i32>, <8 x i32>, <8 x i32>, <2 x i32>, <2 x i32>, <2 x i32>, <2 x i32>, i32, i32, i32, i32, i32, i32, i32, i32 } @llvm.aie4.fifo.ld.pop.2d.MX6.1536(ptr %ld_mx6_1d.ptr, <64 x i32> zeroinitializer, i32 0, i20 0, i20 0, i20 0, i20 0)
  %ld_mx6_2d.ptr = extractvalue { ptr, <64 x i32>, i32, i20, <8 x i32>, <8 x i32>, <8 x i32>, <8 x i32>, <2 x i32>, <2 x i32>, <2 x i32>, <2 x i32>, i32, i32, i32, i32, i32, i32, i32, i32 } %ld_mx6_2d.0, 0

  ; ---- LD POP MX6 1536 3d ----
  %ld_mx6_3d.0 = call { ptr, <64 x i32>, i32, i20, i20, <8 x i32>, <8 x i32>, <8 x i32>, <8 x i32>, <2 x i32>, <2 x i32>, <2 x i32>, <2 x i32>, i32, i32, i32, i32, i32, i32, i32, i32 } @llvm.aie4.fifo.ld.pop.3d.MX6.1536(ptr %ld_mx6_2d.ptr, <64 x i32> zeroinitializer, i32 0, i20 0, i20 0, i20 0, i20 0, i20 0, i20 0, i20 0)
  %ld_mx6_3d.ptr = extractvalue { ptr, <64 x i32>, i32, i20, i20, <8 x i32>, <8 x i32>, <8 x i32>, <8 x i32>, <2 x i32>, <2 x i32>, <2 x i32>, <2 x i32>, i32, i32, i32, i32, i32, i32, i32, i32 } %ld_mx6_3d.0, 0

  ; ---- LD POP MXINT8 EBS8 1152 ----
  %ld_ebs8.0 = call { ptr, <64 x i32>, i32, i288, i288, i288, i288 } @llvm.aie4.fifo.ld.pop.MXINT8.EBS8.1152(ptr %ld_mx6_3d.ptr, <64 x i32> zeroinitializer, i32 0)
  %ld_ebs8.ptr = extractvalue { ptr, <64 x i32>, i32, i288, i288, i288, i288 } %ld_ebs8.0, 0

  ; ---- LD POP MXINT8 EBS8 1152 1d ----
  %ld_ebs8_1d.0 = call { ptr, <64 x i32>, i32, i288, i288, i288, i288 } @llvm.aie4.fifo.ld.pop.1d.MXINT8.EBS8.1152(ptr %ld_ebs8.ptr, <64 x i32> zeroinitializer, i32 0, i20 0)
  %ld_ebs8_1d.ptr = extractvalue { ptr, <64 x i32>, i32, i288, i288, i288, i288 } %ld_ebs8_1d.0, 0

  ; ---- LD POP MXINT8 EBS8 1152 2d ----
  %ld_ebs8_2d.0 = call { ptr, <64 x i32>, i32, i20, i288, i288, i288, i288 } @llvm.aie4.fifo.ld.pop.2d.MXINT8.EBS8.1152(ptr %ld_ebs8_1d.ptr, <64 x i32> zeroinitializer, i32 0, i20 0, i20 0, i20 0, i20 0)
  %ld_ebs8_2d.ptr = extractvalue { ptr, <64 x i32>, i32, i20, i288, i288, i288, i288 } %ld_ebs8_2d.0, 0

  ; ---- LD POP MXINT8 EBS8 1152 3d ----
  %ld_ebs8_3d.0 = call { ptr, <64 x i32>, i32, i20, i20, i288, i288, i288, i288 } @llvm.aie4.fifo.ld.pop.3d.MXINT8.EBS8.1152(ptr %ld_ebs8_2d.ptr, <64 x i32> zeroinitializer, i32 0, i20 0, i20 0, i20 0, i20 0, i20 0, i20 0, i20 0)
  %ld_ebs8_3d.ptr = extractvalue { ptr, <64 x i32>, i32, i20, i20, i288, i288, i288, i288 } %ld_ebs8_3d.0, 0

  ; ---- LD POP MXFP6 800 ----
  %ld_mxfp6.0 = call { ptr, <64 x i32>, i32, i264, i264, i264, i264 } @llvm.aie4.fifo.ld.pop.MXFP6.800(ptr %ld_ebs8_3d.ptr, <64 x i32> zeroinitializer, i32 0)
  %ld_mxfp6.ptr = extractvalue { ptr, <64 x i32>, i32, i264, i264, i264, i264 } %ld_mxfp6.0, 0

  ; ---- LD POP MXFP6 800 1d ----
  %ld_mxfp6_1d.0 = call { ptr, <64 x i32>, i32, i264, i264, i264, i264 } @llvm.aie4.fifo.ld.pop.1d.MXFP6.800(ptr %ld_mxfp6.ptr, <64 x i32> zeroinitializer, i32 0, i20 0)
  %ld_mxfp6_1d.ptr = extractvalue { ptr, <64 x i32>, i32, i264, i264, i264, i264 } %ld_mxfp6_1d.0, 0

  ; ---- LD POP MXFP6 800 2d ----
  %ld_mxfp6_2d.0 = call { ptr, <64 x i32>, i32, i20, i264, i264, i264, i264 } @llvm.aie4.fifo.ld.pop.2d.MXFP6.800(ptr %ld_mxfp6_1d.ptr, <64 x i32> zeroinitializer, i32 0, i20 0, i20 0, i20 0, i20 0)
  %ld_mxfp6_2d.ptr = extractvalue { ptr, <64 x i32>, i32, i20, i264, i264, i264, i264 } %ld_mxfp6_2d.0, 0

  ; ---- LD POP MXFP6 800 3d ----
  %ld_mxfp6_3d.0 = call { ptr, <64 x i32>, i32, i20, i20, i264, i264, i264, i264 } @llvm.aie4.fifo.ld.pop.3d.MXFP6.800(ptr %ld_mxfp6_2d.ptr, <64 x i32> zeroinitializer, i32 0, i20 0, i20 0, i20 0, i20 0, i20 0, i20 0, i20 0)
  %ld_mxfp6_3d.ptr = extractvalue { ptr, <64 x i32>, i32, i20, i20, i264, i264, i264, i264 } %ld_mxfp6_3d.0, 0

  ; ---- LD POP MXFP4 544 ----
  %ld_mxfp4.0 = call { ptr, <64 x i32>, i32, i264, i264, i264, i264 } @llvm.aie4.fifo.ld.pop.MXFP4.544(ptr %ld_mxfp6_3d.ptr, <64 x i32> zeroinitializer, i32 0)
  %ld_mxfp4.ptr = extractvalue { ptr, <64 x i32>, i32, i264, i264, i264, i264 } %ld_mxfp4.0, 0

  ; ---- LD POP MXFP4 544 1d ----
  %ld_mxfp4_1d.0 = call { ptr, <64 x i32>, i32, i264, i264, i264, i264 } @llvm.aie4.fifo.ld.pop.1d.MXFP4.544(ptr %ld_mxfp4.ptr, <64 x i32> zeroinitializer, i32 0, i20 0)
  %ld_mxfp4_1d.ptr = extractvalue { ptr, <64 x i32>, i32, i264, i264, i264, i264 } %ld_mxfp4_1d.0, 0

  ; ---- LD POP MXFP4 544 2d ----
  %ld_mxfp4_2d.0 = call { ptr, <64 x i32>, i32, i20, i264, i264, i264, i264 } @llvm.aie4.fifo.ld.pop.2d.MXFP4.544(ptr %ld_mxfp4_1d.ptr, <64 x i32> zeroinitializer, i32 0, i20 0, i20 0, i20 0, i20 0)
  %ld_mxfp4_2d.ptr = extractvalue { ptr, <64 x i32>, i32, i20, i264, i264, i264, i264 } %ld_mxfp4_2d.0, 0

  ; ---- LD POP MXFP4 544 3d ----
  %ld_mxfp4_3d.0 = call { ptr, <64 x i32>, i32, i20, i20, i264, i264, i264, i264 } @llvm.aie4.fifo.ld.pop.3d.MXFP4.544(ptr %ld_mxfp4_2d.ptr, <64 x i32> zeroinitializer, i32 0, i20 0, i20 0, i20 0, i20 0, i20 0, i20 0, i20 0)
  %ld_mxfp4_3d.ptr = extractvalue { ptr, <64 x i32>, i32, i20, i20, i264, i264, i264, i264 } %ld_mxfp4_3d.0, 0

  ; ---- ST PUSH 512 ----
  %st_push512.0 = call { ptr, <64 x i32>, i32 } @llvm.aie4.fifo.st.push.512(ptr %out, <16 x i32> zeroinitializer, <64 x i32> zeroinitializer, i32 0)
  %st_push512.ptr = extractvalue { ptr, <64 x i32>, i32 } %st_push512.0, 0

  ; ---- ST PUSH 1024 ----
  %st_push1024.0 = call { ptr, <64 x i32>, i32 } @llvm.aie4.fifo.st.push.1024(ptr %st_push512.ptr, <32 x i32> zeroinitializer, <64 x i32> zeroinitializer, i32 0)
  %st_push1024.ptr = extractvalue { ptr, <64 x i32>, i32 } %st_push1024.0, 0

  ; ---- ST PUSH MXINT8 576 ----
  %st_mxint8_576.0 = call { ptr, <64 x i32>, i32 } @llvm.aie4.fifo.st.push.MXINT8.576(ptr %st_push1024.ptr, i288 0, i288 0, <64 x i32> zeroinitializer, i32 0)
  %st_mxint8_576.ptr = extractvalue { ptr, <64 x i32>, i32 } %st_mxint8_576.0, 0

  ; ---- ST PUSH MXFP8 528 ----
  %st_mxfp8_528.0 = call { ptr, <64 x i32>, i32 } @llvm.aie4.fifo.st.push.MXFP8.528(ptr %st_mxint8_576.ptr, i264 0, i264 0, <64 x i32> zeroinitializer, i32 0)
  %st_mxfp8_528.ptr = extractvalue { ptr, <64 x i32>, i32 } %st_mxfp8_528.0, 0

  ; ---- ST PUSH MX6 384 ----
  %st_mx6_384.0 = call { ptr, <64 x i32>, i32 } @llvm.aie4.fifo.st.push.MX6.384(ptr %st_mxfp8_528.ptr, <8 x i32> zeroinitializer, <2 x i32> zeroinitializer, i32 0, i32 0, <64 x i32> zeroinitializer, i32 0)
  %st_mx6_384.ptr = extractvalue { ptr, <64 x i32>, i32 } %st_mx6_384.0, 0

  ; ---- ST PUSH FP6 192 ----
  %st_fp6_192.0 = call { ptr, <64 x i32>, i32 } @llvm.aie4.fifo.st.push.FP6.192(ptr %st_mx6_384.ptr, <8 x i32> zeroinitializer, <64 x i32> zeroinitializer, i32 0)
  %st_fp6_192.ptr = extractvalue { ptr, <64 x i32>, i32 } %st_fp6_192.0, 0

  ; ---- ST PUSH FP6 384 ----
  %st_fp6_384.0 = call { ptr, <64 x i32>, i32 } @llvm.aie4.fifo.st.push.FP6.384(ptr %st_fp6_192.ptr, <16 x i32> zeroinitializer, <64 x i32> zeroinitializer, i32 0)
  %st_fp6_384.ptr = extractvalue { ptr, <64 x i32>, i32 } %st_fp6_384.0, 0

  ; ---- ST PUSH MX6 192 ----
  %st_mx6_192.0 = call { ptr, <64 x i32>, i32 } @llvm.aie4.fifo.st.push.MX6.192(ptr %st_fp6_384.ptr, <4 x i32> zeroinitializer, i32 0, i16 0, i16 0, <64 x i32> zeroinitializer, i32 0)
  %st_mx6_192.ptr = extractvalue { ptr, <64 x i32>, i32 } %st_mx6_192.0, 0

  ; ---- ST PUSH MXINT8 288 ----
  %st_mxint8_288.0 = call { ptr, <64 x i32>, i32 } @llvm.aie4.fifo.st.push.MXINT8.288(ptr %st_mx6_192.ptr, i288 0, <64 x i32> zeroinitializer, i32 0)
  %st_mxint8_288.ptr = extractvalue { ptr, <64 x i32>, i32 } %st_mxint8_288.0, 0

  ; ---- ST PUSH MXFP8 264 ----
  %st_mxfp8_264.0 = call { ptr, <64 x i32>, i32 } @llvm.aie4.fifo.st.push.MXFP8.264(ptr %st_mxint8_288.ptr, i264 0, <64 x i32> zeroinitializer, i32 0)
  %st_mxfp8_264.ptr = extractvalue { ptr, <64 x i32>, i32 } %st_mxfp8_264.0, 0

  ; ---- ST PUSH MXFP6 200 ----
  %st_mxfp6_200.0 = call { ptr, <64 x i32>, i32 } @llvm.aie4.fifo.st.push.MXFP6.200(ptr %st_mxfp8_264.ptr, i264 0, <64 x i32> zeroinitializer, i32 0)
  %st_mxfp6_200.ptr = extractvalue { ptr, <64 x i32>, i32 } %st_mxfp6_200.0, 0

  ; ---- ST PUSH MXFP4 136 ----
  %st_mxfp4_136.0 = call { ptr, <64 x i32>, i32 } @llvm.aie4.fifo.st.push.MXFP4.136(ptr %st_mxfp6_200.ptr, i264 0, <64 x i32> zeroinitializer, i32 0)
  %st_mxfp4_136.ptr = extractvalue { ptr, <64 x i32>, i32 } %st_mxfp4_136.0, 0

  ; ---- ST FLUSH ----
  %st_flush.0 = call { ptr, <64 x i32>, i32 } @llvm.aie4.fifo.st.flush(ptr %st_mxfp4_136.ptr, <64 x i32> zeroinitializer, i32 0)
  %st_flush.ptr = extractvalue { ptr, <64 x i32>, i32 } %st_flush.0, 0

  ; ---- ST FLUSH 1d ----
  %st_flush_1d.0 = call { ptr, <64 x i32>, i32 } @llvm.aie4.fifo.st.flush.1d(ptr %st_flush.ptr, <64 x i32> zeroinitializer, i32 0, i20 0)
  %st_flush_1d.ptr = extractvalue { ptr, <64 x i32>, i32 } %st_flush_1d.0, 0

  ; ---- ST FLUSH 2d ----
  %st_flush_2d.0 = call { ptr, <64 x i32>, i32, i20 } @llvm.aie4.fifo.st.flush.2d(ptr %st_flush_1d.ptr, <64 x i32> zeroinitializer, i32 0, i20 0, i20 0, i20 0, i20 0)
  %st_flush_2d.ptr = extractvalue { ptr, <64 x i32>, i32, i20 } %st_flush_2d.0, 0

  ; ---- ST FLUSH 2d conv ----
  %st_flush_2d_conv.0 = call { ptr, <64 x i32>, i32, i20 } @llvm.aie4.fifo.st.flush.2d.conv(ptr %st_flush_2d.ptr, <64 x i32> zeroinitializer, i32 0, i20 0, i20 0, i20 0, i20 0)
  %st_flush_2d_conv.ptr = extractvalue { ptr, <64 x i32>, i32, i20 } %st_flush_2d_conv.0, 0

  ; ---- ST FLUSH 3d ----
  %st_flush_3d.0 = call { ptr, <64 x i32>, i32, i20, i20 } @llvm.aie4.fifo.st.flush.3d(ptr %st_flush_2d_conv.ptr, <64 x i32> zeroinitializer, i32 0, i20 0, i20 0, i20 0, i20 0, i20 0, i20 0, i20 0)
  %st_flush_3d.ptr = extractvalue { ptr, <64 x i32>, i32, i20, i20 } %st_flush_3d.0, 0

  ; ---- ST FLUSH conv ----
  %st_flush_conv.0 = call { ptr, <64 x i32>, i32 } @llvm.aie4.fifo.st.flush.conv(ptr %st_flush_3d.ptr, <64 x i32> zeroinitializer, i32 0)
  %st_flush_conv.ptr = extractvalue { ptr, <64 x i32>, i32 } %st_flush_conv.0, 0

  ; ---- ST FLUSH 1d conv ----
  %st_flush_1d_conv.0 = call { ptr, <64 x i32>, i32 } @llvm.aie4.fifo.st.flush.1d.conv(ptr %st_flush_conv.ptr, <64 x i32> zeroinitializer, i32 0, i20 0)
  %st_flush_1d_conv.ptr = extractvalue { ptr, <64 x i32>, i32 } %st_flush_1d_conv.0, 0

  ; ---- ST FLUSH 3d conv ----
  %st_flush_3d_conv.0 = call { ptr, <64 x i32>, i32, i20, i20 } @llvm.aie4.fifo.st.flush.3d.conv(ptr %st_flush_1d_conv.ptr, <64 x i32> zeroinitializer, i32 0, i20 0, i20 0, i20 0, i20 0, i20 0, i20 0, i20 0)
  %st_flush_3d_conv.ptr = extractvalue { ptr, <64 x i32>, i32, i20, i20 } %st_flush_3d_conv.0, 0

  %L.0 = getelementptr inbounds i32, ptr %ld_mxfp4_3d.ptr, i32 8
  %R.0 = load i32, ptr %L.0

  %S.0 = getelementptr inbounds i32, ptr %st_flush_3d_conv.ptr, i32 8
  store i32 zeroinitializer, ptr %S.0

  ret void
}

declare { ptr, <64 x i32>, i32 } @llvm.aie4.fifo.ld.fill(ptr, <64 x i32>, i32)
declare { <64 x i8>, ptr, <64 x i32>, i32 } @llvm.aie4.fifo.ld.pop.512.unaligned(ptr, <64 x i32>, i32)
declare { <64 x i8>, ptr, <64 x i32>, i32 } @llvm.aie4.fifo.ld.pop.1d.512.unaligned(ptr, <64 x i32>, i32, i20)
declare { <64 x i8>, ptr, <64 x i32>, i32, i20 } @llvm.aie4.fifo.ld.pop.2d.512.unaligned(ptr, <64 x i32>, i32, i20, i20, i20, i20)
declare { <64 x i8>, ptr, <64 x i32>, i32, i20, i20 } @llvm.aie4.fifo.ld.pop.3d.512.unaligned(ptr, <64 x i32>, i32, i20, i20, i20, i20, i20, i20, i20)
declare { <128 x i8>, ptr, <64 x i32>, i32 } @llvm.aie4.fifo.ld.pop.1024.unaligned(ptr, <64 x i32>, i32)
declare { <128 x i8>, ptr, <64 x i32>, i32 } @llvm.aie4.fifo.ld.pop.1d.1024.unaligned(ptr, <64 x i32>, i32, i20)
declare { <128 x i8>, ptr, <64 x i32>, i32, i20 } @llvm.aie4.fifo.ld.pop.2d.1024.unaligned(ptr, <64 x i32>, i32, i20, i20, i20, i20)
declare { <128 x i8>, ptr, <64 x i32>, i32, i20, i20 } @llvm.aie4.fifo.ld.pop.3d.1024.unaligned(ptr, <64 x i32>, i32, i20, i20, i20, i20, i20, i20, i20)
declare { ptr, <64 x i32>, i32, <32 x i32> } @llvm.aie4.fifo.ld.fillx(ptr, <64 x i32>, i32, <32 x i32>, i32)
declare { <64 x i8>, ptr, <64 x i32>, i32, <32 x i32> } @llvm.aie4.fifo.ld.popx(ptr, <64 x i32>, i32, <32 x i32>, i32)
declare { <64 x i8>, ptr, <64 x i32>, i32, <32 x i32> } @llvm.aie4.fifo.ld.popx.1d(ptr, <64 x i32>, i32, <32 x i32>, i32, i20)
declare { <64 x i8>, ptr, <64 x i32>, i32, <32 x i32>, i20 } @llvm.aie4.fifo.ld.popx.2d(ptr, <64 x i32>, i32, <32 x i32>, i32, i20, i20, i20, i20)
declare { <64 x i8>, ptr, <64 x i32>, i32, <32 x i32>, i20, i20 } @llvm.aie4.fifo.ld.popx.3d(ptr, <64 x i32>, i32, <32 x i32>, i32, i20, i20, i20, i20, i20, i20, i20)
declare { ptr, <64 x i32>, i32, i288, i288, i288, i288 } @llvm.aie4.fifo.ld.pop.MXINT8.1152(ptr, <64 x i32>, i32)
declare { ptr, <64 x i32>, i32, i288, i288, i288, i288 } @llvm.aie4.fifo.ld.pop.1d.MXINT8.1152(ptr, <64 x i32>, i32, i20)
declare { ptr, <64 x i32>, i32, i20, i288, i288, i288, i288 } @llvm.aie4.fifo.ld.pop.2d.MXINT8.1152(ptr, <64 x i32>, i32, i20, i20, i20, i20)
declare { ptr, <64 x i32>, i32, i20, i20, i288, i288, i288, i288 } @llvm.aie4.fifo.ld.pop.3d.MXINT8.1152(ptr, <64 x i32>, i32, i20, i20, i20, i20, i20, i20, i20)
declare { ptr, <64 x i32>, i32, i264, i264, i264, i264 } @llvm.aie4.fifo.ld.pop.MXFP8.1056(ptr, <64 x i32>, i32)
declare { ptr, <64 x i32>, i32, i264, i264, i264, i264 } @llvm.aie4.fifo.ld.pop.1d.MXFP8.1056(ptr, <64 x i32>, i32, i20)
declare { ptr, <64 x i32>, i32, i20, i264, i264, i264, i264 } @llvm.aie4.fifo.ld.pop.2d.MXFP8.1056(ptr, <64 x i32>, i32, i20, i20, i20, i20)
declare { ptr, <64 x i32>, i32, i20, i20, i264, i264, i264, i264 } @llvm.aie4.fifo.ld.pop.3d.MXFP8.1056(ptr, <64 x i32>, i32, i20, i20, i20, i20, i20, i20, i20)
declare { ptr, <64 x i32>, i32, <8 x i32>, <8 x i32>, <8 x i32>, <8 x i32>, <2 x i32>, <2 x i32>, <2 x i32>, <2 x i32>, i32, i32, i32, i32, i32, i32, i32, i32 } @llvm.aie4.fifo.ld.pop.MX6.1536(ptr, <64 x i32>, i32)
declare { ptr, <64 x i32>, i32, <8 x i32>, <8 x i32>, <8 x i32>, <8 x i32>, <2 x i32>, <2 x i32>, <2 x i32>, <2 x i32>, i32, i32, i32, i32, i32, i32, i32, i32 } @llvm.aie4.fifo.ld.pop.1d.MX6.1536(ptr, <64 x i32>, i32, i20)
declare { ptr, <64 x i32>, i32, i20, <8 x i32>, <8 x i32>, <8 x i32>, <8 x i32>, <2 x i32>, <2 x i32>, <2 x i32>, <2 x i32>, i32, i32, i32, i32, i32, i32, i32, i32 } @llvm.aie4.fifo.ld.pop.2d.MX6.1536(ptr, <64 x i32>, i32, i20, i20, i20, i20)
declare { ptr, <64 x i32>, i32, i20, i20, <8 x i32>, <8 x i32>, <8 x i32>, <8 x i32>, <2 x i32>, <2 x i32>, <2 x i32>, <2 x i32>, i32, i32, i32, i32, i32, i32, i32, i32 } @llvm.aie4.fifo.ld.pop.3d.MX6.1536(ptr, <64 x i32>, i32, i20, i20, i20, i20, i20, i20, i20)
declare { ptr, <64 x i32>, i32, i288, i288, i288, i288 } @llvm.aie4.fifo.ld.pop.MXINT8.EBS8.1152(ptr, <64 x i32>, i32)
declare { ptr, <64 x i32>, i32, i288, i288, i288, i288 } @llvm.aie4.fifo.ld.pop.1d.MXINT8.EBS8.1152(ptr, <64 x i32>, i32, i20)
declare { ptr, <64 x i32>, i32, i20, i288, i288, i288, i288 } @llvm.aie4.fifo.ld.pop.2d.MXINT8.EBS8.1152(ptr, <64 x i32>, i32, i20, i20, i20, i20)
declare { ptr, <64 x i32>, i32, i20, i20, i288, i288, i288, i288 } @llvm.aie4.fifo.ld.pop.3d.MXINT8.EBS8.1152(ptr, <64 x i32>, i32, i20, i20, i20, i20, i20, i20, i20)
declare { ptr, <64 x i32>, i32, i264, i264, i264, i264 } @llvm.aie4.fifo.ld.pop.MXFP6.800(ptr, <64 x i32>, i32)
declare { ptr, <64 x i32>, i32, i264, i264, i264, i264 } @llvm.aie4.fifo.ld.pop.1d.MXFP6.800(ptr, <64 x i32>, i32, i20)
declare { ptr, <64 x i32>, i32, i20, i264, i264, i264, i264 } @llvm.aie4.fifo.ld.pop.2d.MXFP6.800(ptr, <64 x i32>, i32, i20, i20, i20, i20)
declare { ptr, <64 x i32>, i32, i20, i20, i264, i264, i264, i264 } @llvm.aie4.fifo.ld.pop.3d.MXFP6.800(ptr, <64 x i32>, i32, i20, i20, i20, i20, i20, i20, i20)
declare { ptr, <64 x i32>, i32, i264, i264, i264, i264 } @llvm.aie4.fifo.ld.pop.MXFP4.544(ptr, <64 x i32>, i32)
declare { ptr, <64 x i32>, i32, i264, i264, i264, i264 } @llvm.aie4.fifo.ld.pop.1d.MXFP4.544(ptr, <64 x i32>, i32, i20)
declare { ptr, <64 x i32>, i32, i20, i264, i264, i264, i264 } @llvm.aie4.fifo.ld.pop.2d.MXFP4.544(ptr, <64 x i32>, i32, i20, i20, i20, i20)
declare { ptr, <64 x i32>, i32, i20, i20, i264, i264, i264, i264 } @llvm.aie4.fifo.ld.pop.3d.MXFP4.544(ptr, <64 x i32>, i32, i20, i20, i20, i20, i20, i20, i20)
declare { ptr, <64 x i32>, i32 } @llvm.aie4.fifo.st.push.512(ptr, <16 x i32>, <64 x i32>, i32)
declare { ptr, <64 x i32>, i32 } @llvm.aie4.fifo.st.push.1024(ptr, <32 x i32>, <64 x i32>, i32)
declare { ptr, <64 x i32>, i32 } @llvm.aie4.fifo.st.push.MXINT8.576(ptr, i288, i288, <64 x i32>, i32)
declare { ptr, <64 x i32>, i32 } @llvm.aie4.fifo.st.push.MXFP8.528(ptr, i264, i264, <64 x i32>, i32)
declare { ptr, <64 x i32>, i32 } @llvm.aie4.fifo.st.push.MX6.384(ptr, <8 x i32>, <2 x i32>, i32, i32, <64 x i32>, i32)
declare { ptr, <64 x i32>, i32 } @llvm.aie4.fifo.st.push.FP6.192(ptr, <8 x i32>, <64 x i32>, i32)
declare { ptr, <64 x i32>, i32 } @llvm.aie4.fifo.st.push.FP6.384(ptr, <16 x i32>, <64 x i32>, i32)
declare { ptr, <64 x i32>, i32 } @llvm.aie4.fifo.st.push.MX6.192(ptr, <4 x i32>, i32, i16, i16, <64 x i32>, i32)
declare { ptr, <64 x i32>, i32 } @llvm.aie4.fifo.st.push.MXINT8.288(ptr, i288, <64 x i32>, i32)
declare { ptr, <64 x i32>, i32 } @llvm.aie4.fifo.st.push.MXFP8.264(ptr, i264, <64 x i32>, i32)
declare { ptr, <64 x i32>, i32 } @llvm.aie4.fifo.st.push.MXFP6.200(ptr, i264, <64 x i32>, i32)
declare { ptr, <64 x i32>, i32 } @llvm.aie4.fifo.st.push.MXFP4.136(ptr, i264, <64 x i32>, i32)
declare { ptr, <64 x i32>, i32 } @llvm.aie4.fifo.st.flush(ptr, <64 x i32>, i32)
declare { ptr, <64 x i32>, i32 } @llvm.aie4.fifo.st.flush.1d(ptr, <64 x i32>, i32, i20)
declare { ptr, <64 x i32>, i32, i20 } @llvm.aie4.fifo.st.flush.2d(ptr, <64 x i32>, i32, i20, i20, i20, i20)
declare { ptr, <64 x i32>, i32, i20 } @llvm.aie4.fifo.st.flush.2d.conv(ptr, <64 x i32>, i32, i20, i20, i20, i20)
declare { ptr, <64 x i32>, i32, i20, i20 } @llvm.aie4.fifo.st.flush.3d(ptr, <64 x i32>, i32, i20, i20, i20, i20, i20, i20, i20)
declare { ptr, <64 x i32>, i32 } @llvm.aie4.fifo.st.flush.conv(ptr, <64 x i32>, i32)
declare { ptr, <64 x i32>, i32 } @llvm.aie4.fifo.st.flush.1d.conv(ptr, <64 x i32>, i32, i20)
declare { ptr, <64 x i32>, i32, i20, i20 } @llvm.aie4.fifo.st.flush.3d.conv(ptr, <64 x i32>, i32, i20, i20, i20, i20, i20, i20, i20)
