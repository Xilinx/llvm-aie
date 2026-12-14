//===- AIEOuterLoopPipelinerTest.cpp -------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// Modifications (c) Copyright 2026 Advanced Micro Devices, Inc. or its
// affiliates
//
//===----------------------------------------------------------------------===//

#include "AIE.h"
#include "AIEOuterLoopPipelinerConfig.h"
#include "llvm/ADT/STLExtras.h"
#include "llvm/AsmParser/Parser.h"
#include "llvm/CodeGen/Passes.h"
#include "llvm/CodeGen/TargetPassConfig.h"
#include "llvm/IR/Instructions.h"
#include "llvm/IR/LegacyPassManager.h"
#include "llvm/IR/Module.h"
#include "llvm/MC/TargetRegistry.h"
#include "llvm/Support/SourceMgr.h"
#include "llvm/Support/TargetSelect.h"
#include "llvm/Target/TargetMachine.h"
#include "llvm/Transforms/Utils.h"
#include "gtest/gtest.h"

using namespace llvm;

namespace {

bool isCallTo(const Instruction &I, StringRef Callee) {
  const auto *Call = dyn_cast<CallInst>(&I);
  return Call && Call->getCalledFunction() &&
         Call->getCalledFunction()->getName() == Callee;
}

// Calls to @marker are lean stage-0 intrinsics. Their companions are the
// instructions of their block named "companion*".
class TestOLPConfig : public AIEOLPTargetConfig {
public:
  bool isLeanStage0Intrinsic(const Instruction &I) const override {
    return isCallTo(I, "marker");
  }

  void getLeanStage0Companions(
      const Instruction &I,
      SmallVectorImpl<Instruction *> &Companions) const override {
    for (Instruction &BBI : *const_cast<BasicBlock *>(I.getParent()))
      if (BBI.getName().starts_with("companion"))
        Companions.push_back(&BBI);
  }
};

std::unique_ptr<TargetMachine> createAIE2PTargetMachine() {
  const std::string TargetTriple = Triple::normalize("aie2p--");
  std::string Error;
  const Target *TheTarget = TargetRegistry::lookupTarget(TargetTriple, Error);
  EXPECT_NE(TheTarget, nullptr) << Error;
  if (!TheTarget)
    return nullptr;
  return std::unique_ptr<TargetMachine>(TheTarget->createTargetMachine(
      Triple(TargetTriple), "", "", TargetOptions(), std::nullopt, std::nullopt,
      CodeGenOptLevel::Default));
}

bool hasInstructionNamed(const BasicBlock &BB, StringRef Name) {
  return any_of(BB, [Name](const Instruction &I) {
    return I.getName().starts_with(Name);
  });
}

unsigned countCallsTo(const BasicBlock &BB, StringRef Callee) {
  return count_if(
      BB, [Callee](const Instruction &I) { return isCallTo(I, Callee); });
}

bool hasCallTo(const BasicBlock &BB, StringRef Callee) {
  return countCallsTo(BB, Callee) != 0;
}

class AIEOuterLoopPipelinerTest : public testing::Test {
protected:
  static void SetUpTestSuite() {
    LLVMInitializeAIETargetInfo();
    LLVMInitializeAIETarget();
    LLVMInitializeAIETargetMC();
  }

