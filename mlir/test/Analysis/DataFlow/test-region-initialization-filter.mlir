// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// Copyright 2026 Advanced Micro Devices, Inc. or its affiliates

// RUN: mlir-opt %s -test-written-to -o /dev/null | FileCheck %s --check-prefix=ALL
// RUN: mlir-opt %s -test-written-to='skip-tagged-regions=true' -o /dev/null | FileCheck %s --check-prefix=FILTERED

func.func @skip_one_region(%cond: i1, %out: memref<i32>) {
  scf.if %cond {
    // ALL-LABEL: test_tag: inside
    // ALL: result #0: [inside_write]
    // FILTERED-LABEL: test_tag: inside
    // FILTERED: result #0: no state
    %inside = arith.constant {tag = "inside"} 0 : i32
    memref.store %inside, %out[] {tag_name = "inside_write"} : memref<i32>
  } {skip_regions}

  // ALL-LABEL: test_tag: outside
  // ALL: result #0: [outside_write]
  // FILTERED-LABEL: test_tag: outside
  // FILTERED: result #0: [outside_write]
  %outside = arith.constant {tag = "outside"} 1 : i32
  memref.store %outside, %out[] {tag_name = "outside_write"} : memref<i32>
  return
}
