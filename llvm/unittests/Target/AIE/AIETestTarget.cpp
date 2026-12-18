//===- AIETestTarget.cpp --------------------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2024-2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//

#include "AIETestTarget.h"
#include "AIEBaseInstrInfo.h"
#include "llvm/CodeGen/CodeGenTargetMachineImpl.h"
#include "llvm/CodeGen/MachineModuleInfo.h"
#include "llvm/CodeGen/TargetFrameLowering.h"
#include "llvm/CodeGen/TargetInstrInfo.h"
#include "llvm/CodeGen/TargetLowering.h"
#include "llvm/MC/TargetRegistry.h"

using namespace llvm;

namespace {

// Include helper functions to define a testing target.
#include "MFCommon.inc"

// The register tables of the test registers in AIETestTarget.h. Register 0 is
// NoRegister, register R has the single register unit R - 1. Every list in
// the diff lists starts at offset 0, which holds the end marker: a register
// has no sub- or super-registers and no register unit after its first one.
const int16_t AIETestDiffLists[] = {0};
const LaneBitmask AIETestRegUnitMasks[] = {LaneBitmask::getAll()};
const char AIETestRegStrings[] = "\0R0\0R1\0R2\0R3\0R4\0R5\0R6\0R7";
const MCRegisterDesc AIETestRegDescs[] = {
    {/*Name=*/0, 0, 0, 0, /*RegUnits=*/0, 0, false, false},
    {/*Name=*/1, 0, 0, 0, /*RegUnits=*/0, 0, false, false},
    {/*Name=*/4, 0, 0, 0, /*RegUnits=*/1, 0, false, false},
    {/*Name=*/7, 0, 0, 0, /*RegUnits=*/2, 0, false, false},
    {/*Name=*/10, 0, 0, 0, /*RegUnits=*/3, 0, false, false},
    {/*Name=*/13, 0, 0, 0, /*RegUnits=*/4, 0, false, false},
    {/*Name=*/16, 0, 0, 0, /*RegUnits=*/5, 0, false, false},
    {/*Name=*/19, 0, 0, 0, /*RegUnits=*/6, 0, false, false},
    {/*Name=*/22, 0, 0, 0, /*RegUnits=*/7, 0, false, false}};
const MCPhysReg AIETestRegUnitRoots[][2] = {
    {AIE::TestRegs::R0, 0}, {AIE::TestRegs::R1, 0}, {AIE::TestRegs::R2, 0},
    {AIE::TestRegs::R3, 0}, {AIE::TestRegs::R4, 0}, {AIE::TestRegs::R5, 0},
    {AIE::TestRegs::R6, 0}, {AIE::TestRegs::R7, 0}};
static_assert(std::size(AIETestRegDescs) == AIE::TestRegs::NumRegs);
static_assert(std::size(AIETestRegUnitRoots) == AIE::TestRegs::NumRegs - 1);

// The test registers have no use cost and are in no allocatable class.
const uint8_t AIETestRegCosts[AIE::TestRegs::NumRegs] = {};
const bool AIETestRegAllocatable[AIE::TestRegs::NumRegs] = {};
const TargetRegisterInfoDesc AIETestRegInfoDesc = {
    AIETestRegCosts, /*NumCosts=*/1, AIETestRegAllocatable};

// Register info with the physical registers of AIETestTarget.h.
class AIETestRegisterInfo : public BogusRegisterInfo {
public:
  AIETestRegisterInfo();
  BitVector getReservedRegs(const MachineFunction &MF) const override;
};

AIETestRegisterInfo::AIETestRegisterInfo()
    : BogusRegisterInfo(&AIETestRegInfoDesc) {
  InitMCRegisterInfo(AIETestRegDescs, std::size(AIETestRegDescs), 0, 0, nullptr,
                     0, AIETestRegUnitRoots, std::size(AIETestRegUnitRoots),
                     AIETestDiffLists, AIETestRegUnitMasks, AIETestRegStrings,
                     nullptr, nullptr, 0, nullptr);
}

// No test register is reserved.
BitVector
AIETestRegisterInfo::getReservedRegs(const MachineFunction &MF) const {
  return BitVector(getNumRegs());
}

// The instruction descriptions of the opcodes in AIETestTarget.h, laid out
// as TableGen emits them. MCInstrDesc finds its operand descriptions relative
// to the end of Insts, which holds the descriptions in reverse opcode order.
// The generic opcodes before the test opcodes only carry their opcode.
constexpr unsigned AIETestNumOperandInfos = 8;
class AIETestInstrTable {
public:
  MCInstrDesc Insts[AIE::TestOps::NumOpcodes];
  MCPhysReg ImplicitOps[1];
  char Padding[sizeof(MCOperandInfo) -
               sizeof(ImplicitOps) % sizeof(MCOperandInfo)];
  MCOperandInfo OperandInfo[AIETestNumOperandInfos];
};

// The index of OperandInfo[0] in units of MCOperandInfo from the end of
// Insts.
constexpr unsigned AIETestOpInfoBase = (sizeof(AIETestInstrTable::ImplicitOps) +
                                        sizeof(AIETestInstrTable::Padding)) /
                                       sizeof(MCOperandInfo);
static_assert(offsetof(AIETestInstrTable, OperandInfo) ==
                  sizeof(AIETestInstrTable::Insts) +
                      AIETestOpInfoBase * sizeof(MCOperandInfo),
              "OperandInfo must be reachable from the end of Insts");

const MCOperandInfo AIETestRegOp = {-1, 0, MCOI::OPERAND_REGISTER, 0};
const MCOperandInfo AIETestImmOp = {-1, 0, MCOI::OPERAND_IMMEDIATE, 0};

// The schedule classes of the test instructions, which index
// AIETestItineraries.
enum AIETestSchedClass : unsigned {
  NoSchedClass,
  AddSchedClass,
  LoadSchedClass,
  StoreSchedClass,
  AIETestNumSchedClasses
};

AIETestInstrTable makeAIETestInstrTable() {
  AIETestInstrTable Table = {};
  const auto DescOf = [&](unsigned Opcode) -> MCInstrDesc & {
    return Table.Insts[AIE::TestOps::NumOpcodes - 1 - Opcode];
  };
  for (unsigned Opcode = 0; Opcode != AIE::TestOps::NumOpcodes; ++Opcode)
    DescOf(Opcode).Opcode = Opcode;

  unsigned NextOpInfo = 0;
  const auto Describe = [&](unsigned Opcode, ArrayRef<MCOperandInfo> Operands,
                            unsigned NumDefs, unsigned SchedClass,
                            uint64_t Flags) {
    MCInstrDesc &Desc = DescOf(Opcode);
    Desc.NumOperands = Operands.size();
    Desc.NumDefs = NumDefs;
    Desc.SchedClass = SchedClass;
    Desc.Flags = Flags;
    Desc.OpInfoOffset = AIETestOpInfoBase + NextOpInfo;
    copy(Operands, &Table.OperandInfo[NextOpInfo]);
    NextOpInfo += Operands.size();
  };
  Describe(AIE::TestOps::PLAIN, {AIETestImmOp}, 0, NoSchedClass, 0);
  Describe(AIE::TestOps::ADD, {AIETestRegOp, AIETestRegOp, AIETestRegOp}, 1,
           AddSchedClass, 0);
  Describe(AIE::TestOps::LOAD, {AIETestRegOp, AIETestRegOp}, 1, LoadSchedClass,
           1ULL << MCID::MayLoad);
  Describe(AIE::TestOps::STORE, {AIETestRegOp, AIETestRegOp}, 0,
           StoreSchedClass, 1ULL << MCID::MayStore);
  assert(NextOpInfo == AIETestNumOperandInfos &&
         "Every operand description is used");
  return Table;
}

// The names of the opcodes, indexed by opcode into AIETestInstrNames. The
// generic opcodes have an empty name.
const char AIETestInstrNames[] = "\0PLAIN\0ADD\0LOAD\0STORE";
std::array<unsigned, AIE::TestOps::NumOpcodes> makeAIETestInstrNameIndices() {
  std::array<unsigned, AIE::TestOps::NumOpcodes> Indices = {};
  Indices[AIE::TestOps::PLAIN] = 1;
  Indices[AIE::TestOps::ADD] = 7;
  Indices[AIE::TestOps::LOAD] = 11;
  Indices[AIE::TestOps::STORE] = 16;
  return Indices;
}

// Make \p TII describe the opcodes of AIETestTarget.h.
void initAIETestInstrInfo(MCInstrInfo &TII) {
  static const AIETestInstrTable Table = makeAIETestInstrTable();
  static const std::array<unsigned, AIE::TestOps::NumOpcodes> NameIndices =
      makeAIETestInstrNameIndices();
  TII.InitMCInstrInfo(Table.Insts, NameIndices.data(), AIETestInstrNames,
                      nullptr, nullptr, AIE::TestOps::NumOpcodes);
}

// Concrete test InstrInfo class that implements the pure virtual
// getVarItinInterface() method.
class AIETestInstrInfo : public AIEBaseInstrInfo {
  AIETestRegisterInfo RegInfo;

public:
  AIETestInstrInfo() : AIEBaseInstrInfo(RegInfo) {
    initAIETestInstrInfo(*this);
  }
  VarItinInterface getVarItinInterface() const override { return {}; }

