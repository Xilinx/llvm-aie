//===- AIE4InstrInfo.cpp AIE4 Instruction Information -*------- C++ -*-===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2025-2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//
//
// This file contains the AIE4 implementation of the TargetInstrInfo
// class.
//
//===----------------------------------------------------------------------===//

#include "AIE4InstrInfo.h"
#include "AIE4RegisterInfo.h"
#include "AIE4Subtarget.h"
#include "AIE4TargetMachine.h"
#include "AIEBaseInstrInfo.h"
#include "AIEHazardRecognizer.h"
#include "AIEMachineFunctionInfo.h"
#include "AIEMachineScheduler.h"
#include "MCTargetDesc/AIEMCFormats.h"
#include "MCTargetDesc/aie4/AIE4MCTargetDesc.h"
#include "llvm/ADT/STLExtras.h"
#include "llvm/CodeGen/GlobalISel/GenericMachineInstrs.h"
#include "llvm/CodeGen/MachineFrameInfo.h"
#include "llvm/CodeGen/MachineFunctionPass.h"
#include "llvm/CodeGen/MachineInstr.h"
#include "llvm/CodeGen/MachineInstrBuilder.h"
#include "llvm/CodeGen/MachineMemOperand.h"
#include "llvm/CodeGen/MachineRegisterInfo.h"
#include "llvm/CodeGen/MachineScheduler.h"
#include "llvm/CodeGen/Register.h"
#include "llvm/IR/IntrinsicsAIE4.h"
#include "llvm/Support/Debug.h"
#include "llvm/Support/ErrorHandling.h"
#include <optional>

#define DEBUG_TYPE "aie-codegen"

using namespace llvm;

// Option to control PC-relative vs absolute branch addressing.
extern cl::opt<bool> EnableAIE4PCRelativeBranches;
// Option to control PC-relative vs pointer-register jnzd loop branches.
extern cl::opt<bool> EnableAIE4PCRelJNZD;

#define GET_COPY_MATERIALIZATION_IMPL
#include "AIE4GenCopyMaterialization.inc"

#define GET_INSTRINFO_CTOR_DTOR
#include "AIE4GenInstrInfo.inc"

#include "AIE4GenMemoryCycles.inc"
#include "AIE4GenSplitInstrTables.inc"
#include "AIE4GenVarInstructionItin.inc"

namespace {
const AIE4MCFormats AIE4Formats;
} // namespace

AIE4InstrInfo::AIE4InstrInfo(const TargetSubtargetInfo &STI)
    : AIE4GenInstrInfo(STI, RegInfo, AIE4::ADJCALLSTACKUP,
                       AIE4::ADJCALLSTACKDOWN),
      RegInfo(STI.getHwMode()) {
  FormatInterface = &AIE4Formats;
  FuncUnitWrapper::setFormatInterface(FormatInterface);
}

unsigned AIE4InstrInfo::getReturnOpcode() const { return AIE4::PseudoRET; }

unsigned AIE4InstrInfo::getAddrIntrinsic2D() const {
  return Intrinsic::aie4_add_2d;
}

unsigned AIE4InstrInfo::getAddrIntrinsic3D() const {
  return Intrinsic::aie4_add_3d;
}

unsigned AIE4InstrInfo::getIdOnlyLockIntrinsic(unsigned PtrID) const {
  switch (PtrID) {
  case Intrinsic::aie4_acquire_ptr:
    return Intrinsic::aie4_acquire;
  case Intrinsic::aie4_acquire_cond_ptr:
    return Intrinsic::aie4_acquire_cond;
  case Intrinsic::aie4_release_ptr:
    return Intrinsic::aie4_release;
  case Intrinsic::aie4_release_cond_ptr:
    return Intrinsic::aie4_release_cond;
  default:
    return Intrinsic::not_intrinsic;
  }
}

unsigned AIE4InstrInfo::getPtrAdd2DOpcode() const {
  return AIE4::PADD_2D_pseudo;
}

unsigned AIE4InstrInfo::getPtrAdd3DOpcode() const {
  return AIE4::PADD_3D_pseudo;
}

unsigned AIE4InstrInfo::getMvSclMultiSlotPseudoOpcode() const {
  return AIE4::MOVX_mvx_cr_imm;
}

bool AIE4InstrInfo::isSetCtrlReg(const MachineInstr &MI) const {
  const auto *GI = dyn_cast<GIntrinsic>(&MI);
  return GI && GI->is(Intrinsic::aie4_set_ctrl_reg);
}

bool AIE4InstrInfo::isGetCtrlReg(const MachineInstr &MI) const {
  const auto *GI = dyn_cast<GIntrinsic>(&MI);
  return GI && GI->is(Intrinsic::aie4_get_ctrl_reg);
}

bool AIE4InstrInfo::accessesStatusReg(const MachineInstr &MI) const {
  const auto *GI = dyn_cast<GIntrinsic>(&MI);
  return GI && (GI->is(Intrinsic::aie4_set_status_reg) ||
                GI->is(Intrinsic::aie4_get_status_reg));
}

unsigned AIE4InstrInfo::getSetStatusRegisterOpcode() const {
  return AIE4::MOV_alu_mv_mv_mv_sc_cg;
}

SmallVector<unsigned, 2>
AIE4InstrInfo::getMovesImmToCtrlReg(MCRegister CtrlReg) const {
  // MOVX leaves the M slot free, but has a 5-bit immediate. The 8-bit immediate
  // of MOV is as wide as the widest control register; MOV does not write the
  // sign registers.
  if (AIE4::mSCmRegClass.contains(CtrlReg))
    return {AIE4::MOVX_mvx_cr_imm, AIE4::MOV_alu_mv_mv_mv_sc_cg};
  return {AIE4::MOVX_mvx_cr_imm};
}

std::optional<int64_t> AIE4InstrInfo::getMoveImmOperand(unsigned Opcode,
                                                        int64_t Imm) const {
  switch (Opcode) {
  case AIE4::MOVX_mvx_cr_imm:
    // The operand holds the bits of the immediate, unsigned.
    if (isInt<5>(Imm))
      return Imm & 0x1f;
    return std::nullopt;
  case AIE4::MOV_alu_mv_mv_mv_sc_cg:
    if (isInt<8>(Imm))
      return Imm;
    return std::nullopt;
  default:
    llvm_unreachable("Unexpected move of an immediate");
  }
}

unsigned AIE4InstrInfo::getOpCode(MachineInstr &I) const {
  const MachineRegisterInfo &MRI = I.getMF()->getRegInfo();
  unsigned IntrinsicID = cast<GIntrinsic>(I).getIntrinsicID();
  switch (IntrinsicID) {
  case Intrinsic::aie4_get_tlast:
  case Intrinsic::aie4_get_ss_conflict:
  case Intrinsic::aie4_get_ss_tkeep:
    return AIE4::MOV_lda_mv_SSstatus_to_r;
  case Intrinsic::aie4_set_tlast:
  case Intrinsic::aie4_set_ss_conflict:
  case Intrinsic::aie4_set_ss_tkeep:
    return AIE4::MOV_lda_mv_r_to_SSstatus;
  // vsrs
  case Intrinsic::aie4_I256_v16_acc32_srs:
  case Intrinsic::aie4_I256_v8_acc64_srs:
    return AIE4::VSRS_2x_mv_w_srs_x_srsSign0;
  case Intrinsic::aie4_I512_v32_acc32_srs:
  case Intrinsic::aie4_I512_v16_acc64_srs:
    return AIE4::VSRS_2x_mv_x_srs_y_srsSign0;
  case Intrinsic::aie4_I1024_v32_acc64_srs:
  case Intrinsic::aie4_I1024_v64_acc32_srs:
    return AIE4::VSRS_2x_mv_y_srs_dm_mDM_imm_srsSign0;
  case Intrinsic::aie4_I512_v64_acc32_srs:
  case Intrinsic::aie4_I512_v32_acc64_srs:
    return AIE4::VSRS_4x_mv_x_srs_dm_mDM_imm_srsSign0;
  case Intrinsic::aie4_I256_v32_acc32_srs:
  case Intrinsic::aie4_I256_v16_acc64_srs:
    return AIE4::VSRS_4x_mv_w_srs_y_srsSign0;
  case Intrinsic::aie4_I128_v32_acc32_srs:
  case Intrinsic::aie4_I128_v16_acc64_srs:
    return AIE4::VSRS_8x_mv_w_srs_y_div8_srsSign0;
  case Intrinsic::aie4_I256_v64_acc32_srs:
  case Intrinsic::aie4_I256_v32_acc64_srs:
    return AIE4::VSRS_8x_mv_w_srs_dm_div8_mDM_imm_srsSign0;
  // float to int
  // v32float -> vNintM conversions
  case Intrinsic::aie4_v32float_to_v32int32:
    return AIE4::VCONV_i32_fp32_mv_fp32_to_int32_srsSign0;
  case Intrinsic::aie4_v32float_to_v32int16:
    return AIE4::VCONV_i16_fp32_mv_fp32_to_int16_srsSign0;
  case Intrinsic::aie4_v32float_to_v32int8:
    return AIE4::VCONV_i8_fp32_srsSign0;
  case Intrinsic::aie4_v32float_to_v32int4:
    return AIE4::VCONV_i4_fp32_srsSign0;
  // v16float -> vNintM conversions
  case Intrinsic::aie4_v16float_to_v16int32:
    return AIE4::VCONV_i32_fp32_mv_fp32_to_int32_X_srsSign0;
  case Intrinsic::aie4_v16float_to_v16int16:
    return AIE4::VCONV_i16_fp32_mv_fp32_to_int16_X_srsSign0;
  // v64float16 -> vNintM conversions
  case Intrinsic::aie4_v64float16_to_v64int16:
    return AIE4::VCONV_i16_fp16_mv_fp16_to_int16_srsSign0;
  case Intrinsic::aie4_v64float16_to_v64int8:
    return AIE4::VCONV_i8_fp16_srsSign0;
  case Intrinsic::aie4_v64float16_to_v64int4:
    return AIE4::VCONV_i4_fp16_srsSign0;
  // v32float16 -> vNintM conversions
  case Intrinsic::aie4_v32float16_to_v32int16:
    return AIE4::VCONV_i16_fp16_mv_fp16_to_int16_X_srsSign0;
  // v64bfloat16 -> vNintM conversions
  case Intrinsic::aie4_v64bfloat16_to_v64int16:
    return AIE4::VCONV_i16_bf16_mv_bf16_to_int16_srsSign0;
  case Intrinsic::aie4_v64bfloat16_to_v64int8:
    return AIE4::VCONV_i8_bf16_srsSign0;
  case Intrinsic::aie4_v64bfloat16_to_v64int4:
    return AIE4::VCONV_i4_bf16_srsSign0;
  // v32bfloat16 -> vNintM conversions
  case Intrinsic::aie4_v32bfloat16_to_v32int16:
    return AIE4::VCONV_i16_bf16_mv_bf16_to_int16_X_srsSign0;
  // vups
  case Intrinsic::aie4_acc32_v16_I256_ups:
  case Intrinsic::aie4_acc64_v8_I256_ups:
    return AIE4::VUPS_2x_mv_ups_w2b_upsSign0;
  case Intrinsic::aie4_acc32_v32_I256_ups:
  case Intrinsic::aie4_acc64_v16_I256_ups:
    return AIE4::VUPS_4x_mv_ups_w2c_upsSign0;
  case Intrinsic::aie4_acc32_v32_I512_ups:
  case Intrinsic::aie4_acc64_v16_I512_ups:
    return AIE4::VUPS_2x_mv_ups_x2c_upsSign0;
  case Intrinsic::aie4_acc32_v64_I512_ups:
  case Intrinsic::aie4_acc64_v32_I512_ups:
    return AIE4::VUPS_4x_mv_ups_x2d_mDM_imm_upsSign0;
  case Intrinsic::aie4_acc32_v64_I1024_ups:
  case Intrinsic::aie4_acc64_v32_I1024_ups:
    return AIE4::VUPS_2x_mv_ups_y2d_mDM_imm_upsSign0;
  // Pack/Unpack
  case Intrinsic::aie4_pack_I512_I8_I16:
  case Intrinsic::aie4_pack_I512_I4_I8:
  case Intrinsic::aie4_pack_I1024_I8_I16:
  case Intrinsic::aie4_pack_I1024_I4_I8:
  case Intrinsic::aie4_unpack_I512_I16_I8:
  case Intrinsic::aie4_unpack_I512_I8_I4:
  case Intrinsic::aie4_unpack_I512_I4_I2:
  case Intrinsic::aie4_unpack_I1024_I16_I8:
  case Intrinsic::aie4_unpack_I1024_I8_I4:
  case Intrinsic::aie4_unpack_I1024_I4_I2:
  case Intrinsic::aie4_unpack_I1024_I4_I1:
  case Intrinsic::aie4_unpack_I1024_I8_I2:
  case Intrinsic::aie4_unpack_I1024_I8_I1: {
    Register SignReg = I.getOperand(3).getReg();
    auto Sign = getIConstantVRegValWithLookThrough(SignReg, MRI);
    bool isSigned = Sign && Sign->Value.getZExtValue();

    switch (IntrinsicID) {
    case Intrinsic::aie4_pack_I512_I8_I16:
    case Intrinsic::aie4_pack_I512_I4_I8:
      return isSigned ? AIE4::VPACK_mv_pack_w_packSign1
                      : AIE4::VPACK_mv_pack_w_packSign0;
    case Intrinsic::aie4_pack_I1024_I8_I16:
    case Intrinsic::aie4_pack_I1024_I4_I8:
      return isSigned ? AIE4::VPACK_mv_pack_x_packSign1
                      : AIE4::VPACK_mv_pack_x_packSign0;
    case Intrinsic::aie4_unpack_I512_I16_I8:
    case Intrinsic::aie4_unpack_I512_I8_I4:
    case Intrinsic::aie4_unpack_I512_I4_I2:
      return isSigned ? AIE4::VUNPACK_2x_ldb_or1_mv_unpack_w_unpackSign1
                      : AIE4::VUNPACK_2x_ldb_or1_mv_unpack_w_unpackSign0;
    case Intrinsic::aie4_unpack_I1024_I16_I8:
    case Intrinsic::aie4_unpack_I1024_I8_I4:
    case Intrinsic::aie4_unpack_I1024_I4_I2:
      return isSigned ? AIE4::VUNPACK_2x_ldb_or1_mv_unpack_x_unpackSign1
                      : AIE4::VUNPACK_2x_ldb_or1_mv_unpack_x_unpackSign0;
    case Intrinsic::aie4_unpack_I1024_I4_I1:
    case Intrinsic::aie4_unpack_I1024_I8_I2:
      return isSigned ? AIE4::VUNPACK_4x_mv_unpack_4x_unpackSign1
                      : AIE4::VUNPACK_4x_mv_unpack_4x_unpackSign0;
    case Intrinsic::aie4_unpack_I1024_I8_I1:
      return isSigned ? AIE4::VUNPACK_8x_mv_unpack_8x_unpackSign1
                      : AIE4::VUNPACK_8x_mv_unpack_8x_unpackSign0;
    default:
      llvm_unreachable("Unexpected pack/unpack intrinsic");
    }
  }
  case Intrinsic::aie4_scd_read_vec:
    return AIE4::VMOV_alu_mv_alu;
  case Intrinsic::aie4_mcd_write_vec:
    return AIE4::VMOV_st_mv_mcd_x;
  case Intrinsic::aie4_put_ms:
    return AIE4::MOV_st_mMStream_tlast_reg;
  case Intrinsic::aie4_put_ms_v8:
    return AIE4::VMOV_st_mv_vec256b2ms_mMStream_tlast_reg;
  case Intrinsic::aie4_put_ms_v16:
    return AIE4::VMOV_st_mv_vec2ms_mMStream_tlast_reg;
  // FIFO store intrinsics
  case Intrinsic::aie4_fifo_st_push_512:
    return AIE4::VST_PUSH_512;
  case Intrinsic::aie4_fifo_st_push_1024:
    return AIE4::VST_PUSH_1024;
  case Intrinsic::aie4_fifo_st_push_FP6_192:
    return AIE4::VST_PUSH_192_CONV_fp6_fp32;
  case Intrinsic::aie4_fifo_st_push_FP6_384:
    return AIE4::
        VST_PUSH_384_CONV_fp6_fp32_dmy_sts_fifo_conv_fp6x_normal_push_mDM_imm;
  case Intrinsic::aie4_fifo_st_flush:
  case Intrinsic::aie4_fifo_st_flush_conv:
    return AIE4::VST_FLUSH_normal_flush;
  case Intrinsic::aie4_fifo_st_flush_1d:
  case Intrinsic::aie4_fifo_st_flush_1d_conv:
    return AIE4::VST_FLUSH_fifo_1d_flush;
  case Intrinsic::aie4_fifo_st_flush_2d:
  case Intrinsic::aie4_fifo_st_flush_2d_conv:
    return AIE4::VST_FLUSH_2D;
  case Intrinsic::aie4_fifo_st_flush_3d:
  case Intrinsic::aie4_fifo_st_flush_3d_conv:
    return AIE4::VST_FLUSH_3D;
  case Intrinsic::aie4_fifo_ld_pop_ss_32:
    return AIE4::VLDA_POP_dmy_lda_fifo_r;
  case Intrinsic::aie4_fifo_ld_pop_ss_512:
    return AIE4::VLDA_POP_dmy_lda_fifo_x_normal_ss_pop;
  case Intrinsic::aie4_fifo_ld_pop_ss_1024:
    return AIE4::VLDA_POP_dmy_lda_fifo_y_normal_ss_pop;
  case Intrinsic::aie4_fifo_fill_ss:
    return AIE4::VLDA_FILL_normal_fill_ss;
  case Intrinsic::aie4_fifo_ld_pop_ss_unpack_4x:
    return AIE4::VLDB_POP_UNPACK_4x_dmy_ldb_fifo_unpack_4x_unpackSign0;
  case Intrinsic::aie4_fifo_ld_pop_ss_unpack_8x:
    return AIE4::VLDB_POP_UNPACK_8x_dmy_ldb_fifo_unpack_8x_unpackSign0;
  default:
    llvm_unreachable("Unexpected Intrinsic ID");
  }
}
Register AIE4InstrInfo::getUPSModeControlRegister() const {
  return AIE4::crUPSMode;
}
Register AIE4InstrInfo::getUPSSignControlRegister() const {
  return AIE4::upsSign0;
}

Register AIE4InstrInfo::getVaddSignControlRegister() const {
  return AIE4::vaddSign0;
}

static constexpr MCPhysReg AIE4IndexRegs[] = {
    AIE4::idx0, AIE4::idx1, AIE4::idx2, AIE4::idx3,
    AIE4::idx4, AIE4::idx5, AIE4::idx6, AIE4::idx7,
};

ArrayRef<MCPhysReg> AIE4InstrInfo::getIndexRegisters() const {
  return AIE4IndexRegs;
}

static constexpr MCPhysReg AIE4AccMatrixRegs[] = {
    AIE4::dma,
    AIE4::dmb,
};

ArrayRef<MCPhysReg> AIE4InstrInfo::getAccumulatorMatrixRegisters() const {
  return AIE4AccMatrixRegs;
}

SmallVector<AIE::IndexRegEffect, 2>
AIE4InstrInfo::classifyIndexRegEffects(const MachineInstr &MI) const {
  using E = AIE::IndexRegEffect;

  switch (MI.getOpcode()) {
  case AIE4::MOVS_mv_idx_cg_s:
  case AIE4::MOVX_mv_idx_cg_x:
  case AIE4::MOV_alu_mv_mv_mv_idx_cg:
  case AIE4::MOV_IDX_imm5_pseudo:
    return {E::setConstant(MI.getOperand(0).getReg().asMCReg(),
                           MI.getOperand(1).getImm())};

  case AIE4::ADD_add_idx:
  case AIE4::ADDM:
    return {E::addImm(MI.getOperand(0).getReg().asMCReg(),
                      MI.getOperand(1).getReg().asMCReg(),
                      MI.getOperand(2).getImm())};

  case AIE4::MOV_alu_mv_mv_mv_idx:
    return {E::addImm(MI.getOperand(0).getReg().asMCReg(),
                      MI.getOperand(1).getReg().asMCReg(), 0)};

  case AIE4::MOV_alu_mv_mv_mv_idx_r:
    return {E::setUnknown(MI.getOperand(0).getReg().asMCReg())};

  default:
    break;
  }

  // Collect all post-increments (tied def/use on index registers).
  SmallVector<E, 2> Results;
  ArrayRef<MCPhysReg> IndexRegs = getIndexRegisters();
  for (unsigned I = 0, End = MI.getNumOperands(); I < End; ++I) {
    const MachineOperand &MO = MI.getOperand(I);
    if (!MO.isReg() || !MO.isDef())
      continue;
    Register Reg = MO.getReg();
    if (!Reg.isPhysical() || !llvm::is_contained(IndexRegs, Reg.asMCReg()))
      continue;
    unsigned TiedIdx;
    if (MI.isRegTiedToUseOperand(I, &TiedIdx))
      Results.push_back(E::addImm(Reg.asMCReg(), Reg.asMCReg(), 1));
  }

  return Results;
}

/// Return structural {pre-use, post-def} operand indices per autoinc channel.
SmallVector<AutoIncIdxOperandIndices, 2>
AIE4InstrInfo::getAutoIncIdxPrePostPairs(const MachineInstr &MI) const {
  unsigned Opcode = MI.getOpcode();
  unsigned N = MI.getNumExplicitDefs();

  switch (Opcode) {
  // numDefs=2, uses: base, idxSrc
  case AIE4::G_AIE_AUTOINC_INDEXED_LOAD:
    return {{3, 1}};
  case AIE4::G_AIE_AUTOINC_INDEXED_STORE:
    return {{3, 0}};
  case AIE4::G_AIE_AUTOINC_INDEXED_STAGING_LOAD:
    return {{3, 0}};
  case AIE4::G_AIE_AUTOINC_INDEXED_STAGING_SS_LOAD:
    return {{3, 0}};
  // numDefs=1, uses: intrin, val, idxSrc
  case AIE4::G_AIE_INSERT_STAGING_AUTOINC:
    return {{3, 0}};
  // numDefs=2, uses: matSrc, idxSrc
  case AIE4::G_AIE_EXTRACT_MATRIX_AUTOINC:
    return {{3, 1}};
  // numDefs=2, uses: base, offset, idxSrc
  case AIE4::G_AIE_AUTOINC_INDEXED_OFFSET_LOAD:
    return {{4, 1}};
  case AIE4::G_AIE_AUTOINC_INDEXED_OFFSET_STORE:
    return {{4, 0}};
  case AIE4::G_AIE_AUTOINC_INDEXED_STAGING_OFFSET_LOAD:
    return {{4, 0}};
  // numDefs=2, uses: matSrc, insertVal, idxSrc
  case AIE4::G_AIE_INSERT_MATRIX_AUTOINC:
    return {{4, 1}};
  // numDefs=3, uses: base, modifier, idxSrc
  case AIE4::G_AIE_AUTOINC_INDEXED_POSTINC_LOAD:
    return {{5, 2}};
  case AIE4::G_AIE_AUTOINC_INDEXED_POSTINC_STORE:
    return {{5, 1}};
  // numDefs=2, uses: intrin/val, base, modifier, idxSrc
  case AIE4::G_AIE_AUTOINC_INDEXED_STAGING_POSTINC_LOAD:
    return {{5, 0}};
  // 2D variants have extra counter operands
  case AIE4::G_AIE_AUTOINC_INDEXED_POSTINC_2D_LOAD:
    return {{9, 3}};
  case AIE4::G_AIE_AUTOINC_INDEXED_POSTINC_2D_STORE:
    return {{9, 2}};
  case AIE4::G_AIE_AUTOINC_INDEXED_STAGING_POSTINC_2D_LOAD:
    return {{9, 0}};
  case AIE4::G_AIE_AUTOINC_INDEXED_POSTINC_3D_LOAD:
    return {{13, 4}};
  case AIE4::G_AIE_AUTOINC_INDEXED_POSTINC_3D_STORE:
    return {{13, 3}};
  case AIE4::G_AIE_AUTOINC_INDEXED_STAGING_POSTINC_3D_LOAD:
    return {{13, 0}};
  // numDefs=4 (idxDst, ptrDst, fifoDst, posDst) plus one counter def per extra
  // addressing dimension, uses: intrin, ptrSrc, fifoSrc, posSrc
  // [, addressing operands], idxSrc
  case AIE4::G_AIE_MX_AUTOINC_INDEXED_STAGING_FIFO_LOAD:
    return {{8, 0}};
  case AIE4::G_AIE_MX_AUTOINC_INDEXED_STAGING_FIFO_POSTINC_LOAD:
    return {{9, 0}};
  case AIE4::G_AIE_MX_AUTOINC_INDEXED_STAGING_FIFO_POSTINC_2D_LOAD:
    return {{13, 0}};
  case AIE4::G_AIE_MX_AUTOINC_INDEXED_STAGING_FIFO_POSTINC_3D_LOAD:
    return {{17, 0}};
  case AIE4::G_AIE_MX_AUTOINC_INDEXED_STAGING_FIFO_SS_LOAD:
    return {{8, 0}};
  // SRC-only autoinc: pre at N+2, post def at 0.
  case AIE4::G_AIE_INTRINSIC_SRC_AUTOINC:
  case AIE4::G_AIE_INTRINSIC_W_SIDE_EFFECTS_SRC_AUTOINC:
    return {{N + 2, 0}};
  // DST-only autoinc: pre at N+2, post def at 1.
  case AIE4::G_AIE_INTRINSIC_DST_AUTOINC:
  case AIE4::G_AIE_INTRINSIC_W_SIDE_EFFECTS_DST_AUTOINC:
    return {{N + 2, 1}};
  // DST autoinc + SRC indexed: dst pre at N+2, post def at 1.
  case AIE4::G_AIE_INTRINSIC_DST_AUTOINC_SRC_INDEXED:
  case AIE4::G_AIE_INTRINSIC_W_SIDE_EFFECTS_DST_AUTOINC_SRC_INDEXED:
    return {{N + 2, 1}};
  // DST indexed + SRC autoinc: src pre at N+4, post def at 1.
  case AIE4::G_AIE_INTRINSIC_DST_INDEXED_SRC_AUTOINC:
  case AIE4::G_AIE_INTRINSIC_W_SIDE_EFFECTS_DST_INDEXED_SRC_AUTOINC:
    return {{N + 4, 1}};
  // Dual autoinc: dst pre at N+2/def 1, src pre at N+4/def 2.
  case AIE4::G_AIE_INTRINSIC_DST_SRC_AUTOINC:
  case AIE4::G_AIE_INTRINSIC_W_SIDE_EFFECTS_DST_SRC_AUTOINC:
    return {{{N + 2, 1}, {N + 4, 2}}};
  default:
    return {};
  }
}

SmallVector<unsigned, 4>
AIE4InstrInfo::getIndexOperandIndices(const MachineInstr &MI) const {
  return getAIE4IdxOperandIndices(MI);
}

/// Report which index channels of \p MI can still be turned into
/// auto-incrementing ones. The operand indices here must stay in sync with
/// getAutoIncIdxPrePostPairs above and with the layouts documented in
/// AIEInstrGISel.td: a fold keeps the use list untouched and only inserts one
/// extra def, so \c IdxUseIdx is read off the indexed form while
/// \c PostIncDefIdx is the def position in the autoinc form.
SmallVector<IndexedAutoIncChannel, 2>
AIE4InstrInfo::getIndexedAutoIncChannels(const MachineInstr &MI) const {
  unsigned N = MI.getNumExplicitDefs();

  switch (MI.getOpcode()) {
  // Indexed matrix loads/stores. Defs grow by one idxDst placed after the
  // value/pointer/counter defs the indexed form already has.
  case AIE4::G_AIE_INDEXED_LOAD:
    return {{2, AIE4::G_AIE_AUTOINC_INDEXED_LOAD, 1}};
  case AIE4::G_AIE_INDEXED_OFFSET_LOAD:
    return {{3, AIE4::G_AIE_AUTOINC_INDEXED_OFFSET_LOAD, 1}};
  case AIE4::G_AIE_INDEXED_POSTINC_LOAD:
    return {{4, AIE4::G_AIE_AUTOINC_INDEXED_POSTINC_LOAD, 2}};
  case AIE4::G_AIE_INDEXED_POSTINC_2D_LOAD:
    return {{8, AIE4::G_AIE_AUTOINC_INDEXED_POSTINC_2D_LOAD, 3}};
  case AIE4::G_AIE_INDEXED_POSTINC_3D_LOAD:
    return {{12, AIE4::G_AIE_AUTOINC_INDEXED_POSTINC_3D_LOAD, 4}};
  case AIE4::G_AIE_INDEXED_STORE:
    return {{2, AIE4::G_AIE_AUTOINC_INDEXED_STORE, 0}};
  case AIE4::G_AIE_INDEXED_OFFSET_STORE:
    return {{3, AIE4::G_AIE_AUTOINC_INDEXED_OFFSET_STORE, 0}};
  case AIE4::G_AIE_INDEXED_POSTINC_STORE:
    return {{4, AIE4::G_AIE_AUTOINC_INDEXED_POSTINC_STORE, 1}};
  case AIE4::G_AIE_INDEXED_POSTINC_2D_STORE:
    return {{8, AIE4::G_AIE_AUTOINC_INDEXED_POSTINC_2D_STORE, 2}};
  case AIE4::G_AIE_INDEXED_POSTINC_3D_STORE:
    return {{12, AIE4::G_AIE_AUTOINC_INDEXED_POSTINC_3D_STORE, 3}};
  // Matrix insert/extract: idxDst follows the matrix/value def.
  case AIE4::G_AIE_INSERT_MATRIX_INDEXED:
    return {{3, AIE4::G_AIE_INSERT_MATRIX_AUTOINC, 1}};
  case AIE4::G_AIE_EXTRACT_MATRIX_INDEXED:
    return {{2, AIE4::G_AIE_EXTRACT_MATRIX_AUTOINC, 1}};
  // Staging forms always lead with idxDst.
  case AIE4::G_AIE_INSERT_STAGING_INDEXED:
    return {{2, AIE4::G_AIE_INSERT_STAGING_AUTOINC, 0}};
  case AIE4::G_AIE_INDEXED_STAGING_LOAD:
    return {{2, AIE4::G_AIE_AUTOINC_INDEXED_STAGING_LOAD, 0}};
  case AIE4::G_AIE_INDEXED_STAGING_SS_LOAD:
    return {{2, AIE4::G_AIE_AUTOINC_INDEXED_STAGING_SS_LOAD, 0}};
  case AIE4::G_AIE_INDEXED_STAGING_OFFSET_LOAD:
    return {{3, AIE4::G_AIE_AUTOINC_INDEXED_STAGING_OFFSET_LOAD, 0}};
  case AIE4::G_AIE_INDEXED_STAGING_POSTINC_LOAD:
    return {{4, AIE4::G_AIE_AUTOINC_INDEXED_STAGING_POSTINC_LOAD, 0}};
  case AIE4::G_AIE_INDEXED_STAGING_POSTINC_2D_LOAD:
    return {{8, AIE4::G_AIE_AUTOINC_INDEXED_STAGING_POSTINC_2D_LOAD, 0}};
  case AIE4::G_AIE_INDEXED_STAGING_POSTINC_3D_LOAD:
    return {{12, AIE4::G_AIE_AUTOINC_INDEXED_STAGING_POSTINC_3D_LOAD, 0}};
  case AIE4::G_AIE_MX_INDEXED_STAGING_FIFO_LOAD:
    return {{7, AIE4::G_AIE_MX_AUTOINC_INDEXED_STAGING_FIFO_LOAD, 0}};
  case AIE4::G_AIE_MX_INDEXED_STAGING_FIFO_POSTINC_LOAD:
    return {{8, AIE4::G_AIE_MX_AUTOINC_INDEXED_STAGING_FIFO_POSTINC_LOAD, 0}};
  case AIE4::G_AIE_MX_INDEXED_STAGING_FIFO_POSTINC_2D_LOAD:
    return {
        {12, AIE4::G_AIE_MX_AUTOINC_INDEXED_STAGING_FIFO_POSTINC_2D_LOAD, 0}};
  case AIE4::G_AIE_MX_INDEXED_STAGING_FIFO_POSTINC_3D_LOAD:
    return {
        {16, AIE4::G_AIE_MX_AUTOINC_INDEXED_STAGING_FIFO_POSTINC_3D_LOAD, 0}};
  case AIE4::G_AIE_MX_INDEXED_STAGING_FIFO_SS_LOAD:
    return {{7, AIE4::G_AIE_MX_AUTOINC_INDEXED_STAGING_FIFO_SS_LOAD, 0}};
  // Single-index intrinsics. SRC autoinc puts the postinc index first, DST
  // autoinc puts it after the main result.
  case AIE4::G_AIE_INTRINSIC_SRC_INDEXED:
    return {{N + 2, AIE4::G_AIE_INTRINSIC_SRC_AUTOINC, 0}};
  case AIE4::G_AIE_INTRINSIC_W_SIDE_EFFECTS_SRC_INDEXED:
    return {{N + 2, AIE4::G_AIE_INTRINSIC_W_SIDE_EFFECTS_SRC_AUTOINC, 0}};
  case AIE4::G_AIE_INTRINSIC_DST_INDEXED:
    return {{N + 2, AIE4::G_AIE_INTRINSIC_DST_AUTOINC, 1}};
  case AIE4::G_AIE_INTRINSIC_W_SIDE_EFFECTS_DST_INDEXED:
    return {{N + 2, AIE4::G_AIE_INTRINSIC_W_SIDE_EFFECTS_DST_AUTOINC, 1}};
  // Dual-index intrinsics. Either side can be promoted independently; the
  // other side keeps its indexed behaviour until it is folded in turn.
  case AIE4::G_AIE_INTRINSIC_DST_SRC_INDEXED:
    return {{{N + 2, AIE4::G_AIE_INTRINSIC_DST_AUTOINC_SRC_INDEXED, 1},
             {N + 4, AIE4::G_AIE_INTRINSIC_DST_INDEXED_SRC_AUTOINC, 1}}};
  case AIE4::G_AIE_INTRINSIC_W_SIDE_EFFECTS_DST_SRC_INDEXED:
    return {
        {{N + 2, AIE4::G_AIE_INTRINSIC_W_SIDE_EFFECTS_DST_AUTOINC_SRC_INDEXED,
          1},
         {N + 4, AIE4::G_AIE_INTRINSIC_W_SIDE_EFFECTS_DST_INDEXED_SRC_AUTOINC,
          1}}};
  case AIE4::G_AIE_INTRINSIC_DST_AUTOINC_SRC_INDEXED:
    return {{N + 4, AIE4::G_AIE_INTRINSIC_DST_SRC_AUTOINC, 2}};
  case AIE4::G_AIE_INTRINSIC_W_SIDE_EFFECTS_DST_AUTOINC_SRC_INDEXED:
    return {{N + 4, AIE4::G_AIE_INTRINSIC_W_SIDE_EFFECTS_DST_SRC_AUTOINC, 2}};
  case AIE4::G_AIE_INTRINSIC_DST_INDEXED_SRC_AUTOINC:
    return {{N + 2, AIE4::G_AIE_INTRINSIC_DST_SRC_AUTOINC, 1}};
  case AIE4::G_AIE_INTRINSIC_W_SIDE_EFFECTS_DST_INDEXED_SRC_AUTOINC:
    return {{N + 2, AIE4::G_AIE_INTRINSIC_W_SIDE_EFFECTS_DST_SRC_AUTOINC, 1}};
  default:
    return {};
  }
}

