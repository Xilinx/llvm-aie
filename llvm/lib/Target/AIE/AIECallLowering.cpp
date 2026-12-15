//===- AIECallLowering.cpp - Call lowering --------------------------------===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2023-2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//
//
/// \file
/// This file implements the lowering of LLVM calls to machine code calls for
/// GlobalISel.
//
//===----------------------------------------------------------------------===//

#include "AIECallLowering.h"
#include "AIEBaseISelLowering.h"
#include "AIEBaseInstrInfo.h"
#include "AIEBaseRegisterInfo.h"
#include "AIEBaseSubtarget.h"
#include "AIEMachineFunctionInfo.h"
#include "MCTargetDesc/AIE2MCTargetDesc.h"
#include "MCTargetDesc/AIEMCTargetDesc.h"
#include "MCTargetDesc/aie4/AIE4MCTargetDesc.h"
#include "aie4/AIE4RegisterInfo.h"
#include "llvm/ADT/SmallVector.h"
#include "llvm/CodeGen/Analysis.h"
#include "llvm/CodeGen/CallingConvLower.h"
#include "llvm/CodeGen/GlobalISel/MachineIRBuilder.h"
#include "llvm/CodeGen/GlobalISel/Utils.h"
#include "llvm/CodeGen/MachineFrameInfo.h"
#include "llvm/CodeGen/MachineFunction.h"
#include "llvm/CodeGen/MachineInstrBuilder.h"
#include "llvm/CodeGen/MachineMemOperand.h"
#include "llvm/CodeGen/MachineRegisterInfo.h"
#include "llvm/CodeGen/Register.h"
#include "llvm/CodeGen/RegisterBankInfo.h"
#include "llvm/CodeGen/TargetRegisterInfo.h"
#include "llvm/CodeGenTypes/MachineValueType.h"
#include "llvm/Support/Debug.h"
#include "llvm/Support/ErrorHandling.h"
#include <cstdint>

#define DEBUG_TYPE "aie-call-lowering"

using namespace llvm;

static cl::opt<bool> TailCallOpt("aie-tail-call-optimization", cl::Hidden,
                                 cl::init(true),
                                 cl::desc("Enable tail call optimization"));

AIECallLowering::AIECallLowering(const TargetLowering &TLI)
    : CallLowering(&TLI) {}

namespace {

/// AIE-specific assigner that can switch the CC for each argument based on
/// whether it's a vararg or not.
struct AIEValueAssigner : public CallLowering::ValueAssigner {
  AIEValueAssigner(bool IsIncoming, CCAssignFn *AssignFn,
                   CCAssignFn *AssignFnVarArg = nullptr)
      : ValueAssigner(IsIncoming, AssignFn, AssignFnVarArg) {}

  bool assignArg(unsigned ValNo, EVT OrigVT, MVT ValVT, MVT LocVT,
                 CCValAssign::LocInfo LocInfo,
                 const CallLowering::ArgInfo &Info, ISD::ArgFlagsTy Flags,
                 CCState &State) override {
    if (Flags.isVarArg() && !UsesVarargCC) {
      AIEBaseTargetLowering::alignFirstVASlot(State);
      UsesVarargCC = true;
    }
    if (getAssignFn(Flags.isVarArg())(ValNo, ValVT, LocVT, LocInfo, Flags,
                                      Info.Ty, State))
      return true;
    StackSize = State.getStackSize();
    return false;
  }

private:
  bool UsesVarargCC = false;
};

static bool isCustomLocVT(MVT VT) {
  static const std::set<MVT> ValidSizes = {MVT::i192,  MVT::i384, MVT::i768,
                                           MVT::i1536, MVT::i576, MVT::i1152,
                                           MVT::i528,  MVT::i1056};
  return ValidSizes.count(VT);
}

static Register buildRegSequence(MachineIRBuilder &MIRBuilder,
                                 MachineRegisterInfo &MRI,
                                 const SmallVector<Register, 4> &SrcRegs,
                                 LLT LLTy, ArrayRef<unsigned> SubRegIndices) {
  assert(SrcRegs.size() == SubRegIndices.size() &&
         "Mismatch between source registers and subregister indices");
  assert(LLTy.isValid());

  Register DstReg;
  DstReg = MRI.createGenericVirtualRegister(LLTy);

  auto MI = MIRBuilder.buildInstr(TargetOpcode::REG_SEQUENCE, {DstReg}, {});
  for (size_t I = 0; I < SrcRegs.size(); ++I) {
    MI.addReg(SrcRegs[I]);
    MI.addImm(SubRegIndices[I]);
  }

  return DstReg;
}

/// Helper class for values going out through an ABI boundary (used for handling
/// function return values and call parameters).
struct AIEOutgoingValueHandler : public CallLowering::OutgoingValueHandler {
  AIEOutgoingValueHandler(MachineIRBuilder &MIRBuilder,
                          MachineRegisterInfo &MRI, MachineInstrBuilder &MIB,
                          bool IsTailCall = false, int FPDiff = 0)
      : OutgoingValueHandler(MIRBuilder, MRI), MIB(MIB), IsTailCall(IsTailCall),
        FPDiff(FPDiff) {}

  Register getStackAddress(uint64_t Size, int64_t Offset,
                           MachinePointerInfo &MPO,
                           ISD::ArgFlagsTy Flags) override {
    const Align StackSlotAlign =
        AIEBaseTargetLowering::getStackArgumentAlignment();
    auto SizeInSlots = alignTo(Size, StackSlotAlign);
    assert(isAligned(StackSlotAlign, Offset) && "Stack offset is not aligned");
    MachineFunction &MF = MIRBuilder.getMF();
    LLT PtrTy = LLT::pointer(0, 20);

    // AIE stack grows up, fix the offset which was built by llvm
    // with standard down-growing stacks in mind.
    Offset = -Offset - int64_t(SizeInSlots);

    if (IsTailCall) {
      // We need to adjust the offset for the callee's stack frame.
      Offset += FPDiff;
      int FI = MF.getFrameInfo().CreateFixedObject(Size, Offset, true);
      auto FIReg = MIRBuilder.buildFrameIndex(PtrTy, FI);
      MPO = MachinePointerInfo::getFixedStack(MF, FI);
      return FIReg.getReg(0);
    }

    if (!SPReg) {
      auto *TRI =
          static_cast<const AIEBaseRegisterInfo *>(MRI.getTargetRegisterInfo());
      SPReg =
          MIRBuilder.buildCopy(PtrTy, TRI->getStackPointerRegister()).getReg(0);
    }

    LLT S20 = LLT::scalar(20);
    auto OffsetReg = MIRBuilder.buildConstant(S20, Offset);
    auto AddrReg = MIRBuilder.buildPtrAdd(PtrTy, SPReg, OffsetReg);

    MPO = MachinePointerInfo::getStack(MF, Offset);
    return AddrReg.getReg(0);
  }

