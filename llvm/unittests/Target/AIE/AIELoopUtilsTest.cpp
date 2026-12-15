//===- AIELoopUtilsTest.cpp -----------------------------------------------===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//

#include "Utils/AIELoopUtils.h"
#include "AIEBaseInstrInfo.h"
#include "llvm/CodeGen/MIRParser/MIRParser.h"
#include "llvm/CodeGen/MachineModuleInfo.h"
#include "llvm/IR/Constants.h"
#include "llvm/IR/LLVMContext.h"
#include "llvm/IR/Metadata.h"
#include "llvm/IR/Module.h"
#include "llvm/MC/TargetRegistry.h"
#include "llvm/Support/MemoryBuffer.h"
#include "llvm/Support/TargetSelect.h"
#include "llvm/Target/TargetMachine.h"
#include "llvm/Transforms/Utils/LoopUtils.h"
#include "gtest/gtest.h"

using namespace llvm;
using namespace llvm::AIELoopUtils;

namespace {

/// Build a range node. The width matches what the producers emit, so the
/// tests exercise the representation the parser actually sees.
MDNode *makeRange(LLVMContext &Context, StringRef Key,
                  ArrayRef<int64_t> Bounds) {
  SmallVector<Metadata *, 3> Operands{MDString::get(Context, Key)};
  for (int64_t Bound : Bounds)
    Operands.push_back(ConstantAsMetadata::get(
        ConstantInt::get(Type::getInt32Ty(Context), Bound,
                         /*IsSigned=*/true)));
  return MDNode::get(Context, Operands);
}

MDNode *makeIterationCountRange(LLVMContext &Context,
                                ArrayRef<int64_t> Bounds) {
  return makeRange(Context, llvm::LLVMLoopIterCount, Bounds);
}

/// What the parser reports for a node it cannot use.
void expectEmpty(const AIELoopUtils::IterationCountRange &Range) {
  EXPECT_FALSE(Range.getMin());
  EXPECT_FALSE(Range.getMax());
}

TEST(AIEIterationCountRangeTest, LowerBoundIsNotExact) {
  LLVMContext Context;
  const auto Range = AIELoopUtils::parseIterationCountRange(
      *makeIterationCountRange(Context, {6}));

  EXPECT_EQ(Range.getMin(), 6);
  EXPECT_FALSE(Range.getMax());
  EXPECT_FALSE(Range.getExact());
  EXPECT_FALSE(Range.getPositiveMax());
}

TEST(AIEIterationCountRangeTest, EqualBoundsAreExact) {
  LLVMContext Context;
  const auto Range = AIELoopUtils::parseIterationCountRange(
      *makeIterationCountRange(Context, {6, 6}));

  EXPECT_EQ(Range.getMin(), 6);
  EXPECT_EQ(Range.getMax(), 6);
  EXPECT_EQ(Range.getExact(), 6);
  EXPECT_EQ(Range.getPositiveMax(), 6);
}

TEST(AIEIterationCountRangeTest, DifferentBoundsAreNotExact) {
  LLVMContext Context;
  const auto Range = AIELoopUtils::parseIterationCountRange(
      *makeIterationCountRange(Context, {6, 12}));

  EXPECT_EQ(Range.getMin(), 6);
  EXPECT_EQ(Range.getMax(), 12);
  EXPECT_FALSE(Range.getExact());
  EXPECT_EQ(Range.getPositiveMax(), 12);
}

TEST(AIEIterationCountRangeTest, PositiveMaxRejectsInvalidBounds) {
  LLVMContext Context;
  const auto Zero = AIELoopUtils::parseIterationCountRange(
      *makeIterationCountRange(Context, {0, 0}));
  const auto Negative = AIELoopUtils::parseIterationCountRange(
      *makeIterationCountRange(Context, {-1, -1}));
  const auto Reversed = AIELoopUtils::parseIterationCountRange(
      *makeIterationCountRange(Context, {7, 6}));

  EXPECT_EQ(Zero.getExact(), 0);
  EXPECT_FALSE(Zero.getPositiveMax());
  EXPECT_EQ(Negative.getExact(), -1);
  EXPECT_FALSE(Negative.getPositiveMax());
  EXPECT_FALSE(Reversed.getPositiveMax());
}

TEST(AIEIterationCountRangeTest, RejectsForeignKey) {
  LLVMContext Context;
  expectEmpty(AIELoopUtils::parseIterationCountRange(
      *makeRange(Context, "llvm.loop.unroll.count", {6, 6})));
}

TEST(AIEIterationCountRangeTest, RejectsWrongOperandCount) {
  LLVMContext Context;
  expectEmpty(AIELoopUtils::parseIterationCountRange(
      *makeIterationCountRange(Context, {})));
  expectEmpty(AIELoopUtils::parseIterationCountRange(
      *makeIterationCountRange(Context, {1, 2, 3})));
}

TEST(AIEIterationCountRangeTest, RejectsNonConstantBound) {
  LLVMContext Context;
  Metadata *Key = MDString::get(Context, llvm::LLVMLoopIterCount);
  Metadata *NotAConstant = MDString::get(Context, "six");
  Metadata *Six =
      ConstantAsMetadata::get(ConstantInt::get(Type::getInt32Ty(Context), 6));

  expectEmpty(AIELoopUtils::parseIterationCountRange(
      *MDNode::get(Context, {Key, NotAConstant})));
  expectEmpty(AIELoopUtils::parseIterationCountRange(
      *MDNode::get(Context, {Key, Six, NotAConstant})));
}

std::unique_ptr<TargetMachine> createTargetMachine() {
  auto TT(Triple::normalize("aie2ps--"));
  std::string Error;
  const Target *TheTarget = TargetRegistry::lookupTarget(TT, Error);
  if (!TheTarget) {
    llvm::errs() << Error << "\n";
    return nullptr;
  }
  return std::unique_ptr<TargetMachine>(TheTarget->createTargetMachine(
      Triple(TT), "", "", TargetOptions(), std::nullopt, std::nullopt,
      CodeGenOptLevel::Default));
}

class AIELoopUtilsTest : public testing::Test {
protected:
  LLVMContext Context;
  std::unique_ptr<TargetMachine> TM;
  std::unique_ptr<MachineModuleInfo> MMI;
  std::unique_ptr<MIRParser> Parser;
  std::unique_ptr<Module> M;

