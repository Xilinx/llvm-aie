//=== lib/CodeGen/GlobalISel/AIE4PreLegalizerCombiner.cpp --------------===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2025-2026 Advanced Micro Devices, Inc. or its affiliates
//
//===--------------------------------------------------------------------===//
//
// This pass does combining of machine instructions at the generic MI level,
// before the legalizer.
//
//===--------------------------------------------------------------------===//

#include "AIECombinerBase.h"
#include "AIECombinerHelper.h"
#include "AIECombiners.h"
#include "AIELegalizerHelper.h"
#include "MCTargetDesc/aie4/AIE4MCTargetDesc.h"
#include "llvm/CodeGen/GlobalISel/CSEInfo.h"
#include "llvm/CodeGen/GlobalISel/Combiner.h"
#include "llvm/CodeGen/GlobalISel/CombinerHelper.h"
#include "llvm/CodeGen/GlobalISel/CombinerInfo.h"
#include "llvm/CodeGen/GlobalISel/GIMatchTableExecutorImpl.h"
#include "llvm/CodeGen/GlobalISel/GISelValueTracking.h"
#include "llvm/CodeGen/MachineDominators.h"
#include "llvm/CodeGen/TargetOpcodes.h"
#include "llvm/IR/IntrinsicsAIE4.h"

#define GET_GICOMBINER_DEPS
#include "AIE4GenPreLegalizerGICombiner.inc"
#undef GET_GICOMBINER_DEPS

using namespace llvm;

extern cl::opt<bool> InlineMemCalls;
extern cl::opt<bool> CombineVecShiftByZero;