unsigned AIE4InstrInfo::getExtractCallingConvArgOpcode() const {
  return AIE4::G_AIE_EXTRACT_CC_ARG;
}

// Implement CopyToReg/CopyFromReg
void AIE4InstrInfo::copyPhysReg(MachineBasicBlock &MBB,
                                MachineBasicBlock::iterator MBBI,
                                const DebugLoc &DL, Register DstReg,
                                Register SrcReg, bool KillSrc,
                                bool RenamableDest, bool RenamableSrc) const {
  if (AIE4::ACC32768RegClass.contains(SrcReg) &&
      AIE4::ACC32768RegClass.contains(DstReg)) {
    // ACC32768 = one of cmal/cmah/cmbl/cmbh (a 32 768-bit CM bank). No
    // native bank-to-bank move exists, so expand into 32 ACC1024 lane
    // copies using the per-bank eCM{0,1}{L,H} aliases.
    auto LaneClass = [](MCRegister R) -> const TargetRegisterClass & {
      switch (R) {
      case AIE4::cmal:
        return AIE4::eCM0LRegClass;
      case AIE4::cmah:
        return AIE4::eCM0HRegClass;
      case AIE4::cmbl:
        return AIE4::eCM1LRegClass;
      case AIE4::cmbh:
        return AIE4::eCM1HRegClass;
      default:
        llvm_unreachable(
            "ACC32768 register must be one of cmal/cmah/cmbl/cmbh");
      }
    };
    const TargetRegisterClass &SrcRC = LaneClass(SrcReg);
    const TargetRegisterClass &DstRC = LaneClass(DstReg);
    assert(SrcRC.getNumRegs() == 32 && DstRC.getNumRegs() == 32 &&
           "Expected 32 ACC1024 lanes per ACC32768 bank");
    for (unsigned I = 0, E = SrcRC.getNumRegs(); I < E; ++I)
      copyPhysReg(MBB, MBBI, DL, DstRC.getRegister(I), SrcRC.getRegister(I),
                  KillSrc);
  } else if (AIE4::ACC65536RegClass.contains(SrcReg) &&
             AIE4::ACC65536RegClass.contains(DstReg)) {
    // Expand the COPY into 32 ACC2048-level copies.
    auto EltClass = [](MCRegister R) -> const TargetRegisterClass & {
      assert((R == AIE4::dma || R == AIE4::dmb) &&
             "ACC65536 only contains dma and dmb");
      return R == AIE4::dma ? AIE4::eDM0RegClass : AIE4::eDM1RegClass;
    };
    const TargetRegisterClass &SrcRC = EltClass(SrcReg);
    const TargetRegisterClass &DstRC = EltClass(DstReg);
    assert(SrcRC.getNumRegs() == 32 && DstRC.getNumRegs() == 32 &&
           "Expected 32 ACC2048 aliases per ACC65536 register");
    for (unsigned I = 0, E = SrcRC.getNumRegs(); I < E; ++I)
      copyPhysReg(MBB, MBBI, DL, DstRC.getRegister(I), SrcRC.getRegister(I),
                  KillSrc);
  } else if (AIE4::ePSRFLdFRegClass.contains(SrcReg) &&
             AIE4::ePSRFLdFRegClass.contains(DstReg)) {
    // There is no move between srFifo*_wd registers. Bounce sub_srwd through
    // the destination's sub_avail, which the table recipe overwrites next.
    // The lane may be undefined; the implicit use of the composite keeps the
    // read legal in that case.
    if (SrcReg != DstReg) {
      const TargetRegisterInfo &TRI =
          *MBB.getParent()->getSubtarget().getRegisterInfo();
      const Register Tmp = TRI.getSubReg(DstReg, AIE4::sub_avail);
      BuildMI(MBB, MBBI, DL, get(AIE4::MOV_alu_mv_mv_mv_r_sc), Tmp)
          .addReg(TRI.getSubReg(SrcReg, AIE4::sub_srwd))
          .addReg(SrcReg, RegState::Implicit);
      BuildMI(MBB, MBBI, DL, get(AIE4::MOV_alu_mv_mv_mv_sc_r),
              TRI.getSubReg(DstReg, AIE4::sub_srwd))
          .addReg(Tmp, RegState::Kill);
    }
    AIEBaseInstrInfo::copyPhysReg(MBB, MBBI, DL, DstReg, SrcReg, KillSrc,
                                  RenamableDest, RenamableSrc);
  } else {
    AIEBaseInstrInfo::copyPhysReg(MBB, MBBI, DL, DstReg, SrcReg, KillSrc,
                                  RenamableDest, RenamableSrc);
  }
}

static const TargetRegisterClass *
constrainRegClass(MachineRegisterInfo &MRI, const TargetRegisterClass *RC,
                  unsigned Reg) {
  if (RC == nullptr || Register::isPhysicalRegister(Reg))
    return RC;

  if (auto *NewRC = MRI.constrainRegClass(Reg, &AIE4::eP_as_32BitRegClass))
    return NewRC;
  if (auto *NewRC = MRI.constrainRegClass(Reg, &AIE4::eM_as_32BitRegClass))
    return NewRC;
  if (auto *NewRC = MRI.constrainRegClass(Reg, &AIE4::eDC_as_32BitRegClass))
    return NewRC;
  if (auto *NewRC = MRI.constrainRegClass(Reg, &AIE4::eDJ_as_32BitRegClass))
    return NewRC;
  if (auto *NewRC = MRI.constrainRegClass(Reg, &AIE4::eDN_as_32BitRegClass))
    return NewRC;
  return RC;
}

Register AIE4InstrInfo::isLoadFromStackSlot(const MachineInstr &MI,
                                            int &FrameIndex) const {
  switch (MI.getOpcode()) {
  default:
    return 0;
  case AIE4::LDA_R_SPILL:
  case AIE4::VLDA_128_dmv_lda_w_spill:
  case AIE4::VLDA_W_SPILL:
  case AIE4::VLDA_X_SPILL:
  case AIE4::VLDA_DM_SPILL:
  case AIE4::LDA_L_SPILL:
  case AIE4::VLDA_Y_SPILL:
  case AIE4::VLDA_CM_SPILL:
  case AIE4::LDA_D_SPILL:
  case AIE4::LDA_DS_SPILL:
  case AIE4::VLDA_ACC65536_SPILL:
  case AIE4::VLDA_ACC32768_SPILL:
  case AIE4::VLDA_1024_COMPOSED_REG_SPILL:
  case AIE4::VLDA_MXI_Y_SPILL:
  case AIE4::VLDA_MXI_X_SPILL:
  case AIE4::VLDA_MXI_W_SPILL:
    break;
  }

  if (MI.getOperand(1).isFI()) {
    FrameIndex = MI.getOperand(1).getIndex();
    return MI.getOperand(0).getReg();
  }

  return 0;
}

Register AIE4InstrInfo::isStoreToStackSlot(const MachineInstr &MI,
                                           int &FrameIndex) const {
  switch (MI.getOpcode()) {
  default:
    return 0;
  case AIE4::ST_R_SPILL:
  case AIE4::VST_128_spill:
  case AIE4::VST_W_SPILL:
  case AIE4::VST_X_SPILL:
  case AIE4::ST_D_SPILL:
  case AIE4::ST_DS_SPILL:
  case AIE4::VST_CM_SPILL:
  case AIE4::VST_DM_SPILL:
  case AIE4::ST_L_SPILL:
  case AIE4::VST_Y_SPILL:
  case AIE4::VST_ACC65536_SPILL:
  case AIE4::VST_ACC32768_SPILL:
  case AIE4::VST_1024_COMPOSED_REG_SPILL:
  case AIE4::VST_MXI_Y_SPILL:
  case AIE4::VST_MXI_X_SPILL:
  case AIE4::VST_MXI_W_SPILL:
    break;
  }

  if (MI.getOperand(1).isFI()) {
    FrameIndex = MI.getOperand(1).getIndex();
    return MI.getOperand(0).getReg();
  }

  return 0;
}

AIEBaseInstrInfo::AIERegOffsetSpillInstrInfo
AIE4InstrInfo::getRegOffsetSpillInstrInfoFromImmOffset(
    const unsigned Opcode) const {
  switch (Opcode) {
  case AIE4::ST_dms_sts_scalar_spill:
    return {AIE4::ST_dms_sts_scalar_st_idx, AIE4::MOVXM_lng_cg,
            &AIE4::eDJ_as_32BitRegClass};
  case AIE4::LDA_dms_lda_scalar_spill:
    return {AIE4::LDA_dms_lda_scalar_ld_idx, AIE4::MOVXM_lng_cg,
            &AIE4::eDJ_as_32BitRegClass};
  case AIE4::ST_dml_sts_scalar_spill:
    return {AIE4::ST_dml_sts_scalar_st_idx, AIE4::MOVXM_lng_cg,
            &AIE4::eDJ_as_32BitRegClass};
  case AIE4::LDA_dml_lda_scalar_L_spill:
    return {AIE4::LDA_dml_lda_scalar_L_ld_idx, AIE4::MOVXM_lng_cg,
            &AIE4::eDJ_as_32BitRegClass};
  case AIE4::VST_dmw_sts_w_spill:
    return {AIE4::VST_dmw_sts_w_st_idx, AIE4::MOVXM_lng_cg,
            &AIE4::eDJ_as_32BitRegClass};
  case AIE4::VLDA_dmw_lda_w_spill:
    return {AIE4::VLDA_dmw_lda_w_ld_idx, AIE4::MOVXM_lng_cg,
            &AIE4::eDJ_as_32BitRegClass};
  case AIE4::VST_dmx_sts_x_spill:
    return {AIE4::VST_dmx_sts_x_st_idx, AIE4::MOVXM_lng_cg,
            &AIE4::eDJ_as_32BitRegClass};
  case AIE4::VLDA_dmx_lda_x_spill:
    return {AIE4::VLDA_dmx_lda_x_ld_idx, AIE4::MOVXM_lng_cg,
            &AIE4::eDJ_as_32BitRegClass};
  case AIE4::VST_dmy_sts_y_spill:
    return {AIE4::VST_dmy_sts_y_st_idx, AIE4::MOVXM_lng_cg,
            &AIE4::eDJ_as_32BitRegClass};
  case AIE4::VLDA_dmy_lda_y_spill:
    return {AIE4::VLDA_dmy_lda_y_ld_idx, AIE4::MOVXM_lng_cg,
            &AIE4::eDJ_as_32BitRegClass};
  case AIE4::VST_dmy_sts_cm_spill_mCM_imm:
    return {AIE4::VST_dmy_sts_cm_st_idx_mCM_imm, AIE4::MOVXM_lng_cg,
            &AIE4::eDJ_as_32BitRegClass};
  case AIE4::VLDA_dmy_lda_cm_spill_mCM_imm:
    return {AIE4::VLDA_dmy_lda_cm_ld_idx_mCM_imm, AIE4::MOVXM_lng_cg,
            &AIE4::eDJ_as_32BitRegClass};
  default:
    llvm_unreachable("Offset register spill instruction info un-implemented");
  }
}

SmallVector<AIEBaseInstrInfo::AIEPseudoExpandInfo, 4>
AIE4InstrInfo::getSpillPseudoExpandInfo(const TargetRegisterInfo &TRI,
                                        MachineInstr &MI) const {
  if (!MI.isPseudo())
    return {};
  return getSpillPseudoExpandInfoByOpcode(MI.getOpcode());
}

SmallVector<AIEBaseInstrInfo::AIEPseudoExpandInfo, 4>
AIE4InstrInfo::getSpillPseudoExpandInfoByOpcode(unsigned Opcode) const {
  switch (Opcode) {
  case AIE4::LDA_R_SPILL:
    return {{AIE4::LDA_dms_lda_scalar_spill, AIE4::NoSubRegister, 4}};
  case AIE4::ST_R_SPILL:
    return {{AIE4::ST_dms_sts_scalar_spill, AIE4::NoSubRegister, 4}};
  case AIE4::ST_L_SPILL:
    return {{AIE4::ST_dml_sts_scalar_spill, AIE4::NoSubRegister, 8}};
  case AIE4::LDA_L_SPILL:
    return {{AIE4::LDA_dml_lda_scalar_L_spill, AIE4::NoSubRegister, 8}};
  case AIE4::VST_W_SPILL:
    return {{AIE4::VST_dmw_sts_w_spill, AIE4::NoSubRegister, 32}};
  case AIE4::VLDA_W_SPILL:
    return {{AIE4::VLDA_dmw_lda_w_spill, AIE4::NoSubRegister, 32}};
  case AIE4::VST_X_SPILL:
    return {{AIE4::VST_dmx_sts_x_spill, AIE4::NoSubRegister, 64}};
  case AIE4::VLDA_X_SPILL:
    return {{AIE4::VLDA_dmx_lda_x_spill, AIE4::NoSubRegister, 64}};
  case AIE4::VST_Y_SPILL:
    return {{AIE4::VST_dmy_sts_y_spill, AIE4::NoSubRegister, 128}};
  case AIE4::VST_CM_SPILL:
    return {{AIE4::VST_dmy_sts_cm_spill_mCM_imm, AIE4::NoSubRegister, 128}};
  case AIE4::VLDA_CM_SPILL:
    return {{AIE4::VLDA_dmy_lda_cm_spill_mCM_imm, AIE4::NoSubRegister, 128}};
  case AIE4::VLDA_DM_SPILL:
    return {{AIE4::VLDA_CM_SPILL, AIE4::sub_1024_acc_lo},
            {AIE4::VLDA_CM_SPILL, AIE4::sub_1024_acc_hi}};
  case AIE4::VST_DM_SPILL:
    return {{AIE4::VST_CM_SPILL, AIE4::sub_1024_acc_lo},
            {AIE4::VST_CM_SPILL, AIE4::sub_1024_acc_hi}};
  case AIE4::VLDA_Y_SPILL:
    return {{AIE4::VLDA_dmy_lda_y_spill, AIE4::NoSubRegister, 128}};
  case AIE4::LDA_D_SPILL:
    return {{AIE4::LDA_dms_lda_scalar_spill, AIE4::sub_mod},
            {AIE4::LDA_dms_lda_scalar_spill, AIE4::sub_dim_size},
            {AIE4::LDA_dms_lda_scalar_spill, AIE4::sub_dim_stride},
            {AIE4::LDA_dms_lda_scalar_spill, AIE4::sub_dim_count}};
  case AIE4::ST_D_SPILL:
    return {{AIE4::ST_dms_sts_scalar_spill, AIE4::sub_mod},
            {AIE4::ST_dms_sts_scalar_spill, AIE4::sub_dim_size},
            {AIE4::ST_dms_sts_scalar_spill, AIE4::sub_dim_stride},
            {AIE4::ST_dms_sts_scalar_spill, AIE4::sub_dim_count}};
  case AIE4::LDA_DS_SPILL:
    return {
        {AIE4::LDA_dms_lda_scalar_spill, AIE4::sub_mod},
        {AIE4::LDA_dms_lda_scalar_spill, AIE4::sub_dim_size},
        {AIE4::LDA_dms_lda_scalar_spill, AIE4::sub_dim_stride},
        {AIE4::LDA_dms_lda_scalar_spill, AIE4::sub_dim_count},
        {AIE4::LDA_dms_lda_scalar_spill, AIE4::sub_hi_dim_then_sub_mod},
        {AIE4::LDA_dms_lda_scalar_spill, AIE4::sub_hi_dim_then_sub_dim_size},
        {AIE4::LDA_dms_lda_scalar_spill, AIE4::sub_hi_dim_then_sub_dim_stride},
        {AIE4::LDA_dms_lda_scalar_spill, AIE4::sub_hi_dim_then_sub_dim_count}};
  case AIE4::ST_DS_SPILL:
    return {
        {AIE4::ST_dms_sts_scalar_spill, AIE4::sub_mod},
        {AIE4::ST_dms_sts_scalar_spill, AIE4::sub_dim_size},
        {AIE4::ST_dms_sts_scalar_spill, AIE4::sub_dim_stride},
        {AIE4::ST_dms_sts_scalar_spill, AIE4::sub_dim_count},
        {AIE4::ST_dms_sts_scalar_spill, AIE4::sub_hi_dim_then_sub_mod},
        {AIE4::ST_dms_sts_scalar_spill, AIE4::sub_hi_dim_then_sub_dim_size},
        {AIE4::ST_dms_sts_scalar_spill, AIE4::sub_hi_dim_then_sub_dim_stride},
        {AIE4::ST_dms_sts_scalar_spill, AIE4::sub_hi_dim_then_sub_dim_count}};
  case AIE4::VLDA_1024_COMPOSED_REG_SPILL:
  case AIE4::VST_1024_COMPOSED_REG_SPILL:
    // No expansion needed - handled in expandPostRAPseudo() where the
    // pseudo is directly replaced with native 1024-bit load/store instructions.
    return {};
  // The MXI registers are spilled through their sub-register hierarchy:
  // mxi_y (1152 bits) -> 2 x mxi_x (576 bits) -> 4 x mxi_w (288 bits). Only
  // the 288-bit halves have a native spill instruction, whose offset must be a
  // multiple of 64, hence the 64-byte memory size of each leaf spill.
  case AIE4::VLDA_MXI_Y_SPILL:
    return {{AIE4::VLDA_MXI_X_SPILL, AIE4::sub_mxi_y_lo},
            {AIE4::VLDA_MXI_X_SPILL, AIE4::sub_mxi_y_hi}};
  case AIE4::VST_MXI_Y_SPILL:
    return {{AIE4::VST_MXI_X_SPILL, AIE4::sub_mxi_y_lo},
            {AIE4::VST_MXI_X_SPILL, AIE4::sub_mxi_y_hi}};
  case AIE4::VLDA_MXI_X_SPILL:
    return {{AIE4::VLDA_MXI_W_SPILL, AIE4::sub_mxi_x_lo},
            {AIE4::VLDA_MXI_W_SPILL, AIE4::sub_mxi_x_hi}};
  case AIE4::VST_MXI_X_SPILL:
    return {{AIE4::VST_MXI_W_SPILL, AIE4::sub_mxi_x_lo},
            {AIE4::VST_MXI_W_SPILL, AIE4::sub_mxi_x_hi}};
  case AIE4::VLDA_MXI_W_SPILL:
    return {{AIE4::VLDA_dmx_lda_mx_spill, AIE4::NoSubRegister, 64}};
  case AIE4::VST_MXI_W_SPILL:
    return {{AIE4::VST_dmx_sts_mx_spill, AIE4::NoSubRegister, 64}};
  default:
    // TODO: Implement other pseudos. Unreachable is replaced with return of an
    // empty struct to allow testing elimination of frame index. This is
    // equivalent to an unimplemented getSpillPseudoExpandInfo.
    return {};
    // llvm_unreachable("Un-handled spill opcode.");
  }
}

// Spill expansion for the wide accumulator register classes (ACC65536 = dma/dmb
// and ACC32768 = cmal/cmah/cmbl/cmbh). Each is split into its 1024-bit lane
// registers and emitted as a sequence of vst/vlda spill instructions.
void AIE4InstrInfo::expandAccMatrixSpillPseudo(
    MachineInstr &MI, const TargetRegisterInfo &TRI) const {
  // Static tables for DMA and DMB sub-registers
  static const MCRegister DMASubRegs[32] = {
      AIE4::dma0,  AIE4::dma1,  AIE4::dma2,  AIE4::dma3,  AIE4::dma4,
      AIE4::dma5,  AIE4::dma6,  AIE4::dma7,  AIE4::dma8,  AIE4::dma9,
      AIE4::dma10, AIE4::dma11, AIE4::dma12, AIE4::dma13, AIE4::dma14,
      AIE4::dma15, AIE4::dma16, AIE4::dma17, AIE4::dma18, AIE4::dma19,
      AIE4::dma20, AIE4::dma21, AIE4::dma22, AIE4::dma23, AIE4::dma24,
      AIE4::dma25, AIE4::dma26, AIE4::dma27, AIE4::dma28, AIE4::dma29,
      AIE4::dma30, AIE4::dma31};

  static const MCRegister DMBSubRegs[32] = {
      AIE4::dmb0,  AIE4::dmb1,  AIE4::dmb2,  AIE4::dmb3,  AIE4::dmb4,
      AIE4::dmb5,  AIE4::dmb6,  AIE4::dmb7,  AIE4::dmb8,  AIE4::dmb9,
      AIE4::dmb10, AIE4::dmb11, AIE4::dmb12, AIE4::dmb13, AIE4::dmb14,
      AIE4::dmb15, AIE4::dmb16, AIE4::dmb17, AIE4::dmb18, AIE4::dmb19,
      AIE4::dmb20, AIE4::dmb21, AIE4::dmb22, AIE4::dmb23, AIE4::dmb24,
      AIE4::dmb25, AIE4::dmb26, AIE4::dmb27, AIE4::dmb28, AIE4::dmb29,
      AIE4::dmb30, AIE4::dmb31};

  // 1024-bit lane regs for the four ACC32768 banks (cmal/cmah/cmbl/cmbh).
  // ACC32768 has no architectural sub_*_acc_* sub-register chain down to
  // these lanes (cmalN..cmbhN are aliases of the 32K bank reg, not its
  // SubRegIndices), so we enumerate them explicitly.
  static const MCRegister CMALSubRegs[32] = {
      AIE4::cmal0,  AIE4::cmal1,  AIE4::cmal2,  AIE4::cmal3,  AIE4::cmal4,
      AIE4::cmal5,  AIE4::cmal6,  AIE4::cmal7,  AIE4::cmal8,  AIE4::cmal9,
      AIE4::cmal10, AIE4::cmal11, AIE4::cmal12, AIE4::cmal13, AIE4::cmal14,
      AIE4::cmal15, AIE4::cmal16, AIE4::cmal17, AIE4::cmal18, AIE4::cmal19,
      AIE4::cmal20, AIE4::cmal21, AIE4::cmal22, AIE4::cmal23, AIE4::cmal24,
      AIE4::cmal25, AIE4::cmal26, AIE4::cmal27, AIE4::cmal28, AIE4::cmal29,
      AIE4::cmal30, AIE4::cmal31};

  static const MCRegister CMAHSubRegs[32] = {
      AIE4::cmah0,  AIE4::cmah1,  AIE4::cmah2,  AIE4::cmah3,  AIE4::cmah4,
      AIE4::cmah5,  AIE4::cmah6,  AIE4::cmah7,  AIE4::cmah8,  AIE4::cmah9,
      AIE4::cmah10, AIE4::cmah11, AIE4::cmah12, AIE4::cmah13, AIE4::cmah14,
      AIE4::cmah15, AIE4::cmah16, AIE4::cmah17, AIE4::cmah18, AIE4::cmah19,
      AIE4::cmah20, AIE4::cmah21, AIE4::cmah22, AIE4::cmah23, AIE4::cmah24,
      AIE4::cmah25, AIE4::cmah26, AIE4::cmah27, AIE4::cmah28, AIE4::cmah29,
      AIE4::cmah30, AIE4::cmah31};

  static const MCRegister CMBLSubRegs[32] = {
      AIE4::cmbl0,  AIE4::cmbl1,  AIE4::cmbl2,  AIE4::cmbl3,  AIE4::cmbl4,
      AIE4::cmbl5,  AIE4::cmbl6,  AIE4::cmbl7,  AIE4::cmbl8,  AIE4::cmbl9,
      AIE4::cmbl10, AIE4::cmbl11, AIE4::cmbl12, AIE4::cmbl13, AIE4::cmbl14,
      AIE4::cmbl15, AIE4::cmbl16, AIE4::cmbl17, AIE4::cmbl18, AIE4::cmbl19,
      AIE4::cmbl20, AIE4::cmbl21, AIE4::cmbl22, AIE4::cmbl23, AIE4::cmbl24,
      AIE4::cmbl25, AIE4::cmbl26, AIE4::cmbl27, AIE4::cmbl28, AIE4::cmbl29,
      AIE4::cmbl30, AIE4::cmbl31};

  static const MCRegister CMBHSubRegs[32] = {
      AIE4::cmbh0,  AIE4::cmbh1,  AIE4::cmbh2,  AIE4::cmbh3,  AIE4::cmbh4,
      AIE4::cmbh5,  AIE4::cmbh6,  AIE4::cmbh7,  AIE4::cmbh8,  AIE4::cmbh9,
      AIE4::cmbh10, AIE4::cmbh11, AIE4::cmbh12, AIE4::cmbh13, AIE4::cmbh14,
      AIE4::cmbh15, AIE4::cmbh16, AIE4::cmbh17, AIE4::cmbh18, AIE4::cmbh19,
      AIE4::cmbh20, AIE4::cmbh21, AIE4::cmbh22, AIE4::cmbh23, AIE4::cmbh24,
      AIE4::cmbh25, AIE4::cmbh26, AIE4::cmbh27, AIE4::cmbh28, AIE4::cmbh29,
      AIE4::cmbh30, AIE4::cmbh31};

  const MachineOperand &RegOp = MI.getOperand(0);
  Register Reg = RegOp.getReg();

  // Compute register state flags
  const unsigned RegFlags =
      getDefRegState(RegOp.isDef()) | getKillRegState(RegOp.isKill()) |
      getDeadRegState(RegOp.isDead()) | getUndefRegState(RegOp.isUndef());

  int64_t Offset = MI.getOperand(1).getImm();
  auto &MBB = *MI.getParent();
  auto DL = MI.getDebugLoc();
  MachineFunction &MF = *MBB.getParent();

  const unsigned Opc = MI.getOpcode();
  const bool IsACC65536 =
      Opc == AIE4::VST_ACC65536_SPILL || Opc == AIE4::VLDA_ACC65536_SPILL;
  const bool IsACC32768 =
      Opc == AIE4::VST_ACC32768_SPILL || Opc == AIE4::VLDA_ACC32768_SPILL;
  assert((IsACC65536 || IsACC32768) &&
         "Unexpected opcode for accumulator matrix spill expansion");

  const bool IsStore =
      Opc == AIE4::VST_ACC65536_SPILL || Opc == AIE4::VST_ACC32768_SPILL;

  // Each 1024-bit slice spilled by VST/VLDA_dmy_*_cm_spill_mCM_imm is 128 B.
  const unsigned CMRegSize = 128;

  // List of {LaneReg, OffsetFromBase} pairs in ascending offset order so that
  // the on-stack image is contiguous and independent of which physreg bank the
  // allocator picked.
  SmallVector<std::pair<MCRegister, unsigned>, 64> Lanes;

  if (IsACC65536) {
    const bool IsDMA = (Reg == AIE4::dma);
    assert((IsDMA || Reg == AIE4::dmb) &&
           "ACC65536 register must be either dma or dmb");
    const MCRegister *DMSubRegs = IsDMA ? DMASubRegs : DMBSubRegs;
    // 32 dmaN sub-regs × 2 1024-bit slices = 64 × 128 B = 8192 B.
    for (unsigned N = 0; N < 32; ++N) {
      MCRegister DMN = DMSubRegs[N];
      MCRegister Lo = TRI.getSubReg(DMN, AIE4::sub_1024_acc_lo);
      MCRegister Hi = TRI.getSubReg(DMN, AIE4::sub_1024_acc_hi);
      Lanes.emplace_back(Lo, (2 * N + 0) * CMRegSize);
      Lanes.emplace_back(Hi, (2 * N + 1) * CMRegSize);
    }
  } else {
    // ACC32768 = one of cmal/cmah/cmbl/cmbh, directly addressed via 32 ×
    // 1024-bit lane regs (e.g. cmal0..cmal31).
    const MCRegister *LaneRegs = nullptr;
    switch (Reg) {
    case AIE4::cmal:
      LaneRegs = CMALSubRegs;
      break;
    case AIE4::cmah:
      LaneRegs = CMAHSubRegs;
      break;
    case AIE4::cmbl:
      LaneRegs = CMBLSubRegs;
      break;
    case AIE4::cmbh:
      LaneRegs = CMBHSubRegs;
      break;
    default:
      llvm_unreachable("ACC32768 register must be one of cmal/cmah/cmbl/cmbh");
    }
    for (unsigned N = 0; N < 32; ++N)
      Lanes.emplace_back(LaneRegs[N], N * CMRegSize);
  }

  // Create MMO for each per-lane spill, narrowed to the 1024-bit slice.
  auto CreateMMO = [&MF, &MI](int64_t SubOffset, unsigned Size) {
    assert(MI.hasOneMemOperand());
    const MachineMemOperand *MMO = *(MI.memoperands().begin());
    return MF.getMachineMemOperand(MMO, SubOffset, Size);
  };

  for (auto &[LaneReg, RelOffset] : Lanes) {
    const int64_t StackOffset = Offset + RelOffset;
    if (IsStore) {
      BuildMI(MBB, MI, DL, get(AIE4::VST_dmy_sts_cm_spill_mCM_imm))
          .addReg(LaneReg, RegFlags)
          .addImm(StackOffset)
          .addMemOperand(CreateMMO(RelOffset, CMRegSize));
    } else {
      BuildMI(MBB, MI, DL, get(AIE4::VLDA_dmy_lda_cm_spill_mCM_imm))
          .addReg(LaneReg, RegFlags)
          .addImm(StackOffset)
          .addMemOperand(CreateMMO(RelOffset, CMRegSize));
    }
  }

  // Remove the original pseudo instruction
  MI.eraseFromParent();
}

// Store a register to a stack slot.  Used in eliminating FrameIndex
// pseduo-ops.
void AIE4InstrInfo::storeRegToStackSlot(MachineBasicBlock &MBB,
                                        MachineBasicBlock::iterator I,
                                        Register SrcReg, bool IsKill, int FI,
                                        const TargetRegisterClass *RC,
                                        Register VReg,
                                        MachineInstr::MIFlag Flags) const {
  const TargetRegisterInfo *TRI = &getRegisterInfo();
  DebugLoc DL;
  if (I != MBB.end())
    DL = I->getDebugLoc();

  // Provide a store memory operand for a register store, resolving it
  // from other memory refs during scheduler dag generation
  auto CreateMMO = [&MF = *MBB.getParent()](int FI) {
    MachineFrameInfo &MFI = MF.getFrameInfo();
    MachinePointerInfo PtrInfo = MachinePointerInfo::getFixedStack(MF, FI);
    MachineMemOperand *MMO =
        MF.getMachineMemOperand(PtrInfo, MachineMemOperand::MOStore,
                                MFI.getObjectSize(FI), MFI.getObjectAlign(FI));
    return MMO;
  };
  RC = constrainRegClass(MBB.getParent()->getRegInfo(), RC, SrcReg);

  unsigned Opcode;
  LLVM_DEBUG(dbgs() << "Attempting to Store: " << SrcReg << " To " << FI
                    << "\n");

  auto bounceViaRegClass = [&](const TargetRegisterClass *BounceRC) {
    MachineRegisterInfo &MRI = MBB.getParent()->getRegInfo();
    Register TmpReg = MRI.createVirtualRegister(BounceRC);
    BuildMI(MBB, I, DL, get(AIE4::COPY), TmpReg)
        .addReg(SrcReg, getKillRegState(IsKill));
    return storeRegToStackSlot(MBB, I, TmpReg, /*IsKill*/ true, FI, BounceRC,
                               VReg, Flags);
  };

  if (regClassMatches(AIE4::mSclStRegClass, RC, SrcReg)) {
    Opcode = AIE4::ST_R_SPILL;
  } else if (regClassMatches(AIE4::VEC256RegClass, RC, SrcReg)) {
    Opcode = AIE4::VST_W_SPILL;
  } else if (regClassMatches(AIE4::mXaRegClass, RC, SrcReg)) {
    Opcode = AIE4::VST_X_SPILL;
  } else if (regClassMatches(AIE4::eLRegClass, RC, SrcReg)) {
    Opcode = AIE4::ST_L_SPILL;
  } else if (regClassMatches(AIE4::VEC1024RegClass, RC, SrcReg)) {
    Opcode = AIE4::VST_Y_SPILL;
  } else if (regClassMatches(AIE4::ACC1024RegClass, RC, SrcReg)) {
    Opcode = AIE4::VST_CM_SPILL;
  } else if (regClassMatches(AIE4::ACC2048RegClass, RC, SrcReg)) {
    Opcode = AIE4::VST_DM_SPILL;
  } else if (regClassMatches(AIE4::eDRegClass, RC, SrcReg)) {
    Opcode = AIE4::ST_D_SPILL;
  } else if (regClassMatches(AIE4::eDSRegClass, RC, SrcReg)) {
    Opcode = AIE4::ST_DS_SPILL;
  } else if (regClassMatches(AIE4::eSRegClass, RC, SrcReg) ||
             regClassMatches(AIE4::spill_eS_to_eRRegClass, RC, SrcReg)) {
    // Can't spill these directly. Need to bounce through a GPR.
    return bounceViaRegClass(&AIE4::eRRegClass);
  }
  // BM register class bounce via X
  else if (regClassMatches(AIE4::ACC512RegClass, RC, SrcReg)) {
    return bounceViaRegClass(&AIE4::VEC512RegClass);
  }
  // FIFO1024 register class bounce via Y
  else if (regClassMatches(AIE4::FIFO1024RegClass, RC, SrcReg)) {
    return bounceViaRegClass(&AIE4::VEC1024RegClass);
  }
  // FIFO2048 register class bounce via DM (ACC2048)
  else if (regClassMatches(AIE4::FIFO2048RegClass, RC, SrcReg)) {
    return bounceViaRegClass(&AIE4::ACC2048RegClass);
  } else if (regClassMatches(AIE4::eIRegClass, RC, SrcReg) ||
             regClassMatches(AIE4::spill_eI_to_eRRegClass, RC, SrcReg)) {
    return bounceViaRegClass(&AIE4::eRRegClass);
  } else if (regClassMatches(AIE4::ACC65536RegClass, RC, SrcReg)) {
    Opcode = AIE4::VST_ACC65536_SPILL;
  } else if (regClassMatches(AIE4::ACC32768RegClass, RC, SrcReg)) {
    Opcode = AIE4::VST_ACC32768_SPILL;
  } else if (regClassMatches(AIE4::spill_vec1024_to_compositeRegClass, RC,
                             SrcReg)) {
    Opcode = AIE4::VST_1024_COMPOSED_REG_SPILL;
  } else if (regClassMatches(AIE4::ePSRFLdFRegClass, RC, SrcReg)) {
    MachineRegisterInfo &MRI = MBB.getParent()->getRegInfo();
    Register LoTmp = MRI.createVirtualRegister(&AIE4::VEC1024RegClass);
    Register HiTmp = MRI.createVirtualRegister(&AIE4::VEC1024RegClass);
    // sub_srwd is only read when the pseudo is expanded, through WdTmp. The
    // implicit use of the full composite keeps that lane live up to here
    // without reading it on its own, as it is often undefined.
    Register WdTmp = MRI.createVirtualRegister(&AIE4::mRmRegClass);
    if (SrcReg.isPhysical()) {
      BuildMI(MBB, I, DL, get(AIE4::COPY), LoTmp)
          .addReg(TRI->getSubReg(SrcReg, AIE4::sub_lo_fifo),
                  getKillRegState(IsKill));
      BuildMI(MBB, I, DL, get(AIE4::COPY), HiTmp)
          .addReg(TRI->getSubReg(SrcReg, AIE4::sub_hi_fifo),
                  getKillRegState(IsKill));
      BuildMI(MBB, I, DL, get(AIE4::VST_PLFR_SPILL), WdTmp)
          .addReg(LoTmp, getKillRegState(true))
          .addReg(HiTmp, getKillRegState(true))
          .addReg(TRI->getSubReg(SrcReg, AIE4::sub_avail),
                  getKillRegState(IsKill))
          .addReg(TRI->getSubReg(SrcReg, AIE4::sub_ptr),
                  getKillRegState(IsKill))
          .addFrameIndex(FI)
          .addMemOperand(CreateMMO(FI))
          .addReg(SrcReg, RegState::Implicit);
    } else {
      BuildMI(MBB, I, DL, get(AIE4::COPY), LoTmp)
          .addReg(SrcReg, 0, AIE4::sub_lo_fifo);
      BuildMI(MBB, I, DL, get(AIE4::COPY), HiTmp)
          .addReg(SrcReg, 0, AIE4::sub_hi_fifo);
      BuildMI(MBB, I, DL, get(AIE4::VST_PLFR_SPILL), WdTmp)
          .addReg(LoTmp, getKillRegState(true))
          .addReg(HiTmp, getKillRegState(true))
          .addReg(SrcReg, getKillRegState(IsKill), AIE4::sub_avail)
          .addReg(SrcReg, getKillRegState(IsKill), AIE4::sub_ptr)
          .addFrameIndex(FI)
          .addMemOperand(CreateMMO(FI))
          .addReg(SrcReg, RegState::Implicit);
    }
    return;
  } else if (regClassMatches(AIE4::eMXI_YsRegClass, RC, SrcReg)) {
    Opcode = AIE4::VST_MXI_Y_SPILL;
  } else if (regClassMatches(AIE4::mMXI_XssRegClass, RC, SrcReg)) {
    Opcode = AIE4::VST_MXI_X_SPILL;
  } else if (regClassMatches(AIE4::mMXI_WssRegClass, RC, SrcReg)) {
    Opcode = AIE4::VST_MXI_W_SPILL;
  } else {
    llvm_unreachable("Can't store this register to stack slot: is it virtual?");
  }

  // To store a stack slot we generate a store indirect via the stack
  // pointer.  The actual offset will be an immediate, but for right
  // now stuff in a virtual "FrameIndex" argument to represent the
  // offset that will be figured out later.  The offset is generated
  // by AIERegisterInfo::eliminateFrameIndex().
  BuildMI(MBB, I, DL, get(Opcode))
      .addReg(SrcReg, getKillRegState(IsKill))
      .addFrameIndex(FI)
      .addMemOperand(CreateMMO(FI));
}

