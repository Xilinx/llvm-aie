// RUN: mlir-opt %s -test-pdll-pass 2> %t | FileCheck %s
// RUN: FileCheck %s --check-prefix=EAGER < %t

// Both alternatives must run on successful matches and rewrites. The matcher
// may reschedule native constraints, so only check presence, not callback order
// or the number of invocations.
// EAGER-DAG: eager match alternative "match-true": 7 : i32
// EAGER-DAG: eager match alternative "match-true": "fallback"
// EAGER-DAG: eager match alternative "match-false": 7 : i32
// EAGER-DAG: eager match alternative "match-false": "fallback"
// EAGER-DAG: eager rewrite alternative "rewrite-true": 7 : i32
// EAGER-DAG: eager rewrite alternative "rewrite-true": "fallback"
// EAGER-DAG: eager rewrite alternative "rewrite-false": 7 : i32
// EAGER-DAG: eager rewrite alternative "rewrite-false": "fallback"

// CHECK-LABEL: func @simpleTest
func.func @simpleTest() {
  // CHECK: test.success
  "test.simple"() : () -> ()
  return
}

// CHECK-LABEL: func @testImportedInterface
func.func @testImportedInterface() -> i1 {
  // CHECK: test.non_cast
  // CHECK: test.success
  "test.non_cast"() : () -> ()
  %value = "builtin.unrealized_conversion_cast"() : () -> (i1)
  return %value : i1
}

// CHECK-LABEL: func @test_builtin
func.func @test_builtin() {
  // CHECK: test.success
  // CHECK: test.equals_neg
  "test.equals"() { val = 4 : i32 }: () -> ()
  "test.equals_neg"() { val = 4 : i32 }: () -> ()
  return
}

// The alternatives intentionally have different MLIR attribute types.
// CHECK-LABEL: func @select_match
func.func @select_match() {
  // CHECK-NEXT: "test.success"() {value = 7 : i32}
  "test.select_match"() {
    case = "match-true", condition = true, true_value = 7 : i32,
    false_value = "fallback", expected = 7 : i32
  } : () -> ()
  // CHECK-NEXT: "test.success"() {value = "fallback"}
  "test.select_match"() {
    case = "match-false", condition = false, true_value = 7 : i32,
    false_value = "fallback", expected = "fallback"
  } : () -> ()
  // CHECK-NEXT: return
  return
}

// CHECK-LABEL: func @select_rewrite
func.func @select_rewrite() {
  // CHECK-NEXT: "test.success"() {value = 7 : i32}
  "test.select_rewrite"() {
    case = "rewrite-true", condition = true, true_value = 7 : i32,
    false_value = "fallback"
  } : () -> ()
  // CHECK-NEXT: "test.success"() {value = "fallback"}
  "test.select_rewrite"() {
    case = "rewrite-false", condition = false, true_value = 7 : i32,
    false_value = "fallback"
  } : () -> ()
  // CHECK-NEXT: return
  return
}

// CHECK-LABEL: func @select_unselected_match_failure
func.func @select_unselected_match_failure() {
  // CHECK-NEXT: "test.select_unselected_false_failure"()
  "test.select_unselected_false_failure"() : () -> ()
  // CHECK-NEXT: "test.select_unselected_true_failure"()
  "test.select_unselected_true_failure"() : () -> ()
  // CHECK-NEXT: return
  return
}

// Exercise right-associative nesting and three different result types.
// CHECK-LABEL: func @select_nested
func.func @select_nested() {
  // CHECK-NEXT: "test.success"() {value = 1 : i32}
  "test.select_nested"() {outer = true, inner = false} : () -> ()
  // CHECK-NEXT: "test.success"() {value = "nested"}
  "test.select_nested"() {outer = false, inner = true} : () -> ()
  // CHECK-NEXT: "test.success"() {value = 2 : i64}
  "test.select_nested"() {outer = false, inner = false} : () -> ()
  // CHECK-NEXT: return
  return
}

// Non-boolean attributes must fail the constraint without asserting or
// replacing the operation.
// CHECK-LABEL: func @select_invalid_match_condition
func.func @select_invalid_match_condition() {
  // CHECK-NEXT: "test.select_invalid_match"() {condition = 1.000000e+00 : f32}
  "test.select_invalid_match"() {condition = 1.0 : f32} : () -> ()
  // CHECK-NEXT: "test.select_invalid_match"() {condition = "not a bool"}
  "test.select_invalid_match"() {condition = "not a bool"} : () -> ()
  // CHECK-NEXT: "test.select_invalid_match"() {condition = 0 : i32}
  "test.select_invalid_match"() {condition = 0 : i32} : () -> ()
  // CHECK-NEXT: "test.select_invalid_match"() {condition = 42 : ui64}
  "test.select_invalid_match"() {condition = 42 : ui64} : () -> ()
  // CHECK-NEXT: "test.select_invalid_match"() {condition = -3 : si32}
  "test.select_invalid_match"() {condition = -3 : si32} : () -> ()
  // CHECK-NEXT: "test.select_invalid_match"() {condition = 1267650600228229401496703205376 : i128}
  "test.select_invalid_match"() {
    condition = 1267650600228229401496703205376 : i128
  } : () -> ()
  // CHECK-NEXT: return
  return
}

