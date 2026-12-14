;
; This file is licensed under the Apache License v2.0 with LLVM Exceptions.
; See https://llvm.org/LICENSE.txt for license information.
; SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
;
; (c) Copyright 2025 Advanced Micro Devices, Inc. or its affiliates

; RUN: llc -march=aie4 -O0 -relocation-model=static %s --filetype=obj -o %t.o
; RUN: llvm-objdump -dr --triple=aie4 %t.o | FileCheck --check-prefix=ABS %s

; RUN: llc -march=aie4 -O0 -relocation-model=pic %s --filetype=obj -o %t.o
; RUN: llvm-objdump -dr --triple=aie4 %t.o | FileCheck --check-prefix=PIC %s

; Test multiple calls - different formats based on context
; ABS-LABEL: test_multiple
; ABS: jl #0x0
; ABS-NEXT: R_AIE_23 foo
; ABS: jl #0x0
; ABS-NEXT: R_AIE_24 bar
; ABS: jl #0x0
; ABS-NEXT: R_AIE_24 baz

; PIC-LABEL: test_multiple
; PIC: jl pc[#0x0]
; PIC-NEXT: R_AIE_31 foo
; PIC: jl pc[#0x0]
; PIC-NEXT: R_AIE_32 bar
; PIC: jl pc[#0x0]
; PIC-NEXT: R_AIE_32 baz

define i32 @test_multiple(i32 %x) {
entry:
  %call1 = call i32 @foo(i32 %x)
  %call2 = call i32 @bar(i32 %call1)
  %call3 = call i32 @baz(i32 %call2)
  ret i32 %call3
}

declare i32 @foo(i32)
declare i32 @bar(i32)
declare i32 @baz(i32)