// Load a register to a stack slot.  Used in eliminating FrameIndex
// pseudo-ops.
void AIE4InstrInfo::loadRegFromStackSlot(MachineBasicBlock &MBB,
                                         MachineBasicBlock::iterator I,
                                         Register DstReg, int FI,
                                         const TargetRegisterClass *RC,
                                         Register VReg, unsigned SubReg,
                                         MachineInstr::MIFlag Flags) const {
  DebugLoc DL;
  if (I != MBB.end())
    DL = I->getDebugLoc();
  unsigned Opcode;

  // Provide a load memory operand for a register load, resolving it
  // from other memory refs during scheduler dag generation
  auto CreateMMO = [&MF = *MBB.getParent()](int FI) {
    MachineFrameInfo &MFI = MF.getFrameInfo();
    MachinePointerInfo PtrInfo = MachinePointerInfo::getFixedStack(MF, FI);
    MachineMemOperand *MMO =
        MF.getMachineMemOperand(PtrInfo, MachineMemOperand::MOLoad,
                                MFI.getObjectSize(FI), MFI.getObjectAlign(FI));
    return MMO;
  };
  RC = constrainRegClass(MBB.getParent()->getRegInfo(), RC, DstReg);

  auto bounceViaRegClass = [&](const TargetRegisterClass *BounceRC) {
    MachineRegisterInfo &MRI = MBB.getParent()->getRegInfo();
    Register TmpReg = MRI.createVirtualRegister(BounceRC);
    loadRegFromStackSlot(MBB, I, TmpReg, FI, BounceRC, VReg, SubReg, Flags);
    BuildMI(MBB, I, DL, get(AIE4::COPY), DstReg)
        .addReg(TmpReg, getKillRegState(true));
    return;
  };

  if (regClassMatches(AIE4::mLdaSclRegClass, RC, DstReg)) {
    Opcode = AIE4::LDA_R_SPILL;
  } else if (regClassMatches(AIE4::VEC256RegClass, RC, DstReg)) {
    Opcode = AIE4::VLDA_W_SPILL;
  } else if (regClassMatches(AIE4::mXaRegClass, RC, DstReg)) {
    Opcode = AIE4::VLDA_X_SPILL;
  } else if (regClassMatches(AIE4::ACC2048RegClass, RC, DstReg)) {
    Opcode = AIE4::VLDA_DM_SPILL;
  } else if (regClassMatches(AIE4::ACC1024RegClass, RC, DstReg)) {
    Opcode = AIE4::VLDA_CM_SPILL;
  } else if (regClassMatches(AIE4::VEC1024RegClass, RC, DstReg)) {
    Opcode = AIE4::VLDA_Y_SPILL;
  } else if (regClassMatches(AIE4::eLRegClass, RC, DstReg)) {
    Opcode = AIE4::LDA_L_SPILL;
  } else if (regClassMatches(AIE4::eDRegClass, RC, DstReg)) {
    Opcode = AIE4::LDA_D_SPILL;
  } else if (regClassMatches(AIE4::eDSRegClass, RC, DstReg)) {
    Opcode = AIE4::LDA_DS_SPILL;
  } else if (regClassMatches(AIE4::eSRegClass, RC, DstReg) ||
             regClassMatches(AIE4::spill_eS_to_eRRegClass, RC, DstReg)) {
    // Can't spill these directly.  Need to bounce through a GPR.
    return bounceViaRegClass(&AIE4::eRRegClass);
  }
  // BM register class bounce via X
  else if (regClassMatches(AIE4::ACC512RegClass, RC, DstReg)) {
    return bounceViaRegClass(&AIE4::VEC512RegClass);
  }
  // FIFO1024 register class bounce via Y
  else if (regClassMatches(AIE4::FIFO1024RegClass, RC, DstReg)) {
    return bounceViaRegClass(&AIE4::VEC1024RegClass);
  }
  // FIFO2048 register class bounce via DM (ACC2048)
  else if (regClassMatches(AIE4::FIFO2048RegClass, RC, DstReg)) {
    return bounceViaRegClass(&AIE4::ACC2048RegClass);
  } else if (regClassMatches(AIE4::eIRegClass, RC, DstReg) ||
             regClassMatches(AIE4::spill_eI_to_eRRegClass, RC, DstReg)) {
    return bounceViaRegClass(&AIE4::eRRegClass);
  } else if (regClassMatches(AIE4::ACC65536RegClass, RC, DstReg)) {
    Opcode = AIE4::VLDA_ACC65536_SPILL;
  } else if (regClassMatches(AIE4::ACC32768RegClass, RC, DstReg)) {
    Opcode = AIE4::VLDA_ACC32768_SPILL;
  } else if (regClassMatches(AIE4::spill_vec1024_to_compositeRegClass, RC,
                             DstReg)) {
    Opcode = AIE4::VLDA_1024_COMPOSED_REG_SPILL;
  } else if (regClassMatches(AIE4::ePSRFLdFRegClass, RC, DstReg)) {
    // VLDA_PLFR_SPILL is a single, full def of the composite DstReg. It loads
    // sub_avail/sub_ptr directly and reloads the two halves of sub_fifo via Y
    // scratches (AIE4 has no direct FIFO reload) that are extra defs of the
    // pseudo so the register allocator (not the scavenger) provides them. The
    // actual scratch->FIFO bounce copies are materialized when the pseudo is
    // expanded in eliminateFrameIndex. Keeping a single def of the composite
    // here avoids reconstructing it from pieces, which would break its
    // (sub-register) liveness.
    MachineRegisterInfo &MRI = MBB.getParent()->getRegInfo();
    Register LoTmp = MRI.createVirtualRegister(&AIE4::VEC1024RegClass);
    Register HiTmp = MRI.createVirtualRegister(&AIE4::VEC1024RegClass);
    BuildMI(MBB, I, DL, get(AIE4::VLDA_PLFR_SPILL))
        .addReg(LoTmp, RegState::Define)
        .addReg(HiTmp, RegState::Define)
        .addReg(DstReg, RegState::Define)
        .addFrameIndex(FI)
        .addMemOperand(CreateMMO(FI));
    return;
  } else if (regClassMatches(AIE4::eMXI_YsRegClass, RC, DstReg)) {
    Opcode = AIE4::VLDA_MXI_Y_SPILL;
  } else if (regClassMatches(AIE4::mMXI_XssRegClass, RC, DstReg)) {
    Opcode = AIE4::VLDA_MXI_X_SPILL;
  } else if (regClassMatches(AIE4::mMXI_WssRegClass, RC, DstReg)) {
    Opcode = AIE4::VLDA_MXI_W_SPILL;
  } else {
    llvm_unreachable(
        "Can't load this register from stack slot: is it virtual?");
  }

  // To load from a stack slot we generate a load indirect via the
  // stack pointer.  The actual offset will be an immediate, but for
  // right now stuff in a virtual "FrameIndex" argument to represent
  // the offset that will be figured out later.  The offset is
  // generated by AIERegisterInfo::eliminateFrameIndex().
  BuildMI(MBB, I, DL, get(Opcode), DstReg)
      .addFrameIndex(FI)
      .addMemOperand(CreateMMO(FI));
}
unsigned AIE4InstrInfo::getCallOpcode(const MachineFunction &CallerF,
                                      bool IsIndirect, bool IsTailCall) const {

  if (IsTailCall)
    return IsIndirect ? AIE4::PseudoJ_TCO_jump_ind : AIE4::PseudoJ_TCO_jump_imm;
  return IsIndirect ? AIE4::PseudoJL_IND : AIE4::PseudoJL;
}

unsigned AIE4InstrInfo::getOffsetMemOpcode(unsigned BaseMemOpcode) const {
  switch (BaseMemOpcode) {
  case TargetOpcode::G_STORE:
    return AIE4::G_AIE_OFFSET_STORE;
  case TargetOpcode::G_LOAD:
    return AIE4::G_AIE_OFFSET_LOAD;
  case TargetOpcode::G_SEXTLOAD:
    return AIE4::G_AIE_OFFSET_SEXTLOAD;
  case TargetOpcode::G_ZEXTLOAD:
    return AIE4::G_AIE_OFFSET_ZEXTLOAD;
  }
  llvm_unreachable("not a generic load/store");
}

unsigned AIE4InstrInfo::getAddSclOpcode() const { return AIE4::ADD_alu_r_rr; }

unsigned AIE4InstrInfo::getPseudoMoveOpcode() const { return AIE4::PseudoMove; }

std::optional<unsigned>
AIE4InstrInfo::getConstantMovOpcode(MachineRegisterInfo &MRI, unsigned int Reg,
                                    APInt &Val) const {
  const auto &TRI =
      static_cast<const AIE4RegisterInfo *>(MRI.getTargetRegisterInfo());
  unsigned int ImmSize = Val.getSignificantBits();

  const TargetRegisterClass *DstRegClass = nullptr;
  const RegClassOrRegBank &RCB = MRI.getRegClassOrRegBank(Reg);
  if (const RegisterBank *RB = RCB.dyn_cast<const RegisterBank *>())
    DstRegClass = &TRI->getMinClassForRegBank(*RB, MRI.getType(Reg));
  if (auto *TRC = RCB.dyn_cast<const TargetRegisterClass *>())
    DstRegClass = TRC;
  assert(DstRegClass != nullptr && "RC cannot be null");
  if (regClassMatches(AIE4::eIRegClass, DstRegClass, Reg)) {
    // Index registers take an unsigned 5-bit immediate. Extend to 32 bits so
    // that an s5 constant stays positive.
    Val = Val.trunc(5).zext(32);
    return AIE4::MOV_IDX_imm5_pseudo;
  }
  if (ImmSize <= 11) {
    if (regClassMatches(AIE4::mAluCgRegClass, DstRegClass, Reg))
      return AIE4::MOV_RLC_imm11_pseudo;
    if (regClassMatches(AIE4::mAguDstRegClass, DstRegClass, Reg) ||
        regClassMatches(AIE4::ePRegClass, DstRegClass, Reg) ||
        regClassMatches(AIE4::mDmRegClass, DstRegClass, Reg) ||
        regClassMatches(AIE4::eRRegClass, DstRegClass, Reg))
      return AIE4::MOV_PD_imm11_pseudo;
    if (regClassMatches(AIE4::eSRegClass, DstRegClass, Reg))
      return AIE4::MOV_S_imm11_pseudo;
    if (regClassMatches(AIE4::mMvSclDstRegClass, DstRegClass, Reg))
      return AIE4::MOV_scalar_imm11_pseudo;
  }
  if (ImmSize <= 32) {
    return AIE4::MOVXM_lng_cg;
  }
  return std::nullopt;
}

bool AIE4InstrInfo::isIConst(unsigned Opc) const {
  switch (Opc) {
  case AIE4::MOVA:
  case AIE4::MOV_alu_mv_mv_mv_cg_or:
  case AIE4::MOVXM_lng_cg:
  case AIE4::MOVX_alu_cg_or:
  case AIE4::MOVX_mvx_cr_imm:
  case AIE4::MOV_RLC_imm11_pseudo:
  case AIE4::MOV_PD_imm11_pseudo:
  case AIE4::MOV_S_imm11_pseudo:
  case AIE4::MOV_scalar_imm11_pseudo:
    return true;
  default:
    return false;
  }
}

bool AIE4InstrInfo::isBooleanNoOp(unsigned Opc) const {
  return Opc == AIE4::NEZ || AIEBaseInstrInfo::isBooleanNoOp(Opc);
}

bool AIE4InstrInfo::isBooleanNot(unsigned Opc) const {
  return Opc == AIE4::EQZ;
}

bool AIE4InstrInfo::isConstStep(const MachineInstr &MI, int64_t &Step) const {
  unsigned Opcode = MI.getOpcode();
  if (Opcode == AIE4::ADD_add_r_ri) {
    Step = MI.getOperand(2).getImm();
    return true;
  }
  return false;
}

bool AIE4InstrInfo::isOffsetInImmediateRange(
    unsigned Opcode, unsigned LoadStoreSize,
    std::optional<APInt> Offset) const {
  if (!Offset)
    return false;

  switch (Opcode) {
  case AIE4::G_AIE_POSTINC_STORE:
  case AIE4::G_AIE_POSTINC_LOAD: {
    switch (LoadStoreSize) {
    case 8:
      return checkSignedImmediateRange<4, 1>(Offset);
    case 16:
      return checkSignedImmediateRange<4, 2>(Offset);
    case 20:
    case 32:
      return checkSignedImmediateRange<4, 4>(Offset);
    case 64:
      return checkSignedImmediateRange<4, 8>(Offset);
    case 128:
      return checkSignedImmediateRange<4, 16>(Offset);
    case 256:
      return checkSignedImmediateRange<4, 32>(Offset);
    case 512:
      return checkSignedImmediateRange<4, 64>(Offset);
    case 1024:
    case 2048:
      return checkSignedImmediateRange<4, 128>(Offset);
    default:
      return false;
    }
  }
  case AIE4::G_AIE_OFFSET_STORE:
  case AIE4::G_AIE_OFFSET_LOAD:
  case AIE4::G_AIE_INDEXED_OFFSET_LOAD:
  case AIE4::G_AIE_AUTOINC_INDEXED_OFFSET_LOAD:
  case AIE4::G_AIE_INDEXED_POSTINC_LOAD:
  case AIE4::G_AIE_AUTOINC_INDEXED_POSTINC_LOAD:
  case AIE4::G_AIE_INDEXED_OFFSET_STORE:
  case AIE4::G_AIE_AUTOINC_INDEXED_OFFSET_STORE:
  case AIE4::G_AIE_INDEXED_POSTINC_STORE:
  case AIE4::G_AIE_AUTOINC_INDEXED_POSTINC_STORE:
  case AIE4::G_AIE_INDEXED_STAGING_OFFSET_LOAD:
  case AIE4::G_AIE_AUTOINC_INDEXED_STAGING_OFFSET_LOAD:
  case AIE4::G_AIE_INDEXED_STAGING_POSTINC_LOAD:
  case AIE4::G_AIE_AUTOINC_INDEXED_STAGING_POSTINC_LOAD: {
    switch (LoadStoreSize) {
    case 8:
      return checkSignedImmediateRange<4, 1>(Offset);
    case 16:
      return checkSignedImmediateRange<4, 2>(Offset);
    case 20:
    case 32:
      return checkSignedImmediateRange<4, 4>(Offset);
    case 64:
      return checkSignedImmediateRange<4, 8>(Offset);
    case 128:
      return checkSignedImmediateRange<4, 16>(Offset);
    case 256:
      return checkSignedImmediateRange<4, 32>(Offset);
    case 512:
      return checkSignedImmediateRange<4, 64>(Offset);
    case 1024:
      return checkSignedImmediateRange<4, 128>(Offset);
    case 2048:
    case 65536:
      return checkSignedImmediateRangeSplitting<4, 128, 128>(Offset);
    default:
      return false;
    }
  }
  case AIE4::G_AIE_OFFSET_SEXTLOAD:
  case AIE4::G_AIE_OFFSET_ZEXTLOAD:
  case AIE4::G_AIE_POSTINC_ZEXTLOAD:
  case AIE4::G_AIE_POSTINC_SEXTLOAD: {
    switch (LoadStoreSize) {
    case 8:
      return checkSignedImmediateRange<4, 1>(Offset);
    case 16:
      return checkSignedImmediateRange<4, 2>(Offset);
    default:
      return false;
    }
  }
  default:
    return false;
  }
}

std::optional<unsigned> AIE4InstrInfo::getCombinedPostIncOpcode(
    MachineInstr &BaseMemI, MachineInstr &PostIncI, TypeSize Size) const {
  switch (PostIncI.getOpcode()) {
  case TargetOpcode::G_PTR_ADD:
    switch (BaseMemI.getOpcode()) {
    case TargetOpcode::G_STORE:
      return AIE4::G_AIE_POSTINC_STORE;
    case TargetOpcode::G_LOAD:
      return AIE4::G_AIE_POSTINC_LOAD;
    case TargetOpcode::G_SEXTLOAD:
      return AIE4::G_AIE_POSTINC_SEXTLOAD;
    case TargetOpcode::G_ZEXTLOAD:
      return AIE4::G_AIE_POSTINC_ZEXTLOAD;
    }
    break;
  case TargetOpcode::G_INTRINSIC:
    switch (cast<GIntrinsic>(PostIncI).getIntrinsicID()) {
    case Intrinsic::aie4_add_2d:
      switch (BaseMemI.getOpcode()) {
      case TargetOpcode::G_STORE:
        return AIE4::G_AIE_POSTINC_2D_STORE;
      case TargetOpcode::G_LOAD:
        return AIE4::G_AIE_POSTINC_2D_LOAD;
      case TargetOpcode::G_SEXTLOAD:
        return AIE4::G_AIE_POSTINC_2D_SEXTLOAD;
      case TargetOpcode::G_ZEXTLOAD:
        return AIE4::G_AIE_POSTINC_2D_ZEXTLOAD;
      }
      break;
    case Intrinsic::aie4_add_3d:
      switch (BaseMemI.getOpcode()) {
      case TargetOpcode::G_STORE:
        return AIE4::G_AIE_POSTINC_3D_STORE;
      case TargetOpcode::G_LOAD:
        return AIE4::G_AIE_POSTINC_3D_LOAD;
      case TargetOpcode::G_SEXTLOAD:
        return AIE4::G_AIE_POSTINC_3D_SEXTLOAD;
      case TargetOpcode::G_ZEXTLOAD:
        return AIE4::G_AIE_POSTINC_3D_ZEXTLOAD;
      }
      break;
    }
    break;
  }
  return std::nullopt;
}

unsigned AIE4InstrInfo::getMvSclOpcode() const {
  return AIE4::MOV_alu_mv_mv_mv_scl;
}

unsigned AIE4InstrInfo::getGenericAddVectorEltOpcode() const {
  return AIE4::G_AIE_ADD_VECTOR_ELT_HI;
}

unsigned AIE4InstrInfo::getGenericPadVectorOpcode() const {
  return AIE4::G_AIE_PAD_VECTOR_UNDEF;
}

unsigned AIE4InstrInfo::getGenericUnpadVectorOpcode() const {
  return AIE4::G_AIE_UNPAD_VECTOR;
}

unsigned AIE4InstrInfo::getGenericExtractVectorEltOpcode(bool SignExt) const {
  return SignExt ? AIE4::G_AIE_SEXT_EXTRACT_VECTOR_ELT
                 : AIE4::G_AIE_ZEXT_EXTRACT_VECTOR_ELT;
}

unsigned AIE4InstrInfo::getGenericBroadcastVectorOpcode() const {
  return AIE4::G_AIE_BROADCAST_VECTOR;
}

std::pair<unsigned, unsigned>
AIE4InstrInfo::decomposeMachineOperandsTargetFlags(unsigned TF) const {
  const unsigned Mask = AIEII::MO_DIRECT_FLAG_MASK;
  return std::make_pair(TF & Mask, TF & ~Mask);
}

ArrayRef<std::pair<unsigned, const char *>>
AIE4InstrInfo::getSerializableDirectMachineOperandTargetFlags() const {
  using namespace AIEII;
  static const std::pair<unsigned, const char *> TargetFlags[] = {
      {MO_GLOBAL, "aie4-global"}};
  return ArrayRef(TargetFlags);
}

std::optional<AIEBaseInstrInfo::ZOLSupport>
AIE4InstrInfo::getZOLSupport() const {
  AIEBaseInstrInfo::ZOLSupport Result;

  Result.LoopStartOpcode = AIE4::LoopStart;
  Result.LoopEndOpcode = AIE4::PseudoLoopEnd;
  Result.SetLoopCountOpcode = AIE4::ADD_NC_add_lc_ri;
  Result.SetLoopStartOpcode = AIE4::MOVXM_lng_cg_ls_abs;
  Result.SetLoopEndOpcode = AIE4::MOVXM_lng_cg_le_abs;
  // The architecture requires 4 instructions between
  // loop setup and loop end. JUMP instructions have a stricter
  // constraint: 192 bytes from the jump to the end-of-loop label.
  // The jump constraint is handled separately by forcing delay slot
  // bundles of branches preceding ZOL preheaders to full alignment
  // boundaries (see getAlignmentBoundaries).
  Result.LoopSetupDistance = 4;
  Result.JumpToLoopEndDistanceInBytes = 192;
  Result.LoopSetupRequiresByteDistance = false;
  Result.LCRegister = AIE4::lc;
  // AIE4 constraint: lc write must happen after ls/le writes
  Result.LCWriteAfterLSLE = true;

  return Result;
}

std::optional<unsigned> AIE4InstrInfo::getLoopVersionThresholdOpcode() const {
  return AIE4::PseudoLoopVersionThreshold;
}

std::optional<AIEBaseInstrInfo::JNZDSupport>
AIE4InstrInfo::getJNZDSupport() const {
  AIEBaseInstrInfo::JNZDSupport Result;

  Result.MovBlockAddrOpcode = AIE4::MOVXM_lng_cg;
  Result.PointerRegisterClass = &AIE4::eP_as_32BitRegClass;
  Result.LoopDecOpcode = AIE4::LoopDec;
  Result.LoopJNZOpcode = AIE4::LoopJNZ;
  Result.DecTripCountOpcode = AIE4::ADDM_NC_mv_add_ri;
  Result.LoopJNZDOpcode = AIE4::PseudoJNZD;
  Result.JNZOpcode = AIE4::PseudoJNZ;
  Result.LoopJNZPCRelOpcode = AIE4::LoopJNZ_imm;
  Result.LoopJNZDPCRelOpcode = AIE4::PseudoJNZD_imm;
  return Result;
}

bool AIE4InstrInfo::useJNZDPCRelTarget(const MachineFunction &MF) const {
  return EnableAIE4PCRelJNZD;
}

using IfConvSupport = AIEBaseInstrInfo::IfConvSupport;
std::optional<IfConvSupport> AIE4InstrInfo::getIfConvSupport() const {
  IfConvSupport Result;

  Result.BranchToSelectMap[AIE4::PseudoJNZ] = AIE4::SEL_NEZ;
  Result.BranchToSelectMap[AIE4::PseudoJZ] = AIE4::SEL_EQZ;

  Result.ScalarRegisterClass = &AIE4::eRRegClass;
  Result.SelectRegisterClass = &AIE4::mR27_selectRegClass;

  Result.registerOperandIndex(IfConvSupport::TrueReg, 0);
  Result.registerOperandIndex(IfConvSupport::FalseReg, 1);
  Result.registerOperandIndex(IfConvSupport::ConditionReg, 2);

  return Result;
}

unsigned AIE4InstrInfo::getScalarRegSize() const { return 32; }

unsigned AIE4InstrInfo::getBasicVecRegSize() const { return 256; }

unsigned AIE4InstrInfo::getBasicVectorBitSize() const { return 512; }

unsigned AIE4InstrInfo::getMaxVectorBitSize() const { return 2048; }

unsigned AIE4InstrInfo::getMaxSupportedLdStIncSize() const { return 2048; }

unsigned AIE4InstrInfo::getMaxLoadStoreSize() const { return 1024; }

unsigned AIE4InstrInfo::getGenericInsertVectorEltOpcode() const {
  return AIE4::G_AIE_INSERT_VECTOR_ELT;
}

unsigned AIE4InstrInfo::getGenericVSelOpcode() const {
  return AIE4::G_AIE_VSEL;
}

unsigned AIE4InstrInfo::getGenericVSelMinMaxReduceOpcode(bool IsMax,
                                                         bool IsInt) const {
  if (IsMax)
    return IsInt ? AIE4::G_AIE_VSELMAXR : AIE4::G_AIE_VSELMAXR_f;
  return IsInt ? AIE4::G_AIE_VSELMINR : AIE4::G_AIE_VSELMINR_f;
}

unsigned AIE4InstrInfo::getGenericVShiftOpcode() const {
  return AIE4::G_AIE_VSHIFT_RIGHT;
}

unsigned AIE4InstrInfo::getGenericShuffleVectorOpcode() const {
  return AIE4::G_AIE_SHUFFLE_VECTOR;
}

// T128_2x4_lo
unsigned AIE4InstrInfo::getShuffleModeInterleave128() const { return 34; }

bool AIE4InstrInfo::isVShuffle(unsigned Opcode) const {
  switch (Opcode) {
  case AIE4::VSHUFFLE_vec_shuffle_x:
  case AIE4::VSHUFFLE_vec_shuffle_mxf:
  case AIE4::VSHUFFLE_vec_shuffle_mxi:
    return true;
  default:
    return false;
  }
}

unsigned AIE4InstrInfo::getGenericExtractSubvectorOpcode() const {
  return AIE4::G_AIE_EXTRACT_SUBVECTOR;
}

unsigned AIE4InstrInfo::getGenericIntegerComparisonOpcode() const {
  return AIE4::G_AIE_VECTOR_ICMP;
}

bool AIE4InstrInfo::verifyGenericInstruction(const MachineInstr &MI,
                                             StringRef &ErrInfo) const {
  const MachineRegisterInfo &MRI = MI.getMF()->getRegInfo();
  switch (MI.getOpcode()) {
  case AIE4::G_AIE_ADD_IDX: {
    // The result wraps modulo 32; the immediate itself is in [0, 31].
    const MachineOperand &Imm = MI.getOperand(2);
    if (!Imm.isImm() || !isUInt<5>(Imm.getImm())) {
      ErrInfo = "G_AIE_ADD_IDX immediate must be in [0, 31]";
      return false;
    }
    return true;
  }
  case AIE4::G_AIE_INSERT_VECTOR_ELT:
    if (MRI.getType(MI.getOperand(0).getReg()).getSizeInBits() !=
        AIE4InstrInfo::getBasicVectorBitSize()) {
      if (isLegalized(MI)) {
        ErrInfo = "Operation is only legal for 512-bit vector destinations";
        return false;
      }
    }
    return true;
  case AIE4::G_AIE_ZEXT_EXTRACT_VECTOR_ELT:
  case AIE4::G_AIE_SEXT_EXTRACT_VECTOR_ELT:
    if (MRI.getType(MI.getOperand(1).getReg()).getSizeInBits() != 512) {
      if (isLegalized(MI)) {
        ErrInfo = "Operation is only legal for 512-bit vector sources";
        return false;
      }
    }
    ErrInfo = "Expected 32/64bit scalar destination";
    return MRI.getType(MI.getOperand(0).getReg()) == LLT::scalar(32) ||
           MRI.getType(MI.getOperand(0).getReg()) == LLT::scalar(64);
  case AIE4::G_AIE_ADD_VECTOR_ELT_HI: {
    const LLT DstTy = MRI.getType(MI.getOperand(0).getReg());
    const LLT SrcTy = MRI.getType(MI.getOperand(2).getReg());
    // This operation is only supported on the basic vector length
    if (DstTy.getSizeInBits() != AIE4InstrInfo::getBasicVectorBitSize()) {
      ErrInfo = "Operation is only legal for 512-bit vector destinations";
      return false;
    }
    // This operation only supports 32-/64-bit scalar operands
    if (!(MRI.getType(MI.getOperand(2).getReg()) == LLT::scalar(32) ||
          MRI.getType(MI.getOperand(2).getReg()) == LLT::scalar(64))) {
      ErrInfo = "Expected 32/64bit scalar source";
      return false;
    }

    // Element types >= 32-bit must match scalar size (8/16-bit scalars are
    // extended to 32-bit)
    if (DstTy.getScalarSizeInBits() >= 32 && DstTy.getScalarType() != SrcTy) {
      ErrInfo = "Scalar size must match vector element size";
      return false;
    }
    return true;
  }
  default:
    return true;
  }
}

// Note: Some pseudos like spill/reload are already expanded in
// eliminateFrameIndex.
bool AIE4InstrInfo::expandPostRAPseudo(MachineInstr &MI) const {
  auto DL = MI.getDebugLoc();
  MachineBasicBlock &MBB = *MI.getParent();
  switch (MI.getOpcode()) {
  case AIE4::PseudoMove: {
    const Register Dst = MI.getOperand(0).getReg();
    const Register Src = MI.getOperand(1).getReg();
    const bool IsKill = MI.getOperand(1).isKill();
    copyPhysReg(MBB, MI, DL, Dst, Src, IsKill);
    MI.eraseFromParent();
    return true;
  }
  case AIE4::VLDA_1024_COMPOSED_REG_SPILL: {
    unsigned Opcode;
    const Register Dst = MI.getOperand(0).getReg();
    if (AIE4::VEC1024RegClass.contains(Dst))
      Opcode = AIE4::VLDA_dmy_lda_y_spill;
    else if (AIE4::ACC1024RegClass.contains(Dst))
      Opcode = AIE4::VLDA_dmy_lda_cm_spill_mCM_imm;
    else
      llvm_unreachable("Not a valid register for VLDA_1024_COMPOSED_REG_SPILL");
    MI.setDesc(get(Opcode));
    return true;
  }
  case AIE4::VST_1024_COMPOSED_REG_SPILL: {
    unsigned Opcode;
    const Register Src = MI.getOperand(0).getReg();
    if (AIE4::VEC1024RegClass.contains(Src))
      Opcode = AIE4::VST_dmy_sts_y_spill;
    else if (AIE4::ACC1024RegClass.contains(Src))
      Opcode = AIE4::VST_dmy_sts_cm_spill_mCM_imm;
    else
      llvm_unreachable("Not a valid register for VST_1024_COMPOSED_REG_SPILL");
    MI.setDesc(get(Opcode));
    return true;
  }
  }
  return false;
}

static AIEAlternateDescriptors &getSelectedAltDescs(const ScheduleDAGMI *DAG) {
  if (DAG->hasVRegLiveness())
    return static_cast<const AIEScheduleDAGMILive *>(DAG)
        ->getSchedImpl()
        ->getSelectedAltDescs();
  return static_cast<const AIEScheduleDAGMI *>(DAG)
      ->getSchedImpl()
      ->getSelectedAltDescs();
}

ScheduleHazardRecognizer *AIE4InstrInfo::CreateTargetPostRAHazardRecognizer(
    const InstrItineraryData *II, const ScheduleDAG *DAG) const {
  llvm_unreachable("AIE4 is not meant to use the post-RA list scheduler. "
                   "Please use the MI scheduler instead: postmisched");
}

ScheduleHazardRecognizer *
AIE4InstrInfo::CreateTargetMIHazardRecognizer(const InstrItineraryData *II,
                                              const ScheduleDAGMI *DAG) const {
  // AIE has a fully exposed pipeline, resource and format conflicts must be
  // exactly modelled.
  return new AIEHazardRecognizer(this, II, getSelectedAltDescs(DAG),
                                 /*IsPreRA=*/DAG->hasVRegLiveness());
}

// Check whether Opc is a lock operation
// This is used to adjust the latency of barrier edges into them
bool AIE4InstrInfo::isLock(unsigned Opc) const {
  switch (Opc) {
  default:
    break;
  case AIE4::ACQ_COND_acquire_cond_mLockId_imm:
  case AIE4::ACQ_COND_acquire_cond_mLockId_reg:
  case AIE4::ACQ_COND_acquire_cond_imm_mLockId_imm:
  case AIE4::ACQ_COND_acquire_cond_imm_mLockId_reg:
  case AIE4::ACQ_mLockId_imm:
  case AIE4::ACQ_mLockId_reg:
  case AIE4::REL_COND_release_cond_mLockId_imm:
  case AIE4::REL_COND_release_cond_mLockId_reg:
  case AIE4::REL_COND_release_cond_imm_mLockId_imm:
  case AIE4::REL_COND_release_cond_imm_mLockId_reg:
  case AIE4::REL_mLockId_imm:
  case AIE4::REL_mLockId_reg:
    return true;
  }
  return false;
}

