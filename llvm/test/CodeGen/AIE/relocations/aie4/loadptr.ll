;
; This file is licensed under the Apache License v2.0 with LLVM Exceptions.
; See https://llvm.org/LICENSE.txt for license information.
; SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
;
; (c) Copyright 2025 Advanced Micro Devices, Inc. or its affiliates

; RUN: llc -march=aie4 -O0 %s --filetype=obj -o %t.o
; RUN: llvm-objdump -dr --triple=aie4 %t.o | FileCheck --check-prefix=CHECK %s

; Test loading function pointer
; CHECK-LABEL: f0
; CHECK: movxm {{.*}}, #0x0
; CHECK-NEXT: R_AIE_42 pointer
; CHECK: movxm {{.*}}, #0x0
; CHECK-NEXT: R_AIE_43 f

@pointer = global ptr null, align 4

define void @f0() {
entry:
  store ptr @f, ptr @pointer, align 4
  ret void
}

declare void @f()

