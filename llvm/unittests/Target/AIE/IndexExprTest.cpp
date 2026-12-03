//===- IndexExprTest.cpp - Unit tests for AIEIndexExpr ----------*- C++ -*-===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//

#include "AIEIndexExpr.h"
#include "AIETestTarget.h"
#include "llvm/CodeGen/MachineBasicBlock.h"
#include "llvm/CodeGen/MachineFunction.h"
#include "llvm/CodeGen/MachineModuleInfo.h"
#include "llvm/IR/DerivedTypes.h"
#include "llvm/IR/Function.h"
#include "llvm/IR/LLVMContext.h"
#include "llvm/IR/Module.h"
#include "llvm/Support/Casting.h"
#include "gtest/gtest.h"
#include <cstdint>
#include <limits>

using namespace llvm;
using namespace llvm::AIE;

class IndexExprTest : public ::testing::Test {
protected:
  IndexExprContext Ctx;

  /// The expressions only compare and number blocks, so the function holding
  /// them stays empty. Declaration order matters: MF refers to Mod and MMI.
  LLVMContext LLVMCtx;
  Module Mod{"IndexExprTest", LLVMCtx};
  TargetMachine *TM = createAIETestTargetMachine();
  std::unique_ptr<MachineModuleInfo> MMI;
  std::unique_ptr<MachineFunction> MF;

  const MachineBasicBlock *BB1 = nullptr;
  const MachineBasicBlock *BB2 = nullptr;
  const MachineBasicBlock *BB3 = nullptr;
  const MachineBasicBlock *BB4 = nullptr;
  const MachineBasicBlock *BB5 = nullptr;

  void SetUp() override {
    auto *Ty = FunctionType::get(Type::getVoidTy(LLVMCtx), false);
    auto *F =
        Function::Create(Ty, GlobalValue::ExternalLinkage, "index_expr", &Mod);
    MMI = std::make_unique<MachineModuleInfo>(TM);
    MF = std::make_unique<MachineFunction>(*F, *TM, *TM->getSubtargetImpl(*F),
                                           MMI->getContext(),
                                           /*FunctionNum=*/0);
    // Blocks are numbered when they enter the function, not when created.
    for (const MachineBasicBlock **BB : {&BB1, &BB2, &BB3, &BB4, &BB5}) {
      MachineBasicBlock *New = MF->CreateMachineBasicBlock();
      MF->push_back(New);
      *BB = New;
    }
  }

  /// Check areDisjoint in both argument orderings.
  void expectDisjoint(const IndexExpr &A, const IndexExpr &B, bool Expected) {
    EXPECT_EQ(areDisjoint(A, B), Expected);
    EXPECT_EQ(areDisjoint(B, A), Expected);
  }

  void expectDisjoint(const IndexExpr &A, const IndexExpr &B,
                      IndexIterationDomain Domain, bool Expected) {
    EXPECT_EQ(areDisjoint(A, B, Domain), Expected);
    EXPECT_EQ(areDisjoint(B, A, Domain), Expected);
  }
};

// -----------------------------------------------------------------------
// Constant
// -----------------------------------------------------------------------

TEST_F(IndexExprTest, ConstantCreation) {
  const IndexExpr *C5 = Ctx.getConstant(5);
  ASSERT_NE(C5, nullptr);
  ASSERT_TRUE(isa<ConstantIndex>(C5));
  EXPECT_EQ(cast<ConstantIndex>(C5)->getValue().value(), 5);
  EXPECT_NE(cast<ConstantIndex>(C5)->getValue().value(), 4);
}

TEST_F(IndexExprTest, ConstantNormalization) {
  // Positive overflow wraps.
  EXPECT_EQ(cast<ConstantIndex>(Ctx.getConstant(35))->getValue().value(), 3);
  // Negative values wrap.
  EXPECT_EQ(cast<ConstantIndex>(Ctx.getConstant(-1))->getValue().value(), 31);
}

TEST_F(IndexExprTest, ConstantDeduplication) {
  // Pointer comparison: the cache returns the same object for the same
  // normalized value.
  EXPECT_EQ(Ctx.getConstant(5), Ctx.getConstant(5));
  EXPECT_EQ(Ctx.getConstant(5), Ctx.getConstant(37)); // 37 mod 32 = 5
  EXPECT_EQ(Ctx.getConstant(-1), Ctx.getConstant(31));
  EXPECT_NE(Ctx.getConstant(5), Ctx.getConstant(6));
}

// -----------------------------------------------------------------------
// Unknown
// -----------------------------------------------------------------------

TEST_F(IndexExprTest, UnknownAlwaysFresh) {
  const IndexExpr *U1 = Ctx.getUnknown();
  const IndexExpr *U2 = Ctx.getUnknown();
  ASSERT_NE(U1, nullptr);
  ASSERT_NE(U2, nullptr);
  EXPECT_TRUE(isa<UnknownIndex>(U1));
  EXPECT_TRUE(isa<UnknownIndex>(U2));
  EXPECT_NE(U1, U2);
}

// -----------------------------------------------------------------------
// Addition canonicalization
// -----------------------------------------------------------------------

TEST_F(IndexExprTest, AdditionZeroOffset) {
  const IndexExpr *U = Ctx.getUnknown();
  EXPECT_EQ(Ctx.getAddition(U, 0), U);
}

TEST_F(IndexExprTest, AdditionIntoConstant) {
  const IndexExpr *Result = Ctx.getAddition(Ctx.getConstant(3), 5);
  ASSERT_TRUE(isa<ConstantIndex>(Result));
  EXPECT_EQ(cast<ConstantIndex>(Result)->getValue().value(), 8);
}

