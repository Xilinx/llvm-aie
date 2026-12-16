//===- InterBlockEdgesTest.cpp --------------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//

#include "AIEDataDependenceHelper.h"
#include "AIEMaxLatencyFinder.h"
#include "AIETestTarget.h"
#include "ScheduleDAGMITestUtils.h"

using namespace llvm;
using namespace llvm::AIE;
using Side = InterBlockEdges::Side;
using Part = InterBlockEdges::Part;

namespace {

class InterBlockEdgesTest : public ScheduleDAGMITest {
public:
  InterBlockEdgesTest()
      : ScheduleDAGMITest(AIE::createAIETestTargetMachine()) {}

protected:
  void SetUp() override { SchedCtx.MF = MF.get(); }

  InterBlockEdges makeDAG() { return InterBlockEdges(SchedCtx); }

  /// Add Pre and Post as the free regions of the two sides of DAG, and seal
  /// its regions.
  static void buildFreeRegions(InterBlockEdges &DAG,
                               ArrayRef<MachineInstr *> Pre,
                               ArrayRef<MachineInstr *> Post) {
    InterBlockEdges::RegionBuilder Builder(DAG);
    Builder.beginRegion(Side::Pre, Part::Free);
    for (MachineInstr *MI : Pre)
      Builder.addNode(MI);
    Builder.beginRegion(Side::Post, Part::Free);
    for (MachineInstr *MI : Post)
      Builder.addNode(MI);
    Builder.finish();
  }

  static void addDep(SUnit &Pred, SUnit &Succ, int Latency) {
    SDep Dep(&Pred, SDep::Artificial);
    Dep.setLatency(Latency);
    Succ.addPred(Dep, /*Required=*/true);
  }