  static void SetUpTestCase() {
    LLVMInitializeAIETargetInfo();
    LLVMInitializeAIETarget();
    LLVMInitializeAIETargetMC();
  }

  void parseMIR(const char *MIRString) {
    TM = createTargetMachine();
    if (!TM)
      GTEST_SKIP() << "AIE target not available";

    std::unique_ptr<MemoryBuffer> MBuffer =
        MemoryBuffer::getMemBuffer(MIRString);
    Parser = createMIRParser(std::move(MBuffer), Context);
    if (!Parser)
      report_fatal_error("null MIRParser");
    M = Parser->parseIRModule();
    if (!M)
      report_fatal_error("parseIRModule failed");
    M->setTargetTriple(TM->getTargetTriple());
    M->setDataLayout(TM->createDataLayout());
    MMI = std::make_unique<MachineModuleInfo>(TM.get());
    if (Parser->parseMachineFunctions(*M, *MMI.get()))
      report_fatal_error("parseMachineFunctions failed");
  }

  MachineFunction *getMachineFunction(StringRef Name) {
    auto F = M->getFunction(Name);
    if (!F)
      report_fatal_error("null Function");
    return &MMI->getOrCreateMachineFunction(*F);
  }

  MachineBasicBlock *getMBB(MachineFunction *MF, unsigned Num) {
    return MF->getBlockNumbered(Num);
  }
};

// MIR with OLP structure: OuterPreheader -> SteadyTop -> SteadyInner ->
// SteadyBottom -> PeeledIterTop -> PeeledIterInner -> PeeledIterBottom
// The outer latch (bb.3) has the OLP success metadata.
const char *NonSpeculativeMIR = R"MIR(
--- |
  define void @olp_non_speculative() {
  entry:
    br label %outer.preheader

  outer.preheader:
    br label %steady.top

  steady.top:
    br label %steady.inner

  steady.inner:
    br i1 true, label %steady.inner, label %steady.bottom, !llvm.loop !0

  steady.bottom:
    br i1 true, label %steady.top, label %peeled.top, !llvm.loop !1

  peeled.top:
    br label %peeled.inner

  peeled.inner:
    br i1 true, label %peeled.inner, label %peeled.bottom, !llvm.loop !2

  peeled.bottom:
    ret void
  }

  !0 = distinct !{!0}
  !1 = distinct !{!1, !3}
  !2 = distinct !{!2}
  !3 = !{!"llvm.loop.hint.aie_outerloop_pipeliner_success", i64 1}

...
---
name:            olp_non_speculative
tracksRegLiveness: true
body:             |
  bb.0.entry:
    successors: %bb.1

  bb.1.outer.preheader:
    successors: %bb.2

  bb.2.steady.top:
    successors: %bb.3

  bb.3.steady.inner:
    successors: %bb.3, %bb.4
    liveins: $r0, $r3
    $r1 = ADD_add_r_ri $r0, 1, implicit-def $srcarry
    $r2 = ADD_add_r_ri $r1, 2, implicit-def $srcarry
    $r3 = ADD_add_r_ri $r3, -1, implicit-def $srcarry
    PseudoJNZ $r3, %bb.3

  bb.4.steady.bottom:
    successors: %bb.2, %bb.5
    liveins: $r0
    PseudoJNZ $r0, %bb.2

  bb.5.peeled.top:
    successors: %bb.6

  bb.6.peeled.inner:
    successors: %bb.6, %bb.7
    liveins: $r0, $r3
    $r1 = ADD_add_r_ri $r0, 1, implicit-def $srcarry
    $r2 = ADD_add_r_ri $r1, 2, implicit-def $srcarry
    $r3 = ADD_add_r_ri $r3, -1, implicit-def $srcarry
    PseudoJNZ $r3, %bb.6

  bb.7.peeled.bottom:
    RET implicit $lr
    DelayedSchedBarrier

...
)MIR";

