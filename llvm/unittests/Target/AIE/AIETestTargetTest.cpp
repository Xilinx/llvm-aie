//===- AIETestTargetTest.cpp ----------------------------------------------===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//

#include "AIETestTarget.h"
#include "ScheduleDAGMITestUtils.h"
#include "llvm/CodeGen/TargetInstrInfo.h"
#include "llvm/CodeGen/TargetRegisterInfo.h"
#include "llvm/CodeGen/TargetSubtargetInfo.h"

using namespace llvm;
using namespace llvm::AIE;

namespace {

class AIETestTargetTest : public ScheduleDAGMITest {
protected:
  AIETestTargetTest() : ScheduleDAGMITest(createAIETestTargetMachine()) {}

  const TargetInstrInfo &TII = *MF->getSubtarget().getInstrInfo();
  const TargetRegisterInfo &TRI = *MF->getSubtarget().getRegisterInfo();
};

TEST_F(AIETestTargetTest, RegistersOverlapOnlyThemselves) {
  EXPECT_EQ(TRI.getNumRegs(), TestRegs::NumRegs);
  EXPECT_EQ(TRI.getNumRegUnits(), TestRegs::NumRegs - 1);
  EXPECT_EQ(TRI.getName(TestRegs::R3), StringRef("R3"));
  EXPECT_TRUE(TRI.regsOverlap(TestRegs::R0, TestRegs::R0));
  EXPECT_FALSE(TRI.regsOverlap(TestRegs::R0, TestRegs::R1));
  EXPECT_TRUE(TRI.subregs(TestRegs::R2).empty());
  EXPECT_TRUE(TRI.superregs(TestRegs::R2).empty());
}

TEST_F(AIETestTargetTest, InstructionsDescribeTheirOperands) {
  EXPECT_EQ(TII.getNumOpcodes(), TestOps::NumOpcodes);
  EXPECT_EQ(TII.getName(TestOps::ADD), "ADD");
  EXPECT_EQ(TII.getName(TestOps::STORE), "STORE");

  const MCInstrDesc &Plain = TII.get(TestOps::PLAIN);
  ASSERT_EQ(Plain.getNumOperands(), 1u);
  EXPECT_EQ(Plain.operands()[0].OperandType, MCOI::OPERAND_IMMEDIATE);

  const MCInstrDesc &Add = TII.get(TestOps::ADD);
  EXPECT_EQ(Add.getOpcode(), TestOps::ADD);
  EXPECT_EQ(Add.getNumDefs(), 1u);
  ASSERT_EQ(Add.getNumOperands(), 3u);
  for (const MCOperandInfo &Op : Add.operands())
    EXPECT_EQ(Op.OperandType, MCOI::OPERAND_REGISTER);
  EXPECT_FALSE(Add.mayLoad() || Add.mayStore());

  const MCInstrDesc &Load = TII.get(TestOps::LOAD);
  EXPECT_EQ(Load.getNumDefs(), 1u);
  EXPECT_EQ(Load.getNumOperands(), 2u);
  EXPECT_TRUE(Load.mayLoad());

  const MCInstrDesc &Store = TII.get(TestOps::STORE);
  EXPECT_EQ(Store.getNumDefs(), 0u);
  EXPECT_EQ(Store.getNumOperands(), 2u);
  EXPECT_TRUE(Store.mayStore());

  // Generic opcodes keep their numbers.
  EXPECT_EQ(TII.get(TargetOpcode::COPY).getOpcode(), TargetOpcode::COPY);
}

} // namespace
