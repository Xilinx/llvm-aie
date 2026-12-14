//===- AIE4OuterLoopPipelinerConfig.cpp - AIE4 OLP policy ----------------===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//

#include "AIE4OuterLoopPipelinerConfig.h"
#include "llvm/IR/Constants.h"
#include "llvm/IR/InstrTypes.h"
#include "llvm/IR/IntrinsicInst.h"
#include "llvm/IR/IntrinsicsAIE4.h"

using namespace llvm;

bool AIE4OLPTargetConfig::isLeanStage0LoadIntrinsic(
    const Instruction &I) const {
  const auto *II = dyn_cast<IntrinsicInst>(&I);
  if (!II || !II->getCalledFunction())
    return false;
  // A FIFO load returns the loaded vector together with the updated pointer
  // and multidimensional state, so the whole intrinsic has to move to stage 0;
  // there is no separate address computation to leave behind in stage 1.
  return II->getCalledFunction()->getName().starts_with("llvm.aie4.fifo.ld");
}

/// The index argument of a staging insert that instruction selection can
/// fuse with the load of its inserted value into one VLDB into the staging
/// matrix, or nullptr for any other instruction.
static Value *getStagingInsertIndex(const Instruction &I) {
  const auto *II = dyn_cast<IntrinsicInst>(&I);
  if (!II)
    return nullptr;
  switch (II->getIntrinsicID()) {
  // insert.staging(value, index[, mode])
  case Intrinsic::aie4_insert_staging_bf16_I1024:
  case Intrinsic::aie4_insert_staging_int_I1024:
  case Intrinsic::aie4_insert_staging_fp8_I1024:
    return II->getArgOperand(1);
  default:
    return nullptr;
  }
}

bool AIE4OLPTargetConfig::isLeanStage0Intrinsic(const Instruction &I) const {
  // Prefetching the inserted row without its insert would carry the row in a
  // vector register across the outer back-edge: the load and the insert could
  // no longer be selected as one VLDB into the staging matrix.
  return getStagingInsertIndex(I) != nullptr;
}

static bool isIntCast(const Value *V) {
  return isa<TruncInst, ZExtInst, SExtInst>(V);
}

static bool isIncrementByOne(const User *U) {
  const auto *Add = dyn_cast<BinaryOperator>(U);
  if (!Add || Add->getOpcode() != Instruction::Add)
    return false;
  const auto *One = dyn_cast<ConstantInt>(Add->getOperand(1));
  return One && One->isOne();
}

void AIE4OLPTargetConfig::getLeanStage0Companions(
    const Instruction &I, SmallVectorImpl<Instruction *> &Companions) const {
  Value *Index = getStagingInsertIndex(I);
  if (!Index)
    return;
  // The index without its width casts. Only the low 5 bits of the index are
  // used, so the source typically keeps it narrow and casts it at its uses.
  while (isIntCast(Index))
    Index = cast<Instruction>(Index)->getOperand(0);
  // A constant index is not stepped.
  if (isa<Constant>(Index))
    return;

  // The step to the next index, Index + 1, directly or on a width cast of
  // Index, and the width casts of that sum. Next to the insert, the step is
  // selected as the post-increment of the fused load and insert. Left behind
  // in stage 1, it would be computed apart from it, and its casts would wrap
  // the pipelined index around again.
  SmallVector<Value *, 4> Operands = {Index};
  for (User *U : Index->users())
    if (isIntCast(U))
      Operands.push_back(U);
  for (Value *Operand : Operands) {
    for (User *U : Operand->users()) {
      if (!isIncrementByOne(U))
        continue;
      auto *Step = cast<Instruction>(U);
      Companions.push_back(Step);
      for (User *StepUser : Step->users())
        if (isIntCast(StepUser))
          Companions.push_back(cast<Instruction>(StepUser));
    }
  }
}