  // Every test instruction accesses memory in its first cycle, which gives
  // memory dependences a latency.
  std::optional<int> getFirstMemoryCycle(unsigned SchedClass) const override {
    return 0;
  }
  std::optional<int> getLastMemoryCycle(unsigned SchedClass) const override {
    return 0;
  }
};

// The operand cycles of the test instructions, see AIETestTarget.h, in the
// order of their schedule classes and operands. No operand is forwarded.
const unsigned AIETestOperandCycles[] = {
    // ADD Rd, Rs, Rt
    2, 1, 1,
    // LOAD Rd, Rp
    6, 1,
    // STORE Rs, Rp
    2, 1};
const unsigned AIETestForwardings[std::size(AIETestOperandCycles)] = {};

// The itineraries, indexed by schedule class. Class 0 has no operand cycles.
// No class has stages. The table is terminated by an end marker, as consumers
// scan it until they find one.
InstrItinerary AIETestItineraries[] = {{1, 0, 0, 0, 0},
                                       {1, 0, 0, 0, 3},
                                       {1, 0, 0, 3, 5},
                                       {1, 0, 0, 5, 7},
                                       {0, UINT16_MAX, UINT16_MAX, 0, 0}};
static_assert(std::size(AIETestItineraries) == AIETestNumSchedClasses + 1);

MCSchedModel AIETestSchedModel = {
    1000, // IssueWidth
    1000, // MicroOpBufferSize
    MCSchedModel::DefaultLoopMicroOpBufferSize,
    MCSchedModel::DefaultLoadLatency,
    MCSchedModel::DefaultHighLatency,
    MCSchedModel::DefaultMispredictPenalty,
    true,    // PostRAScheduler
    true,    // CompleteModel
    false,   // EnableIntervals
    0,       // Processor ID
    nullptr, // No resources
    nullptr, // No sched classes
    0,       // No resources
    0,       // No sched classes
    nullptr, // No sched class names
    AIETestItineraries,
    nullptr // No extra processor descriptor
};

SubtargetSubTypeKV ProcModels[] = {SubtargetSubTypeKV{
    "aie-test", FeatureBitArray({}), FeatureBitArray({}), &AIETestSchedModel}};

} // namespace

class AIETestSubTarget : public TestSubTarget<AIETestInstrInfo> {
  InstrItineraryData Itins{AIETestSchedModel, nullptr, AIETestOperandCycles,
                           AIETestForwardings};

public:
  AIETestSubTarget(TargetMachine &TM)
      : TestSubTarget<AIETestInstrInfo>(TM, "aie-test", "aie-test", ProcModels,
                                        /*IS=*/nullptr, AIETestOperandCycles,
                                        AIETestForwardings) {}

  const InstrItineraryData *getInstrItineraryData() const override {
    return &Itins;
  }

  // The register info of the instruction info, which has the test registers.
  const TargetRegisterInfo *getRegisterInfo() const override {
    return &getInstrInfo()->getRegisterInfo();
  }
};

TargetMachine *llvm::AIE::createAIETestTargetMachine() {
  static TestTargetMachine<AIETestSubTarget> AIETM;
  return &AIETM;
}
