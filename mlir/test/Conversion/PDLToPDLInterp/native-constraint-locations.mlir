// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// Modifications (c) Copyright 2026 Advanced Micro Devices, Inc. or its
// affiliates

// RUN: mlir-opt -split-input-file -convert-pdl-to-pdl-interp -mlir-print-debuginfo -mlir-print-local-scope %s | FileCheck %s

pdl.pattern @one : benefit(1) {
  %root = operation "test.root"
  apply_native_constraint "shared"(%root : !pdl.operation) loc("one.pdll":7:3)
  apply_native_constraint "single"(%root : !pdl.operation) loc("one.pdll":8:3)
  rewrite %root {
    erase %root
  }
}

pdl.pattern @two : benefit(1) {
  %root = operation "test.root"
  apply_native_constraint "shared"(%root : !pdl.operation) loc("two.pdll":8:3)
  rewrite %root {
    erase %root
  }
}

// CHECK: pdl_interp.apply_constraint "shared"
// CHECK-SAME: loc(fused["one.pdll":7:3, "two.pdll":8:3])
// CHECK: pdl_interp.apply_constraint "single"
// CHECK-SAME: loc("one.pdll":8:3)
// CHECK-NOT: pdl_interp.apply_constraint

// -----

pdl.pattern @match_a : benefit(1) {
  %root = operation "test.a"
  apply_native_constraint "shared"(%root : !pdl.operation) loc("a.pdll":7:3)
  rewrite %root {
    erase %root
  }
}

pdl.pattern @match_b : benefit(1) {
  %root = operation "test.b"
  apply_native_constraint "shared"(%root : !pdl.operation) loc("b.pdll":8:3)
  rewrite %root {
    erase %root
  }
}

// CHECK-LABEL: pdl_interp.switch_operation_name
// CHECK-DAG: pdl_interp.apply_constraint "shared"{{.*}}loc("a.pdll":7:3)
// CHECK-DAG: pdl_interp.apply_constraint "shared"{{.*}}loc("b.pdll":8:3)
