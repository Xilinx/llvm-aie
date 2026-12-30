//===--------- AIE4Subtarget.cpp - AIE4 Subtarget Information ---------===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2025-2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//
//
// This file implements the AIE4 specific subclass of
// TargetSubtargetInfo.
//
//===----------------------------------------------------------------------===//

#include "AIE4Subtarget.h"
#include "AIE4LegalizerInfo.h"
#include "AIE4RegisterBankInfo.h"
#include "AIE4RegisterInfo.h"
#include "AIE4TargetMachine.h"
#include "AIECallLowering.h"
#include "llvm/CodeGen/MachineScheduler.h"
#include "llvm/CodeGen/ScheduleDAG.h"
#include "llvm/IR/Instructions.h"
#include "llvm/MC/TargetRegistry.h"

using namespace llvm;

#define DEBUG_TYPE "aie4-subtarget"

#define GET_SUBTARGETINFO_TARGET_DESC
#define GET_SUBTARGETINFO_CTOR
#include "AIE4GenSubtargetInfo.inc"

void AIE4Subtarget::anchor() {}

AIE4Subtarget &AIE4Subtarget::initializeSubtargetDependencies(
    const Triple &TT, StringRef CPU, StringRef FS, StringRef ABIName) {
  if (CPUName.empty()) {
    if (TT.getArchName() == "aie4a")
      CPUName = "aie4a";
    else if (TT.getArchName() == "aie4b")
      CPUName = "aie4b";
    else
      CPUName = "aie4b";
  }

  if (FS.empty()) {
    if (TT.getArchName() == "aie4a")
      FS = "+aie4a";
    else if (TT.getArchName() == "aie4b")
      FS = "+aie4b";
    else
      FS = "+aie4b";
  }

  ParseSubtargetFeatures(CPUName, CPUName, FS);
  return *this;
}

AIE4Subtarget::AIE4Subtarget(const Triple &TT, StringRef CPU, StringRef TuneCPU,
                             StringRef FS, StringRef ABIName,
                             const TargetMachine &TM)
    : AIE4GenSubtargetInfo(TT, CPU, TuneCPU, FS),
      FrameLowering(initializeSubtargetDependencies(TT, CPU, FS, ABIName)),
      InstrInfo(*this),
      TLInfo(TM, initializeSubtargetDependencies(TT, CPU, FS, ABIName)),
      InstrItins(getInstrItineraryForCPU(StringRef(CPUName))) {
  LLVM_DEBUG(dbgs() << "CPU:" << CPU << "." << CPUName << "." << FS << "."
                    << ABIName << "\n");
  CallLoweringInfo.reset(new AIECallLowering(*getTargetLowering()));
  InlineAsmLoweringInfo.reset(new InlineAsmLowering(getTargetLowering()));
  Legalizer.reset(new AIE4LegalizerInfo(*this));
  auto *RBI = new AIE4RegisterBankInfo(*getRegisterInfo());
  RegBankInfo.reset(RBI);
  InstSelector.reset(createAIE4InstructionSelector(
      *static_cast<const AIE4TargetMachine *>(&TM), *this, *RBI));
}

const InlineAsmLowering *AIE4Subtarget::getInlineAsmLowering() const {
  return InlineAsmLoweringInfo.get();
}

const CallLowering *AIE4Subtarget::getCallLowering() const {
  return CallLoweringInfo.get();
}

const LegalizerInfo *AIE4Subtarget::getLegalizerInfo() const {
  return Legalizer.get();
}

const RegisterBankInfo *AIE4Subtarget::getRegBankInfo() const {
  return RegBankInfo.get();
}

InstructionSelector *AIE4Subtarget::getInstructionSelector() const {
  return InstSelector.get();
}

const AIEBaseAddrSpaceInfo &AIE4Subtarget::getAddrSpaceInfo() const {
  return AddrSpaceInfo;
}

bool AIE4Subtarget::getFifoLoadAliasRootPtrOperand(const CallBase *Call,
                                                   unsigned &InPtrIdx) {
  const Function *F = Call ? Call->getCalledFunction() : nullptr;
  if (!F)
    return false;
  if (!F->getName().starts_with("llvm.aie4.fifo.ld"))
    return false;
  InPtrIdx = 0;
  return true;
}