  void assignValueToReg(Register ValVReg, Register PhysReg,
                        const CCValAssign &VA) override {
    assert(VA.isRegLoc() && "Value shouldn't be assigned to reg");
    assert(VA.getLocReg() == PhysReg && "Assigning to the wrong reg?");

    Register ExtReg = extendRegister(ValVReg, VA);
    MIRBuilder.buildCopy(PhysReg, ExtReg);
    MIB.addUse(PhysReg, RegState::Implicit);
  }

  void assignValueToAddress(Register ValVReg, Register Addr,
                            LLT MemTy /*uint64_t Size*/,
                            const MachinePointerInfo &MPO,
                            const CCValAssign &VA) override {
    MachineFunction &MF = MIRBuilder.getMF();
    uint64_t LocMemOffset = VA.getLocMemOffset();
    auto *MMO =
        MF.getMachineMemOperand(MPO, MachineMemOperand::MOStore, MemTy,
                                commonAlignment(Align(32), LocMemOffset));
    MIRBuilder.buildStore(ValVReg, Addr, *MMO);
  }

  MachineInstrBuilder &MIB;

  bool IsTailCall;

  /// For tail calls, the byte offset of the call's argument area from the
  /// callee's. Unused elsewhere.
  int FPDiff;

  // Cache the SP register vreg if we need it more than once in this call site.
  Register SPReg;

  unsigned assignCustomValue(CallLowering::ArgInfo &Arg,
                             ArrayRef<CCValAssign> VAs,
                             std::function<void()> *Thunk = nullptr) override {
    LLVM_DEBUG(dbgs() << "Handling outgoing  custom assignment\n");
    MachineFunction &MF = MIRBuilder.getMF();
    const LLT LocTy(VAs[0].getLocVT());
    assert(isCustomLocVT(VAs[0].getLocVT()));
    Register DstReg = MRI.createGenericVirtualRegister(LocTy);

    switch (VAs[0].getLocVT().SimpleTy) {
    case MVT::i1056:
      DstReg = buildRegSequence(
          MIRBuilder, MRI, {Arg.Regs[0], Arg.Regs[2], Arg.Regs[4], Arg.Regs[6]},
          LocTy,
          {AIE4::sub_mxf_x_lo, AIE4::sub_mxf_x_hi,
           AIE4::sub_mxf_y_hi_then_sub_mxf_x_lo,
           AIE4::sub_mxf_y_hi_then_sub_mxf_x_hi});
      break;
    case MVT::i528:
      DstReg =
          buildRegSequence(MIRBuilder, MRI, {Arg.Regs[0], Arg.Regs[2]}, LocTy,
                           {AIE4::sub_mxf_x_lo, AIE4::sub_mxf_x_hi});
      break;
    case MVT::i1152:
      DstReg = buildRegSequence(
          MIRBuilder, MRI, {Arg.Regs[0], Arg.Regs[2], Arg.Regs[4], Arg.Regs[6]},
          LocTy,
          {AIE4::sub_mxi_x_lo, AIE4::sub_mxi_x_hi,
           AIE4::sub_mxi_y_hi_then_sub_mxi_x_lo,
           AIE4::sub_mxi_y_hi_then_sub_mxi_x_hi});
      break;
    case MVT::i576:
      DstReg =
          buildRegSequence(MIRBuilder, MRI, {Arg.Regs[0], Arg.Regs[2]}, LocTy,
                           {AIE4::sub_mxi_x_lo, AIE4::sub_mxi_x_hi});
      break;
    default:
      break;
    }
    if (VAs[0].isRegLoc()) {
      auto PhysReg = VAs[0].getLocReg();
      MIRBuilder.buildCopy(PhysReg, DstReg);
      MIB.addUse(PhysReg, RegState::Implicit);
    } else {

      const ISD::ArgFlagsTy Flags = Arg.Flags[0];
      MachinePointerInfo MPO;
      const DataLayout &DL = MF.getDataLayout();
      LLT MemTy = getStackValueStoreType(DL, VAs[0], Flags);

      Register StackAddr = getStackAddress(
          MemTy.getSizeInBytes(), VAs[0].getLocMemOffset(), MPO, Flags);

      uint64_t LocMemOffset = VAs[0].getLocMemOffset();

      auto MMO =
          MF.getMachineMemOperand(MPO, MachineMemOperand::MOStore, MemTy,
                                  commonAlignment(Align(32), LocMemOffset));
      MIRBuilder.buildStore(DstReg, StackAddr, *MMO);
    }

    return 1;
  }
};

} // end anonymous namespace

SmallVector<CallLowering::ArgInfo, 4> AIECallLowering::createSplitRetInfos(
    const Value &RetVal, ArrayRef<Register> VRegs, const Function &F) const {
  const DataLayout &DL = F.getParent()->getDataLayout();
  ArgInfo OrigRetInfo(VRegs, RetVal.getType(), 0);
  setArgFlags(OrigRetInfo, AttributeList::ReturnIndex, DL, F);

  SmallVector<ArgInfo, 4> SplitRetInfos;
  splitToValueTypes(OrigRetInfo, SplitRetInfos, DL, F.getCallingConv());
  return SplitRetInfos;
}