TEST_F(IndexExprTest, AdditionIntoConstantWraps) {
  const IndexExpr *Result = Ctx.getAddition(Ctx.getConstant(30), 5);
  ASSERT_TRUE(isa<ConstantIndex>(Result));
  EXPECT_EQ(cast<ConstantIndex>(Result)->getValue().value(), 3);
}

TEST_F(IndexExprTest, AdditionFlattenNested) {
  const IndexExpr *U = Ctx.getUnknown();
  const IndexExpr *A1 = Ctx.getAddition(U, 3);
  const IndexExpr *A2 = Ctx.getAddition(A1, 5);
  // Should flatten to Addition(U, 8)
  ASSERT_TRUE(isa<AdditionIndex>(A2));
  EXPECT_EQ(cast<AdditionIndex>(A2)->getBase(), U);
  EXPECT_EQ(cast<AdditionIndex>(A2)->getOffset().value(), 8);
}

TEST_F(IndexExprTest, AdditionFlattenCollapsesToBase) {
  const IndexExpr *U = Ctx.getUnknown();
  const IndexExpr *A1 = Ctx.getAddition(U, 10);
  EXPECT_NE(A1, U);
  const IndexExpr *A2 = Ctx.getAddition(A1, 22); // 10 + 22 = 32 mod 32 = 0
  EXPECT_EQ(A2, U);
}

TEST_F(IndexExprTest, AdditionPushThroughLinear) {
  const IndexExpr *C = Ctx.getConstant(2);
  const IndexExpr *L = Ctx.getLinear(C, 3, BB1);
  const IndexExpr *Result = Ctx.getAddition(L, 4);
  // Should become Linear(Constant(6), 3, BB1)
  ASSERT_TRUE(isa<LinearIndex>(Result));
  const auto *LR = cast<LinearIndex>(Result);
  EXPECT_EQ(LR->getStride().value(), 3);
  EXPECT_EQ(LR->getOrigin(), BB1);
  ASSERT_TRUE(isa<ConstantIndex>(LR->getBase()));
  EXPECT_EQ(cast<ConstantIndex>(LR->getBase())->getValue().value(), 6);
}

TEST_F(IndexExprTest, AdditionPushThroughLinearUnknownBase) {
  const IndexExpr *U = Ctx.getUnknown();
  const IndexExpr *L = Ctx.getLinear(U, 3, BB1);
  const IndexExpr *Result = Ctx.getAddition(L, 4);
  // Should become Linear(Addition(U, 4), 3, BB1)
  ASSERT_TRUE(isa<LinearIndex>(Result));
  const auto *LR = cast<LinearIndex>(Result);
  EXPECT_EQ(LR->getStride().value(), 3);
  EXPECT_EQ(LR->getOrigin(), BB1);
  ASSERT_TRUE(isa<AdditionIndex>(LR->getBase()));
  EXPECT_EQ(cast<AdditionIndex>(LR->getBase())->getBase(), U);
  EXPECT_EQ(cast<AdditionIndex>(LR->getBase())->getOffset().value(), 4);
}

TEST_F(IndexExprTest, AdditionThroughNestedLinear) {
  const IndexExpr *C = Ctx.getConstant(0);
  const IndexExpr *L1 = Ctx.getLinear(C, 3, BB1);
  const IndexExpr *L2 = Ctx.getLinear(L1, 5, BB2);
  // Add offset to a doubly-nested Linear.
  const IndexExpr *Result = Ctx.getAddition(L2, 7);
  // Should push through both Linears to reach the Constant.
  // Linear(Linear(Constant(7), 3, BB1), 5, BB2)
  ASSERT_TRUE(isa<LinearIndex>(Result));
  const auto *Outer = cast<LinearIndex>(Result);
  EXPECT_EQ(Outer->getStride().value(), 5);
  EXPECT_EQ(Outer->getOrigin(), BB2);
  ASSERT_TRUE(isa<LinearIndex>(Outer->getBase()));
  const auto *Inner = cast<LinearIndex>(Outer->getBase());
  EXPECT_EQ(Inner->getStride().value(), 3);
  EXPECT_EQ(Inner->getOrigin(), BB1);
  ASSERT_TRUE(isa<ConstantIndex>(Inner->getBase()));
  EXPECT_EQ(cast<ConstantIndex>(Inner->getBase())->getValue().value(), 7);
}

TEST_F(IndexExprTest, AdditionDeduplication) {
  const IndexExpr *U = Ctx.getUnknown();
  // Pointer comparison: the cache returns the same object.
  EXPECT_EQ(Ctx.getAddition(U, 3), Ctx.getAddition(U, 3));
  EXPECT_NE(Ctx.getAddition(U, 3), Ctx.getAddition(U, 4));
}

TEST_F(IndexExprTest, AdditionOffsetWraps) {
  const IndexExpr *U = Ctx.getUnknown();
  const IndexExpr *A = Ctx.getAddition(U, 33);
  ASSERT_TRUE(isa<AdditionIndex>(A));
  EXPECT_EQ(cast<AdditionIndex>(A)->getOffset().value(), 1);
  EXPECT_EQ(A, Ctx.getAddition(U, 1));
}

// -----------------------------------------------------------------------
// Linear canonicalization
// -----------------------------------------------------------------------

TEST_F(IndexExprTest, LinearCreation) {
  const IndexExpr *C = Ctx.getConstant(2);
  const IndexExpr *L = Ctx.getLinear(C, 3, BB1);
  ASSERT_TRUE(isa<LinearIndex>(L));
  const auto *LE = cast<LinearIndex>(L);
  EXPECT_EQ(LE->getBase(), C);
  EXPECT_EQ(LE->getStride().value(), 3);
  EXPECT_EQ(LE->getOrigin(), BB1);
}