  // Build @test, an outer loop around a hardware inner loop, with \p Decls as
  // extra declarations and \p Top as the body of the outer header. \p Top can
  // use %i, %a.ptr and %c.ptr and must define %not.a.load, which the inner
  // loop uses. Run lean stage-0 outer-loop pipelining on it with
  // TestOLPConfig, speculating stage 0 if \p Speculative, and look up the
  // pipelined blocks.
  void runPipeliner(StringRef Decls, StringRef Top, bool Speculative) {
    const StringRef OuterLoopID =
        Speculative ? "!0 = distinct !{!0, !2, !3, !4, !5, !6}"
                    : "!0 = distinct !{!0, !2, !3, !4, !5}";
    const std::string IR = (Twine(R"IR(
    declare void @llvm.set.loop.iterations.i32(i32)
    declare i1 @llvm.loop.decrement.i32(i32)
)IR") + Decls + R"IR(

    define void @test(ptr %a, ptr %c, i32 %n, i32 %m) {
    entry:
      %has.work = icmp ugt i32 %n, 1
      br i1 %has.work, label %outer.header, label %exit

    outer.header:
      %i = phi i32 [ 0, %entry ], [ %i.next, %outer.latch ]
      %a.ptr = phi ptr [ %a, %entry ], [ %a.ptr.next, %outer.latch ]
      %c.ptr = phi ptr [ %c, %entry ], [ %c.ptr.next, %outer.latch ]
)IR" + Top + R"IR(
      call void @llvm.set.loop.iterations.i32(i32 %m)
      br label %inner.header

    inner.header:
      %result = phi i32 [ 0, %outer.header ], [ %result.next, %inner.header ]
      %result.next = add i32 %result, %not.a.load
      %inner.cond = call i1 @llvm.loop.decrement.i32(i32 1)
      br i1 %inner.cond, label %inner.header, label %outer.latch, !llvm.loop !1

    outer.latch:
      store i32 %result.next, ptr %c.ptr, align 4
      %a.ptr.next = getelementptr inbounds i32, ptr %a.ptr, i32 1
      %c.ptr.next = getelementptr inbounds i32, ptr %c.ptr, i32 1
      %i.next = add nuw i32 %i, 1
      %outer.cond = icmp eq i32 %i.next, %n
      br i1 %outer.cond, label %exit, label %outer.header, !llvm.loop !0

    exit:
      ret void
    }

)IR" + OuterLoopID + R"IR(
    !1 = distinct !{!1, !2}
    !2 = !{!"llvm.loop.mustprogress"}
    !3 = !{!"llvm.loop.itercount.range", i32 2}
    !4 = !{!"llvm.loop.hint.aie-enable-outer-loop-pipelining", i64 1}
    !5 = !{!"llvm.loop.hint.aie-outer-loop-pipelining-lean-stage0", i64 1}
    !6 = !{!"llvm.loop.hint.aie-outer-loop-pipelining-speculative", i64 1}
  )IR")
                               .str();
    SMDiagnostic Error;
    M = parseAssemblyString(IR, Error, Context);
    ASSERT_TRUE(M) << Error.getMessage().str();

    TM = createAIE2PTargetMachine();
    ASSERT_TRUE(TM);
    M->setTargetTriple(TM->getTargetTriple());
    M->setDataLayout(TM->createDataLayout());

    legacy::PassManager PM;
    PM.add(TM->createPassConfig(PM));
    PM.add(createLoopSimplifyPass());
    PM.add(createHardwareLoopsLegacyPass());
    PM.add(createAIEOuterLoopPipelinerPass(std::make_unique<TestOLPConfig>()));
    PM.run(*M);

    for (BasicBlock &BB : *M->getFunction("test")) {
      if (BB.getName() == "stage0.top")
        Stage0 = &BB;
      else if (BB.getName() == "steady.stage1.top")
        Stage1 = &BB;
      else if (BB.getName() == "lastiter.stage1.top")
        LastIteration = &BB;
    }
    ASSERT_NE(Stage0, nullptr);
    ASSERT_NE(Stage1, nullptr);
    if (Speculative)
      EXPECT_EQ(LastIteration, nullptr);
    else
      EXPECT_NE(LastIteration, nullptr);
  }

  LLVMContext Context;
  std::unique_ptr<TargetMachine> TM;
  std::unique_ptr<Module> M;
  BasicBlock *Stage0 = nullptr;
  BasicBlock *Stage1 = nullptr;
  BasicBlock *LastIteration = nullptr;
};

// A load whose single user is a lean stage-0 intrinsic. The intrinsic also
// uses the result of a side-effecting call.
constexpr StringLiteral MarkerDecls = R"IR(
    declare i32 @marker2(i32)
    declare void @marker(i32, i32)
)IR";
constexpr StringLiteral MarkerTop = R"IR(
      %address = getelementptr inbounds i32, ptr %a.ptr, i32 1
      %loaded = load i32, ptr %address, align 4
      %not.a.load = add i32 %i, 1
      %marker.input = call i32 @marker2(i32 %i)
      call void @marker(i32 %loaded, i32 %marker.input)
)IR";

TEST_F(AIEOuterLoopPipelinerTest, CollectLeanStage0PullsSideEffectingChains) {
  // The side-effecting operand chain of the intrinsic moves to stage 0 with
  // it.
  ASSERT_NO_FATAL_FAILURE(
      runPipeliner(MarkerDecls, MarkerTop, /*Speculative=*/false));
  EXPECT_TRUE(hasInstructionNamed(*Stage0, "address"));
  EXPECT_TRUE(hasInstructionNamed(*Stage0, "loaded"));
  EXPECT_TRUE(hasCallTo(*Stage0, "marker2"));
  EXPECT_TRUE(hasCallTo(*Stage0, "marker"));
  EXPECT_FALSE(hasInstructionNamed(*Stage0, "not.a.load"));
  EXPECT_FALSE(hasCallTo(*Stage1, "marker2"));
  EXPECT_FALSE(hasCallTo(*Stage1, "marker"));
  EXPECT_TRUE(hasInstructionNamed(*Stage1, "not.a.load"));
}