namespace {

#define GET_GICOMBINER_TYPES
#include "AIE4GenPreLegalizerGICombiner.inc"
#undef GET_GICOMBINER_TYPES

class AIE4PreLegalizerCombinerImpl
    : public AIECombinerBase<AIE4PreLegalizerCombinerImplRuleConfig> {
public:
  AIE4PreLegalizerCombinerImpl(
      MachineFunction &MF, CombinerInfo &CInfo, const TargetPassConfig *TPC,
      GISelValueTracking &VT, GISelCSEInfo *CSEInfo,
      const AIE4PreLegalizerCombinerImplRuleConfig &RuleConfig,
      const AIEBaseSubtarget &STI, MachineDominatorTree *MDT,
      const LegalizerInfo *LI);

  static const char *getName() { return "AIE4PreLegalizerCombiner"; }

  bool tryCombineAll(MachineInstr &I) const override;

  bool tryCombineAllImpl(MachineInstr &I) const;

  bool tryToCombineIntrinsic(MachineInstr &MI) const;
  bool tryToNarrowIntrinsicIndex(MachineInstr &MI) const;

  mutable AIEIndexNarrower IndexNarrower;

private:
#define GET_GICOMBINER_CLASS_MEMBERS
#include "AIE4GenPreLegalizerGICombiner.inc"
#undef GET_GICOMBINER_CLASS_MEMBERS
};

#define GET_GICOMBINER_IMPL
#include "AIE4GenPreLegalizerGICombiner.inc"
#undef GET_GICOMBINER_IMPL

AIE4PreLegalizerCombinerImpl::AIE4PreLegalizerCombinerImpl(
    MachineFunction &MF, CombinerInfo &CInfo, const TargetPassConfig *TPC,
    GISelValueTracking &VT, GISelCSEInfo *CSEInfo,
    const AIE4PreLegalizerCombinerImplRuleConfig &RuleConfig,
    const AIEBaseSubtarget &STI, MachineDominatorTree *MDT,
    const LegalizerInfo *LI)
    : AIECombinerBase(MF, CInfo, TPC, VT, CSEInfo, RuleConfig, STI, MDT, LI,
                      /*IsPreLegalize=*/true),
#define GET_GICOMBINER_CONSTRUCTOR_INITS
#include "AIE4GenPreLegalizerGICombiner.inc"
#undef GET_GICOMBINER_CONSTRUCTOR_INITS
{
}

/// Operand index of the index-register operand of \p IntrID, if it has one.
///
/// These are all the intrinsics from which a G_AIE_* instruction with an index
/// operand is created: matchUpdExt (matrix ext/upd), matchStagingInsert (the
/// bf16/int/fp8 staging inserts) and the MX staging fifo load fusion (MXINT and
/// MXFP staging inserts). The fusion combines only reuse existing index
/// operands. The other index-looking intrinsics never become such an
/// instruction: insert_staging_sparsity_int32_I1024 takes a pointer,
/// insert_staging_MX6_1536 takes configuration immediates and no combine
/// consumes it, and the int4 staging class has no intrinsic definition.
static std::optional<unsigned> getIntrinsicIndexOperand(Intrinsic::ID IntrID) {
  switch (IntrID) {
  case Intrinsic::aie4_m32x64acc32_v64acc32_ext:
    return 3;
  case Intrinsic::aie4_m32x64acc32_v64acc32_upd:
    return 4;
  case Intrinsic::aie4_insert_staging_bf16_I1024:
  case Intrinsic::aie4_insert_staging_int_I1024:
  case Intrinsic::aie4_insert_staging_fp8_I1024:
    return 2;
  // (intrinsic_id, w0, w1, w2, w3, idx)
  case Intrinsic::aie4_insert_staging_MXINT_1152:
  case Intrinsic::aie4_insert_staging_MXFP_1056:
    return 5;
  default:
    return std::nullopt;
  }
}

bool AIE4PreLegalizerCombinerImpl::tryToNarrowIntrinsicIndex(
    MachineInstr &MI) const {
  // Only the low 5 bits of the index operand are used: pass it as an s5 so
  // that its computation is not done on the 32-bit registers. The trunc is
  // narrowed by the index narrower when it is visited.
  if (std::optional<unsigned> IdxOp =
          getIntrinsicIndexOperand(cast<GIntrinsic>(MI).getIntrinsicID())) {
    MachineOperand &Idx = MI.getOperand(*IdxOp);
    assert(Idx.isReg() && "the index of the intrinsic is not an ImmArg");
    if (MRI.getType(Idx.getReg()) != LLT::scalar(5)) {
      // Right after the definition of the index, where it dominates all the
      // users of the index that later combines may fuse.
      MachineInstr *Def = MRI.getVRegDef(Idx.getReg());
      assert(Def && "index operand without a definition");
      MachineBasicBlock *InsertMBB = Def->getParent();
      MachineBasicBlock::iterator InsertPt =
          Def->isPHI() ? InsertMBB->getFirstNonPHI()
                       : std::next(MachineBasicBlock::iterator(Def));
      B.setInsertPt(*InsertMBB, InsertPt);
      // The trunc is not at the intrinsic: it gets the location of the index.
      B.setDebugLoc(Def->getDebugLoc());
      const Register Narrow =
          B.buildTrunc(LLT::scalar(5), Idx.getReg()).getReg(0);
      Observer.changingInstr(MI);
      Idx.setReg(Narrow);
      Observer.changedInstr(MI);
      return true;
    }
  }
  return false;
}

bool AIE4PreLegalizerCombinerImpl::tryToCombineIntrinsic(
    MachineInstr &MI) const {
  switch (cast<GIntrinsic>(MI).getIntrinsicID()) {
  case Intrinsic::aie4_vshift_I512_I512:
    if (CombineVecShiftByZero &&
        llvm::tryToCombineVectorShiftsByZero(MI, MRI, Observer))
      return true;
    [[fallthrough]];
  case Intrinsic::aie4_vshift_bf512_bf512:
    return llvm::tryToCombineVShiftsToShuffles(MI, MRI, B, *STI.getInstrInfo(),
                                               Observer);
  default:
    break;
  }
  return false;
}

bool AIE4PreLegalizerCombinerImpl::tryCombineAll(MachineInstr &MI) const {
  // Keep index values in s5, see AIEIndexNarrower.
  if (IndexNarrower.narrowTruncToIndex(MI, MRI, Helper, B, Observer))
    return true;
  if (tryCombineAllImpl(MI))
    return true;

  unsigned Opc = MI.getOpcode();
  switch (Opc) {

  case TargetOpcode::G_MEMCPY:
  case TargetOpcode::G_MEMMOVE:
  case TargetOpcode::G_MEMSET: {
    if (InlineMemCalls &&
        Helper.tryCombineMemCpyFamily(MI, 0 /*Use fed by TargetLowering*/))
      return true;
    break;
  }
  case TargetOpcode::G_INTRINSIC_W_SIDE_EFFECTS:
    return tryToNarrowIntrinsicIndex(MI);
  case TargetOpcode::G_INTRINSIC: {
    return tryToNarrowIntrinsicIndex(MI) || tryToCombineIntrinsic(MI);
  }
  case TargetOpcode::G_SHUFFLE_VECTOR: {
    Register Src = MI.getOperand(1).getReg();
    LLT SrcType = MRI.getType(Src);
    const unsigned SrcSize = SrcType.getSizeInBits();
    if (SrcSize >= 128 || SrcSize == 32) {
      return Helper.tryCombineShuffleVector(MI);
    }
    break;
  }
  case AIE4::G_AIE_ZEXT_EXTRACT_VECTOR_ELT:
  case AIE4::G_AIE_SEXT_EXTRACT_VECTOR_ELT: {
    const LLT SrcVecTy = MRI.getType(MI.getOperand(1).getReg());
    const unsigned BasicVecSize = STI.getInstrInfo()->getBasicVectorBitSize();
    if (SrcVecTy.getSizeInBits() != BasicVecSize) {
      LegalizerHelper Helper(*MI.getMF(), Observer, B);
      AIELegalizerHelper AIEHelper(STI);
      return AIEHelper.legalizeG_AIE_EXTRACT_VECTOR_ELT(Helper, MI,
                                                        BasicVecSize);
    }
    break;
  }

  default:
    break;
  }

  return false;
}
} // end anonymous namespace

std::unique_ptr<Combiner> createAIE4PreLegalizerCombinerImpl(
    MachineFunction &MF, CombinerInfo &CInfo, const TargetPassConfig *TPC,
    GISelValueTracking &VT, GISelCSEInfo *CSEInfo, const AIEBaseSubtarget &STI,
    MachineDominatorTree *MDT, const LegalizerInfo *LI) {
  static AIE4PreLegalizerCombinerImplRuleConfig RuleConfig;
  static bool Parsed = [] {
    if (!RuleConfig.parseCommandLineOption())
      report_fatal_error("Invalid rule identifier");
    return true;
  }();
  (void)Parsed;
  return std::make_unique<AIE4PreLegalizerCombinerImpl>(
      MF, CInfo, TPC, VT, CSEInfo, RuleConfig, STI, MDT, LI);
}