  /// Latency adds into the successor's depth and the predecessor's height.
  /// This holds for every edge, on either side of the boundary and across it.
  static void expectDep(const SUnit &Pred, const SUnit &Succ,
                        unsigned Latency) {
    EXPECT_GE(Succ.getDepth(), Pred.getDepth() + Latency);
    EXPECT_GE(Pred.getHeight(), Succ.getHeight() + Latency);
  }
};

TEST_F(InterBlockEdgesTest, PreVsPostClassification) {
  auto *Pre = appendPlainInstr();
  auto *Post = appendPlainInstr();
  InterBlockEdges DAG = makeDAG();

  buildFreeRegions(DAG, {Pre}, {Post});

  const SUnit *PreSU = DAG.getNode(Side::Pre, Pre);
  const SUnit *PostSU = DAG.getNode(Side::Post, Post);
  ASSERT_NE(PreSU, nullptr);
  ASSERT_NE(PostSU, nullptr);
  EXPECT_TRUE(DAG.is(*PreSU, Side::Pre));
  EXPECT_FALSE(DAG.is(*PreSU, Side::Post));
  EXPECT_EQ(DAG.getNode(Side::Pre, Post), nullptr);
  EXPECT_TRUE(DAG.is(*PostSU, Side::Post));
  EXPECT_FALSE(DAG.is(*PostSU, Side::Pre));
}

TEST_F(InterBlockEdgesTest, SameMIOnBothSides) {
  auto *MI = appendPlainInstr();
  InterBlockEdges DAG = makeDAG();

  buildFreeRegions(DAG, {MI}, {MI});

  const SUnit *PreSU = DAG.getNode(Side::Pre, MI);
  const SUnit *PostSU = DAG.getNode(Side::Post, MI);
  ASSERT_NE(PreSU, nullptr);
  ASSERT_NE(PostSU, nullptr);
  EXPECT_NE(PreSU, PostSU);
  EXPECT_FALSE(DAG.is(*PreSU, Side::Post));
  EXPECT_TRUE(DAG.is(*PostSU, Side::Post));
}

TEST_F(InterBlockEdgesTest, PostDepthRecording) {
  auto *Post = appendPlainInstr();
  auto *Unknown = appendPlainInstr();
  InterBlockEdges DAG = makeDAG();

  buildFreeRegions(DAG, {}, {Post});
  const SUnit *PostSU = DAG.getNode(Side::Post, Post);
  ASSERT_NE(PostSU, nullptr);

  EXPECT_FALSE(DAG.getBoundaryDistance(*PostSU).has_value());
  EXPECT_EQ(DAG.getBoundaryDistance(*PostSU).value_or(42), 42);
  EXPECT_EQ(DAG.getDepths(Side::Post).getRegionMax(), 0);

  DAG.getDepths(Side::Post).record(Post, 3);
  EXPECT_TRUE(DAG.getBoundaryDistance(*PostSU).has_value());
  EXPECT_EQ(DAG.getBoundaryDistance(*PostSU).value_or(42), 3);
  EXPECT_EQ(DAG.getDepths(Side::Post).getRegionMax(), 3);

  DAG.getDepths(Side::Post).record(7);
  EXPECT_EQ(DAG.getBoundaryDistance(*PostSU).value_or(42), 3);
  EXPECT_EQ(DAG.getDepths(Side::Post).getRegionMax(), 7);

  DAG.getDepths(Side::Post).record(Unknown, 9);
  EXPECT_EQ(DAG.getNode(Side::Post, Unknown), nullptr);
  EXPECT_EQ(DAG.getDepths(Side::Post).getRegionMax(), 9);

  DAG.getDepths(Side::Post).clear();
  EXPECT_FALSE(DAG.getBoundaryDistance(*PostSU).has_value());
  EXPECT_EQ(DAG.getBoundaryDistance(*PostSU).value_or(42), 42);
  EXPECT_EQ(DAG.getDepths(Side::Post).getRegionMax(), 0);
}

TEST_F(InterBlockEdgesTest, PreDepthRecording) {
  auto *Pre = appendPlainInstr();
  auto *Unknown = appendPlainInstr();
  InterBlockEdges DAG = makeDAG();

  buildFreeRegions(DAG, {Pre}, {});
  const SUnit *PreSU = DAG.getNode(Side::Pre, Pre);
  ASSERT_NE(PreSU, nullptr);

  EXPECT_FALSE(DAG.getBoundaryDistance(*PreSU).has_value());
  EXPECT_EQ(DAG.getBoundaryDistance(*PreSU).value_or(99), 99);
  EXPECT_EQ(DAG.getDepths(Side::Pre).getRegionMax(), 0);

  DAG.getDepths(Side::Pre).record(Pre, -3);
  EXPECT_TRUE(DAG.getBoundaryDistance(*PreSU).has_value());
  EXPECT_EQ(DAG.getBoundaryDistance(*PreSU).value_or(99), -3);
  // Region max starts at 0, so a negative record does not lower it.
  EXPECT_EQ(DAG.getDepths(Side::Pre).getRegionMax(), 0);

  DAG.getDepths(Side::Pre).record(1);
  EXPECT_EQ(DAG.getBoundaryDistance(*PreSU).value_or(99), -3);
  EXPECT_EQ(DAG.getDepths(Side::Pre).getRegionMax(), 1);

  DAG.getDepths(Side::Pre).record(Unknown, 5);
  EXPECT_EQ(DAG.getNode(Side::Pre, Unknown), nullptr);
  EXPECT_EQ(DAG.getDepths(Side::Pre).getRegionMax(), 5);

  DAG.getDepths(Side::Pre).clear();
  EXPECT_FALSE(DAG.getBoundaryDistance(*PreSU).has_value());
  EXPECT_EQ(DAG.getBoundaryDistance(*PreSU).value_or(99), 99);
  EXPECT_EQ(DAG.getDepths(Side::Pre).getRegionMax(), 0);
}

TEST_F(InterBlockEdgesTest, RegionParts) {
  auto *PreTop = appendPlainInstr();
  auto *PreFree = appendPlainInstr();
  auto *PreBot = appendPlainInstr();
  auto *PostTop = appendPlainInstr();
  auto *PostFree = appendPlainInstr();
  auto *PostBot = appendPlainInstr();
  InterBlockEdges DAG = makeDAG();

  InterBlockEdges::RegionBuilder Builder(DAG);
  Builder.beginRegion(Side::Pre, Part::TopFixed);
  Builder.addNode(PreTop);
  Builder.beginRegion(Side::Pre, Part::Free);
  Builder.addNode(PreFree);
  Builder.beginRegion(Side::Pre, Part::BotFixed);
  Builder.addNode(PreBot);
  Builder.beginRegion(Side::Post, Part::TopFixed);
  Builder.addNode(PostTop);
  Builder.beginRegion(Side::Post, Part::Free);
  Builder.addNode(PostFree);
  Builder.beginRegion(Side::Post, Part::BotFixed);
  Builder.addNode(PostBot);
  Builder.finish();
  DAG.getDepths(Side::Pre).record(PreBot, -1);

  const SUnit *PreTopSU = DAG.getNode(Side::Pre, PreTop);
  const SUnit *PreFreeSU = DAG.getNode(Side::Pre, PreFree);
  const SUnit *PreBotSU = DAG.getNode(Side::Pre, PreBot);
  const SUnit *PostTopSU = DAG.getNode(Side::Post, PostTop);
  const SUnit *PostFreeSU = DAG.getNode(Side::Post, PostFree);
  const SUnit *PostBotSU = DAG.getNode(Side::Post, PostBot);
  ASSERT_NE(PreTopSU, nullptr);
  ASSERT_NE(PreFreeSU, nullptr);
  ASSERT_NE(PreBotSU, nullptr);
  ASSERT_NE(PostTopSU, nullptr);
  ASSERT_NE(PostFreeSU, nullptr);
  ASSERT_NE(PostBotSU, nullptr);

  EXPECT_TRUE(DAG.isFixedNode(*PreTopSU));
  EXPECT_FALSE(DAG.isFixedNode(*PreFreeSU));
  EXPECT_TRUE(DAG.isFixedNode(*PreBotSU));
  EXPECT_TRUE(DAG.isFixedNode(*PostTopSU));
  EXPECT_FALSE(DAG.isFixedNode(*PostFreeSU));
  EXPECT_TRUE(DAG.isFixedNode(*PostBotSU));

  // Only the predecessor's BotFixed range carries a pre-depth.
  EXPECT_FALSE(DAG.is(*PreTopSU, Side::Pre, Part::BotFixed));
  EXPECT_FALSE(DAG.is(*PreFreeSU, Side::Pre, Part::BotFixed));
  EXPECT_TRUE(DAG.is(*PreBotSU, Side::Pre, Part::BotFixed));
  EXPECT_FALSE(DAG.is(*PostTopSU, Side::Pre, Part::BotFixed));
  EXPECT_FALSE(DAG.is(*PostBotSU, Side::Pre, Part::BotFixed));
  const std::optional<int> PreBotDepth = DAG.getBoundaryDistance(*PreBotSU);
  ASSERT_TRUE(PreBotDepth.has_value());
  EXPECT_EQ(*PreBotDepth, -1);

  // A rebuild after clear() can classify the same instructions differently.
  DAG.clear();
  buildFreeRegions(DAG, {PreTop}, {PostBot});
  EXPECT_FALSE(DAG.isFixedNode(*DAG.getNode(Side::Pre, PreTop)));
  EXPECT_FALSE(DAG.isFixedNode(*DAG.getNode(Side::Post, PostBot)));
}

TEST_F(InterBlockEdgesTest, ClearResetsDAGAndMaps) {
  auto *Pre = appendPlainInstr();
  auto *Post = appendPlainInstr();
  InterBlockEdges DAG = makeDAG();

  buildFreeRegions(DAG, {Pre}, {Post});
  DAG.getDepths(Side::Post).record(Post, 4);
  DAG.getDepths(Side::Pre).record(Pre, -2);

  DAG.clear();

  EXPECT_EQ(DAG.begin(), DAG.end());
  EXPECT_EQ(DAG.getDepths(Side::Post).getRegionMax(), 0);
  EXPECT_EQ(DAG.getDepths(Side::Pre).getRegionMax(), 0);

  // A rebuild can place the same instruction at a new index. The old map entry
  // must not win.
  auto *First = appendPlainInstr();
  auto *Second = appendPlainInstr();
  buildFreeRegions(DAG, {First, Second}, {Post});
  EXPECT_EQ(DAG.getNode(Side::Pre, Pre), nullptr);
  const SUnit *Rebuilt = DAG.getNode(Side::Post, Post);
  ASSERT_TRUE(Rebuilt);
  EXPECT_EQ(Rebuilt->getInstr(), Post);
}

TEST_F(InterBlockEdgesTest, ComputeMinEntryLatencyFromKnownDepths) {
  auto *LoopD = appendPlainInstr();
  auto *Top0 = appendPlainInstr();
  auto *Top2 = appendPlainInstr();
  auto *OtherFree = appendPlainInstr();
  auto *Free = appendPlainInstr();
  InterBlockEdges DAG = makeDAG();

  buildFreeRegions(DAG, {LoopD}, {Top0, Top2, OtherFree, Free});
  DAG.getDepths(Side::Pre).record(LoopD, 3);
  DAG.getDepths(Side::Post).record(Top0, 0);
  DAG.getDepths(Side::Post).record(Top2, 2);

  SUnit *LoopDSU = const_cast<SUnit *>(DAG.getNode(Side::Pre, LoopD));
  SUnit *Top0SU = const_cast<SUnit *>(DAG.getNode(Side::Post, Top0));
  SUnit *Top2SU = const_cast<SUnit *>(DAG.getNode(Side::Post, Top2));
  SUnit *OtherFreeSU = const_cast<SUnit *>(DAG.getNode(Side::Post, OtherFree));
  SUnit *FreeSU = const_cast<SUnit *>(DAG.getNode(Side::Post, Free));
  ASSERT_NE(LoopDSU, nullptr);
  ASSERT_NE(Top0SU, nullptr);
  ASSERT_NE(Top2SU, nullptr);
  ASSERT_NE(OtherFreeSU, nullptr);
  ASSERT_NE(FreeSU, nullptr);

  // No preds: unconstrained, free to issue alongside the fixed region.
  EXPECT_EQ(computeMinEntryLatency(*FreeSU, DAG), 0);

  // A pred without a recorded depth carries no position information.
  addDep(*OtherFreeSU, *FreeSU, 10);
  EXPECT_EQ(computeMinEntryLatency(*FreeSU, DAG), 0);

  addDep(*Top0SU, *FreeSU, 1);
  EXPECT_EQ(computeMinEntryLatency(*FreeSU, DAG), 1);

  addDep(*Top2SU, *FreeSU, 2);
  EXPECT_EQ(computeMinEntryLatency(*FreeSU, DAG), 4);

  addDep(*LoopDSU, *FreeSU, 2);
  EXPECT_EQ(computeMinEntryLatency(*FreeSU, DAG), 5);

  expectDep(*OtherFreeSU, *FreeSU, 10);
  expectDep(*Top0SU, *FreeSU, 1);
  expectDep(*Top2SU, *FreeSU, 2);
  expectDep(*LoopDSU, *FreeSU, 2);
}

TEST_F(InterBlockEdgesTest, ComputeMinEntryLatencyFromEpilogueLoopPreBoundary) {
  // Loop bundles on the loop-to-latch edge are recorded at Depth = I - L;
  // the last bundle is -1 (one cycle before epilogue cycle 0).
  auto *LoopEarlier = appendPlainInstr();
  auto *LoopLast = appendPlainInstr();
  auto *Free = appendPlainInstr();
  InterBlockEdges DAG = makeDAG();

  buildFreeRegions(DAG, {LoopEarlier, LoopLast}, {Free});
  DAG.getDepths(Side::Pre).record(LoopEarlier, -2);
  DAG.getDepths(Side::Pre).record(LoopLast, -1);

  SUnit *EarlierSU = const_cast<SUnit *>(DAG.getNode(Side::Pre, LoopEarlier));
  SUnit *LastSU = const_cast<SUnit *>(DAG.getNode(Side::Pre, LoopLast));
  SUnit *FreeSU = const_cast<SUnit *>(DAG.getNode(Side::Post, Free));
  ASSERT_NE(EarlierSU, nullptr);
  ASSERT_NE(LastSU, nullptr);
  ASSERT_NE(FreeSU, nullptr);

  // Latency 1 from depth -1 does not push past EntrySU cycle 0.
  addDep(*LastSU, *FreeSU, 1);
  EXPECT_EQ(computeMinEntryLatency(*FreeSU, DAG), 0);

  addDep(*LastSU, *FreeSU, 4);
  EXPECT_EQ(computeMinEntryLatency(*FreeSU, DAG), 3);

  addDep(*EarlierSU, *FreeSU, 6);
  EXPECT_EQ(computeMinEntryLatency(*FreeSU, DAG), 4);

  expectDep(*LastSU, *FreeSU, 4);
  expectDep(*EarlierSU, *FreeSU, 6);
}

} // namespace