// Return an optional latency if Opc is DONE.
std::optional<unsigned>
AIE4InstrInfo::getDoneLatency(const unsigned Opc) const {
  // AIE4 DONE has EmptyCycles<4> + InstrStage<3> = 7 cycles total latency
  return (Opc == AIE4::DONE) ? std::optional<unsigned>(7) : std::nullopt;
}

unsigned AIE4InstrInfo::getCycleSeparatorOpcode() const {
  return AIE4::CYCLE_SEPARATOR;
}

bool AIE4InstrInfo::isDelayedSchedBarrier(const MachineInstr &MI) const {
  return MI.getOpcode() == AIE4::DelayedSchedBarrier;
}

bool AIE4InstrInfo::isSchedBarrier(const MachineInstr &MI) const {
  return (MI.getOpcode() == AIE4::SCHED_BARRIER ||
          MI.getOpcode() == AIE4::PseudoLoopEnd ||
          MI.getOpcode() == AIE4::MOV_alu_mv_mv_mv_cntr2l ||
          isDelayedSchedBarrier(MI));
}

bool AIE4InstrInfo::canHoistCheapInst(const MachineInstr &MI) const {
  if (!AIEBaseInstrInfo::canHoistCheapInst(MI))
    return false;
  return false;
}

bool AIE4InstrInfo::jumpsToUnknown(unsigned Opc) const {
  return Opc == AIE4::RET || Opc == AIE4::JL_lng_jump_link_imm ||
         Opc == AIE4::JL_lng_jumpr_link_imm ||
         Opc == AIE4::JL_alumv_or_jump_link_ind ||
         Opc == AIE4::JL_alumv_or_jumpr_link_ind;
}

unsigned AIE4InstrInfo::getNumReservedDelaySlots(const MachineInstr &MI) const {
  return 0;
}

unsigned AIE4InstrInfo::getNopOpcode() const { return AIE4::NOP; }

bool AIE4InstrInfo::isJNZ(unsigned Opc) const { return Opc == AIE4::PseudoJNZ; }

bool AIE4InstrInfo::isJZ(unsigned Opc) const { return Opc == AIE4::PseudoJZ; }

bool AIE4InstrInfo::isCall(unsigned Opc) const {
  return (Opc == AIE4::JL_alumv_or_jump_link_ind ||
          Opc == AIE4::JL_alumv_or_jumpr_link_ind ||
          Opc == AIE4::JL_lng_jump_link_imm ||
          Opc == AIE4::JL_lng_jumpr_link_imm);
}

unsigned AIE4InstrInfo::getOppositeBranchOpcode(unsigned Opc) const {
  switch (Opc) {
  default:
    llvm_unreachable("Unrecognized conditional branch");
  case AIE4::PseudoJNZ:
    return AIE4::PseudoJZ;
  case AIE4::PseudoJZ:
    return AIE4::PseudoJNZ;
  }
  return 0;
}

unsigned AIE4InstrInfo::getJumpOpcode() const { return AIE4::PseudoJ_jump_imm; }

std::optional<AIEBaseInstrInfo::PseudoBranchExpandInfo>
AIE4InstrInfo::getPseudoBranchExpandInfo(const MachineInstr &MI) const {
  const MachineFunction &MF = *MI.getMF();
  bool IsPIC = MF.getTarget().isPositionIndependent();
  unsigned Opc = MI.getOpcode();

  switch (Opc) {
  default:
    return {};
  case AIE4::PseudoRET:
    return PseudoBranchExpandInfo(AIE4::RET, AIE4::DelayedSchedBarrier);
  // Call instructions.
  case AIE4::PseudoJL:
    return PseudoBranchExpandInfo(IsPIC ? AIE4::JL_lng_jumpr_link_imm
                                        : AIE4::JL_lng_jump_link_imm,
                                  AIE4::DelayedSchedBarrier);
  // Indirect call (no PC-relative/absolute distinction).
  case AIE4::PseudoJL_IND:
    return PseudoBranchExpandInfo(AIE4::JL_alumv_or_jump_link_ind,
                                  AIE4::DelayedSchedBarrier);
  // Unconditional jumps.
  case AIE4::PseudoJ_jump_imm:
    return PseudoBranchExpandInfo(IsPIC ? AIE4::J_lng_jumpr_imm
                                        : AIE4::J_lng_jump_imm,
                                  AIE4::DelayedSchedBarrier);
  case AIE4::PseudoJ_jump_ind:
    return PseudoBranchExpandInfo(AIE4::J_alumv_or_jump_ind,
                                  AIE4::DelayedSchedBarrier);
  // Tail call optimization jumps.
  case AIE4::PseudoJ_TCO_jump_imm:
    return PseudoBranchExpandInfo(IsPIC ? AIE4::J_lng_jumpr_imm
                                        : AIE4::J_lng_jump_imm,
                                  AIE4::DelayedSchedBarrier);
  case AIE4::PseudoJ_TCO_jump_ind:
    return PseudoBranchExpandInfo(AIE4::J_alumv_or_jump_ind,
                                  AIE4::DelayedSchedBarrier);
  // Conditional branches.
  case AIE4::PseudoJZ: {
    bool UsePCRel = IsPIC || EnableAIE4PCRelativeBranches;
    return PseudoBranchExpandInfo(UsePCRel ? AIE4::JZ_lng_jumprc_imm
                                           : AIE4::JZ_lng_jumpc_imm,
                                  AIE4::DelayedSchedBarrier);
  }
  case AIE4::PseudoJNZ: {
    bool UsePCRel = IsPIC || EnableAIE4PCRelativeBranches;
    return PseudoBranchExpandInfo(UsePCRel ? AIE4::JNZ_lng_jumprc_imm
                                           : AIE4::JNZ_lng_jumpc_imm,
                                  AIE4::DelayedSchedBarrier);
  }
  case AIE4::PseudoJNZD:
    return PseudoBranchExpandInfo(AIE4::JNZD_alumv_or_jumpc_decr_ind,
                                  AIE4::DelayedSchedBarrier);
  // JNZD_lng is PC-relative only; there is no absolute immediate encoding.
  case AIE4::PseudoJNZD_imm:
    return PseudoBranchExpandInfo(AIE4::JNZD_lng, AIE4::DelayedSchedBarrier);
  }
}

bool AIE4InstrInfo::isGenericOffsetMemOpcode(unsigned Opcode) const {
  switch (Opcode) {
  case AIE4::G_AIE_OFFSET_STORE:
  case AIE4::G_AIE_OFFSET_LOAD:
  case AIE4::G_AIE_OFFSET_SEXTLOAD:
  case AIE4::G_AIE_OFFSET_ZEXTLOAD:
  case AIE4::G_AIE_INDEXED_OFFSET_LOAD:
  case AIE4::G_AIE_AUTOINC_INDEXED_OFFSET_LOAD:
  case AIE4::G_AIE_INDEXED_OFFSET_STORE:
  case AIE4::G_AIE_AUTOINC_INDEXED_OFFSET_STORE:
    return true;
  default:
    return false;
  }
}

bool AIE4InstrInfo::isGenericPostIncMemOpcode(unsigned Opcode) const {
  return ((Opcode == AIE4::G_AIE_POSTINC_STORE) ||
          (Opcode == AIE4::G_AIE_POSTINC_LOAD) ||
          (Opcode == AIE4::G_AIE_POSTINC_SEXTLOAD) ||
          (Opcode == AIE4::G_AIE_POSTINC_ZEXTLOAD));
}

std::optional<IndexedMemAddrOperands>
AIE4InstrInfo::getIndexedMemAddrOperands(const MachineInstr &MI) const {
  using Operands = IndexedMemAddrOperands;
  const unsigned NumDefs = MI.getNumExplicitDefs();
  switch (MI.getOpcode()) {
  // Loads define the value first and use (base, [offset,] idx, matrix).
  case AIE4::G_AIE_INDEXED_LOAD:
  case AIE4::G_AIE_AUTOINC_INDEXED_LOAD:
    return Operands(NumDefs, std::nullopt, std::nullopt);
  case AIE4::G_AIE_INDEXED_OFFSET_LOAD:
  case AIE4::G_AIE_AUTOINC_INDEXED_OFFSET_LOAD:
    return Operands(NumDefs, NumDefs + 1, std::nullopt);
  case AIE4::G_AIE_INDEXED_POSTINC_LOAD:
  case AIE4::G_AIE_AUTOINC_INDEXED_POSTINC_LOAD:
    return Operands(NumDefs, NumDefs + 1, 1);
  // Stores use (value, base, [offset,] idx).
  case AIE4::G_AIE_INDEXED_STORE:
  case AIE4::G_AIE_AUTOINC_INDEXED_STORE:
    return Operands(NumDefs + 1, std::nullopt, std::nullopt);
  case AIE4::G_AIE_INDEXED_OFFSET_STORE:
  case AIE4::G_AIE_AUTOINC_INDEXED_OFFSET_STORE:
    return Operands(NumDefs + 1, NumDefs + 2, std::nullopt);
  case AIE4::G_AIE_INDEXED_POSTINC_STORE:
  case AIE4::G_AIE_AUTOINC_INDEXED_POSTINC_STORE:
    return Operands(NumDefs + 1, NumDefs + 2, 0);
  // Staging loads use (intrinsic, base, [offset or modifier,] idx, ...).
  case AIE4::G_AIE_INDEXED_STAGING_LOAD:
  case AIE4::G_AIE_AUTOINC_INDEXED_STAGING_LOAD:
    return Operands(NumDefs + 1, std::nullopt, std::nullopt);
  case AIE4::G_AIE_INDEXED_STAGING_OFFSET_LOAD:
  case AIE4::G_AIE_AUTOINC_INDEXED_STAGING_OFFSET_LOAD:
    return Operands(NumDefs + 1, NumDefs + 2, std::nullopt);
  case AIE4::G_AIE_INDEXED_STAGING_POSTINC_LOAD:
    return Operands(NumDefs + 1, NumDefs + 2, 0);
  case AIE4::G_AIE_AUTOINC_INDEXED_STAGING_POSTINC_LOAD:
    return Operands(NumDefs + 1, NumDefs + 2, 1);
  default:
    return std::nullopt;
  }
}

bool AIE4InstrInfo::isGenericMemOpcode(unsigned Opcode) const {
  // The indexed-offset and autoinc-indexed-offset variants are handled by
  // isGenericOffsetMemOpcode.
  if (isGenericOffsetMemOpcode(Opcode))
    return true;
  switch (Opcode) {
  // Target-independent generic loads/stores.
  case TargetOpcode::G_LOAD:
  case TargetOpcode::G_SEXTLOAD:
  case TargetOpcode::G_ZEXTLOAD:
  case TargetOpcode::G_STORE:
  // Plain AIE generic postinc loads/stores.
  case AIE4::G_AIE_POSTINC_LOAD:
  case AIE4::G_AIE_POSTINC_SEXTLOAD:
  case AIE4::G_AIE_POSTINC_ZEXTLOAD:
  case AIE4::G_AIE_POSTINC_STORE:
  case AIE4::G_AIE_POSTINC_2D_LOAD:
  case AIE4::G_AIE_POSTINC_2D_SEXTLOAD:
  case AIE4::G_AIE_POSTINC_2D_ZEXTLOAD:
  case AIE4::G_AIE_POSTINC_2D_STORE:
  case AIE4::G_AIE_POSTINC_3D_LOAD:
  case AIE4::G_AIE_POSTINC_3D_SEXTLOAD:
  case AIE4::G_AIE_POSTINC_3D_ZEXTLOAD:
  case AIE4::G_AIE_POSTINC_3D_STORE:
  // Indexed loads/stores (into/from a matrix-accumulator register).
  case AIE4::G_AIE_INDEXED_LOAD:
  case AIE4::G_AIE_AUTOINC_INDEXED_LOAD:
  case AIE4::G_AIE_INDEXED_POSTINC_LOAD:
  case AIE4::G_AIE_AUTOINC_INDEXED_POSTINC_LOAD:
  case AIE4::G_AIE_INDEXED_POSTINC_2D_LOAD:
  case AIE4::G_AIE_AUTOINC_INDEXED_POSTINC_2D_LOAD:
  case AIE4::G_AIE_INDEXED_POSTINC_3D_LOAD:
  case AIE4::G_AIE_AUTOINC_INDEXED_POSTINC_3D_LOAD:
  case AIE4::G_AIE_INDEXED_STORE:
  case AIE4::G_AIE_AUTOINC_INDEXED_STORE:
  case AIE4::G_AIE_INDEXED_POSTINC_STORE:
  case AIE4::G_AIE_AUTOINC_INDEXED_POSTINC_STORE:
  case AIE4::G_AIE_INDEXED_POSTINC_2D_STORE:
  case AIE4::G_AIE_AUTOINC_INDEXED_POSTINC_2D_STORE:
  case AIE4::G_AIE_INDEXED_POSTINC_3D_STORE:
  case AIE4::G_AIE_AUTOINC_INDEXED_POSTINC_3D_STORE:
  // Indexed staging loads (into the staging register za).
  case AIE4::G_AIE_INDEXED_STAGING_LOAD:
  case AIE4::G_AIE_AUTOINC_INDEXED_STAGING_LOAD:
  case AIE4::G_AIE_INDEXED_STAGING_OFFSET_LOAD:
  case AIE4::G_AIE_AUTOINC_INDEXED_STAGING_OFFSET_LOAD:
  case AIE4::G_AIE_INDEXED_STAGING_POSTINC_LOAD:
  case AIE4::G_AIE_AUTOINC_INDEXED_STAGING_POSTINC_LOAD:
  case AIE4::G_AIE_INDEXED_STAGING_POSTINC_2D_LOAD:
  case AIE4::G_AIE_AUTOINC_INDEXED_STAGING_POSTINC_2D_LOAD:
  case AIE4::G_AIE_INDEXED_STAGING_POSTINC_3D_LOAD:
  case AIE4::G_AIE_AUTOINC_INDEXED_STAGING_POSTINC_3D_LOAD:
    return true;
  default:
    return false;
  }
}

unsigned AIE4InstrInfo::getGenericPostIncLoadOpcode() const {
  return AIE4::G_AIE_POSTINC_LOAD;
}

unsigned AIE4InstrInfo::getGenericPostIncMatrixInsertOpcode() const {
  return AIE4::G_AIE_INSERT_MATRIX_AUTOINC;
}

unsigned AIE4InstrInfo::getGenericPostIncMatrixExtractOpcode() const {
  return AIE4::G_AIE_EXTRACT_MATRIX_AUTOINC;
}

bool AIE4InstrInfo::isNonIndexedModeLoadOpcode(unsigned Opcode) const {
  switch (Opcode) {
  case TargetOpcode::G_LOAD:
  case AIE4::G_AIE_OFFSET_LOAD:
  case AIE4::G_AIE_POSTINC_LOAD:
  case AIE4::G_AIE_POSTINC_2D_LOAD:
  case AIE4::G_AIE_POSTINC_3D_LOAD:
    return true;
  default:
    return false;
  }
}