AIECallLowering::ArgAssignments::ArgAssignments(MachineFunction &MF,
                                                ArrayRef<ArgInfo> ArgInfos)
    : ArgInfos(ArgInfos.begin(), ArgInfos.end()),
      CCInfo(MF.getFunction().getCallingConv(), MF.getFunction().isVarArg(), MF,
             ArgLocs, MF.getFunction().getContext()) {}

SmallVector<Register, 4>
AIECallLowering::ArgAssignments::getAssignedRegisters() const {
  SmallVector<Register, 4> Regs;
  for (const CCValAssign &Assignment : ArgLocs) {
    if (Assignment.isRegLoc()) {
      Regs.push_back(Assignment.getLocReg());
    }
  }
  return Regs;
}

void AIECallLowering::ArgAssignments::reserveRegisters(
    ArrayRef<Register> Regs) {
  for (Register Reg : Regs) {
    CCInfo.AllocateReg(Reg);
  }
}

unsigned AIECallLowering::ArgAssignments::getAssignedStackSize() const {
  return CCInfo.getStackSize();
}

void AIECallLowering::ArgAssignments::reserveStackSize(unsigned Size) {
  CCInfo.AllocateStack(Size, Align(1));
}

bool AIECallLowering::determineAndLegalizeAssignments(
    ArgAssignments &AA, ValueAssigner &Assigner) const {
  auto SetLocVT = [](CCValAssign &Loc, MVT NewVT) {
    assert(Loc.isRegLoc());
    Loc = CCValAssign::getReg(Loc.getValNo(), NewVT, Loc.getLocReg(), NewVT,
                              Loc.getLocInfo());
  };

  auto SetCustomInLoc = [](CCValAssign &Loc) {
    if (Loc.isRegLoc())
      Loc = CCValAssign::getCustomReg(Loc.getValNo(), Loc.getValVT(),
                                      Loc.getLocReg(), Loc.getLocVT(),
                                      Loc.getLocInfo());
    else
      Loc = CCValAssign::getCustomMem(Loc.getValNo(), Loc.getValVT(),
                                      Loc.getLocMemOffset(), Loc.getLocVT(),
                                      Loc.getLocInfo());
  };

  if (!CallLowering::determineAssignments(Assigner, AA.getArgInfos(),
                                          AA.getCCInfo()))
    return false;

  // We might have determined the argument locations using illegal types (e.g.
  // 128-bits vectors on AIE2).
  const auto *TLI = getTLI<AIEBaseTargetLowering>();
  for (CCValAssign &Loc : AA.getArgLocs()) {
    if (!Loc.isRegLoc())
      continue;
    MVT NewVT = TLI->getRegisterTypeForCallingConvAssignment(
        AA.getCCInfo().getContext(), AA.getCCInfo().getCallingConv(),
        Loc.getLocVT());
    if (NewVT != Loc.getLocVT()) {
      SetLocVT(Loc, NewVT);
    }
  }

  for (CCValAssign &Loc : AA.getArgLocs()) {
    if (isCustomLocVT(Loc.getLocVT()))
      SetCustomInLoc(Loc);
  }

  return true;
}

namespace {
bool isMXTyName(StringRef TyName) {
  // Only match AIE4 MX types. AIE2PS MX types (e.g., struct.v64mx6 without
  // __aie4 suffix) should be split into their elements for call lowering.
  std::vector<llvm::StringRef> MxTyNameSuffixes = {
      "struct.v32mx6",           "struct.v64mx6__aie4",
      "struct.v128mx6__aie4",    "struct.v256mx6__aie4",
      "struct.v32mx6b",          "struct.v64mx6b",
      "struct.v128mx6b",         "struct.v256mx6b",
      "struct.v32mxint8_ebs8",   "struct.v64mxint8_ebs8",
      "struct.v128mxint8_ebs8",  "struct.v32mxint8_ebs16",
      "struct.v64mxint8_ebs16",  "struct.v128mxint8_ebs16",
      "struct.v32mxint8_ebs32",  "struct.v64mxint8_ebs32",
      "struct.v128mxint8_ebs32", "struct.v32mxfp8",
      "struct.v64mxfp8",         "struct.v128mxfp8",
      "struct.v32mxfp6",         "struct.v64mxfp6",
      "struct.v128mxfp6",        "struct.v32mxfp4",
      "struct.v64mxfp4",         "struct.v128mxfp4"};

  auto CheckSuffix = [&](llvm::StringRef MxTyNameSuffixes) {
    return TyName.ends_with(MxTyNameSuffixes);
  };

  return llvm::any_of(MxTyNameSuffixes, CheckSuffix);
}

bool isNotSplitType(Type *Ty) {
  if (StructType *STy = dyn_cast<StructType>(Ty))
    if (!STy->isLiteral() && isMXTyName(STy->getName()))
      return true;
  return false;
}
} // namespace

bool AIECallLowering::handleAssignments(ArgAssignments &AA,
                                        ValueHandler &Handler,
                                        MachineIRBuilder &MIRBuilder) const {
  return CallLowering::handleAssignments(
      Handler, AA.getArgInfos(), AA.getCCInfo(), AA.getArgLocs(), MIRBuilder);
}

/// Lower the return value for the already existing \p Ret. This assumes that
/// \p MIRBuilder's insertion point is correct.
bool AIECallLowering::lowerReturnVal(
    MachineIRBuilder &MIRBuilder, const Value *Val, ArrayRef<Register> VRegs,
    FunctionLoweringInfo::SavedRetCCState &RetAssignments,
    MachineInstrBuilder &Ret) const {
  if (!Val)
    // Nothing to do here.
    return true;

  auto &MF = MIRBuilder.getMF();

  SmallVector<ArgInfo, 4> NewRetInfos;
  if (isNotSplitType(Val->getType())) {
    LLVM_DEBUG(dbgs() << "Not splitting this returned struct type \n");
    ArgInfo OrigRetInfo(VRegs, Val->getType(), 0);
    NewRetInfos.push_back(OrigRetInfo);
  } else {
    NewRetInfos = createSplitRetInfos(*Val, VRegs, MF.getFunction());
  }

  ArgAssignments AA(MF, NewRetInfos);

  CCAssignFn *AssignFn = getTLI<AIEBaseTargetLowering>()->CCAssignFnForReturn();
  AIEValueAssigner Assigner(/*IsIncoming=*/false, AssignFn);
  if (!determineAndLegalizeAssignments(AA, Assigner)) {
    return false;
  }
  assert(AA.getAssignedRegisters() == RetAssignments.AssignedRegs &&
         AA.getAssignedStackSize() == RetAssignments.ReservedStackSize);

  for (Register Reg : AA.getAssignedRegisters())
    MF.getRegInfo().disableCalleeSavedRegister(Reg);

  AIEOutgoingValueHandler Handler(MIRBuilder, MF.getRegInfo(), Ret);
  return handleAssignments(AA, Handler, MIRBuilder);
}

