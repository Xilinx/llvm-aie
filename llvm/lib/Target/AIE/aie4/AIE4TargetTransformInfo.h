//===----AIE4TargetTransformInfo.h - AIE4 specific TTI ----*----- C++ //-*-===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2025-2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//
//
// This file uses the target's specific information to
// provide more precise answers to certain TTI queries, while letting the
// target independent and default TTI implementations handle the rest.
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIB_TARGET_AIE_AIE4_AIE4TARGETTRANSFORMINFO_H
#define LLVM_LIB_TARGET_AIE_AIE4_AIE4TARGETTRANSFORMINFO_H

#include "AIE4TargetMachine.h"
#include "AIEBaseTargetTransformInfo.h"
#include "llvm/Analysis/TargetTransformInfo.h"

namespace llvm {
class Loop;
class ScalarEvolution;

class AIE4TTICommon : public AIETTICommon {
public:
  bool isAllowedInZOL(llvm::Instruction &Instr) const override;
  bool allowMultiBlockHardwareLoops() const override { return true; }
  bool isVectorExtractIntrinsicID(Intrinsic::ID ID) const override;
  bool isGetSSIntrinsicID(Intrinsic::ID ID) const override;
};

class AIE4TTIImpl : public AIEBaseTTIImpl<AIE4TTIImpl> {
  typedef AIEBaseTTIImpl<AIE4TTIImpl> BaseT;
  typedef TargetTransformInfo TTI;
  friend BaseT;
  AIE4TTICommon Common;

public:
  explicit AIE4TTIImpl(const AIE4TargetMachine *TM, const Function &F)
      : BaseT(TM, F.getParent()->getDataLayout(),
              (const AIESubtarget *)TM->getSubtargetImpl(F)) {}
  void getUnrollingPreferences(Loop *L, ScalarEvolution &SE,
                               TTI::UnrollingPreferences &UP,
                               OptimizationRemarkEmitter *ORE) const;
  std::optional<Instruction *> instCombineIntrinsic(InstCombiner &IC,
                                                    IntrinsicInst &II) const;
  bool isHardwareLoopProfitable(Loop *L, ScalarEvolution &SE,
                                AssumptionCache &AC, TargetLibraryInfo *LibInfo,
                                HardwareLoopInfo &HWLoopInfo) const;
  bool canSaveCmp(Loop *L, BranchInst **BI, ScalarEvolution *SE, LoopInfo *LI,
                  DominatorTree *DT, AssumptionCache *AC,
                  TargetLibraryInfo *LibInfo) const override;
  bool isProfitableOuterLSR(const Loop &L) const;
  InstructionCost getMemoryOpCost(
      unsigned Opcode, Type *Src, Align Alignment, unsigned AddressSpace,
      TTI::TargetCostKind CostKind,
      TTI::OperandValueInfo OpInfo = {TTI::OK_AnyValue, TTI::OP_None},
      const Instruction *I = nullptr) const;

  // AIE4 has a 64-bit scalar LDA (LDA_dml_lda_scalar_L) into eL registers,
  // so two consecutive i32 loads can be merged into a single 64-bit load.
  unsigned getLoadVectorFactor(unsigned VF, unsigned LoadSizeInBits,
                               unsigned ChainSizeInBytes,
                               VectorType *VecTy) const override {
    if (LoadSizeInBits == 8 || LoadSizeInBits == 32)
      return 2;
    return 1;
  }

  // Keep i32 loads whose leaf users (through PHIs) are all truncs to i20,
  // so the prelegalizer (matchNarrowTruncLoad) can narrow them to s20
  // loads straight into pointer/modifier registers.
  bool isLegalToVectorizeLoad(LoadInst *LI) const override;
};

} // end namespace llvm

#endif // LLVM_LIB_TARGET_AIE_AIE4_AIE4TARGETTRANSFORMINFO_H
