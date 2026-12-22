//===---AIEBaseTargetTransformInfo.cpp - AIEngine specific TTI ------------===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2025-2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//

#include "AIEBaseTargetTransformInfo.h"
#include "Utils/AIELoopOptionOverrides.h"
#include "Utils/AIELoopUtils.h"
#include "llvm/Analysis/ScalarEvolution.h"
#include "llvm/Analysis/ScalarEvolutionExpressions.h"
#include "llvm/Analysis/TargetTransformInfo.h"
#include "llvm/CodeGen/BasicTTIImpl.h"
#include "llvm/IR/Constants.h"
#include "llvm/IR/Instruction.h"
#include "llvm/IR/Instructions.h"
#include "llvm/IR/Intrinsics.h"
#include "llvm/IR/PatternMatch.h"
#include <limits>

using namespace llvm;
using namespace llvm::PatternMatch;

#define DEBUG_TYPE "aietti"

static cl::opt<bool> EnableAIEHardwareLoops(
    "enable-aie-hardware-loops",
    cl::desc("Enable hardware loops on AIE. When disabled, no loop becomes a "
             "hardware loop, whatever the ZOL and JNZD options say"),
    cl::init(true), cl::Hidden);

static cl::opt<bool> EnableZOLForLoopsWithoutMinIterCount(
    "enable-aie-zol-without-minitercount",
    cl::desc("Enable zol for loops without minitercount"), cl::init(true),
    cl::Hidden);

static cl::opt<bool> AllowAIEZOL(
    "enable-aie-zero-overhead-loops",
    cl::desc("Enable zero-overhead hardware loops (ZOL) on AIE. Only "
             "single-block innermost loops qualify; other hardware loops use "
             "JNZD"),
    cl::init(true), cl::Hidden);

// Defined by the outer loop pipeliner; read here so a run-wide request is
// honoured as well as a per-loop one.
extern cl::opt<bool> EnableOuterLoopPipelining;

// Kill switch on top of allowMultiBlockHardwareLoops(), which is what decides
// per subtarget whether multi-block JNZD loops are available at all. Also
// honoured as a per-loop hint, AIE_LOOP_HINT(aie-multiblock-jnzd-loops, 0).
static cl::opt<bool> AllowAIEJNZD(
    "aie-multiblock-jnzd-loops",
    cl::desc("Enable JNZD hardware loops spanning several blocks, on "
             "subtargets that support them. Single-block loops still use "
             "JNZD when ZOL is disabled, whatever this option says"),
    cl::init(true), cl::Hidden);

static cl::opt<int>
    MinIterCountHL("aie-hardware-loops-minitercount", cl::Hidden, cl::init(1),
                   cl::desc("Smallest declared minimum trip count of a "
                            "hardware loop. A loop opts out on its own with "
                            "AIE_LOOP_HINT(enable-aie-hardware-loops, 0)"));

static cl::opt<bool>
    ForceHLGeneration("aie-force-hl-gen", cl::Hidden, cl::init(false),
                      cl::desc("Force HL generation ignoring metadata info."));

static cl::opt<bool>
    ConsiderLSROuterLoops("aie-lsr-consider-outer", cl::Hidden, cl::init(false),
                          cl::desc("Whether to consider outer loops for LSR"));

namespace {
enum class LSRSaveHWLoopCmpMode { None, JNZD, All };
} // namespace

static cl::opt<LSRSaveHWLoopCmpMode> LSRSaveHWLoopCmp(
    "aie-lsr-save-hwloop-cmp", cl::Hidden, cl::init(LSRSaveHWLoopCmpMode::JNZD),
    cl::desc("Keep LSR from rewriting the exit compare of a loop that will "
             "become a hardware loop (TTI::canSaveCmp)"),
    cl::values(clEnumValN(LSRSaveHWLoopCmpMode::None, "none",
                          "LSR optimizes every exit compare"),
               clEnumValN(LSRSaveHWLoopCmpMode::JNZD, "jnzd",
                          "Only for hardware loops that end on a JNZD"),
               clEnumValN(LSRSaveHWLoopCmpMode::All, "all",
                          "For all hardware loops, ZOL included")));

static cl::opt<bool>
    EnablePartialUnroll("aie-unroll-partial", cl::Hidden, cl::init(true),
                        cl::desc("Whether to partially unroll loops"));
