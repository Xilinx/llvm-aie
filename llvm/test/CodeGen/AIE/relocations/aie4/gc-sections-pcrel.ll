; RUN: llc -mtriple=aie4 -O0 -relocation-model=pic -function-sections -filetype=obj -o %t.o %s
; RUN: llvm-objdump -dr %t.o | FileCheck %s

; Test: PC-relative calls across function sections must emit relocations
; 
; CONTEXT: When using -ffunction-sections + --gc-sections, PC-relative references
; across sections MUST emit relocations so the linker can properly handle removed
; sections. This is critical for dead code elimination to work correctly.
;
; KEY INSIGHT from ELFObjectWriter.cpp line 1537:
;   For PC-relative fixups, isSymbolRefDifferenceFullyResolvedImpl returns:
;   - false (emit relocation) if symbols are in DIFFERENT sections
;   - true (resolve at assembly) if symbols are in SAME section AND local
;
; This test verifies that cross-section PC-relative calls emit relocations.

; CHECK-LABEL: Disassembly of section .text.caller:
; CHECK-LABEL: <caller>:
; CHECK: jl	pc[#0x0]
; CHECK-NEXT: R_AIE_{{[0-9]+}}	local_callee

; CHECK-LABEL: Disassembly of section .text.local_callee:
; CHECK-LABEL: <local_callee>:
; CHECK: ret	lr

; CHECK-LABEL: Disassembly of section .text.caller_with_branch:
; CHECK-LABEL: <caller_with_branch>:
; CHECK: jl	pc[#0x0]
; CHECK-NEXT: R_AIE_{{[0-9]+}}	local_callee

define void @caller() {
entry:
  call void @local_callee()
  ret void
}

define internal void @local_callee() {
entry:
  ret void
}

define void @caller_with_branch(i32 %cond) {
entry:
  %tobool = icmp ne i32 %cond, 0
  br i1 %tobool, label %target_block, label %fallthrough

target_block:
  call void @local_callee()
  ret void

fallthrough:
  ret void
}

; WHY THIS TEST IS IMPORTANT:
; Without relocations, if local_callee's section is removed by --gc-sections,
; the PC-relative offset would be invalid, causing runtime crashes or linker errors.
; The relocations ensure the linker knows about the cross-section dependencies.