TEST_F(IndexExprTest, LinearZeroStrideIsIdentity) {
  const IndexExpr *C = Ctx.getConstant(5);
  EXPECT_EQ(Ctx.getLinear(C, 0, BB1), C);
}

TEST_F(IndexExprTest, LinearStrideMultipleOf32IsIdentity) {
  const IndexExpr *C = Ctx.getConstant(7);
  EXPECT_EQ(Ctx.getLinear(C, 32, BB1), C);
}

TEST_F(IndexExprTest, LinearStrideNormalizes) {
  const IndexExpr *C = Ctx.getConstant(0);
  const IndexExpr *L = Ctx.getLinear(C, 35, BB1);
  ASSERT_TRUE(isa<LinearIndex>(L));
  EXPECT_EQ(cast<LinearIndex>(L)->getStride().value(), 3);
}

TEST_F(IndexExprTest, LinearNegativeStride) {
  const IndexExpr *C = Ctx.getConstant(0);
  const IndexExpr *L = Ctx.getLinear(C, -3, BB1);
  ASSERT_TRUE(isa<LinearIndex>(L));
  // -3 mod 32 = 29
  EXPECT_EQ(cast<LinearIndex>(L)->getStride().value(), 29);
}

TEST_F(IndexExprTest, LinearDeduplication) {
  const IndexExpr *C = Ctx.getConstant(0);
  // Pointer comparison: the cache returns the same object.
  EXPECT_EQ(Ctx.getLinear(C, 3, BB1), Ctx.getLinear(C, 3, BB1));
}

// -----------------------------------------------------------------------
// areDisjoint -- same instance
// -----------------------------------------------------------------------

TEST_F(IndexExprTest, SameInstanceNotDisjoint) {
  const IndexExpr *C = Ctx.getConstant(5);
  expectDisjoint(*C, *C, false);
  const IndexExpr *U = Ctx.getUnknown();
  expectDisjoint(*U, *U, false);
}

// -----------------------------------------------------------------------
// areDisjoint -- Constant vs Constant
// -----------------------------------------------------------------------

TEST_F(IndexExprTest, ConstantSame) {
  expectDisjoint(*Ctx.getConstant(3), *Ctx.getConstant(3), false);
}

TEST_F(IndexExprTest, ConstantDifferent) {
  expectDisjoint(*Ctx.getConstant(3), *Ctx.getConstant(7), true);
}

// -----------------------------------------------------------------------
// areDisjoint -- Unknown-based
// -----------------------------------------------------------------------

TEST_F(IndexExprTest, DifferentUnknownsNotDisjoint) {
  expectDisjoint(*Ctx.getUnknown(), *Ctx.getUnknown(), false);
}

TEST_F(IndexExprTest, UnknownVsConstantNotDisjoint) {
  expectDisjoint(*Ctx.getUnknown(), *Ctx.getConstant(5), false);
}

TEST_F(IndexExprTest, SameUnknownDifferentOffsets) {
  const IndexExpr *U = Ctx.getUnknown();
  expectDisjoint(*Ctx.getAddition(U, 0), *Ctx.getAddition(U, 1), true);
}

TEST_F(IndexExprTest, SameUnknownSameOffset) {
  const IndexExpr *U = Ctx.getUnknown();
  expectDisjoint(*Ctx.getAddition(U, 5), *Ctx.getAddition(U, 5), false);
}

TEST_F(IndexExprTest, SameUnknownOffsetWrap) {
  const IndexExpr *U = Ctx.getUnknown();
  // 5 and 37 are the same mod 32.
  expectDisjoint(*Ctx.getAddition(U, 5), *Ctx.getAddition(U, 37), false);
}

TEST_F(IndexExprTest, SameUnknownZeroVsOffset) {
  const IndexExpr *U = Ctx.getUnknown();
  // U (offset 0) vs Addition(U, 3)
  expectDisjoint(*U, *Ctx.getAddition(U, 3), true);
}

TEST_F(IndexExprTest, DifferentUnknownWithOffsets) {
  const IndexExpr *U1 = Ctx.getUnknown();
  const IndexExpr *U2 = Ctx.getUnknown();
  expectDisjoint(*Ctx.getAddition(U1, 0), *Ctx.getAddition(U2, 1), false);
}

// -----------------------------------------------------------------------
// areDisjoint -- Linear vs Constant
// -----------------------------------------------------------------------

TEST_F(IndexExprTest, LinearVsConstantStride4Exhaustive) {
  // Linear(0, 4) visits {0, 4, 8, 12, 16, 20, 24, 28}.
  // Disjoint iff the constant is not a multiple of 4.
  const IndexExpr *L = Ctx.getLinear(Ctx.getConstant(0), 4, BB1);
  for (int C = 0; C < 32; C++)
    expectDisjoint(*L, *Ctx.getConstant(C), C % 4 != 0);
}

TEST_F(IndexExprTest, LinearVsConstantCoprimeStridesExhaustive) {
  // Odd strides are coprime with 32, so Linear(0, S) visits all 32 values.
  // No constant is ever disjoint.
  for (int S = 1; S < 32; S += 2) {
    const IndexExpr *L = Ctx.getLinear(Ctx.getConstant(0), S, BB1);
    for (int C = 0; C < 32; C++)
      expectDisjoint(*L, *Ctx.getConstant(C), false);
  }
}

