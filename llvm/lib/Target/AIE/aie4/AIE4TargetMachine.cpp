//===------ AIE4TargetMachine.cpp - Define TargetMachine for AIE4 -----===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2025-2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//
//
// Implements the info about AIE4 target spec.
//
//===----------------------------------------------------------------------===//

#include "AIE4TargetMachine.h"
#include "AIE4OuterLoopPipelinerConfig.h"
#include "AIE4OuterLoopPointerOptimizerConfig.h"
#include "AIE4TargetTransformInfo.h"
#include "AIECombiners.h"
#include "AIEOuterLoopPipelinerConfig.h"
#include "AIESuperRegUtils.h"
#include "aie2p/AIE2PTargetMachine.h"
#include "llvm/CodeGen/TargetLoweringObjectFileImpl.h"

using namespace llvm;

// Option to control whether branches/calls use PC-relative addressing.
cl::opt<bool> EnableAIE4PCRelativeBranches(
    "aie4-pc-relative-branches", cl::init(false),
    cl::desc("Use PC-relative addressing for branches and calls"));

cl::opt<bool> EnableAIE4PCRelJNZD(
    "aie4-pcrel-jnzd", cl::init(true),
    cl::desc("Use PC-relative addressing for jnzd loop branches"));

extern cl::opt<bool> EnableAddressChaining;
extern cl::opt<bool> EnableGlobalPtrModOptimizer;
extern cl::opt<bool> EnableStagedRA;
extern cl::opt<bool> EnableSuperRegSplitting;
extern cl::opt<bool> AllocateMRegsFirst;
extern cl::opt<bool> EnableFineGrainedStagedRA;
extern cl::opt<bool> EnableWAWRegRewrite;
extern cl::opt<bool> EnablePreMISchedCoalescer;
void AIE4TargetMachine::anchor() {}

AIE4TargetMachine::AIE4TargetMachine(const Target &T, const Triple &TT,
                                     StringRef CPU, StringRef FS,
                                     const TargetOptions &Options,
                                     std::optional<Reloc::Model> RM,
                                     std::optional<CodeModel::Model> CM,
                                     CodeGenOptLevel OL, bool JIT)
    : AIEBaseTargetMachine(T, TT, CPU, FS, Options, RM, CM, OL, false),
      Subtarget(TT, CPU, CPU, FS, Options.MCOptions.getABIName(), *this) {
  setGlobalISel(true);
  setFastISel(false);
  setGlobalISelAbort(GlobalISelAbortMode::Enable);
}

// AIE4 Pass Setup
class AIE4PassConfig final : public AIE2PPassConfig {
public:
  AIE4PassConfig(TargetMachine &TM, PassManagerBase &PM)
      : AIE2PPassConfig(TM, PM) {}
  std::unique_ptr<const AIEOLPTargetConfig> getOLPConfig() const override {
    return std::make_unique<AIE4OLPTargetConfig>(
        getTM<AIEBaseTargetMachine>().getAIESubtarget()->getInstrInfo());
  }
  std::unique_ptr<const AIEOLPOTargetConfig> getOLPOConfig() const override {
    return std::make_unique<AIE4OLPOTargetConfig>();
  }
  void addPreRegBankSelect() override;
  void addPreLegalizeMachineIR() override;
  void addISelPrepare() override;
  bool addRegAssignAndRewriteOptimized() override;
};

void AIE4PassConfig::addPreRegBankSelect() {
  if (getOptLevel() != CodeGenOptLevel::None) {
    addPass(createAIEPostLegalizerGenericCombiner());
    if (EnableAddressChaining)
      addPass(createAIEClusterBaseAddress());
    if (EnableGlobalPtrModOptimizer)
      addPass(createAIEPtrModOptimizer());
    addPass(createAIEPostLegalizerCustomCombiner());
  }
}

void AIE4PassConfig::addPreLegalizeMachineIR() {
  addPass(createAIEAddressSpaceFlattening());
  if (getOptLevel() != CodeGenOptLevel::None)
    addPass(createAIEPreLegalizerCombiner());
  addPass(createAIEEliminateDuplicatePHI());
}

void AIE4PassConfig::addISelPrepare() {
  addPass(createAIEOutlineMemoryGEP());
  TargetPassConfig::addISelPrepare();
  addPass(createAIE4ConvertFP16ScalarOperationPass());
}

static bool onlyAllocate3DRegisters(const TargetRegisterInfo &TRI,
                                    const MachineRegisterInfo &MRI,
                                    const Register &R) {

  const TargetRegisterClass *RegClass = MRI.getRegClass(R);
  if (!AIE4::eDSRegClass.hasSubClassEq(RegClass))
    return false;
  return EnableFineGrainedStagedRA
             ? AIESuperRegUtils::isRegUsedBy2DOr3DInstruction(MRI, R)
             : true;
}

static bool onlyAllocate3D2DRegisters(const TargetRegisterInfo &TRI,
                                      const MachineRegisterInfo &MRI,
                                      const Register &R) {
  const TargetRegisterClass *RegClass = MRI.getRegClass(R);
  if (!AIE4::eDSRegClass.hasSubClassEq(RegClass) &&
      !AIE4::eDRegClass.hasSubClassEq(RegClass))
    return false;
  return EnableFineGrainedStagedRA
             ? AIESuperRegUtils::isRegUsedBy2DOr3DInstruction(MRI, R)
             : true;
}

static bool onlyAllocateMRegisters(const TargetRegisterInfo &TRI,
                                   const MachineRegisterInfo &MRI,
                                   const Register &R) {
  return AIE4::eMRegClass.hasSubClassEq(MRI.getRegClass(R));
}

bool AIE4PassConfig::addRegAssignAndRewriteOptimized() {

  // Pre-RA scheduling might have exposed simplifiable copies.
  if (EnablePreMISchedCoalescer)
    addPass(&RegisterCoalescerID);

  if (!EnableStagedRA && !EnableSuperRegSplitting)
    return TargetPassConfig::addRegAssignAndRewriteOptimized();

  // Rewrite instructions which use large tuple regs into _split variants
  // to better expose sub-registers and facilitate RA.
  if (EnableSuperRegSplitting)
    addPass(createAIESplitInstrBuilder());

  if (AllocateMRegsFirst)
    addPass(createGreedyRegisterAllocator(onlyAllocateMRegisters));
  if (EnableStagedRA) {
    addPass(createGreedyRegisterAllocator(onlyAllocate3DRegisters));
    addPass(createAIESuperRegRewriter());
    addPass(createGreedyRegisterAllocator(onlyAllocate3D2DRegisters));
    addPass(createAIESuperRegRewriter());
    if (EnableFineGrainedStagedRA)
      addPass(createAIEUnallocatedSuperRegRewriter());
  }
  addPass(createGreedyRegisterAllocator());
  if (EnableWAWRegRewrite) {
    addPass(createAIEWawRegRewriter());
    addPass(createGreedyRegisterAllocator());
  }
  addPass(createVirtRegRewriter());

  return true;
}

TargetPassConfig *AIE4TargetMachine::createPassConfig(PassManagerBase &PM) {
  return new AIE4PassConfig(*this, PM);
}

TargetTransformInfo
AIE4TargetMachine::getTargetTransformInfo(const Function &F) const {
  return TargetTransformInfo(std::make_unique<AIE4TTIImpl>(this, F));
}
