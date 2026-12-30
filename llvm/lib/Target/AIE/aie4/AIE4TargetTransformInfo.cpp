//===---AIE4TargetTransformInfo.cpp - AIEngine 4 specific TTI -------------===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2025-2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//

#include "AIE4TargetTransformInfo.h"
#include "Utils/AIEIRUtils.h"
#include "llvm/ADT/SmallPtrSet.h"
#include "llvm/IR/Instructions.h"
#include "llvm/IR/IntrinsicInst.h"
#include "llvm/IR/IntrinsicsAIE4.h"
#include "llvm/Transforms/InstCombine/InstCombiner.h"

using namespace llvm;

#define DEBUG_TYPE "aie4tti"

bool AIE4TTICommon::isVectorExtractIntrinsicID(Intrinsic::ID ID) const {
  return ID == Intrinsic::aie4_inv || ID == Intrinsic::aie4_invsqrt ||
         ID == Intrinsic::aie4_put_ms;
}

bool AIE4TTICommon::isGetSSIntrinsicID(Intrinsic::ID ID) const {
  return ID == Intrinsic::aie4_get_ss;
}

bool AIE4TTICommon::isAllowedInZOL(Instruction &I) const {
  // On AIE4 (unlike AIE2/AIE2p) f32 floating-point operations lower to native
  // instructions, not to libcalls, so they are safe inside a zero-overhead
  // loop (a ZOL must not contain a call):
  //   - add/sub/mul -> add.f / sub.f / mul.f
  //   - neg         -> native xor with the sign mask
  //   - compare     -> eq.f / ne.f / lt.f / ge.f; the six ordered predicates
  //                    select directly while the unordered ones expand to
  //                    native fcmp + NaN checks (see
  //                    AIELegalizerHelper::legalizeG_FCMP_FP32_Unordered_AIE4),
  //                    none of which is a call.
  // The shared base class conservatively rejects every non-bfloat float op
  // because on AIE2/AIE2p several of them are libcalls (e.g. __mulsf3,
  // __eqsf2). f64 (double) and f32 div/rem still lower to libcalls and remain
  // rejected by the base class.
  switch (I.getOpcode()) {
  case Instruction::FAdd:
  case Instruction::FSub:
  case Instruction::FMul:
  case Instruction::FNeg:
    if (I.getType()->getScalarType()->isFloatTy())
      return true;
    break;
  case Instruction::FCmp: {
    // bf16 compares are widened to f32.
    const Type *CmpTy = I.getOperand(0)->getType()->getScalarType();
    if (CmpTy->isFloatTy() || CmpTy->isBFloatTy())
      return true;
    break;
  }
  default:
    break;
  }
  return AIETTICommon::isAllowedInZOL(I);
}

void AIE4TTIImpl::getUnrollingPreferences(
    Loop *L, ScalarEvolution &SE, TTI::UnrollingPreferences &UP,
    OptimizationRemarkEmitter *ORE) const {
  BaseT::getUnrollingPreferences(L, SE, UP, ORE);
  Common.adjustUnrollingPreferences(L, SE, UP, ORE);
  Common.applyLoopIdiomUnrolling(L, UP);
}

bool AIE4TTIImpl::isProfitableOuterLSR(const Loop &L) const {
  return Common.isProfitableOuterLSR(L);
}

bool AIE4TTIImpl::isHardwareLoopProfitable(Loop *L, ScalarEvolution &SE,
                                           AssumptionCache &AC,
                                           TargetLibraryInfo *LibInfo,
                                           HardwareLoopInfo &HWLoopInfo) const {
  return Common.isHardwareLoopProfitable(L, SE, AC, LibInfo, HWLoopInfo);
}

bool AIE4TTIImpl::canSaveCmp(Loop *L, BranchInst **BI, ScalarEvolution *SE,
                             LoopInfo *LI, DominatorTree *DT,
                             AssumptionCache *AC,
                             TargetLibraryInfo *LibInfo) const {
  return Common.canSaveCmp(L, BI, SE, LI, DT, AC, LibInfo);
}

std::optional<Instruction *>
AIE4TTIImpl::instCombineIntrinsic(InstCombiner &IC, IntrinsicInst &II) const {
  Intrinsic::ID IID = II.getIntrinsicID();

  // For AIE4, "vector select" is not a dedicated intrinsic. It is expressed via
  // __builtin_aie4_vadd{16,32}_mask_512 with the "vector adder mode" operand
  // set to VSEL (see aie4_enums.h: #define VSEL 2). The operand order is:
  //   (0) vec a, (1) vec b, (2) sign, (3) mode, (4) mask, (5) fp_order
  // Only apply vsel-specific InstCombine simplifications when mode==VSEL.
  constexpr unsigned AIE4_VSEL_MODE = 2;
  auto IsVSelMode = [&]() -> bool {
    auto *Mode = dyn_cast<ConstantInt>(II.getArgOperand(3));
    return Mode && Mode->getZExtValue() == AIE4_VSEL_MODE;
  };

  switch (IID) {
  default:
    break;
  case Intrinsic::aie4_m32x64acc32_v64acc32_ext:
    return AIEIRUtils::instCombineDemandedBits(IC, II, 5, 1);
  case Intrinsic::aie4_m32x64acc32_v64acc32_upd:
    return AIEIRUtils::instCombineDemandedBits(IC, II, 5, 2);
  case Intrinsic::aie4_insert_staging_bf16_I1024:
  case Intrinsic::aie4_insert_staging_int_I1024:
  case Intrinsic::aie4_insert_staging_fp8_I1024:
    return AIEIRUtils::instCombineDemandedBits(IC, II, 5, 1);
  case Intrinsic::aie4_vadd16_mask_512:
    if (!IsVSelMode())
      break;
    if (AIEIRUtils::isUpperPartOfResultDiscarded(II))
      return AIEIRUtils::instCombineDemandedBits(IC, II, 16, 4);
    break;
  case Intrinsic::aie4_vadd32_mask_512:
    if (!IsVSelMode())
      break;
    return AIEIRUtils::instCombineDemandedBits(IC, II, 16, 4);
  }
  return std::nullopt;
}

bool AIE4TTIImpl::isLegalToVectorizeLoad(LoadInst *LI) const {
  if (!LI->getType()->isIntegerTy(32) || LI->use_empty())
    return true;

  SmallVector<const User *, 8> Worklist(LI->users());
  SmallPtrSet<const User *, 8> Visited;
  while (!Worklist.empty()) {
    const User *U = Worklist.pop_back_val();
    if (!Visited.insert(U).second)
      continue;
    if (auto *TI = dyn_cast<TruncInst>(U)) {
      if (TI->getType()->isIntegerTy(20))
        continue;
      return true;
    }
    if (auto *PN = dyn_cast<PHINode>(U)) {
      append_range(Worklist, PN->users());
      continue;
    }
    return true;
  }
  return false;
}

InstructionCost AIE4TTIImpl::getMemoryOpCost(unsigned Opcode, Type *Src,
                                             Align Alignment,
                                             unsigned AddressSpace,
                                             TTI::TargetCostKind CostKind,
                                             TTI::OperandValueInfo OpInfo,
                                             const Instruction *I) const {
  // Try AIE-specific cost model first
  InstructionCost Cost =
      Common.getMemoryOpCost(Opcode, Src, Alignment, AddressSpace, DL);

  // If AIE-specific cost model doesn't handle it, use base implementation
  if (!Cost.isValid())
    return BaseT::getMemoryOpCost(Opcode, Src, Alignment, AddressSpace,
                                  CostKind, OpInfo, I);

  return Cost;
}
