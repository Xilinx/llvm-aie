// RUN: mlir-opt %s -test-dialect-conversion-pdll -verify-diagnostics | FileCheck %s

// CHECK-LABEL: @TestSingleConversion
func.func @TestSingleConversion() {
  // CHECK: %[[CAST:.*]] = "test.cast"() : () -> f64
  // CHECK-NEXT: "test.return"(%[[CAST]]) : (f64) -> ()
  %result = "test.cast"() : () -> (i64)
  "test.return"(%result) : (i64) -> ()
}

// CHECK-LABEL: @TestLingeringConversion
func.func @TestLingeringConversion() -> i64 {
  // CHECK: %[[ORIG_CAST:.*]] = "test.cast"() : () -> f64
  // CHECK: %[[MATERIALIZE_CAST:.*]] = builtin.unrealized_conversion_cast %[[ORIG_CAST]] : f64 to i64
  // CHECK-NEXT: return %[[MATERIALIZE_CAST]] : i64
  %result = "test.cast"() : () -> (i64)
  return %result : i64
}

// CHECK-LABEL: @TestConditionalRewriteFailure
func.func @TestConditionalRewriteFailure() {
  // CHECK: "test.cast"() : () -> f64
  // expected-remark @+1 {{attempting conditional rewrite}}
  %float = "test.select_recovery"() {condition = 1.0 : f32} : () -> i64
  // CHECK-NEXT: "test.cast"() : () -> f64
  // expected-remark @+1 {{attempting conditional rewrite}}
  %string = "test.select_recovery"() {condition = "not a bool"} : () -> i64
  // CHECK-NEXT: "test.cast"() : () -> f64
  // expected-remark @+1 {{attempting conditional rewrite}}
  %zero = "test.select_recovery"() {condition = 0 : i32} : () -> i64
  // CHECK-NEXT: "test.cast"() : () -> f64
  // expected-remark @+1 {{attempting conditional rewrite}}
  %positive = "test.select_recovery"() {condition = 42 : ui64} : () -> i64
  // CHECK-NEXT: "test.cast"() : () -> f64
  // expected-remark @+1 {{attempting conditional rewrite}}
  %negative = "test.select_recovery"() {condition = -3 : si32} : () -> i64
  // CHECK-NEXT: "test.cast"() : () -> f64
  // expected-remark @+1 {{attempting conditional rewrite}}
  %wide = "test.select_recovery"() {condition = 1267650600228229401496703205376 : i128} : () -> i64
  return
}

// Neither failed dictionary may leak a value attribute into the fallback.
// CHECK-LABEL: @TestDictionaryRewriteFailure
func.func @TestDictionaryRewriteFailure() {
  // CHECK: "test.cast"() : () -> f64
  // expected-remark @+1 {{attempting dictionary rewrite}}
  %integer = "test.dictionary_recovery"() {key = 1 : i32} : () -> i64
  // CHECK-NEXT: "test.cast"() : () -> f64
  // expected-remark @+1 {{attempting dictionary rewrite}}
  %empty = "test.dictionary_recovery"() {key = ""} : () -> i64
  // CHECK-NEXT: return
  return
}