// CHECK-LABEL: func @concat_strings
func.func @concat_strings() {
  // CHECK-NEXT: "test.success"() {value = "Hello world!"}
  "test.concat_literal"() : () -> ()
  // CHECK-NEXT: "test.success"() {value = "Hello world!"}
  "test.concat_match"() {lhs = "Hello ", rhs = "world!"} : () -> ()
  // CHECK-NEXT: "test.success"() {value = "suffix"}
  "test.concat_match"() {lhs = "", rhs = "suffix"} : () -> ()
  // CHECK-NEXT: "test.success"() {value = "Hello world!"}
  "test.concat_rewrite"() {lhs = "Hello ", rhs = "world!"} : () -> ()
  // CHECK-NEXT: "test.success"() {value = "prefix"}
  "test.concat_rewrite"() {lhs = "prefix", rhs = ""} : () -> ()
  // CHECK-NEXT: "test.success"() {value = ""}
  "test.concat_rewrite"() {lhs = "", rhs = ""} : () -> ()
  // CHECK-NEXT: return
  return
}

// CHECK-LABEL: func @concat_mixed_types
func.func @concat_mixed_types() {
  // CHECK-NEXT: "test.concat_match"() {lhs = "value", rhs = 1 : i32}
  "test.concat_match"() {lhs = "value", rhs = 1 : i32} : () -> ()
  // CHECK-NEXT: "test.concat_match"() {lhs = 1 : i32, rhs = "value"}
  "test.concat_match"() {lhs = 1 : i32, rhs = "value"} : () -> ()
  // CHECK-NEXT: return
  return
}

// CHECK-LABEL: func @dictionary_match
func.func @dictionary_match() {
  // CHECK-NEXT: "test.success"() {value = {called = 3 : i32, collision = 7 : i32, literal = 1 : i32, nested = {"quote\22key" = {variable}}, prefix_tail = 4 : i32, unit, unit_tail, variable = 2 : i32, yes = 5 : i32}}
  "test.dictionary_match"() {
    key = "variable", suffix = "tail", condition = true,
    expected = {
      literal = 1 : i32, variable = 2 : i32, called = 3 : i32,
      prefix_tail = 4 : i32, yes = 5 : i32, collision = 7 : i32,
      unit, unit_tail, nested = {"quote\"key" = {variable}}
    }
  } : () -> ()
  // CHECK-NEXT: "test.success"() {value = {called = 3 : i32, collision = 7 : i32, literal = 1 : i32, nested = {"quote\22key" = {variable}}, no = 5 : i32, prefix_tail = 4 : i32, unit, unit_tail, variable = 2 : i32}}
  "test.dictionary_match"() {
    key = "variable", suffix = "tail", condition = false,
    expected = {
      literal = 1 : i32, variable = 2 : i32, called = 3 : i32,
      prefix_tail = 4 : i32, no = 5 : i32, collision = 7 : i32,
      unit, unit_tail, nested = {"quote\"key" = {variable}}
    }
  } : () -> ()
  // CHECK-NEXT: return
  return
}

// CHECK-LABEL: func @dictionary_rewrite
func.func @dictionary_rewrite() {
  // CHECK-NEXT: "test.success"() {value = {called = 3 : i32, collision = 7 : i32, literal = 1 : i32, nested = {"quote\22key" = {variable}}, prefix_tail = 4 : i32, unit, unit_tail, variable = 2 : i32, yes = 5 : i32}}
  "test.dictionary_rewrite"() {
    key = "variable", suffix = "tail", condition = true
  } : () -> ()
  // CHECK-NEXT: "test.success"() {value = {called = 3 : i32, collision = 7 : i32, literal = 1 : i32, nested = {"quote\22key" = {variable}}, no = 5 : i32, prefix_tail = 4 : i32, unit, unit_tail, variable = 2 : i32}}
  "test.dictionary_rewrite"() {
    key = "variable", suffix = "tail", condition = false
  } : () -> ()
  // CHECK-NEXT: return
  return
}

// Invalid keys must fail the match without producing a replacement.
// CHECK-LABEL: func @dictionary_invalid_match_key
func.func @dictionary_invalid_match_key() {
  // CHECK-NEXT: "test.dictionary_invalid_match"() {key = 1 : i32}
  "test.dictionary_invalid_match"() {key = 1 : i32} : () -> ()
  // CHECK-NEXT: "test.dictionary_invalid_match"() {key = ""}
  "test.dictionary_invalid_match"() {key = ""} : () -> ()
  // CHECK-NEXT: return
  return
}