TEST_F(IndexExprTest, ConstantVsLinearDisjoint) {
  expectDisjoint(*Ctx.getConstant(1),
                 *Ctx.getLinear(Ctx.getConstant(0), 4, BB1), true);
}

TEST_F(IndexExprTest, LinearSameOriginSameStrideOffsetByStride) {
  // Same origin, same stride: at iteration k, values are 4k and 4+4k.
  // Difference is always 4, so they are disjoint.
  expectDisjoint(*Ctx.getLinear(Ctx.getConstant(0), 4, BB1),
                 *Ctx.getLinear(Ctx.getConstant(4), 4, BB1), true);
}

TEST_F(IndexExprTest, LinearDifferentOriginOverlapAtBoundary) {
  // Different origins: independent iteration counters.
  // Linear(0, 4, BB1) visits {0, 4, 8, ...}, Linear(4, 4, BB2) visits {4, 8,
  // ...}. gcd(4, 4, 32) = 4, diff = 4, 4 % 4 == 0 -> may overlap.
  expectDisjoint(*Ctx.getLinear(Ctx.getConstant(0), 4, BB1),
                 *Ctx.getLinear(Ctx.getConstant(4), 4, BB2), false);
}

// -----------------------------------------------------------------------
// areDisjoint -- Linear vs Linear
// -----------------------------------------------------------------------

TEST_F(IndexExprTest, LinearSameOriginSameStrideDisjoint) {
  expectDisjoint(*Ctx.getLinear(Ctx.getConstant(0), 4, BB1),
                 *Ctx.getLinear(Ctx.getConstant(2), 4, BB1), true);
}

TEST_F(IndexExprTest, LinearSameOriginSameStrideSameBase) {
  expectDisjoint(*Ctx.getLinear(Ctx.getConstant(0), 4, BB1),
                 *Ctx.getLinear(Ctx.getConstant(0), 4, BB1), false);
}

TEST_F(IndexExprTest, LinearSameOriginDifferentStride) {
  // gcd(4, 8, 32) = 4, diff = 2, 2 % 4 != 0 -> disjoint.
  expectDisjoint(*Ctx.getLinear(Ctx.getConstant(0), 4, BB1),
                 *Ctx.getLinear(Ctx.getConstant(2), 8, BB1), true);
}

TEST_F(IndexExprTest, LinearDifferentOriginDisjointByGCD) {
  // gcd(4, 4, 32) = 4, diff = 2, 2 % 4 != 0 -> disjoint.
  expectDisjoint(*Ctx.getLinear(Ctx.getConstant(0), 4, BB1),
                 *Ctx.getLinear(Ctx.getConstant(2), 4, BB2), true);
}

TEST_F(IndexExprTest, LinearDifferentOriginOverlap) {
  // gcd(1, 1, 32) = 1, diff = 5, 5 % 1 == 0 -> may overlap.
  expectDisjoint(*Ctx.getLinear(Ctx.getConstant(0), 1, BB1),
                 *Ctx.getLinear(Ctx.getConstant(5), 1, BB2), false);
  // gcd(3, 7, 32) = 1, diff = 5, 5 % 1 == 0 -> may overlap.
  expectDisjoint(*Ctx.getLinear(Ctx.getConstant(1), 3, BB1),
                 *Ctx.getLinear(Ctx.getConstant(6), 7, BB2), false);
  // gcd(4, 8, 32) = 4, diff = 6, 6 % 4 != 0 -> disjoint.
  expectDisjoint(*Ctx.getLinear(Ctx.getConstant(0), 4, BB1),
                 *Ctx.getLinear(Ctx.getConstant(6), 8, BB2), true);
}

// -----------------------------------------------------------------------
// areDisjoint -- bounded iteration domains
// -----------------------------------------------------------------------

TEST_F(IndexExprTest, BoundedLinearCollisionAtBoundary) {
  const IndexExpr *Linear = Ctx.getLinear(Ctx.getConstant(0), 1, BB1);
  const IndexExpr *Constant = Ctx.getConstant(4);

  expectDisjoint(*Linear, *Constant, IndexIterationDomain(BB1, 4), true);
  expectDisjoint(*Linear, *Constant, IndexIterationDomain(BB1, 5), false);
}

TEST_F(IndexExprTest, BoundedLinearHugeTripCount) {
  const IndexExpr *Linear = Ctx.getLinear(Ctx.getConstant(0), 1, BB1);
  const IndexExpr *Constant = Ctx.getConstant(31);
  expectDisjoint(
      *Linear, *Constant,
      IndexIterationDomain(BB1, std::numeric_limits<uint64_t>::max()), false);
}

TEST_F(IndexExprTest, BoundedLinearMatchesBruteForce) {
  for (int Stride = 0; Stride < int(IndexModulus); ++Stride) {
    const IndexExpr *Linear = Ctx.getLinear(Ctx.getConstant(0), Stride, BB1);
    for (int Constant = 0; Constant < int(IndexModulus); ++Constant) {
      // A zero bound is rejected by the domain, so start at one iteration.
      for (uint64_t MaxIterations = 1; MaxIterations <= IndexModulus + 1;
           ++MaxIterations) {
        bool Expected = true;
        for (uint64_t Iteration = 0; Iteration < MaxIterations; ++Iteration) {
          if ((Iteration * Stride) % IndexModulus == unsigned(Constant)) {
            Expected = false;
            break;
          }
        }
        expectDisjoint(*Linear, *Ctx.getConstant(Constant),
                       IndexIterationDomain(BB1, MaxIterations), Expected);
      }
    }
  }
}

