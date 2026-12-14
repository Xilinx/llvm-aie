;
; This file is licensed under the Apache License v2.0 with LLVM Exceptions.
; See https://llvm.org/LICENSE.txt for license information.
; SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
;
; (c) Copyright 2026 Advanced Micro Devices, Inc. or its affiliates
; RUN: llc -mtriple=aie4 -stop-after=instruction-select --verify-machineinstrs %s -o - | FileCheck %s
; RUN: llc -mtriple=aie4a -stop-after=instruction-select --verify-machineinstrs %s -o - | FileCheck %s

; Stream reads carry a memory operand on the Stream pseudo source value, so
; they are not treated as barriers against data memory accesses.

; CHECK-LABEL: name: get_ss
; CHECK: VMOV_mv_ss2y_pseudo {{.*}} :: (load store unknown-size on custom "Stream", align 1)
define <32 x i32> @get_ss(i32 %idx) {
  %r = tail call <32 x i32> @llvm.aie4.get.ss(i32 %idx)
  ret <32 x i32> %r
}

; CHECK-LABEL: name: get_ss_weight
; CHECK: VMOV_mv_ss2y_pseudo {{.*}} :: (load store unknown-size on custom "Stream", align 1)
define <32 x i32> @get_ss_weight(i32 %idx) {
  %r = tail call <32 x i32> @llvm.aie4.get.ss.weight(i32 %idx)
  ret <32 x i32> %r
}

; CHECK-LABEL: name: get_ss_activation
; CHECK: VMOV_mv_ss2y_pseudo {{.*}} :: (load store unknown-size on custom "Stream", align 1)
define <32 x i32> @get_ss_activation(i32 %idx) {
  %r = tail call <32 x i32> @llvm.aie4.get.ss.activation(i32 %idx)
  ret <32 x i32> %r
}

; CHECK-LABEL: name: getl_wss
; CHECK: VMOVX_mv_wssm2v {{.*}} :: (load store unknown-size on custom "Stream", align 1)
define <16 x i32> @getl_wss(i32 %idx) {
  %r = tail call <16 x i32> @llvm.aie4.getl.wss(i32 %idx)
  ret <16 x i32> %r
}

; CHECK-LABEL: name: get_ss_imm
; CHECK: VMOV_mv_ss2y_pseudo {{.*}} :: (load store unknown-size on custom "Stream", align 1)
define <32 x i32> @get_ss_imm() {
  %r = tail call <32 x i32> @llvm.aie4.get.ss(i32 1)
  ret <32 x i32> %r
}

declare <32 x i32> @llvm.aie4.get.ss(i32)
declare <32 x i32> @llvm.aie4.get.ss.weight(i32)
declare <32 x i32> @llvm.aie4.get.ss.activation(i32)
declare <16 x i32> @llvm.aie4.getl.wss(i32)