static cl::opt<bool> EnableRuntimeUnroll(
    "aie-unroll-runtime", cl::Hidden, cl::init(false),
    cl::desc("Whether to unroll loops with runtime checks"));
static cl::opt<unsigned>
    MaxUnrollCount("aie-unroll-max-count", cl::Hidden, cl::init(4),
                   cl::desc("Maximum partial unroll count for loops"));
static cl::opt<int>
    MaxUnrollLoads("aie-unroll-max-loads", cl::Hidden, cl::init(-1),
                   cl::desc("Maximum partial unroll count for loops"));
static cl::opt<unsigned>
    MaxUnrollCost("aie-unroll-max-cost", cl::Hidden, cl::init(200),
                  cl::desc("Maximum partial unroll cost for loops"));
static cl::opt<unsigned> PreferSwpOverUnroll(
    "aie-prefer-swp-over-unroll", cl::Hidden, cl::init(9),
    cl::desc("Aim for pipelining if MinIterCount is at least this value."));

static cl::opt<bool>
    UnrollOnlyLoopsWithPragma("aie-unroll-only-pragma-loops",
                              cl::desc("Only unroll loops guarded by pragmas"),
                              cl::init(true), cl::Hidden);

static cl::opt<unsigned> LoopIdiomUnrollingThreshold(
    "aie-loop-idiom-unrolling-threshold",
    cl::desc("Unrolling threshold for unrolling vector idiom loops"),
    cl::init(350), cl::Hidden);

static cl::opt<unsigned> VectorHalvesMaxInstsPerIndex(
    "aie-unroll-vector-halves-max-insts-per-index",
    cl::desc(
        "Largest body, in instructions per llvm.is.constant of a subvector "
        "index, of a loop over the halves of a vector that is unrolled "
        "without a pragma"),
    cl::init(20), cl::Hidden);

static cl::opt<bool> MergeCongruentIVs(
    "aie-merge-congruent-ivs", cl::Hidden, cl::init(false),
    cl::desc("Override AIE's default behavior for congruent IV merging. "
             "When set, allows merging even when IVs have separate load/store "
             "uses."));

bool AIETTICommon::isLoweredToCall(const Function *F) const {

  // Memory operations.
  if (F->getIntrinsicID() == Intrinsic::memcpy ||
      F->getIntrinsicID() == Intrinsic::memset ||
      F->getIntrinsicID() == Intrinsic::memmove) {
    return true;
  }

  // Disclaimer: We are currently distanced from the legalization of
  // instructions, as we have an additional layer (IRTranslator) in between.
  // While retrieving SDAG legalization rules is typically straightforward, the
  // same cannot be said for GISel. Certain intrinsics may be translated as G_F*
  // opcodes (of which there may be multiple) or as G_INTRINSIC. Although we can
  // attempt to predict the outcome of legalization - such as by examining
  // types - this method is often error-prone due to our customized legalization
  // rules. To clarify, let's compile a comprehensive list of intrinsics that
  // can be overridden by the target.
  if (F->getIntrinsicID() == Intrinsic::fmuladd) {
    return true;
  }

  // fmin/fmax are legal for f32 but lower to a libcall for f64 (double).
  if ((F->getIntrinsicID() == Intrinsic::minnum ||
       F->getIntrinsicID() == Intrinsic::maxnum) &&
      F->getReturnType()->getScalarType()->isDoubleTy()) {
    return true;
  }

  return !F->isIntrinsic();
}