TEST_F(IndexExprTest, BoundedLinearWrongOriginIsConservative) {
  const IndexExpr *Linear = Ctx.getLinear(Ctx.getConstant(0), 1, BB1);
  expectDisjoint(*Linear, *Ctx.getConstant(4), IndexIterationDomain(BB2, 4),
                 false);
}

TEST_F(IndexExprTest, BoundedLinearMultipleVaryingOriginsIsConservative) {
  const IndexExpr *Nested =
      Ctx.getLinear(Ctx.getLinear(Ctx.getConstant(0), 1, BB2), 1, BB1);
  expectDisjoint(*Nested, *Ctx.getConstant(4), IndexIterationDomain(BB1, 4),
                 false);
}

TEST_F(IndexExprTest, BoundedLinearPreservesUnboundedGCDProof) {
  const IndexExpr *Nested =
      Ctx.getLinear(Ctx.getLinear(Ctx.getConstant(0), 4, BB2), 8, BB1);
  expectDisjoint(*Nested, *Ctx.getConstant(1), IndexIterationDomain(BB1, 4),
                 true);
}

// -----------------------------------------------------------------------
// areDisjoint -- Unknown + Linear combinations
// -----------------------------------------------------------------------

TEST_F(IndexExprTest, UnknownLinearVsUnknownOffset) {
  const IndexExpr *U = Ctx.getUnknown();
  // Linear(U, 4, BB1) visits U+0, U+4, U+8, ...
  // Addition(U, 1) = U+1, not in set (1 % 4 != 0).
  expectDisjoint(*Ctx.getLinear(U, 4, BB1), *Ctx.getAddition(U, 1), true);
}

TEST_F(IndexExprTest, UnknownLinearVsUnknownOffsetOverlap) {
  const IndexExpr *U = Ctx.getUnknown();
  // Linear(U, 4, BB1) visits U+0, U+4, U+8, ...
  // Addition(U, 4) = U+4, in set.
  expectDisjoint(*Ctx.getLinear(U, 4, BB1), *Ctx.getAddition(U, 4), false);
}

TEST_F(IndexExprTest, UnknownLinearVsSameUnknownBase) {
  const IndexExpr *U = Ctx.getUnknown();
  // Linear(U, 4, BB1) vs U: diff = 0, 0 % 4 == 0 -> may overlap.
  expectDisjoint(*Ctx.getLinear(U, 4, BB1), *U, false);
}

TEST_F(IndexExprTest, UnknownLinearVsDifferentUnknown) {
  const IndexExpr *U1 = Ctx.getUnknown();
  const IndexExpr *U2 = Ctx.getUnknown();
  // Different unknown bases -> conservative.
  expectDisjoint(*Ctx.getLinear(U1, 4, BB1), *U2, false);
}

TEST_F(IndexExprTest, UnknownLinearSameOriginSameStrideDisjoint) {
  const IndexExpr *U = Ctx.getUnknown();
  // Linear(U, 4, BB1) vs Linear(Addition(U, 2), 4, BB1):
  // same stride, same origin, same base -> diff = 2, disjoint.
  expectDisjoint(*Ctx.getLinear(U, 4, BB1),
                 *Ctx.getLinear(Ctx.getAddition(U, 2), 4, BB1), true);
}

TEST_F(IndexExprTest, UnknownLinearSameOriginSameStrideSameOffset) {
  const IndexExpr *U = Ctx.getUnknown();
  expectDisjoint(*Ctx.getLinear(Ctx.getAddition(U, 5), 4, BB1),
                 *Ctx.getLinear(Ctx.getAddition(U, 5), 4, BB1), false);
}

TEST_F(IndexExprTest, UnknownLinearSameOriginDifferentStrideDisjoint) {
  const IndexExpr *U = Ctx.getUnknown();
  // Linear(U, 4, BB1) vs Linear(U, 6, BB1):
  // same base, same origin, different strides. Effective stride diff = 4-6
  // = 30 (mod 32). GCD(30, 32) = 2. Offset diff = 0. 0 % 2 == 0 -> not
  // provably disjoint.
  expectDisjoint(*Ctx.getLinear(U, 4, BB1), *Ctx.getLinear(U, 6, BB1), false);
  // Linear(U, 4, BB1) vs Linear(Addition(U, 1), 6, BB1):
  // Effective stride diff = 30 (mod 32), GCD(30, 32) = 2.
  // Offset diff = 1. 1 % 2 != 0 -> disjoint.
  expectDisjoint(*Ctx.getLinear(U, 4, BB1),
                 *Ctx.getLinear(Ctx.getAddition(U, 1), 6, BB1), true);
}

// -----------------------------------------------------------------------
// areDisjoint -- Unknown vs Linear (incomparable domains)
// -----------------------------------------------------------------------

TEST_F(IndexExprTest, UnknownVsLinearConstant) {
  // Unknown vs Linear(Constant, ...) -> different leaves -> conservative.
  expectDisjoint(*Ctx.getUnknown(), *Ctx.getLinear(Ctx.getConstant(0), 4, BB1),
                 false);
}

// -----------------------------------------------------------------------
// Complex compositions
// -----------------------------------------------------------------------

TEST_F(IndexExprTest, NestedLinearSameChainDifferentOffsets) {
  const IndexExpr *C0 = Ctx.getConstant(0);
  const IndexExpr *C2 = Ctx.getConstant(2);
  // Linear(Linear(Constant(0), 4, BB1), 8, BB2)
  // Linear(Linear(Constant(2), 4, BB1), 8, BB2)
  const IndexExpr *A = Ctx.getLinear(Ctx.getLinear(C0, 4, BB1), 8, BB2);
  const IndexExpr *B = Ctx.getLinear(Ctx.getLinear(C2, 4, BB1), 8, BB2);
  // Same linear chains, different base constants. Diff = 2.
  // gcd(nothing extra) -> offsets differ -> disjoint.
  expectDisjoint(*A, *B, true);
}