// MIR with speculative OLP structure (no peeled iteration region)
const char *SpeculativeMIR = R"MIR(
--- |
  define void @olp_speculative() {
  entry:
    br label %outer.preheader

  outer.preheader:
    br label %steady.top

  steady.top:
    br label %steady.inner

  steady.inner:
    br i1 true, label %steady.inner, label %steady.bottom, !llvm.loop !0

  steady.bottom:
    br i1 true, label %steady.top, label %exit, !llvm.loop !1

  exit:
    ret void
  }

  !0 = distinct !{!0}
  !1 = distinct !{!1, !2, !3}
  !2 = !{!"llvm.loop.hint.aie_outerloop_pipeliner_success", i64 1}
  !3 = !{!"llvm.loop.hint.aie_outerloop_pipeliner_speculative", i64 1}

...
---
name:            olp_speculative
tracksRegLiveness: true
body:             |
  bb.0.entry:
    successors: %bb.1

  bb.1.outer.preheader:
    successors: %bb.2

  bb.2.steady.top:
    successors: %bb.3

  bb.3.steady.inner:
    successors: %bb.3, %bb.4
    liveins: $r0, $r3
    $r1 = ADD_add_r_ri $r0, 1, implicit-def $srcarry
    $r3 = ADD_add_r_ri $r3, -1, implicit-def $srcarry
    PseudoJNZ $r3, %bb.3

  bb.4.steady.bottom:
    successors: %bb.2, %bb.5
    liveins: $r0
    PseudoJNZ $r0, %bb.2

  bb.5.exit:
    RET implicit $lr
    DelayedSchedBarrier

...
)MIR";

// MIR without OLP metadata
const char *NonOLPMIR = R"MIR(
--- |
  define void @non_olp() {
  entry:
    br label %loop

  loop:
    br i1 true, label %loop, label %exit, !llvm.loop !0

  exit:
    ret void
  }

  !0 = distinct !{!0}

...
---
name:            non_olp
tracksRegLiveness: true
body:             |
  bb.0.entry:
    successors: %bb.1

  bb.1.loop:
    successors: %bb.1, %bb.2
    liveins: $r0, $r3
    $r1 = ADD_add_r_ri $r0, 1, implicit-def $srcarry
    $r3 = ADD_add_r_ri $r3, -1, implicit-def $srcarry
    PseudoJNZ $r3, %bb.1

  bb.2.exit:
    RET implicit $lr
    DelayedSchedBarrier

...
)MIR";

// MIR with peel-first OLP structure:
// OuterPreheader -> PeeledIterTop -> PeeledIterInner -> PeeledIterBottom
//                                                          |
//                   SteadyTop -> SteadyInner -> SteadyBottom (latch)
//                        ^                          |
//                        |__________________________|
//                                   |
//                                   v
//                              ExitBlock (epilogue)
// The outer latch (bb.7) has OLP success + peel_mode=first metadata.
const char *PeelFirstMIR = R"MIR(
--- |
  define void @olp_peel_first() {
  entry:
    br label %outer.preheader

  outer.preheader:
    br label %peeled.top

  peeled.top:
    br label %peeled.inner

  peeled.inner:
    br i1 true, label %peeled.inner, label %peeled.bottom, !llvm.loop !0

  peeled.bottom:
    br label %steady.top

  steady.top:
    br label %steady.inner

  steady.inner:
    br i1 true, label %steady.inner, label %steady.bottom, !llvm.loop !1

  steady.bottom:
    br i1 true, label %steady.top, label %epilogue, !llvm.loop !2

  epilogue:
    ret void
  }

  !0 = distinct !{!0}
  !1 = distinct !{!1}
  !2 = distinct !{!2, !3, !4}
  !3 = !{!"llvm.loop.hint.aie_outerloop_pipeliner_success", i64 1}
  !4 = !{!"llvm.loop.hint.aie_outerloop_pipeliner_peel_mode", !"first"}

...
---
name:            olp_peel_first
tracksRegLiveness: true
body:             |
  bb.0.entry:
    successors: %bb.1

  bb.1.outer.preheader:
    successors: %bb.2

  bb.2.peeled.top:
    successors: %bb.3

  bb.3.peeled.inner:
    successors: %bb.3, %bb.4
    liveins: $r0, $r3
    $r1 = ADD_add_r_ri $r0, 1, implicit-def $srcarry
    $r2 = ADD_add_r_ri $r1, 2, implicit-def $srcarry
    $r3 = ADD_add_r_ri $r3, -1, implicit-def $srcarry
    PseudoJNZ $r3, %bb.3

  bb.4.peeled.bottom:
    successors: %bb.5

  bb.5.steady.top:
    successors: %bb.6

  bb.6.steady.inner:
    successors: %bb.6, %bb.7
    liveins: $r0, $r3
    $r1 = ADD_add_r_ri $r0, 1, implicit-def $srcarry
    $r2 = ADD_add_r_ri $r1, 2, implicit-def $srcarry
    $r3 = ADD_add_r_ri $r3, -1, implicit-def $srcarry
    PseudoJNZ $r3, %bb.6

  bb.7.steady.bottom:
    successors: %bb.5, %bb.8
    liveins: $r0
    PseudoJNZ $r0, %bb.5

  bb.8.epilogue:
    RET implicit $lr
    DelayedSchedBarrier

...
)MIR";