bool AIECallLowering::preLowerReturn(const Value *RetVal,
                                     ArrayRef<Register> VRegs,
                                     FunctionLoweringInfo &FLI) const {
  if (!RetVal) {
    FLI.PreDeterminedRetAssignments = {/*AssignedRegs=*/{},
                                       /*ReservedStackSize=*/0};
    return true;
  }

  MachineFunction &MF = *FLI.MF;

  SmallVector<ArgInfo, 4> NewRetInfos;
  if (isNotSplitType(RetVal->getType())) {
    LLVM_DEBUG(dbgs() << "Not splitting this returned struct type \n");
    ArgInfo OrigRetInfo(VRegs, RetVal->getType(), 0);
    NewRetInfos.push_back(OrigRetInfo);
  } else {
    NewRetInfos = createSplitRetInfos(*RetVal, VRegs, MF.getFunction());
  }

  ArgAssignments AA(MF, NewRetInfos);

  CCAssignFn *AssignFn = getTLI<AIEBaseTargetLowering>()->CCAssignFnForReturn();
  AIEValueAssigner Assigner(/*IsIncoming=*/false, AssignFn);
  if (!determineAndLegalizeAssignments(AA, Assigner)) {
    return false;
  }

  // Save the return assignments so they can be picked up when lowering
  // formal arguments. Assignments only depend on the return type, so they are
  // valid for every return instruction of the function.
  FLI.PreDeterminedRetAssignments = {AA.getAssignedRegisters(),
                                     AA.getAssignedStackSize()};
  return true;
}

bool AIECallLowering::lowerReturn(MachineIRBuilder &MIRBuilder,
                                  const Value *Val, ArrayRef<Register> VRegs,
                                  FunctionLoweringInfo &FLI) const {
  assert(!Val == VRegs.empty() && "Return value without a vreg");
  auto &TII = static_cast<const AIEBaseInstrInfo &>(MIRBuilder.getTII());
  auto Ret = MIRBuilder.buildInstrNoInsert(TII.getReturnOpcode());

  if (!lowerReturnVal(MIRBuilder, Val, VRegs, *FLI.PreDeterminedRetAssignments,
                      Ret))
    return false;

  MIRBuilder.insertInstr(Ret);
  return true;
}

namespace {
struct AIEIncomingValueHandler : public CallLowering::IncomingValueHandler {
  AIEIncomingValueHandler(MachineIRBuilder &MIRBuilder,
                          MachineRegisterInfo &MRI)
      : IncomingValueHandler(MIRBuilder, MRI) {}

  Register getStackAddress(uint64_t Size, int64_t Offset,
                           MachinePointerInfo &MPO,
                           ISD::ArgFlagsTy Flags) override {
    const Align StackSlotAlign =
        AIEBaseTargetLowering::getStackArgumentAlignment();
    auto SizeInSlots = alignTo(Size, StackSlotAlign);

    assert(isAligned(StackSlotAlign, Offset) && "Stack offset is not aligned");

    auto &MFI = MIRBuilder.getMF().getFrameInfo();

    // Byval is assumed to be writable memory, but other stack passed arguments
    // are not.
    const bool IsImmutable = !Flags.isByVal();

    // AIE stack grows up, fix the offset which was built by llvm
    // with standard down-growing stacks in mind.
    Offset = -Offset - int64_t(SizeInSlots);

    int FI = MFI.CreateFixedObject(Size, Offset, IsImmutable);
    MPO = MachinePointerInfo::getFixedStack(MIRBuilder.getMF(), FI);

    return MIRBuilder.buildFrameIndex(LLT::pointer(MPO.getAddrSpace(), 20), FI)
        .getReg(0);
  }

  void assignValueToAddress(Register ValVReg, Register Addr, LLT MemTy,
                            const MachinePointerInfo &MPO,
                            const CCValAssign &VA) override {
    MachineFunction &MF = MIRBuilder.getMF();

    auto MMO = MF.getMachineMemOperand(
        MPO, MachineMemOperand::MOLoad | MachineMemOperand::MOInvariant, MemTy,
        inferAlignFromPtrInfo(MF, MPO));
    MIRBuilder.buildLoad(ValVReg, Addr, *MMO);
  }

  void assignValueToReg(Register ValVReg, Register PhysReg,
                        const CCValAssign &VA) override {
    markPhysRegUsed(PhysReg);

    const MachineFunction &MF = MIRBuilder.getMF();

    // For AIE2 and later: Check if PhysReg is a pointer register and ValVReg
    // is a scalar integer. This can happen when i20 values are passed via
    // pointer registers (p0-p7). In this case, we should generate G_PTRTOINT
    // instead of a plain COPY to properly model the pointer-to-integer
    // conversion.
    // For AIE1, we keep the original behavior (plain COPY).
    if (!MF.getTarget().getTargetTriple().isAIE1()) {
      const TargetRegisterInfo *TRI = MRI.getTargetRegisterInfo();
      const LLT ValTy = MRI.getType(ValVReg);

      if (ValTy.isScalar() && !ValTy.isPointer()) {
        const TargetRegisterClass *RC = TRI->getMinimalPhysRegClass(PhysReg);
        const AIEBaseRegisterInfo *AIETRI =
            static_cast<const AIEBaseRegisterInfo *>(TRI);
        // Get the register bank for this register class
        const RegisterBankInfo *RBI = MF.getSubtarget().getRegBankInfo();
        const RegisterBank &RB = RBI->getRegBankFromRegClass(*RC, LLT());
        // Check if the register bank is PTR
        if (RB.getID() == AIETRI->getPTRRegBankID()) {
          // Generate:
          //   %tmp:_(p0) = COPY $pN
          //   %val:_(sXX) = G_PTRTOINT %tmp
          const LLT PtrTy = LLT::pointer(0, ValTy.getSizeInBits());
          auto PtrCopy = MIRBuilder.buildCopy(PtrTy, PhysReg);
          MIRBuilder.buildPtrToInt(ValVReg, PtrCopy);
          return;
        }
      }
    }

    IncomingValueHandler::assignValueToReg(ValVReg, PhysReg, VA);
  }

