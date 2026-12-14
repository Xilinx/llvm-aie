//=== lib/Target/AIE/aie4/AIE4ConvertFP16Operation.cpp ----------===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2026 Advanced Micro Devices, Inc. or its affiliates
//
//===--------------------------------------------------------------------===//
//
// This pass converts float16 scalar operations into AIE4 intrinsics before
// IRTranslator since GlobalISel will drop type information.
//
//===--------------------------------------------------------------------===//
#include "AIE4.h"
#include "llvm/ADT/STLExtras.h"
#include "llvm/IR/IRBuilder.h"
#include "llvm/IR/InstVisitor.h"
#include "llvm/IR/IntrinsicsAIE4.h"
#include "llvm/InitializePasses.h"
#include "llvm/Pass.h"

#define DEBUG_TYPE "aie4-fp16-converter"

using namespace llvm;

// Hardware configuration constants for FP16 intrinsics.
// See clang/lib/Headers/aie4/aie4_enums.h and
// aie4_compute_ewise_control() in clang/lib/Headers/aie4/aie4_vmac.h.
constexpr unsigned VLT_FP16 = 41;
constexpr unsigned VGE_FP16 = 45;
constexpr unsigned FP16_MUL_EWISE_CONF = 60;

namespace {

/// Visitor that transforms FP16 scalar operations into AIE4 intrinsics.
class AIE4ConvertFP16ScalarOperationImpl
    : public InstVisitor<AIE4ConvertFP16ScalarOperationImpl, Instruction *> {
public:
  AIE4ConvertFP16ScalarOperationImpl(Function &F) : Builder(F.getContext()) {}
  bool runImpl(Function &F);

  // FNeg is lowered as multiply by -1.0h using the hw mul intrinsic.
  Instruction *visitFNeg(UnaryOperator &I) {
    return convertFP16MulIntrinsic(
        I.getOperand(0),
        ConstantFP::get(Type::getHalfTy(I.getContext()), -1.0f), I);
  }
  // FAdd/FSub/FDiv/FRem: extend to fp32, operate, truncate back.
  Instruction *visitFAdd(BinaryOperator &I) {
    return convertFP16BinaryOp(I, Instruction::FAdd);
  }
  Instruction *visitFSub(BinaryOperator &I) {
    return convertFP16BinaryOp(I, Instruction::FSub);
  }
  // FMul uses the dedicated hw fp16 multiply intrinsic.
  Instruction *visitFMul(BinaryOperator &I) {
    return convertFP16MulIntrinsic(I.getOperand(0), I.getOperand(1), I);
  }
  Instruction *visitFDiv(BinaryOperator &I) {
    return convertFP16BinaryOp(I, Instruction::FDiv);
  }
  Instruction *visitFRem(BinaryOperator &I) {
    return convertFP16BinaryOp(I, Instruction::FRem);
  }
  Instruction *visitFPTrunc(FPTruncInst &I);
  Instruction *visitFPExt(FPExtInst &I);
  Instruction *visitSIToFP(SIToFPInst &I);
  Instruction *visitUIToFP(UIToFPInst &I);
  Instruction *visitFPToSI(FPToSIInst &I);
  Instruction *visitFPToUI(FPToUIInst &I);
  Instruction *visitFCmp(FCmpInst &I);
  Instruction *visitInstruction(Instruction &I) { return &I; }

private:
  /// Extend fp16 operands to fp32, apply Opcode, truncate result to fp16.
  Instruction *convertFP16BinaryOp(BinaryOperator &I,
                                   Instruction::BinaryOps Opcode);
  /// Use the hw fp16 mul intrinsic on two scalar fp16 operands.
  Instruction *convertFP16MulIntrinsic(Value *Op0, Value *Op1, Instruction &I);
  /// Compare two fp16 scalars using aie4_vaddfloat16_512 with CmpOpcode.
  Instruction *compareFP16(Value *Op0, Value *Op1, unsigned CmpOpcode,
                           bool Reverse, Instruction &I);
  /// Convert a v32f32 accumulator vector to scalar fp16.
  Instruction *convertFP32ToFP16(Value *VecFP32, Instruction &I);
  /// Convert a scalar fp16 to fp32 via v32 intrinsic.
  Instruction *convertFP16ToFP32(Value *FP16, Instruction &I);
  /// Wrap a scalar into a 32-element vector at index 0.
  Value *getVector32FP(Value *Op, Instruction &I);
  IRBuilder<> Builder;
};

class AIE4ConvertFP16ScalarOperationPass : public FunctionPass {
public:
  static char ID;
  AIE4ConvertFP16ScalarOperationPass() : FunctionPass(ID) {
    initializeAIE4ConvertFP16ScalarOperationPassPass(
        *PassRegistry::getPassRegistry());
  }
  void getAnalysisUsage(AnalysisUsage &AU) const override {
    AU.setPreservesCFG();
  }
  bool runOnFunction(Function &F) override;
};

bool AIE4ConvertFP16ScalarOperationImpl::runImpl(Function &F) {
  bool Changed = false;
  for (auto &B : F) {
    for (auto &I : make_early_inc_range(B)) {
#ifndef NDEBUG
      auto BeforeI =
          I.getIterator() == B.begin() ? B.end() : std::prev(I.getIterator());
#endif
      if (Instruction *Result = visit(I)) {
        if (Result != &I) {
          LLVM_DEBUG({
            dbgs() << "FP16 Convert: " << I << "\n  ->\n";
            auto Start = BeforeI == B.end() ? B.begin() : std::next(BeforeI);
            for (auto It = Start; &*It != &I; ++It)
              dbgs() << "  " << *It << '\n';
          });
          if (!Result->getDebugLoc())
            Result->setDebugLoc(I.getDebugLoc());
          Result->copyMetadata(I, LLVMContext::MD_annotation);
          I.replaceAllUsesWith(Result);
          Result->takeName(&I);
          I.eraseFromParent();
          Changed = true;
        }
      }
    }
  }
  return Changed;
}

Instruction *AIE4ConvertFP16ScalarOperationImpl::convertFP16BinaryOp(
    BinaryOperator &I, Instruction::BinaryOps Opcode) {
  if (!I.getType()->isHalfTy())
    return &I;
  Builder.SetInsertPoint(&I);
  auto FPTy = Type::getFloatTy(I.getContext());
  auto Fp0 = Builder.CreateFPExt(I.getOperand(0), FPTy);
  auto Fp1 = Builder.CreateFPExt(I.getOperand(1), FPTy);
  auto Result = Builder.CreateBinOp(Opcode, Fp0, Fp1);
  return cast<Instruction>(Builder.CreateFPTrunc(Result, I.getType()));
}

Instruction *AIE4ConvertFP16ScalarOperationImpl::convertFP16MulIntrinsic(
    Value *Op0, Value *Op1, Instruction &I) {
  if (!I.getType()->isHalfTy())
    return &I;
  Builder.SetInsertPoint(&I);
  auto M = I.getFunction()->getParent();
  auto MulIntrinsic = Intrinsic::getOrInsertDeclaration(
      M, Intrinsic::aie4_fp16_I512_fp16_I512_ACC1024_fp_mul_ewise_conf);
  auto MulConfig =
      ConstantInt::get(Type::getInt32Ty(I.getContext()), FP16_MUL_EWISE_CONF);
  SmallVector<Value *> Args;
  Args.push_back(getVector32FP(Op0, I));
  Args.push_back(getVector32FP(Op1, I));
  Args.push_back(MulConfig);
  auto FPMulRes = Builder.CreateCall(MulIntrinsic, Args);
  return convertFP32ToFP16(FPMulRes, I);
}

Instruction *
AIE4ConvertFP16ScalarOperationImpl::convertFP32ToFP16(Value *VecFP32,
                                                      Instruction &I) {
  auto M = I.getFunction()->getParent();
  auto Int32Zero = ConstantInt::get(Type::getInt32Ty(M->getContext()), 0);
  auto ConvIntrinsic = Intrinsic::getOrInsertDeclaration(
      M, Intrinsic::aie4_v32accfloat_to_v32float16);
  auto VecFP16 = Builder.CreateCall(ConvIntrinsic, {VecFP32});
  return cast<Instruction>(Builder.CreateExtractElement(VecFP16, Int32Zero));
}

Instruction *
AIE4ConvertFP16ScalarOperationImpl::convertFP16ToFP32(Value *FP16,
                                                      Instruction &I) {
  auto Int32Zero = ConstantInt::get(Type::getInt32Ty(I.getContext()), 0);
  auto M = I.getFunction()->getParent();
  auto ConvIntrinsic = Intrinsic::getOrInsertDeclaration(
      M, Intrinsic::aie4_v32float16_to_v32accfloat);
  auto VecFP32 = Builder.CreateCall(ConvIntrinsic, {getVector32FP(FP16, I)});
  return cast<Instruction>(Builder.CreateExtractElement(VecFP32, Int32Zero));
}

Value *AIE4ConvertFP16ScalarOperationImpl::getVector32FP(Value *Op,
                                                         Instruction &I) {
  auto Vector32FPTy = VectorType::get(Op->getType(), 32, false);
  auto Int32Zero = ConstantInt::get(Type::getInt32Ty(I.getContext()), 0);
  return Builder.CreateInsertElement(UndefValue::get(Vector32FPTy), Op,
                                     Int32Zero);
}

Instruction *AIE4ConvertFP16ScalarOperationImpl::visitFPExt(FPExtInst &I) {
  if (!I.getOperand(0)->getType()->isHalfTy() || !I.getType()->isFloatTy())
    return &I;
  Builder.SetInsertPoint(&I);
  return convertFP16ToFP32(I.getOperand(0), I);
}

Instruction *AIE4ConvertFP16ScalarOperationImpl::visitFPTrunc(FPTruncInst &I) {
  if (!I.getType()->isHalfTy() || !I.getOperand(0)->getType()->isFloatTy())
    return &I;
  Builder.SetInsertPoint(&I);
  return convertFP32ToFP16(getVector32FP(I.getOperand(0), I), I);
}

Instruction *AIE4ConvertFP16ScalarOperationImpl::visitSIToFP(SIToFPInst &I) {
  if (!I.getType()->isHalfTy())
    return &I;
  Builder.SetInsertPoint(&I);
  auto FP32 =
      Builder.CreateSIToFP(I.getOperand(0), Type::getFloatTy(I.getContext()));
  return convertFP32ToFP16(getVector32FP(FP32, I), I);
}

Instruction *AIE4ConvertFP16ScalarOperationImpl::visitUIToFP(UIToFPInst &I) {
  if (!I.getType()->isHalfTy())
    return &I;
  Builder.SetInsertPoint(&I);
  auto FP32 =
      Builder.CreateUIToFP(I.getOperand(0), Type::getFloatTy(I.getContext()));
  return convertFP32ToFP16(getVector32FP(FP32, I), I);
}

Instruction *AIE4ConvertFP16ScalarOperationImpl::visitFPToSI(FPToSIInst &I) {
  if (!I.getOperand(0)->getType()->isHalfTy())
    return &I;
  Builder.SetInsertPoint(&I);
  auto FP32 = convertFP16ToFP32(I.getOperand(0), I);
  return cast<Instruction>(Builder.CreateFPToSI(FP32, I.getType()));
}

Instruction *AIE4ConvertFP16ScalarOperationImpl::visitFPToUI(FPToUIInst &I) {
  if (!I.getOperand(0)->getType()->isHalfTy())
    return &I;
  Builder.SetInsertPoint(&I);
  auto FP32 = convertFP16ToFP32(I.getOperand(0), I);
  return cast<Instruction>(Builder.CreateFPToUI(FP32, I.getType()));
}

/// Compare two fp16 scalars using the aie4_vaddfloat16_512 intrinsic with
/// the given CmpOpcode (VLT_FP16 or VGE_FP16). The comparison mask is
/// extracted from the second return value. If Reverse is set, the result
/// is inverted (for unordered predicates).
Instruction *AIE4ConvertFP16ScalarOperationImpl::compareFP16(
    Value *Op0, Value *Op1, unsigned CmpOpcode, bool Reverse, Instruction &I) {
  auto M = I.getFunction()->getParent();
  auto CmpIntrinsic =
      Intrinsic::getOrInsertDeclaration(M, Intrinsic::aie4_vaddfloat16_512);
  auto AddSubMode = ConstantInt::get(Type::getInt32Ty(I.getContext()), 1);
  auto OpCode = ConstantInt::get(Type::getInt32Ty(I.getContext()), CmpOpcode);
  auto FPOrder = ConstantInt::get(Type::getInt32Ty(I.getContext()), 0);
  auto CmpCall = Builder.CreateCall(
      CmpIntrinsic, {getVector32FP(Op0, I), getVector32FP(Op1, I), AddSubMode,
                     OpCode, FPOrder});
  // Comparison mask is the second return value.
  auto CmpResult = Builder.CreateExtractValue(CmpCall, 1);
  auto Res = Builder.CreateTrunc(CmpResult, Type::getInt1Ty(I.getContext()));
  if (Reverse)
    Res = Builder.CreateXor(Res, ConstantInt::getTrue(I.getContext()));
  return cast<Instruction>(Res);
}

/// Map LLVM fcmp predicates to AIE4 hw comparisons (VLT/VGE), swapping
/// operands or inverting results as needed for each predicate.
Instruction *AIE4ConvertFP16ScalarOperationImpl::visitFCmp(FCmpInst &I) {
  auto Op0 = I.getOperand(0);
  auto Op1 = I.getOperand(1);
  if (!Op0->getType()->isHalfTy())
    return &I;
  Builder.SetInsertPoint(&I);
  bool Reverse = false;
  switch (I.getPredicate()) {
  case CmpInst::Predicate::FCMP_ULE:
    Reverse = true;
    [[fallthrough]];
  case CmpInst::Predicate::FCMP_OGT:
    return compareFP16(Op1, Op0, VLT_FP16, Reverse, I);
  case CmpInst::Predicate::FCMP_ULT:
    Reverse = true;
    [[fallthrough]];
  case CmpInst::Predicate::FCMP_OGE:
    return compareFP16(Op0, Op1, VGE_FP16, Reverse, I);
  case CmpInst::Predicate::FCMP_UGE:
    Reverse = true;
    [[fallthrough]];
  case CmpInst::Predicate::FCMP_OLT:
    return compareFP16(Op0, Op1, VLT_FP16, Reverse, I);
  case CmpInst::Predicate::FCMP_UGT:
    Reverse = true;
    [[fallthrough]];
  case CmpInst::Predicate::FCMP_OLE:
    return compareFP16(Op1, Op0, VGE_FP16, Reverse, I);
  case CmpInst::Predicate::FCMP_UNE:
    Reverse = true;
    [[fallthrough]];
  case CmpInst::Predicate::FCMP_OEQ: {
    // Equality: (a >= b) AND (b >= a)
    auto Res1 = compareFP16(Op0, Op1, VGE_FP16, false, I);
    auto Res2 = compareFP16(Op1, Op0, VGE_FP16, false, I);
    auto Res = Builder.CreateAnd(Res1, Res2);
    if (Reverse)
      Res = Builder.CreateXor(Res, ConstantInt::getTrue(I.getContext()));
    return cast<Instruction>(Res);
  }
  default:
    // FCMP_FALSE, FCMP_TRUE, FCMP_ORD, FCMP_UNO are not supported.
    llvm_unreachable("unsupported fcmp predicate");
    return &I;
  }
  return &I;
}

/// Runs twice: first pass converts fp16 ops, second pass catches any
/// FPExt/FPTrunc instructions newly created during the first pass.
bool AIE4ConvertFP16ScalarOperationPass::runOnFunction(Function &F) {
  if (skipFunction(F))
    return false;
  AIE4ConvertFP16ScalarOperationImpl Impl(F);
  bool Changed = Impl.runImpl(F);
  if (Changed)
    Impl.runImpl(F);
  return Changed;
}

} // namespace

char AIE4ConvertFP16ScalarOperationPass::ID = 0;
INITIALIZE_PASS_BEGIN(AIE4ConvertFP16ScalarOperationPass, DEBUG_TYPE,
                      "Convert fp16 operation into aie4 intrinsic", false,
                      false)
INITIALIZE_PASS_END(AIE4ConvertFP16ScalarOperationPass, DEBUG_TYPE,
                    "Convert fp16 operation into aie4 intrinsic", false, false)

FunctionPass *llvm::createAIE4ConvertFP16ScalarOperationPass() {
  return new AIE4ConvertFP16ScalarOperationPass();
}