bool AIETTICommon::isAllowedInZOL(Instruction &I) const {
  Type *Ty = I.getType();
  if (Ty->getScalarType()->isDoubleTy()) {
    return false;
  }
  switch (I.getOpcode()) {
  case Instruction::FAdd:
  case Instruction::FSub:
  case Instruction::FNeg:
    // Scalar f32 add/sub lower to a float adder (the vector one where there
    // is no scalar one) and neg to a sign-mask xor, never to a libcall.
    if (Ty->isFloatTy())
      break;
    [[fallthrough]];
  case Instruction::FMul:
    if (!Ty->getScalarType()->isBFloatTy()) {
      return false;
    }
    break;
  case Instruction::FCmp: {
    Type *CmpTy = I.getOperand(0)->getType();
    if (!CmpTy->getScalarType()->isBFloatTy()) {
      return false;
    }
    break;
  }
  case Instruction::FPExt: {
    // Extend from bfloat16 to float32
    Type *FromTy = I.getOperand(0)->getType();
    if (!FromTy->getScalarType()->isBFloatTy() ||
        !Ty->getScalarType()->isFloatTy()) {
      return false;
    }
    break;
  }
  case Instruction::FPTrunc: {
    // Trunc from float32 to bfloat16
    Type *FromTy = I.getOperand(0)->getType();
    if (!FromTy->getScalarType()->isFloatTy() ||
        !Ty->getScalarType()->isBFloatTy()) {
      return false;
    }
    break;
  }

  case Instruction::FDiv:
  case Instruction::FRem:
  case Instruction::FPToSI:
  case Instruction::FPToUI:
  case Instruction::UIToFP:
  case Instruction::SIToFP:
    return false;
  case Instruction::SDiv:
  case Instruction::UDiv: {
    // Division by a constant power of two (negated, for sdiv) becomes shifts,
    // but only through the pre-legalizer combiner's sdiv_by_pow2 and
    // udiv_by_pow2, which fire unconditionally; the legalizer turns any
    // division left over into a libcall. That combiner and HardwareLoops both
    // run only above -O0. Exact divisions skip those rules and go through
    // sdiv_by_const/udiv_by_const instead, which bail out on minsize
    // functions, so they are rejected (InstCombine turns them into shifts
    // anyway).
    const auto *Divisor = dyn_cast<ConstantInt>(I.getOperand(1));
    if (!Divisor || I.isExact() || Ty->isVectorTy() ||
        Ty->getScalarSizeInBits() > 32)
      return false;
    const APInt &D = Divisor->getValue();
    if (D.isPowerOf2() ||
        (I.getOpcode() == Instruction::SDiv && D.isNegatedPowerOf2()))
      break;
    return false;
  }
  case Instruction::SRem:
  case Instruction::URem:
    return false;
  case Instruction::Mul:
    // i32 MUL is legal; i64 MUL lowers to a __muldi3 libcall.
    if (!Ty->isVectorTy() && Ty->getScalarType()->getScalarSizeInBits() > 32)
      return false;
    break;
  }
  return true;
}

void AIETTICommon::adjustUnrollingPreferences(
    Loop *L, ScalarEvolution &SE, TTI::UnrollingPreferences &UP,
    OptimizationRemarkEmitter *ORE) const {
  UP.Partial = EnablePartialUnroll;
  UP.Runtime = EnableRuntimeUnroll;
  UP.MaxCount = MaxUnrollCount;
  UP.FullUnrollMaxCount = 32;
  UP.Threshold = MaxUnrollCost;
  UP.AllowExpensiveTripCount = true;
  if (hasShortVectorArithmetic(L)) {
    // The cost analysis of the unrolled loop needs a valid TCK_SizeAndLatency
    // of every instruction, see getArithmeticInstrCost.
    UP.MaxIterationsCountToAnalyze = 0;
    // Without a pragma, leave the loop to the pipeliners. For an idiom that
    // should be unrolled, applyLoopIdiomUnrolling raises the threshold again.
    if (!AIELoopUtils::hasUnrollPragma(L)) {
      UP.Threshold = 0;
      UP.Partial = false;
    }
  }

  if (L->getNumBlocks() == 1) {
    BasicBlock *LoopBlock = L->getHeader();
    if (MaxUnrollLoads >= 0) {
      int NumLoads = count_if(*LoopBlock, [](const Instruction &I) {
        return I.mayReadFromMemory();
      });
      if (NumLoads)
        UP.MaxCount =
            std::min(UP.MaxCount, unsigned(MaxUnrollLoads / NumLoads));
    }
    auto MinIterCount = getMinTripCount(L->getLoopID());
    if (MinIterCount && *MinIterCount >= PreferSwpOverUnroll) {
      UP.Partial = false;
      UP.Runtime = false;
    }
  }
}

void AIETTICommon::applyLoopIdiomUnrolling(
    Loop *L, ScalarEvolution &SE, TTI::UnrollingPreferences &UP) const {
  if (isScalarizedVectorOpIdiomLoop(L) || isScalarLoop(L)) {
    UP.Threshold = LoopIdiomUnrollingThreshold;
  } else if (isVectorHalvesIdiomLoop(L, SE)) {
    // The loop is small, so also with optsize.
    UP.Threshold = std::numeric_limits<unsigned>::max();
    UP.OptSizeThreshold = UP.Threshold;
  } else if (UnrollOnlyLoopsWithPragma && !AIELoopUtils::hasUnrollPragma(L)) {
    UP.Threshold = 0;
    UP.Partial = false;
  }
}