// MIR with mismatched inner loops (different opcodes)
const char *MismatchedInnerLoopsMIR = R"MIR(
--- |
  define void @olp_mismatched() {
  entry:
    br label %outer.preheader

  outer.preheader:
    br label %steady.top

  steady.top:
    br label %steady.inner

  steady.inner:
    br i1 true, label %steady.inner, label %steady.bottom, !llvm.loop !0

  steady.bottom:
    br i1 true, label %steady.top, label %peeled.top, !llvm.loop !1

  peeled.top:
    br label %peeled.inner

  peeled.inner:
    br i1 true, label %peeled.inner, label %peeled.bottom, !llvm.loop !2

  peeled.bottom:
    ret void
  }

  !0 = distinct !{!0}
  !1 = distinct !{!1, !3}
  !2 = distinct !{!2}
  !3 = !{!"llvm.loop.hint.aie_outerloop_pipeliner_success", i64 1}

...
---
name:            olp_mismatched
tracksRegLiveness: true
body:             |
  bb.0.entry:
    successors: %bb.1

  bb.1.outer.preheader:
    successors: %bb.2

  bb.2.steady.top:
    successors: %bb.3

  bb.3.steady.inner:
    successors: %bb.3, %bb.4
    liveins: $r0, $r3
    $r1 = ADD_add_r_ri $r0, 1, implicit-def $srcarry
    $r2 = ADD_add_r_ri $r1, 2, implicit-def $srcarry
    $r3 = ADD_add_r_ri $r3, -1, implicit-def $srcarry
    PseudoJNZ $r3, %bb.3

  bb.4.steady.bottom:
    successors: %bb.2, %bb.5
    liveins: $r0
    PseudoJNZ $r0, %bb.2

  bb.5.peeled.top:
    successors: %bb.6

  bb.6.peeled.inner:
    successors: %bb.6, %bb.7
    liveins: $r0, $r3
    NOP
    NOP
    $r3 = ADD_add_r_ri $r3, -1, implicit-def $srcarry
    PseudoJNZ $r3, %bb.6

  bb.7.peeled.bottom:
    RET implicit $lr
    DelayedSchedBarrier

...
)MIR";

TEST_F(AIELoopUtilsTest, OuterLoopStructure_BuildFromNonSpeculative) {
  parseMIR(NonSpeculativeMIR);
  MachineFunction *MF = getMachineFunction("olp_non_speculative");

  // bb.4 is the outer latch (steady.bottom)
  MachineBasicBlock *OuterLatch = getMBB(MF, 4);
  ASSERT_NE(OuterLatch, nullptr);

  auto OLS = OuterLoopStructure::tryBuildFrom(*OuterLatch);
  ASSERT_TRUE(OLS.has_value());

  // Verify all fields are populated
  EXPECT_EQ(OLS->OuterPreheader, getMBB(MF, 1));   // outer.preheader
  EXPECT_EQ(OLS->SteadyTop, getMBB(MF, 2));        // steady.top
  EXPECT_EQ(OLS->SteadyInner, getMBB(MF, 3));      // steady.inner
  EXPECT_EQ(OLS->SteadyBottom, getMBB(MF, 4));     // steady.bottom
  EXPECT_EQ(OLS->PeeledIterTop, getMBB(MF, 5));    // peeled.top
  EXPECT_EQ(OLS->PeeledIterInner, getMBB(MF, 6));  // peeled.inner
  EXPECT_EQ(OLS->PeeledIterBottom, getMBB(MF, 7)); // peeled.bottom

  EXPECT_FALSE(OLS->Speculative);
  EXPECT_TRUE(OLS->hasPeeledIterRegion());
  EXPECT_FALSE(OLS->isFirstIterationPeeled());
  EXPECT_EQ(OLS->PeelMode, OLPPeelMode::PeelLast);
  // bb.7 (peeled.bottom) has no MBB successors (it ends with RET),
  // so ExitBlock is nullptr.
  EXPECT_EQ(OLS->ExitBlock, nullptr);
}

TEST_F(AIELoopUtilsTest, OuterLoopStructure_AmbiguousPreheader) {
  // The entry block also branches straight to the steady top: SteadyTop has
  // two predecessors besides the back edge, so there is no single preheader.
  std::string MIR = NonSpeculativeMIR;
  const std::string Entry = "  bb.0.entry:\n    successors: %bb.1\n";
  MIR.replace(MIR.find(Entry), Entry.size(),
              "  bb.0.entry:\n    successors: %bb.1, %bb.2\n"
              "    liveins: $r0\n    PseudoJNZ $r0, %bb.2\n");
  parseMIR(MIR.c_str());
  MachineFunction *MF = getMachineFunction("olp_non_speculative");

  MachineBasicBlock *OuterLatch = getMBB(MF, 4);
  ASSERT_NE(OuterLatch, nullptr);
  ASSERT_EQ(getMBB(MF, 2)->pred_size(), 3u);

  auto OLS = OuterLoopStructure::tryBuildFrom(*OuterLatch);
  ASSERT_TRUE(OLS.has_value());
  EXPECT_EQ(OLS->OuterPreheader, nullptr);
  EXPECT_EQ(OLS->SteadyTop, getMBB(MF, 2));
  EXPECT_EQ(OLS->PeeledIterTop, getMBB(MF, 5));
  EXPECT_FALSE(OLS->isSafeToRotate());
}