  /// Marking a physical register as used is different between formal
  /// parameters, where it's a basic block live-in, and call returns, where it's
  /// an implicit-def of the call instruction.
  virtual void markPhysRegUsed(unsigned PhysReg) = 0;

  unsigned assignCustomValue(CallLowering::ArgInfo &Arg,
                             ArrayRef<CCValAssign> VAs,
                             std::function<void()> *Thunk = nullptr) override {
    LLVM_DEBUG(dbgs() << "Handling incoming custom assignment\n");
    MachineFunction &MF = MIRBuilder.getMF();
    auto &SubTarget = MF.getSubtarget();
    auto &TII =
        *static_cast<const AIEBaseInstrInfo *>(SubTarget.getInstrInfo());

    const LLT LocTy(VAs[0].getLocVT());
    assert(isCustomLocVT(VAs[0].getLocVT()));
    unsigned Count = 0;

    if (VAs[0].isRegLoc()) {
      LLVM_DEBUG(
          dbgs() << "Handling the assignment of custom register location "
                 << VAs[0].getLocVT() << "\n");
      auto PhysReg = VAs[0].getLocReg();
      auto Copy = MIRBuilder.buildCopy(LocTy, PhysReg);
      unsigned ExtractIdx = 0;
      for (const auto ArgReg : Arg.Regs) {
        if (Count % 2 == 1)
          MIRBuilder.buildInstr(TargetOpcode::G_IMPLICIT_DEF).addDef(ArgReg);
        else {
          MachineInstrBuilder ExtractArg;
          ExtractArg =
              MIRBuilder.buildInstr(TII.getExtractCallingConvArgOpcode());
          ExtractArg.addDef(ArgReg).addUse(Copy.getReg(0)).addImm(ExtractIdx);
          ExtractIdx++;
        }
        Count++;
      }

      markPhysRegUsed(PhysReg);
    } else {
      LLVM_DEBUG(
          dbgs() << "Handling the assignment of a memory register location "
                 << VAs[0].getLocVT() << "\n");
      const DataLayout &DL = MF.getDataLayout();
      const ISD::ArgFlagsTy Flags = Arg.Flags[0];
      LLT MemTy = getStackValueStoreType(DL, VAs[0], Flags);

      MachinePointerInfo MPO;
      Register StackAddr = getStackAddress(
          MemTy.getSizeInBytes(), VAs[0].getLocMemOffset(), MPO, Flags);

      auto MMO = MF.getMachineMemOperand(
          MPO, MachineMemOperand::MOLoad | MachineMemOperand::MOInvariant,
          MemTy, inferAlignFromPtrInfo(MF, MPO));
      auto Load = MIRBuilder.buildLoad(LocTy, StackAddr, *MMO);

      unsigned ExtractIdx = 0;
      for (const auto ArgReg : Arg.Regs) {
        if (Count % 2 == 1)
          MIRBuilder.buildInstr(TargetOpcode::G_IMPLICIT_DEF).addDef(ArgReg);
        else {
          MachineInstrBuilder ExtractArg;
          ExtractArg =
              MIRBuilder.buildInstr(TII.getExtractCallingConvArgOpcode());
          ExtractArg.addDef(ArgReg).addUse(Load.getReg(0)).addImm(ExtractIdx);
          ExtractIdx++;
        }
        Count++;
      }
    }
    return 1;
  }
};

struct FormalArgHandler : public AIEIncomingValueHandler {
  FormalArgHandler(MachineIRBuilder &MIRBuilder, MachineRegisterInfo &MRI)
      : AIEIncomingValueHandler(MIRBuilder, MRI) {}

  void markPhysRegUsed(unsigned PhysReg) override {
    MIRBuilder.getMBB().addLiveIn(PhysReg);
  }
};

struct CallReturnHandler : public AIEIncomingValueHandler {
  CallReturnHandler(MachineIRBuilder &MIRBuilder, MachineRegisterInfo &MRI,
                    MachineInstrBuilder MIB)
      : AIEIncomingValueHandler(MIRBuilder, MRI), MIB(MIB) {}

  void markPhysRegUsed(unsigned PhysReg) override {
    MIB.addDef(PhysReg, RegState::Implicit);
  }

  MachineInstrBuilder MIB;
};
} // namespace

