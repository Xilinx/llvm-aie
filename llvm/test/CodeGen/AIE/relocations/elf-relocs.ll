;
; This file is licensed under the Apache License v2.0 with LLVM Exceptions.
; See https://llvm.org/LICENSE.txt for license information.
; SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
;
; (c) Copyright 2023-2025 Advanced Micro Devices, Inc. or its affiliates
; RUN: llc -mtriple=aie %s --filetype=obj -o - | \
; RUN:   llvm-readobj -r - | FileCheck %s --check-prefixes=AIE,AIE1
; RUN: llc -mtriple=aie2 %s --filetype=obj -o - | \
; RUN:   llvm-readobj -r - | FileCheck %s --check-prefixes=AIE,AIE2
; RUN: llc -mtriple=aie2p %s --filetype=obj -o - | \
; RUN:   llvm-readobj -r - | FileCheck %s --check-prefixes=AIE,AIE2P
; RUN: llc -mtriple=aie2ps %s --filetype=obj -o - | \
; RUN:   llvm-readobj -r - | FileCheck %s --check-prefixes=AIE,AIE2PS
; RUN: llc -mtriple=aie4 %s --filetype=obj -o - | \
; RUN:   llvm-readobj -r - | FileCheck %s --check-prefixes=AIE,AIE4

; AIE:  Relocations [
; AIE:    Section (4) .rela.data.align.4 {
; AIE1:     0x0 R_AIE_72 x 0x0
; AIE2:     0x0 R_AIE_50 x 0x0
; AIE2P:    0x0 R_AIE_62 x 0x0
; AIE2PS:   0x0 R_AIE_135 x 0x0
; AIE4:     0x0 R_AIE_57 x 0x0
; AIE:    }
; AIE:  ]

@x = external dso_local global i32, align 4
@p = dso_local global i32* @x, align 4