// Extract element vector -> intrinsic pattern.
// Checks for sequences where target-specific intrinsics (INV, INVSQRT,
// PUT_MS) are applied to an extracted element.
bool AIETTICommon::isVectorExtractIntrinsicSequence(
    const Instruction &I) const {
  if (auto *MaybeIntrinsicCall = dyn_cast<CallBase>(&I)) {
    Intrinsic::ID ID = MaybeIntrinsicCall->getIntrinsicID();
    if (isVectorExtractIntrinsicID(ID)) {
      if (isa<ExtractElementInst>(MaybeIntrinsicCall->getArgOperand(0)))
        return true;
    }
  }
  return false;
}

// get_ss -> Extract -> Insert vector element pattern.
// Checks for sequences where elements extracted from a GET_SS intrinsic
// call are inserted into a vector.
bool AIETTICommon::isGetSSExtractInsertVectorSequence(
    const Instruction &I) const {
  if (auto *MaybeInsert = dyn_cast<InsertElementInst>(&I)) {
    if (auto *MaybeExtract =
            dyn_cast<ExtractValueInst>(MaybeInsert->getOperand(1))) {
      if (auto *MaybeIntrinsicCall =
              dyn_cast<CallBase>(MaybeExtract->getAggregateOperand())) {
        Intrinsic::ID ID = MaybeIntrinsicCall->getIntrinsicID();
        if (isGetSSIntrinsicID(ID))
          return true;
      }
    }
  }
  return false;
}

bool AIETTICommon::isScalarizedVectorOpIdiomLoop(const Loop *L) const {
  if (L->getNumBlocks() != 1)
    return false;

  bool IsVectorLoopIdiom = false;
  const BasicBlock *LoopBlock = L->getHeader();

  for (auto &I : *LoopBlock) {
    if (isa<LoadInst>(I) || isa<StoreInst>(I))
      return false;
    // Weak detection for vector loop idioms that we want to unroll
    // to be able to further apply combiners.
    // TODO: implement exact detection by looking into IV + insert/extract.
    IsVectorLoopIdiom |= (isVectorExtractIntrinsicSequence(I) ||
                          isGetSSExtractInsertVectorSequence(I));
  }

  return IsVectorLoopIdiom;
}

// Two iterations with the induction variable as the index of a subvector. The
// intrinsics ask llvm.is.constant about the index and need less code if it is a
// constant, as it is after full unrolling. The other instructions get a second
// copy, so there is a limit on them.
bool AIETTICommon::isVectorHalvesIdiomLoop(const Loop *L, ScalarEvolution &SE) {
  if (!L->isInnermost())
    return false;

  // Loops are not rotated with minsize: the header runs once more, to exit.
  const bool ExitsInHeader =
      !L->isRotatedForm() && L->getExitingBlock() == L->getHeader();
  if (SE.getSmallConstantTripCount(L) != (ExitsInHeader ? 3 : 2))
    return false;

  auto IsKnownInEachIteration = [&](Value *V) {
    const auto *AddRec = dyn_cast<SCEVAddRecExpr>(SE.getSCEV(V));
    return AddRec && AddRec->getLoop() == L &&
           all_of(AddRec->operands(), IsaPred<SCEVConstant>);
  };

  unsigned NumSubvectorIndices = 0;
  unsigned NumInsts = 0;
  for (const BasicBlock *BB : L->blocks()) {
    for (const Instruction &I : *BB) {
      Value *Index;
      if (match(&I, m_Intrinsic<Intrinsic::is_constant>(m_Value(Index))) &&
          SE.isSCEVable(Index->getType()) && IsKnownInEachIteration(Index))
        ++NumSubvectorIndices;
      // Not the TTI cost: that of a subvector shuffle is one per element, but
      // it is a copy.
      if (!isa<ShuffleVectorInst, BitCastInst, PHINode>(I))
        ++NumInsts;
    }
  }
  if (NumSubvectorIndices == 0)
    return false;

  LLVM_DEBUG(dbgs() << "Loop over vector halves in "
                    << L->getHeader()->getParent()->getName() << ": "
                    << NumInsts << " instructions, " << NumSubvectorIndices
                    << " subvector indices\n");
  return NumInsts <= VectorHalvesMaxInstsPerIndex * NumSubvectorIndices;
}