TEST_F(AIELoopUtilsTest, OuterLoopStructure_BuildFromSpeculative) {
  parseMIR(SpeculativeMIR);
  MachineFunction *MF = getMachineFunction("olp_speculative");

  // bb.4 is the outer latch (steady.bottom)
  MachineBasicBlock *OuterLatch = getMBB(MF, 4);
  ASSERT_NE(OuterLatch, nullptr);

  auto OLS = OuterLoopStructure::tryBuildFrom(*OuterLatch);
  ASSERT_TRUE(OLS.has_value());

  // Steady region should be populated
  EXPECT_EQ(OLS->OuterPreheader, getMBB(MF, 1));
  EXPECT_EQ(OLS->SteadyTop, getMBB(MF, 2));
  EXPECT_EQ(OLS->SteadyInner, getMBB(MF, 3));
  EXPECT_EQ(OLS->SteadyBottom, getMBB(MF, 4));

  // Peeled region should be null (speculative mode)
  EXPECT_EQ(OLS->PeeledIterTop, nullptr);
  EXPECT_EQ(OLS->PeeledIterInner, nullptr);
  EXPECT_EQ(OLS->PeeledIterBottom, nullptr);

  EXPECT_TRUE(OLS->Speculative);
  EXPECT_FALSE(OLS->hasPeeledIterRegion());
  EXPECT_FALSE(OLS->isFirstIterationPeeled());
  EXPECT_EQ(OLS->ExitBlock, nullptr);
}

TEST_F(AIELoopUtilsTest, OuterLoopStructure_BuildFromPeelFirst) {
  parseMIR(PeelFirstMIR);
  MachineFunction *MF = getMachineFunction("olp_peel_first");

  // bb.7 is the outer latch (steady.bottom) with peel_mode=first metadata
  MachineBasicBlock *OuterLatch = getMBB(MF, 7);
  ASSERT_NE(OuterLatch, nullptr);

  auto OLS = OuterLoopStructure::tryBuildFrom(*OuterLatch);
  ASSERT_TRUE(OLS.has_value());

  // In peel-first, OuterPreheader is before the first peeled iteration
  EXPECT_EQ(OLS->OuterPreheader, getMBB(MF, 1)); // outer.preheader

  // Steady-state region
  EXPECT_EQ(OLS->SteadyTop, getMBB(MF, 5));    // steady.top
  EXPECT_EQ(OLS->SteadyInner, getMBB(MF, 6));  // steady.inner
  EXPECT_EQ(OLS->SteadyBottom, getMBB(MF, 7)); // steady.bottom

  // Peeled iteration region (first iteration, before the steady loop)
  EXPECT_EQ(OLS->PeeledIterTop, getMBB(MF, 2));    // peeled.top
  EXPECT_EQ(OLS->PeeledIterInner, getMBB(MF, 3));  // peeled.inner
  EXPECT_EQ(OLS->PeeledIterBottom, getMBB(MF, 4)); // peeled.bottom

  // ExitBlock is the epilogue after the steady latch
  EXPECT_EQ(OLS->ExitBlock, getMBB(MF, 8)); // epilogue

  EXPECT_FALSE(OLS->Speculative);
  EXPECT_TRUE(OLS->hasPeeledIterRegion());
  EXPECT_TRUE(OLS->isFirstIterationPeeled());
  EXPECT_EQ(OLS->PeelMode, OLPPeelMode::PeelFirst);

  // Inner loops should also match in the peel-first case
  EXPECT_TRUE(OLS->hasMatchingInnerLoops());
}

TEST_F(AIELoopUtilsTest, OuterLoopStructure_PeelFirstAmbiguousPreheader) {
  // The peel-first CFG where the entry block also branches straight to the
  // first-iteration top: PeeledIterTop has two predecessors, so there is no
  // single block before the prologue.
  std::string MIR = PeelFirstMIR;
  const std::string Entry = "  bb.0.entry:\n    successors: %bb.1\n";
  MIR.replace(MIR.find(Entry), Entry.size(),
              "  bb.0.entry:\n    successors: %bb.1, %bb.2\n"
              "    liveins: $r0\n    PseudoJNZ $r0, %bb.2\n");
  parseMIR(MIR.c_str());
  MachineFunction *MF = getMachineFunction("olp_peel_first");

  MachineBasicBlock *OuterLatch = getMBB(MF, 7);
  ASSERT_NE(OuterLatch, nullptr);
  ASSERT_EQ(getMBB(MF, 2)->pred_size(), 2u);

  auto OLS = OuterLoopStructure::tryBuildFrom(*OuterLatch);
  ASSERT_TRUE(OLS.has_value());
  EXPECT_EQ(OLS->OuterPreheader, nullptr);
  EXPECT_EQ(OLS->PeeledIterTop, getMBB(MF, 2));
  EXPECT_EQ(OLS->SteadyTop, getMBB(MF, 5));
  EXPECT_TRUE(OLS->isFirstIterationPeeled());
}

