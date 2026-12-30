//===-- AIE4ISelLowering.cpp - AIE4 IR Lowering Interface ---*- C++ -*-===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2025-2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//
//
// This file defines the AIE4-specific interfaces used to lower IR to MIR.
//
//===----------------------------------------------------------------------===//

#include "AIE4ISelLowering.h"
#include "AIE4RegisterInfo.h"
#include "AIEBaseSubtarget.h"
#include "AIEMachineFunctionInfo.h"
#include "MCTargetDesc/aie4/AIE4MCTargetDesc.h"
#include "llvm/IR/IntrinsicsAIE4.h"
#include "llvm/IR/RuntimeLibcalls.h"

using namespace llvm;

#define DEBUG_TYPE "aie-lower"

// Shared with AIE2PISelLowering.cpp
extern cl::opt<bool> VecCCLibcalls;

AIE4TargetLowering::AIE4TargetLowering(const TargetMachine &TM,
                                       const AIEBaseSubtarget &STI)
    : AIEBaseTargetLowering(TM, STI) {

  if (VecCCLibcalls) {
    setLibcallImplCallingConv(getLibcallImpl(RTLIB::SINTTOFP_I32_F32),
                              CallingConv::AIE_PreserveAll_Vec);
    setLibcallImplCallingConv(getLibcallImpl(RTLIB::SINTTOFP_I32_F64),
                              CallingConv::AIE_PreserveAll_Vec);
    setLibcallImplCallingConv(getLibcallImpl(RTLIB::SINTTOFP_I64_F32),
                              CallingConv::AIE_PreserveAll_Vec);
    setLibcallImplCallingConv(getLibcallImpl(RTLIB::SINTTOFP_I64_F64),
                              CallingConv::AIE_PreserveAll_Vec);
    setLibcallImplCallingConv(getLibcallImpl(RTLIB::UINTTOFP_I32_F32),
                              CallingConv::AIE_PreserveAll_Vec);
    setLibcallImplCallingConv(getLibcallImpl(RTLIB::UINTTOFP_I32_F64),
                              CallingConv::AIE_PreserveAll_Vec);
    setLibcallImplCallingConv(getLibcallImpl(RTLIB::UINTTOFP_I64_F32),
                              CallingConv::AIE_PreserveAll_Vec);
    setLibcallImplCallingConv(getLibcallImpl(RTLIB::UINTTOFP_I64_F64),
                              CallingConv::AIE_PreserveAll_Vec);
    setLibcallImplCallingConv(getLibcallImpl(RTLIB::SDIV_I32),
                              CallingConv::AIE_PreserveAll_Vec);
    setLibcallImplCallingConv(getLibcallImpl(RTLIB::SDIV_I64),
                              CallingConv::AIE_PreserveAll_Vec);
    setLibcallImplCallingConv(getLibcallImpl(RTLIB::UDIV_I32),
                              CallingConv::AIE_PreserveAll_Vec);
    setLibcallImplCallingConv(getLibcallImpl(RTLIB::UDIV_I64),
                              CallingConv::AIE_PreserveAll_Vec);
    setLibcallImplCallingConv(getLibcallImpl(RTLIB::SREM_I32),
                              CallingConv::AIE_PreserveAll_Vec);
    setLibcallImplCallingConv(getLibcallImpl(RTLIB::SREM_I64),
                              CallingConv::AIE_PreserveAll_Vec);
    setLibcallImplCallingConv(getLibcallImpl(RTLIB::UREM_I32),
                              CallingConv::AIE_PreserveAll_Vec);
    setLibcallImplCallingConv(getLibcallImpl(RTLIB::UREM_I64),
                              CallingConv::AIE_PreserveAll_Vec);
  }

  const TargetRegisterInfo *TRI = Subtarget.getRegisterInfo();

  // We already define in .td which types are legal for each register class.
  // Let's re-use the information.
  for (unsigned i = 0; i != MVT::VALUETYPE_SIZE; ++i) {
    MVT Ty = MVT::SimpleValueType(i);
    // As a base rule, a type will be legal if there is a register class which
    // can natively hold it. Note that the class selected below does not matter
    // for a GlobalISel flow, since the selection is RegisterBank-based.
    const auto *RCIt =
        find_if(TRI->regclasses(), [Ty, TRI](const TargetRegisterClass *RC) {
          return TRI->isTypeLegalForClass(*RC, Ty);
        });
    // Add 128-bit RegClass as unavailable regclass for the 128-bit value type
    // as this RegClass is not supported natively
    if (RCIt != TRI->regclass_end() && !Ty.is128BitVector()) {
      addRegisterClass(Ty, *RCIt);
    }
  }
  // Functions must be aligned on 32 byte boundaries.
  setMinFunctionAlignment(Align(32));
  setPrefFunctionAlignment(Align(32));

  computeRegisterProperties(STI.getRegisterInfo());
  setStackPointerRegisterToSaveRestore(AIE4::sp);
}

