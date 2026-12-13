;
; This file is licensed under the Apache License v2.0 with LLVM Exceptions.
; See https://llvm.org/LICENSE.txt for license information.
; SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
;
; (c) Copyright 2026 Advanced Micro Devices, Inc. or its affiliates

; The vector unit has no division or int-to-float conversion: vector forms
; are computed lane by lane with the scalar libcalls.
; RUN: llc -O2 -mtriple=aie2p %s -o - | FileCheck %s

; CHECK-LABEL: sdiv_v16i32:
; CHECK-COUNT-16: jl #__divsi3
; CHECK-NOT: jl #__divsi3
; CHECK: .Lfunc_end
define <16 x i32> @sdiv_v16i32(<16 x i32> %a, <16 x i32> %b) {
  %r = sdiv <16 x i32> %a, %b
  ret <16 x i32> %r
}

; CHECK-LABEL: urem_v16i32:
; CHECK-COUNT-16: jl #__umodsi3
; CHECK-NOT: jl #__umodsi3
; CHECK: .Lfunc_end
define <16 x i32> @urem_v16i32(<16 x i32> %a, <16 x i32> %b) {
  %r = urem <16 x i32> %a, %b
  ret <16 x i32> %r
}

; CHECK-LABEL: sdiv_v32i16:
; CHECK-COUNT-32: jl #__divsi3
; CHECK-NOT: jl #__divsi3
; CHECK: .Lfunc_end
define <32 x i16> @sdiv_v32i16(<32 x i16> %a, <32 x i16> %b) {
  %r = sdiv <32 x i16> %a, %b
  ret <32 x i16> %r
}

; CHECK-LABEL: sitofp_v16i32:
; CHECK-COUNT-16: jl #__floatsisf
; CHECK-NOT: jl #__floatsisf
; CHECK: .Lfunc_end
define <16 x float> @sitofp_v16i32(<16 x i32> %a) {
  %r = sitofp <16 x i32> %a to <16 x float>
  ret <16 x float> %r
}

; CHECK-LABEL: uitofp_v4i32:
; CHECK-COUNT-4: jl #__floatunsisf
; CHECK-NOT: jl #__floatunsisf
; CHECK: .Lfunc_end
define <4 x float> @uitofp_v4i32(<4 x i32> %a) {
  %r = uitofp <4 x i32> %a to <4 x float>
  ret <4 x float> %r
}
