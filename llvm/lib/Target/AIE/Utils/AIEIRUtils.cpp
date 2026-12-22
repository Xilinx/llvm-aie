//===- AIEIRUtils.cpp - AIE IR Utility Functions ----------------*- C++ -*-===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2025-2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//

#include "AIEIRUtils.h"
#include "AIELoopUtils.h"
#include "llvm/ADT/APInt.h"
#include "llvm/Analysis/LoopInfo.h"
#include "llvm/Analysis/VectorUtils.h"
#include "llvm/IR/Instructions.h"
#include "llvm/IR/IntrinsicInst.h"
#include "llvm/IR/Intrinsics.h"
#include "llvm/IR/IntrinsicsAIE2.h"
#include "llvm/IR/IntrinsicsAIE2P.h"
#include "llvm/IR/IntrinsicsAIE2PS.h"
#include "llvm/IR/IntrinsicsAIE4.h"
#include "llvm/IR/Metadata.h"
#include "llvm/IR/PatternMatch.h"
#include "llvm/Support/KnownBits.h"
#include "llvm/TargetParser/Triple.h"
#include "llvm/Transforms/InstCombine/InstCombiner.h"
#include "llvm/Transforms/Utils/Local.h"

namespace llvm::AIEIRUtils {

static Intrinsic::ID getIntrinsicID(const Instruction *I) {
  const auto *Call = dyn_cast<CallInst>(I);
  if (!Call)
    return Intrinsic::not_intrinsic;
  const auto *Fn = Call->getCalledFunction();
  return Fn ? Fn->getIntrinsicID() : Intrinsic::not_intrinsic;
}

bool isHardwareLoopSetup(const Instruction *I) {
  Intrinsic::ID IID = getIntrinsicID(I);
  return IID == Intrinsic::set_loop_iterations ||
         IID == Intrinsic::start_loop_iterations;
}

bool isHardwareLoopDecrement(const Instruction *I) {
  return getIntrinsicID(I) == Intrinsic::loop_decrement;
}

Intrinsic::ID getLoopVersionThresholdIntrinsic(const Triple &TT) {
  if (TT.isAIE2())
    return Intrinsic::aie2_loop_version_threshold;
  if (TT.isAIE2P())
    return Intrinsic::aie2p_loop_version_threshold;
  if (TT.isAIE2PS())
    return Intrinsic::aie2ps_loop_version_threshold;
  if (TT.isAIE4())
    return Intrinsic::aie4_loop_version_threshold;
  return Intrinsic::not_intrinsic;
}

void dropLoopMetadata(Loop &L, ArrayRef<StringRef> KeysToDrop) {
  const MDNode *LoopID = L.getLoopID();
  if (!LoopID || KeysToDrop.empty())
    return;
  LLVMContext &Ctx = L.getHeader()->getContext();
  // Operand 0 of a loop id is a self-reference; reserve it with a placeholder.
  SmallVector<Metadata *, 8> MDs(1, nullptr);
  for (unsigned I = 1, E = LoopID->getNumOperands(); I < E; ++I) {
    MDNode *Entry = cast<MDNode>(LoopID->getOperand(I));
    auto Key = AIELoopUtils::getMetadataKey(*Entry);
    if (Key && llvm::is_contained(KeysToDrop, *Key))
      continue;
    MDs.push_back(Entry);
  }
  MDNode *NewLoopID = MDNode::getDistinct(Ctx, MDs);
  NewLoopID->replaceOperandWith(0, NewLoopID);
  L.setLoopID(NewLoopID);
}

std::optional<Instruction *> instCombineDemandedBits(InstCombiner &IC,
                                                     IntrinsicInst &II,
                                                     unsigned NumBits,
                                                     unsigned Operand) {
  KnownBits ScalarKnown(32);
  if (IC.SimplifyDemandedBits(&II, Operand, APInt::getLowBitsSet(32, NumBits),
                              ScalarKnown))
    return &II;

  return std::nullopt;
}

std::optional<Instruction *> instCombineVSel(InstCombiner &IC,
                                             IntrinsicInst &II,
                                             unsigned NumLanes,
                                             unsigned MaskOperand) {
  // A mask that takes every lane from the same operand is a copy of it.
  if (const auto *Mask = dyn_cast<ConstantInt>(II.getArgOperand(MaskOperand))) {
    const APInt Lanes = Mask->getValue().trunc(NumLanes);
    if (Lanes.isZero())
      return IC.replaceInstUsesWith(II, II.getArgOperand(0));
    if (Lanes.isAllOnes())
      return IC.replaceInstUsesWith(II, II.getArgOperand(1));
  }
  return instCombineDemandedBits(IC, II, NumLanes, MaskOperand);
}

/// Helper function to recursively check if a user (and all its users if it's a
/// bitcast) access lanes higher than HighestLane.
bool checkIfUsersDontAccessLanesHigherThan(Instruction *User, Type *CurrentType,
                                           Instruction *Source,
                                           int HighestLane) {
  // If it's a bitcast, recursively check all its users
  if (BitCastInst *BitCast = dyn_cast<BitCastInst>(User)) {
    // The same bits are another number of lanes in the new type.
    auto *BitCastType = dyn_cast<FixedVectorType>(BitCast->getType());
    if (!BitCastType)
      return false;
    const int NumLanes = cast<FixedVectorType>(CurrentType)->getNumElements();
    const int NumBitCastLanes = BitCastType->getNumElements();
    HighestLane = (HighestLane + 1) * NumBitCastLanes / NumLanes - 1;
    for (Use &U : BitCast->uses()) {
      Instruction *BitCastUser = cast<Instruction>(U.getUser());
      if (!checkIfUsersDontAccessLanesHigherThan(BitCastUser, BitCastType,
                                                 BitCast, HighestLane))
        return false;
    }
    return true;
  }

  // If it's a shuffle, check if it extracts only the lower half
  if (const ShuffleVectorInst *Shuffle = dyn_cast<ShuffleVectorInst>(User)) {
    // Verify the shuffle uses our source as operand 0
    if (Shuffle->getOperand(0) != Source)
      return false;

    // Check if the shuffle mask extracts only from the lower half
    return llvm::none_of(Shuffle->getShuffleMask(),
                         [&](int Lane) { return Lane > HighestLane; });
  }

  // Any other instruction type means we can't guarantee upper part is discarded
  return false;
}

// Check if all users of the intrinsic instruction discard the upper half of
// the result vector. This is determined by verifying that users only extract
// the lower half lanes through shuffle operations with a sequential mask.
bool isUpperPartOfResultDiscarded(IntrinsicInst &II) {
  // If there are no uses, upper part is not discarded
  if (II.use_empty())
    return false;

  Type *Type = II.getType();
  auto *OutVecTy = cast<FixedVectorType>(Type);
  const unsigned HalfElemCount = OutVecTy->getNumElements() / 2;

  // Check all users of the intrinsic instruction
  for (Use &U : II.uses()) {
    Instruction *User = cast<Instruction>(U.getUser());
    if (!checkIfUsersDontAccessLanesHigherThan(User, Type, &II,
                                               HalfElemCount - 1))
      return false;
  }

  return true;
}

//===----------------------------------------------------------------------===//
// GEP / Pointer Utilities
//===----------------------------------------------------------------------===//

bool isMemoryAddressOperand(const Value *V, const User *U) {
  if (const auto *LI = dyn_cast<LoadInst>(U))
    return LI->getPointerOperand() == V;
  if (const auto *SI = dyn_cast<StoreInst>(U))
    return SI->getPointerOperand() == V;
  return false;
}

bool isSimpleGEP(const GetElementPtrInst *GEP) {
  return GEP->getNumIndices() == 1;
}

bool isSimpleI8GEP(const GetElementPtrInst *GEP) {
  return isSimpleGEP(GEP) && GEP->getSourceElementType()->isIntegerTy(8);
}

bool isChainLinkCandidate(GetElementPtrInst *GEP, int64_t &OutOffset) {
  if (!isSimpleI8GEP(GEP))
    return false;
  const ConstantInt *ConstIdx = dyn_cast<ConstantInt>(GEP->getOperand(1));
  if (!ConstIdx)
    return false;
  OutOffset = ConstIdx->getSExtValue();
  return OutOffset > 0;
}

/// Recursive helper: walk through addrspacecast chains and collect loads/stores
/// that use the (possibly cast) pointer as their address operand.
static void collectMemUsersImpl(Value *V,
                                SmallVectorImpl<Instruction *> &MemUsers) {
  for (User *U : V->users()) {
    if (isMemoryAddressOperand(V, U)) {
      MemUsers.push_back(cast<Instruction>(U));
    } else if (isa<AddrSpaceCastInst>(U)) {
      collectMemUsersImpl(U, MemUsers);
    }
  }
}

SmallVector<Instruction *, 4> collectMemUsers(Value *V) {
  SmallVector<Instruction *, 4> MemUsers;
  collectMemUsersImpl(V, MemUsers);
  return MemUsers;
}

Instruction *findLastInBlock(ArrayRef<Instruction *> Insns, BasicBlock *BB) {
  const SmallPtrSet<Instruction *, 8> InsnSet(Insns.begin(), Insns.end());
  Instruction *Last = nullptr;
  for (Instruction &I : *BB)
    if (InsnSet.contains(&I))
      Last = &I;
  return Last;
}

} // namespace llvm::AIEIRUtils