TEST_F(AIEOuterLoopPipelinerTest,
       CollectLeanStage0KeepsSideEffectsOutOfSpeculativeStage0) {
  // A speculated stage 0 also runs when no iteration follows, which would
  // repeat the side effects of the intrinsic and its operand chain, so both
  // stay in stage 1. The load is still prefetched.
  ASSERT_NO_FATAL_FAILURE(
      runPipeliner(MarkerDecls, MarkerTop, /*Speculative=*/true));
  EXPECT_TRUE(hasInstructionNamed(*Stage0, "address"));
  EXPECT_TRUE(hasInstructionNamed(*Stage0, "loaded"));
  EXPECT_FALSE(hasCallTo(*Stage0, "marker2"));
  EXPECT_FALSE(hasCallTo(*Stage0, "marker"));
  EXPECT_TRUE(hasCallTo(*Stage1, "marker2"));
  EXPECT_TRUE(hasCallTo(*Stage1, "marker"));
}

TEST_F(AIEOuterLoopPipelinerTest,
       CollectLeanStage0SpeculatesSideEffectFreeIntrinsics) {
  ASSERT_NO_FATAL_FAILURE(runPipeliner(R"IR(
    declare void @marker(i32, i32) nounwind willreturn memory(none)
)IR",
                                       R"IR(
      %loaded = load i32, ptr %a.ptr, align 4
      %not.a.load = add i32 %i, 1
      call void @marker(i32 %loaded, i32 0)
)IR",
                                       /*Speculative=*/true));
  EXPECT_TRUE(hasCallTo(*Stage0, "marker"));
  EXPECT_FALSE(hasCallTo(*Stage1, "marker"));
}

TEST_F(AIEOuterLoopPipelinerTest,
       CollectLeanStage0KeepsIntrinsicAfterStage1SideEffect) {
  // Pulling the intrinsic would run it before the store of its own
  // iteration.
  ASSERT_NO_FATAL_FAILURE(runPipeliner(R"IR(
    declare void @marker(i32, i32)
)IR",
                                       R"IR(
      store i32 %i, ptr %c.ptr, align 4
      %loaded = load i32, ptr %a.ptr, align 4
      %not.a.load = add i32 %i, 1
      call void @marker(i32 %loaded, i32 0)
)IR",
                                       /*Speculative=*/false));
  EXPECT_TRUE(hasInstructionNamed(*Stage0, "loaded"));
  EXPECT_FALSE(hasCallTo(*Stage0, "marker"));
  EXPECT_TRUE(hasCallTo(*Stage1, "marker"));
}

TEST_F(AIEOuterLoopPipelinerTest,
       CollectLeanStage0KeepsIntrinsicAfterUnseededIntrinsic) {
  // The first intrinsic is not fed by a load, so it stays in stage 1, and so
  // does the second one, which would otherwise overtake it.
  ASSERT_NO_FATAL_FAILURE(runPipeliner(R"IR(
    declare void @marker(i32, i32)
)IR",
                                       R"IR(
      call void @marker(i32 %i, i32 0)
      %loaded = load i32, ptr %a.ptr, align 4
      %not.a.load = add i32 %i, 1
      call void @marker(i32 %loaded, i32 1)
)IR",
                                       /*Speculative=*/false));
  EXPECT_TRUE(hasInstructionNamed(*Stage0, "loaded"));
  EXPECT_EQ(countCallsTo(*Stage0, "marker"), 0u);
  EXPECT_EQ(countCallsTo(*Stage1, "marker"), 2u);
}

TEST_F(AIEOuterLoopPipelinerTest,
       CollectLeanStage0PullsIntrinsicPastStage1Read) {
  // Only side effects order the intrinsic; an earlier read-only call does
  // not.
  ASSERT_NO_FATAL_FAILURE(runPipeliner(R"IR(
    declare i32 @reader(i32) nounwind willreturn memory(inaccessiblemem: read)
    declare void @marker(i32, i32)
)IR",
                                       R"IR(
      %read = call i32 @reader(i32 %i)
      %loaded = load i32, ptr %a.ptr, align 4
      %not.a.load = add i32 %i, %read
      call void @marker(i32 %loaded, i32 0)
)IR",
                                       /*Speculative=*/false));
  EXPECT_TRUE(hasCallTo(*Stage0, "marker"));
  EXPECT_FALSE(hasCallTo(*Stage0, "reader"));
  EXPECT_TRUE(hasCallTo(*Stage1, "reader"));
  EXPECT_FALSE(hasCallTo(*Stage1, "marker"));
}