bool AIETTICommon::isShortVector(const Type *Ty) {
  const auto *VTy = dyn_cast<FixedVectorType>(Ty);
  return VTy && VTy->getPrimitiveSizeInBits() < 512;
}

bool AIETTICommon::hasShortVectorArithmetic(const Loop *L) {
  return any_of(L->blocks(), [](const BasicBlock *BB) {
    return any_of(*BB, [](const Instruction &I) {
      return (I.isBinaryOp() || I.isUnaryOp()) && isShortVector(I.getType());
    });
  });
}

bool AIETTICommon::isScalarLoop(const Loop *L) {
  if (L->getNumBlocks() != 1)
    return false;

  const BasicBlock *LoopBlock = L->getHeader();
  for (auto &I : *LoopBlock) {
    if (I.getType()->isVectorTy())
      return false;
    if (const auto *SI = dyn_cast<StoreInst>(&I)) {
      if (SI->getValueOperand()->getType()->isVectorTy())
        return false;
    }
  }
  return true;
}

bool AIETTICommon::isHardwareLoopProfitable(
    Loop *L, ScalarEvolution &SE, AssumptionCache &AC,
    TargetLibraryInfo *LibInfo, HardwareLoopInfo &HWLoopInfo) const {

  // Per loop: AIE_LOOP_HINT(enable-aie-hardware-loops, 0).
  const AIE::LoopOptionOverrides Overrides(L->getLoopID());
  if (!Overrides.get(EnableAIEHardwareLoops)) {
    LLVM_DEBUG(dbgs() << "AIE Loops: Disabled\n");
    return false;
  }

  if (!SE.hasLoopInvariantBackedgeTakenCount(L)) {
    LLVM_DEBUG(dbgs() << "AIE Loops: No static backedge taken count\n");
    return false;
  }

  const SCEV *BackedgeTakenCount = SE.getBackedgeTakenCount(L);
  assert(!isa<SCEVCouldNotCompute>(BackedgeTakenCount));
  const SCEV *TripCountSCEV = SE.getAddExpr(
      BackedgeTakenCount, SE.getOne(BackedgeTakenCount->getType()));

  // We need to store the trip count in GPR/LC, a 32-bit register.
  if (SE.getUnsignedRangeMax(TripCountSCEV).getBitWidth() > 32) {
    LLVM_DEBUG(dbgs() << "AIE Loops: Trip count does not fit into 32bits\n");
    return false;
  }

  // A zero-overhead loop runs between a fixed start and end address, so its
  // body has to be a single block. JNZD is an ordinary decrementing branch
  // and carries no such restriction, which is what lets a multi-block loop
  // become a hardware loop at all.
  if (L->getNumBlocks() > 1) {
    if (!Overrides.get(AllowAIEJNZD) || !allowMultiBlockHardwareLoops()) {
      LLVM_DEBUG(dbgs() << "AIE Loops: Multi-block loop, JNZD loops "
                           "unavailable\n");
      return false;
    }
    if (const std::optional<unsigned> Limit =
            getMultiBlockJNZDPointerPHILimit()) {
      const unsigned NumPointerPHIs =
          count_if(L->getHeader()->phis(), [](const PHINode &PHI) {
            return PHI.getType()->isPointerTy();
          });
      if (NumPointerPHIs >= *Limit) {
        LLVM_DEBUG(dbgs() << "AIE Loops: Multi-block loop, " << NumPointerPHIs
                          << " pointer PHIs leave no pointer register for "
                             "JNZD\n");
        return false;
      }
    }
    // The outer loop pipeliner cannot take a hardware loop as input yet: it
    // needs a latch that still compares an induction variable. Reject here so
    // a loop headed for pipelining reaches it in that form, whether it was
    // requested per loop or for the whole run. The metadata key is
    // llvm.loop.hint. plus the option name, see AIELoopOptionOverrides.h.
    const std::optional<int64_t> PipelineHint = AIELoopUtils::getLoopHintInt(
        L->getLoopID(), "llvm.loop.hint.aie-enable-outer-loop-pipelining");
    if (EnableOuterLoopPipelining || (PipelineHint && *PipelineHint > 0)) {
      LLVM_DEBUG(dbgs() << "AIE Loops: Left to the outer loop pipeliner\n");
      return false;
    }
  }

  if (!ForceHLGeneration) {
    std::optional<int64_t> MinTripCount = getMinTripCount(L, &SE);
    // A minimum of 0 promises nothing: the loop keeps its zero-trip guard.
    if (MinTripCount && *MinTripCount > 0) {
      // Reject HL for this case.
      if (*MinTripCount < MinIterCountHL) {
        return false;
      }
    } else if (!EnableZOLForLoopsWithoutMinIterCount) {
      return false;
    }
  }

  // Scan the loop: loops with calls - make it unprofitable
  for (BasicBlock *BB : L->blocks()) {
    for (Instruction &I : *BB) {
      if (isa<CallInst>(I) || isa<InvokeInst>(I)) {
        if (const Function *F = cast<CallBase>(I).getCalledFunction()) {
          if (!isLoweredToCall(F)) {
            continue;
          }
        }
        return false;
      }
      if (!isAllowedInZOL(I)) {
        return false;
      }
    }
  }

  LLVMContext &C = L->getHeader()->getContext();
  HWLoopInfo.CountType = Type::getInt32Ty(C);
  HWLoopInfo.LoopDecrement = ConstantInt::get(HWLoopInfo.CountType, 1);
  // We always allow nested hardware loops, but only a single-block innermost
  // loop can use actual zero overhead loop instructions. Everything else
  // keeps its counter in a register and ends on a JNZD.
  HWLoopInfo.IsNestingLegal = true;
  const bool UseZOL = AllowAIEZOL && L->isInnermost() && L->getNumBlocks() == 1;
  HWLoopInfo.CounterInReg = !UseZOL;
  LLVM_DEBUG(dbgs() << "AIE Loops: Loop is " << (UseZOL ? "ZOL" : "JNZD")
                    << " candidate\n");
  return true;
}

