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

; Test unconditional jump (local labels generate relocations to .LBB labels)
; ABS-LABEL: test_jump
; ABS: j #0x0
; ABS-NEXT: R_AIE_18 .LBB0_1

; PIC-LABEL: test_jump
; PIC: j pc[#{{.*}}]

define void @test_jump() {
entry:
  br label %target

target:
  ret void
}

; Test conditional jump (jnz) - calls external, generates relocations
; ABS-LABEL: test_cond_jump
; ABS: jl #0x0
; ABS-NEXT: R_AIE_18 external

; PIC-LABEL: test_cond_jump
; PIC: jl pc[#0x0]
; PIC-NEXT: R_AIE_26 external

define void @test_cond_jump(i32 %val) {
entry:
  %cmp = icmp ne i32 %val, 0
  br i1 %cmp, label %then, label %end

then:
  call void @external()
  br label %end

end:
  ret void
}

; Test conditional jump (jz) - calls external, generates relocations
; ABS-LABEL: test_jz
; ABS: jl #0x0
; ABS-NEXT: R_AIE_18 external

; PIC-LABEL: test_jz
; PIC: jl pc[#0x0]
; PIC-NEXT: R_AIE_26 external

define void @test_jz(i32 %val) {
entry:
  %cmp = icmp eq i32 %val, 0
  br i1 %cmp, label %then, label %end

then:
  call void @external()
  br label %end

end:
  ret void
}

declare void @external()