TEST_F(AIEOuterLoopPipelinerTest,
       CollectLeanStage0PullsIntrinsicBeforeStage1SideEffect) {
  // A side effect after the intrinsic keeps its order with it.
  ASSERT_NO_FATAL_FAILURE(runPipeliner(R"IR(
    declare void @marker(i32, i32)
)IR",
                                       R"IR(
      %loaded = load i32, ptr %a.ptr, align 4
      %not.a.load = add i32 %i, 1
      call void @marker(i32 %loaded, i32 0)
      store i32 %i, ptr %c.ptr, align 4
)IR",
                                       /*Speculative=*/false));
  EXPECT_TRUE(hasCallTo(*Stage0, "marker"));
  EXPECT_FALSE(hasCallTo(*Stage1, "marker"));
}

// The intrinsic consumes an index that the top region then steps, the way a
// staging insert and its post-incremented index do.
constexpr StringLiteral CompanionTop = R"IR(
      %loaded = load i32, ptr %a.ptr, align 4
      %not.a.load = add i32 %i, 1
      call void @marker(i32 %loaded, i32 %i)
      %narrow = trunc i32 %i to i5
      %companion.inc = add i5 %narrow, 1
      %companion.next = zext i5 %companion.inc to i32
)IR";

TEST_F(AIEOuterLoopPipelinerTest, CollectLeanStage0PullsCompanions) {
  // The companions move to stage 0 with the intrinsic, and so does their
  // operand chain (%narrow).
  ASSERT_NO_FATAL_FAILURE(runPipeliner(R"IR(
    declare void @marker(i32, i32)
)IR",
                                       CompanionTop, /*Speculative=*/false));
  EXPECT_TRUE(hasCallTo(*Stage0, "marker"));
  EXPECT_TRUE(hasInstructionNamed(*Stage0, "narrow"));
  EXPECT_TRUE(hasInstructionNamed(*Stage0, "companion.inc"));
  EXPECT_TRUE(hasInstructionNamed(*Stage0, "companion.next"));
  EXPECT_FALSE(hasCallTo(*Stage1, "marker"));
  EXPECT_FALSE(hasInstructionNamed(*Stage1, "narrow"));
  EXPECT_FALSE(hasInstructionNamed(*Stage1, "companion"));
}

TEST_F(AIEOuterLoopPipelinerTest,
       CollectLeanStage0KeepsCompanionsWithIntrinsic) {
  // When the intrinsic stays in stage 1, so do its companions.
  ASSERT_NO_FATAL_FAILURE(runPipeliner(R"IR(
    declare void @marker(i32, i32)
)IR",
                                       CompanionTop, /*Speculative=*/true));
  EXPECT_FALSE(hasCallTo(*Stage0, "marker"));
  EXPECT_FALSE(hasInstructionNamed(*Stage0, "companion"));
  EXPECT_TRUE(hasCallTo(*Stage1, "marker"));
  EXPECT_TRUE(hasInstructionNamed(*Stage1, "companion.inc"));
  EXPECT_TRUE(hasInstructionNamed(*Stage1, "companion.next"));
}

TEST_F(AIEOuterLoopPipelinerTest,
       CollectLeanStage0IgnoresSideEffectingCompanions) {
  // A side-effecting companion stays in stage 1; the intrinsic still moves.
  ASSERT_NO_FATAL_FAILURE(runPipeliner(R"IR(
    declare i32 @marker2(i32)
    declare void @marker(i32, i32)
)IR",
                                       R"IR(
      %loaded = load i32, ptr %a.ptr, align 4
      %not.a.load = add i32 %i, 1
      call void @marker(i32 %loaded, i32 %i)
      %companion.effect = call i32 @marker2(i32 %i)
)IR",
                                       /*Speculative=*/false));
  EXPECT_TRUE(hasCallTo(*Stage0, "marker"));
  EXPECT_FALSE(hasCallTo(*Stage0, "marker2"));
  EXPECT_TRUE(hasCallTo(*Stage1, "marker2"));
}

} // namespace