bool AIETTICommon::canSaveCmp(Loop *L, BranchInst **BI, ScalarEvolution *SE,
                              LoopInfo *LI, DominatorTree *DT,
                              AssumptionCache *AC,
                              TargetLibraryInfo *LibInfo) const {
  // HardwareLoops replaces the exit compare of a hardware loop by a counter
  // whose trip count it derives from that compare. Once LSR has rewritten the
  // compare onto a strided IV (e.g. 448 * N == {448,+,448}), the trip count
  // becomes ((448 * N - 448) /u 448) + 1, which SCEV cannot fold back to N
  // and which is expanded as a division in the preheader. Leaving the compare
  // alone keeps the original IV's trip count. Mirror the checks HardwareLoops
  // makes later, so that only compares it is going to replace are skipped.
  if (LSRSaveHWLoopCmp == LSRSaveHWLoopCmpMode::None)
    return false;

  HardwareLoopInfo HWLoopInfo(L);
  if (!HWLoopInfo.canAnalyze(*LI))
    return false;
  if (!isHardwareLoopProfitable(L, *SE, *AC, LibInfo, HWLoopInfo))
    return false;
  if (LSRSaveHWLoopCmp == LSRSaveHWLoopCmpMode::JNZD &&
      !HWLoopInfo.CounterInReg)
    return false;
  if (!HWLoopInfo.isHardwareLoopCandidate(*SE, *LI, *DT))
    return false;

  LLVM_DEBUG(dbgs() << "AIE Loops: LSR keeps the exit compare of "
                    << L->getHeader()->getName() << "\n");
  *BI = HWLoopInfo.ExitBranch;
  return true;
}

bool AIETTICommon::isProfitableOuterLSR(const Loop &L) const {
  // Down-counting loops are essentially always profitable for AIE.
  // They typically need a single GPR for counting down, while "up-counting"
  // loop need one for the IV, and one for the upper bound.
  return ConsiderLSROuterLoops.getNumOccurrences() > 0 ? ConsiderLSROuterLoops
                                                       : true;
}