bool AIECallLowering::lowerFormalArguments(MachineIRBuilder &MIRBuilder,
                                           const Function &F,
                                           ArrayRef<ArrayRef<Register>> VRegs,
                                           FunctionLoweringInfo &FLI) const {
  LLVM_DEBUG(dbgs() << "\nLowering formal arguments\n");
  auto &TLI = *getTLI<AIEBaseTargetLowering>();
  MachineFunction &MF = MIRBuilder.getMF();
  auto &FunctionInfo = *MF.getInfo<AIEMachineFunctionInfo>();

  if (F.arg_empty())
    return true;

  auto &MBB = MIRBuilder.getMBB();
  const auto &DL = MF.getDataLayout();

  SmallVector<ArgInfo, 8> NewArgInfos;
  unsigned Idx = 0;
  for (const auto &Arg : F.args()) {
    ArgInfo OrigArgInfo(VRegs[Idx], Arg.getType(), Idx);
    if (isNotSplitType(Arg.getType())) {
      LLVM_DEBUG(dbgs() << "Not splitting this argument struct type \n");
      NewArgInfos.push_back(OrigArgInfo);
      Idx++;
      continue;
    }
    setArgFlags(OrigArgInfo, Idx + AttributeList::FirstArgIndex, DL, F);
    splitToValueTypes(OrigArgInfo, NewArgInfos, DL, F.getCallingConv());
    Idx++;
  }

  ArgAssignments AA(MF, NewArgInfos);
  if (FLI.PreDeterminedRetAssignments.has_value()) {
    // The registers/slots used by the result type cannot be re-used for args.
    FunctionLoweringInfo::SavedRetCCState &RetAssignments =
        *FLI.PreDeterminedRetAssignments;
    AA.reserveRegisters(RetAssignments.AssignedRegs);
    AA.reserveStackSize(RetAssignments.ReservedStackSize);
  }

  if (!MBB.empty())
    MIRBuilder.setInstr(*MBB.begin());

  FormalArgHandler ArgHandler(MIRBuilder, MIRBuilder.getMF().getRegInfo());
  CCAssignFn *AssignFn = TLI.CCAssignFnForCall();
  AIEValueAssigner Assigner(/*IsIncoming=*/true, AssignFn);
  if (!determineAndLegalizeAssignments(AA, Assigner) ||
      !handleAssignments(AA, ArgHandler, MIRBuilder))
    return false;

  for (Register Reg : AA.getAssignedRegisters())
    MF.getRegInfo().disableCalleeSavedRegister(Reg);

  uint64_t StackSize = Assigner.StackSize;
  if (F.isVarArg()) {
    // Offset of the end address of the first vararg from stack pointer
    // The stack grows up, and we allocate close to SP first, so we cannot know
    // the begin address. This would be (VaArgEndOffset - AlignedVarArgSize),
    // but AlignedVarArgSize is only known when meeting a va_arg instruction.
    StackSize = alignTo(StackSize, Align(32));
    int FirstVAEndOffset = -StackSize;

    // Record the frame index for FirstVAEndOffset, it will be used by VASTART.
    auto &MFI = MIRBuilder.getMF().getFrameInfo();
    int FI = MFI.CreateFixedObject(4, FirstVAEndOffset, true);
    FunctionInfo.setVarArgsFrameIndex(FI);
  }

  // When we tail call, we need to check if the callee's arguments
  // will fit on the caller's stack. So, whenever we lower formal arguments,
  // we should keep track of this information, since we might lower a tail call
  // in this function later.
  FunctionInfo.setBytesInStackArgArea(StackSize);

  MIRBuilder.setMBB(MBB);
  return true;
}

static const uint32_t *
determineCallPreservedMask(MachineFunction &MF,
                           CallLowering::CallLoweringInfo &Info,
                           ArrayRef<Register> CCRegs) {
  auto &SubTarget = MF.getSubtarget();
  const TargetRegisterInfo &TRI = *SubTarget.getRegisterInfo();
  unsigned MaskSize = MachineOperand::getRegMaskSize(TRI.getNumRegs());
  ArrayRef<uint32_t> DefaultMask(TRI.getCallPreservedMask(MF, Info.CallConv),
                                 MaskSize);
  SmallVector<uint32_t, 8> Mask(DefaultMask);

  /// Unset a register from Mask
  auto UnsetReg = [&Mask](MCRegister Reg) {
    Mask[Reg / 32] &= ~(1u << (Reg % 32));
  };

  // Make sure all sub registers of the CC registers are unset in Mask
  for (Register CCReg : CCRegs)
    for (MCSubRegIterator SubReg(CCReg.asMCReg(), &TRI, /*IncludeSelf=*/true);
         SubReg.isValid(); ++SubReg)
      UnsetReg(*SubReg);

  // In case the mask did not change, re-use the default pointer so the
  // MIRPrinter writes a nice name for it.
  if (Mask == DefaultMask)
    return DefaultMask.data();

  uint32_t *CustomMask = MF.allocateRegMask();
  copy(Mask, CustomMask);
  return CustomMask;
}

/// Return true if an indirect tail call whose arguments are in \p ArgRegs has a
/// register left for its target: one of the indirect tail call pseudo's operand
/// class that no argument occupies. That class leaves out the callee-saved
/// registers, which the epilogue restores before the jump.
static bool hasIndirectTailCallTargetReg(const MachineFunction &MF,
                                         ArrayRef<Register> ArgRegs) {
  const auto &TII =
      *static_cast<const AIEBaseInstrInfo *>(MF.getSubtarget().getInstrInfo());
  const TargetRegisterInfo &TRI = *MF.getSubtarget().getRegisterInfo();
  const TargetRegisterClass *RC = TII.getRegClass(
      TII.get(TII.getCallOpcode(MF, /*IsIndirect=*/true, /*IsTailCall=*/true)),
      0);
  assert(RC && "Indirect tail call without a register class for its target");
  return any_of(*RC, [&](MCPhysReg Reg) {
    return none_of(ArgRegs,
                   [&](Register Arg) { return TRI.regsOverlap(Arg, Reg); });
  });
}