// Helper to check if a type is an MX type that should be passed
// directly in MX registers without splitting.
static bool isMXType(EVT VT) {
  if (!VT.isSimple())
    return false;
  switch (VT.getSimpleVT().SimpleTy) {
  case MVT::i288:  // MXI_W (v32mxint8_ebs8)
  case MVT::i576:  // MXI_X (v64mxint8_ebs8)
  case MVT::i1152: // MXI_Y
  case MVT::i264:  // MXF_W
  case MVT::i528:  // MXF_X
  case MVT::i1056: // MXF_Y
    return true;
  default:
    return false;
  }
}

MVT AIE4TargetLowering::getRegisterTypeForCallingConvAssignment(
    LLVMContext &Context, CallingConv::ID CC, EVT VT) const {
  // 128-bit vectors are passed in 256-bit W registers
  if (VT.isSimple() && VT.is128BitVector())
    return getRegisterType(VT.getSimpleVT());

  // MX types are passed directly in their respective MX registers
  if (isMXType(VT))
    return VT.getSimpleVT();

  return AIEBaseTargetLowering::getRegisterTypeForCallingConvAssignment(Context,
                                                                        CC, VT);
}

MVT AIE4TargetLowering::getRegisterTypeForCallingConv(LLVMContext &Context,
                                                      CallingConv::ID CC,
                                                      EVT VT) const {
  // 128-bits registers aren't considered legal because AIE4 only has vector
  // ops for 256+ bits vectors. However, for ABI compatibility reasons, we still
  // want to keep those vectors as is, because they are passed differently
  // compared to 256-bits vectors.
  if (VT.isSimple() && VT.is128BitVector())
    return VT.getSimpleVT();

  // MX types are passed directly in their respective MX registers
  if (isMXType(VT))
    return VT.getSimpleVT();

  return AIEBaseTargetLowering::getRegisterTypeForCallingConv(Context, CC, VT);
}

unsigned AIE4TargetLowering::getNumRegistersForCallingConv(LLVMContext &Context,
                                                           CallingConv::ID CC,
                                                           EVT VT) const {
  // MX types use a single register each
  if (isMXType(VT))
    return 1;

  return AIEBaseTargetLowering::getNumRegistersForCallingConv(Context, CC, VT);
}

TargetLoweringBase::LegalizeTypeAction
AIE4TargetLowering::getPreferredVectorAction(MVT VT) const {
  if (VT.is128BitVector())
    return TypeWidenVector;

  if (VT.isFixedLengthVector() && VT.getScalarSizeInBits() >= 8 &&
      VT.getFixedSizeInBits() < 32)
    return TypeWidenVector;

  return TargetLoweringBase::getPreferredVectorAction(VT);
}