SmallVector<TiedRegOperands, 4>
AIE4InstrInfo::getTiedRegInfo(unsigned Opcode) const {
  const SmallVector<SubRegSplit, 8> Split2DReg = {
      SubRegSplit(AIE4::sub_mod), SubRegSplit(AIE4::sub_dim_size),
      SubRegSplit(AIE4::sub_dim_stride), SubRegSplit(AIE4::sub_dim_count)};
  const SmallVector<SubRegSplit, 8> Split3DReg = {
      SubRegSplit(AIE4::sub_mod),
      SubRegSplit(AIE4::sub_dim_size),
      SubRegSplit(AIE4::sub_dim_stride),
      SubRegSplit(AIE4::sub_dim_count),
      SubRegSplit(AIE4::sub_hi_dim_then_sub_mod, /*IsUndef=*/true),
      SubRegSplit(AIE4::sub_hi_dim_then_sub_dim_size),
      SubRegSplit(AIE4::sub_hi_dim_then_sub_dim_stride),
      SubRegSplit(AIE4::sub_hi_dim_then_sub_dim_count)};
  switch (Opcode) {
  // ========================================================================
  // STD_2D_LOAD: Standard 2D Load Instructions WITH vector dst (28
  // instructions)
  // Signature: (outs DST:$dst, eP:$ptr_out, eDC:$dc), (ins
  // eP:$ptr, eD:$mod)
  // dc at output position 2, mod at input position 1 → absolute OpIdx 4
  // Tied: dc (OpIdx=2) = mod.sub_dim_count (OpIdx=4)
  // ========================================================================
  case AIE4::LDA_2D_dml_lda_scalar_L:
  case AIE4::LDA_2D_dms_lda_scalar:
  case AIE4::LDA_2D_s16:
  case AIE4::LDA_2D_s8:
  case AIE4::LDA_2D_u16:
  case AIE4::LDA_2D_u8:
  case AIE4::LDA_TM_2D:
  case AIE4::VLDA_2D_128:
  case AIE4::VLDA_2D_CONV_fp32_bf16_dmx_lda_ups_f16:
  case AIE4::VLDA_2D_CONV_fp32_bf16_dmy_lda_ups_f16_mDM_imm:
  case AIE4::VLDA_2D_CONV_fp32_fp16_dmx_lda_ups_f16:
  case AIE4::VLDA_2D_CONV_fp32_fp16_dmy_lda_ups_f16_mDM_imm:
  case AIE4::VLDA_2D_CONV_fp8_fp4:
  case AIE4::VLDA_2D_dml_lda2_scalar_xeg:
  case AIE4::VLDA_2D_dmw_lda_w:
  case AIE4::VLDA_2D_dmx_lda_x:
  case AIE4::VLDA_2D_dmy_lda_cm_mCM_imm:
  case AIE4::VLDA_2D_dmy_lda_y:
  case AIE4::VLDB_2D_128:
  case AIE4::VLD_2D_128_pseudo:
  case AIE4::VLD_2D_w_pseudo:
  case AIE4::VLD_2D_x_pseudo:
  case AIE4::VLD_2D_y_pseudo:
  case AIE4::VLDB_2D_CONV_fp8_fp4_dmx_ldb_conv_fp4:
  case AIE4::VLDB_2D_CONV_fp8_fp4_dmx_ldb_conv_fp4z:
  case AIE4::VLDB_2D_UNPACK_2x_dmw_ldb_unpack_unpackSign0:
  case AIE4::VLDB_2D_UNPACK_2x_dmw_ldb_unpack_unpackSign1:
  case AIE4::VLDB_2D_UNPACK_2x_dmx_ldb_unpack_unpackSign0:
  case AIE4::VLDB_2D_UNPACK_2x_dmx_ldb_unpack_unpackSign1:
  case AIE4::VLDB_2D_UNPACK_4x_dmw_ldb_unpack_4x_unpackSign0:
  case AIE4::VLDB_2D_UNPACK_4x_dmw_ldb_unpack_4x_unpackSign1:
  case AIE4::VLDB_2D_UNPACK_8x_dmv_ldb_unpack_8x_unpackSign0:
  case AIE4::VLDB_2D_UNPACK_8x_dmv_ldb_unpack_8x_unpackSign1:
  case AIE4::VLDB_2D_dmw_ldb:
  case AIE4::VLDB_2D_dmx_ldb_x:
  case AIE4::VLDB_2D_dmy_ldb_q:
  case AIE4::VLDB_2D_dmy_ldb_y:
    return {TiedRegOperands{
        /*DstOps=*/{{/*OpIdx=*/2, /*SubRegIdx=*/AIE4::sub_dim_count}},
        /*SrcOp=*/{{/*OpIdx=*/4, /*SubRegIdx=*/AIE4::NoSubRegister,
                    /*SubRegsSplit=*/Split2DReg}}}};

  // ========================================================================
  // Signature: (outs eP:$ptr_out, eDC:$dc), (ins c5u:$dst, eP:$ptr, eD:$mod)
  // dc at output position 1, mod at input position 2 → absolute OpIdx 4
  // Tied: dc (OpIdx=1) = mod.sub_dim_count (OpIdx=4)
  // ========================================================================
  case AIE4::VLDB_2D_UNPACK_2x_dmx_ldb_unpack_z_unpackSign0:
  case AIE4::VLDB_2D_UNPACK_2x_dmx_ldb_unpack_z_unpackSign1:
  case AIE4::VLDB_2D_UNPACK_4x_dmw_ldb_unpack_4x_z_unpackSign0:
  case AIE4::VLDB_2D_UNPACK_4x_dmw_ldb_unpack_4x_z_unpackSign1:
  case AIE4::VLDB_2D_UNPACK_8x_dmv_ldb_unpack_8x_z_unpackSign0:
  case AIE4::VLDB_2D_UNPACK_8x_dmv_ldb_unpack_8x_z_unpackSign1:
    return {TiedRegOperands{
        /*DstOps=*/{{/*OpIdx=*/1, /*SubRegIdx=*/AIE4::sub_dim_count}},
        /*SrcOp=*/{{/*OpIdx=*/4, /*SubRegIdx=*/AIE4::NoSubRegister,
                    /*SubRegsSplit=*/Split2DReg}}}};

  // ========================================================================
  // Signature: (outs eP:$ptr_out, eDC:$dc), (ins eP:$ptr, eD:$mod)
  // dc at output position 1, mod at input position 1 → absolute OpIdx 3
  // Tied: dc (OpIdx=1) = mod.sub_dim_count (OpIdx=3)
  // ========================================================================
  case AIE4::VLDB_2D_dmy_ldb_zz0_fp8:
  case AIE4::VLDB_2D_dmy_ldb_zz0_int:
    return {TiedRegOperands{
        /*DstOps=*/{{/*OpIdx=*/1, /*SubRegIdx=*/AIE4::sub_dim_count}},
        /*SrcOp=*/{{/*OpIdx=*/3, /*SubRegIdx=*/AIE4::NoSubRegister,
                    /*SubRegsSplit=*/Split2DReg}}}};

  // ========================================================================
  // STD_2D_STORE: Standard 2D Store Instructions (22 instructions)
  // Signature: (outs eP:$ptr_out, eDC:$dc), (ins SRC:$src, eP:$ptr, eD:$mod)
  // dc at output position 1, mod at input position 2 → absolute OpIdx 4
  // Tied: dc (OpIdx=1) = mod.sub_dim_count (OpIdx=4)
  // ========================================================================
  case AIE4::ST_2D_dml_sts_scalar:
  case AIE4::ST_2D_dms_sts_scalar:
  case AIE4::ST_2D_s16:
  case AIE4::ST_2D_s8:
  case AIE4::ST_TM_2D:
  case AIE4::VST_2D_128:
  case AIE4::VST_2D_CONV_bf16_fp32_dmw_sts_srs_bf16_x:
  case AIE4::VST_2D_CONV_bf16_fp32_dmx_sts_srs_bf16_y:
  case AIE4::VST_2D_CONV_bf16_fp32_dmy_sts_srs_bf16_mDM_imm:
  case AIE4::VST_2D_CONV_fp16_fp32_dmw_sts_srs_fp16_x:
  case AIE4::VST_2D_CONV_fp16_fp32_dmx_sts_srs_fp16_y:
  case AIE4::VST_2D_CONV_fp16_fp32_dmy_sts_srs_fp16_mDM_imm:
  case AIE4::VST_2D_CONV_fp8_fp16:
  case AIE4::VST_2D_PACK_dmw_sts_pack_packSign0:
  case AIE4::VST_2D_PACK_dmw_sts_pack_packSign1:
  case AIE4::VST_2D_PACK_dmx_sts_pack_packSign0:
  case AIE4::VST_2D_PACK_dmx_sts_pack_packSign1:
  case AIE4::VST_2D_dmw_sts_w:
  case AIE4::VST_2D_dmx_sts_x:
  case AIE4::VST_2D_dmy_sts_cm_mCM_imm:
  case AIE4::VST_2D_dmy_sts_y:
    return {TiedRegOperands{
        /*DstOps=*/{{/*OpIdx=*/1, /*SubRegIdx=*/AIE4::sub_dim_count}},
        /*SrcOp=*/{{/*OpIdx=*/4, /*SubRegIdx=*/AIE4::NoSubRegister,
                    /*SubRegsSplit=*/Split2DReg}}}};

  // ========================================================================
  // STD_2D_STORE: Stores with eS:$i operand (5 instructions)
  // Signature: (outs eP:$ptr_out, eDC:$dc), (ins SRC:$src, eS:$i, eP:$ptr,
  // eD:$mod)
  // dc at output position 1, mod at input position 3 → absolute OpIdx 5
  // Tied: dc (OpIdx=1) = mod.sub_dim_count (OpIdx=5)
  // ========================================================================
  case AIE4::VST_2D_CONV_fp4_fp32_dmv_sts_srs_fp4_y:
  case AIE4::VST_2D_CONV_fp4_fp32_dmw_sts_srs_fp4_mDM_imm:
  case AIE4::VST_2D_CONV_fp8_bf16:
  case AIE4::VST_2D_CONV_fp8_fp32_dmw_sts_srs_fp8_y:
  case AIE4::VST_2D_CONV_fp8_fp32_dmx_sts_srs_fp8_mDM_imm:
    return {TiedRegOperands{
        /*DstOps=*/{{/*OpIdx=*/1, /*SubRegIdx=*/AIE4::sub_dim_count}},
        /*SrcOp=*/{{/*OpIdx=*/5, /*SubRegIdx=*/AIE4::NoSubRegister,
                    /*SubRegsSplit=*/Split2DReg}}}};

  // ========================================================================
  // STD_2D_STORE: Stores with extra operands (mod at OpIdx 5) (34 instructions)
  // Signature: (outs eP:$ptr_out, eDC:$dc), (ins SRC:$src, ..., eP:$ptr,
  // eD:$mod)
  // dc at output position 1, mod at input position 4 → absolute OpIdx 5
  // Tied: dc (OpIdx=1) = mod.sub_dim_count (OpIdx=5)
  // ========================================================================
  case AIE4::VST_2D_CONV_i16_bf16_srsSign0:
  case AIE4::VST_2D_CONV_i16_bf16_srsSign1:
  case AIE4::VST_2D_CONV_i16_fp16_srsSign0:
  case AIE4::VST_2D_CONV_i16_fp16_srsSign1:
  case AIE4::VST_2D_CONV_i16_fp32_srsSign0:
  case AIE4::VST_2D_CONV_i16_fp32_srsSign1:
  case AIE4::VST_2D_CONV_i32_fp32_srsSign0:
  case AIE4::VST_2D_CONV_i32_fp32_srsSign1:
  case AIE4::VST_2D_CONV_i4_bf16_srsSign0:
  case AIE4::VST_2D_CONV_i4_bf16_srsSign1:
  case AIE4::VST_2D_CONV_i4_fp16_srsSign0:
  case AIE4::VST_2D_CONV_i4_fp16_srsSign1:
  case AIE4::VST_2D_CONV_i4_fp32_srsSign0:
  case AIE4::VST_2D_CONV_i4_fp32_srsSign1:
  case AIE4::VST_2D_CONV_i8_bf16_srsSign0:
  case AIE4::VST_2D_CONV_i8_bf16_srsSign1:
  case AIE4::VST_2D_CONV_i8_fp16_srsSign0:
  case AIE4::VST_2D_CONV_i8_fp16_srsSign1:
  case AIE4::VST_2D_CONV_i8_fp32_srsSign0:
  case AIE4::VST_2D_CONV_i8_fp32_srsSign1:
  case AIE4::VST_2D_SRS_2x_dmw_sts_srs_x_srsSign0:
  case AIE4::VST_2D_SRS_2x_dmw_sts_srs_x_srsSign1:
  case AIE4::VST_2D_SRS_2x_dmx_sts_srs_y_srsSign0:
  case AIE4::VST_2D_SRS_2x_dmx_sts_srs_y_srsSign1:
  case AIE4::VST_2D_SRS_2x_dmy_sts_srs_dm_mDM_imm_srsSign0:
  case AIE4::VST_2D_SRS_2x_dmy_sts_srs_dm_mDM_imm_srsSign1:
  case AIE4::VST_2D_SRS_4x_dmw_sts_srs_y_srsSign0:
  case AIE4::VST_2D_SRS_4x_dmw_sts_srs_y_srsSign1:
  case AIE4::VST_2D_SRS_4x_dmx_sts_srs_dm_mDM_imm_srsSign0:
  case AIE4::VST_2D_SRS_4x_dmx_sts_srs_dm_mDM_imm_srsSign1:
  case AIE4::VST_2D_SRS_8x_dmv_sts_srs_y_srsSign0:
  case AIE4::VST_2D_SRS_8x_dmv_sts_srs_y_srsSign1:
  case AIE4::VST_2D_SRS_8x_dmw_sts_srs_dm_mDM_imm_srsSign0:
  case AIE4::VST_2D_SRS_8x_dmw_sts_srs_dm_mDM_imm_srsSign1:
    return {TiedRegOperands{
        /*DstOps=*/{{/*OpIdx=*/1, /*SubRegIdx=*/AIE4::sub_dim_count}},
        /*SrcOp=*/{{/*OpIdx=*/5, /*SubRegIdx=*/AIE4::NoSubRegister,
                    /*SubRegsSplit=*/Split2DReg}}}};

  // ========================================================================
  // STD_3D_LOAD: Standard 3D Load Instructions (41 instructions)
  // Signature: (outs DST:$dst, eP:$ptr_out, eDCL:$dcl, eDCH:$dch), (ins
  // eP:$ptr, eDS:$mod)
  // dcl at output position 2, dch at position 3, mod at
  // input position 1 → absolute OpIdx 5
  // Tied: dcl (OpIdx=2) = mod.sub_dim_count,
  //       dch (OpIdx=3) = mod.sub_hi_dim_then_sub_dim_count (OpIdx=5)
  // ========================================================================
  case AIE4::LDA_3D_dml_lda_scalar_L:
  case AIE4::LDA_3D_dms_lda_scalar:
  case AIE4::LDA_3D_s16:
  case AIE4::LDA_3D_s8:
  case AIE4::LDA_3D_u16:
  case AIE4::LDA_3D_u8:
  case AIE4::LDA_TM_3D:
  case AIE4::VLDA_3D_128:
  case AIE4::VLDA_3D_CONV_fp32_bf16_dmx_lda_ups_f16:
  case AIE4::VLDA_3D_CONV_fp32_bf16_dmy_lda_ups_f16_mDM_imm:
  case AIE4::VLDA_3D_CONV_fp32_fp16_dmx_lda_ups_f16:
  case AIE4::VLDA_3D_CONV_fp32_fp16_dmy_lda_ups_f16_mDM_imm:
  case AIE4::VLDA_3D_CONV_fp8_fp4:
  case AIE4::VLDA_3D_dml_lda2_scalar_xeg:
  case AIE4::VLDA_3D_dmw_lda_w:
  case AIE4::VLDA_3D_dmx_lda_x:
  case AIE4::VLDA_3D_dmy_lda_cm_mCM_imm:
  case AIE4::VLDA_3D_dmy_lda_y:
  case AIE4::VLDB_3D_128:
  case AIE4::VLD_3D_128_pseudo:
  case AIE4::VLD_3D_w_pseudo:
  case AIE4::VLD_3D_x_pseudo:
  case AIE4::VLD_3D_y_pseudo:
  case AIE4::VLDB_3D_CONV_fp8_fp4_dmx_ldb_conv_fp4:
  case AIE4::VLDB_3D_CONV_fp8_fp4_dmx_ldb_conv_fp4z:
  case AIE4::VLDB_3D_UNPACK_2x_dmw_ldb_unpack_unpackSign0:
  case AIE4::VLDB_3D_UNPACK_2x_dmw_ldb_unpack_unpackSign1:
  case AIE4::VLDB_3D_UNPACK_2x_dmx_ldb_unpack_unpackSign0:
  case AIE4::VLDB_3D_UNPACK_2x_dmx_ldb_unpack_unpackSign1:
  case AIE4::VLDB_3D_UNPACK_4x_dmw_ldb_unpack_4x_unpackSign0:
  case AIE4::VLDB_3D_UNPACK_4x_dmw_ldb_unpack_4x_unpackSign1:
  case AIE4::VLDB_3D_UNPACK_8x_dmv_ldb_unpack_8x_unpackSign0:
  case AIE4::VLDB_3D_UNPACK_8x_dmv_ldb_unpack_8x_unpackSign1:
  case AIE4::VLDB_3D_dmw_ldb:
  case AIE4::VLDB_3D_dmx_ldb_x:
  case AIE4::VLDB_3D_dmy_ldb_q:
  case AIE4::VLDB_3D_dmy_ldb_y:
    return {TiedRegOperands{
        /*DstOps=*/{
            {/*OpIdx=*/2, /*SubRegIdx=*/AIE4::sub_dim_count},
            {/*OpIdx=*/3, /*SubRegIdx=*/AIE4::sub_hi_dim_then_sub_dim_count}},
        /*SrcOp=*/{{/*OpIdx=*/5, /*SubRegIdx=*/AIE4::NoSubRegister,
                    /*SubRegsSplit=*/Split3DReg}}}};

  // ========================================================================
  // Signature: (outs eP:$ptr_out, eDCL:$dcl, eDCH:$dch), (ins c5u:$dst,
  // eP:$ptr, eDS:$mod)
  // dcl at output position 1, dch at position 2, mod at
  // input position 2 → absolute OpIdx 5
  // Tied: dcl (OpIdx=1) = mod.sub_dim_count,
  //       dch (OpIdx=2) = mod.sub_hi_dim_then_sub_dim_count (OpIdx=5)
  // ========================================================================
  case AIE4::VLDB_3D_UNPACK_2x_dmx_ldb_unpack_z_unpackSign0:
  case AIE4::VLDB_3D_UNPACK_2x_dmx_ldb_unpack_z_unpackSign1:
  case AIE4::VLDB_3D_UNPACK_4x_dmw_ldb_unpack_4x_z_unpackSign0:
  case AIE4::VLDB_3D_UNPACK_4x_dmw_ldb_unpack_4x_z_unpackSign1:
  case AIE4::VLDB_3D_UNPACK_8x_dmv_ldb_unpack_8x_z_unpackSign0:
  case AIE4::VLDB_3D_UNPACK_8x_dmv_ldb_unpack_8x_z_unpackSign1:
    return {TiedRegOperands{
        /*DstOps=*/{
            {/*OpIdx=*/1, /*SubRegIdx=*/AIE4::sub_dim_count},
            {/*OpIdx=*/2, /*SubRegIdx=*/AIE4::sub_hi_dim_then_sub_dim_count}},
        /*SrcOp=*/{{/*OpIdx=*/5, /*SubRegIdx=*/AIE4::NoSubRegister,
                    /*SubRegsSplit=*/Split3DReg}}}};

  // ========================================================================
  // Signature: (outs eP:$ptr_out, eDCL:$dcl, eDCH:$dch), (ins eP:$ptr,
  // eDS:$mod)
  // dcl at output position 1, dch at position 2, mod at input
  // position 1 → absolute OpIdx 4
  // Tied: dcl (OpIdx=1) = mod.sub_dim_count,
  //       dch (OpIdx=2) = mod.sub_hi_dim_then_sub_dim_count (OpIdx=4)
  // ========================================================================
  case AIE4::VLDB_3D_dmy_ldb_zz0_fp8:
  case AIE4::VLDB_3D_dmy_ldb_zz0_int:
    return {TiedRegOperands{
        /*DstOps=*/{
            {/*OpIdx=*/1, /*SubRegIdx=*/AIE4::sub_dim_count},
            {/*OpIdx=*/2, /*SubRegIdx=*/AIE4::sub_hi_dim_then_sub_dim_count}},
        /*SrcOp=*/{{/*OpIdx=*/4, /*SubRegIdx=*/AIE4::NoSubRegister,
                    /*SubRegsSplit=*/Split3DReg}}}};

  // ========================================================================
  // STD_3D_STORE: Standard 3D Store Instructions (22 instructions)
  // Signature: (outs eP:$ptr_out, eDCL:$dcl, eDCH:$dch), (ins SRC:$src,
  // eP:$ptr, eDS:$mod)
  // dcl at output position 1, dch at position 2, mod at
  // input position 2 → absolute OpIdx 5
  // Tied: dcl (OpIdx=1) = mod.sub_dim_count,
  //       dch (OpIdx=2) = mod.sub_hi_dim_then_sub_dim_count (OpIdx=5)
  // ========================================================================
  case AIE4::ST_3D_dml_sts_scalar:
  case AIE4::ST_3D_dms_sts_scalar:
  case AIE4::ST_3D_s16:
  case AIE4::ST_3D_s8:
  case AIE4::ST_TM_3D:
  case AIE4::VST_3D_128:
  case AIE4::VST_3D_CONV_bf16_fp32_dmw_sts_srs_bf16_x:
  case AIE4::VST_3D_CONV_bf16_fp32_dmx_sts_srs_bf16_y:
  case AIE4::VST_3D_CONV_bf16_fp32_dmy_sts_srs_bf16_mDM_imm:
  case AIE4::VST_3D_CONV_fp16_fp32_dmw_sts_srs_fp16_x:
  case AIE4::VST_3D_CONV_fp16_fp32_dmx_sts_srs_fp16_y:
  case AIE4::VST_3D_CONV_fp16_fp32_dmy_sts_srs_fp16_mDM_imm:
  case AIE4::VST_3D_CONV_fp8_fp16:
  case AIE4::VST_3D_PACK_dmw_sts_pack_packSign0:
  case AIE4::VST_3D_PACK_dmw_sts_pack_packSign1:
  case AIE4::VST_3D_PACK_dmx_sts_pack_packSign0:
  case AIE4::VST_3D_PACK_dmx_sts_pack_packSign1:
  case AIE4::VST_3D_dmw_sts_w:
  case AIE4::VST_3D_dmx_sts_x:
  case AIE4::VST_3D_dmy_sts_cm_mCM_imm:
  case AIE4::VST_3D_dmy_sts_y:
    return {TiedRegOperands{
        /*DstOps=*/{
            {/*OpIdx=*/1, /*SubRegIdx=*/AIE4::sub_dim_count},
            {/*OpIdx=*/2, /*SubRegIdx=*/AIE4::sub_hi_dim_then_sub_dim_count}},
        /*SrcOp=*/{{/*OpIdx=*/5, /*SubRegIdx=*/AIE4::NoSubRegister,
                    /*SubRegsSplit=*/Split3DReg}}}};

  // ========================================================================
  // STD_3D_STORE: Stores with eS:$i operand (5 instructions)
  // Signature: (outs eP:$ptr_out, eDCL:$dcl, eDCH:$dch), (ins SRC:$src, eS:$i,
  // eP:$ptr, eDS:$mod)
  // dcl at output position 1, dch at position 2, mod at
  // input position 3 → absolute OpIdx 6
  // Tied: dcl (OpIdx=1) = mod.sub_dim_count,
  //       dch (OpIdx=2) = mod.sub_hi_dim_then_sub_dim_count (OpIdx=6)
  // ========================================================================
  case AIE4::VST_3D_CONV_fp4_fp32_dmv_sts_srs_fp4_y:
  case AIE4::VST_3D_CONV_fp4_fp32_dmw_sts_srs_fp4_mDM_imm:
  case AIE4::VST_3D_CONV_fp8_bf16:
  case AIE4::VST_3D_CONV_fp8_fp32_dmw_sts_srs_fp8_y:
  case AIE4::VST_3D_CONV_fp8_fp32_dmx_sts_srs_fp8_mDM_imm:
    return {TiedRegOperands{
        /*DstOps=*/{
            {/*OpIdx=*/1, /*SubRegIdx=*/AIE4::sub_dim_count},
            {/*OpIdx=*/2, /*SubRegIdx=*/AIE4::sub_hi_dim_then_sub_dim_count}},
        /*SrcOp=*/{{/*OpIdx=*/6, /*SubRegIdx=*/AIE4::NoSubRegister,
                    /*SubRegsSplit=*/Split3DReg}}}};

  // ========================================================================
  // STD_3D_STORE: Stores with extra operands (mod at OpIdx 6) (34 instructions)
  // Signature: (outs eP:$ptr_out, eDCL:$dcl, eDCH:$dch), (ins SRC:$src, ...,
  // eP:$ptr, eDS:$mod)
  // dcl at output position 1, dch at position 2, mod at
  // input position 4 → absolute OpIdx 6
  // Tied: dcl (OpIdx=1) = mod.sub_dim_count,
  //       dch (OpIdx=2) = mod.sub_hi_dim_then_sub_dim_count (OpIdx=6)
  // ========================================================================
  case AIE4::VST_3D_CONV_i16_bf16_srsSign0:
  case AIE4::VST_3D_CONV_i16_bf16_srsSign1:
  case AIE4::VST_3D_CONV_i16_fp16_srsSign0:
  case AIE4::VST_3D_CONV_i16_fp16_srsSign1:
  case AIE4::VST_3D_CONV_i16_fp32_srsSign0:
  case AIE4::VST_3D_CONV_i16_fp32_srsSign1:
  case AIE4::VST_3D_CONV_i32_fp32_srsSign0:
  case AIE4::VST_3D_CONV_i32_fp32_srsSign1:
  case AIE4::VST_3D_CONV_i4_bf16_srsSign0:
  case AIE4::VST_3D_CONV_i4_bf16_srsSign1:
  case AIE4::VST_3D_CONV_i4_fp16_srsSign0:
  case AIE4::VST_3D_CONV_i4_fp16_srsSign1:
  case AIE4::VST_3D_CONV_i4_fp32_srsSign0:
  case AIE4::VST_3D_CONV_i4_fp32_srsSign1:
  case AIE4::VST_3D_CONV_i8_bf16_srsSign0:
  case AIE4::VST_3D_CONV_i8_bf16_srsSign1:
  case AIE4::VST_3D_CONV_i8_fp16_srsSign0:
  case AIE4::VST_3D_CONV_i8_fp16_srsSign1:
  case AIE4::VST_3D_CONV_i8_fp32_srsSign0:
  case AIE4::VST_3D_CONV_i8_fp32_srsSign1:
  case AIE4::VST_3D_SRS_2x_dmw_sts_srs_x_srsSign0:
  case AIE4::VST_3D_SRS_2x_dmw_sts_srs_x_srsSign1:
  case AIE4::VST_3D_SRS_2x_dmx_sts_srs_y_srsSign0:
  case AIE4::VST_3D_SRS_2x_dmx_sts_srs_y_srsSign1:
  case AIE4::VST_3D_SRS_2x_dmy_sts_srs_dm_mDM_imm_srsSign0:
  case AIE4::VST_3D_SRS_2x_dmy_sts_srs_dm_mDM_imm_srsSign1:
  case AIE4::VST_3D_SRS_4x_dmw_sts_srs_y_srsSign0:
  case AIE4::VST_3D_SRS_4x_dmw_sts_srs_y_srsSign1:
  case AIE4::VST_3D_SRS_4x_dmx_sts_srs_dm_mDM_imm_srsSign0:
  case AIE4::VST_3D_SRS_4x_dmx_sts_srs_dm_mDM_imm_srsSign1:
  case AIE4::VST_3D_SRS_8x_dmv_sts_srs_y_srsSign0:
  case AIE4::VST_3D_SRS_8x_dmv_sts_srs_y_srsSign1:
  case AIE4::VST_3D_SRS_8x_dmw_sts_srs_dm_mDM_imm_srsSign0:
  case AIE4::VST_3D_SRS_8x_dmw_sts_srs_dm_mDM_imm_srsSign1:
    return {TiedRegOperands{
        /*DstOps=*/{
            {/*OpIdx=*/1, /*SubRegIdx=*/AIE4::sub_dim_count},
            {/*OpIdx=*/2, /*SubRegIdx=*/AIE4::sub_hi_dim_then_sub_dim_count}},
        /*SrcOp=*/{{/*OpIdx=*/6, /*SubRegIdx=*/AIE4::NoSubRegister,
                    /*SubRegsSplit=*/Split3DReg}}}};

  // ========================================================================
  // UPS_2D_LOAD: 2D UPS Load Instructions with base operand (10 instructions)
  // Signature: (outs DST:$dst, eP:$ptr_out, eDC:$dc), (ins eS:$base, eP:$ptr,
  // eD:$mod)
  // dc at output position 2, mod at input position 2 → absolute OpIdx 5
  // Tied: dc (OpIdx=2) = mod.sub_dim_count (OpIdx=5)
  // ========================================================================
  case AIE4::VLDA_2D_UPS_2x_dmw_lda_ups_w2b_upsSign0:
  case AIE4::VLDA_2D_UPS_2x_dmw_lda_ups_w2b_upsSign1:
  case AIE4::VLDA_2D_UPS_2x_dmx_lda_ups_x2c_upsSign0:
  case AIE4::VLDA_2D_UPS_2x_dmx_lda_ups_x2c_upsSign1:
  case AIE4::VLDA_2D_UPS_2x_dmy_lda_ups_y2d_mDM_imm_upsSign0:
  case AIE4::VLDA_2D_UPS_2x_dmy_lda_ups_y2d_mDM_imm_upsSign1:
  case AIE4::VLDA_2D_UPS_4x_dmw_lda_ups_w2c_upsSign0:
  case AIE4::VLDA_2D_UPS_4x_dmw_lda_ups_w2c_upsSign1:
  case AIE4::VLDA_2D_UPS_4x_dmx_lda_ups_x2d_mDM_imm_upsSign0:
  case AIE4::VLDA_2D_UPS_4x_dmx_lda_ups_x2d_mDM_imm_upsSign1:
    return {TiedRegOperands{
        /*DstOps=*/{{/*OpIdx=*/2, /*SubRegIdx=*/AIE4::sub_dim_count}},
        /*SrcOp=*/{{/*OpIdx=*/5, /*SubRegIdx=*/AIE4::NoSubRegister,
                    /*SubRegsSplit=*/Split2DReg}}}};

  // ========================================================================
  // UPS_3D_LOAD: 3D UPS Load Instructions with base operand (10 instructions)
  // Signature: (outs DST:$dst, eP:$ptr_out, eDCL:$dcl, eDCH:$dch), (ins
  // eS:$base, eP:$ptr, eDS:$mod)
  // dcl at output position 2, dch at position 3,
  // mod at input position 2 → absolute OpIdx 6
  // Tied: dcl (OpIdx=2) = mod.sub_dim_count,
  //       dch (OpIdx=3) = mod.sub_hi_dim_then_sub_dim_count (OpIdx=6)
  // ========================================================================
  case AIE4::VLDA_3D_UPS_2x_dmw_lda_ups_w2b_upsSign0:
  case AIE4::VLDA_3D_UPS_2x_dmw_lda_ups_w2b_upsSign1:
  case AIE4::VLDA_3D_UPS_2x_dmx_lda_ups_x2c_upsSign0:
  case AIE4::VLDA_3D_UPS_2x_dmx_lda_ups_x2c_upsSign1:
  case AIE4::VLDA_3D_UPS_2x_dmy_lda_ups_y2d_mDM_imm_upsSign0:
  case AIE4::VLDA_3D_UPS_2x_dmy_lda_ups_y2d_mDM_imm_upsSign1:
  case AIE4::VLDA_3D_UPS_4x_dmw_lda_ups_w2c_upsSign0:
  case AIE4::VLDA_3D_UPS_4x_dmw_lda_ups_w2c_upsSign1:
  case AIE4::VLDA_3D_UPS_4x_dmx_lda_ups_x2d_mDM_imm_upsSign0:
  case AIE4::VLDA_3D_UPS_4x_dmx_lda_ups_x2d_mDM_imm_upsSign1:
    return {TiedRegOperands{
        /*DstOps=*/{
            {/*OpIdx=*/2, /*SubRegIdx=*/AIE4::sub_dim_count},
            {/*OpIdx=*/3, /*SubRegIdx=*/AIE4::sub_hi_dim_then_sub_dim_count}},
        /*SrcOp=*/{{/*OpIdx=*/6, /*SubRegIdx=*/AIE4::NoSubRegister,
                    /*SubRegsSplit=*/Split3DReg}}}};

  // ========================================================================
  // PADD_2D: 2D Pointer Increment Instructions (4 instructions)
  // Signature: (outs eP:$ptr_out, eDC:$dc), (ins eP:$ptr, eD:$mod)
  // dc at output position 1, mod at input position 1 → absolute OpIdx 3
  // Tied: dc (OpIdx=1) = mod.sub_dim_count (OpIdx=3)
  // ========================================================================
  case AIE4::PADDA_2D:
  case AIE4::PADDB_2D:
  case AIE4::PADDS_2D:
  case AIE4::PADD_2D_pseudo:
    return {TiedRegOperands{
        /*DstOps=*/{{/*OpIdx=*/1, /*SubRegIdx=*/AIE4::sub_dim_count}},
        /*SrcOp=*/{{/*OpIdx=*/3, /*SubRegIdx=*/AIE4::NoSubRegister,
                    /*SubRegsSplit=*/Split2DReg}}}};

  // ========================================================================
  // PADD_3D: 3D Pointer Increment Instructions (4 instructions)
  // Signature: (outs eP:$ptr_out, eDCL:$dcl, eDCH:$dch), (ins eP:$ptr,
  // eDS:$mod) dcl at output position 1, dch at position 2, mod at input
  // position 1 → absolute OpIdx 4
  // Tied: dcl (OpIdx=1) = mod.sub_dim_count,
  //       dch (OpIdx=2) = mod.sub_hi_dim_then_sub_dim_count (OpIdx=4)
  // ========================================================================
  case AIE4::PADDA_3D:
  case AIE4::PADDB_3D:
  case AIE4::PADDS_3D:
  case AIE4::PADD_3D_pseudo:
    return {TiedRegOperands{
        /*DstOps=*/{
            {/*OpIdx=*/1, /*SubRegIdx=*/AIE4::sub_dim_count},
            {/*OpIdx=*/2, /*SubRegIdx=*/AIE4::sub_hi_dim_then_sub_dim_count}},
        /*SrcOp=*/{{/*OpIdx=*/4, /*SubRegIdx=*/AIE4::NoSubRegister,
                    /*SubRegsSplit=*/Split3DReg}}}};

  // ========================================================================
  // IDX_2D_LOAD
  // Pattern: (outs eI:$dst_out, eP:$ptr_out, eDC:$dc, ...), (ins eI:$dst,
  // eP:$ptr, eD:$mod, ...)
  // Tied dc=mod.sub_dim_count
  // ========================================================================
  // dc at OpIdx=2, mod at OpIdx=5 (9 instructions)
  case AIE4::VLDB_2D_CONV_fp8_fp4_dmx_ldb_conv_fp4zi_mI_idx_pm_E5:
  case AIE4::VLDB_2D_UNPACK_2x_dmx_ldb_unpack_zi_mI_idx_pm_E5_unpackSign0:
  case AIE4::VLDB_2D_UNPACK_2x_dmx_ldb_unpack_zi_mI_idx_pm_E5_unpackSign1:
  case AIE4::VLDB_2D_UNPACK_4x_dmw_ldb_unpack_4x_zi_mI_idx_pm_E5_unpackSign0:
  case AIE4::VLDB_2D_UNPACK_4x_dmw_ldb_unpack_4x_zi_mI_idx_pm_E5_unpackSign1:
  case AIE4::VLDB_2D_UNPACK_8x_dmv_ldb_unpack_8x_zi_mI_idx_pm_E5_unpackSign0:
  case AIE4::VLDB_2D_UNPACK_8x_dmv_ldb_unpack_8x_zi_mI_idx_pm_E5_unpackSign1:
  case AIE4::VLDB_2D_dmy_ldb_zz_idx_fp8_mI_idx_pm_E5:
  case AIE4::VLDB_2D_dmy_ldb_zz_idx_int_mI_idx_pm_E5:
    return {TiedRegOperands{
        /*DstOps=*/{{/*OpIdx=*/2, /*SubRegIdx=*/AIE4::sub_dim_count}},
        /*SrcOp=*/{{/*OpIdx=*/5, /*SubRegIdx=*/AIE4::NoSubRegister,
                    /*SubRegsSplit=*/Split2DReg}}}};

  // dc at OpIdx=2, mod at OpIdx=6 (3 instructions)
  case AIE4::VLDA_2D_CONV_fp32_bf16_dmy_lda_ups_f16_idx_mDM_idx_mI_idx_pm_E5:
  case AIE4::VLDA_2D_CONV_fp32_fp16_dmy_lda_ups_f16_idx_mDM_idx_mI_idx_pm_E5:
  case AIE4::VLDA_2D_dmy_lda_cm_idx_mCM_idx_mI_idx_pm_E5:
    return {TiedRegOperands{
        /*DstOps=*/{{/*OpIdx=*/2, /*SubRegIdx=*/AIE4::sub_dim_count}},
        /*SrcOp=*/{{/*OpIdx=*/6, /*SubRegIdx=*/AIE4::NoSubRegister,
                    /*SubRegsSplit=*/Split2DReg}}}};

  // ========================================================================
  // IDX_2D_LOAD with idx_raw: dc=mod.sub_dim_count
  // Pattern: (outs eP:$ptr_out, eDC:$dc, ...), (ins eI:$dst, eP:$ptr, eD:$mod,
  // ...)
  // ========================================================================
  // dc at OpIdx=1, mod at OpIdx=4 (9 instructions)
  case AIE4::VLDB_2D_CONV_fp8_fp4_dmx_ldb_conv_fp4zi_mI_idx_raw_E5:
  case AIE4::VLDB_2D_UNPACK_2x_dmx_ldb_unpack_zi_mI_idx_raw_E5_unpackSign0:
  case AIE4::VLDB_2D_UNPACK_2x_dmx_ldb_unpack_zi_mI_idx_raw_E5_unpackSign1:
  case AIE4::VLDB_2D_UNPACK_4x_dmw_ldb_unpack_4x_zi_mI_idx_raw_E5_unpackSign0:
  case AIE4::VLDB_2D_UNPACK_4x_dmw_ldb_unpack_4x_zi_mI_idx_raw_E5_unpackSign1:
  case AIE4::VLDB_2D_UNPACK_8x_dmv_ldb_unpack_8x_zi_mI_idx_raw_E5_unpackSign0:
  case AIE4::VLDB_2D_UNPACK_8x_dmv_ldb_unpack_8x_zi_mI_idx_raw_E5_unpackSign1:
  case AIE4::VLDB_2D_dmy_ldb_zz_idx_fp8_mI_idx_raw_E5:
  case AIE4::VLDB_2D_dmy_ldb_zz_idx_int_mI_idx_raw_E5:
    return {TiedRegOperands{
        /*DstOps=*/{{/*OpIdx=*/1, /*SubRegIdx=*/AIE4::sub_dim_count}},
        /*SrcOp=*/{{/*OpIdx=*/4, /*SubRegIdx=*/AIE4::NoSubRegister,
                    /*SubRegsSplit=*/Split2DReg}}}};

  // dc at OpIdx=1, mod at OpIdx=5 (3 instructions)
  case AIE4::VLDA_2D_CONV_fp32_bf16_dmy_lda_ups_f16_idx_mDM_idx_mI_idx_raw_E5:
  case AIE4::VLDA_2D_CONV_fp32_fp16_dmy_lda_ups_f16_idx_mDM_idx_mI_idx_raw_E5:
  case AIE4::VLDA_2D_dmy_lda_cm_idx_mCM_idx_mI_idx_raw_E5:
    return {TiedRegOperands{
        /*DstOps=*/{{/*OpIdx=*/1, /*SubRegIdx=*/AIE4::sub_dim_count}},
        /*SrcOp=*/{{/*OpIdx=*/5, /*SubRegIdx=*/AIE4::NoSubRegister,
                    /*SubRegsSplit=*/Split2DReg}}}};

  // ========================================================================
  // IDX_2D_STORE with idx_pm: Has src_out tied
  // Pattern: (outs eI:$src_out, eP:$ptr_out, eDC:$dc), (ins eI:$src, eP:$ptr,
  // eD:$mod, ...)
  // Tied dc=mod.sub_dim_count
  // ========================================================================
  // dc at OpIdx=2, mod at OpIdx=5 (3 instructions)
  case AIE4::VST_2D_CONV_bf16_fp32_dmy_sts_srs_bf16_idx_mDM_idx_mI_idx_pm_ID:
  case AIE4::VST_2D_CONV_fp16_fp32_dmy_sts_srs_fp16_idx_mDM_idx_mI_idx_pm_ID:
  case AIE4::VST_2D_dmy_sts_cm_idx_mCM_idx_mI_idx_pm_ID:
    return {TiedRegOperands{
        /*DstOps=*/{{/*OpIdx=*/2, /*SubRegIdx=*/AIE4::sub_dim_count}},
        /*SrcOp=*/{{/*OpIdx=*/5, /*SubRegIdx=*/AIE4::NoSubRegister,
                    /*SubRegsSplit=*/Split2DReg}}}};

  // dc at OpIdx=2, mod at OpIdx=6 (2 instructions)
  case AIE4::VST_2D_CONV_fp4_fp32_dmw_sts_srs_fp4_idx_mDM_idx_mI_idx_pm_ID:
  case AIE4::VST_2D_CONV_fp8_fp32_dmx_sts_srs_fp8_idx_mDM_idx_mI_idx_pm_ID:
    return {TiedRegOperands{
        /*DstOps=*/{{/*OpIdx=*/2, /*SubRegIdx=*/AIE4::sub_dim_count}},
        /*SrcOp=*/{{/*OpIdx=*/6, /*SubRegIdx=*/AIE4::NoSubRegister,
                    /*SubRegsSplit=*/Split2DReg}}}};

  // dc at OpIdx=2, mod at OpIdx=6 (6 instructions)
  case AIE4::VST_2D_SRS_2x_dmy_sts_srs_dm_idx_mDM_idx_mI_idx_pm_ID_srsSign0:
  case AIE4::VST_2D_SRS_2x_dmy_sts_srs_dm_idx_mDM_idx_mI_idx_pm_ID_srsSign1:
  case AIE4::VST_2D_SRS_4x_dmx_sts_srs_dm_idx_mDM_idx_mI_idx_pm_ID_srsSign0:
  case AIE4::VST_2D_SRS_4x_dmx_sts_srs_dm_idx_mDM_idx_mI_idx_pm_ID_srsSign1:
  case AIE4::VST_2D_SRS_8x_dmw_sts_srs_dm_idx_mDM_idx_mI_idx_pm_ID_srsSign0:
  case AIE4::VST_2D_SRS_8x_dmw_sts_srs_dm_idx_mDM_idx_mI_idx_pm_ID_srsSign1:
    return {TiedRegOperands{
        /*DstOps=*/{{/*OpIdx=*/2, /*SubRegIdx=*/AIE4::sub_dim_count}},
        /*SrcOp=*/{{/*OpIdx=*/6, /*SubRegIdx=*/AIE4::NoSubRegister,
                    /*SubRegsSplit=*/Split2DReg}}}};

  // ========================================================================
  // IDX_2D_STORE with idx_raw: dc=mod.sub_dim_count
  // Pattern: (outs eP:$ptr_out, eDC:$dc), (ins eI:$src, eP:$ptr, eD:$mod, ...)
  // ========================================================================
  // dc at OpIdx=1, mod at OpIdx=4 (3 instructions)
  case AIE4::VST_2D_CONV_bf16_fp32_dmy_sts_srs_bf16_idx_mDM_idx_mI_idx_raw_ID:
  case AIE4::VST_2D_CONV_fp16_fp32_dmy_sts_srs_fp16_idx_mDM_idx_mI_idx_raw_ID:
  case AIE4::VST_2D_dmy_sts_cm_idx_mCM_idx_mI_idx_raw_ID:
    return {TiedRegOperands{
        /*DstOps=*/{{/*OpIdx=*/1, /*SubRegIdx=*/AIE4::sub_dim_count}},
        /*SrcOp=*/{{/*OpIdx=*/4, /*SubRegIdx=*/AIE4::NoSubRegister,
                    /*SubRegsSplit=*/Split2DReg}}}};

  // dc at OpIdx=1, mod at OpIdx=5 (2 instructions)
  case AIE4::VST_2D_CONV_fp4_fp32_dmw_sts_srs_fp4_idx_mDM_idx_mI_idx_raw_ID:
  case AIE4::VST_2D_CONV_fp8_fp32_dmx_sts_srs_fp8_idx_mDM_idx_mI_idx_raw_ID:
    return {TiedRegOperands{
        /*DstOps=*/{{/*OpIdx=*/1, /*SubRegIdx=*/AIE4::sub_dim_count}},
        /*SrcOp=*/{{/*OpIdx=*/5, /*SubRegIdx=*/AIE4::NoSubRegister,
                    /*SubRegsSplit=*/Split2DReg}}}};

  // dc at OpIdx=1, mod at OpIdx=5 (6 instructions)
  case AIE4::VST_2D_SRS_2x_dmy_sts_srs_dm_idx_mDM_idx_mI_idx_raw_ID_srsSign0:
  case AIE4::VST_2D_SRS_2x_dmy_sts_srs_dm_idx_mDM_idx_mI_idx_raw_ID_srsSign1:
  case AIE4::VST_2D_SRS_4x_dmx_sts_srs_dm_idx_mDM_idx_mI_idx_raw_ID_srsSign0:
  case AIE4::VST_2D_SRS_4x_dmx_sts_srs_dm_idx_mDM_idx_mI_idx_raw_ID_srsSign1:
  case AIE4::VST_2D_SRS_8x_dmw_sts_srs_dm_idx_mDM_idx_mI_idx_raw_ID_srsSign0:
  case AIE4::VST_2D_SRS_8x_dmw_sts_srs_dm_idx_mDM_idx_mI_idx_raw_ID_srsSign1:
    return {TiedRegOperands{
        /*DstOps=*/{{/*OpIdx=*/1, /*SubRegIdx=*/AIE4::sub_dim_count}},
        /*SrcOp=*/{{/*OpIdx=*/5, /*SubRegIdx=*/AIE4::NoSubRegister,
                    /*SubRegsSplit=*/Split2DReg}}}};

  // ========================================================================
  // IDX_3D_LOAD with idx_pm:
  // Pattern: (outs eI:$dst_out, eP:$ptr_out, eDCL:$dcl, eDCH:$dch, ...), (ins
  // eI:$dst, eP:$ptr, eDS:$mod, ...)
  // Tied dcl/dch=mod subregisters
  // ========================================================================
  // dcl at OpIdx=2, dch at OpIdx=3, mod at OpIdx=6 (9 instructions)
  case AIE4::VLDB_3D_CONV_fp8_fp4_dmx_ldb_conv_fp4zi_mI_idx_pm_E5:
  case AIE4::VLDB_3D_UNPACK_2x_dmx_ldb_unpack_zi_mI_idx_pm_E5_unpackSign0:
  case AIE4::VLDB_3D_UNPACK_2x_dmx_ldb_unpack_zi_mI_idx_pm_E5_unpackSign1:
  case AIE4::VLDB_3D_UNPACK_4x_dmw_ldb_unpack_4x_zi_mI_idx_pm_E5_unpackSign0:
  case AIE4::VLDB_3D_UNPACK_4x_dmw_ldb_unpack_4x_zi_mI_idx_pm_E5_unpackSign1:
  case AIE4::VLDB_3D_UNPACK_8x_dmv_ldb_unpack_8x_zi_mI_idx_pm_E5_unpackSign0:
  case AIE4::VLDB_3D_UNPACK_8x_dmv_ldb_unpack_8x_zi_mI_idx_pm_E5_unpackSign1:
  case AIE4::VLDB_3D_dmy_ldb_zz_idx_fp8_mI_idx_pm_E5:
  case AIE4::VLDB_3D_dmy_ldb_zz_idx_int_mI_idx_pm_E5:
    return {TiedRegOperands{
        /*DstOps=*/{
            {/*OpIdx=*/2, /*SubRegIdx=*/AIE4::sub_dim_count},
            {/*OpIdx=*/3, /*SubRegIdx=*/AIE4::sub_hi_dim_then_sub_dim_count}},
        /*SrcOp=*/{{/*OpIdx=*/6, /*SubRegIdx=*/AIE4::NoSubRegister,
                    /*SubRegsSplit=*/Split3DReg}}}};

  // dcl at OpIdx=2, dch at OpIdx=3, mod at OpIdx=7 (3 instructions)
  case AIE4::VLDA_3D_CONV_fp32_bf16_dmy_lda_ups_f16_idx_mDM_idx_mI_idx_pm_E5:
  case AIE4::VLDA_3D_CONV_fp32_fp16_dmy_lda_ups_f16_idx_mDM_idx_mI_idx_pm_E5:
  case AIE4::VLDA_3D_dmy_lda_cm_idx_mCM_idx_mI_idx_pm_E5:
    return {TiedRegOperands{
        /*DstOps=*/{
            {/*OpIdx=*/2, /*SubRegIdx=*/AIE4::sub_dim_count},
            {/*OpIdx=*/3, /*SubRegIdx=*/AIE4::sub_hi_dim_then_sub_dim_count}},
        /*SrcOp=*/{{/*OpIdx=*/7, /*SubRegIdx=*/AIE4::NoSubRegister,
                    /*SubRegsSplit=*/Split3DReg}}}};

  // ========================================================================
  // IDX_3D_LOAD with idx_raw: dcl/dch=mod subregisters
  // Pattern: (outs eP:$ptr_out, eDCL:$dcl, eDCH:$dch, ...), (ins eI:$dst,
  // eP:$ptr, eDS:$mod, ...)
  // ========================================================================
  // dcl at OpIdx=1, dch at OpIdx=2, mod at OpIdx=5 (9 instructions)
  case AIE4::VLDB_3D_CONV_fp8_fp4_dmx_ldb_conv_fp4zi_mI_idx_raw_E5:
  case AIE4::VLDB_3D_UNPACK_2x_dmx_ldb_unpack_zi_mI_idx_raw_E5_unpackSign0:
  case AIE4::VLDB_3D_UNPACK_2x_dmx_ldb_unpack_zi_mI_idx_raw_E5_unpackSign1:
  case AIE4::VLDB_3D_UNPACK_4x_dmw_ldb_unpack_4x_zi_mI_idx_raw_E5_unpackSign0:
  case AIE4::VLDB_3D_UNPACK_4x_dmw_ldb_unpack_4x_zi_mI_idx_raw_E5_unpackSign1:
  case AIE4::VLDB_3D_UNPACK_8x_dmv_ldb_unpack_8x_zi_mI_idx_raw_E5_unpackSign0:
  case AIE4::VLDB_3D_UNPACK_8x_dmv_ldb_unpack_8x_zi_mI_idx_raw_E5_unpackSign1:
  case AIE4::VLDB_3D_dmy_ldb_zz_idx_fp8_mI_idx_raw_E5:
  case AIE4::VLDB_3D_dmy_ldb_zz_idx_int_mI_idx_raw_E5:
    return {TiedRegOperands{
        /*DstOps=*/{
            {/*OpIdx=*/1, /*SubRegIdx=*/AIE4::sub_dim_count},
            {/*OpIdx=*/2, /*SubRegIdx=*/AIE4::sub_hi_dim_then_sub_dim_count}},
        /*SrcOp=*/{{/*OpIdx=*/5, /*SubRegIdx=*/AIE4::NoSubRegister,
                    /*SubRegsSplit=*/Split3DReg}}}};

  // dcl at OpIdx=1, dch at OpIdx=2, mod at OpIdx=6 (3 instructions)
  case AIE4::VLDA_3D_CONV_fp32_bf16_dmy_lda_ups_f16_idx_mDM_idx_mI_idx_raw_E5:
  case AIE4::VLDA_3D_CONV_fp32_fp16_dmy_lda_ups_f16_idx_mDM_idx_mI_idx_raw_E5:
  case AIE4::VLDA_3D_dmy_lda_cm_idx_mCM_idx_mI_idx_raw_E5:
    return {TiedRegOperands{
        /*DstOps=*/{
            {/*OpIdx=*/1, /*SubRegIdx=*/AIE4::sub_dim_count},
            {/*OpIdx=*/2, /*SubRegIdx=*/AIE4::sub_hi_dim_then_sub_dim_count}},
        /*SrcOp=*/{{/*OpIdx=*/6, /*SubRegIdx=*/AIE4::NoSubRegister,
                    /*SubRegsSplit=*/Split3DReg}}}};

  // ========================================================================
  // IDX_3D_STORE with idx_pm:
  // Pattern: (outs eI:$src_out, eP:$ptr_out, eDCL:$dcl, eDCH:$dch), (ins
  // eI:$src, eP:$ptr, eDS:$mod, ...)
  // Tied dcl/dch=mod subregisters
  // ========================================================================
  // dcl at OpIdx=2, dch at OpIdx=3, mod at OpIdx=6 (3 instructions)
  case AIE4::VST_3D_CONV_bf16_fp32_dmy_sts_srs_bf16_idx_mDM_idx_mI_idx_pm_ID:
  case AIE4::VST_3D_CONV_fp16_fp32_dmy_sts_srs_fp16_idx_mDM_idx_mI_idx_pm_ID:
  case AIE4::VST_3D_dmy_sts_cm_idx_mCM_idx_mI_idx_pm_ID:
    return {TiedRegOperands{
        /*DstOps=*/{
            {/*OpIdx=*/2, /*SubRegIdx=*/AIE4::sub_dim_count},
            {/*OpIdx=*/3, /*SubRegIdx=*/AIE4::sub_hi_dim_then_sub_dim_count}},
        /*SrcOp=*/{{/*OpIdx=*/6, /*SubRegIdx=*/AIE4::NoSubRegister,
                    /*SubRegsSplit=*/Split3DReg}}}};

  // dcl at OpIdx=2, dch at OpIdx=3, mod at OpIdx=7 (2 instructions)
  case AIE4::VST_3D_CONV_fp4_fp32_dmw_sts_srs_fp4_idx_mDM_idx_mI_idx_pm_ID:
  case AIE4::VST_3D_CONV_fp8_fp32_dmx_sts_srs_fp8_idx_mDM_idx_mI_idx_pm_ID:
    return {TiedRegOperands{
        /*DstOps=*/{
            {/*OpIdx=*/2, /*SubRegIdx=*/AIE4::sub_dim_count},
            {/*OpIdx=*/3, /*SubRegIdx=*/AIE4::sub_hi_dim_then_sub_dim_count}},
        /*SrcOp=*/{{/*OpIdx=*/7, /*SubRegIdx=*/AIE4::NoSubRegister,
                    /*SubRegsSplit=*/Split3DReg}}}};

  // dcl at OpIdx=2, dch at OpIdx=3, mod at OpIdx=7 (6 instructions)
  case AIE4::VST_3D_SRS_2x_dmy_sts_srs_dm_idx_mDM_idx_mI_idx_pm_ID_srsSign0:
  case AIE4::VST_3D_SRS_2x_dmy_sts_srs_dm_idx_mDM_idx_mI_idx_pm_ID_srsSign1:
  case AIE4::VST_3D_SRS_4x_dmx_sts_srs_dm_idx_mDM_idx_mI_idx_pm_ID_srsSign0:
  case AIE4::VST_3D_SRS_4x_dmx_sts_srs_dm_idx_mDM_idx_mI_idx_pm_ID_srsSign1:
  case AIE4::VST_3D_SRS_8x_dmw_sts_srs_dm_idx_mDM_idx_mI_idx_pm_ID_srsSign0:
  case AIE4::VST_3D_SRS_8x_dmw_sts_srs_dm_idx_mDM_idx_mI_idx_pm_ID_srsSign1:
    return {TiedRegOperands{
        /*DstOps=*/{
            {/*OpIdx=*/2, /*SubRegIdx=*/AIE4::sub_dim_count},
            {/*OpIdx=*/3, /*SubRegIdx=*/AIE4::sub_hi_dim_then_sub_dim_count}},
        /*SrcOp=*/{{/*OpIdx=*/7, /*SubRegIdx=*/AIE4::NoSubRegister,
                    /*SubRegsSplit=*/Split3DReg}}}};

  // ========================================================================
  // IDX_3D_STORE with idx_raw: dcl/dch=mod subregisters
  // Pattern: (outs eP:$ptr_out, eDCL:$dcl, eDCH:$dch), (ins eI:$src, eP:$ptr,
  // eDS:$mod, ...)
  // ========================================================================
  // dcl at OpIdx=1, dch at OpIdx=2, mod at OpIdx=5 (3 instructions)
  case AIE4::VST_3D_CONV_bf16_fp32_dmy_sts_srs_bf16_idx_mDM_idx_mI_idx_raw_ID:
  case AIE4::VST_3D_CONV_fp16_fp32_dmy_sts_srs_fp16_idx_mDM_idx_mI_idx_raw_ID:
  case AIE4::VST_3D_dmy_sts_cm_idx_mCM_idx_mI_idx_raw_ID:
    return {TiedRegOperands{
        /*DstOps=*/{
            {/*OpIdx=*/1, /*SubRegIdx=*/AIE4::sub_dim_count},
            {/*OpIdx=*/2, /*SubRegIdx=*/AIE4::sub_hi_dim_then_sub_dim_count}},
        /*SrcOp=*/{{/*OpIdx=*/5, /*SubRegIdx=*/AIE4::NoSubRegister,
                    /*SubRegsSplit=*/Split3DReg}}}};

  // dcl at OpIdx=1, dch at OpIdx=2, mod at OpIdx=6 (2 instructions)
  case AIE4::VST_3D_CONV_fp4_fp32_dmw_sts_srs_fp4_idx_mDM_idx_mI_idx_raw_ID:
  case AIE4::VST_3D_CONV_fp8_fp32_dmx_sts_srs_fp8_idx_mDM_idx_mI_idx_raw_ID:
    return {TiedRegOperands{
        /*DstOps=*/{
            {/*OpIdx=*/1, /*SubRegIdx=*/AIE4::sub_dim_count},
            {/*OpIdx=*/2, /*SubRegIdx=*/AIE4::sub_hi_dim_then_sub_dim_count}},
        /*SrcOp=*/{{/*OpIdx=*/6, /*SubRegIdx=*/AIE4::NoSubRegister,
                    /*SubRegsSplit=*/Split3DReg}}}};

  // dcl at OpIdx=1, dch at OpIdx=2, mod at OpIdx=6 (6 instructions)
  case AIE4::VST_3D_SRS_2x_dmy_sts_srs_dm_idx_mDM_idx_mI_idx_raw_ID_srsSign0:
  case AIE4::VST_3D_SRS_2x_dmy_sts_srs_dm_idx_mDM_idx_mI_idx_raw_ID_srsSign1:
  case AIE4::VST_3D_SRS_4x_dmx_sts_srs_dm_idx_mDM_idx_mI_idx_raw_ID_srsSign0:
  case AIE4::VST_3D_SRS_4x_dmx_sts_srs_dm_idx_mDM_idx_mI_idx_raw_ID_srsSign1:
  case AIE4::VST_3D_SRS_8x_dmw_sts_srs_dm_idx_mDM_idx_mI_idx_raw_ID_srsSign0:
  case AIE4::VST_3D_SRS_8x_dmw_sts_srs_dm_idx_mDM_idx_mI_idx_raw_ID_srsSign1:
    return {TiedRegOperands{
        /*DstOps=*/{
            {/*OpIdx=*/1, /*SubRegIdx=*/AIE4::sub_dim_count},
            {/*OpIdx=*/2, /*SubRegIdx=*/AIE4::sub_hi_dim_then_sub_dim_count}},
        /*SrcOp=*/{{/*OpIdx=*/6, /*SubRegIdx=*/AIE4::NoSubRegister,
                    /*SubRegsSplit=*/Split3DReg}}}};

  // ========================================================================
  // UPS_IDX_2D_LOAD: UPS instructions with base operand and indexed dst
  // ========================================================================
  // idx_pm: dc at OpIdx=2, mod at OpIdx=7 (4 instructions)
  case AIE4::VLDA_2D_UPS_2x_dmy_lda_ups_y2d_idx_mDM_idx_mI_idx_pm_E7_upsSign0:
  case AIE4::VLDA_2D_UPS_2x_dmy_lda_ups_y2d_idx_mDM_idx_mI_idx_pm_E7_upsSign1:
  case AIE4::VLDA_2D_UPS_4x_dmx_lda_ups_x2d_idx_mDM_idx_mI_idx_pm_E7_upsSign0:
  case AIE4::VLDA_2D_UPS_4x_dmx_lda_ups_x2d_idx_mDM_idx_mI_idx_pm_E7_upsSign1:
    return {TiedRegOperands{
        /*DstOps=*/{{/*OpIdx=*/2, /*SubRegIdx=*/AIE4::sub_dim_count}},
        /*SrcOp=*/{{/*OpIdx=*/7, /*SubRegIdx=*/AIE4::NoSubRegister,
                    /*SubRegsSplit=*/Split2DReg}}}};

  // idx_raw: dc at OpIdx=1, mod at OpIdx=6 (4 instructions)
  case AIE4::VLDA_2D_UPS_2x_dmy_lda_ups_y2d_idx_mDM_idx_mI_idx_raw_E7_upsSign0:
  case AIE4::VLDA_2D_UPS_2x_dmy_lda_ups_y2d_idx_mDM_idx_mI_idx_raw_E7_upsSign1:
  case AIE4::VLDA_2D_UPS_4x_dmx_lda_ups_x2d_idx_mDM_idx_mI_idx_raw_E7_upsSign0:
  case AIE4::VLDA_2D_UPS_4x_dmx_lda_ups_x2d_idx_mDM_idx_mI_idx_raw_E7_upsSign1:
    return {TiedRegOperands{
        /*DstOps=*/{{/*OpIdx=*/1, /*SubRegIdx=*/AIE4::sub_dim_count}},
        /*SrcOp=*/{{/*OpIdx=*/6, /*SubRegIdx=*/AIE4::NoSubRegister,
                    /*SubRegsSplit=*/Split2DReg}}}};

  // ========================================================================
  // UPS_IDX_3D_LOAD: UPS 3D instructions with base operand and indexed dst
  // ========================================================================
  // idx_pm: dcl at OpIdx=2, dch at OpIdx=3, mod at OpIdx=8 (4 instructions)
  case AIE4::VLDA_3D_UPS_2x_dmy_lda_ups_y2d_idx_mDM_idx_mI_idx_pm_E7_upsSign0:
  case AIE4::VLDA_3D_UPS_2x_dmy_lda_ups_y2d_idx_mDM_idx_mI_idx_pm_E7_upsSign1:
  case AIE4::VLDA_3D_UPS_4x_dmx_lda_ups_x2d_idx_mDM_idx_mI_idx_pm_E7_upsSign0:
  case AIE4::VLDA_3D_UPS_4x_dmx_lda_ups_x2d_idx_mDM_idx_mI_idx_pm_E7_upsSign1:
    return {TiedRegOperands{
        /*DstOps=*/{
            {/*OpIdx=*/2, /*SubRegIdx=*/AIE4::sub_dim_count},
            {/*OpIdx=*/3, /*SubRegIdx=*/AIE4::sub_hi_dim_then_sub_dim_count}},
        /*SrcOp=*/{{/*OpIdx=*/8, /*SubRegIdx=*/AIE4::NoSubRegister,
                    /*SubRegsSplit=*/Split3DReg}}}};

  // idx_raw: dcl at OpIdx=1, dch at OpIdx=2, mod at OpIdx=7 (4 instructions)
  case AIE4::VLDA_3D_UPS_2x_dmy_lda_ups_y2d_idx_mDM_idx_mI_idx_raw_E7_upsSign0:
  case AIE4::VLDA_3D_UPS_2x_dmy_lda_ups_y2d_idx_mDM_idx_mI_idx_raw_E7_upsSign1:
  case AIE4::VLDA_3D_UPS_4x_dmx_lda_ups_x2d_idx_mDM_idx_mI_idx_raw_E7_upsSign0:
  case AIE4::VLDA_3D_UPS_4x_dmx_lda_ups_x2d_idx_mDM_idx_mI_idx_raw_E7_upsSign1:
    return {TiedRegOperands{
        /*DstOps=*/{
            {/*OpIdx=*/1, /*SubRegIdx=*/AIE4::sub_dim_count},
            {/*OpIdx=*/2, /*SubRegIdx=*/AIE4::sub_hi_dim_then_sub_dim_count}},
        /*SrcOp=*/{{/*OpIdx=*/7, /*SubRegIdx=*/AIE4::NoSubRegister,
                    /*SubRegsSplit=*/Split3DReg}}}};

  // ========================================================================
  // FIFO 2D/3D: tie dimension counts to the tuple operands to enable splitting.
  // ========================================================================
  // dc at OpIdx=3, mod at OpIdx=7
  case AIE4::VST_FLUSH_2D:
  case AIE4::VST_FLUSH_d_2D:
    return {TiedRegOperands{
        /*DstOps=*/{{/*OpIdx=*/3, /*SubRegIdx=*/AIE4::sub_dim_count}},
        /*SrcOp=*/{{/*OpIdx=*/7, /*SubRegIdx=*/AIE4::NoSubRegister,
                    /*SubRegsSplit=*/Split2DReg}}}};

  // dcl at OpIdx=3, dch at OpIdx=4, mod at OpIdx=8 (2 instructions)
  case AIE4::VST_FLUSH_3D:
  case AIE4::VST_FLUSH_d_3D:
    return {TiedRegOperands{
        /*DstOps=*/{
            {/*OpIdx=*/3, /*SubRegIdx=*/AIE4::sub_dim_count},
            {/*OpIdx=*/4, /*SubRegIdx=*/AIE4::sub_hi_dim_then_sub_dim_count}},
        /*SrcOp=*/{{/*OpIdx=*/8, /*SubRegIdx=*/AIE4::NoSubRegister,
                    /*SubRegsSplit=*/Split3DReg}}}};

  // dc at OpIdx=4, mod at OpIdx=8 (base)
  case AIE4::VLDA_POP_2D_dmy_lda_fifo_mxfy_fifo_2d_pop:
  case AIE4::VLDA_POP_2D_dmy_lda_fifo_mxiy_fifo_2d_pop:
  case AIE4::VLDA_POP_ebs8_2D:
  case AIE4::VLDA_POP_fp4_2D:
  case AIE4::VLDA_POP_fp6_2D_dmy_lda_fifo_fp6_fifo_2d_pop:
  case AIE4::VLDA_POP_fp6_2D_dmy_lda_fifo_mxfp6_fifo_2d_pop:
  case AIE4::VLDB_POP_2D_dmy_ldb_fifo2_dmy_ldb_fifo_mxfy_fifo_2d_pop:
  case AIE4::VLDB_POP_2D_dmy_ldb_fifo2_dmy_ldb_fifo_mxiy_fifo_2d_pop:
  case AIE4::VLDB_POP_ebs8_2D_dmy_ldb_fifo2:
  case AIE4::VLDB_POP_fp4_2D_dmy_ldb_fifo_mxfp4_fifo_2d_pop:
  case AIE4::VLDB_POP_fp6_2D_dmy_ldb_fifo_fp6_fifo_2d_pop:
  case AIE4::VLDB_POP_fp6_2D_dmy_ldb_fifo_fp6z_fifo_2d_pop:
  case AIE4::VLDB_POP_fp6_2D_dmy_ldb_fifo_mxfp6_fifo_2d_pop:
  case AIE4::VLDB_POP_2D_dmy_ldb_fifo_dmy_ldb_fifo_zf:
    return {TiedRegOperands{
                /*DstOps=*/{{/*OpIdx=*/1, /*SubRegIdx=*/AIE4::sub_ptr},
                            {/*OpIdx=*/2, /*SubRegIdx=*/AIE4::sub_fifo},
                            {/*OpIdx=*/3, /*SubRegIdx=*/AIE4::sub_avail}},
                /*SrcOps=*/
                {{/*OpIdx=*/5, /*SubRegIdx=*/AIE4::sub_ptr},
                 {/*OpIdx=*/6, /*SubRegIdx=*/AIE4::sub_fifo},
                 {/*OpIdx=*/7, /*SubRegIdx=*/AIE4::sub_avail}},
                /*NewSuperClass=*/&AIE4::ePSRFLdFRegClass},
            TiedRegOperands{
                /*DstOps=*/{{/*OpIdx=*/4, /*SubRegIdx=*/AIE4::sub_dim_count}},
                /*SrcOp=*/{{/*OpIdx=*/8, /*SubRegIdx=*/AIE4::NoSubRegister,
                            /*SubRegsSplit=*/Split2DReg}}}};

  // dc at OpIdx=3, mod at OpIdx=8
  case AIE4::VLDB_POP_2D_dmy_ldb_fifo_dmy_ldb_fifo_mxfz_fifo_2d_pop:
  case AIE4::VLDB_POP_2D_dmy_ldb_fifo_dmy_ldb_fifo_mxiz_fifo_2d_pop:
  case AIE4::VLDB_POP_2D_dmy_ldb_fifo_dmy_ldb_fifo_qzf:
  case AIE4::VLDB_POP_2D_dmy_ldb_fifo_dmy_ldb_fifo_qzi:
  case AIE4::VLDB_POP_ebs8_2D_dmy_ldb_fifo_dmy_ldb_fifo_mxibz_fifo_2d_pop:
  case AIE4::VLDB_POP_fp4_2D_dmy_ldb_fifo_mxfp4z_fifo_2d_pop:
  case AIE4::VLDB_POP_fp6_2D_dmy_ldb_fifo_mxfp6z_fifo_2d_pop:
  case AIE4::VLDB_POP_2D_dmy_ldb_fifo_dmy_ldb_fifo_zi:
    return {TiedRegOperands{
                /*DstOps=*/{{/*OpIdx=*/0, /*SubRegIdx=*/AIE4::sub_ptr},
                            {/*OpIdx=*/1, /*SubRegIdx=*/AIE4::sub_fifo},
                            {/*OpIdx=*/2, /*SubRegIdx=*/AIE4::sub_avail}},
                /*SrcOps=*/
                {{/*OpIdx=*/5, /*SubRegIdx=*/AIE4::sub_ptr},
                 {/*OpIdx=*/6, /*SubRegIdx=*/AIE4::sub_fifo},
                 {/*OpIdx=*/7, /*SubRegIdx=*/AIE4::sub_avail}},
                /*NewSuperClass=*/&AIE4::ePSRFLdFRegClass},
            TiedRegOperands{
                /*DstOps=*/{{/*OpIdx=*/3, /*SubRegIdx=*/AIE4::sub_dim_count}},
                /*SrcOp=*/{{/*OpIdx=*/8, /*SubRegIdx=*/AIE4::NoSubRegister,
                            /*SubRegsSplit=*/Split2DReg}}}};

  // dc at OpIdx=3, mod at OpIdx=8 (indexed raw)
  case AIE4::
      VLDB_POP_2D_dmy_ldb_fifo_dmy_ldb_fifo_mxfz_idx_fifo_2d_pop_mI_idx_raw_E6:
  case AIE4::
      VLDB_POP_2D_dmy_ldb_fifo_dmy_ldb_fifo_mxiz_idx_fifo_2d_pop_mI_idx_raw_E6:
  case AIE4::VLDB_POP_2D_dmy_ldb_fifo_dmy_ldb_fifo_qzf_idx_mI_idx_raw_E6:
  case AIE4::VLDB_POP_2D_dmy_ldb_fifo_dmy_ldb_fifo_qzi_idx_mI_idx_raw_E6:
  case AIE4::VLDB_POP_2D_dmy_ldb_fifo_dmy_ldb_fifo_zf_idx_mI_idx_raw_E6:
  case AIE4::VLDB_POP_2D_dmy_ldb_fifo_dmy_ldb_fifo_zi_idx_mI_idx_raw_E6:
  case AIE4::
      VLDB_POP_ebs8_2D_dmy_ldb_fifo_dmy_ldb_fifo_mxibz_idx_fifo_2d_pop_mI_idx_raw_E6:
  case AIE4::VLDB_POP_fp4_2D_dmy_ldb_fifo_mxfp4z_idx_fifo_2d_pop_mI_idx_raw_E6:
  case AIE4::VLDB_POP_fp6_2D_dmy_ldb_fifo_fp6z_idx_fifo_2d_pop_mI_idx_raw_E6:
  case AIE4::VLDB_POP_fp6_2D_dmy_ldb_fifo_mxfp6z_idx_fifo_2d_pop_mI_idx_raw_E6:
    return {TiedRegOperands{
                /*DstOps=*/{{/*OpIdx=*/0, /*SubRegIdx=*/AIE4::sub_ptr},
                            {/*OpIdx=*/1, /*SubRegIdx=*/AIE4::sub_fifo},
                            {/*OpIdx=*/2, /*SubRegIdx=*/AIE4::sub_avail}},
                /*SrcOps=*/
                {{/*OpIdx=*/5, /*SubRegIdx=*/AIE4::sub_ptr},
                 {/*OpIdx=*/6, /*SubRegIdx=*/AIE4::sub_fifo},
                 {/*OpIdx=*/7, /*SubRegIdx=*/AIE4::sub_avail}},
                /*NewSuperClass=*/&AIE4::ePSRFLdFRegClass},
            TiedRegOperands{
                /*DstOps=*/{{/*OpIdx=*/3, /*SubRegIdx=*/AIE4::sub_dim_count}},
                /*SrcOp=*/{{/*OpIdx=*/8, /*SubRegIdx=*/AIE4::NoSubRegister,
                            /*SubRegsSplit=*/Split2DReg}}}};

  // dcl at OpIdx=4, dch at OpIdx=5, mod at OpIdx=9 (base)
  case AIE4::VLDA_POP_3D_dmy_lda_fifo_mxfy_fifo_3d_pop:
  case AIE4::VLDA_POP_3D_dmy_lda_fifo_mxiy_fifo_3d_pop:
  case AIE4::VLDA_POP_ebs8_3D:
  case AIE4::VLDA_POP_fp4_3D:
  case AIE4::VLDA_POP_fp6_3D_dmy_lda_fifo_fp6_fifo_3d_pop:
  case AIE4::VLDA_POP_fp6_3D_dmy_lda_fifo_mxfp6_fifo_3d_pop:
  case AIE4::VLDB_POP_3D_dmy_ldb_fifo2_dmy_ldb_fifo_mxfy_fifo_3d_pop:
  case AIE4::VLDB_POP_3D_dmy_ldb_fifo2_dmy_ldb_fifo_mxiy_fifo_3d_pop:
  case AIE4::VLDB_POP_ebs8_3D_dmy_ldb_fifo2:
  case AIE4::VLDB_POP_fp4_3D_dmy_ldb_fifo_mxfp4_fifo_3d_pop:
  case AIE4::VLDB_POP_fp6_3D_dmy_ldb_fifo_fp6_fifo_3d_pop:
  case AIE4::VLDB_POP_fp6_3D_dmy_ldb_fifo_fp6z_fifo_3d_pop:
  case AIE4::VLDB_POP_fp6_3D_dmy_ldb_fifo_mxfp6_fifo_3d_pop:
  case AIE4::VLDB_POP_3D_dmy_ldb_fifo_dmy_ldb_fifo_zf:
    return {
        TiedRegOperands{
            /*DstOps=*/{{/*OpIdx=*/1, /*SubRegIdx=*/AIE4::sub_ptr},
                        {/*OpIdx=*/2, /*SubRegIdx=*/AIE4::sub_fifo},
                        {/*OpIdx=*/3, /*SubRegIdx=*/AIE4::sub_avail}},
            /*SrcOps=*/
            {{/*OpIdx=*/6, /*SubRegIdx=*/AIE4::sub_ptr},
             {/*OpIdx=*/7, /*SubRegIdx=*/AIE4::sub_fifo},
             {/*OpIdx=*/8, /*SubRegIdx=*/AIE4::sub_avail}},
            /*NewSuperClass=*/&AIE4::ePSRFLdFRegClass},
        TiedRegOperands{
            /*DstOps=*/{{/*OpIdx=*/4, /*SubRegIdx=*/AIE4::sub_dim_count},
                        {/*OpIdx=*/5,
                         /*SubRegIdx=*/AIE4::sub_hi_dim_then_sub_dim_count}},
            /*SrcOp=*/{{/*OpIdx=*/9, /*SubRegIdx=*/AIE4::NoSubRegister,
                        /*SubRegsSplit=*/Split3DReg}}}};

  // dcl at OpIdx=3, dch at OpIdx=4, mod at OpIdx=9
  case AIE4::VLDB_POP_3D_dmy_ldb_fifo_dmy_ldb_fifo_mxfz_fifo_3d_pop:
  case AIE4::VLDB_POP_3D_dmy_ldb_fifo_dmy_ldb_fifo_mxiz_fifo_3d_pop:
  case AIE4::VLDB_POP_3D_dmy_ldb_fifo_dmy_ldb_fifo_qzf:
  case AIE4::VLDB_POP_3D_dmy_ldb_fifo_dmy_ldb_fifo_qzi:
  case AIE4::VLDB_POP_ebs8_3D_dmy_ldb_fifo_dmy_ldb_fifo_mxibz_fifo_3d_pop:
  case AIE4::VLDB_POP_fp4_3D_dmy_ldb_fifo_mxfp4z_fifo_3d_pop:
  case AIE4::VLDB_POP_fp6_3D_dmy_ldb_fifo_mxfp6z_fifo_3d_pop:
  case AIE4::VLDB_POP_3D_dmy_ldb_fifo_dmy_ldb_fifo_zi:
    return {
        TiedRegOperands{
            /*DstOps=*/{{/*OpIdx=*/0, /*SubRegIdx=*/AIE4::sub_ptr},
                        {/*OpIdx=*/1, /*SubRegIdx=*/AIE4::sub_fifo},
                        {/*OpIdx=*/2, /*SubRegIdx=*/AIE4::sub_avail}},
            /*SrcOps=*/
            {{/*OpIdx=*/6, /*SubRegIdx=*/AIE4::sub_ptr},
             {/*OpIdx=*/7, /*SubRegIdx=*/AIE4::sub_fifo},
             {/*OpIdx=*/8, /*SubRegIdx=*/AIE4::sub_avail}},
            /*NewSuperClass=*/&AIE4::ePSRFLdFRegClass},
        TiedRegOperands{
            /*DstOps=*/{{/*OpIdx=*/3, /*SubRegIdx=*/AIE4::sub_dim_count},
                        {/*OpIdx=*/4,
                         /*SubRegIdx=*/AIE4::sub_hi_dim_then_sub_dim_count}},
            /*SrcOp=*/{{/*OpIdx=*/9, /*SubRegIdx=*/AIE4::NoSubRegister,
                        /*SubRegsSplit=*/Split3DReg}}}};

  // dcl at OpIdx=3, dch at OpIdx=4, mod at OpIdx=9 (indexed raw)
  case AIE4::
      VLDB_POP_3D_dmy_ldb_fifo_dmy_ldb_fifo_mxfz_idx_fifo_3d_pop_mI_idx_raw_E6:
  case AIE4::
      VLDB_POP_3D_dmy_ldb_fifo_dmy_ldb_fifo_mxiz_idx_fifo_3d_pop_mI_idx_raw_E6:
  case AIE4::VLDB_POP_3D_dmy_ldb_fifo_dmy_ldb_fifo_qzf_idx_mI_idx_raw_E6:
  case AIE4::VLDB_POP_3D_dmy_ldb_fifo_dmy_ldb_fifo_qzi_idx_mI_idx_raw_E6:
  case AIE4::VLDB_POP_3D_dmy_ldb_fifo_dmy_ldb_fifo_zf_idx_mI_idx_raw_E6:
  case AIE4::VLDB_POP_3D_dmy_ldb_fifo_dmy_ldb_fifo_zi_idx_mI_idx_raw_E6:
  case AIE4::
      VLDB_POP_ebs8_3D_dmy_ldb_fifo_dmy_ldb_fifo_mxibz_idx_fifo_3d_pop_mI_idx_raw_E6:
  case AIE4::VLDB_POP_fp4_3D_dmy_ldb_fifo_mxfp4z_idx_fifo_3d_pop_mI_idx_raw_E6:
  case AIE4::VLDB_POP_fp6_3D_dmy_ldb_fifo_fp6z_idx_fifo_3d_pop_mI_idx_raw_E6:
  case AIE4::VLDB_POP_fp6_3D_dmy_ldb_fifo_mxfp6z_idx_fifo_3d_pop_mI_idx_raw_E6:
    return {
        TiedRegOperands{
            /*DstOps=*/{{/*OpIdx=*/0, /*SubRegIdx=*/AIE4::sub_ptr},
                        {/*OpIdx=*/1, /*SubRegIdx=*/AIE4::sub_fifo},
                        {/*OpIdx=*/2, /*SubRegIdx=*/AIE4::sub_avail}},
            /*SrcOps=*/
            {{/*OpIdx=*/6, /*SubRegIdx=*/AIE4::sub_ptr},
             {/*OpIdx=*/7, /*SubRegIdx=*/AIE4::sub_fifo},
             {/*OpIdx=*/8, /*SubRegIdx=*/AIE4::sub_avail}},
            /*NewSuperClass=*/&AIE4::ePSRFLdFRegClass},
        TiedRegOperands{
            /*DstOps=*/{{/*OpIdx=*/3, /*SubRegIdx=*/AIE4::sub_dim_count},
                        {/*OpIdx=*/4,
                         /*SubRegIdx=*/AIE4::sub_hi_dim_then_sub_dim_count}},
            /*SrcOp=*/{{/*OpIdx=*/9, /*SubRegIdx=*/AIE4::NoSubRegister,
                        /*SubRegsSplit=*/Split3DReg}}}};

  // Indexed FIFO POP (pm/raw): tie dim counts to tuple operands
  // 2D pm: dc at OpIdx=4, mod at OpIdx=9
  case AIE4::
      VLDB_POP_2D_dmy_ldb_fifo_dmy_ldb_fifo_mxfz_idx_fifo_2d_pop_mI_idx_pm_E6:
  case AIE4::
      VLDB_POP_2D_dmy_ldb_fifo_dmy_ldb_fifo_mxiz_idx_fifo_2d_pop_mI_idx_pm_E6:
  case AIE4::VLDB_POP_2D_dmy_ldb_fifo_dmy_ldb_fifo_qzf_idx_mI_idx_pm_E6:
  case AIE4::VLDB_POP_2D_dmy_ldb_fifo_dmy_ldb_fifo_qzi_idx_mI_idx_pm_E6:
  case AIE4::VLDB_POP_2D_dmy_ldb_fifo_dmy_ldb_fifo_zf_idx_mI_idx_pm_E6:
  case AIE4::VLDB_POP_2D_dmy_ldb_fifo_dmy_ldb_fifo_zi_idx_mI_idx_pm_E6:
  case AIE4::
      VLDB_POP_ebs8_2D_dmy_ldb_fifo_dmy_ldb_fifo_mxibz_idx_fifo_2d_pop_mI_idx_pm_E6:
  case AIE4::VLDB_POP_fp4_2D_dmy_ldb_fifo_mxfp4z_idx_fifo_2d_pop_mI_idx_pm_E6:
  case AIE4::VLDB_POP_fp6_2D_dmy_ldb_fifo_fp6z_idx_fifo_2d_pop_mI_idx_pm_E6:
  case AIE4::VLDB_POP_fp6_2D_dmy_ldb_fifo_mxfp6z_idx_fifo_2d_pop_mI_idx_pm_E6:
    return {TiedRegOperands{
                /*DstOps=*/{{/*OpIdx=*/1, /*SubRegIdx=*/AIE4::sub_ptr},
                            {/*OpIdx=*/2, /*SubRegIdx=*/AIE4::sub_fifo},
                            {/*OpIdx=*/3, /*SubRegIdx=*/AIE4::sub_avail}},
                /*SrcOps=*/
                {{/*OpIdx=*/6, /*SubRegIdx=*/AIE4::sub_ptr},
                 {/*OpIdx=*/7, /*SubRegIdx=*/AIE4::sub_fifo},
                 {/*OpIdx=*/8, /*SubRegIdx=*/AIE4::sub_avail}},
                /*NewSuperClass=*/&AIE4::ePSRFLdFRegClass},
            TiedRegOperands{
                /*DstOps=*/{{/*OpIdx=*/4, /*SubRegIdx=*/AIE4::sub_dim_count}},
                /*SrcOp=*/{{/*OpIdx=*/9, /*SubRegIdx=*/AIE4::NoSubRegister,
                            /*SubRegsSplit=*/Split2DReg}}}};

  // 3D pm: dcl at OpIdx=4, dch at OpIdx=5, mod at OpIdx=10
  case AIE4::
      VLDB_POP_3D_dmy_ldb_fifo_dmy_ldb_fifo_mxfz_idx_fifo_3d_pop_mI_idx_pm_E6:
  case AIE4::
      VLDB_POP_3D_dmy_ldb_fifo_dmy_ldb_fifo_mxiz_idx_fifo_3d_pop_mI_idx_pm_E6:
  case AIE4::VLDB_POP_3D_dmy_ldb_fifo_dmy_ldb_fifo_qzf_idx_mI_idx_pm_E6:
  case AIE4::VLDB_POP_3D_dmy_ldb_fifo_dmy_ldb_fifo_qzi_idx_mI_idx_pm_E6:
  case AIE4::VLDB_POP_3D_dmy_ldb_fifo_dmy_ldb_fifo_zf_idx_mI_idx_pm_E6:
  case AIE4::VLDB_POP_3D_dmy_ldb_fifo_dmy_ldb_fifo_zi_idx_mI_idx_pm_E6:
  case AIE4::
      VLDB_POP_ebs8_3D_dmy_ldb_fifo_dmy_ldb_fifo_mxibz_idx_fifo_3d_pop_mI_idx_pm_E6:
  case AIE4::VLDB_POP_fp4_3D_dmy_ldb_fifo_mxfp4z_idx_fifo_3d_pop_mI_idx_pm_E6:
  case AIE4::VLDB_POP_fp6_3D_dmy_ldb_fifo_fp6z_idx_fifo_3d_pop_mI_idx_pm_E6:
  case AIE4::VLDB_POP_fp6_3D_dmy_ldb_fifo_mxfp6z_idx_fifo_3d_pop_mI_idx_pm_E6:
    return {
        TiedRegOperands{
            /*DstOps=*/{{/*OpIdx=*/1, /*SubRegIdx=*/AIE4::sub_ptr},
                        {/*OpIdx=*/2, /*SubRegIdx=*/AIE4::sub_fifo},
                        {/*OpIdx=*/3, /*SubRegIdx=*/AIE4::sub_avail}},
            /*SrcOps=*/
            {{/*OpIdx=*/7, /*SubRegIdx=*/AIE4::sub_ptr},
             {/*OpIdx=*/8, /*SubRegIdx=*/AIE4::sub_fifo},
             {/*OpIdx=*/9, /*SubRegIdx=*/AIE4::sub_avail}},
            /*NewSuperClass=*/&AIE4::ePSRFLdFRegClass},
        TiedRegOperands{
            /*DstOps=*/{{/*OpIdx=*/4, /*SubRegIdx=*/AIE4::sub_dim_count},
                        {/*OpIdx=*/5,
                         /*SubRegIdx=*/AIE4::sub_hi_dim_then_sub_dim_count}},
            /*SrcOp=*/{{/*OpIdx=*/10, /*SubRegIdx=*/AIE4::NoSubRegister,
                        /*SubRegsSplit=*/Split3DReg}}}};

  // ========================================================================
  // FIFO LOAD: FILL (no dst vector)
  // (outs ePS:$ptr_out, eLdFifoReg:$fifo_reg_out, mRF2a:$pos_out),
  // (ins ePS:$ptr, eLdFifoReg:$fifo_reg, mRF2a:$pos)
  // Tied: ptr_out(0)=ptr(3), fifo_reg_out(1)=fifo_reg(4), pos_out(2)=pos(5)
  // ========================================================================
  case AIE4::VLDA_FILL_normal_fill:
  case AIE4::VLDB_FILL_normal_fill:
  case AIE4::VLD_FILL_512_pseudo:
    return {TiedRegOperands{
        /*DstOps=*/{{/*OpIdx=*/0, /*SubRegIdx=*/AIE4::sub_ptr},
                    {/*OpIdx=*/1, /*SubRegIdx=*/AIE4::sub_fifo},
                    {/*OpIdx=*/2, /*SubRegIdx=*/AIE4::sub_avail}},
        /*SrcOps=*/
        {{/*OpIdx=*/3, /*SubRegIdx=*/AIE4::sub_ptr},
         {/*OpIdx=*/4, /*SubRegIdx=*/AIE4::sub_fifo},
         {/*OpIdx=*/5, /*SubRegIdx=*/AIE4::sub_avail}},
        /*NewSuperClass=*/&AIE4::ePSRFLdFRegClass}};

  // ========================================================================
  // FIFO LOAD: FILLX (with conf inputs, no dst vector)
  // (outs ePS, eLdFifoReg, mRF2a),
  // (ins conf_e1, conf_e7, ePS, eLdFifoReg, mRF2a)
  // Tied: ptr_out(0)=ptr(5), fifo(1)=fifo(6), avail(2)=avail(7)
  // ========================================================================
  case AIE4::VLDA_FILLX:
  case AIE4::VLDB_FILLX:
  case AIE4::VLD_FILLX_512_pseudo:
    return {TiedRegOperands{
        /*DstOps=*/{{/*OpIdx=*/0, /*SubRegIdx=*/AIE4::sub_ptr},
                    {/*OpIdx=*/1, /*SubRegIdx=*/AIE4::sub_fifo},
                    {/*OpIdx=*/2, /*SubRegIdx=*/AIE4::sub_avail}},
        /*SrcOps=*/
        {{/*OpIdx=*/5, /*SubRegIdx=*/AIE4::sub_ptr},
         {/*OpIdx=*/6, /*SubRegIdx=*/AIE4::sub_fifo},
         {/*OpIdx=*/7, /*SubRegIdx=*/AIE4::sub_avail}},
        /*NewSuperClass=*/&AIE4::ePSRFLdFRegClass}};

  // ========================================================================
  // FIFO LOAD: POP normal + POP 1D (with dst vector)
  // (outs DST, ePS, eLdFifoReg, mRF2), (ins ePS, eLdFifoReg, mRF2 [, eM])
  // Tied: ptr(1)=ptr(4), fifo(2)=fifo(5), avail(3)=avail(6)
  // ========================================================================
  case AIE4::VLDA_POP_dmy_lda_fifo_x_normal_pop:
  case AIE4::VLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_x_normal_pop:
  case AIE4::VLDA_POP_dmy_lda_fifo_y_normal_pop:
  case AIE4::VLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_y_normal_pop:
  case AIE4::VLD_POP_512_normal_pop_pseudo:
  case AIE4::VLD_POP_1024_normal_pop_pseudo:
  case AIE4::VLDA_POP_ebs8_dmy_lda_fifo_mxiby_normal_pop:
  case AIE4::VLDA_POP_dmy_lda_fifo_x_fifo_1d_pop:
  case AIE4::VLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_x_fifo_1d_pop:
  case AIE4::VLDA_POP_dmy_lda_fifo_y_fifo_1d_pop:
  case AIE4::VLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_y_fifo_1d_pop:
  case AIE4::VLD_POP_512_fifo_1d_pop_pseudo:
  case AIE4::VLD_POP_1024_fifo_1d_pop_pseudo:
  case AIE4::VLDA_POP_ebs8_dmy_lda_fifo_mxiby_fifo_1d_pop:
  case AIE4::VLDA_POP_dmy_lda_fifo_mxfy_fifo_1d_pop:
  case AIE4::VLDA_POP_dmy_lda_fifo_mxfy_normal_pop:
  case AIE4::VLDA_POP_dmy_lda_fifo_mxiy_fifo_1d_pop:
  case AIE4::VLDA_POP_dmy_lda_fifo_mxiy_normal_pop:
  case AIE4::VLDA_POP_fp4_dmy_lda_fifo_mxfp4_fifo_1d_pop:
  case AIE4::VLDA_POP_fp4_dmy_lda_fifo_mxfp4_normal_pop:
  case AIE4::VLDA_POP_fp6_dmy_lda_fifo_fp6_fifo_1d_pop:
  case AIE4::VLDA_POP_fp6_dmy_lda_fifo_fp6_normal_pop:
  case AIE4::VLDA_POP_fp6_dmy_lda_fifo_mxfp6_fifo_1d_pop:
  case AIE4::VLDA_POP_fp6_dmy_lda_fifo_mxfp6_normal_pop:
  case AIE4::VLDB_POP_dmy_ldb_fifo2_dmy_ldb_fifo_mxfy_fifo_1d_pop:
  case AIE4::VLDB_POP_dmy_ldb_fifo2_dmy_ldb_fifo_mxfy_normal_pop:
  case AIE4::VLDB_POP_dmy_ldb_fifo2_dmy_ldb_fifo_mxiy_fifo_1d_pop:
  case AIE4::VLDB_POP_dmy_ldb_fifo2_dmy_ldb_fifo_mxiy_normal_pop:
  case AIE4::VLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_zf_fifo_1d_pop:
  case AIE4::VLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_zf_normal_pop:
  case AIE4::VLDB_POP_ebs8_dmy_ldb_fifo2_dmy_ldb_fifo_mxiby_fifo_1d_pop:
  case AIE4::VLDB_POP_ebs8_dmy_ldb_fifo2_dmy_ldb_fifo_mxiby_normal_pop:
  case AIE4::VLDB_POP_fp4_dmy_ldb_fifo_mxfp4_fifo_1d_pop:
  case AIE4::VLDB_POP_fp4_dmy_ldb_fifo_mxfp4_normal_pop:
  case AIE4::VLDB_POP_fp6_dmy_ldb_fifo_fp6_fifo_1d_pop:
  case AIE4::VLDB_POP_fp6_dmy_ldb_fifo_fp6_normal_pop:
  case AIE4::VLDB_POP_fp6_dmy_ldb_fifo_fp6z_fifo_1d_pop:
  case AIE4::VLDB_POP_fp6_dmy_ldb_fifo_fp6z_normal_pop:
  case AIE4::VLDB_POP_fp6_dmy_ldb_fifo_mxfp6_fifo_1d_pop:
  case AIE4::VLDB_POP_fp6_dmy_ldb_fifo_mxfp6_normal_pop:
    return {TiedRegOperands{
        /*DstOps=*/{{/*OpIdx=*/1, /*SubRegIdx=*/AIE4::sub_ptr},
                    {/*OpIdx=*/2, /*SubRegIdx=*/AIE4::sub_fifo},
                    {/*OpIdx=*/3, /*SubRegIdx=*/AIE4::sub_avail}},
        /*SrcOps=*/
        {{/*OpIdx=*/4, /*SubRegIdx=*/AIE4::sub_ptr},
         {/*OpIdx=*/5, /*SubRegIdx=*/AIE4::sub_fifo},
         {/*OpIdx=*/6, /*SubRegIdx=*/AIE4::sub_avail}},
        /*NewSuperClass=*/&AIE4::ePSRFLdFRegClass}};

  // ========================================================================
  // FIFO LOAD: POPX normal + POPX 1D (with dst vector, conf inputs)
  // (outs DST, ePS, eLdFifoReg, mRF2a),
  // (ins conf_e1, conf_e7, ePS, eLdFifoReg, mRF2a [, eM])
  // Tied: ptr(1)=ptr(6), fifo(2)=fifo(7), avail(3)=avail(8)
  // ========================================================================
  case AIE4::VLDA_POPX_normal_popx:
  case AIE4::VLDB_POPX_normal_popx:
  case AIE4::VLD_POPX_512_pseudo:
  case AIE4::VLDA_POPX_fifo_1d_popx:
  case AIE4::VLDB_POPX_fifo_1d_popx:
  case AIE4::VLD_POPX_512_1D_pseudo:
    return {TiedRegOperands{
        /*DstOps=*/{{/*OpIdx=*/1, /*SubRegIdx=*/AIE4::sub_ptr},
                    {/*OpIdx=*/2, /*SubRegIdx=*/AIE4::sub_fifo},
                    {/*OpIdx=*/3, /*SubRegIdx=*/AIE4::sub_avail}},
        /*SrcOps=*/
        {{/*OpIdx=*/6, /*SubRegIdx=*/AIE4::sub_ptr},
         {/*OpIdx=*/7, /*SubRegIdx=*/AIE4::sub_fifo},
         {/*OpIdx=*/8, /*SubRegIdx=*/AIE4::sub_avail}},
        /*NewSuperClass=*/&AIE4::ePSRFLdFRegClass}};

  // ========================================================================
  // FIFO LOAD: Indexed 1D POP (idx_pm variant, with dst_out tied to dst)
  // (outs eI:$dst_out, ePS:$ptr_out, eLdFifoReg:$fifo_reg_out, mRF2b:$pos_out),
  // (ins eI:$dst, ePS:$ptr, eLdFifoReg:$fifo_reg, mRF2b:$pos, eM:$mod)
  // Tied: ptr(1)=ptr(5), fifo(2)=fifo(6), pos(3)=pos(7)
  // ========================================================================
  case AIE4::
      VLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_mxfz_idx_fifo_1d_pop_mI_idx_pm_E6:
  case AIE4::
      VLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_mxiz_idx_fifo_1d_pop_mI_idx_pm_E6:
  case AIE4::
      VLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_qzf_idx_fifo_1d_pop_mI_idx_pm_E6:
  case AIE4::
      VLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_qzi_idx_fifo_1d_pop_mI_idx_pm_E6:
  case AIE4::VLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_zf_idx_fifo_1d_pop_mI_idx_pm_E6:
  case AIE4::VLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_zi_idx_fifo_1d_pop_mI_idx_pm_E6:
  case AIE4::
      VLDB_POP_ebs8_dmy_ldb_fifo_dmy_ldb_fifo_mxibz_idx_fifo_1d_pop_mI_idx_pm_E6:
  case AIE4::VLDB_POP_fp4_dmy_ldb_fifo_mxfp4z_idx_fifo_1d_pop_mI_idx_pm_E6:
  case AIE4::VLDB_POP_fp6_dmy_ldb_fifo_fp6z_idx_fifo_1d_pop_mI_idx_pm_E6:
  case AIE4::VLDB_POP_fp6_dmy_ldb_fifo_mxfp6z_idx_fifo_1d_pop_mI_idx_pm_E6:
  case AIE4::
      VLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_mxfz_idx_normal_pop_mI_idx_pm_E6:
  case AIE4::
      VLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_mxiz_idx_normal_pop_mI_idx_pm_E6:
  case AIE4::VLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_qzf_idx_normal_pop_mI_idx_pm_E6:
  case AIE4::VLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_qzi_idx_normal_pop_mI_idx_pm_E6:
  case AIE4::VLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_zf_idx_normal_pop_mI_idx_pm_E6:
  case AIE4::VLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_zi_idx_normal_pop_mI_idx_pm_E6:
  case AIE4::
      VLDB_POP_ebs8_dmy_ldb_fifo_dmy_ldb_fifo_mxibz_idx_normal_pop_mI_idx_pm_E6:
  case AIE4::VLDB_POP_fp4_dmy_ldb_fifo_mxfp4z_idx_normal_pop_mI_idx_pm_E6:
  case AIE4::VLDB_POP_fp6_dmy_ldb_fifo_fp6z_idx_normal_pop_mI_idx_pm_E6:
  case AIE4::VLDB_POP_fp6_dmy_ldb_fifo_mxfp6z_idx_normal_pop_mI_idx_pm_E6:
    return {TiedRegOperands{
        /*DstOps=*/{{/*OpIdx=*/1, /*SubRegIdx=*/AIE4::sub_ptr},
                    {/*OpIdx=*/2, /*SubRegIdx=*/AIE4::sub_fifo},
                    {/*OpIdx=*/3, /*SubRegIdx=*/AIE4::sub_avail}},
        /*SrcOps=*/
        {{/*OpIdx=*/5, /*SubRegIdx=*/AIE4::sub_ptr},
         {/*OpIdx=*/6, /*SubRegIdx=*/AIE4::sub_fifo},
         {/*OpIdx=*/7, /*SubRegIdx=*/AIE4::sub_avail}},
        /*NewSuperClass=*/&AIE4::ePSRFLdFRegClass}};

  // ========================================================================
  // FIFO LOAD: Indexed 1D POP (idx_raw variant, no dst_out)
  // (outs ePS:$ptr_out, eLdFifoReg:$fifo_reg_out, mRF2b:$pos_out),
  // (ins eI/c5u:$dst, ePS:$ptr, eLdFifoReg:$fifo_reg, mRF2b:$pos [, eM:$mod])
  // Tied: ptr(0)=ptr(4), fifo(1)=fifo(5), pos(2)=pos(6)
  // ========================================================================
  case AIE4::
      VLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_mxfz_idx_fifo_1d_pop_mI_idx_raw_E6:
  case AIE4::
      VLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_mxiz_idx_fifo_1d_pop_mI_idx_raw_E6:
  case AIE4::
      VLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_qzf_idx_fifo_1d_pop_mI_idx_raw_E6:
  case AIE4::
      VLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_qzi_idx_fifo_1d_pop_mI_idx_raw_E6:
  case AIE4::
      VLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_zf_idx_fifo_1d_pop_mI_idx_raw_E6:
  case AIE4::
      VLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_zi_idx_fifo_1d_pop_mI_idx_raw_E6:
  case AIE4::
      VLDB_POP_ebs8_dmy_ldb_fifo_dmy_ldb_fifo_mxibz_idx_fifo_1d_pop_mI_idx_raw_E6:
  case AIE4::VLDB_POP_fp4_dmy_ldb_fifo_mxfp4z_idx_fifo_1d_pop_mI_idx_raw_E6:
  case AIE4::VLDB_POP_fp6_dmy_ldb_fifo_fp6z_idx_fifo_1d_pop_mI_idx_raw_E6:
  case AIE4::VLDB_POP_fp6_dmy_ldb_fifo_mxfp6z_idx_fifo_1d_pop_mI_idx_raw_E6:
  case AIE4::VLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_mxfz_fifo_1d_pop:
  case AIE4::
      VLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_mxfz_idx_normal_pop_mI_idx_raw_E6:
  case AIE4::VLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_mxfz_normal_pop:
  case AIE4::VLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_mxiz_fifo_1d_pop:
  case AIE4::
      VLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_mxiz_idx_normal_pop_mI_idx_raw_E6:
  case AIE4::VLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_mxiz_normal_pop:
  case AIE4::VLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_qzf_fifo_1d_pop:
  case AIE4::
      VLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_qzf_idx_normal_pop_mI_idx_raw_E6:
  case AIE4::VLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_qzf_normal_pop:
  case AIE4::VLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_qzi_fifo_1d_pop:
  case AIE4::
      VLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_qzi_idx_normal_pop_mI_idx_raw_E6:
  case AIE4::VLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_qzi_normal_pop:
  case AIE4::VLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_zf_idx_normal_pop_mI_idx_raw_E6:
  case AIE4::VLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_zi_fifo_1d_pop:
  case AIE4::VLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_zi_idx_normal_pop_mI_idx_raw_E6:
  case AIE4::VLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_zi_normal_pop:
  case AIE4::VLDB_POP_ebs8_dmy_ldb_fifo_dmy_ldb_fifo_mxibz_fifo_1d_pop:
  case AIE4::
      VLDB_POP_ebs8_dmy_ldb_fifo_dmy_ldb_fifo_mxibz_idx_normal_pop_mI_idx_raw_E6:
  case AIE4::VLDB_POP_ebs8_dmy_ldb_fifo_dmy_ldb_fifo_mxibz_normal_pop:
  case AIE4::VLDB_POP_fp4_dmy_ldb_fifo_mxfp4z_fifo_1d_pop:
  case AIE4::VLDB_POP_fp4_dmy_ldb_fifo_mxfp4z_idx_normal_pop_mI_idx_raw_E6:
  case AIE4::VLDB_POP_fp4_dmy_ldb_fifo_mxfp4z_normal_pop:
  case AIE4::VLDB_POP_fp6_dmy_ldb_fifo_fp6z_idx_normal_pop_mI_idx_raw_E6:
  case AIE4::VLDB_POP_fp6_dmy_ldb_fifo_mxfp6z_fifo_1d_pop:
  case AIE4::VLDB_POP_fp6_dmy_ldb_fifo_mxfp6z_idx_normal_pop_mI_idx_raw_E6:
  case AIE4::VLDB_POP_fp6_dmy_ldb_fifo_mxfp6z_normal_pop:
    return {TiedRegOperands{
        /*DstOps=*/{{/*OpIdx=*/0, /*SubRegIdx=*/AIE4::sub_ptr},
                    {/*OpIdx=*/1, /*SubRegIdx=*/AIE4::sub_fifo},
                    {/*OpIdx=*/2, /*SubRegIdx=*/AIE4::sub_avail}},
        /*SrcOps=*/
        {{/*OpIdx=*/4, /*SubRegIdx=*/AIE4::sub_ptr},
         {/*OpIdx=*/5, /*SubRegIdx=*/AIE4::sub_fifo},
         {/*OpIdx=*/6, /*SubRegIdx=*/AIE4::sub_avail}},
        /*NewSuperClass=*/&AIE4::ePSRFLdFRegClass}};

  // ========================================================================
  // FIFO LOAD: POP 2D (with dst vector, eDC output, eD input)
  // (outs DST, ePS, eLdFifoReg, mRF2a, eDC), (ins ePS, eLdFifoReg, mRF2a, eD)
  // Tied: ptr(1)=ptr(5), fifo(2)=fifo(6), avail(3)=avail(7)
  // ========================================================================
  case AIE4::VLDA_POP_2D_dmy_lda_fifo_x:
  case AIE4::VLDB_POP_2D_dmy_ldb_fifo_dmy_ldb_fifo_x:
  case AIE4::VLDA_POP_2D_dmy_lda_fifo_y:
  case AIE4::VLDB_POP_2D_dmy_ldb_fifo_dmy_ldb_fifo_y:
  case AIE4::VLD_POP_512_2D_pseudo:
  case AIE4::VLD_POP_1024_2D_pseudo:
    return {TiedRegOperands{
                /*DstOps=*/{{/*OpIdx=*/1, /*SubRegIdx=*/AIE4::sub_ptr},
                            {/*OpIdx=*/2, /*SubRegIdx=*/AIE4::sub_fifo},
                            {/*OpIdx=*/3, /*SubRegIdx=*/AIE4::sub_avail}},
                /*SrcOps=*/
                {{/*OpIdx=*/5, /*SubRegIdx=*/AIE4::sub_ptr},
                 {/*OpIdx=*/6, /*SubRegIdx=*/AIE4::sub_fifo},
                 {/*OpIdx=*/7, /*SubRegIdx=*/AIE4::sub_avail}},
                /*NewSuperClass=*/&AIE4::ePSRFLdFRegClass},
            TiedRegOperands{
                /*DstOps=*/{{/*OpIdx=*/4, /*SubRegIdx=*/AIE4::sub_dim_count}},
                /*SrcOp=*/
                {{/*OpIdx=*/8, /*SubRegIdx=*/AIE4::NoSubRegister,
                  /*SubRegsSplit=*/Split2DReg}}}};

  // ========================================================================
  // FIFO LOAD: POPX 2D (with dst vector, conf inputs, eDC output, eD input)
  // Tied: ptr(1)=ptr(7), fifo(2)=fifo(8), avail(3)=avail(9)
  // ========================================================================
  case AIE4::VLDA_POPX_2D:
  case AIE4::VLDB_POPX_2D:
  case AIE4::VLD_POPX_512_2D_pseudo:
    return {TiedRegOperands{
                /*DstOps=*/{{/*OpIdx=*/1, /*SubRegIdx=*/AIE4::sub_ptr},
                            {/*OpIdx=*/2, /*SubRegIdx=*/AIE4::sub_fifo},
                            {/*OpIdx=*/3, /*SubRegIdx=*/AIE4::sub_avail}},
                /*SrcOps=*/
                {{/*OpIdx=*/7, /*SubRegIdx=*/AIE4::sub_ptr},
                 {/*OpIdx=*/8, /*SubRegIdx=*/AIE4::sub_fifo},
                 {/*OpIdx=*/9, /*SubRegIdx=*/AIE4::sub_avail}},
                /*NewSuperClass=*/&AIE4::ePSRFLdFRegClass},
            TiedRegOperands{
                /*DstOps=*/{{/*OpIdx=*/4, /*SubRegIdx=*/AIE4::sub_dim_count}},
                /*SrcOp=*/
                {{/*OpIdx=*/10, /*SubRegIdx=*/AIE4::NoSubRegister,
                  /*SubRegsSplit=*/Split2DReg}}}};

  // ========================================================================
  // FIFO LOAD: POP 3D (with dst vector, eDCL/eDCH outputs, eDS input)
  // Tied: ptr(1)=ptr(6), fifo(2)=fifo(7), avail(3)=avail(8)
  // ========================================================================
  case AIE4::VLDA_POP_3D_dmy_lda_fifo_x:
  case AIE4::VLDB_POP_3D_dmy_ldb_fifo_dmy_ldb_fifo_x:
  case AIE4::VLDA_POP_3D_dmy_lda_fifo_y:
  case AIE4::VLDB_POP_3D_dmy_ldb_fifo_dmy_ldb_fifo_y:
  case AIE4::VLD_POP_512_3D_pseudo:
  case AIE4::VLD_POP_1024_3D_pseudo:
    return {
        TiedRegOperands{
            /*DstOps=*/{{/*OpIdx=*/1, /*SubRegIdx=*/AIE4::sub_ptr},
                        {/*OpIdx=*/2, /*SubRegIdx=*/AIE4::sub_fifo},
                        {/*OpIdx=*/3, /*SubRegIdx=*/AIE4::sub_avail}},
            /*SrcOps=*/
            {{/*OpIdx=*/6, /*SubRegIdx=*/AIE4::sub_ptr},
             {/*OpIdx=*/7, /*SubRegIdx=*/AIE4::sub_fifo},
             {/*OpIdx=*/8, /*SubRegIdx=*/AIE4::sub_avail}},
            /*NewSuperClass=*/&AIE4::ePSRFLdFRegClass},
        TiedRegOperands{
            /*DstOps=*/{{/*OpIdx=*/4, /*SubRegIdx=*/AIE4::sub_dim_count},
                        {/*OpIdx=*/5,
                         /*SubRegIdx=*/AIE4::sub_hi_dim_then_sub_dim_count}},
            /*SrcOp=*/
            {{/*OpIdx=*/9, /*SubRegIdx=*/AIE4::NoSubRegister,
              /*SubRegsSplit=*/Split3DReg}}}};

  // ========================================================================
  // FIFO LOAD: POPX 3D (with dst vector, conf inputs, eDCL/eDCH, eDS)
  // Tied: ptr(1)=ptr(8), fifo(2)=fifo(9), avail(3)=avail(10)
  // ========================================================================
  case AIE4::VLDA_POPX_3D:
  case AIE4::VLDB_POPX_3D:
  case AIE4::VLD_POPX_512_3D_pseudo:
    return {
        TiedRegOperands{
            /*DstOps=*/{{/*OpIdx=*/1, /*SubRegIdx=*/AIE4::sub_ptr},
                        {/*OpIdx=*/2, /*SubRegIdx=*/AIE4::sub_fifo},
                        {/*OpIdx=*/3, /*SubRegIdx=*/AIE4::sub_avail}},
            /*SrcOps=*/
            {{/*OpIdx=*/8, /*SubRegIdx=*/AIE4::sub_ptr},
             {/*OpIdx=*/9, /*SubRegIdx=*/AIE4::sub_fifo},
             {/*OpIdx=*/10, /*SubRegIdx=*/AIE4::sub_avail}},
            /*NewSuperClass=*/&AIE4::ePSRFLdFRegClass},
        TiedRegOperands{
            /*DstOps=*/{{/*OpIdx=*/4, /*SubRegIdx=*/AIE4::sub_dim_count},
                        {/*OpIdx=*/5,
                         /*SubRegIdx=*/AIE4::sub_hi_dim_then_sub_dim_count}},
            /*SrcOp=*/
            {{/*OpIdx=*/11, /*SubRegIdx=*/AIE4::NoSubRegister,
              /*SubRegsSplit=*/Split3DReg}}}};

  // ========================================================================
  // FIFO LOAD: Stream-switch FILL
  // (outs mSRFifo_wd:$sr_wd, eLdFifoReg, mRF2), (ins ePS, eLdFifoReg, mRF2)
  // The pointer is read only; sr_wd is the srFifo*_wd of the same index.
  // Tied: sr_wd(0), fifo(1)=fifo(4), pos(2)=pos(5), ptr(3)
  // ========================================================================
  case AIE4::VLDA_FILL_normal_fill_ss:
  case AIE4::VLDB_FILL_normal_fill_ss:
    return {TiedRegOperands{
        /*DstOps=*/{{/*OpIdx=*/0, /*SubRegIdx=*/AIE4::sub_srwd},
                    {/*OpIdx=*/1, /*SubRegIdx=*/AIE4::sub_fifo},
                    {/*OpIdx=*/2, /*SubRegIdx=*/AIE4::sub_avail}},
        /*SrcOps=*/
        {{/*OpIdx=*/3, /*SubRegIdx=*/AIE4::sub_ptr},
         {/*OpIdx=*/4, /*SubRegIdx=*/AIE4::sub_fifo},
         {/*OpIdx=*/5, /*SubRegIdx=*/AIE4::sub_avail}},
        /*NewSuperClass=*/&AIE4::ePSRFLdFRegClass}};

  // ========================================================================
  // FIFO LOAD: Stream-switch POP (with dst)
  // (outs DST, mSRFifo_wd:$sr_wd, eLdFifoReg, mRF2),
  // (ins ePS, eLdFifoReg, mRF2)
  // The pointer is read only; sr_wd is the srFifo*_wd of the same index.
  // Tied: sr_wd(1), fifo(2)=fifo(5), pos(3)=pos(6), ptr(4)
  // ========================================================================
  case AIE4::VLDA_POP_dmy_lda_fifo_mxfy_normal_ss_pop:
  case AIE4::VLDA_POP_dmy_lda_fifo_mxiy_normal_ss_pop:
  case AIE4::VLDA_POP_dmy_lda_fifo_r:
  case AIE4::VLDA_POP_dmy_lda_fifo_x_normal_ss_pop:
  case AIE4::VLDA_POP_dmy_lda_fifo_y_normal_ss_pop:
  case AIE4::VLDA_POP_ebs8_dmy_lda_fifo_mxiby_normal_ss_pop:
  case AIE4::VLDA_POP_fp4_dmy_lda_fifo_mxfp4_normal_ss_pop:
  case AIE4::VLDA_POP_fp6_dmy_lda_fifo_fp6_normal_ss_pop:
  case AIE4::VLDA_POP_fp6_dmy_lda_fifo_mxfp6_normal_ss_pop:
  case AIE4::VLDB_POP_UNPACK_4x_dmy_ldb_fifo_unpack_4x_unpackSign0:
  case AIE4::VLDB_POP_UNPACK_4x_dmy_ldb_fifo_unpack_4x_unpackSign1:
  case AIE4::VLDB_POP_UNPACK_8x_dmy_ldb_fifo_unpack_8x_unpackSign0:
  case AIE4::VLDB_POP_UNPACK_8x_dmy_ldb_fifo_unpack_8x_unpackSign1:
  case AIE4::VLDB_POP_dmy_ldb_fifo2_dmy_ldb_fifo_mxfy_normal_ss_pop:
  case AIE4::VLDB_POP_dmy_ldb_fifo2_dmy_ldb_fifo_mxiy_normal_ss_pop:
  case AIE4::VLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_x_normal_ss_pop:
  case AIE4::VLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_y_normal_ss_pop:
  case AIE4::VLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_zf_normal_ss_pop:
  case AIE4::VLDB_POP_ebs8_dmy_ldb_fifo2_dmy_ldb_fifo_mxiby_normal_ss_pop:
  case AIE4::VLDB_POP_fp4_dmy_ldb_fifo_mxfp4_normal_ss_pop:
  case AIE4::VLDB_POP_fp6_dmy_ldb_fifo_fp6_normal_ss_pop:
  case AIE4::VLDB_POP_fp6_dmy_ldb_fifo_fp6z_normal_ss_pop:
  case AIE4::VLDB_POP_fp6_dmy_ldb_fifo_mxfp6_normal_ss_pop:
    return {TiedRegOperands{
        /*DstOps=*/{{/*OpIdx=*/1, /*SubRegIdx=*/AIE4::sub_srwd},
                    {/*OpIdx=*/2, /*SubRegIdx=*/AIE4::sub_fifo},
                    {/*OpIdx=*/3, /*SubRegIdx=*/AIE4::sub_avail}},
        /*SrcOps=*/
        {{/*OpIdx=*/4, /*SubRegIdx=*/AIE4::sub_ptr},
         {/*OpIdx=*/5, /*SubRegIdx=*/AIE4::sub_fifo},
         {/*OpIdx=*/6, /*SubRegIdx=*/AIE4::sub_avail}},
        /*NewSuperClass=*/&AIE4::ePSRFLdFRegClass}};

  // ========================================================================
  // FIFO LOAD: Stream-switch POP to staging (no dst_out)
  // (outs mSRFifo_wd:$sr_wd, eLdFifoReg, mRF2b),
  // (ins eI/c5u:$dst, ePS, eLdFifoReg, mRF2b)
  // The pointer is read only; sr_wd is the srFifo*_wd of the same index.
  // Tied: sr_wd(0), fifo(1)=fifo(5), pos(2)=pos(6), ptr(4)
  // ========================================================================
  case AIE4::VLDB_POP_UNPACK_4x_dmy_ldb_fifo_unpack_4x_z_unpackSign0:
  case AIE4::VLDB_POP_UNPACK_4x_dmy_ldb_fifo_unpack_4x_z_unpackSign1:
  case AIE4::
      VLDB_POP_UNPACK_4x_dmy_ldb_fifo_unpack_4x_zi_mI_idx_raw_E6_unpackSign0:
  case AIE4::
      VLDB_POP_UNPACK_4x_dmy_ldb_fifo_unpack_4x_zi_mI_idx_raw_E6_unpackSign1:
  case AIE4::VLDB_POP_UNPACK_8x_dmy_ldb_fifo_unpack_8x_z_unpackSign0:
  case AIE4::VLDB_POP_UNPACK_8x_dmy_ldb_fifo_unpack_8x_z_unpackSign1:
  case AIE4::
      VLDB_POP_UNPACK_8x_dmy_ldb_fifo_unpack_8x_zi_mI_idx_raw_E6_unpackSign0:
  case AIE4::
      VLDB_POP_UNPACK_8x_dmy_ldb_fifo_unpack_8x_zi_mI_idx_raw_E6_unpackSign1:
  case AIE4::
      VLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_mxfz_idx_normal_ss_pop_mI_idx_raw_E6:
  case AIE4::VLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_mxfz_normal_ss_pop:
  case AIE4::
      VLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_mxiz_idx_normal_ss_pop_mI_idx_raw_E6:
  case AIE4::VLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_mxiz_normal_ss_pop:
  case AIE4::
      VLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_qzf_idx_normal_ss_pop_mI_idx_raw_E6:
  case AIE4::VLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_qzf_normal_ss_pop:
  case AIE4::
      VLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_qzi_idx_normal_ss_pop_mI_idx_raw_E6:
  case AIE4::VLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_qzi_normal_ss_pop:
  case AIE4::
      VLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_zf_idx_normal_ss_pop_mI_idx_raw_E6:
  case AIE4::
      VLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_zi_idx_normal_ss_pop_mI_idx_raw_E6:
  case AIE4::VLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_zi_normal_ss_pop:
  case AIE4::
      VLDB_POP_ebs8_dmy_ldb_fifo_dmy_ldb_fifo_mxibz_idx_normal_ss_pop_mI_idx_raw_E6:
  case AIE4::VLDB_POP_ebs8_dmy_ldb_fifo_dmy_ldb_fifo_mxibz_normal_ss_pop:
  case AIE4::VLDB_POP_fp4_dmy_ldb_fifo_mxfp4z_idx_normal_ss_pop_mI_idx_raw_E6:
  case AIE4::VLDB_POP_fp4_dmy_ldb_fifo_mxfp4z_normal_ss_pop:
  case AIE4::VLDB_POP_fp6_dmy_ldb_fifo_fp6z_idx_normal_ss_pop_mI_idx_raw_E6:
  case AIE4::VLDB_POP_fp6_dmy_ldb_fifo_mxfp6z_idx_normal_ss_pop_mI_idx_raw_E6:
  case AIE4::VLDB_POP_fp6_dmy_ldb_fifo_mxfp6z_normal_ss_pop:
    return {TiedRegOperands{
        /*DstOps=*/{{/*OpIdx=*/0, /*SubRegIdx=*/AIE4::sub_srwd},
                    {/*OpIdx=*/1, /*SubRegIdx=*/AIE4::sub_fifo},
                    {/*OpIdx=*/2, /*SubRegIdx=*/AIE4::sub_avail}},
        /*SrcOps=*/
        {{/*OpIdx=*/4, /*SubRegIdx=*/AIE4::sub_ptr},
         {/*OpIdx=*/5, /*SubRegIdx=*/AIE4::sub_fifo},
         {/*OpIdx=*/6, /*SubRegIdx=*/AIE4::sub_avail}},
        /*NewSuperClass=*/&AIE4::ePSRFLdFRegClass}};

  // ========================================================================
  // FIFO LOAD: Stream-switch POP to staging (idx_pm, with dst_out)
  // (outs mSRFifo_wd:$sr_wd, eI:$dst_out, eLdFifoReg, mRF2b),
  // (ins eI:$dst, ePS, eLdFifoReg, mRF2b)
  // The pointer is read only; sr_wd is the srFifo*_wd of the same index.
  // Tied: sr_wd(0), fifo(2)=fifo(6), pos(3)=pos(7), ptr(5)
  // ========================================================================
  case AIE4::
      VLDB_POP_UNPACK_4x_dmy_ldb_fifo_unpack_4x_zi_mI_idx_pm_E6_unpackSign0:
  case AIE4::
      VLDB_POP_UNPACK_4x_dmy_ldb_fifo_unpack_4x_zi_mI_idx_pm_E6_unpackSign1:
  case AIE4::
      VLDB_POP_UNPACK_8x_dmy_ldb_fifo_unpack_8x_zi_mI_idx_pm_E6_unpackSign0:
  case AIE4::
      VLDB_POP_UNPACK_8x_dmy_ldb_fifo_unpack_8x_zi_mI_idx_pm_E6_unpackSign1:
  case AIE4::
      VLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_mxfz_idx_normal_ss_pop_mI_idx_pm_E6:
  case AIE4::
      VLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_mxiz_idx_normal_ss_pop_mI_idx_pm_E6:
  case AIE4::
      VLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_qzf_idx_normal_ss_pop_mI_idx_pm_E6:
  case AIE4::
      VLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_qzi_idx_normal_ss_pop_mI_idx_pm_E6:
  case AIE4::
      VLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_zf_idx_normal_ss_pop_mI_idx_pm_E6:
  case AIE4::
      VLDB_POP_dmy_ldb_fifo_dmy_ldb_fifo_zi_idx_normal_ss_pop_mI_idx_pm_E6:
  case AIE4::
      VLDB_POP_ebs8_dmy_ldb_fifo_dmy_ldb_fifo_mxibz_idx_normal_ss_pop_mI_idx_pm_E6:
  case AIE4::VLDB_POP_fp4_dmy_ldb_fifo_mxfp4z_idx_normal_ss_pop_mI_idx_pm_E6:
  case AIE4::VLDB_POP_fp6_dmy_ldb_fifo_fp6z_idx_normal_ss_pop_mI_idx_pm_E6:
  case AIE4::VLDB_POP_fp6_dmy_ldb_fifo_mxfp6z_idx_normal_ss_pop_mI_idx_pm_E6:
    return {TiedRegOperands{
        /*DstOps=*/{{/*OpIdx=*/0, /*SubRegIdx=*/AIE4::sub_srwd},
                    {/*OpIdx=*/2, /*SubRegIdx=*/AIE4::sub_fifo},
                    {/*OpIdx=*/3, /*SubRegIdx=*/AIE4::sub_avail}},
        /*SrcOps=*/
        {{/*OpIdx=*/5, /*SubRegIdx=*/AIE4::sub_ptr},
         {/*OpIdx=*/6, /*SubRegIdx=*/AIE4::sub_fifo},
         {/*OpIdx=*/7, /*SubRegIdx=*/AIE4::sub_avail}},
        /*NewSuperClass=*/&AIE4::ePSRFLdFRegClass}};

  default:
    return {};
  }
}