bool AIECallLowering::areCalleeArgsTailCallable(
    CallLoweringInfo &Info, MachineFunction &MF,
    SmallVectorImpl<ArgInfo> &OrigInArgs,
    SmallVectorImpl<ArgInfo> &OrigOutArgs) const {
  // If there are no outgoing arguments, then we are done.
  if (OrigOutArgs.empty())
    return true;

  const AIEBaseTargetLowering &TLI = *getTLI<AIEBaseTargetLowering>();
  const Function &CallerF = MF.getFunction();
  LLVMContext &Ctx = CallerF.getContext();
  CallingConv::ID CalleeCC = Info.CallConv;

  CCAssignFn *AssignFnFixed = TLI.CCAssignFnForCall(/*IsVarArg=*/false);
  CCAssignFn *AssignFnVa = TLI.CCAssignFnForCall(/*IsVarArg=*/true);

  // determineAndLegalizeAssignments() may modify argument flags, so make a
  // copy.
  SmallVector<ArgInfo, 8> InArgs;
  append_range(InArgs, OrigInArgs);

  // Pre-determine the assignments for the return type, they will affect
  // the parameter assignments.
  ArgAssignments InAA(MF, InArgs);
  if (!Info.OrigRet.Ty->isVoidTy()) {
    CCAssignFn *RetAssignFn = TLI.CCAssignFnForReturn();
    AIEValueAssigner Assigner(/*IsIncoming=*/true, RetAssignFn);
    if (!determineAndLegalizeAssignments(InAA, Assigner))
      return false;
  }

  // We have outgoing arguments. Make sure that we can tail call with them.
  SmallVector<CCValAssign, 16> OutLocs;
  CCState OutInfo(CalleeCC, false, MF, OutLocs, Ctx);

  AIEValueAssigner CalleeAssigner(/*IsIncoming=*/false, AssignFnFixed,
                                  AssignFnVa);

  // determineAndLegalizeAssignments() may modify argument flags, so make a
  // copy.
  SmallVector<ArgInfo, 8> OutArgs;
  append_range(OutArgs, OrigOutArgs);
  ArgAssignments OutAA(MF, OutArgs);
  // The registers/slots used by the result type cannot be re-used for args.
  OutAA.reserveRegisters(InAA.getAssignedRegisters());
  OutAA.reserveStackSize(InAA.getAssignedStackSize());

  if (!determineAssignments(CalleeAssigner, OutAA.getArgInfos(),
                            OutAA.getCCInfo()))
    return false;

  if (Info.Callee.isReg() &&
      !hasIndirectTailCallTargetReg(MF, OutAA.getAssignedRegisters())) {
    LLVM_DEBUG(dbgs() << "No register left for the indirect call's target.\n");
    return false;
  }

  auto &FuncInfo = *MF.getInfo<AIEMachineFunctionInfo>();
  if (OutAA.getCCInfo().getStackSize() > FuncInfo.getBytesInStackArgArea()) {
    LLVM_DEBUG(dbgs() << "Cannot fit call operands on caller's stack.\n");
    LLVM_DEBUG(
        dbgs() << "Caller stack size: " << FuncInfo.getBytesInStackArgArea()
               << " Callee stack size: " << OutAA.getCCInfo().getStackSize()
               << "\n");
    return false;
  }

  SmallVector<Register, 8> CCRegs(OutAA.getAssignedRegisters());
  const uint32_t *CallerPreservedMask =
      determineCallPreservedMask(MF, Info, CCRegs);
  MachineRegisterInfo &MRI = MF.getRegInfo();
  return parametersInCSRMatch(MRI, CallerPreservedMask, OutLocs,
                              OutAA.getArgInfos());
}

bool AIECallLowering::isEligibleForTailCallOptimization(
    MachineIRBuilder &MIRBuilder, CallLoweringInfo &Info,
    SmallVectorImpl<ArgInfo> &InArgs, SmallVectorImpl<ArgInfo> &OutArgs) const {

  MachineFunction &MF = MIRBuilder.getMF();
  const Function &CallerF = MF.getFunction();

  // Must pass all target-independent checks in order to tail call optimize.
  if (!Info.IsTailCall) {
    LLVM_DEBUG(
        dbgs()
        << "Call is not eligible for TCO, failed target-independent checks.\n");
    return false;
  }

  if (any_of(CallerF.args(),
             [](const Argument &A) { return A.hasByValAttr(); })) {
    LLVM_DEBUG(dbgs() << "Cannot tail call from callers with byval\n");
    return false;
  }

  if (!areCalleeArgsTailCallable(Info, MF, InArgs, OutArgs)) {
    LLVM_DEBUG(dbgs() << "Callee's arguments are not tail callable.\n");
    return false;
  }

  LLVM_DEBUG(dbgs() << "Call is eligible for TCO.\n");
  return true;
}

bool AIECallLowering::lowerTailCall(MachineIRBuilder &MIRBuilder,
                                    CallLoweringInfo &Info,
                                    SmallVectorImpl<ArgInfo> &InArgs,
                                    SmallVectorImpl<ArgInfo> &OutArgs) const {

  MachineFunction &MF = MIRBuilder.getMF();
  MachineRegisterInfo &MRI = MF.getRegInfo();
  const AIEBaseTargetLowering &TLI = *getTLI<AIEBaseTargetLowering>();

  CCAssignFn *AssignFnFixed = TLI.CCAssignFnForCall(/*IsVarArg=*/false);
  CCAssignFn *AssignFnVa = TLI.CCAssignFnForCall(/*IsVarArg=*/true);

  // Pre-determine the assignments for the return type, they will affect
  // the parameter assignments.
  ArgAssignments InAA(MF, InArgs);
  if (!Info.OrigRet.Ty->isVoidTy()) {
    CCAssignFn *RetAssignFn = TLI.CCAssignFnForReturn();
    AIEValueAssigner Assigner(/*IsIncoming=*/true, RetAssignFn);
    if (!determineAndLegalizeAssignments(InAA, Assigner))
      return false;
  }

  // The registers/slots used by the result type cannot be re-used for args.
  ArgAssignments OutAA(MF, OutArgs);
  OutAA.reserveRegisters(InAA.getAssignedRegisters());
  OutAA.reserveStackSize(InAA.getAssignedStackSize());

  const TargetSubtargetInfo &Subtarget = MF.getSubtarget();
  auto &TII = *static_cast<const AIEBaseInstrInfo *>(Subtarget.getInstrInfo());
  MachineInstrBuilder CallSeqStart;
  CallSeqStart = MIRBuilder.buildInstr(TII.getCallFrameSetupOpcode());

  unsigned Opc =
      TII.getCallOpcode(MF, Info.Callee.isReg(), true /*isTailCall*/);
  auto MIB = MIRBuilder.buildInstrNoInsert(Opc);
  MIB.add(Info.Callee);

  AIEValueAssigner Assigner(/*IsIncoming=*/false, AssignFnFixed, AssignFnVa);
  AIEOutgoingValueHandler Handler(MIRBuilder, MRI, MIB,
                                  /*IsTailCall*/ true /*, FPDiff*/);
  if (!determineAndLegalizeAssignments(OutAA, Assigner) ||
      !handleAssignments(OutAA, Handler, MIRBuilder))
    return false;

  // Tell the call which registers are clobbered.
  SmallVector<Register, 8> CCRegs(InAA.getAssignedRegisters());
  CCRegs.append(OutAA.getAssignedRegisters());
  const uint32_t *Mask = determineCallPreservedMask(MF, Info, CCRegs);
  MIB.addRegMask(Mask);

  // we need to adjust the stack. We'll do the call sequence start and end here.
  CallSeqStart.addImm(0).addImm(0);
  // End the call sequence *before* emitting the call. Normally, we would
  // tidy the frame up after the call. However, here, we've laid out the
  // parameters so that when SP is reset, they will be in the correct
  // location.
  MIRBuilder.buildInstr(TII.getCallFrameDestroyOpcode()).addImm(0).addImm(0);

  MIRBuilder.insertInstr(MIB);

  const auto *TRI = Subtarget.getRegisterInfo();
  if (Info.Callee.isReg())
    constrainOperandRegClass(MF, *TRI, MRI, *Subtarget.getInstrInfo(),
                             *Subtarget.getRegBankInfo(), *MIB, MIB->getDesc(),
                             Info.Callee, 0);

  MF.getFrameInfo().setHasTailCall();
  Info.LoweredTailCall = true;
  return true;
}

