//===- MXStructToValueTypeTest.cpp ------------***------------------------===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2025-2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//

#include "llvm/CodeGen/ValueTypes.h"
#include "llvm/IR/DerivedTypes.h"
#include "llvm/IR/LLVMContext.h"
#include "gtest/gtest.h"

using namespace llvm;

namespace {

TEST(ValueTypesTest, AIEMXStructReturnsCorrectValueType1) {
  LLVMContext Context;
  StructType *STy = StructType::create(Context, "struct.v32mxint8_ebs8");
  MVT ResultMVT = MVT::getVT(STy, /*HandleUnknown=*/true);
  EXPECT_EQ(ResultMVT, MVT::i288);
}

TEST(ValueTypesTest, AIEMXStructReturnsCorrectValueType2) {
  LLVMContext Context;
  StructType *STy = StructType::create(Context, "struct.v64mxint8_ebs8");

  MVT ResultMVT = MVT::getVT(STy, /*HandleUnknown=*/true);
  EXPECT_EQ(ResultMVT, MVT::i576);
}

TEST(ValueTypesTest, AIEMXStructReturnsCorrectValueType3) {
  LLVMContext Context;
  StructType *STy = StructType::create(Context, "struct.v128mxint8_ebs8");

  MVT ResultMVT = MVT::getVT(STy, /*HandleUnknown=*/true);
  EXPECT_EQ(ResultMVT, MVT::i1152);
}

TEST(ValueTypesTest, AIEMXStructReturnsCorrectValueType4) {
  LLVMContext Context;
  StructType *STy = StructType::create(Context, "struct.v32mxint8_ebs16");

  MVT ResultMVT = MVT::getVT(STy, /*HandleUnknown=*/true);
  EXPECT_EQ(ResultMVT, MVT::i288);
}

TEST(ValueTypesTest, AIEMXStructReturnsCorrectValueType5) {
  LLVMContext Context;
  StructType *STy = StructType::create(Context, "struct.v64mxint8_ebs16");

  MVT ResultMVT = MVT::getVT(STy, /*HandleUnknown=*/true);
  EXPECT_EQ(ResultMVT, MVT::i576);
}

TEST(ValueTypesTest, AIEMXStructReturnsCorrectValueType6) {
  LLVMContext Context;
  StructType *STy = StructType::create(Context, "struct.v128mxint8_ebs16");

  MVT ResultMVT = MVT::getVT(STy, /*HandleUnknown=*/true);
  EXPECT_EQ(ResultMVT, MVT::i1152);
}

TEST(ValueTypesTest, AIEMXStructReturnsCorrectValueType7) {
  LLVMContext Context;
  StructType *STy = StructType::create(Context, "struct.v32mxint8_ebs32");

  MVT ResultMVT = MVT::getVT(STy, /*HandleUnknown=*/true);
  EXPECT_EQ(ResultMVT, MVT::i288);
}

TEST(ValueTypesTest, AIEMXStructReturnsCorrectValueType8) {
  LLVMContext Context;
  StructType *STy = StructType::create(Context, "struct.v64mxint8_ebs32");

  MVT ResultMVT = MVT::getVT(STy, /*HandleUnknown=*/true);
  EXPECT_EQ(ResultMVT, MVT::i576);
}

TEST(ValueTypesTest, AIEMXStructReturnsCorrectValueType9) {
  LLVMContext Context;
  StructType *STy = StructType::create(Context, "struct.v128mxint8_ebs32");

  MVT ResultMVT = MVT::getVT(STy, /*HandleUnknown=*/true);
  EXPECT_EQ(ResultMVT, MVT::i1152);
}

TEST(ValueTypesTest, AIEMXStructReturnsCorrectValueType10) {
  LLVMContext Context;
  StructType *STy = StructType::create(Context, "struct.v32mxfp8");

  MVT ResultMVT = MVT::getVT(STy, /*HandleUnknown=*/true);
  EXPECT_EQ(ResultMVT, MVT::i264);
}

TEST(ValueTypesTest, AIEMXStructReturnsCorrectValueType11) {
  LLVMContext Context;
  StructType *STy = StructType::create(Context, "struct.v64mxfp8");

  MVT ResultMVT = MVT::getVT(STy, /*HandleUnknown=*/true);
  EXPECT_EQ(ResultMVT, MVT::i528);
}

TEST(ValueTypesTest, AIEMXStructReturnsCorrectValueType12) {
  LLVMContext Context;
  StructType *STy = StructType::create(Context, "struct.v128mxfp8");

  MVT ResultMVT = MVT::getVT(STy, /*HandleUnknown=*/true);
  EXPECT_EQ(ResultMVT, MVT::i1056);
}

TEST(ValueTypesTest, AIEMXStructReturnsCorrectValueType13) {
  LLVMContext Context;
  StructType *STy = StructType::create(Context, "struct.v32mxfp6");

  MVT ResultMVT = MVT::getVT(STy, /*HandleUnknown=*/true);
  EXPECT_EQ(ResultMVT, MVT::i264);
}

TEST(ValueTypesTest, AIEMXStructReturnsCorrectValueType14) {
  LLVMContext Context;
  StructType *STy = StructType::create(Context, "struct.v64mxfp6");

  MVT ResultMVT = MVT::getVT(STy, /*HandleUnknown=*/true);
  EXPECT_EQ(ResultMVT, MVT::i528);
}

TEST(ValueTypesTest, AIEMXStructReturnsCorrectValueType15) {
  LLVMContext Context;
  StructType *STy = StructType::create(Context, "struct.v128mxfp6");

  MVT ResultMVT = MVT::getVT(STy, /*HandleUnknown=*/true);
  EXPECT_EQ(ResultMVT, MVT::i1056);
}

TEST(ValueTypesTest, AIEMXStructReturnsCorrectValueType16) {
  LLVMContext Context;
  StructType *STy = StructType::create(Context, "struct.v32mxfp4");

  MVT ResultMVT = MVT::getVT(STy, /*HandleUnknown=*/true);
  EXPECT_EQ(ResultMVT, MVT::i264);
}

TEST(ValueTypesTest, AIEMXStructReturnsCorrectValueType17) {
  LLVMContext Context;
  StructType *STy = StructType::create(Context, "struct.v64mxfp4");

  MVT ResultMVT = MVT::getVT(STy, /*HandleUnknown=*/true);
  EXPECT_EQ(ResultMVT, MVT::i528);
}

TEST(ValueTypesTest, AIEMXStructReturnsCorrectValueType18) {
  LLVMContext Context;
  StructType *STy = StructType::create(Context, "struct.v128mxfp4");

  MVT ResultMVT = MVT::getVT(STy, /*HandleUnknown=*/true);
  EXPECT_EQ(ResultMVT, MVT::i1056);
}

TEST(ValueTypesTest, NonAIEMXStructReturnsOtherValueType) {
  LLVMContext Context;
  StructType *STy = StructType::create(Context, "struct.random");

  MVT ResultMVT = MVT::getVT(STy, /*HandleUnknown=*/true);
  EXPECT_EQ(ResultMVT, MVT::Other);
}

} // end anonymous namespace