InstructionCost AIETTICommon::getMemoryOpCost(unsigned Opcode, Type *Src,
                                              Align Alignment,
                                              unsigned AddressSpace,
                                              const DataLayout &DL) const {
  // Only handle Load operations with this custom cost model
  if (Opcode != Instruction::Load)
    return InstructionCost::getInvalid();

  // Only handle vector types
  auto *VTy = dyn_cast<VectorType>(Src);
  if (!VTy)
    return InstructionCost::getInvalid();

  // Calculate vector size in bytes
  const TypeSize VectorSize = DL.getTypeStoreSize(VTy);

  // Only handle fixed-size vectors
  if (VectorSize.isScalable())
    return InstructionCost::getInvalid();

  const unsigned VectorSizeInBytes = VectorSize.getFixedValue();
  const unsigned AlignmentInBytes = Alignment.value();

  // Check if the load is unaligned
  // A vector load is unaligned when alignment in bytes < total vector size in
  // bytes
  if (AlignmentInBytes < VectorSizeInBytes) {
    // Unaligned vector load is expensive!
    // Cost = NumElements × ScalarLoadCost + NumElements × InsertElementCost
    auto *FVTy = cast<FixedVectorType>(VTy);
    const unsigned NumElts = FVTy->getNumElements();

    // Assume scalar load cost is 1 (TCC_Basic) and insert element cost is 1
    // This gives us: NumElts * (1 + 1) = NumElts * 2
    const InstructionCost ScalarLoadCost = TTI::TCC_Basic;
    const InstructionCost InsertCost = TTI::TCC_Basic;

    // Total cost for unaligned load
    return NumElts * (ScalarLoadCost + InsertCost);
  }

  // For aligned loads, return invalid to let the base implementation handle it
  return InstructionCost::getInvalid();
}

// Standalone helper function for AIE congruent IV merging decision
bool llvm::shouldMergeCongruentIVsImpl(const PHINode *IV1, const PHINode *IV2) {
  // Check if command-line override is set
  if (MergeCongruentIVs)
    return true; // Use explicit override value

  // AIE-specific rule: Keep separate pointer IVs when one is used for loads
  // and the other for stores. This enables better instruction scheduling and
  // allows independent address generation units to work in parallel.

  // Helper to analyze if a pointer IV is used for loads and/or stores
  auto AnalyzePointerUses = [](const PHINode *IV) -> std::pair<bool, bool> {
    bool HasLoads = false;
    bool HasStores = false;

    SmallPtrSet<const Value *, 16> Visited;
    SmallVector<const Value *, 16> Worklist;
    Worklist.push_back(IV);
    Visited.insert(IV);

    while (!Worklist.empty()) {
      const Value *V = Worklist.pop_back_val();

      for (const Use &U : V->uses()) {
        const User *Usr = U.getUser();

        if (auto *LI = dyn_cast<LoadInst>(Usr)) {
          HasLoads |= LI->getPointerOperand() == V;
        } else if (auto *SI = dyn_cast<StoreInst>(Usr)) {
          HasStores |= SI->getPointerOperand() == V;
        } else if (isa<GetElementPtrInst>(Usr) || isa<BitCastInst>(Usr)) {
          if (Visited.insert(Usr).second)
            Worklist.push_back(Usr);
        }

        // Early exit: if we found both loads and stores, no need to continue
        if (HasLoads && HasStores)
          return {true, true};
      }
    }

    return {HasLoads, HasStores};
  };

  // Analyze IV1 first
  auto [IV1HasLoads, IV1HasStores] = AnalyzePointerUses(IV1);

  // Early return: If IV1 has both loads and stores, it can't be separated
  if (IV1HasLoads && IV1HasStores)
    return true; // OK to merge - IV1 is mixed

  // Early return: If IV1 has neither loads nor stores, merge is OK
  if (!IV1HasLoads && !IV1HasStores)
    return true;

  // IV1 is pure (only loads OR only stores), check IV2
  auto [IV2HasLoads, IV2HasStores] = AnalyzePointerUses(IV2);

  // Don't merge if they're separated: one load-only, other store-only
  if (IV1HasLoads && !IV1HasStores && IV2HasStores && !IV2HasLoads) {
    LLVM_DEBUG(dbgs() << "AIE TTI: Not merging congruent IVs - "
                      << "keeping separate load/store pointers\n");
    return false;
  }

  if (IV1HasStores && !IV1HasLoads && IV2HasLoads && !IV2HasStores) {
    LLVM_DEBUG(dbgs() << "AIE TTI: Not merging congruent IVs - "
                      << "keeping separate load/store pointers\n");
    return false;
  }

  return true; // OK to merge in all other cases
}