TEST_F(IndexExprTest, NestedLinearDifferentOriginsDifferentStrides) {
  const IndexExpr *C0 = Ctx.getConstant(0);
  const IndexExpr *C1 = Ctx.getConstant(1);
  // A = Linear(Linear(Constant(0), 4, BB1), 8, BB2)
  //   -> {Leaf=nullptr, Offset=0, Linears=[(4,BB1),(8,BB2)]}
  // B = Linear(Linear(Constant(1), 4, BB1), 2, BB2)
  //   -> {Leaf=nullptr, Offset=1, Linears=[(4,BB1),(2,BB2)]}
  // BB1 effective stride diff = 4-4 = 0.
  // BB2 effective stride diff = 8-2 = 6. GCD(6, 32) = 2.
  // Offset diff = 1. 1 % 2 != 0 -> disjoint.
  const IndexExpr *A = Ctx.getLinear(Ctx.getLinear(C0, 4, BB1), 8, BB2);
  const IndexExpr *B = Ctx.getLinear(Ctx.getLinear(C1, 4, BB1), 2, BB2);
  expectDisjoint(*A, *B, true);
}

TEST_F(IndexExprTest, NestedLinearOnlyOneHasSecondOrigin) {
  const IndexExpr *C0 = Ctx.getConstant(0);
  const IndexExpr *C1 = Ctx.getConstant(1);
  // A = Linear(Constant(0), 4, BB1)
  //   -> {Leaf=nullptr, Offset=0, Linears=[(4,BB1)]}
  // B = Linear(Linear(Constant(1), 4, BB1), 6, BB2)
  //   -> {Leaf=nullptr, Offset=1, Linears=[(4,BB1),(6,BB2)]}
  // BB1 effective stride diff = 4-4 = 0.
  // BB2 effective stride diff = 0-6 = 26 (mod 32). GCD(26, 32) = 2.
  // Offset diff = 1. 1 % 2 != 0 -> disjoint.
  const IndexExpr *A = Ctx.getLinear(C0, 4, BB1);
  const IndexExpr *B = Ctx.getLinear(Ctx.getLinear(C1, 4, BB1), 6, BB2);
  expectDisjoint(*A, *B, true);
}

// -----------------------------------------------------------------------
// Choice construction and canonicalization
// -----------------------------------------------------------------------

TEST_F(IndexExprTest, ChoiceBasic) {
  const IndexExpr *C = Ctx.getChoice(
      BB3, {{BB1, Ctx.getConstant(1)}, {BB2, Ctx.getConstant(2)}});
  ASSERT_TRUE(isa<ChoiceIndex>(C));
  EXPECT_EQ(cast<ChoiceIndex>(C)->getJoin(), BB3);
  EXPECT_EQ(cast<ChoiceIndex>(C)->getInputs().size(), 2u);
}

TEST_F(IndexExprTest, ChoiceIdenticalInputsCollapse) {
  const IndexExpr *C3 = Ctx.getConstant(3);
  EXPECT_EQ(Ctx.getChoice(BB3, {{BB1, C3}}), C3);
  EXPECT_EQ(Ctx.getChoice(BB3, {{BB1, C3}, {BB2, C3}}), C3);
}

TEST_F(IndexExprTest, ChoiceCanonicalizesIncomingOrder) {
  const IndexExpr *C1 = Ctx.getConstant(1);
  const IndexExpr *C2 = Ctx.getConstant(2);
  EXPECT_EQ(Ctx.getChoice(BB3, {{BB1, C1}, {BB2, C2}}),
            Ctx.getChoice(BB3, {{BB2, C2}, {BB1, C1}}));
}

TEST_F(IndexExprTest, ChoiceRetainsDuplicateValueEdges) {
  const IndexExpr *C1 = Ctx.getConstant(1);
  const IndexExpr *C2 = Ctx.getConstant(2);
  const auto *C =
      cast<ChoiceIndex>(Ctx.getChoice(BB4, {{BB1, C1}, {BB2, C1}, {BB3, C2}}));
  EXPECT_EQ(C->getInputs().size(), 3u);
}

TEST_F(IndexExprTest, ChoiceRetainsUnknownInput) {
  const IndexExpr *R =
      Ctx.getChoice(BB3, {{BB1, Ctx.getConstant(1)}, {BB2, Ctx.getUnknown()}});
  EXPECT_TRUE(isa<ChoiceIndex>(R));
}

TEST_F(IndexExprTest, ChoicePreservesNestedJoin) {
  const IndexExpr *C1 = Ctx.getConstant(1);
  const IndexExpr *C2 = Ctx.getConstant(2);
  const IndexExpr *C3 = Ctx.getConstant(3);
  const IndexExpr *Inner = Ctx.getChoice(BB3, {{BB1, C1}, {BB2, C2}});
  const auto *Outer =
      cast<ChoiceIndex>(Ctx.getChoice(BB4, {{BB3, Inner}, {BB2, C3}}));
  EXPECT_TRUE(llvm::any_of(Outer->getInputs(), [](const ChoiceInput &I) {
    return isa<ChoiceIndex>(I.Value);
  }));
}

TEST_F(IndexExprTest, ChoiceCapReturnsNoInfo) {
  EXPECT_EQ(Ctx.getChoice(BB1, {{BB1, Ctx.getConstant(0)},
                                {BB2, Ctx.getConstant(1)},
                                {BB3, Ctx.getConstant(2)},
                                {BB4, Ctx.getConstant(3)},
                                {BB5, Ctx.getConstant(4)}}),
            nullptr);
}

