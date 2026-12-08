// RUN: mlir-opt -convert-pdl-to-pdl-interp -mlir-print-debuginfo -mlir-print-local-scope %s | FileCheck %s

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