TiedRegOperands
AIE4InstrInfo::getTiedRegInfoForSplitting(unsigned Opcode) const {
  const auto &TiedRegInfoVector = getTiedRegInfo(Opcode);
  unsigned Size = TiedRegInfoVector.size();
  assert(Size >= 1 && "Expected to have tied register info");

  for (auto &TiedRegInfo : TiedRegInfoVector) {
    if (TiedRegInfo.SrcOps.size() > 1)
      continue;
    if (TiedRegInfo.canSplitSrcOps())
      return TiedRegInfo;
  }
  return {};
}
unsigned AIE4InstrInfo::getGenericIndexedMatrixInsertOpcode() const {
  return AIE4::G_AIE_INSERT_MATRIX_INDEXED;
}

unsigned AIE4InstrInfo::getGenericIndexedMatrixExtractOpcode() const {
  return AIE4::G_AIE_EXTRACT_MATRIX_INDEXED;
}

unsigned AIE4InstrInfo::getGenericIndexAddOpcode() const {
  return AIE4::G_AIE_ADD_IDX;
}

unsigned AIE4InstrInfo::getGenericIndexedStagingInsertOpcode() const {
  return AIE4::G_AIE_INSERT_STAGING_INDEXED;
}

unsigned AIE4InstrInfo::getGenericPostIncStagingInsertOpcode() const {
  return AIE4::G_AIE_INSERT_STAGING_AUTOINC;
}

