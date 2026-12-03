//===- aie4a-abi-mx6-unaligned-types.cpp -------------------*- C++ -*-===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//

// RUN: %clang %s --target=aie4a -nostdlibinc -S -emit-llvm -o - | FileCheck %s

extern "C" {

// CHECK-LABEL: define dso_local void @pass_v128mx6_unaligned(
// CHECK-SAME: ptr [[P:%.*]]) #[[ATTR0:[0-9]+]]
void pass_v128mx6_unaligned(v128mx6_unaligned *p){}

// CHECK-LABEL: define dso_local ptr @ret_v128mx6_unaligned(
// CHECK-SAME: ptr [[P:%.*]]) #[[ATTR0]]
v128mx6_unaligned *ret_v128mx6_unaligned(v128mx6_unaligned *p) { return p; }

// CHECK-LABEL: define dso_local void @pass_v128mx6b_unaligned(
// CHECK-SAME: ptr [[P:%.*]]) #[[ATTR0]]
void pass_v128mx6b_unaligned(v128mx6b_unaligned *p){}

// CHECK-LABEL: define dso_local ptr @ret_v128mx6b_unaligned(
// CHECK-SAME: ptr [[P:%.*]]) #[[ATTR0]]
v128mx6b_unaligned *ret_v128mx6b_unaligned(v128mx6b_unaligned *p) { return p; }

}