bool AIE4TargetLowering::getTgtMemIntrinsic(IntrinsicInfo &Info,
                                            const CallBase &I,
                                            MachineFunction &MF,
                                            unsigned Intrinsic) const {
  switch (Intrinsic) {
  case Intrinsic::aie4_fifo_st_push_512:
  case Intrinsic::aie4_fifo_st_push_1024:
  case Intrinsic::aie4_fifo_st_push_FP6_192:
  case Intrinsic::aie4_fifo_st_push_FP6_384:
  case Intrinsic::aie4_fifo_st_push_MXINT8_288:
  case Intrinsic::aie4_fifo_st_push_MXINT8_576:
  case Intrinsic::aie4_fifo_st_flush:
  case Intrinsic::aie4_fifo_st_flush_1d:
  case Intrinsic::aie4_fifo_st_flush_2d:
  case Intrinsic::aie4_fifo_st_flush_3d:
  case Intrinsic::aie4_fifo_st_flush_conv:
  case Intrinsic::aie4_fifo_st_flush_1d_conv:
  case Intrinsic::aie4_fifo_st_flush_2d_conv:
  case Intrinsic::aie4_fifo_st_flush_3d_conv:
    // The HW does a 512/1024-bit store at somewhere between addr and addr-128
    // depending on the FIFO availability.
    // A conservative access range would be [addr-128, addr+64)
    // To be safe, we prefer "unknown-size".
    Info.memVT = MVT::Other;
    Info.ptrVal = I.getArgOperand(0);
    Info.align = Align(4); // Can we somehow recover the original alignment?
    Info.flags = MachineMemOperand::MOStore;
    return true;

  case Intrinsic::aie4_fifo_ld_fill:
  case Intrinsic::aie4_fifo_ld_fillx:
  case Intrinsic::aie4_fifo_ld_popx:
  case Intrinsic::aie4_fifo_ld_popx_1d:
  case Intrinsic::aie4_fifo_ld_popx_2d:
  case Intrinsic::aie4_fifo_ld_popx_3d:
  case Intrinsic::aie4_fifo_ld_pop_512_unaligned:
  case Intrinsic::aie4_fifo_ld_pop_1d_512_unaligned:
  case Intrinsic::aie4_fifo_ld_pop_2d_512_unaligned:
  case Intrinsic::aie4_fifo_ld_pop_3d_512_unaligned:
  case Intrinsic::aie4_fifo_ld_pop_1024_unaligned:
  case Intrinsic::aie4_fifo_ld_pop_1d_1024_unaligned:
  case Intrinsic::aie4_fifo_ld_pop_2d_1024_unaligned:
  case Intrinsic::aie4_fifo_ld_pop_3d_1024_unaligned:
  case Intrinsic::aie4_fifo_ld_pop_MXINT8_1152:
  case Intrinsic::aie4_fifo_ld_pop_1d_MXINT8_1152:
  case Intrinsic::aie4_fifo_ld_pop_2d_MXINT8_1152:
  case Intrinsic::aie4_fifo_ld_pop_3d_MXINT8_1152:
  case Intrinsic::aie4_fifo_ld_pop_MXINT8_EBS8_1152:
  case Intrinsic::aie4_fifo_ld_pop_1d_MXINT8_EBS8_1152:
  case Intrinsic::aie4_fifo_ld_pop_2d_MXINT8_EBS8_1152:
  case Intrinsic::aie4_fifo_ld_pop_3d_MXINT8_EBS8_1152:
  case Intrinsic::aie4_fifo_ld_pop_MXFP8_1056:
  case Intrinsic::aie4_fifo_ld_pop_1d_MXFP8_1056:
  case Intrinsic::aie4_fifo_ld_pop_2d_MXFP8_1056:
  case Intrinsic::aie4_fifo_ld_pop_3d_MXFP8_1056:
  case Intrinsic::aie4_fifo_ld_pop_MXFP6_800:
  case Intrinsic::aie4_fifo_ld_pop_1d_MXFP6_800:
  case Intrinsic::aie4_fifo_ld_pop_2d_MXFP6_800:
  case Intrinsic::aie4_fifo_ld_pop_3d_MXFP6_800:
  case Intrinsic::aie4_fifo_ld_pop_MXFP4_544:
  case Intrinsic::aie4_fifo_ld_pop_1d_MXFP4_544:
  case Intrinsic::aie4_fifo_ld_pop_2d_MXFP4_544:
  case Intrinsic::aie4_fifo_ld_pop_3d_MXFP4_544:
    // The HW loads from an address near addr that depends on the FIFO
    // availability and the input alignment. For the 512/1024-bit pops, the
    // load is somewhere between addr-63 and addr+128, so a conservative access
    // range would be [addr-64, addr+192). The MX pops load blocks of other
    // sizes. To be safe, we prefer "unknown-size" for all of them.
    Info.memVT = MVT::Other;
    Info.ptrVal = I.getArgOperand(0);
    Info.align = Align(1); // Can we somehow recover the original alignment?
    Info.flags = MachineMemOperand::MOLoad;
    return true;

  // Pointer-coupled locks are not memory accesses; the ptr arg only tags which
  // buffer the lock orders against (see mayLockOrderWithMemOp). MONone would
  // match that semantics, but IRTranslator builds the MMO via
  // MachineMemOperand(..., Flags, LLT), which asserts isLoad() || isStore().
  // MOLoad here is GISel plumbing only — ACQ/REL still have no mayLoad, and
  // hasAnnotativeMemOperands() tells MachineVerifier the MMO is annotative.
  case Intrinsic::aie4_acquire_ptr:
  case Intrinsic::aie4_acquire_cond_ptr:
  case Intrinsic::aie4_release_ptr:
  case Intrinsic::aie4_release_cond_ptr:
    Info.ptrVal = I.getArgOperand(0);
    Info.memVT = MVT::Other;
    Info.flags = MachineMemOperand::MOLoad;
    return true;

  // A stream read pops the FIFO, so it is modelled as a load and a store to
  // keep reads ordered. Without an MMO it would become a scheduling barrier
  // against all data memory accesses.
  case Intrinsic::aie4_get_ss:
  case Intrinsic::aie4_get_ss_weight:
  case Intrinsic::aie4_get_ss_activation:
  case Intrinsic::aie4_getl_wss:
  // The MX stream FIFO pops have no pointer operand: they pop the FIFO from
  // the stream, hence they are ordered like the stream reads above.
  case Intrinsic::aie4_fifo_ld_pop_ss_MXINT8_1152:
  case Intrinsic::aie4_fifo_ld_pop_ss_MXINT8_EBS8_1152:
  case Intrinsic::aie4_fifo_ld_pop_ss_MXFP8_1056:
  case Intrinsic::aie4_fifo_ld_pop_ss_MXFP6_800:
  case Intrinsic::aie4_fifo_ld_pop_ss_MXFP4_544:
    Info.ptrVal = MF.getInfo<AIEMachineFunctionInfo>()->getStream();
    Info.memVT = MVT::Other;
    Info.flags = MachineMemOperand::MOLoad | MachineMemOperand::MOStore;
    return true;

  default:
    return false;
  }
}

std::pair<unsigned, const TargetRegisterClass *>
AIE4TargetLowering::getRegForInlineAsmConstraint(const TargetRegisterInfo *TRI,
                                                 StringRef Constraint,
                                                 MVT VT) const {
  if (Constraint == "r")
    return std::make_pair(0U, &AIE4::eRRegClass);
  return TargetLowering::getRegForInlineAsmConstraint(TRI, Constraint, VT);
}