std::optional<unsigned>
AIE4InstrInfo::getUpdateValueOperandIdx(unsigned Opcode) const {
  switch (Opcode) {
  // (MatDst, [IdxDst,] MatSrc, InsertVal, IdxSrc)
  case AIE4::G_AIE_INSERT_MATRIX_INDEXED:
    return 2;
  case AIE4::G_AIE_INSERT_MATRIX_AUTOINC:
    return 3;
  // ([IdxDst,] intrin, InsertVal, IdxSrc [, Mode])
  case AIE4::G_AIE_INSERT_STAGING_INDEXED:
    return 1;
  case AIE4::G_AIE_INSERT_STAGING_AUTOINC:
    return 2;
  default:
    return std::nullopt;
  }
}

unsigned
AIE4InstrInfo::getGenericIndexedMatrixDstSrcOpcode(bool HasSideEffects) const {
  return HasSideEffects ? AIE4::G_AIE_INTRINSIC_W_SIDE_EFFECTS_DST_SRC_INDEXED
                        : AIE4::G_AIE_INTRINSIC_DST_SRC_INDEXED;
}

unsigned
AIE4InstrInfo::getGenericPostIncMatrixDstSrcOpcode(bool HasSideEffects) const {
  return HasSideEffects
             ? AIE4::G_AIE_INTRINSIC_W_SIDE_EFFECTS_DST_AUTOINC_SRC_INDEXED
             : AIE4::G_AIE_INTRINSIC_DST_AUTOINC_SRC_INDEXED;
}