TEST_F(AIELoopUtilsTest, OuterLoopStructure_UnknownPeelModeReturnsNullopt) {
  // The peel-first CFG with a peel mode this code does not know: it must not
  // be read as peel-last.
  std::string MIR = PeelFirstMIR;
  const std::string Mode = "!\"first\"";
  MIR.replace(MIR.find(Mode), Mode.size(), "!\"middle\"");
  parseMIR(MIR.c_str());
  MachineFunction *MF = getMachineFunction("olp_peel_first");

  MachineBasicBlock *OuterLatch = getMBB(MF, 7);
  ASSERT_NE(OuterLatch, nullptr);

  EXPECT_EQ(getOuterLoopPeelMode(*OuterLatch), std::nullopt);
  EXPECT_FALSE(OuterLoopStructure::tryBuildFrom(*OuterLatch).has_value());
}

TEST_F(AIELoopUtilsTest, OuterLoopStructure_PeelFirstMarkerOnPeelLastCFG) {
  // The peel-last CFG with a peel-first marker: there is no peeled iteration
  // before the steady loop, so the structure is not recognized.
  std::string MIR = NonSpeculativeMIR;
  const std::string LoopID = "  !1 = distinct !{!1, !3}\n";
  MIR.replace(MIR.find(LoopID), LoopID.size(),
              "  !1 = distinct !{!1, !3, !4}\n"
              "  !4 = !{!\"llvm.loop.hint.aie_outerloop_pipeliner_peel_mode\", "
              "!\"first\"}\n");
  parseMIR(MIR.c_str());
  MachineFunction *MF = getMachineFunction("olp_non_speculative");

  MachineBasicBlock *OuterLatch = getMBB(MF, 4);
  ASSERT_NE(OuterLatch, nullptr);

  EXPECT_EQ(getOuterLoopPeelMode(*OuterLatch), OLPPeelMode::PeelFirst);
  EXPECT_FALSE(OuterLoopStructure::tryBuildFrom(*OuterLatch).has_value());
}

TEST_F(AIELoopUtilsTest, OuterLoopStructure_SpeculativeIgnoresPeelMode) {
  // A speculative loop peels no iteration; a peel-mode marker on it does not
  // change the structure.
  std::string MIR = SpeculativeMIR;
  const std::string LoopID = "  !1 = distinct !{!1, !2, !3}\n";
  MIR.replace(MIR.find(LoopID), LoopID.size(),
              "  !1 = distinct !{!1, !2, !3, !4}\n"
              "  !4 = !{!\"llvm.loop.hint.aie_outerloop_pipeliner_peel_mode\", "
              "!\"first\"}\n");
  parseMIR(MIR.c_str());
  MachineFunction *MF = getMachineFunction("olp_speculative");

  MachineBasicBlock *OuterLatch = getMBB(MF, 4);
  ASSERT_NE(OuterLatch, nullptr);

  auto OLS = OuterLoopStructure::tryBuildFrom(*OuterLatch);
  ASSERT_TRUE(OLS.has_value());
  EXPECT_TRUE(OLS->Speculative);
  EXPECT_FALSE(OLS->hasPeeledIterRegion());
  EXPECT_FALSE(OLS->isFirstIterationPeeled());
  EXPECT_EQ(OLS->SteadyTop, getMBB(MF, 2));
  EXPECT_EQ(OLS->PeeledIterTop, nullptr);
}

TEST_F(AIELoopUtilsTest, OuterLoopStructure_NonOLPReturnsNullopt) {
  parseMIR(NonOLPMIR);
  MachineFunction *MF = getMachineFunction("non_olp");

  // bb.1 is a simple loop without OLP metadata
  MachineBasicBlock *LoopBlock = getMBB(MF, 1);
  ASSERT_NE(LoopBlock, nullptr);

  auto OLS = OuterLoopStructure::tryBuildFrom(*LoopBlock);
  EXPECT_FALSE(OLS.has_value());
}

TEST_F(AIELoopUtilsTest, OuterLoopStructure_HasMatchingInnerLoops) {
  parseMIR(NonSpeculativeMIR);
  MachineFunction *MF = getMachineFunction("olp_non_speculative");

  MachineBasicBlock *OuterLatch = getMBB(MF, 4);
  auto OLS = OuterLoopStructure::tryBuildFrom(*OuterLatch);
  ASSERT_TRUE(OLS.has_value());

  // Both inner loops have the same instructions (ADD, ADD, PseudoLoopEnd)
  EXPECT_TRUE(OLS->hasMatchingInnerLoops());
}

TEST_F(AIELoopUtilsTest, OuterLoopStructure_MismatchedInnerLoops) {
  parseMIR(MismatchedInnerLoopsMIR);
  MachineFunction *MF = getMachineFunction("olp_mismatched");

  MachineBasicBlock *OuterLatch = getMBB(MF, 4);
  auto OLS = OuterLoopStructure::tryBuildFrom(*OuterLatch);
  ASSERT_TRUE(OLS.has_value());

  // Inner loops have different opcodes (ADD vs SUB)
  EXPECT_FALSE(OLS->hasMatchingInnerLoops());
}

