;
; This file is licensed under the Apache License v2.0 with LLVM Exceptions.
; See https://llvm.org/LICENSE.txt for license information.
; SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
;
; (c) Copyright 2025 Advanced Micro Devices, Inc. or its affiliates

; RUN: llc -march=aie4 --issue-limit=1 -O0 -relocation-model=static %s --filetype=obj -o %t.o
; RUN: llvm-objdump -dr --triple=aie4 %t.o | FileCheck --check-prefix=ABS %s

; RUN: llc -march=aie4 --issue-limit=1 -O0 -relocation-model=pic %s --filetype=obj -o %t.o
; RUN: llvm-objdump -dr --triple=aie4 %t.o | FileCheck --check-prefix=PIC %s

; ABS-LABEL: f0
; ABS: jl #0x0
; ABS-NEXT: R_AIE_22 f

; PIC-LABEL: f0
; PIC: jl pc[#0x0]
; PIC-NEXT: R_AIE_30 f

define void @f0(i32 noundef %x) {
entry:
  call void @f(i32 %x, i32 0)
  ret void
}

declare void @f(i32, i32)