bool AIECallLowering::lowerCall(MachineIRBuilder &MIRBuilder,
                                CallLoweringInfo &Info) const {

  MachineFunction &MF = MIRBuilder.getMF();
  const Function &F = MF.getFunction();
  MachineRegisterInfo &MRI = MF.getRegInfo();
  const AIEBaseTargetLowering &TLI = *getTLI<AIEBaseTargetLowering>();
  const DataLayout &DL = F.getParent()->getDataLayout();

  SmallVector<ArgInfo, 8> OutArgs;
  for (auto &OrigArg : Info.OrigArgs) {
    if (isNotSplitType(OrigArg.Ty)) {
      OutArgs.push_back(OrigArg);
      continue;
    }
    splitToValueTypes(OrigArg, OutArgs, DL, Info.CallConv);
  }

  SmallVector<ArgInfo, 8> InArgs;
  if (!Info.OrigRet.Ty->isVoidTy()) {
    if (isNotSplitType(Info.OrigRet.Ty)) {
      InArgs.push_back(Info.OrigRet);
    } else
      splitToValueTypes(Info.OrigRet, InArgs, DL, Info.CallConv);
  }

  // If we can lower as a tail call, do that instead.
  bool CanTailCallOpt =
      isEligibleForTailCallOptimization(MIRBuilder, Info, InArgs, OutArgs) &&
      TailCallOpt;

  // We must emit a tail call if we have musttail.
  if (Info.IsMustTailCall) {
    LLVM_DEBUG(dbgs() << "Must-tail calls not supported yet.\n");
    Info.IsTailCall = false;
    Info.LoweredTailCall = false;
    return false;
  }

  Info.IsTailCall = CanTailCallOpt;
  if (CanTailCallOpt) {
    if (lowerTailCall(MIRBuilder, Info, InArgs, OutArgs))
      return true;
    LLVM_DEBUG(
        dbgs() << "Tail call optimization failed, falling back to normal "
                  "call.\n");
  }

  // Pre-determine the assignments for the return type, they will affect
  // the parameter assignments.
  ArgAssignments InAA(MF, InArgs);
  if (!Info.OrigRet.Ty->isVoidTy()) {
    CCAssignFn *RetAssignFn = TLI.CCAssignFnForReturn();
    AIEValueAssigner Assigner(/*IsIncoming=*/true, RetAssignFn);
    if (!determineAndLegalizeAssignments(InAA, Assigner))
      return false;
  }

  const TargetSubtargetInfo &Subtarget = MF.getSubtarget();
  auto &TII = *static_cast<const AIEBaseInstrInfo *>(Subtarget.getInstrInfo());
  MachineInstrBuilder CallSeqStart =
      MIRBuilder.buildInstr(TII.getCallFrameSetupOpcode());

  // Create a temporarily-floating call instruction so we can add the implicit
  // uses of arg registers.
  unsigned Opc = TII.getCallOpcode(MF, Info.Callee.isReg(), false);
  auto MIB = MIRBuilder.buildInstrNoInsert(Opc);
  MIB.add(Info.Callee);

  // The registers/slots used by the result type cannot be re-used for args.
  ArgAssignments OutAA(MF, OutArgs);
  OutAA.reserveRegisters(InAA.getAssignedRegisters());
  OutAA.reserveStackSize(InAA.getAssignedStackSize());

  CCAssignFn *AssignFnFixed = TLI.CCAssignFnForCall(/*IsVarArg=*/false);
  CCAssignFn *AssignFnVa = TLI.CCAssignFnForCall(/*IsVarArg=*/true);
  AIEValueAssigner Assigner(/*IsIncoming=*/false, AssignFnFixed, AssignFnVa);
  AIEOutgoingValueHandler Handler(MIRBuilder, MRI, MIB);
  if (!determineAndLegalizeAssignments(OutAA, Assigner) ||
      !handleAssignments(OutAA, Handler, MIRBuilder))
    return false;

  SmallVector<Register, 8> CCRegs(InAA.getAssignedRegisters());
  CCRegs.append(OutAA.getAssignedRegisters());
  const uint32_t *Mask = determineCallPreservedMask(MF, Info, CCRegs);
  MIB.addRegMask(Mask);
  MIRBuilder.insertInstr(MIB);

  const auto *TRI = Subtarget.getRegisterInfo();
  if (Info.Callee.isReg())
    constrainOperandRegClass(MF, *TRI, MRI, *Subtarget.getInstrInfo(),
                             *Subtarget.getRegBankInfo(), *MIB, MIB->getDesc(),
                             Info.Callee, 0);

  if (!Info.OrigRet.Ty->isVoidTy()) {
    // Re-use the assignments determined in InAA.
    CallReturnHandler Handler(MIRBuilder, MRI, MIB);
    if (!handleAssignments(InAA, Handler, MIRBuilder))
      return false;
  }

  CallSeqStart.addImm(Assigner.StackSize).addImm(0);
  MIRBuilder.buildInstr(TII.getCallFrameDestroyOpcode())
      .addImm(Assigner.StackSize)
      .addImm(0);

  return true;
}