TEST_F(IndexExprTest, ChoiceCapCountsNestedLeaves) {
  const IndexExpr *Inner = Ctx.getChoice(
      BB3, {{BB1, Ctx.getConstant(1)}, {BB2, Ctx.getConstant(2)}});
  const IndexExpr *Inner2 = Ctx.getChoice(
      BB4, {{BB1, Ctx.getConstant(3)}, {BB2, Ctx.getConstant(4)}});
  EXPECT_TRUE(
      isa<ChoiceIndex>(Ctx.getChoice(BB5, {{BB3, Inner}, {BB4, Inner2}})));
  EXPECT_EQ(Ctx.getChoice(
                BB5, {{BB3, Inner}, {BB4, Inner2}, {BB1, Ctx.getConstant(5)}}),
            nullptr);
}

// -----------------------------------------------------------------------
// Choice distribution through getAddition / getLinear
// -----------------------------------------------------------------------

TEST_F(IndexExprTest, ChoiceAdditionDistributes) {
  const IndexExpr *C = Ctx.getChoice(
      BB3, {{BB1, Ctx.getConstant(1)}, {BB2, Ctx.getConstant(2)}});
  EXPECT_EQ(Ctx.getAddition(C, 3),
            Ctx.getChoice(
                BB3, {{BB1, Ctx.getConstant(4)}, {BB2, Ctx.getConstant(5)}}));
}

TEST_F(IndexExprTest, ChoiceLinearDistributes) {
  const IndexExpr *C = Ctx.getChoice(
      BB3, {{BB1, Ctx.getConstant(1)}, {BB2, Ctx.getConstant(2)}});
  EXPECT_EQ(
      Ctx.getLinear(C, 4, BB1),
      Ctx.getChoice(BB3, {{BB1, Ctx.getLinear(Ctx.getConstant(1), 4, BB1)},
                          {BB2, Ctx.getLinear(Ctx.getConstant(2), 4, BB1)}}));
}

// -----------------------------------------------------------------------
// Choice disjointness
// -----------------------------------------------------------------------

TEST_F(IndexExprTest, MatchingChoiceDomainsCompareIncomingEdges) {
  // Same join and same incoming blocks: BB1 is compared against BB1 only, so
  // the two unrelated unknowns never meet.
  const IndexExpr *U1 = Ctx.getUnknown();
  const IndexExpr *U2 = Ctx.getUnknown();
  const IndexExpr *A = Ctx.getChoice(
      BB3, {{BB1, Ctx.getAddition(U1, 1)}, {BB2, Ctx.getAddition(U2, 2)}});
  const IndexExpr *B = Ctx.getChoice(
      BB3, {{BB1, Ctx.getAddition(U1, 3)}, {BB2, Ctx.getAddition(U2, 4)}});
  expectDisjoint(*A, *B, true);
}

TEST_F(IndexExprTest, MatchingChoiceDomainsRejectCollidingIncomingEdge) {
  const IndexExpr *U1 = Ctx.getUnknown();
  const IndexExpr *U2 = Ctx.getUnknown();
  const IndexExpr *A = Ctx.getChoice(
      BB3, {{BB1, Ctx.getAddition(U1, 1)}, {BB2, Ctx.getAddition(U2, 2)}});
  const IndexExpr *B = Ctx.getChoice(
      BB3, {{BB1, Ctx.getAddition(U1, 3)}, {BB2, Ctx.getAddition(U2, 2)}});
  expectDisjoint(*A, *B, false);
}

TEST_F(IndexExprTest, ChoiceDisjointAllPairs) {
  // Different joins are uncorrelated, so all four pairings must be disjoint.
  const IndexExpr *A = Ctx.getChoice(
      BB3, {{BB1, Ctx.getConstant(1)}, {BB2, Ctx.getConstant(2)}});
  const IndexExpr *B = Ctx.getChoice(
      BB4, {{BB1, Ctx.getConstant(5)}, {BB2, Ctx.getConstant(6)}});
  expectDisjoint(*A, *B, true);
}

TEST_F(IndexExprTest, ChoiceNotDisjointWhenOnePairCollides) {
  const IndexExpr *A = Ctx.getChoice(
      BB3, {{BB1, Ctx.getConstant(1)}, {BB2, Ctx.getConstant(2)}});
  const IndexExpr *B = Ctx.getChoice(
      BB4, {{BB1, Ctx.getConstant(2)}, {BB2, Ctx.getConstant(5)}});
  expectDisjoint(*A, *B, false);
}

TEST_F(IndexExprTest, ChoiceSameJoinDifferentIncomingUsesAllPairs) {
  // Same join but different incoming sets are not correlated either.
  const IndexExpr *A = Ctx.getChoice(
      BB4, {{BB1, Ctx.getConstant(1)}, {BB2, Ctx.getConstant(2)}});
  const IndexExpr *B = Ctx.getChoice(
      BB4, {{BB1, Ctx.getConstant(2)}, {BB3, Ctx.getConstant(5)}});
  expectDisjoint(*A, *B, false);
}

TEST_F(IndexExprTest, ChoiceVsScalarDisjoint) {
  const IndexExpr *S = Ctx.getConstant(0);
  const IndexExpr *B = Ctx.getChoice(
      BB3, {{BB1, Ctx.getConstant(1)}, {BB2, Ctx.getConstant(2)}});
  expectDisjoint(*S, *B, true);
}