std::optional<unsigned> AIE4InstrInfo::getGenericMXStagingFifoLoadOpcode(
    unsigned NumDims, bool IsStreaming, bool IsAutoInc) const {
  if (IsStreaming) {
    assert(NumDims == 0 && "Stream pops have no addressing dimensions");
    return IsAutoInc ? AIE4::G_AIE_MX_AUTOINC_INDEXED_STAGING_FIFO_SS_LOAD
                     : AIE4::G_AIE_MX_INDEXED_STAGING_FIFO_SS_LOAD;
  }
  switch (NumDims) {
  case 0:
    return IsAutoInc ? AIE4::G_AIE_MX_AUTOINC_INDEXED_STAGING_FIFO_LOAD
                     : AIE4::G_AIE_MX_INDEXED_STAGING_FIFO_LOAD;
  case 1:
    return IsAutoInc ? AIE4::G_AIE_MX_AUTOINC_INDEXED_STAGING_FIFO_POSTINC_LOAD
                     : AIE4::G_AIE_MX_INDEXED_STAGING_FIFO_POSTINC_LOAD;
  case 2:
    return IsAutoInc
               ? AIE4::G_AIE_MX_AUTOINC_INDEXED_STAGING_FIFO_POSTINC_2D_LOAD
               : AIE4::G_AIE_MX_INDEXED_STAGING_FIFO_POSTINC_2D_LOAD;
  case 3:
    return IsAutoInc
               ? AIE4::G_AIE_MX_AUTOINC_INDEXED_STAGING_FIFO_POSTINC_3D_LOAD
               : AIE4::G_AIE_MX_INDEXED_STAGING_FIFO_POSTINC_3D_LOAD;
  default:
    return std::nullopt;
  }
}

std::optional<unsigned>
AIE4InstrInfo::getGenericStagingStreamLoadOpcode(bool IsAutoInc) const {
  return IsAutoInc ? AIE4::G_AIE_AUTOINC_INDEXED_STAGING_SS_LOAD
                   : AIE4::G_AIE_INDEXED_STAGING_SS_LOAD;
}

unsigned
AIE4InstrInfo::getGenericIndexedStagingLoadOpcode(unsigned Opc,
                                                  bool IsPostInc) const {
  if (IsPostInc) {
    switch (Opc) {
    case TargetOpcode::G_LOAD:
      return AIE4::G_AIE_AUTOINC_INDEXED_STAGING_LOAD;
    case AIE4::G_AIE_OFFSET_LOAD:
      return AIE4::G_AIE_AUTOINC_INDEXED_STAGING_OFFSET_LOAD;
    case AIE4::G_AIE_POSTINC_LOAD:
      return AIE4::G_AIE_AUTOINC_INDEXED_STAGING_POSTINC_LOAD;
    case AIE4::G_AIE_POSTINC_2D_LOAD:
      return AIE4::G_AIE_AUTOINC_INDEXED_STAGING_POSTINC_2D_LOAD;
    case AIE4::G_AIE_POSTINC_3D_LOAD:
      return AIE4::G_AIE_AUTOINC_INDEXED_STAGING_POSTINC_3D_LOAD;
    default:
      llvm_unreachable("not a load");
    }
  } else {
    switch (Opc) {
    case TargetOpcode::G_LOAD:
      return AIE4::G_AIE_INDEXED_STAGING_LOAD;
    case AIE4::G_AIE_OFFSET_LOAD:
      return AIE4::G_AIE_INDEXED_STAGING_OFFSET_LOAD;
    case AIE4::G_AIE_POSTINC_LOAD:
      return AIE4::G_AIE_INDEXED_STAGING_POSTINC_LOAD;
    case AIE4::G_AIE_POSTINC_2D_LOAD:
      return AIE4::G_AIE_INDEXED_STAGING_POSTINC_2D_LOAD;
    case AIE4::G_AIE_POSTINC_3D_LOAD:
      return AIE4::G_AIE_INDEXED_STAGING_POSTINC_3D_LOAD;
    default:
      llvm_unreachable("not a load");
    }
  }
}

unsigned
AIE4InstrInfo::getGenericIndexedMatrixLoadStoreOpcode(unsigned Opc,
                                                      bool IsPostInc) const {
  if (IsPostInc) {
    switch (Opc) {
    case TargetOpcode::G_LOAD:
      return AIE4::G_AIE_AUTOINC_INDEXED_LOAD;
    case AIE4::G_AIE_OFFSET_LOAD:
      return AIE4::G_AIE_AUTOINC_INDEXED_OFFSET_LOAD;
    case AIE4::G_AIE_POSTINC_LOAD:
      return AIE4::G_AIE_AUTOINC_INDEXED_POSTINC_LOAD;
    case AIE4::G_AIE_POSTINC_2D_LOAD:
      return AIE4::G_AIE_AUTOINC_INDEXED_POSTINC_2D_LOAD;
    case AIE4::G_AIE_POSTINC_3D_LOAD:
      return AIE4::G_AIE_AUTOINC_INDEXED_POSTINC_3D_LOAD;
    case TargetOpcode::G_STORE:
      return AIE4::G_AIE_AUTOINC_INDEXED_STORE;
    case AIE4::G_AIE_OFFSET_STORE:
      return AIE4::G_AIE_AUTOINC_INDEXED_OFFSET_STORE;
    case AIE4::G_AIE_POSTINC_STORE:
      return AIE4::G_AIE_AUTOINC_INDEXED_POSTINC_STORE;
    case AIE4::G_AIE_POSTINC_2D_STORE:
      return AIE4::G_AIE_AUTOINC_INDEXED_POSTINC_2D_STORE;
    case AIE4::G_AIE_POSTINC_3D_STORE:
      return AIE4::G_AIE_AUTOINC_INDEXED_POSTINC_3D_STORE;
    default:
      llvm_unreachable("not a load/store");
    }
  } else {
    switch (Opc) {
    case TargetOpcode::G_LOAD:
      return AIE4::G_AIE_INDEXED_LOAD;
    case AIE4::G_AIE_OFFSET_LOAD:
      return AIE4::G_AIE_INDEXED_OFFSET_LOAD;
    case AIE4::G_AIE_POSTINC_LOAD:
      return AIE4::G_AIE_INDEXED_POSTINC_LOAD;
    case AIE4::G_AIE_POSTINC_2D_LOAD:
      return AIE4::G_AIE_INDEXED_POSTINC_2D_LOAD;
    case AIE4::G_AIE_POSTINC_3D_LOAD:
      return AIE4::G_AIE_INDEXED_POSTINC_3D_LOAD;
    case TargetOpcode::G_STORE:
      return AIE4::G_AIE_INDEXED_STORE;
    case AIE4::G_AIE_OFFSET_STORE:
      return AIE4::G_AIE_INDEXED_OFFSET_STORE;
    case AIE4::G_AIE_POSTINC_STORE:
      return AIE4::G_AIE_INDEXED_POSTINC_STORE;
    case AIE4::G_AIE_POSTINC_2D_STORE:
      return AIE4::G_AIE_INDEXED_POSTINC_2D_STORE;
    case AIE4::G_AIE_POSTINC_3D_STORE:
      return AIE4::G_AIE_INDEXED_POSTINC_3D_STORE;
    default:
      llvm_unreachable("not a load/store");
    }
  }
}

bool AIE4InstrInfo::isPostincIndexedLoadStoreOpcode(unsigned Opcode) const {
  switch (Opcode) {
  case AIE4::G_AIE_AUTOINC_INDEXED_LOAD:
  case AIE4::G_AIE_AUTOINC_INDEXED_OFFSET_LOAD:
  case AIE4::G_AIE_AUTOINC_INDEXED_POSTINC_LOAD:
  case AIE4::G_AIE_AUTOINC_INDEXED_POSTINC_2D_LOAD:
  case AIE4::G_AIE_AUTOINC_INDEXED_POSTINC_3D_LOAD:
  case AIE4::G_AIE_AUTOINC_INDEXED_STORE:
  case AIE4::G_AIE_AUTOINC_INDEXED_OFFSET_STORE:
  case AIE4::G_AIE_AUTOINC_INDEXED_POSTINC_STORE:
  case AIE4::G_AIE_AUTOINC_INDEXED_POSTINC_2D_STORE:
  case AIE4::G_AIE_AUTOINC_INDEXED_POSTINC_3D_STORE:
    return true;
  default:
    return false;
  }
}

Register AIE4InstrInfo::getPackSignCReg() const { return AIE4::packSign0; }

Register AIE4InstrInfo::getUnpackSignCReg() const { return AIE4::unpackSign0; }

unsigned AIE4InstrInfo::getMoveToMSOpcode(MachineInstr &I,
                                          unsigned ConstTLastVal) const {
  const bool UseTLastImm = (ConstTLastVal == 0);
  const unsigned IntrinsicID = cast<GIntrinsic>(I).getIntrinsicID();
  switch (IntrinsicID) {
  case Intrinsic::aie4_put_ms:
    return UseTLastImm ? AIE4::MOV_st_mMStream_tlast_imm : AIE4::MOV_tlast;
  case Intrinsic::aie4_put_ms_v8:
    return UseTLastImm ? AIE4::VMOV_st_mv_vec256b2ms_mMStream_tlast_imm
                       : AIE4::VMOV_tlast_mv_vec256b2ms;
  case Intrinsic::aie4_put_ms_v16:
    return UseTLastImm ? AIE4::VMOV_st_mv_vec2ms_mMStream_tlast_imm
                       : AIE4::VMOV_tlast_mv_vec2ms;
  default:
    llvm_unreachable("Unexpected Intrinsic ID");
  }
}

int AIE4InstrInfo::getCoreStallCycleAfterLock() const { return 1; }

// Acquire operations include conditional variants.
bool AIE4InstrInfo::isAcquire(unsigned Opc) const {
  switch (Opc) {
  default:
    break;
  case AIE4::ACQ_COND_acquire_cond_mLockId_imm:
  case AIE4::ACQ_COND_acquire_cond_mLockId_reg:
  case AIE4::ACQ_COND_acquire_cond_imm_mLockId_imm:
  case AIE4::ACQ_COND_acquire_cond_imm_mLockId_reg:
  case AIE4::ACQ_mLockId_imm:
  case AIE4::ACQ_mLockId_reg:
    return true;
  }
  return false;
}

// Release operations include conditional variants.
bool AIE4InstrInfo::isRelease(unsigned Opc) const {
  switch (Opc) {
  default:
    break;
  case AIE4::REL_COND_release_cond_mLockId_imm:
  case AIE4::REL_COND_release_cond_mLockId_reg:
  case AIE4::REL_COND_release_cond_imm_mLockId_imm:
  case AIE4::REL_COND_release_cond_imm_mLockId_reg:
  case AIE4::REL_mLockId_imm:
  case AIE4::REL_mLockId_reg:
    return true;
  }
  return false;
}

// CoreResumeCycle is used by LockDelays as:
// lock→memory latency = CoreResumeCycle - getFirstMemoryCycle(memory_instr) + 1
//
// To derive the value for a new target, take any expected lock→memory latency
// from the hardware spec and invert:
// CoreResumeCycle = lock→memory_latency + getFirstMemoryCycle(memory_instr) - 1
//
// For AIE4 (scalar store/load have getFirstMemoryCycle = 5/4 respectively):
//   acquire→store = 4 cycles → 4 + 5 - 1 = 8;
//   acquire→load  = 4 cycles → 4 + 4 - 1 = 7.
// Verification with other memory variants:
//   acquire→CONV   = 8 - 6 + 1 = 3;  acquire→SRS   = 8 - 7 + 1 = 2.
//   acquire→lda.s8 = 7 - 4 + 1 = 4;  acquire→vlda.{ups,fill,fillx} = 4.
int AIE4InstrInfo::getCoreResumeCycleAfterAcquireStore() const { return 8; }
int AIE4InstrInfo::getCoreResumeCycleAfterAcquireLoad() const { return 7; }
// release→store = 1 cycle  → 1 + 5 - 1 = 5;
// release→load = 1 cycle → 1 + 4 - 1 = 4.
// Both release→store and release→load require only Delay=1: the
// release lock and both st/lda consume their shared lock resource at the same
// pipeline stage (E3), so conflict only occurs at co-issue; consecutive
// scheduling is always safe.
// The remaining store variants are naturally safe after release (latency ≤ 0
// means no constraint):
//   release→CONV = 5 - 6 + 1 = 0;  release→SRS = 5 - 7 + 1 = -1.
int AIE4InstrInfo::getCoreResumeCycleAfterReleaseStore() const { return 5; }
int AIE4InstrInfo::getCoreResumeCycleAfterReleaseLoad() const { return 4; }

// Returns true for TM load/store scheduling classes.
static bool isTMLockOrderingClass(unsigned SchedClass) {
  switch (SchedClass) {
  case AIE4::Sched::II_LDA_TM_2D:
  case AIE4::Sched::II_LDA_TM_3D:
  case AIE4::Sched::II_LDA_TM_idx:
  case AIE4::Sched::II_LDA_TM_idx_imm:
  case AIE4::Sched::II_LDA_TM_pstm_nrm:
  case AIE4::Sched::II_LDA_TM_pstm_nrm_imm:
  case AIE4::Sched::II_ST_TM_2D:
  case AIE4::Sched::II_ST_TM_3D:
  case AIE4::Sched::II_ST_TM_idx:
  case AIE4::Sched::II_ST_TM_idx_imm:
  case AIE4::Sched::II_ST_TM_pstm_nrm:
  case AIE4::Sched::II_ST_TM_pstm_nrm_imm:
    return true;
  default:
    return false;
  }
}

// Returns true for stream-SS instructions (vmovx/vmovb/vmova ss), which hold
// no lckLdRsrc / lckStRsrc tokens per the architecture specification and
// therefore require no lock-ordering edges.
static bool hasNoLockOrderingConstraint(unsigned SchedClass) {
  if (isTMLockOrderingClass(SchedClass))
    return true;
  switch (SchedClass) {
  // vmovx ss
  case AIE4::Sched::II_VMOVX_mv_ss2q_b:
  case AIE4::Sched::II_VMOVX_mv_ss2y:
  case AIE4::Sched::II_VMOVX_mv_ss2z_fp8_b:
  case AIE4::Sched::II_VMOVX_mv_ss2z_fp8_idx_b_mI_idx_pm_E5:
  case AIE4::Sched::II_VMOVX_mv_ss2z_fp8_idx_b_mI_idx_raw_E5:
  case AIE4::Sched::II_VMOVX_mv_ss2z_int_b:
  case AIE4::Sched::II_VMOVX_mv_ss2z_int_idx_b_mI_idx_pm_E5:
  case AIE4::Sched::II_VMOVX_mv_ss2z_int_idx_b_mI_idx_raw_E5:
  case AIE4::Sched::II_VMOVX_mv_wssm2v:
  // vmovb ss
  case AIE4::Sched::II_VMOVB_mv_ss2q:
  case AIE4::Sched::II_VMOVB_mv_ss2z_fp8:
  case AIE4::Sched::II_VMOVB_mv_ss2z_fp8_idx_mI_idx_pm_E5:
  case AIE4::Sched::II_VMOVB_mv_ss2z_fp8_idx_mI_idx_raw_E5:
  case AIE4::Sched::II_VMOVB_mv_ss2z_int:
  case AIE4::Sched::II_VMOVB_mv_ss2z_int_idx_mI_idx_pm_E5:
  case AIE4::Sched::II_VMOVB_mv_ss2z_int_idx_mI_idx_raw_E5:
  case AIE4::Sched::II_VMOVB_mv_ssb2scl:
  case AIE4::Sched::II_VMOVB_mv_wssb2v:
  // vmova ss
  case AIE4::Sched::II_VMOVA_mv_ssa2scl:
  case AIE4::Sched::II_VMOVA_mv_wssa2v:
  // vmovb.conv.fp8.fp4 ss
  case AIE4::Sched::II_VMOVB_CONV_fp8_fp4_mv_ss2ups_z2f8_b:
  case AIE4::Sched::II_VMOVB_CONV_fp8_fp4_mv_ss2ups_z2f8_idx_b_mI_idx_pm_E5:
  case AIE4::Sched::II_VMOVB_CONV_fp8_fp4_mv_ss2ups_z2f8_idx_b_mI_idx_raw_E5:
  // vmovb.unpack.2x ss
  case AIE4::Sched::II_VMOVB_UNPACK_2x_mv_ssb_unpack_y_unpackSign0:
  case AIE4::Sched::II_VMOVB_UNPACK_2x_mv_ssb_unpack_y_unpackSign1:
  case AIE4::Sched::II_VMOVB_UNPACK_2x_mv_ssb_unpack_zi_unpackSign0:
  case AIE4::Sched::II_VMOVB_UNPACK_2x_mv_ssb_unpack_zi_unpackSign1:
  case AIE4::Sched::
      II_VMOVB_UNPACK_2x_mv_ssb_unpack_zi_idx_mI_idx_pm_E5_unpackSign0:
  case AIE4::Sched::
      II_VMOVB_UNPACK_2x_mv_ssb_unpack_zi_idx_mI_idx_pm_E5_unpackSign1:
  case AIE4::Sched::
      II_VMOVB_UNPACK_2x_mv_ssb_unpack_zi_idx_mI_idx_raw_E5_unpackSign0:
  case AIE4::Sched::
      II_VMOVB_UNPACK_2x_mv_ssb_unpack_zi_idx_mI_idx_raw_E5_unpackSign1:
  // vmova.conv.* ss (stream SS A CONV, including mDM0/mDM1 output variants)
  case AIE4::Sched::II_VMOVA_CONV_fp32_bf16_mv_ss2ups_x2f16:
  case AIE4::Sched::II_VMOVA_CONV_fp32_bf16_mv_ss2ups_y2f16_mDM0_imm:
  case AIE4::Sched::II_VMOVA_CONV_fp32_bf16_mv_ss2ups_y2f16_mDM1_imm:
  case AIE4::Sched::
      II_VMOVA_CONV_fp32_bf16_mv_ss2ups_y2f16_idx_mDM0_idx_mI_idx_pm_E5:
  case AIE4::Sched::
      II_VMOVA_CONV_fp32_bf16_mv_ss2ups_y2f16_idx_mDM0_idx_mI_idx_raw_E5:
  case AIE4::Sched::
      II_VMOVA_CONV_fp32_bf16_mv_ss2ups_y2f16_idx_mDM1_idx_mI_idx_pm_E5:
  case AIE4::Sched::
      II_VMOVA_CONV_fp32_bf16_mv_ss2ups_y2f16_idx_mDM1_idx_mI_idx_raw_E5:
  case AIE4::Sched::II_VMOVA_CONV_fp32_fp16_mv_ss2ups_x2f16:
  case AIE4::Sched::II_VMOVA_CONV_fp32_fp16_mv_ss2ups_y2f16_mDM0_imm:
  case AIE4::Sched::II_VMOVA_CONV_fp32_fp16_mv_ss2ups_y2f16_mDM1_imm:
  case AIE4::Sched::
      II_VMOVA_CONV_fp32_fp16_mv_ss2ups_y2f16_idx_mDM0_idx_mI_idx_pm_E5:
  case AIE4::Sched::
      II_VMOVA_CONV_fp32_fp16_mv_ss2ups_y2f16_idx_mDM0_idx_mI_idx_raw_E5:
  case AIE4::Sched::
      II_VMOVA_CONV_fp32_fp16_mv_ss2ups_y2f16_idx_mDM1_idx_mI_idx_pm_E5:
  case AIE4::Sched::
      II_VMOVA_CONV_fp32_fp16_mv_ss2ups_y2f16_idx_mDM1_idx_mI_idx_raw_E5:
  // vmova.ups.2x ss
  case AIE4::Sched::II_VMOVA_UPS_2x_mv_ss2ups_x2c_core_upsSign0:
  case AIE4::Sched::II_VMOVA_UPS_2x_mv_ss2ups_x2c_core_upsSign1:
  case AIE4::Sched::II_VMOVA_UPS_2x_mv_ss2ups_y2d_core_mDM0_imm_upsSign0:
  case AIE4::Sched::II_VMOVA_UPS_2x_mv_ss2ups_y2d_core_mDM0_imm_upsSign1:
  case AIE4::Sched::II_VMOVA_UPS_2x_mv_ss2ups_y2d_core_mDM1_imm_upsSign0:
  case AIE4::Sched::II_VMOVA_UPS_2x_mv_ss2ups_y2d_core_mDM1_imm_upsSign1:
  case AIE4::Sched::
      II_VMOVA_UPS_2x_mv_ss2ups_y2d_core_idx_mDM0_idx_mI_idx_pm_E7_upsSign0:
  case AIE4::Sched::
      II_VMOVA_UPS_2x_mv_ss2ups_y2d_core_idx_mDM0_idx_mI_idx_pm_E7_upsSign1:
  case AIE4::Sched::
      II_VMOVA_UPS_2x_mv_ss2ups_y2d_core_idx_mDM0_idx_mI_idx_raw_E7_upsSign0:
  case AIE4::Sched::
      II_VMOVA_UPS_2x_mv_ss2ups_y2d_core_idx_mDM0_idx_mI_idx_raw_E7_upsSign1:
  case AIE4::Sched::
      II_VMOVA_UPS_2x_mv_ss2ups_y2d_core_idx_mDM1_idx_mI_idx_pm_E7_upsSign0:
  case AIE4::Sched::
      II_VMOVA_UPS_2x_mv_ss2ups_y2d_core_idx_mDM1_idx_mI_idx_pm_E7_upsSign1:
  case AIE4::Sched::
      II_VMOVA_UPS_2x_mv_ss2ups_y2d_core_idx_mDM1_idx_mI_idx_raw_E7_upsSign0:
  case AIE4::Sched::
      II_VMOVA_UPS_2x_mv_ss2ups_y2d_core_idx_mDM1_idx_mI_idx_raw_E7_upsSign1:
  // vmova.ups.4x ss
  case AIE4::Sched::II_VMOVA_UPS_4x_mv_ss2ups_x2d_core_mDM0_imm_upsSign0:
  case AIE4::Sched::II_VMOVA_UPS_4x_mv_ss2ups_x2d_core_mDM0_imm_upsSign1:
  case AIE4::Sched::II_VMOVA_UPS_4x_mv_ss2ups_x2d_core_mDM1_imm_upsSign0:
  case AIE4::Sched::II_VMOVA_UPS_4x_mv_ss2ups_x2d_core_mDM1_imm_upsSign1:
  case AIE4::Sched::
      II_VMOVA_UPS_4x_mv_ss2ups_x2d_core_idx_mDM0_idx_mI_idx_pm_E7_upsSign0:
  case AIE4::Sched::
      II_VMOVA_UPS_4x_mv_ss2ups_x2d_core_idx_mDM0_idx_mI_idx_pm_E7_upsSign1:
  case AIE4::Sched::
      II_VMOVA_UPS_4x_mv_ss2ups_x2d_core_idx_mDM0_idx_mI_idx_raw_E7_upsSign0:
  case AIE4::Sched::
      II_VMOVA_UPS_4x_mv_ss2ups_x2d_core_idx_mDM0_idx_mI_idx_raw_E7_upsSign1:
  case AIE4::Sched::
      II_VMOVA_UPS_4x_mv_ss2ups_x2d_core_idx_mDM1_idx_mI_idx_pm_E7_upsSign0:
  case AIE4::Sched::
      II_VMOVA_UPS_4x_mv_ss2ups_x2d_core_idx_mDM1_idx_mI_idx_pm_E7_upsSign1:
  case AIE4::Sched::
      II_VMOVA_UPS_4x_mv_ss2ups_x2d_core_idx_mDM1_idx_mI_idx_raw_E7_upsSign0:
  case AIE4::Sched::
      II_VMOVA_UPS_4x_mv_ss2ups_x2d_core_idx_mDM1_idx_mI_idx_raw_E7_upsSign1:
    return true;
  default:
    return false;
  }
}

std::optional<int>
AIE4InstrInfo::getLastMemoryCycleForLockOrdering(unsigned SchedClass,
                                                 bool IsLoadOnly) const {
  // TM ops: no lckStRsrc/lckLdaRsrc tokens — use pipeline depth directly.
  // ST_TM: LastPhysCycle=5 → latency=5. LDA_TM: LastMemCycle=4 → latency=4.
  // NOTE: isTMLockOrderingClass intercepts here so TM ops never reach
  // hasNoLockOrderingConstraint in this function. They stay in that predicate
  // so that getFirstMemoryCycleForLockOrdering (forward direction) still
  // returns nullopt for TM (the forward "no co-issue" constraint is enforced
  // separately via isTMAccessSchedClass in LockDelays).
  if (isTMLockOrderingClass(SchedClass))
    return getLastMemoryCycle(SchedClass);

  if (hasNoLockOrderingConstraint(SchedClass))
    return std::nullopt;
  if (IsLoadOnly) {
    // The backward lock-ordering constraint depends on when the memory
    // pipeline (lckLdaRsrc_* tokens at stages 0–3) completes, not on when
    // the destination register is written. For instructions with
    // post-processing pipelines (e.g. vlda.ups.2x writes its accumulator
    // result at cycle 7), using the destination write-back cycle would
    // over-constrain the scheduler: the UPS stages do not hold any
    // lckLdaRsrc_* tokens, so the lock fence does not require them to
    // complete. All standard loads share MemoryCycles<[4]>, so
    // getLastMemoryCycle() returns 4 (= E2+2, when data arrives from DM).
    // +1 accounts for the propagation to the memory output register
    // (E2+2 → E2+3 = cycle 5), which is when the result is written to the
    // destination register. The acquire reads its inputs at E1 = D+1, so
    // issuing at Delay=5 ensures the read (at cycle 6) is strictly after
    // the write (at cycle 5). Giving 5 for all standard loads.
    auto LastMemCycle = getLastMemoryCycle(SchedClass);
    if (LastMemCycle)
      return *LastMemCycle + 1;
  }
  // For stores the required distance depends on how deep the store's
  // lckStRsrc occupancy reaches into the pipeline:
  //
  // RMW stores (st.s8 / st.s16): the lckStRsrc tokens extend all the way
  // to the write-back stage, so the last lckStRsrc == LastPhysCycle.
  //   st.s8: LastPhysCycle=8 → Delay = 8 - 1 + 1 = 8
  //
  // Non-RMW stores: every non-RMW store variant holds its last lckStRsrc
  // token exactly 2 cycles before the write-back commits. This is a fixed
  // structural property of the AIE4 store pipeline — the store's stage
  // range always ends 2 cycles after the last lckStRsrc stage
  // (e.g. regular: E3 vs E3+2; SRS: E3+2 vs E3+4).
  // With LockCheckCycle=3 (acquire's E3 stage):
  //   Regular (LastPhysCycle=5): (5-2) - 3 + 1 = 1
  //   Conv    (LastPhysCycle=6): (6-2) - 3 + 1 = 2
  //   SRS     (LastPhysCycle=7): (7-2) - 3 + 1 = 3
  auto FirstCycle = getFirstMemoryCycle(SchedClass);
  auto LastPhysCycle = getLastMemoryCycle(SchedClass);
  assert((FirstCycle && LastPhysCycle) &&
         "Store instruction is missing memory cycle data in generated tables");
  const bool IsRMW = (*FirstCycle != *LastPhysCycle);
  if (IsRMW)
    return *LastPhysCycle; // = 8 for st.s8; Delay = 8 - 1 + 1 = 8

  // acquire fires lckStRsrc tokens at its E3 stage
  const int LockCheckCycle = 3;
  const int LastLckStRsrc = *LastPhysCycle - 2;
  return LastLckStRsrc - LockCheckCycle + getCoreStallCycleAfterLock();
}

std::optional<int>
AIE4InstrInfo::getLoadReleaseLockOrderingDelay(unsigned SchedClass) const {
  // Sched classes without lock-ordering constraint (including TM) fall through
  // to the standard cycle-based formula in getLockStallDelay.
  if (hasNoLockOrderingConstraint(SchedClass))
    return std::nullopt;
  // Spec minimum: load and release share their lock-resource at a single
  // pipeline stage, so only co-issue conflicts.
  return 1;
}

std::optional<int>
AIE4InstrInfo::getFirstMemoryCycleForLockOrdering(unsigned SchedClass) const {
  if (hasNoLockOrderingConstraint(SchedClass))
    return std::nullopt;
  return getFirstMemoryCycle(SchedClass);
}

bool AIE4InstrInfo::isTMAccessSchedClass(unsigned SchedClass) const {
  return isTMLockOrderingClass(SchedClass);
}

bool AIE4InstrInfo::supportsNative1024Broadcast() const { return true; }

unsigned AIE4InstrInfo::getEarliestAccessStage(MCRegister Reg) const {
  // On AIE4, index registers (idx0..idx7) are both read and written at
  // pipeline stage E0 (the ID stage): reads by indexed-addressing
  // instructions (VLDA, VST, VMOV, VCONV, MMAC) and writes by post-modify
  // variants. All other register classes are first accessed at E1.
  if (AIE4::eIRegClass.contains(Reg))
    return 0;
  return 1;
}

using AbstractOp = AIEBaseInstrInfo::AbstractOp;

std::optional<const AbstractOp>
AIE4InstrInfo::parseAbstractOp(const MachineInstr &MI) const {
  switch (MI.getOpcode()) {
  case AIE4::VADD_32_vec_add:
  case AIE4::VADD_32_vec_add_y:
    return AbstractOp{AbstractOp::OperationType::VECTOR_ADD,
                      {MI.getOperand(1).getReg(), MI.getOperand(2).getReg()},
                      {}};
  case AIE4::VBCST_32_vec_broadcast_x:
  case AIE4::VBCST_32_vec_broadcast_y:
    return AbstractOp{AbstractOp::OperationType::VECTOR_BROADCAST,
                      {},
                      {MI.getOperand(1).getReg()}};
  case AIE4::VSEL_32_vec_add_select:
  case AIE4::VSEL_32_vec_add_select_y:
    return AbstractOp{AbstractOp::OperationType::VECTOR_SELECT,
                      {MI.getOperand(1).getReg(), MI.getOperand(2).getReg()},
                      {MI.getOperand(3).getReg()}};
  case AIE4::VLDB_4x16_load_4x_pointer_lo:
  case AIE4::VLDB_4x16_load_4x_pointer_hi:
  case AIE4::VLDB_4x32_load_4x_pointer_lo:
  case AIE4::VLDB_4x32_load_4x_pointer_hi:
  case AIE4::VLDB_4x64_load_4x_pointer_lo:
  case AIE4::VLDB_4x64_load_4x_pointer_hi:
    return AbstractOp{AbstractOp::OperationType::VECTOR_XWAY_LOAD,
                      {MI.getOperand(1).getReg()},
                      {}};
  }
  return std::nullopt;
}
