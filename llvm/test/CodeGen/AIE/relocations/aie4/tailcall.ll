;
; This file is licensed under the Apache License v2.0 with LLVM Exceptions.
; See https://llvm.org/LICENSE.txt for license information.
; SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
;
; (c) Copyright 2025 Advanced Micro Devices, Inc. or its affiliates

; RUN: llc -march=aie4 -O2 -relocation-model=static %s --filetype=obj -o %t.o
; RUN: llvm-objdump -dr --triple=aie4 %t.o | FileCheck --check-prefix=ABS %s

; RUN: llc -march=aie4 -O2 -relocation-model=pic %s --filetype=obj -o %t.o
; RUN: llvm-objdump -dr --triple=aie4 %t.o | FileCheck --check-prefix=PIC %s

; Test tail call optimization
; ABS-LABEL: caller
; ABS: j #0x0
; ABS-NEXT: R_AIE_18 callee

; PIC-LABEL: caller
; PIC: j pc[#0x0]
; PIC-NEXT: R_AIE_26 callee

define i32 @caller(i32 %x) {
entry:
  %result = tail call i32 @callee(i32 %x)
  ret i32 %result
}

declare i32 @callee(i32)