TEST_F(IndexExprTest, ChoiceVsScalarNotDisjointWhenMemberEqual) {
  const IndexExpr *S = Ctx.getConstant(2);
  const IndexExpr *B = Ctx.getChoice(
      BB3, {{BB1, Ctx.getConstant(1)}, {BB2, Ctx.getConstant(2)}});
  expectDisjoint(*S, *B, false);
}

TEST_F(IndexExprTest, ChoiceDisjointMotivatingCase) {
  // An MMAC on column 0 against a store whose index came from a diamond.
  const IndexExpr *I0 = Ctx.getLinear(Ctx.getConstant(0), 1, BB1);
  const IndexExpr *I1 =
      Ctx.getChoice(BB3, {{BB1, Ctx.getLinear(Ctx.getConstant(1), 1, BB1)},
                          {BB2, Ctx.getLinear(Ctx.getConstant(2), 1, BB1)}});
  expectDisjoint(*I0, *I1, true);
}

TEST_F(IndexExprTest, ChoiceDisjointDifferentStrides) {
  const IndexExpr *I0 = Ctx.getLinear(Ctx.getConstant(0), 2, BB1);
  const IndexExpr *I1 =
      Ctx.getChoice(BB3, {{BB1, Ctx.getLinear(Ctx.getConstant(1), 4, BB1)},
                          {BB2, Ctx.getLinear(Ctx.getConstant(3), 4, BB1)}});
  expectDisjoint(*I0, *I1, true);
}

TEST_F(IndexExprTest, ChoiceDifferentStridesNotDisjointWhenInputAliases) {
  const IndexExpr *I0 = Ctx.getLinear(Ctx.getConstant(0), 2, BB1);
  const IndexExpr *I1 =
      Ctx.getChoice(BB3, {{BB1, Ctx.getLinear(Ctx.getConstant(1), 4, BB1)},
                          {BB2, Ctx.getLinear(Ctx.getConstant(2), 4, BB1)}});
  expectDisjoint(*I0, *I1, false);
}

TEST_F(IndexExprTest, ChoiceDisjointnessHonorsIterationDomain) {
  // The domain has to reach through the choice: the BB2 alternative is
  // disjoint outright, while the BB1 alternative only collides with 0 once
  // the loop reaches its eighth iteration.
  const IndexExpr *Zero = Ctx.getConstant(0);
  const IndexExpr *C =
      Ctx.getChoice(BB3, {{BB1, Ctx.getLinear(Ctx.getConstant(4), 4, BB1)},
                          {BB2, Ctx.getLinear(Ctx.getConstant(2), 4, BB1)}});
  expectDisjoint(*Zero, *C, IndexIterationDomain(BB1, 7), true);
  expectDisjoint(*Zero, *C, IndexIterationDomain(BB1, 8), false);
}

// -----------------------------------------------------------------------
// Choice offset for loop-header widening
// -----------------------------------------------------------------------

TEST_F(IndexExprTest, ChoiceOffsetMatchesIncomingBlocks) {
  const IndexExpr *A = Ctx.getChoice(
      BB3, {{BB1, Ctx.getConstant(1)}, {BB2, Ctx.getConstant(2)}});
  const IndexExpr *B = Ctx.getChoice(
      BB3, {{BB2, Ctx.getConstant(5)}, {BB1, Ctx.getConstant(4)}});
  auto D = tryComputeOffset(*A, *B);
  ASSERT_TRUE(D.has_value());
  EXPECT_EQ(D->value(), 3);
}

TEST_F(IndexExprTest, ChoiceOffsetSurvivesWrap) {
  const IndexExpr *A = Ctx.getChoice(
      BB3, {{BB1, Ctx.getConstant(0)}, {BB2, Ctx.getConstant(30)}});
  const IndexExpr *B = Ctx.getChoice(
      BB3, {{BB1, Ctx.getConstant(3)}, {BB2, Ctx.getConstant(1)}});
  auto D = tryComputeOffset(*A, *B);
  ASSERT_TRUE(D.has_value());
  EXPECT_EQ(D->value(), 3);
}

TEST_F(IndexExprTest, ChoiceOffsetInconsistentInputsFails) {
  const IndexExpr *A = Ctx.getChoice(
      BB3, {{BB1, Ctx.getConstant(0)}, {BB2, Ctx.getConstant(10)}});
  const IndexExpr *B = Ctx.getChoice(
      BB3, {{BB1, Ctx.getConstant(1)}, {BB2, Ctx.getConstant(12)}});
  EXPECT_FALSE(tryComputeOffset(*A, *B).has_value());
}

TEST_F(IndexExprTest, ChoiceOffsetDuplicateValuesKeepProvenance) {
  // BB1 and BB2 carry the same value on one side but not the other, so the
  // edges still have to line up individually.
  const IndexExpr *A = Ctx.getChoice(BB4, {{BB1, Ctx.getConstant(0)},
                                           {BB2, Ctx.getConstant(0)},
                                           {BB3, Ctx.getConstant(1)}});
  const IndexExpr *B = Ctx.getChoice(BB4, {{BB1, Ctx.getConstant(1)},
                                           {BB2, Ctx.getConstant(2)},
                                           {BB3, Ctx.getConstant(2)}});
  EXPECT_FALSE(tryComputeOffset(*A, *B).has_value());
}

TEST_F(IndexExprTest, ChoiceOffsetDifferentDomainRejectsNonuniformDelta) {
  const IndexExpr *A = Ctx.getConstant(0);
  const IndexExpr *B = Ctx.getChoice(
      BB3, {{BB1, Ctx.getConstant(2)}, {BB2, Ctx.getConstant(3)}});
  EXPECT_FALSE(tryComputeOffset(*A, *B).has_value());
}