TEST_F(AIELoopUtilsTest, IsSingleMBBLoop) {
  parseMIR(NonSpeculativeMIR);
  MachineFunction *MF = getMachineFunction("olp_non_speculative");

  // bb.3 (steady.inner) is a single-MBB loop
  EXPECT_TRUE(isSingleMBBLoop(getMBB(MF, 3)));
  // bb.6 (peeled.inner) is a single-MBB loop
  EXPECT_TRUE(isSingleMBBLoop(getMBB(MF, 6)));
  // bb.4 (steady.bottom) is not a single-MBB loop
  EXPECT_FALSE(isSingleMBBLoop(getMBB(MF, 4)));
  // bb.1 (outer.preheader) is not a loop
  EXPECT_FALSE(isSingleMBBLoop(getMBB(MF, 1)));
}

TEST_F(AIELoopUtilsTest, IsOuterLoopPipelined) {
  parseMIR(NonSpeculativeMIR);
  MachineFunction *MF = getMachineFunction("olp_non_speculative");

  // bb.4 (steady.bottom) has OLP metadata
  EXPECT_TRUE(isOuterLoopPipelined(*getMBB(MF, 4)));
  // bb.3 (steady.inner) does not have OLP metadata
  EXPECT_FALSE(isOuterLoopPipelined(*getMBB(MF, 3)));
}

TEST_F(AIELoopUtilsTest, IsOuterLoopSpeculative) {
  parseMIR(SpeculativeMIR);
  MachineFunction *MF = getMachineFunction("olp_speculative");

  // bb.4 (steady.bottom) has speculative metadata
  EXPECT_TRUE(isOuterLoopSpeculative(*getMBB(MF, 4)));
}

/// Exercises getExactTripCount, which needs a real block: it reads iteration
/// count metadata off the IR block and the pipeliner's adjustment off the ZOL
/// setup in the preheader.
class ExactTripCountTest : public testing::Test {
protected:
  static const char *MIRString;
  LLVMContext Context;
  std::unique_ptr<TargetMachine> TM;
  std::unique_ptr<MachineModuleInfo> MMI;
  std::unique_ptr<MIRParser> Parser;
  std::unique_ptr<Module> M;

  static void SetUpTestSuite() {
    LLVMInitializeAIETargetInfo();
    LLVMInitializeAIETarget();
    LLVMInitializeAIETargetMC();
  }

  void SetUp() override {
    const std::string TT = Triple::normalize("aie4--");
    std::string Error;
    const Target *TheTarget = TargetRegistry::lookupTarget(TT, Error);
    ASSERT_NE(TheTarget, nullptr) << Error;
    TM.reset(static_cast<TargetMachine *>(TheTarget->createTargetMachine(
        Triple(TT), "", "", TargetOptions(), std::nullopt, std::nullopt,
        CodeGenOptLevel::Default)));
    ASSERT_NE(TM, nullptr);

    Parser = createMIRParser(MemoryBuffer::getMemBuffer(MIRString), Context);
    ASSERT_NE(Parser, nullptr);
    M = Parser->parseIRModule();
    ASSERT_NE(M, nullptr);
    M->setTargetTriple(TM->getTargetTriple());
    M->setDataLayout(TM->createDataLayout());
    MMI = std::make_unique<MachineModuleInfo>(TM.get());
    ASSERT_FALSE(Parser->parseMachineFunctions(*M, *MMI));
  }

  std::optional<int64_t> getExactTripCount(StringRef FunctionName,
                                           unsigned LoopBlockNumber) {
    Function *F = M->getFunction(FunctionName);
    assert(F && "missing test function");
    MachineFunction &MF = MMI->getOrCreateMachineFunction(*F);
    const auto &TII = static_cast<const AIEBaseInstrInfo &>(
        *MF.getSubtarget().getInstrInfo());
    return AIELoopUtils::getExactTripCount(
        *MF.getBlockNumbered(LoopBlockNumber), TII);
  }

  std::optional<int64_t> getIterationUpperBound(StringRef FunctionName,
                                                unsigned LoopBlockNumber) {
    Function *F = M->getFunction(FunctionName);
    assert(F && "missing test function");
    MachineFunction &MF = MMI->getOrCreateMachineFunction(*F);
    return AIELoopUtils::getIterationUpperBound(
        *MF.getBlockNumbered(LoopBlockNumber));
  }
};

const char *ExactTripCountTest::MIRString = R"MIR(
--- |
  define void @exact_no_swp() {
  entry:
    br label %loop
  loop:
    br i1 undef, label %loop, label %exit, !llvm.loop !0
  exit:
    ret void
  }

  define void @exact_with_swp() {
  entry:
    br label %loop
  loop:
    br i1 undef, label %loop, label %exit, !llvm.loop !0
  exit:
    ret void
  }

  define void @inexact() {
  entry:
    br label %loop
  loop:
    br i1 undef, label %loop, label %exit, !llvm.loop !2
  exit:
    ret void
  }

  define void @swp_consumes_count() {
  entry:
    br label %loop
  loop:
    br i1 undef, label %loop, label %exit, !llvm.loop !4
  exit:
    ret void
  }

  define void @multi_block() {
  entry:
    br label %loop
  loop:
    br i1 undef, label %latch, label %exit, !llvm.loop !0
  latch:
    br label %loop
  exit:
    ret void
  }

  !0 = distinct !{!0, !1}
  !1 = !{!"llvm.loop.itercount.range", i32 6, i32 6}
  !2 = distinct !{!2, !3}
  !3 = !{!"llvm.loop.itercount.range", i32 4, i32 8}
  !4 = distinct !{!4, !5}
  !5 = !{!"llvm.loop.itercount.range", i32 4, i32 4}
