// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// Modifications (c) Copyright 2026 Advanced Micro Devices, Inc. or its
// affiliates

// RUN: mlir-opt -convert-pdl-to-pdl-interp %s | FileCheck %s

pdl.pattern @unconstrained : benefit(1) {
  %input = operand
  %root = operation "test.root"(%input : !pdl.value)
  rewrite %root {
    erase %root
  }
}

pdl.pattern @constrained : benefit(2) {
  %input = operand
  %root = operation "test.root"(%input : !pdl.value)
  apply_native_constraint "check_root"(%root : !pdl.operation)
  rewrite %root {
    %replacement = operation "test.specialized"(%input : !pdl.value)
    replace %root with %replacement
  }
}

// The two patterns share a root. Lowering the branch that checks the root
// constraint must preserve the root location for the other branch.
// CHECK-LABEL: pdl_interp.func @matcher(
// CHECK-SAME: [[ROOT:%[a-zA-Z0-9_]+]]: !pdl.operation)
// CHECK: pdl_interp.record_match @rewriters::@unconstrained(
// CHECK-SAME: loc({{\[}}[[ROOT]]])
// CHECK: pdl_interp.apply_constraint "check_root"([[ROOT]] : !pdl.operation)
// CHECK: pdl_interp.record_match @rewriters::@constrained(
// CHECK-SAME: loc({{\[}}[[ROOT]]])
