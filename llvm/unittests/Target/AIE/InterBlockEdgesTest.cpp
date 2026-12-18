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
#include "llvm/CodeGen/MachineInstrBuilder.h"
#include "llvm/CodeGen/TargetInstrInfo.h"
#include "llvm/CodeGenTypes/LowLevelType.h"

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
  /// The instructions of the six regions, each in program order.
  class Regions {
  public:
    std::vector<MachineInstr *> PreTop, PreFree, PreBot;
    std::vector<MachineInstr *> PostTop, PostFree, PostBot;
  };

  void SetUp() override {
    SchedCtx.MF = MF.get();
    // InterBlockEdges is built after register allocation, where every
    // instruction must have operand latencies.
    MF->getProperties().set(MachineFunctionProperties::Property::NoVRegs);
    // Register queries such as isConstantPhysReg() need the reserved
    // registers.
    MF->getRegInfo().freezeReservedRegs();
  }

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

  /// Add the instructions of \p R to \p DAG region by region, seal the
  /// regions and build the edges.
  static void buildEdges(InterBlockEdges &DAG, const Regions &R) {
    InterBlockEdges::RegionBuilder Builder(DAG);
    const auto AddRegion = [&](Side S, Part P,
                               ArrayRef<MachineInstr *> Instrs) {
      Builder.beginRegion(S, P);
      for (MachineInstr *MI : Instrs)
        Builder.addNode(MI);
    };
    AddRegion(Side::Pre, Part::TopFixed, R.PreTop);
    AddRegion(Side::Pre, Part::Free, R.PreFree);
    AddRegion(Side::Pre, Part::BotFixed, R.PreBot);
    AddRegion(Side::Post, Part::TopFixed, R.PostTop);
    AddRegion(Side::Post, Part::Free, R.PostFree);
    AddRegion(Side::Post, Part::BotFixed, R.PostBot);
    Builder.finish();
    DAG.buildEdges();
  }

  /// Append a test instruction with opcode \p Opcode.
  MachineInstrBuilder append(unsigned Opcode) {
    const TargetInstrInfo &TII = *MF->getSubtarget().getInstrInfo();
    return BuildMI(*MBB, MBB->end(), DebugLoc(), TII.get(Opcode));
  }

  /// Append ADD Rd, Rs, Rt.
  MachineInstr *appendAdd(unsigned Rd, unsigned Rs, unsigned Rt) {
    return append(TestOps::ADD).addDef(Rd).addUse(Rs).addUse(Rt);
  }

  /// A memory operand of an unknown object, which may alias any other
  /// access. With it, a load or store is no global memory object.
  MachineMemOperand *makeMemOperand(MachineMemOperand::Flags Flags) {
    return MF->getMachineMemOperand(MachinePointerInfo(), Flags,
                                    LLT::scalar(32), Align(4));
  }

  /// Append LOAD Rd, Rp.
  MachineInstr *appendLoad(unsigned Rd, unsigned Rp) {
    return append(TestOps::LOAD)
        .addDef(Rd)
        .addUse(Rp)
        .addMemOperand(makeMemOperand(MachineMemOperand::MOLoad));
  }

  /// Append STORE Rs, Rp.
  MachineInstr *appendStore(unsigned Rs, unsigned Rp) {
    return append(TestOps::STORE)
        .addUse(Rs)
        .addUse(Rp)
        .addMemOperand(makeMemOperand(MachineMemOperand::MOStore));
  }

  /// The latency of the edge of kind \p Kind from \p Src to \p Dst, or
  /// nullopt if there is none.
  static std::optional<int> getLatency(const SUnit *Src, const SUnit *Dst,
                                       SDep::Kind Kind) {
    for (const SDep &Dep : Dst->Preds)
      if (Dep.getSUnit() == Src && Dep.getKind() == Kind)
        return Dep.getSignedLatency();
    return std::nullopt;
  }

  /// True if \p Dst has an edge of kind \p Kind from \p Src.
  static bool hasEdge(const SUnit *Src, const SUnit *Dst, SDep::Kind Kind) {
    return getLatency(Src, Dst, Kind).has_value();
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

// In the tests of the edges below, R6 and R7 are never written. They are
// constant registers, whose reads get no edges. Every reader of a register
// writes a register of its own.

// The TopFixed and BotFixed regions of one side are connected, also when no
// free node lies in between.
TEST_F(InterBlockEdgesTest, FixedRegionsOfOneSideAreConnected) {
  auto *PreDef = appendAdd(TestRegs::R0, TestRegs::R6, TestRegs::R7);
  auto *PreUse = appendAdd(TestRegs::R4, TestRegs::R0, TestRegs::R7);
  auto *PostDef = appendAdd(TestRegs::R1, TestRegs::R6, TestRegs::R7);
  auto *PostUse = appendAdd(TestRegs::R5, TestRegs::R1, TestRegs::R7);
  InterBlockEdges DAG = makeDAG();
  Regions R;
  R.PreTop = {PreDef};
  R.PreBot = {PreUse};
  R.PostTop = {PostDef};
  R.PostBot = {PostUse};
  buildEdges(DAG, R);

  EXPECT_TRUE(hasEdge(DAG.getNode(Side::Pre, PreDef),
                      DAG.getNode(Side::Pre, PreUse), SDep::Data));
  EXPECT_TRUE(hasEdge(DAG.getNode(Side::Post, PostDef),
                      DAG.getNode(Side::Post, PostUse), SDep::Data));
}

// A free region that does not access the register does not separate the
// fixed regions around it.
TEST_F(InterBlockEdgesTest, UnrelatedFreeNodesDoNotSeparateFixedRegions) {
  auto *Def = appendAdd(TestRegs::R0, TestRegs::R6, TestRegs::R7);
  auto *Other = appendAdd(TestRegs::R1, TestRegs::R6, TestRegs::R7);
  auto *Use = appendAdd(TestRegs::R4, TestRegs::R0, TestRegs::R7);
  InterBlockEdges DAG = makeDAG();
  Regions R;
  R.PreTop = {Def};
  R.PreFree = {Other};
  R.PreBot = {Use};
  buildEdges(DAG, R);

  EXPECT_TRUE(hasEdge(DAG.getNode(Side::Pre, Def), DAG.getNode(Side::Pre, Use),
                      SDep::Data));
}

// A free def in between hides a fixed def from a later fixed use: the
// dependence is implied through the free node.
TEST_F(InterBlockEdgesTest, FreeDefHidesFixedDef) {
  auto *Def = appendAdd(TestRegs::R0, TestRegs::R6, TestRegs::R7);
  auto *Redef = appendAdd(TestRegs::R0, TestRegs::R6, TestRegs::R7);
  auto *Use = appendAdd(TestRegs::R4, TestRegs::R0, TestRegs::R7);
  InterBlockEdges DAG = makeDAG();
  Regions R;
  R.PreTop = {Def};
  R.PreFree = {Redef};
  R.PreBot = {Use};
  buildEdges(DAG, R);

  const SUnit *DefSU = DAG.getNode(Side::Pre, Def);
  const SUnit *RedefSU = DAG.getNode(Side::Pre, Redef);
  const SUnit *UseSU = DAG.getNode(Side::Pre, Use);
  EXPECT_FALSE(hasEdge(DefSU, UseSU, SDep::Data));
  EXPECT_TRUE(hasEdge(DefSU, RedefSU, SDep::Output));
  EXPECT_TRUE(hasEdge(RedefSU, UseSU, SDep::Data));
}

// A fixed def in between does not hide a fixed def from a later use. The
// cycles of fixed nodes need not follow the order of their regions: a kernel
// load can land after an epilogue clone that writes the same register.
TEST_F(InterBlockEdgesTest, FixedDefDoesNotHideFixedDef) {
  auto *KernelDef = appendAdd(TestRegs::R0, TestRegs::R6, TestRegs::R7);
  auto *EpilogueDef = appendAdd(TestRegs::R0, TestRegs::R6, TestRegs::R7);
  auto *Use = appendAdd(TestRegs::R4, TestRegs::R0, TestRegs::R7);
  InterBlockEdges DAG = makeDAG();
  Regions R;
  R.PreBot = {KernelDef};
  R.PostTop = {EpilogueDef};
  R.PostFree = {Use};
  buildEdges(DAG, R);

  const SUnit *UseSU = DAG.getNode(Side::Post, Use);
  EXPECT_TRUE(hasEdge(DAG.getNode(Side::Pre, KernelDef), UseSU, SDep::Data));
  EXPECT_TRUE(hasEdge(DAG.getNode(Side::Post, EpilogueDef), UseSU, SDep::Data));
}

// Fixed regions on opposite sides of the boundary are connected.
TEST_F(InterBlockEdgesTest, FixedRegionsAreConnectedAcrossTheBoundary) {
  auto *BotDef = appendAdd(TestRegs::R0, TestRegs::R6, TestRegs::R7);
  auto *TopDef = appendAdd(TestRegs::R1, TestRegs::R6, TestRegs::R7);
  auto *TopUse = appendAdd(TestRegs::R4, TestRegs::R0, TestRegs::R7);
  auto *BotUse = appendAdd(TestRegs::R5, TestRegs::R1, TestRegs::R7);
  InterBlockEdges DAG = makeDAG();
  Regions R;
  R.PreTop = {TopDef};
  R.PreBot = {BotDef};
  R.PostTop = {TopUse};
  R.PostBot = {BotUse};
  buildEdges(DAG, R);

  EXPECT_TRUE(hasEdge(DAG.getNode(Side::Pre, BotDef),
                      DAG.getNode(Side::Post, TopUse), SDep::Data));
  EXPECT_TRUE(hasEdge(DAG.getNode(Side::Pre, TopDef),
                      DAG.getNode(Side::Post, BotUse), SDep::Data));
}

// SafeToIgnoreMemDeps only drops the load/store edges that cross the
// boundary. Those between the fixed regions of one side remain.
TEST_F(InterBlockEdgesTest, SafeToIgnoreMemDepsOnlyAffectsTheBoundary) {
  auto *Store = appendStore(TestRegs::R6, TestRegs::R7);
  auto *SameSideLoad = appendLoad(TestRegs::R4, TestRegs::R7);
  auto *OtherSideLoad = appendLoad(TestRegs::R5, TestRegs::R7);
  Regions R;
  R.PreTop = {Store};
  R.PreBot = {SameSideLoad};
  R.PostTop = {OtherSideLoad};
  for (const bool SafeToIgnoreMemDeps : {false, true}) {
    InterBlockEdges DAG(SchedCtx, SafeToIgnoreMemDeps);
    buildEdges(DAG, R);
    const SUnit *StoreSU = DAG.getNode(Side::Pre, Store);
    EXPECT_TRUE(
        hasEdge(StoreSU, DAG.getNode(Side::Pre, SameSideLoad), SDep::Order));
    EXPECT_EQ(
        hasEdge(StoreSU, DAG.getNode(Side::Post, OtherSideLoad), SDep::Order),
        !SafeToIgnoreMemDeps);
  }
}

// The edges between fixed regions get the latencies of the operand cycles,
// see AIETestTarget.h, for every kind of dependence.
TEST_F(InterBlockEdgesTest, FixedRegionEdgesHaveOperandLatencies) {
  auto *Store = appendStore(TestRegs::R6, TestRegs::R7);
  auto *Load = appendLoad(TestRegs::R0, TestRegs::R7);
  auto *Def = appendAdd(TestRegs::R1, TestRegs::R6, TestRegs::R7);
  auto *Use = appendAdd(TestRegs::R4, TestRegs::R0, TestRegs::R1);
  auto *Redef = appendAdd(TestRegs::R1, TestRegs::R6, TestRegs::R7);
  InterBlockEdges DAG = makeDAG();
  Regions R;
  R.PreTop = {Store};
  R.PreBot = {Load, Def};
  R.PostTop = {Use};
  R.PostBot = {Redef};
  buildEdges(DAG, R);

  const SUnit *StoreSU = DAG.getNode(Side::Pre, Store);
  const SUnit *LoadSU = DAG.getNode(Side::Pre, Load);
  const SUnit *DefSU = DAG.getNode(Side::Pre, Def);
  const SUnit *UseSU = DAG.getNode(Side::Post, Use);
  const SUnit *RedefSU = DAG.getNode(Side::Post, Redef);
  // A load waits a cycle for a store to the same memory.
  EXPECT_EQ(getLatency(StoreSU, LoadSU, SDep::Order), 1);
  // LOAD writes in cycle 6, ADD writes in cycle 2, ADD reads in cycle 1.
  EXPECT_EQ(getLatency(LoadSU, UseSU, SDep::Data), 6);
  EXPECT_EQ(getLatency(DefSU, UseSU, SDep::Data), 2);
  // ADD reads R1 in its cycle 1 and rewrites it in its cycle 2, so the
  // rewrite may issue one cycle before the read.
  EXPECT_EQ(getLatency(UseSU, RedefSU, SDep::Anti), -1);
  // Two writes of R1 in the same cycle issue at least one cycle apart.
  EXPECT_EQ(getLatency(DefSU, RedefSU, SDep::Output), 1);
}

} // namespace