...
---
name:            exact_no_swp
alignment:       16
tracksRegLiveness: true
body:             |
  bb.0.entry:
    successors: %bb.1
    $r0 = MOVXM_lng_cg 6
    $lc = ADD_NC_add_lc_ri $r0, 0
    MOVXM_lng_cg_ls_abs %bb.1, implicit-def $ls
    MOVXM_lng_cg_le_abs <mcsymbol .L_LEnd0>, implicit-def $le

  bb.1.loop:
    successors: %bb.1, %bb.2
    PseudoLoopEnd <mcsymbol .L_LEnd0>, %bb.1

  bb.2.exit:
    JL_lng_jump_link_imm 0, implicit-def $lr
    DelayedSchedBarrier csr_aie4
...
---
name:            exact_with_swp
alignment:       16
tracksRegLiveness: true
body:             |
  bb.0.entry:
    successors: %bb.1
    $r0 = MOVXM_lng_cg 6
    $lc = ADD_NC_add_lc_ri $r0, -4
    MOVXM_lng_cg_ls_abs %bb.1, implicit-def $ls
    MOVXM_lng_cg_le_abs <mcsymbol .L_LEnd1>, implicit-def $le

  bb.1.loop:
    successors: %bb.1, %bb.2
    PseudoLoopEnd <mcsymbol .L_LEnd1>, %bb.1

  bb.2.exit:
    JL_lng_jump_link_imm 0, implicit-def $lr
    DelayedSchedBarrier csr_aie4
...
---
name:            inexact
alignment:       16
tracksRegLiveness: true
body:             |
  bb.0.entry:
    successors: %bb.1
    $r0 = MOVXM_lng_cg 6
    $lc = ADD_NC_add_lc_ri $r0, 0
    MOVXM_lng_cg_ls_abs %bb.1, implicit-def $ls
    MOVXM_lng_cg_le_abs <mcsymbol .L_LEnd2>, implicit-def $le

  bb.1.loop:
    successors: %bb.1, %bb.2
    PseudoLoopEnd <mcsymbol .L_LEnd2>, %bb.1

  bb.2.exit:
    JL_lng_jump_link_imm 0, implicit-def $lr
    DelayedSchedBarrier csr_aie4
...
---
name:            swp_consumes_count
alignment:       16
tracksRegLiveness: true
body:             |
  bb.0.entry:
    successors: %bb.1
    $r0 = MOVXM_lng_cg 4
    $lc = ADD_NC_add_lc_ri $r0, -4
    MOVXM_lng_cg_ls_abs %bb.1, implicit-def $ls
    MOVXM_lng_cg_le_abs <mcsymbol .L_LEnd3>, implicit-def $le

  bb.1.loop:
    successors: %bb.1, %bb.2
    PseudoLoopEnd <mcsymbol .L_LEnd3>, %bb.1

  bb.2.exit:
    JL_lng_jump_link_imm 0, implicit-def $lr
    DelayedSchedBarrier csr_aie4
...
---
name:            multi_block
alignment:       16
tracksRegLiveness: true
body:             |
  bb.0.entry:
    successors: %bb.1
    $r0 = MOVXM_lng_cg 6
    $lc = ADD_NC_add_lc_ri $r0, 0

  bb.1.loop:
    successors: %bb.2, %bb.3
    liveins: $r0
    JNZ_lng_jumpc_imm $r0, %bb.3
    DelayedSchedBarrier

  bb.2.latch:
    successors: %bb.1
    liveins: $r0
    J_lng_jump_imm %bb.1
    DelayedSchedBarrier

  bb.3.exit:
    JL_lng_jump_link_imm 0, implicit-def $lr
    DelayedSchedBarrier csr_aie4
...
)MIR";

TEST_F(ExactTripCountTest, UnpipelinedLoopUsesTheDeclaredCount) {
  EXPECT_EQ(getExactTripCount("exact_no_swp", 1), 6);
}

TEST_F(ExactTripCountTest, PipelinedKernelSubtractsThePeeledIterations) {
  EXPECT_EQ(getExactTripCount("exact_with_swp", 1), 2);
}

/// The same block, the same metadata, two different correct answers. The
/// bound must stay pre-SWP while the trip count must not.
TEST_F(ExactTripCountTest, UpperBoundIgnoresThePipelinerAdjustment) {
  EXPECT_EQ(getIterationUpperBound("exact_with_swp", 1), 6);
  EXPECT_EQ(getExactTripCount("exact_with_swp", 1), 2);
}

TEST_F(ExactTripCountTest, InexactRangeYieldsNothing) {
  EXPECT_FALSE(getExactTripCount("inexact", 1));
}

/// Peeling the whole loop leaves no kernel iteration to count.
TEST_F(ExactTripCountTest, AdjustmentConsumingTheCountYieldsNothing) {
  EXPECT_FALSE(getExactTripCount("swp_consumes_count", 1));
}

TEST_F(ExactTripCountTest, MultiBlockLoopYieldsNothing) {
  EXPECT_FALSE(getExactTripCount("multi_block", 1));
}

} // anonymous namespace
