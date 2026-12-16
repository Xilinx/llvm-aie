//===----AIE4InstrPatterns.td -ISel patterns for AIE4 ----*- tablegen -*---===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2025-2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//
//
// This file describes instruction selection patterns for the AIE4
// instructions in TableGen format.
//
//===----------------------------------------------------------------------===//

include "AIEBaseInstrPatterns.td"

// Placeholder for a bare frameindex. This pseudo represents the
// pointer register to be allocated, initialized with the address
// represented by the frameindex in its only operand.
let Uses = [sp] in
def PseudoFI : Pseudo<(outs eP:$dst), (ins i32imm:$imm)>;

// SCHED_BARRIER
def : Pat<(int_aie4_sched_barrier), (SCHED_BARRIER)>;

// A bare frameindex. Placeholder until eliminateFrameIndex.
def : Pat<(ptr0 frameindex:$fi), (PseudoFI(frameindex_to_targetframeindex $fi))>;


class PatGpr<SDPatternOperator OpNode, AIE4Inst Inst, ValueType type>
    : Pat<(type (OpNode (type eR:$rs))), (Inst eR:$rs)>;

class PatPtrGpr<SDPatternOperator OpNode, AIE4Inst Inst, ValueType type>
    : Pat<(type (OpNode (type eP:$rs))),
          (COPY_TO_REGCLASS (Inst eP:$rs), eP)>;

class PatGprGpr<SDPatternOperator OpNode, AIE4Inst Inst, ValueType type>
    : Pat<(type (OpNode (type eR:$rs1), (type eR:$rs2))), (Inst eR:$rs1, eR:$rs2)>;

// G_PTR_ADD

// All PADD immediate ranges are the same on AIE4, always select to
// the multi-slot pseudo
def : Pat< (ptradd eP:$ptr, (i20 c10s_step64:$imm)),
           (PADD_imm_pseudo eP:$ptr, c10s_step64:$imm)>;
def : Pat< (ptradd eP:$ptr, eM:$mod),
           (PADD_mod_pseudo eP:$ptr, eM:$mod)>;

// Scalar related operations
// 4.1.2 CLB/CLZ – Count leading bits/zeros
// CLZ is a standard llvm intrinsic
def : PatGpr<int_aie4_clb, CLB, i32>;
// 5.3 MOV – Move scalar register (delayed)
def : PatGpr<int_aie4_delay1, MOV_d1, i32>;
def : PatGpr<int_aie4_delay2, MOV_d2, i32>;
def : PatGpr<int_aie4_delay3, MOV_d3, i32>;
def : PatGpr<int_aie4_delay4, MOV_d4, i32>;
def : PatGpr<int_aie4_delay5, MOV_d5, i32>;
def : PatGpr<int_aie4_delay6, MOV_d6, i32>;

def : PatPtrGpr<int_aie4_ptr_delay1, MOV_d1, ptr0>;
def : PatPtrGpr<int_aie4_ptr_delay2, MOV_d2, ptr0>;
def : PatPtrGpr<int_aie4_ptr_delay3, MOV_d3, ptr0>;
def : PatPtrGpr<int_aie4_ptr_delay4, MOV_d4, ptr0>;
def : PatPtrGpr<int_aie4_ptr_delay5, MOV_d5, ptr0>;
def : PatPtrGpr<int_aie4_ptr_delay6, MOV_d6, ptr0>;

def : PatGpr<ctlz, CLZ, i32>;
def : PatGpr<ctlz_zero_undef, CLZ, i32>;
def : PatGpr<ctpop, POPCOUNT, i32>;

// 4.1.4 EXTEND – Sign extend / Zero Extend
// Note: Sign extensions are handled in AIE4InstructionSelector.cpp.
def : Pat<(i32 (and eR:$rs1, (i32 255))), (EXTEND_u8 eR:$rs1)>;
def : Pat<(i32 (and eR:$rs1, (i32 65535))), (EXTEND_u16 eR:$rs1)>;

multiclass ALUPatterns<ValueType type> {
// 4.1.6 ABS - Absolute Value
def : PatGpr<abs, ABS, type>;
// 4.1.7 ADD – Add Immediate
def : Pat<(type (add (type eR:$s0), c7s:$imm)), (ADD_add_r_ri eR:$s0, c7s:$imm)>;
def : Pat<(type (sub (type eR:$s0), c7s_negated:$imm)),
           (ADD_add_r_ri eR:$s0, (NegateImm c7s_negated:$imm))>;

// 4.1.9 ADD/SUB/ADC/SBC – Addition/subtraction
def : PatGprGpr<add, ADD_alu_r_rr, type>;
def : PatGprGpr<sub, SUB, type>;
// 4.1.10 AND / OR / XOR – Bitwise Operations
def : PatGprGpr<and, AND, type>;
def : PatGprGpr<or, OR, type>;
def : PatGprGpr<xor, XOR, type>;
// 4.1.12 MAX/MIN - Maximum/Minimum (signed and unsigned)
def : PatGprGpr<smax, MAX, type>;
def : PatGprGpr<smin, MIN, type>;
def : PatGprGpr<umax, MAXU, type>;
def : PatGprGpr<umin, MINU, type>;
// 4.1.14 MUL – Scalar multiplication
def : PatGprGpr<mul, MUL, type>;
}
defm : ALUPatterns<i32>;
// We can safely select bitwise operators for v2i16 and v4i8 types.
foreach Ty = [v2i16, v4i8] in {
def : PatGprGpr<and, AND, Ty>;
def : PatGprGpr<or, OR, Ty>;
def : PatGprGpr<xor, XOR, Ty>;
}

// 4.1.8 SELECT
class SelectPat<ValueType type> :
         Pat<(type (select (i32 mR27_select:$rs1), (type eR:$rs2), (type eR:$rs3))),
          (SEL_NEZ eR:$rs2, eR:$rs3, mR27_select:$rs1)>;
def : SelectPat<ptr0>;
def : SelectPat<i32>;


class SelectNezPat<ValueType type> :
         Pat<(type (select (i32 (setne mR27_select:$rs1, (i32 0))), (type eR:$rs2), (type eR:$rs3))),
          (SEL_NEZ eR:$rs2, eR:$rs3, mR27_select:$rs1)>;

def : SelectNezPat<ptr0>;
def : SelectNezPat<i32>;

class SelectNotPat<ValueType type> :
         Pat<(type (select (i32 (seteq mR27_select:$rs1, (i32 0))), (type eR:$rs2), (type eR:$rs3))),
          (SEL_EQZ eR:$rs2, eR:$rs3, mR27_select:$rs1)>;

def : SelectNotPat<ptr0>;
def : SelectNotPat<i32>;

// For vector select, VSEL instruction is used, since it does select word by word
// sel input is modified, "sel ? v1 : v2 is equivalent to vsel(sel-1, v1, v2)"
// rs1(sel) is zero-extended from the original 1 bit type
foreach vec512Ty = [v64i8, v32i16, v16i32] in {
  def : Pat<(vec512Ty (select (i32 eR:$rs1), VEC512:$rs2, VEC512:$rs3)),
            (vec512Ty (VSEL_32_vec_add_select VEC512:$rs2, VEC512:$rs3, (ADD_add_r_ri eR:$rs1, (i32 -1))))>;
}
// TODO: Enable when VEC1024 types are legal for G_SELECT.
// foreach vec1024Ty = [v128i8, v64i16, v32i32] in {
//   def : Pat<(vec1024Ty (select (i32 eR:$rs1), VEC1024:$rs2, VEC1024:$rs3)),
//             (vec1024Ty (VSEL_32_vec_add_select_y VEC1024:$rs2, VEC1024:$rs3, (ADD_add_r_ri eR:$rs1, (i32 -1))))>;
// }

// Compare operations with corresponding instructions
class CmpPat<PatFrag CondOp, AIE4Inst Inst, ValueType type>
    : Pat<(i32 (CondOp (type eR:$rs1), (type eR:$rs2))),
	       (Inst eR:$rs1, eR:$rs2)>;
multiclass CmpZeroPat<PatFrag CondOp, AIE4Inst Inst, ValueType type> {
  def : Pat<(i32 (CondOp (type eR:$rs1), (type 0))),
	       (Inst eR:$rs1)>;
  def : Pat<(i32 (CondOp (type 0), (type eR:$rs1))),
	       (Inst eR:$rs1)>;
}

// Compare operations without corresponding instructions, but which
// are trivially supported by swapping the two input operands
class CmpSwapPat<PatFrag CondOp, AIE4Inst Inst, ValueType type>
    : Pat<(i32 (CondOp (type eR:$rs1), (type eR:$rs2))),
          (Inst eR:$rs2, eR:$rs1)>;

multiclass CmpPatternsUnsigned<ValueType type> {
def : CmpPat<seteq, EQ, type>;
defm : CmpZeroPat<seteq, EQZ, type>;
def : CmpPat<setne, NE, type>;
defm : CmpZeroPat<setne, NEZ, type>;
def : CmpPat<setult, LTU, type>;
def : CmpPat<setuge, GEU, type>;
def : CmpSwapPat<setugt, LTU, type>;
def : CmpSwapPat<setule, GEU, type>;
}
multiclass CmpPatternsSigned<ValueType type> {
def : CmpPat<setlt, LT, type>;
def : CmpPat<setge, GE, type>;
def : CmpSwapPat<setgt, LT, type>;
def : CmpSwapPat<setle, GE, type>;
}

// 4.1.5 EQZ / NEZ – Compare to zero
// 4.1.11 EQ / NE / GE / GEU / LT / LTU – Compare registers
defm : CmpPatternsUnsigned<i32>;
defm : CmpPatternsUnsigned<ptr0>;
defm : CmpPatternsSigned<i32>;

// 4.1.12 LSHL / ASHL – Shift register
def : Pat<(srl (i32 eR:$rs1), (i32 eR:$rs2)), (LSHL eR:$rs1, (SUB (MOV_RLC_imm11_pseudo (i32 0)), eR:$rs2))>;
def : Pat<(sra (i32 eR:$rs1), (i32 eR:$rs2)), (ASHL eR:$rs1, (SUB (MOV_RLC_imm11_pseudo (i32 0)), eR:$rs2))>;
def : Pat<(shl (i32 eR:$rs1), (i32 eR:$rs2)), (LSHL eR:$rs1, eR:$rs2)>;
def : Pat<(srl (i32 eR:$rs1), (i32 c32s:$amount)),
          (LSHL eR:$rs1, (MOV_RLC_imm11_pseudo (i32 (NegateImm c32s:$amount))))>;
def : Pat<(sra (i32 eR:$rs1), (i32 c32s:$amount)),
          (ASHL eR:$rs1, (MOV_RLC_imm11_pseudo (i32 (NegateImm c32s:$amount))))>;

// ACQ – Acquire semaphore
def : Pat<(int_aie4_acquire eR:$mRx, eR:$mRy), (ACQ_mLockId_reg eR:$mRx, eR:$mRy)>;
def : Pat<(int_aie4_acquire_cond eR:$mRx, eR:$mRy, eR:$s2), (ACQ_COND_acquire_cond_mLockId_reg eR:$mRx, eR:$mRy, eR:$s2)>;
def : Pat<(int_aie4_acquire c6u:$id, eR:$mRy), (ACQ_mLockId_imm c6u:$id, eR:$mRy)>;
def : Pat<(int_aie4_acquire_cond c6u:$id, eR:$mRy, eR:$s2), (ACQ_COND_acquire_cond_mLockId_imm c6u:$id, eR:$mRy, eR:$s2)>;

// REL – Release semaphore
def : Pat<(int_aie4_release eR:$mRx, eR:$mRy), (REL_mLockId_reg eR:$mRx, eR:$mRy)>;
def : Pat<(int_aie4_release_cond eR:$mRx, eR:$mRy, eR:$s2), (REL_COND_release_cond_mLockId_reg eR:$mRx, eR:$mRy, eR:$s2)>;
def : Pat<(int_aie4_release c6u:$id, eR:$mRy), (REL_mLockId_imm c6u:$id, eR:$mRy)>;
def : Pat<(int_aie4_release_cond c6u:$id, eR:$mRy, eR:$s2), (REL_COND_release_cond_mLockId_imm c6u:$id, eR:$mRy, eR:$s2)>;


// 4.4.2 DONE
def : Pat<(int_aie4_done), (DONE)>;


// J – Absolute Jump
def : Pat<(br bb:$addr), (PseudoJ_jump_imm bb:$addr)>;

// JZ/JNZ
// Base pattern
def : Pat <(brcond (i32 eR:$mRx), bb:$addr), (PseudoJNZ eR:$mRx, bb:$addr)>;
// Absorb conversion to 0/1
def : Pat <(brcond (i32 (setne eR:$mRx, (i32 0))), bb:$addr), (PseudoJNZ eR:$mRx, bb:$addr)>;
// Absorb logical negation by reversing branch condition
def : Pat <(brcond (i32 (seteq eR:$mRx, (i32 0))), bb:$addr), (PseudoJZ eR:$mRx, bb:$addr)>;

// Absorb negation through xor(setcc,1) by inverting conditional branch
multiclass BrcondXorCmpPat<PatFrag CondOp, Instruction CmpInst> {
  def : Pat<(brcond (i32 (xor (i32 (CondOp (i32 eR:$a), (i32 eR:$b))), (i32 1))), bb:$addr),
            (PseudoJZ (CmpInst eR:$a, eR:$b), bb:$addr)>;
}
multiclass BrcondXorCmpSwapPat<PatFrag CondOp, Instruction CmpInst> {
  def : Pat<(brcond (i32 (xor (i32 (CondOp (i32 eR:$a), (i32 eR:$b))), (i32 1))), bb:$addr),
            (PseudoJZ (CmpInst eR:$b, eR:$a), bb:$addr)>;
}
defm : BrcondXorCmpPat<seteq, EQ>;
defm : BrcondXorCmpPat<setne, NE>;
defm : BrcondXorCmpPat<setlt, LT>;
defm : BrcondXorCmpPat<setge, GE>;
defm : BrcondXorCmpPat<setult, LTU>;
defm : BrcondXorCmpPat<setuge, GEU>;
defm : BrcondXorCmpSwapPat<setgt, LT>;
defm : BrcondXorCmpSwapPat<setle, GE>;
defm : BrcondXorCmpSwapPat<setugt, LTU>;
defm : BrcondXorCmpSwapPat<setule, GEU>;

// VecConf class for element-wise MAC/MUL operations
// Matches aie4_compute_ewise_control() from clang/lib/Headers/aie4/aie4_vmac.h
class VecConf {
  // AMODE values (accumulator mode)
  int AMODE_INT   = 0;
  int AMODE_FP    = 1;
  int AMODE_I_FP  = 2;

  // BMODE values (multiplication precision)
  int VMAC_8x8    = 0;
  int VMAC_16x16  = 1;
  int VMAC_32x16  = 2;
  int VMAC_32x32  = 3;
  int VMAC_16x16_32Lanes = 1; // VMAC_16x16_a in core model
  int VMAC_16x16_64Lanes = 2;  // VMAC_16x16_b in core model

  // Float conversion modes (for xBFloat, yBFloat, oBFloat fields)
  int VMUL_CONV_FP = 0;  // Use FP16 format
  int VMUL_CONV_BF = 1;  // Use BF16 format

  bits<1> zeroAcc   = 0;  // bit 0 - Replace default first accumulator with zeros
  bits<2> amode     = 0;  // bits 1-2 - Accumulator mode (INT/FP/I_FP)
  bits<2> bmode     = 0;  // bits 3-4 - Multiplication precision
  bits<1> xBFloat   = 0;  // bit 5 - X buffer is bfloat16 (vs fp16)
  bits<1> yBFloat   = 0;  // bit 6 - Y buffer is bfloat16 (vs fp16)
  bits<1> oBFloat   = 0;  // bit 7 - Output is bfloat16 (vs fp16)
  bits<1> signY     = 0;  // bit 8 - Y buffer signedness (0=unsigned, 1=signed)
  bits<1> signX     = 0;  // bit 9 - X buffer signedness (0=unsigned, 1=signed)
  bits<1> reserved1 = 0;  // bit 10 - reserved
  bits<1> subMul    = 0;  // bit 11 - Negate multiplier results
  bits<1> subAcc    = 0;  // bit 12 - Negate accumulator input
  bits<19> reserved2 = 0; // bits 13-31 - reserved

  bits<32> all = {reserved2, subAcc, subMul, reserved1, signX, signY, oBFloat, yBFloat, xBFloat, bmode, amode, zeroAcc};
  dag ConfBits = (MOV_RLC_imm11_pseudo (i32 all));
}

// For vmul.f.64 (v64bf16 x v64bf16 -> v64bf16)
def mulbf16_vecconf : VecConf { 
  let amode = AMODE_FP; 
  let bmode = VMAC_16x16_64Lanes; 
  let xBFloat = VMUL_CONV_BF;  // Input X is bfloat16
  let yBFloat = VMUL_CONV_BF;  // Input Y is bfloat16
  let oBFloat = VMUL_CONV_BF;  // Output is bfloat16
}

// MUL
// Uses vmul.f.64 which produces VEC1024 output directly (no conversion needed)
def : Pat<(v64bf16 (fmul v64bf16:$vec1, v64bf16:$vec2)),
          (VMUL_f_64_vmul_f16_2x_Y_Y_Y VEC1024:$vec1, VEC1024:$vec2, (i32 mulbf16_vecconf.ConfBits))>;

// Insert inputs to Y, use vmul.f.64 to produce bf16 directly, then extract
def : Pat<(v32bf16 (fmul v32bf16:$vec1, v32bf16:$vec2)),
    (EXTRACT_SUBREG 
        (VMUL_f_64_vmul_f16_2x_Y_Y_Y 
            (INSERT_SUBREG (v64bf16 (IMPLICIT_DEF)), VEC512:$vec1, sub_512_lo),
            (INSERT_SUBREG (v64bf16 (IMPLICIT_DEF)), VEC512:$vec2, sub_512_lo),
            (i32 mulbf16_vecconf.ConfBits)),
        sub_512_lo)>;

// Scalar MAC
def : Pat<(i32 (add eR:$rd, (mul eR:$rs1, eR:$rs2))),
          (MAC eR:$rd, eR:$rs1, eR:$rs2)>;
def : Pat<(i32 (sub eR:$rd, (mul eR:$rs1, eR:$rs2))),
          (MSC eR:$rd, eR:$rs1, eR:$rs2)>; 


// LD – Scalar Load 
class LdPat<PatFrag LoadOp, AIE4Inst Inst, ValueType ResType>
    : Pat<(ResType (LoadOp eP:$rs1)), (Inst eP:$rs1, (i20 0))>;
foreach Ty = [i20, i32, ptr0] in {
  def : LdPat<load, LDA_dms_lda_scalar_ld_idx_imm, Ty>;
}
// Note: Loads to PTR are handled in AIE4InstructionSelector.cpp.
class PartWordLdPat<PatFrag LoadOp, AIE4Inst Inst, ValueType ResType>
    : Pat<(ResType (LoadOp eP:$rs1)), (Inst eP:$rs1, (i20 0 ))>;
def : LdPat<sextloadi16, LDA_s16_idx_imm, i32>;
def : LdPat<extloadi16, LDA_s16_idx_imm, i32>;
def : LdPat<zextloadi16, LDA_u16_idx_imm, i32>;
def : LdPat<sextloadi8, LDA_s8_idx_imm, i32>;
def : LdPat<extloadi8, LDA_s8_idx_imm, i32>;
def : LdPat<zextloadi8, LDA_u8_idx_imm, i32>;
def : LdPat<load, LDA_dml_lda_scalar_L_ld_idx_imm, i64>;


// ST – Scalar Word Store
class StPat<PatFrag StoreOp, AIE4Inst InstInd, ValueType type, RegisterClass RegClass>
    : Pat<(StoreOp (type RegClass:$rs2), eP:$rs1), (InstInd RegClass:$rs2, eP:$rs1, (i20 0))>;
foreach Ty = [i20, i32, ptr0] in {
	def : StPat<store, ST_dms_sts_scalar_st_idx_imm, Ty, eR>;
}
def : StPat<store, ST_dml_sts_scalar_st_idx_imm, i64, eL>;
def : StPat<store, ST_dms_sts_scalar_st_idx_imm, ptr0, eP>; // Handle stores from PTR
def : StPat<store, ST_dms_sts_scalar_st_idx_imm, i20, eM>; // Handle stores from MOD

// ST.s8 / ST.s16 – Scalar Sub-Word Store
class PartWordStPat<PatFrag StoreOp, AIE4Inst InstInd, ValueType type, RegisterClass RegClass>
    : Pat<(StoreOp (type RegClass:$rs2), eP:$rs1), (InstInd RegClass:$rs2, eP:$rs1, (i20 0))>;
def : StPat<truncstorei8, ST_s8_idx_imm, i32, eR>;
def : StPat<truncstorei16, ST_s16_idx_imm, i32, eR>;


// VADD/VSUB
def : Pat<(add v64i8:$src1, v64i8:$src2),   (VADD_8_vec_add  VEC512:$src1, VEC512:$src2)>;
def : Pat<(add v32i16:$src1, v32i16:$src2), (VADD_16_vec_add  VEC512:$src1, VEC512:$src2)>;
def : Pat<(add v16i32:$src1, v16i32:$src2), (VADD_32_vec_add  VEC512:$src1, VEC512:$src2)>;

def : Pat<(sub v64i8:$src1, v64i8:$src2),   (VSUB_8_vec_add  VEC512:$src1, VEC512:$src2)>;
def : Pat<(sub v32i16:$src1, v32i16:$src2), (VSUB_16_vec_add  VEC512:$src1, VEC512:$src2)>;
def : Pat<(sub v16i32:$src1, v16i32:$src2), (VSUB_32_vec_add  VEC512:$src1, VEC512:$src2)>;

def : Pat<(add v128i8:$src1, v128i8:$src2),   (VADD_8_vec_add_y  VEC1024:$src1, VEC1024:$src2)>;
def : Pat<(add v64i16:$src1, v64i16:$src2), (VADD_16_vec_add_y  VEC1024:$src1, VEC1024:$src2)>;
def : Pat<(add v32i32:$src1, v32i32:$src2), (VADD_32_vec_add_y  VEC1024:$src1, VEC1024:$src2)>;

def : Pat<(sub v128i8:$src1, v128i8:$src2),   (VSUB_8_vec_add_y  VEC1024:$src1, VEC1024:$src2)>;
def : Pat<(sub v64i16:$src1, v64i16:$src2), (VSUB_16_vec_add_y  VEC1024:$src1, VEC1024:$src2)>;
def : Pat<(sub v32i32:$src1, v32i32:$src2), (VSUB_32_vec_add_y  VEC1024:$src1, VEC1024:$src2)>;

// VMUL/VMAC Intrinsics

class PatMulVEC256<ClangBuiltin Opcode, AIE4Inst Inst> :
      PatInaccessibleMem<(Opcode VEC256:$srcx, VEC256:$srcy, mRc8:$c),
      (Inst (REG_SEQUENCE VEC512, VEC256:$srcx, sub_256_lo),
           (REG_SEQUENCE VEC512, VEC256:$srcy, sub_256_lo), mRc8:$c)>;
class PatMacVEC256<ClangBuiltin Opcode, AIE4Inst Inst, AIE4RegisterClass AccTy > :
      PatInaccessibleMem<(Opcode VEC256:$srcx, VEC256:$srcy, AccTy:$srca, mRc8:$c),
      (Inst AccTy:$srca, (REG_SEQUENCE VEC512, VEC256:$srcx, sub_256_lo),
           (REG_SEQUENCE VEC512, VEC256:$srcy, sub_256_lo), mRc8:$c)>;
class PatMulVEC512<ClangBuiltin Opcode, AIE4Inst Inst, AIE4RegisterClass InputTy> :
      PatInaccessibleMem<(Opcode InputTy:$srcx, InputTy:$srcy, mRc8:$c),
      (Inst InputTy:$srcx, InputTy:$srcy, mRc8:$c)>;
class PatMacVEC512<ClangBuiltin Opcode, AIE4Inst Inst, AIE4RegisterClass InputTy, AIE4RegisterClass AccTy > :
      PatInaccessibleMem<(Opcode InputTy:$srcx, InputTy:$srcy, AccTy:$srca, mRc8:$c),
      (Inst AccTy:$srca, InputTy:$srcx, InputTy:$srcy, mRc8:$c)>;
class PatMulVEC256VEC512<ClangBuiltin Opcode, AIE4Inst Inst> :
      PatInaccessibleMem<(Opcode VEC256:$srcx, VEC512:$srcy, mRc8:$c),
      (Inst (REG_SEQUENCE VEC512, VEC256:$srcx, sub_256_lo), VEC512:$srcy, mRc8:$c)>;
class PatMacVEC256VEC512<ClangBuiltin Opcode, AIE4Inst Inst, AIE4RegisterClass AccTy > :
      PatInaccessibleMem<(Opcode VEC256:$srcx, VEC512:$srcy, AccTy:$srca, mRc8:$c),
      (Inst AccTy:$srca, (REG_SEQUENCE VEC512, VEC256:$srcx, sub_256_lo), VEC512:$srcy, mRc8:$c)>;
class PatMulVEC512VEC256<ClangBuiltin Opcode, AIE4Inst Inst> :
      PatInaccessibleMem<(Opcode VEC512:$srcx, VEC256:$srcy, mRc8:$c),
      (Inst VEC512:$srcx, (REG_SEQUENCE VEC512, VEC256:$srcy, sub_256_lo), mRc8:$c)>;
class PatMacVEC512VEC256<ClangBuiltin Opcode, AIE4Inst Inst, AIE4RegisterClass AccTy > :
      PatInaccessibleMem<(Opcode VEC512:$srcx, VEC256:$srcy, AccTy:$srca, mRc8:$c),
      (Inst AccTy:$srca, VEC512:$srcx, (REG_SEQUENCE VEC512, VEC256:$srcy, sub_256_lo), mRc8:$c)>;
class PatMulVEC256Scalar<ClangBuiltin Opcode, AIE4Inst Inst, AIE4RegisterClass TypeY> :
      PatInaccessibleMem<(Opcode VEC256:$srcx, TypeY:$srcy, mRc8:$c),
      (Inst (REG_SEQUENCE VEC512, VEC256:$srcx, sub_256_lo), TypeY:$srcy, mRc8:$c)>;
class PatMacVEC256Scalar<ClangBuiltin Opcode, AIE4Inst Inst, AIE4RegisterClass TypeY, AIE4RegisterClass AccTy > :
      PatInaccessibleMem<(Opcode VEC256:$srcx, TypeY:$srcy, AccTy:$srca, mRc8:$c),
      (Inst AccTy:$srca, (REG_SEQUENCE VEC512, VEC256:$srcx, sub_256_lo), TypeY:$srcy, mRc8:$c)>;
class PatMulVEC512Scalar<ClangBuiltin Opcode, AIE4Inst Inst, AIE4RegisterClass TypeX, AIE4RegisterClass TypeY> :
      PatInaccessibleMem<(Opcode TypeX:$srcx, TypeY:$srcy, mRc8:$c),
      (Inst TypeX:$srcx, TypeY:$srcy, mRc8:$c)>;
class PatMacVEC512Scalar<ClangBuiltin Opcode, AIE4Inst Inst, AIE4RegisterClass TypeX, AIE4RegisterClass TypeY, AIE4RegisterClass AccTy > :
      PatInaccessibleMem<(Opcode TypeX:$srcx, TypeY:$srcy, AccTy:$srca, mRc8:$c),
      (Inst AccTy:$srca, TypeX:$srcx, TypeY:$srcy, mRc8:$c)>;
class PatNegVEC<ClangBuiltin Opcode, AIE4Inst Inst, AIE4RegisterClass TypeX > :
      PatInaccessibleMem<(Opcode TypeX:$srcx, mRc8:$c),
      (Inst TypeX:$srcx, mRc8:$c)>;
class PatAddMulFP32<ClangBuiltin Opcode, AIE4Inst Inst>:
      PatInaccessibleMem<(Opcode mRS8a:$srcx, mRS8a:$srcy),
      (Inst mRS8a:$srcx, mRS8a:$srcy)>;
class PatMacMscFP32<ClangBuiltin Opcode, AIE4Inst Inst>:
      PatInaccessibleMem<(Opcode mRS8a:$srcx, mRS8a:$srcy, mRS8a:$srca),
      (Inst mRS8a:$srca, mRS8x:$srcx, mRS8a:$srcy)>;

def : PatMulVEC256<int_aie4_I256_I256_ACC1024_mul_ewise_conf, VMUL_vmul_X_X_Y>;
def : PatMulVEC256<int_aie4_I256_I256_ACC1024_negmul_ewise_conf, VNEGMUL_vnegmul_X_X_Y>;
def : PatMacVEC256<int_aie4_I256_I256_ACC1024_mac_ewise_conf, VMAC_vmac_X_X_Y, VEC1024>;
def : PatMacVEC256<int_aie4_I256_I256_ACC1024_msc_ewise_conf, VMSC_vmsc_X_X_Y, VEC1024>;
def : PatMacVEC256<int_aie4_I256_I256_I32_ACC1024_mac_ewise_conf, VMAC_vmac_X_X_R, mRS8a>;
def : PatMacVEC256<int_aie4_I256_I256_I32_ACC1024_msc_ewise_conf, VMSC_vmsc_X_X_R, mRS8a>;
def : PatMulVEC512<int_aie4_I512_I512_ACC1024_mul_ewise_conf, VMUL_vmul_X_X_Y, VEC512>;
def : PatMulVEC512<int_aie4_I512_I512_ACC1024_negmul_ewise_conf, VNEGMUL_vnegmul_X_X_Y, VEC512>; 
def : PatMacVEC512<int_aie4_I512_I512_ACC1024_mac_ewise_conf, VMAC_vmac_X_X_Y, VEC512, VEC1024>;
def : PatMacVEC512<int_aie4_I512_I512_ACC1024_msc_ewise_conf, VMSC_vmsc_X_X_Y, VEC512, VEC1024>;
def : PatMacVEC512<int_aie4_I512_I512_I32_ACC1024_mac_ewise_conf, VMAC_vmac_X_X_R, VEC512, mRS8a>;
def : PatMacVEC512<int_aie4_I512_I512_I32_ACC1024_msc_ewise_conf, VMSC_vmsc_X_X_R, VEC512, mRS8a>;
def : PatMulVEC512VEC256<int_aie4_I512_I256_ACC1024_mul_ewise_conf, VMUL_vmul_X_X_Y>;
def : PatMulVEC512VEC256<int_aie4_I512_I256_ACC1024_negmul_ewise_conf, VNEGMUL_vnegmul_X_X_Y>;
def : PatMacVEC512VEC256<int_aie4_I512_I256_ACC1024_mac_ewise_conf, VMAC_vmac_X_X_Y, VEC1024>;
def : PatMacVEC512VEC256<int_aie4_I512_I256_ACC1024_msc_ewise_conf, VMSC_vmsc_X_X_Y, VEC1024>;
def : PatMacVEC512VEC256<int_aie4_I512_I256_I64_ACC1024_mac_ewise_conf, VMAC_vmac_X_X_L, eLS8>;
def : PatMacVEC512VEC256<int_aie4_I512_I256_I64_ACC1024_msc_ewise_conf, VMSC_vmsc_X_X_L, eLS8>;
def : PatMacVEC512<int_aie4_I512_I512_I64_ACC1024_mac_ewise_conf, VMAC_vmac_X_X_L, VEC512, eLS8>;
def : PatMacVEC512<int_aie4_I512_I512_I64_ACC1024_msc_ewise_conf, VMSC_vmsc_X_X_L, VEC512, eLS8>;
def : PatMulVEC256Scalar<int_aie4_I256_char_ACC1024_mul_ewise_conf, VMUL_vmul_X_R_Y, mRS8a>;
def : PatMulVEC256Scalar<int_aie4_I256_char_ACC1024_negmul_ewise_conf, VNEGMUL_vnegmul_X_R_Y, mRS8a>;
def : PatMacVEC256Scalar<int_aie4_I256_char_ACC1024_mac_ewise_conf, VMAC_vmac_X_R_Y, mRS8a, VEC1024>;
def : PatMacVEC256Scalar<int_aie4_I256_char_ACC1024_msc_ewise_conf, VMSC_vmsc_X_R_Y, mRS8a, VEC1024>;
def : PatMulVEC512Scalar<int_aie4_I512_short_ACC1024_mul_ewise_conf, VMUL_vmul_X_R_Y, VEC512, mRS8a>;
def : PatMulVEC512Scalar<int_aie4_I512_short_ACC1024_negmul_ewise_conf, VNEGMUL_vnegmul_X_R_Y, VEC512, mRS8a>;
def : PatMacVEC512Scalar<int_aie4_I512_short_ACC1024_mac_ewise_conf, VMAC_vmac_X_R_Y, VEC512, mRS8a, VEC1024>;
def : PatMacVEC512Scalar<int_aie4_I512_short_ACC1024_msc_ewise_conf, VMSC_vmsc_X_R_Y, VEC512, mRS8a, VEC1024>;
def : PatMulVEC512Scalar<int_aie4_I512_int_ACC1024_mul_ewise_conf, VMUL_vmul_X_R_Y, VEC512, mRS8a>;
def : PatMulVEC512Scalar<int_aie4_I512_int_ACC1024_negmul_ewise_conf, VNEGMUL_vnegmul_X_R_Y, VEC512, mRS8a>;
def : PatMacVEC512Scalar<int_aie4_I512_int_ACC1024_mac_ewise_conf, VMAC_vmac_X_R_Y, VEC512, mRS8a, VEC1024>;
def : PatMacVEC512Scalar<int_aie4_I512_int_ACC1024_msc_ewise_conf, VMSC_vmsc_X_R_Y, VEC512, mRS8a, VEC1024>; 
def : PatMulVEC256<int_aie4_fp8_I256_fp8_I256_ACC1024_fp_mul_ewise_conf, VMUL_f_vmul_f16_X_X_Y>;
def : PatMulVEC256<int_aie4_fp8_I256_fp8_I256_ACC1024_fp_negmul_ewise_conf, VNEGMUL_f_vnegmul_f16_X_X_Y>;
def : PatMulVEC512<int_aie4_fp16_I512_fp16_I512_ACC1024_fp_mul_ewise_conf, VMUL_f_vmul_f16_X_X_Y, VEC512>;
def : PatMulVEC512<int_aie4_fp16_I512_fp16_I512_ACC1024_fp_negmul_ewise_conf, VNEGMUL_f_vnegmul_f16_X_X_Y, VEC512>;
def : PatMulVEC512<int_aie4_bf16_I512_fp16_I512_ACC1024_fp_mul_ewise_conf, VMUL_f_vmul_f16_X_X_Y, VEC512>;
def : PatMulVEC512<int_aie4_bf16_I512_fp16_I512_ACC1024_fp_negmul_ewise_conf, VNEGMUL_f_vnegmul_f16_X_X_Y, VEC512>;
def : PatMulVEC512<int_aie4_fp16_I512_bf16_I512_ACC1024_fp_mul_ewise_conf, VMUL_f_vmul_f16_X_X_Y, VEC512>;
def : PatMulVEC512<int_aie4_fp16_I512_bf16_I512_ACC1024_fp_negmul_ewise_conf, VNEGMUL_f_vnegmul_f16_X_X_Y, VEC512>;
def : PatMulVEC512<int_aie4_bf16_I512_bf16_I512_ACC1024_fp_mul_ewise_conf, VMUL_f_vmul_f16_X_X_Y, VEC512>;
def : PatMulVEC512<int_aie4_bf16_I512_bf16_I512_ACC1024_fp_negmul_ewise_conf, VNEGMUL_f_vnegmul_f16_X_X_Y, VEC512>;
def : PatMulVEC512<int_aie4_I1024_I1024_ACC1024_fp_mul_ewise_conf, VMUL_f_vmul_f32_Y_Y_Y, VEC1024>;
def : PatMulVEC512<int_aie4_I1024_I1024_ACC1024_fp_negmul_ewise_conf, VNEGMUL_f_vnegmul_f32_Y_Y_Y, VEC1024>;
def : PatMulVEC512<int_aie4_fp16_I1024_fp16_I1024_fp16_I1024_mul_ewise_64_conf, VMUL_f_64_vmul_f16_2x_Y_Y_Y, VEC1024>;
def : PatMulVEC512<int_aie4_fp16_I1024_fp16_I1024_fp16_I1024_negmul_ewise_64_conf, VNEGMUL_f_64_vnegmul_f16_2x_Y_Y_Y, VEC1024>;
def : PatMulVEC512<int_aie4_bf16_I1024_fp16_I1024_fp16_I1024_mul_ewise_64_conf, VMUL_f_64_vmul_f16_2x_Y_Y_Y, VEC1024>;
def : PatMulVEC512<int_aie4_bf16_I1024_fp16_I1024_fp16_I1024_negmul_ewise_64_conf, VNEGMUL_f_64_vnegmul_f16_2x_Y_Y_Y, VEC1024>;
def : PatMulVEC512<int_aie4_fp16_I1024_bf16_I1024_fp16_I1024_mul_ewise_64_conf, VMUL_f_64_vmul_f16_2x_Y_Y_Y, VEC1024>;
def : PatMulVEC512<int_aie4_fp16_I1024_bf16_I1024_fp16_I1024_negmul_ewise_64_conf, VNEGMUL_f_64_vnegmul_f16_2x_Y_Y_Y, VEC1024>;
def : PatMulVEC512<int_aie4_bf16_I1024_bf16_I1024_fp16_I1024_mul_ewise_64_conf, VMUL_f_64_vmul_f16_2x_Y_Y_Y, VEC1024>;
def : PatMulVEC512<int_aie4_bf16_I1024_bf16_I1024_fp16_I1024_negmul_ewise_64_conf, VNEGMUL_f_64_vnegmul_f16_2x_Y_Y_Y, VEC1024>;
def : PatMulVEC512<int_aie4_fp16_I1024_fp16_I1024_bf16_I1024_mul_ewise_64b_conf, VMUL_f_64_vmul_f16_2x_Y_Y_Y, VEC1024>; 
def : PatMulVEC512<int_aie4_fp16_I1024_fp16_I1024_bf16_I1024_negmul_ewise_64b_conf, VNEGMUL_f_64_vnegmul_f16_2x_Y_Y_Y, VEC1024>;
def : PatMulVEC512<int_aie4_bf16_I1024_fp16_I1024_bf16_I1024_mul_ewise_64b_conf, VMUL_f_64_vmul_f16_2x_Y_Y_Y, VEC1024>;
def : PatMulVEC512<int_aie4_bf16_I1024_fp16_I1024_bf16_I1024_negmul_ewise_64b_conf, VNEGMUL_f_64_vnegmul_f16_2x_Y_Y_Y, VEC1024>;
def : PatMulVEC512<int_aie4_fp16_I1024_bf16_I1024_bf16_I1024_mul_ewise_64b_conf, VMUL_f_64_vmul_f16_2x_Y_Y_Y, VEC1024>;
def : PatMulVEC512<int_aie4_fp16_I1024_bf16_I1024_bf16_I1024_negmul_ewise_64b_conf, VNEGMUL_f_64_vnegmul_f16_2x_Y_Y_Y, VEC1024>;
def : PatMulVEC512<int_aie4_bf16_I1024_bf16_I1024_bf16_I1024_mul_ewise_64b_conf, VMUL_f_64_vmul_f16_2x_Y_Y_Y, VEC1024>; 
def : PatMulVEC512<int_aie4_bf16_I1024_bf16_I1024_bf16_I1024_negmul_ewise_64b_conf, VNEGMUL_f_64_vnegmul_f16_2x_Y_Y_Y, VEC1024>;
def : PatMacVEC256<int_aie4_fp8_I256_fp8_I256_ACC1024_fp_mac_ewise_conf, VMAC_f_vmac_f16_X_X_Y, VEC1024>;
def : PatMacVEC256<int_aie4_fp8_I256_fp8_I256_ACC1024_fp_msc_ewise_conf, VMSC_f_vmsc_f16_X_X_Y, VEC1024>;
def : PatMacVEC256<int_aie4_fp8_I256_fp8_I256_fp32_ACC1024_fp_mac_ewise_conf, VMAC_f_vmac_f16_X_X_R, mRS8a>;
def : PatMacVEC256<int_aie4_fp8_I256_fp8_I256_fp32_ACC1024_fp_msc_ewise_conf, VMSC_f_vmsc_f16_X_X_R, mRS8a>;
def : PatMacVEC512<int_aie4_fp16_I512_fp16_I512_ACC1024_fp_mac_ewise_conf, VMAC_f_vmac_f16_X_X_Y, VEC512, VEC1024>;
def : PatMacVEC512<int_aie4_fp16_I512_fp16_I512_ACC1024_fp_msc_ewise_conf, VMSC_f_vmsc_f16_X_X_Y, VEC512, VEC1024>;
def : PatMacVEC512<int_aie4_fp16_I512_fp16_I512_fp32_ACC1024_fp_mac_ewise_conf, VMAC_f_vmac_f16_X_X_R, VEC512, mRS8a>;
def : PatMacVEC512<int_aie4_fp16_I512_fp16_I512_fp32_ACC1024_fp_msc_ewise_conf, VMSC_f_vmsc_f16_X_X_R, VEC512, mRS8a>;
def : PatMacVEC512<int_aie4_bf16_I512_fp16_I512_ACC1024_fp_mac_ewise_conf, VMAC_f_vmac_f16_X_X_Y, VEC512, VEC1024>;
def : PatMacVEC512<int_aie4_bf16_I512_fp16_I512_ACC1024_fp_msc_ewise_conf, VMSC_f_vmsc_f16_X_X_Y, VEC512, VEC1024>;
def : PatMacVEC512<int_aie4_bf16_I512_fp16_I512_fp32_ACC1024_fp_mac_ewise_conf, VMAC_f_vmac_f16_X_X_R, VEC512, mRS8a>;
def : PatMacVEC512<int_aie4_bf16_I512_fp16_I512_fp32_ACC1024_fp_msc_ewise_conf, VMSC_f_vmsc_f16_X_X_R, VEC512, mRS8a>;
def : PatMacVEC512<int_aie4_fp16_I512_bf16_I512_ACC1024_fp_mac_ewise_conf, VMAC_f_vmac_f16_X_X_Y, VEC512, VEC1024>;
def : PatMacVEC512<int_aie4_fp16_I512_bf16_I512_ACC1024_fp_msc_ewise_conf, VMSC_f_vmsc_f16_X_X_Y, VEC512, VEC1024>;
def : PatMacVEC512<int_aie4_fp16_I512_bf16_I512_fp32_ACC1024_fp_mac_ewise_conf, VMAC_f_vmac_f16_X_X_R, VEC512, mRS8a>;
def : PatMacVEC512<int_aie4_fp16_I512_bf16_I512_fp32_ACC1024_fp_msc_ewise_conf, VMSC_f_vmsc_f16_X_X_R, VEC512, mRS8a>;
def : PatMacVEC512<int_aie4_bf16_I512_bf16_I512_ACC1024_fp_mac_ewise_conf, VMAC_f_vmac_f16_X_X_Y, VEC512, VEC1024>;
def : PatMacVEC512<int_aie4_bf16_I512_bf16_I512_ACC1024_fp_msc_ewise_conf, VMSC_f_vmsc_f16_X_X_Y, VEC512, VEC1024>;
def : PatMacVEC512<int_aie4_bf16_I512_bf16_I512_fp32_ACC1024_fp_mac_ewise_conf, VMAC_f_vmac_f16_X_X_R, VEC512, mRS8a>;
def : PatMacVEC512<int_aie4_bf16_I512_bf16_I512_fp32_ACC1024_fp_msc_ewise_conf,VMSC_f_vmsc_f16_X_X_R, VEC512, mRS8a>;
def : PatMacVEC512<int_aie4_I1024_I1024_ACC1024_fp_mac_ewise_conf, VMAC_f_vmac_f32_Y_Y_Y, VEC1024, VEC1024>;
def : PatMacVEC512<int_aie4_I1024_I1024_ACC1024_fp_msc_ewise_conf, VMSC_f_vmsc_f32_Y_Y_Y, VEC1024, VEC1024>;
def : PatMacVEC512<int_aie4_I1024_I1024_fp32_ACC1024_fp_mac_ewise_conf, VMAC_f_vmac_f32_Y_Y_R, VEC1024, mRS8a>;
def : PatMacVEC512<int_aie4_I1024_I1024_fp32_ACC1024_fp_msc_ewise_conf, VMSC_f_vmsc_f32_Y_Y_R, VEC1024, mRS8a>;
def : PatMulVEC256Scalar<int_aie4_fp8_I256_fp8_ACC1024_fp_mul_ewise_conf, VMUL_f_vmul_f16_X_R_Y, mRS8a>;
def : PatMulVEC256Scalar<int_aie4_fp8_I256_fp8_ACC1024_fp_negmul_ewise_conf, VNEGMUL_f_vnegmul_f16_X_R_Y, mRS8a>;
def : PatMulVEC512Scalar<int_aie4_fp16_I512_fp16_ACC1024_fp_mul_ewise_conf, VMUL_f_vmul_f16_X_R_Y, VEC512, mRS8a>;
def : PatMulVEC512Scalar<int_aie4_fp16_I512_fp16_ACC1024_fp_negmul_ewise_conf, VNEGMUL_f_vnegmul_f16_X_R_Y, VEC512, mRS8a>;
def : PatMulVEC512Scalar<int_aie4_bf16_I512_fp16_ACC1024_fp_mul_ewise_conf, VMUL_f_vmul_f16_X_R_Y, VEC512, mRS8a>;
def : PatMulVEC512Scalar<int_aie4_bf16_I512_fp16_ACC1024_fp_negmul_ewise_conf, VNEGMUL_f_vnegmul_f16_X_R_Y, VEC512, mRS8a>;
def : PatMulVEC512Scalar<int_aie4_fp16_I512_bf16_ACC1024_fp_mul_ewise_conf, VMUL_f_vmul_f16_X_R_Y, VEC512, mRS8a>;
def : PatMulVEC512Scalar<int_aie4_fp16_I512_bf16_ACC1024_fp_negmul_ewise_conf, VNEGMUL_f_vnegmul_f16_X_R_Y, VEC512, mRS8a>;
def : PatMulVEC512Scalar<int_aie4_bf16_I512_bf16_ACC1024_fp_mul_ewise_conf, VMUL_f_vmul_f16_X_R_Y, VEC512, mRS8a>;
def : PatMulVEC512Scalar<int_aie4_bf16_I512_bf16_ACC1024_fp_negmul_ewise_conf, VNEGMUL_f_vnegmul_f16_X_R_Y, VEC512, mRS8a>;
def : PatMulVEC512Scalar<int_aie4_I1024_fp32_ACC1024_fp_mul_ewise_conf, VMUL_f_vmul_f32_Y_R_Y, VEC1024, mRS8a>;
def : PatMulVEC512Scalar<int_aie4_I1024_fp32_ACC1024_fp_negmul_ewise_conf, VNEGMUL_f_vnegmul_f32_Y_R_Y, VEC1024, mRS8a>;
def : PatMulVEC512Scalar<int_aie4_fp16_I1024_fp16_fp16_I1024_mul_ewise_64_conf, VMUL_f_64_vmul_f16_2x_Y_R_Y, VEC1024, mRS8a>;
def : PatMulVEC512Scalar<int_aie4_fp16_I1024_fp16_fp16_I1024_negmul_ewise_64_conf, VNEGMUL_f_64_vnegmul_f16_2x_Y_R_Y, VEC1024, mRS8a>;
def : PatMulVEC512Scalar<int_aie4_bf16_I1024_fp16_fp16_I1024_mul_ewise_64_conf, VMUL_f_64_vmul_f16_2x_Y_R_Y, VEC1024, mRS8a>;
def : PatMulVEC512Scalar<int_aie4_bf16_I1024_fp16_fp16_I1024_negmul_ewise_64_conf, VNEGMUL_f_64_vnegmul_f16_2x_Y_R_Y, VEC1024, mRS8a>;
def : PatMulVEC512Scalar<int_aie4_fp16_I1024_bf16_fp16_I1024_mul_ewise_64_conf, VMUL_f_64_vmul_f16_2x_Y_R_Y, VEC1024, mRS8a>;
def : PatMulVEC512Scalar<int_aie4_fp16_I1024_bf16_fp16_I1024_negmul_ewise_64_conf, VNEGMUL_f_64_vnegmul_f16_2x_Y_R_Y, VEC1024, mRS8a>;
def : PatMulVEC512Scalar<int_aie4_bf16_I1024_bf16_fp16_I1024_mul_ewise_64_conf, VMUL_f_64_vmul_f16_2x_Y_R_Y,  VEC1024, mRS8a>;
def : PatMulVEC512Scalar<int_aie4_bf16_I1024_bf16_fp16_I1024_negmul_ewise_64_conf, VNEGMUL_f_64_vnegmul_f16_2x_Y_R_Y, VEC1024, mRS8a>;
def : PatMulVEC512Scalar<int_aie4_fp16_I1024_fp16_bf16_I1024_mul_ewise_64b_conf, VMUL_f_64_vmul_f16_2x_Y_R_Y, VEC1024, mRS8a>;
def : PatMulVEC512Scalar<int_aie4_fp16_I1024_fp16_bf16_I1024_negmul_ewise_64b_conf, VNEGMUL_f_64_vnegmul_f16_2x_Y_R_Y, VEC1024, mRS8a>;
def : PatMulVEC512Scalar<int_aie4_bf16_I1024_fp16_bf16_I1024_mul_ewise_64b_conf, VMUL_f_64_vmul_f16_2x_Y_R_Y, VEC1024, mRS8a>;
def : PatMulVEC512Scalar<int_aie4_bf16_I1024_fp16_bf16_I1024_negmul_ewise_64b_conf, VNEGMUL_f_64_vnegmul_f16_2x_Y_R_Y, VEC1024, mRS8a>;
def : PatMulVEC512Scalar<int_aie4_fp16_I1024_bf16_bf16_I1024_mul_ewise_64b_conf, VMUL_f_64_vmul_f16_2x_Y_R_Y, VEC1024, mRS8a>;
def : PatMulVEC512Scalar<int_aie4_fp16_I1024_bf16_bf16_I1024_negmul_ewise_64b_conf, VNEGMUL_f_64_vnegmul_f16_2x_Y_R_Y, VEC1024, mRS8a>;
def : PatMulVEC512Scalar<int_aie4_bf16_I1024_bf16_bf16_I1024_mul_ewise_64b_conf, VMUL_f_64_vmul_f16_2x_Y_R_Y, VEC1024, mRS8a>;
def : PatMulVEC512Scalar<int_aie4_bf16_I1024_bf16_bf16_I1024_negmul_ewise_64b_conf, VNEGMUL_f_64_vnegmul_f16_2x_Y_R_Y, VEC1024, mRS8a>;
def : PatMacVEC256Scalar<int_aie4_fp8_I256_fp8_ACC1024_fp_mac_ewise_conf, VMAC_f_vmac_f16_X_R_Y, mRS8a, VEC1024>;
def : PatMacVEC256Scalar<int_aie4_fp8_I256_fp8_ACC1024_fp_msc_ewise_conf, VMSC_f_vmsc_f16_X_R_Y, mRS8a, VEC1024>; 
def : PatMacVEC512Scalar<int_aie4_fp16_I512_fp16_ACC1024_fp_mac_ewise_conf, VMAC_f_vmac_f16_X_R_Y, VEC512, mRS8a, VEC1024>; 
def : PatMacVEC512Scalar<int_aie4_fp16_I512_fp16_ACC1024_fp_msc_ewise_conf, VMSC_f_vmsc_f16_X_R_Y, VEC512, mRS8a, VEC1024>;
def : PatMacVEC512Scalar<int_aie4_bf16_I512_fp16_ACC1024_fp_mac_ewise_conf, VMAC_f_vmac_f16_X_R_Y, VEC512, mRS8a, VEC1024>;
def : PatMacVEC512Scalar<int_aie4_bf16_I512_fp16_ACC1024_fp_msc_ewise_conf, VMSC_f_vmsc_f16_X_R_Y, VEC512, mRS8a, VEC1024>;
def : PatMacVEC512Scalar<int_aie4_fp16_I512_bf16_ACC1024_fp_mac_ewise_conf, VMAC_f_vmac_f16_X_R_Y, VEC512, mRS8a, VEC1024>;
def : PatMacVEC512Scalar<int_aie4_fp16_I512_bf16_ACC1024_fp_msc_ewise_conf, VMSC_f_vmsc_f16_X_R_Y, VEC512, mRS8a, VEC1024>;
def : PatMacVEC512Scalar<int_aie4_bf16_I512_bf16_ACC1024_fp_mac_ewise_conf, VMAC_f_vmac_f16_X_R_Y, VEC512, mRS8a, VEC1024>;
def : PatMacVEC512Scalar<int_aie4_bf16_I512_bf16_ACC1024_fp_msc_ewise_conf, VMSC_f_vmsc_f16_X_R_Y, VEC512, mRS8a, VEC1024>;
def : PatMacVEC512Scalar<int_aie4_I1024_fp32_ACC1024_fp_mac_ewise_conf, VMAC_f_vmac_f32_Y_R_Y, VEC1024, mRS8a, VEC1024>;
def : PatMacVEC512Scalar<int_aie4_I1024_fp32_ACC1024_fp_msc_ewise_conf, VMSC_f_vmsc_f32_Y_R_Y, VEC1024, mRS8a, VEC1024>;
def : PatMulVEC512<int_aie4_vadd32f_I1024_I1024, VADD_f_vadd_f32_Y_Y, VEC1024>;
def : PatMulVEC512<int_aie4_vsub32f_I1024_I1024, VSUB_f_vsub_f32_Y_Y, VEC1024>;
def : PatMulVEC512Scalar<int_aie4_vadd32f_I1024_fp32, VADD_f_vadd_f32_Y_R, VEC1024, mRS8a>;
def : PatMulVEC512Scalar<int_aie4_vsub32f_I1024_fp32, VSUB_f_vsub_f32_Y_R, VEC1024, mRS8a>;
def : PatNegVEC<int_aie4_vneg32f_I1024, VNEG_f, VEC1024>;
def : PatMulVEC512<int_aie4_vadd32f_ACC1024_ACC1024, VADD_f_vadd_f32_Y_Y, VEC1024>;
def : PatMulVEC512<int_aie4_vsub32f_ACC1024_ACC1024, VSUB_f_vsub_f32_Y_Y, VEC1024>;
def : PatMulVEC512Scalar<int_aie4_vadd32f_ACC1024_fp32, VADD_f_vadd_f32_Y_R, VEC1024, mRS8a>;
def : PatMulVEC512Scalar<int_aie4_vsub32f_ACC1024_fp32, VSUB_f_vsub_f32_Y_R, VEC1024, mRS8a>;
def : PatNegVEC<int_aie4_vneg32f_ACC1024, VNEG_f, VEC1024>;
def : PatMulVEC512<int_aie4_vadd32_I1024_I1024, VADD_vadd_int_Y_Y, VEC1024>;
def : PatMulVEC512<int_aie4_vsub32_I1024_I1024, VSUB_vsub_int_Y_Y, VEC1024>;
def : PatMulVEC512Scalar<int_aie4_vadd32_I1024_I32, VADD_vadd_int_Y_R, VEC1024, mRS8a>;
def : PatMulVEC512Scalar<int_aie4_vsub32_I1024_I32, VSUB_vsub_int_Y_R, VEC1024, mRS8a>;
def : PatNegVEC<int_aie4_vneg32s_I1024, VNEG_vneg_int_Y, VEC1024>;
def : PatMulVEC512<int_aie4_vadd64_I1024_I1024, VADD_vadd_int_Y_Y, VEC1024>;
def : PatMulVEC512<int_aie4_vsub64_I1024_I1024, VSUB_vsub_int_Y_Y, VEC1024>;
def : PatMulVEC512Scalar<int_aie4_vadd64_I1024_I64, VADD_vadd_int_Y_L, VEC1024, eLS8>;
def : PatMulVEC512Scalar<int_aie4_vsub64_I1024_I64, VSUB_vsub_int_Y_L, VEC1024, eLS8>;
def : PatNegVEC<int_aie4_vneg64s_I1024, VNEG_vneg_int_Y, VEC1024>;
def : PatMulVEC512<int_aie4_vadd32_ACC1024_ACC1024, VADD_vadd_int_Y_Y, VEC1024>;
def : PatMulVEC512<int_aie4_vsub32_ACC1024_ACC1024, VSUB_vsub_int_Y_Y, VEC1024>;
def : PatMulVEC512Scalar<int_aie4_vadd32_ACC1024_I32, VADD_vadd_int_Y_R, VEC1024, mRS8a>;
def : PatMulVEC512Scalar<int_aie4_vsub32_ACC1024_I32, VSUB_vsub_int_Y_R, VEC1024, mRS8a>;
def : PatNegVEC<int_aie4_vneg32s_ACC1024, VNEG_vneg_int_Y, VEC1024>;
def : PatMulVEC512<int_aie4_vadd64_ACC1024_ACC1024, VADD_vadd_int_Y_Y, VEC1024>;
def : PatMulVEC512<int_aie4_vsub64_ACC1024_ACC1024, VSUB_vsub_int_Y_Y, VEC1024>;
def : PatMulVEC512Scalar<int_aie4_vadd64_ACC1024_I64, VADD_vadd_int_Y_L, VEC1024, eLS8>;
def : PatMulVEC512Scalar<int_aie4_vsub64_ACC1024_I64, VSUB_vsub_int_Y_L, VEC1024, eLS8>;
def : PatNegVEC<int_aie4_vneg64s_ACC1024, VNEG_vneg_int_Y, VEC1024>;
foreach Intr = [int_aie4_vadd32f_I1024_I1024, int_aie4_vadd32f_ACC1024_ACC1024] in
def : PatMulVEC512Scalar<Intr, VADD_f_vadd_f32_C_Y_mCM_imm, ACC1024, VEC1024>;
foreach Intr = [int_aie4_vsub32f_I1024_I1024, int_aie4_vsub32f_ACC1024_ACC1024] in
def : PatMulVEC512Scalar<Intr, VSUB_f_vsub_f32_C_Y_mCM_imm, ACC1024, VEC1024>;
foreach Intr = [int_aie4_vadd32f_I1024_fp32, int_aie4_vadd32f_ACC1024_fp32] in
def : PatMulVEC512Scalar<Intr, VADD_f_vadd_f32_C_R_mCM_imm, ACC1024, mRS8a>;
foreach Intr = [int_aie4_vsub32f_I1024_fp32, int_aie4_vsub32f_ACC1024_fp32] in
def : PatMulVEC512Scalar<Intr, VSUB_f_vsub_f32_C_R_mCM_imm, ACC1024, mRS8a>;
foreach Intr = [int_aie4_vadd32_I1024_I1024, int_aie4_vadd32_ACC1024_ACC1024,
                int_aie4_vadd64_I1024_I1024, int_aie4_vadd64_ACC1024_ACC1024] in
def : PatMulVEC512Scalar<Intr, VADD_vadd_int_C_Y_mCM_imm, ACC1024, VEC1024>;
foreach Intr = [int_aie4_vsub32_I1024_I1024, int_aie4_vsub32_ACC1024_ACC1024,
                int_aie4_vsub64_I1024_I1024, int_aie4_vsub64_ACC1024_ACC1024] in
def : PatMulVEC512Scalar<Intr, VSUB_vsub_int_C_Y_mCM_imm, ACC1024, VEC1024>;
foreach Intr = [int_aie4_vadd32_I1024_I32, int_aie4_vadd32_ACC1024_I32] in
def : PatMulVEC512Scalar<Intr, VADD_vadd_int_C_R_mCM_imm, ACC1024, mRS8a>;
foreach Intr = [int_aie4_vsub32_I1024_I32, int_aie4_vsub32_ACC1024_I32] in
def : PatMulVEC512Scalar<Intr, VSUB_vsub_int_C_R_mCM_imm, ACC1024, mRS8a>;
def : PatAddMulFP32<int_aie4_add_fp32, ADD_f>;
def : PatAddMulFP32<int_aie4_sub_fp32, SUB_f>;
def : PatAddMulFP32<int_aie4_mul_fp32, MUL_f>;
def : PatAddMulFP32<int_aie4_negmul_fp32, NEGMUL_f>;
def : Pat<(f32 (fmul f32:$srcx, f32:$srcy)), (MUL_f mRS8x:$srcx, mRS8a:$srcy)>;
def : Pat<(f32 (fadd f32:$srcx, f32:$srcy)), (ADD_f mRS8x:$srcx, mRS8y:$srcy)>;
def : Pat<(f32 (fsub f32:$srcx, f32:$srcy)), (SUB_f mRS8x:$srcx, mRS8y:$srcy)>;
def : Pat<(f32 (fmaxnum f32:$s0, f32:$s1)), (MAX_f eR:$s0, eR:$s1)>;
def : Pat<(f32 (fminnum f32:$s0, f32:$s1)), (MIN_f eR:$s0, eR:$s1)>;
def : PatMacMscFP32<int_aie4_mac_fp32, MAC_f>;
def : PatMacMscFP32<int_aie4_msc_fp32, MSC_f>;

// SRS Intrinsic
// Note : Non-constant sign is handled in .cpp
foreach intr = [int_aie4_I256_v16_acc32_srs, int_aie4_I256_v8_acc64_srs] in {
  def : PatInaccessibleMem<(intr VEC512:$src,  eS:$shft, 0x0),
             (VSRS_2x_mv_w_srs_x_srsSign0 VEC512:$src,  eS:$shft)>;
  def : PatInaccessibleMem<(intr VEC512:$src,  eS:$shft, 0x1),
             (VSRS_2x_mv_w_srs_x_srsSign1 VEC512:$src,  eS:$shft)>;
}
foreach intr = [int_aie4_I256_v32_acc32_srs, int_aie4_I256_v16_acc64_srs] in {
  def : PatInaccessibleMem<(intr VEC1024:$src,  eS:$shft, 0x0),
             (VSRS_4x_mv_w_srs_y_srsSign0 VEC1024:$src,  eS:$shft)>;
  def : PatInaccessibleMem<(intr VEC1024:$src,  eS:$shft, 0x1),
             (VSRS_4x_mv_w_srs_y_srsSign1 VEC1024:$src,  eS:$shft)>;
}
foreach intr = [int_aie4_I512_v32_acc32_srs, int_aie4_I512_v16_acc64_srs] in {
  def : PatInaccessibleMem<(intr VEC1024:$src,  eS:$shft, 0x0),
             (VSRS_2x_mv_x_srs_y_srsSign0 VEC1024:$src,  eS:$shft)>;
  def : PatInaccessibleMem<(intr VEC1024:$src,  eS:$shft, 0x1),
             (VSRS_2x_mv_x_srs_y_srsSign1 VEC1024:$src,  eS:$shft)>;
}
foreach intr = [int_aie4_I512_v64_acc32_srs, int_aie4_I512_v32_acc64_srs] in {
  def : PatInaccessibleMem<(intr ACC2048:$src,  eS:$shft, 0x0),
             (VSRS_4x_mv_x_srs_dm_mDM_imm_srsSign0 ACC2048:$src,  eS:$shft)>;
  def : PatInaccessibleMem<(intr ACC2048:$src,  eS:$shft, 0x1),
             (VSRS_4x_mv_x_srs_dm_mDM_imm_srsSign1 ACC2048:$src,  eS:$shft)>;
}
foreach intr = [int_aie4_I1024_v32_acc64_srs, int_aie4_I1024_v64_acc32_srs] in {
  def : PatInaccessibleMem<(intr ACC2048:$src,  eS:$shft, 0x0),
             (VSRS_2x_mv_y_srs_dm_mDM_imm_srsSign0 ACC2048:$src,  eS:$shft)>;
  def : PatInaccessibleMem<(intr ACC2048:$src,  eS:$shft, 0x1),
             (VSRS_2x_mv_y_srs_dm_mDM_imm_srsSign1 ACC2048:$src,  eS:$shft)>;
}
foreach intr = [int_aie4_I256_v64_acc32_srs, int_aie4_I256_v32_acc64_srs] in {
  def : PatInaccessibleMem<(intr ACC2048:$src,  eS:$shft, 0x0),
             (VSRS_8x_mv_w_srs_dm_div8_mDM_imm_srsSign0 ACC2048:$src,  eS:$shft)>;
  def : PatInaccessibleMem<(intr ACC2048:$src,  eS:$shft, 0x1),
             (VSRS_8x_mv_w_srs_dm_div8_mDM_imm_srsSign1 ACC2048:$src,  eS:$shft)>;
}

// concat_vector - vector bank
def : Pat<(v16i32 (concat_vectors (v8i32 VEC256:$src0), (v8i32 VEC256:$src1))),
  (v16i32 (REG_SEQUENCE VEC512, VEC256:$src0, sub_256_lo, VEC256:$src1, sub_256_hi))>;
def : Pat<(v32i32 (concat_vectors (v16i32 VEC512:$src0), (v16i32 VEC512:$src1))),
  (v32i32 (REG_SEQUENCE VEC1024, VEC512:$src0, sub_512_lo, VEC512:$src1, sub_512_hi))>;

def : Pat<(v32i16 (concat_vectors (v16i16 VEC256:$src0), (v16i16 VEC256:$src1))),
  (v32i16 (REG_SEQUENCE VEC512, VEC256:$src0, sub_256_lo, VEC256:$src1, sub_256_hi))>;
def : Pat<(v64i16 (concat_vectors (v32i16 VEC512:$src0), (v32i16 VEC512:$src1))),
  (v64i16 (REG_SEQUENCE VEC1024, VEC512:$src0, sub_512_lo, VEC512:$src1, sub_512_hi))>;

def : Pat<(v64i8 (concat_vectors (v32i8 VEC256:$src0), (v32i8 VEC256:$src1))),
  (v64i8 (REG_SEQUENCE VEC512, VEC256:$src0, sub_256_lo, VEC256:$src1, sub_256_hi))>;
def : Pat<(v128i8 (concat_vectors (v64i8 VEC512:$src0), (v64i8 VEC512:$src1))),
  (v128i8 (REG_SEQUENCE VEC1024, VEC512:$src0, sub_512_lo, VEC512:$src1, sub_512_hi))>;

def : Pat<(v16i64 (concat_vectors (v8i64 VEC512:$src0), (v8i64 VEC512:$src1))),
  (v16i64 (REG_SEQUENCE VEC1024, VEC512:$src0, sub_512_lo, VEC512:$src1, sub_512_hi))>;

// concat_vector - accumulator bank
def : Pat<(v16i64 (concat_vectors (v8i64 ACC512:$src0), (v8i64 ACC512:$src1))),
  (v16i64 (REG_SEQUENCE ACC1024, ACC512:$src0, sub_512_acc_lo, ACC512:$src1, sub_512_acc_hi))>;

def : Pat<(v32i32 (concat_vectors (v16i32 ACC512:$src0), (v16i32 ACC512:$src1))),
  (v32i32 (REG_SEQUENCE ACC1024, ACC512:$src0, sub_512_acc_lo, ACC512:$src1, sub_512_acc_hi))>;

def : Pat<(v32i64 (concat_vectors (v16i64 ACC1024:$src0), (v16i64 ACC1024:$src1))),
  (v32i64 (REG_SEQUENCE ACC2048, ACC1024:$src0, sub_1024_acc_lo, ACC1024:$src1, sub_1024_acc_hi))>;

def : Pat<(v64i32 (concat_vectors (v32i32 ACC1024:$src0), (v32i32 ACC1024:$src1))),
  (v64i32 (REG_SEQUENCE ACC2048, ACC1024:$src0, sub_1024_acc_lo, ACC1024:$src1, sub_1024_acc_hi))>;

def : Pat<(v2048i32 (concat_vectors (v1024i32 ACC32768:$src0), (v1024i32 ACC32768:$src1))),
  (v2048i32 (REG_SEQUENCE ACC65536, ACC32768:$src0, sub_cml, ACC32768:$src1, sub_cmh))>;

// concat_vector - gpr bank
foreach Ty = [v4i16, v8i8] in {
def : Pat<(Ty (concat_vectors eR:$src0, eR:$src1)),
  (Ty (REG_SEQUENCE eL, eR:$src0, sub_l_even, eR:$src1, sub_l_odd))>;
}

// VCONV_BF16_FP32
def : PatInaccessibleMem<(int_aie4_v16accfloat_to_v16bfloat16 VEC512:$src),
                         (VCONV_bf16_fp32_mv_w_srs_bf16_x VEC512:$src)>;
def : PatInaccessibleMem<(int_aie4_v32accfloat_to_v32bfloat16 VEC1024:$src),
                         (VCONV_bf16_fp32_mv_x_srs_bf16_y VEC1024:$src)>;
def : PatInaccessibleMem<(int_aie4_v64accfloat_to_v64bfloat16 ACC2048:$src),
                         (VCONV_bf16_fp32_mv_y_srs_bf16_mDM_imm ACC2048:$src)>;
// VCONV_FP16_FP32
def : PatInaccessibleMem<(int_aie4_v16accfloat_to_v16float16 VEC512:$src),
          (VCONV_fp16_fp32_mv_w_srs_fp16_x VEC512:$src)>;
def : PatInaccessibleMem<(int_aie4_v32accfloat_to_v32float16 VEC1024:$src),
          (VCONV_fp16_fp32_mv_x_srs_fp16_y VEC1024:$src)>;
def : PatInaccessibleMem<(int_aie4_v64accfloat_to_v64float16 ACC2048:$src),
          (VCONV_fp16_fp32_mv_y_srs_fp16_mDM_imm ACC2048:$src)>;

// VCONV_FP8_FP32
def : PatInaccessibleMem<(int_aie4_v32accfloat_to_v32float8 VEC1024:$src, eS:$scale),
          (VCONV_fp8_fp32_mv_w_srs_fp8_y VEC1024:$src, eS:$scale)>;
def : PatInaccessibleMem<(int_aie4_v64accfloat_to_v64float8 ACC2048:$src, eS:$scale),
          (VCONV_fp8_fp32_mv_x_srs_fp8_mDM_imm ACC2048:$src, eS:$scale)>;

// VCONV_FP4_FP32
def : PatInaccessibleMem<(int_aie4_v32accfloat_to_v32float4 VEC1024:$src, eS:$scale),
                         (VCONV_fp4_fp32 VEC1024:$src, eS:$scale)>;

// VCONV_FP8_BF16
def : PatInaccessibleMem<(int_aie4_v64bfloat16_to_v64float8 VEC1024:$src, eS:$scale),
          (VCONV_fp8_bf16 VEC1024:$src, eS:$scale)>;

// VCONV_FP8_FP16
def : PatInaccessibleMem<(int_aie4_v64float16_to_v64float8 VEC1024:$src),
          (VCONV_fp8_fp16 VEC1024:$src)>;

// VCONV.fp32.{bf16,fp16} – Upscaling Float Conversion
def : Pat<(int_aie4_v32bf16_to_v32accfloat VEC512:$src),
          (VCONV_fp32_bf16_mv_x_ups_f16 VEC512:$src)>;
def : Pat<(int_aie4_v16float_to_v32accfloat VEC512:$src),
          (VCONV_fp32_bf16_mv_x_ups_f16 VEC512:$src)>;
def : Pat<(int_aie4_v64bf16_to_v64accfloat VEC1024:$src),
          (VCONV_fp32_bf16_mv_y_ups_f16_mDM_imm VEC1024:$src)>;

def : Pat<(int_aie4_v32float16_to_v32accfloat VEC512:$src),
          (VCONV_fp32_fp16_mv_x_ups_f16 VEC512:$src)>;
def : Pat<(int_aie4_v64float16_to_v64accfloat VEC1024:$src),
          (VCONV_fp32_fp16_mv_y_ups_f16_mDM_imm VEC1024:$src)>;

// VCONV float-to-int
// Note: Non-constant sign is handled in .cpp
// v32float -> vNintM conversions
def : PatInaccessibleMem<(int_aie4_v32float_to_v32int32 VEC1024:$src, eS:$shft, 0x0),
                         (v32i32 (VCONV_i32_fp32_mv_fp32_to_int32_srsSign0 VEC1024:$src, eS:$shft))>;
def : PatInaccessibleMem<(int_aie4_v32float_to_v32int32 VEC1024:$src, eS:$shft, 0x1),
                         (v32i32 (VCONV_i32_fp32_mv_fp32_to_int32_srsSign1 VEC1024:$src, eS:$shft))>;
def : PatInaccessibleMem<(int_aie4_v32float_to_v32int16 VEC1024:$src, eS:$shft, 0x0),
                         (v32i16 (VCONV_i16_fp32_mv_fp32_to_int16_srsSign0 VEC1024:$src, eS:$shft))>;
def : PatInaccessibleMem<(int_aie4_v32float_to_v32int16 VEC1024:$src, eS:$shft, 0x1),
                         (v32i16 (VCONV_i16_fp32_mv_fp32_to_int16_srsSign1 VEC1024:$src, eS:$shft))>;
def : PatInaccessibleMem<(int_aie4_v32float_to_v32int8 VEC1024:$src, eS:$shft, 0x0),
                         (v32i8 (VCONV_i8_fp32_srsSign0 VEC1024:$src, eS:$shft))>;
def : PatInaccessibleMem<(int_aie4_v32float_to_v32int8 VEC1024:$src, eS:$shft, 0x1),
                         (v32i8 (VCONV_i8_fp32_srsSign1 VEC1024:$src, eS:$shft))>;
// v16float -> vNintM conversions
def : PatInaccessibleMem<(int_aie4_v16float_to_v16int32 VEC512:$src, eS:$shft, 0x0),
                         (v16i32 (VCONV_i32_fp32_mv_fp32_to_int32_X_srsSign0 VEC512:$src, eS:$shft))>;
def : PatInaccessibleMem<(int_aie4_v16float_to_v16int32 VEC512:$src, eS:$shft, 0x1),
                         (v16i32 (VCONV_i32_fp32_mv_fp32_to_int32_X_srsSign1 VEC512:$src, eS:$shft))>;
def : PatInaccessibleMem<(int_aie4_v16float_to_v16int16 VEC512:$src, eS:$shft, 0x0),
                         (v16i16 (VCONV_i16_fp32_mv_fp32_to_int16_X_srsSign0 VEC512:$src, eS:$shft))>;
def : PatInaccessibleMem<(int_aie4_v16float_to_v16int16 VEC512:$src, eS:$shft, 0x1),
                         (v16i16 (VCONV_i16_fp32_mv_fp32_to_int16_X_srsSign1 VEC512:$src, eS:$shft))>;
// v64float16 -> vNintM conversions
def : PatInaccessibleMem<(int_aie4_v64float16_to_v64int16 VEC1024:$src, eS:$shft, 0x0),
                         (v64i16 (VCONV_i16_fp16_mv_fp16_to_int16_srsSign0 VEC1024:$src, eS:$shft))>;
def : PatInaccessibleMem<(int_aie4_v64float16_to_v64int16 VEC1024:$src, eS:$shft, 0x1),
                         (v64i16 (VCONV_i16_fp16_mv_fp16_to_int16_srsSign1 VEC1024:$src, eS:$shft))>;
def : PatInaccessibleMem<(int_aie4_v64float16_to_v64int8 VEC1024:$src, eS:$shft, 0x0),
                         (v64i8 (VCONV_i8_fp16_srsSign0 VEC1024:$src, eS:$shft))>;
def : PatInaccessibleMem<(int_aie4_v64float16_to_v64int8 VEC1024:$src, eS:$shft, 0x1),
                         (v64i8 (VCONV_i8_fp16_srsSign1 VEC1024:$src, eS:$shft))>;
def : PatInaccessibleMem<(int_aie4_v64float16_to_v64int4 VEC1024:$src, eS:$shft, 0x0),
                         (v32i8 (VCONV_i4_fp16_srsSign0 VEC1024:$src, eS:$shft))>;
def : PatInaccessibleMem<(int_aie4_v64float16_to_v64int4 VEC1024:$src, eS:$shft, 0x1),
                         (v32i8 (VCONV_i4_fp16_srsSign1 VEC1024:$src, eS:$shft))>;
// v32float16 -> vNintM conversions
def : PatInaccessibleMem<(int_aie4_v32float16_to_v32int16 VEC512:$src, eS:$shft, 0x0),
                         (v32i16 (VCONV_i16_fp16_mv_fp16_to_int16_X_srsSign0 VEC512:$src, eS:$shft))>;
def : PatInaccessibleMem<(int_aie4_v32float16_to_v32int16 VEC512:$src, eS:$shft, 0x1),
                         (v32i16 (VCONV_i16_fp16_mv_fp16_to_int16_X_srsSign1 VEC512:$src, eS:$shft))>;
// v64bfloat16 -> vNintM conversions
def : PatInaccessibleMem<(int_aie4_v64bfloat16_to_v64int16 VEC1024:$src, eS:$shft, 0x0),
                         (v64i16 (VCONV_i16_bf16_mv_bf16_to_int16_srsSign0 VEC1024:$src, eS:$shft))>;
def : PatInaccessibleMem<(int_aie4_v64bfloat16_to_v64int16 VEC1024:$src, eS:$shft, 0x1),
                         (v64i16 (VCONV_i16_bf16_mv_bf16_to_int16_srsSign1 VEC1024:$src, eS:$shft))>;
def : PatInaccessibleMem<(int_aie4_v64bfloat16_to_v64int8 VEC1024:$src, eS:$shft, 0x0),
                         (v64i8 (VCONV_i8_bf16_srsSign0 VEC1024:$src, eS:$shft))>;
def : PatInaccessibleMem<(int_aie4_v64bfloat16_to_v64int8 VEC1024:$src, eS:$shft, 0x1),
                         (v64i8 (VCONV_i8_bf16_srsSign1 VEC1024:$src, eS:$shft))>;
def : PatInaccessibleMem<(int_aie4_v64bfloat16_to_v64int4 VEC1024:$src, eS:$shft, 0x0),
                         (v32i8 (VCONV_i4_bf16_srsSign0 VEC1024:$src, eS:$shft))>;
def : PatInaccessibleMem<(int_aie4_v64bfloat16_to_v64int4 VEC1024:$src, eS:$shft, 0x1),
                         (v32i8 (VCONV_i4_bf16_srsSign1 VEC1024:$src, eS:$shft))>;
// v32bfloat16 -> vNintM conversions
def : PatInaccessibleMem<(int_aie4_v32bfloat16_to_v32int16 VEC512:$src, eS:$shft, 0x0),
                         (v32i16 (VCONV_i16_bf16_mv_bf16_to_int16_X_srsSign0 VEC512:$src, eS:$shft))>;
def : PatInaccessibleMem<(int_aie4_v32bfloat16_to_v32int16 VEC512:$src, eS:$shft, 0x1),
                         (v32i16 (VCONV_i16_bf16_mv_bf16_to_int16_X_srsSign1 VEC512:$src, eS:$shft))>;

// VCONV.fp8.fp4
def : Pat<(int_aie4_v128float4_to_v128float8 VEC512:$src),
          (VCONV_fp8_fp4_mv_y_conv_fp4 VEC512:$src)>;

// Scalar.float.to.float8
def : PatInaccessibleMem<(int_aie4_float_to_fp8 eR:$f),
                         (VEXTRACT_8_vec_extract_imm_vaddSign1 (REG_SEQUENCE VEC512,
                           (VCONV_fp8_fp32_mv_w_srs_fp8_y (REG_SEQUENCE VEC1024,
                            (VBCST_32_vec_broadcast_x eR:$f), sub_512_lo),
                            (MOV_RLC_imm11_pseudo (i32 0))), sub_256_lo), (i32 0))>;
//VABS_GTZ
// Note : Non-constant sign is handled in .cpp
def : Pat<(int_aie4_vabs8_512  VEC512:$s1, 0x0, 0x7), (VABS_GTZ_8_vec_abs_vaddSign0  VEC512:$s1)>;
def : Pat<(int_aie4_vabs8_512  VEC512:$s1, 0x1, 0x7), (VABS_GTZ_8_vec_abs_vaddSign1  VEC512:$s1)>;
def : Pat<(int_aie4_vabs8_1024  VEC1024:$s1, 0x0, 0x7), (VABS_GTZ_8_vec_abs_y_vaddSign0  VEC1024:$s1)>;
def : Pat<(int_aie4_vabs8_1024  VEC1024:$s1, 0x1, 0x7), (VABS_GTZ_8_vec_abs_y_vaddSign1  VEC1024:$s1)>;
def : Pat<(int_aie4_vabs16_512  VEC512:$s1, 0x0, 0x7), (VABS_GTZ_16_vec_abs_vaddSign0  VEC512:$s1)>;
def : Pat<(int_aie4_vabs16_512  VEC512:$s1, 0x1, 0x7), (VABS_GTZ_16_vec_abs_vaddSign1  VEC512:$s1)>;
def : Pat<(int_aie4_vabs16_1024  VEC1024:$s1, 0x0, 0x7), (VABS_GTZ_16_vec_abs_y_vaddSign0  VEC1024:$s1)>;
def : Pat<(int_aie4_vabs16_1024  VEC1024:$s1, 0x1, 0x7), (VABS_GTZ_16_vec_abs_y_vaddSign1  VEC1024:$s1)>;
def : Pat<(int_aie4_vabs32_512  VEC512:$s1, 0x0, 0x7), (VABS_GTZ_32_vec_abs_vaddSign0  VEC512:$s1)>;
def : Pat<(int_aie4_vabs32_512  VEC512:$s1, 0x1, 0x7), (VABS_GTZ_32_vec_abs_vaddSign1  VEC512:$s1)>;
def : Pat<(int_aie4_vabs32_1024  VEC1024:$s1, 0x0, 0x7), (VABS_GTZ_32_vec_abs_y_vaddSign0  VEC1024:$s1)>;
def : Pat<(int_aie4_vabs32_1024  VEC1024:$s1, 0x1, 0x7), (VABS_GTZ_32_vec_abs_y_vaddSign1  VEC1024:$s1)>;

// VBNEG_LTZ
def : Pat<(int_aie4_vabs16_1024 VEC1024:$src0, 0x1, 0xb), (VBNEG_LTZ_s16_vec_not_y VEC1024:$src0)>;
def : Pat<(int_aie4_vabs32_1024 VEC1024:$src0, 0x1, 0xb), (VBNEG_LTZ_s32_vec_not_y VEC1024:$src0)>;
def : Pat<(int_aie4_vabs8_1024 VEC1024:$src0, 0x1, 0xb), (VBNEG_LTZ_s8_vec_not_y VEC1024:$src0)>;
def : Pat<(int_aie4_vabs16_512 VEC512:$src0, 0x1, 0xb), (VBNEG_LTZ_s16_vec_not VEC512:$src0)>;
def : Pat<(int_aie4_vabs32_512 VEC512:$src0, 0x1, 0xb), (VBNEG_LTZ_s32_vec_not VEC512:$src0)>;
def : Pat<(int_aie4_vabs8_512 VEC512:$src0, 0x1, 0xb), (VBNEG_LTZ_s8_vec_not VEC512:$src0)>;

// VNEG_GTZ
def : Pat<(int_aie4_vabs16_1024 VEC1024:$src0, 0x1, 0x10), (VNEG_GTZ_s16_vec_not_y VEC1024:$src0)>;
def : Pat<(int_aie4_vabs32_1024 VEC1024:$src0, 0x1, 0x10), (VNEG_GTZ_s32_vec_not_y VEC1024:$src0)>;
def : Pat<(int_aie4_vabs8_1024 VEC1024:$src0, 0x1, 0x10), (VNEG_GTZ_s8_vec_not_y VEC1024:$src0)>;
def : Pat<(int_aie4_vabs16_512 VEC512:$src0, 0x1, 0x10), (VNEG_GTZ_s16_vec_not VEC512:$src0)>;
def : Pat<(int_aie4_vabs32_512 VEC512:$src0, 0x1, 0x10), (VNEG_GTZ_s32_vec_not VEC512:$src0)>;
def : Pat<(int_aie4_vabs8_512 VEC512:$src0, 0x1, 0x10), (VNEG_GTZ_s8_vec_not VEC512:$src0)>;

//VMAXDIFF_LT
// Note : Non-constant sign is handled in .cpp
def : Pat<(int_aie4_vadd8_512  VEC512:$s1, VEC512:$s2, 0x0, 0x8, 0x0), (VMAXDIFF_LT_8_vec_sub_min_max_vaddSign0  VEC512:$s1, VEC512:$s2)>;
def : Pat<(int_aie4_vadd8_512  VEC512:$s1, VEC512:$s2, 0x1, 0x8, 0x0), (VMAXDIFF_LT_8_vec_sub_min_max_vaddSign1  VEC512:$s1, VEC512:$s2)>;
def : Pat<(int_aie4_vadd8_1024  VEC1024:$s1, VEC1024:$s2, 0x0, 0x8, 0x0), (VMAXDIFF_LT_8_vec_sub_min_max_y_vaddSign0  VEC1024:$s1, VEC1024:$s2)>;
def : Pat<(int_aie4_vadd8_1024  VEC1024:$s1, VEC1024:$s2, 0x1, 0x8, 0x0), (VMAXDIFF_LT_8_vec_sub_min_max_y_vaddSign1  VEC1024:$s1, VEC1024:$s2)>;
def : Pat<(int_aie4_vadd16_512  VEC512:$s1, VEC512:$s2, 0x0, 0x8, 0x0), (VMAXDIFF_LT_16_vec_sub_min_max_vaddSign0  VEC512:$s1, VEC512:$s2)>;
def : Pat<(int_aie4_vadd16_512  VEC512:$s1, VEC512:$s2, 0x1, 0x8, 0x0), (VMAXDIFF_LT_16_vec_sub_min_max_vaddSign1  VEC512:$s1, VEC512:$s2)>;
def : Pat<(int_aie4_vadd16_1024  VEC1024:$s1, VEC1024:$s2, 0x0, 0x8, 0x0), (VMAXDIFF_LT_16_vec_sub_min_max_y_vaddSign0  VEC1024:$s1, VEC1024:$s2)>;
def : Pat<(int_aie4_vadd16_1024  VEC1024:$s1, VEC1024:$s2, 0x1, 0x8, 0x0), (VMAXDIFF_LT_16_vec_sub_min_max_y_vaddSign1  VEC1024:$s1, VEC1024:$s2)>;
def : Pat<(int_aie4_vadd32_512  VEC512:$s1, VEC512:$s2, 0x0, 0x8, 0x0), (VMAXDIFF_LT_32_vec_sub_min_max_vaddSign0  VEC512:$s1, VEC512:$s2)>;
def : Pat<(int_aie4_vadd32_512  VEC512:$s1, VEC512:$s2, 0x1, 0x8, 0x0), (VMAXDIFF_LT_32_vec_sub_min_max_vaddSign1  VEC512:$s1, VEC512:$s2)>;
def : Pat<(int_aie4_vadd32_1024  VEC1024:$s1, VEC1024:$s2, 0x0, 0x8, 0x0), (VMAXDIFF_LT_32_vec_sub_min_max_y_vaddSign0  VEC1024:$s1, VEC1024:$s2)>;
def : Pat<(int_aie4_vadd32_1024  VEC1024:$s1, VEC1024:$s2, 0x1, 0x8, 0x0), (VMAXDIFF_LT_32_vec_sub_min_max_y_vaddSign1  VEC1024:$s1, VEC1024:$s2)>;

//VSUB_LT
// Note : Non-constant sign is handled in .cpp
def : Pat<(int_aie4_vadd8_512  VEC512:$s1, VEC512:$s2, 0x0, 0x9, 0x0), (VSUB_LT_8_vec_sub_min_max_vaddSign0  VEC512:$s1, VEC512:$s2)>;
def : Pat<(int_aie4_vadd8_512  VEC512:$s1, VEC512:$s2, 0x1, 0x9, 0x0), (VSUB_LT_8_vec_sub_min_max_vaddSign1  VEC512:$s1, VEC512:$s2)>;
def : Pat<(int_aie4_vadd8_1024  VEC1024:$s1, VEC1024:$s2, 0x0, 0x9, 0x0), (VSUB_LT_8_vec_sub_min_max_y_vaddSign0  VEC1024:$s1, VEC1024:$s2)>;
def : Pat<(int_aie4_vadd8_1024  VEC1024:$s1, VEC1024:$s2, 0x1, 0x9, 0x0), (VSUB_LT_8_vec_sub_min_max_y_vaddSign1  VEC1024:$s1, VEC1024:$s2)>;
def : Pat<(int_aie4_vadd16_512  VEC512:$s1, VEC512:$s2, 0x0, 0x9, 0x0), (VSUB_LT_16_vec_sub_min_max_vaddSign0  VEC512:$s1, VEC512:$s2)>;
def : Pat<(int_aie4_vadd16_512  VEC512:$s1, VEC512:$s2, 0x1, 0x9, 0x0), (VSUB_LT_16_vec_sub_min_max_vaddSign1  VEC512:$s1, VEC512:$s2)>;
def : Pat<(int_aie4_vadd16_1024  VEC1024:$s1, VEC1024:$s2, 0x0, 0x9, 0x0), (VSUB_LT_16_vec_sub_min_max_y_vaddSign0  VEC1024:$s1, VEC1024:$s2)>;
def : Pat<(int_aie4_vadd16_1024  VEC1024:$s1, VEC1024:$s2, 0x1, 0x9, 0x0), (VSUB_LT_16_vec_sub_min_max_y_vaddSign1  VEC1024:$s1, VEC1024:$s2)>;
def : Pat<(int_aie4_vadd32_512  VEC512:$s1, VEC512:$s2, 0x0, 0x9, 0x0), (VSUB_LT_32_vec_sub_min_max_vaddSign0  VEC512:$s1, VEC512:$s2)>;
def : Pat<(int_aie4_vadd32_512  VEC512:$s1, VEC512:$s2, 0x1, 0x9, 0x0), (VSUB_LT_32_vec_sub_min_max_vaddSign1  VEC512:$s1, VEC512:$s2)>;
def : Pat<(int_aie4_vadd32_1024  VEC1024:$s1, VEC1024:$s2, 0x0, 0x9, 0x0), (VSUB_LT_32_vec_sub_min_max_y_vaddSign0  VEC1024:$s1, VEC1024:$s2)>;
def : Pat<(int_aie4_vadd32_1024  VEC1024:$s1, VEC1024:$s2, 0x1, 0x9, 0x0), (VSUB_LT_32_vec_sub_min_max_y_vaddSign1  VEC1024:$s1, VEC1024:$s2)>;

//VSUB_GE
// Note : Non-constant sign is handled in .cpp
def : Pat<(int_aie4_vadd8_512  VEC512:$s1, VEC512:$s2, 0x0, 0xa, 0x0), (VSUB_GE_8_vec_sub_min_max_vaddSign0  VEC512:$s1, VEC512:$s2)>;
def : Pat<(int_aie4_vadd8_512  VEC512:$s1, VEC512:$s2, 0x1, 0xa, 0x0), (VSUB_GE_8_vec_sub_min_max_vaddSign1  VEC512:$s1, VEC512:$s2)>;
def : Pat<(int_aie4_vadd8_1024  VEC1024:$s1, VEC1024:$s2, 0x0, 0xa, 0x0), (VSUB_GE_8_vec_sub_min_max_y_vaddSign0  VEC1024:$s1, VEC1024:$s2)>;
def : Pat<(int_aie4_vadd8_1024  VEC1024:$s1, VEC1024:$s2, 0x1, 0xa, 0x0), (VSUB_GE_8_vec_sub_min_max_y_vaddSign1  VEC1024:$s1, VEC1024:$s2)>;
def : Pat<(int_aie4_vadd16_512  VEC512:$s1, VEC512:$s2, 0x0, 0xa, 0x0), (VSUB_GE_16_vec_sub_min_max_vaddSign0  VEC512:$s1, VEC512:$s2)>;
def : Pat<(int_aie4_vadd16_512  VEC512:$s1, VEC512:$s2, 0x1, 0xa, 0x0), (VSUB_GE_16_vec_sub_min_max_vaddSign1  VEC512:$s1, VEC512:$s2)>;
def : Pat<(int_aie4_vadd16_1024  VEC1024:$s1, VEC1024:$s2, 0x0, 0xa, 0x0), (VSUB_GE_16_vec_sub_min_max_y_vaddSign0  VEC1024:$s1, VEC1024:$s2)>;
def : Pat<(int_aie4_vadd16_1024  VEC1024:$s1, VEC1024:$s2, 0x1, 0xa, 0x0), (VSUB_GE_16_vec_sub_min_max_y_vaddSign1  VEC1024:$s1, VEC1024:$s2)>;
def : Pat<(int_aie4_vadd32_512  VEC512:$s1, VEC512:$s2, 0x0, 0xa, 0x0), (VSUB_GE_32_vec_sub_min_max_vaddSign0  VEC512:$s1, VEC512:$s2)>;
def : Pat<(int_aie4_vadd32_512  VEC512:$s1, VEC512:$s2, 0x1, 0xa, 0x0), (VSUB_GE_32_vec_sub_min_max_vaddSign1  VEC512:$s1, VEC512:$s2)>;
def : Pat<(int_aie4_vadd32_1024  VEC1024:$s1, VEC1024:$s2, 0x0, 0xa, 0x0), (VSUB_GE_32_vec_sub_min_max_y_vaddSign0  VEC1024:$s1, VEC1024:$s2)>;
def : Pat<(int_aie4_vadd32_1024  VEC1024:$s1, VEC1024:$s2, 0x1, 0xa, 0x0), (VSUB_GE_32_vec_sub_min_max_y_vaddSign1  VEC1024:$s1, VEC1024:$s2)>;

//VMIN_GE
// Note : Non-constant sign is handled in .cpp
def : Pat<(int_aie4_vadd8_512  VEC512:$s1, VEC512:$s2, 0x0, 0xd, 0x0), (VMIN_GE_8_vec_sub_min_max_vaddSign0  VEC512:$s1, VEC512:$s2)>;
def : Pat<(int_aie4_vadd8_512  VEC512:$s1, VEC512:$s2, 0x1, 0xd, 0x0), (VMIN_GE_8_vec_sub_min_max_vaddSign1  VEC512:$s1, VEC512:$s2)>;
def : Pat<(int_aie4_vadd8_1024  VEC1024:$s1, VEC1024:$s2, 0x0, 0xd, 0x0), (VMIN_GE_8_vec_sub_min_max_y_vaddSign0  VEC1024:$s1, VEC1024:$s2)>;
def : Pat<(int_aie4_vadd8_1024  VEC1024:$s1, VEC1024:$s2, 0x1, 0xd, 0x0), (VMIN_GE_8_vec_sub_min_max_y_vaddSign1  VEC1024:$s1, VEC1024:$s2)>;
def : Pat<(int_aie4_vadd16_512  VEC512:$s1, VEC512:$s2, 0x0, 0xd, 0x0), (VMIN_GE_16_vec_sub_min_max_vaddSign0  VEC512:$s1, VEC512:$s2)>;
def : Pat<(int_aie4_vadd16_512  VEC512:$s1, VEC512:$s2, 0x1, 0xd, 0x0), (VMIN_GE_16_vec_sub_min_max_vaddSign1  VEC512:$s1, VEC512:$s2)>;
def : Pat<(int_aie4_vadd16_1024  VEC1024:$s1, VEC1024:$s2, 0x0, 0xd, 0x0), (VMIN_GE_16_vec_sub_min_max_y_vaddSign0  VEC1024:$s1, VEC1024:$s2)>;
def : Pat<(int_aie4_vadd16_1024  VEC1024:$s1, VEC1024:$s2, 0x1, 0xd, 0x0), (VMIN_GE_16_vec_sub_min_max_y_vaddSign1  VEC1024:$s1, VEC1024:$s2)>;
def : Pat<(int_aie4_vadd32_512  VEC512:$s1, VEC512:$s2, 0x0, 0xd, 0x0), (VMIN_GE_32_vec_sub_min_max_vaddSign0  VEC512:$s1, VEC512:$s2)>;
def : Pat<(int_aie4_vadd32_512  VEC512:$s1, VEC512:$s2, 0x1, 0xd, 0x0), (VMIN_GE_32_vec_sub_min_max_vaddSign1  VEC512:$s1, VEC512:$s2)>;
def : Pat<(int_aie4_vadd32_1024  VEC1024:$s1, VEC1024:$s2, 0x0, 0xd, 0x0), (VMIN_GE_32_vec_sub_min_max_y_vaddSign0  VEC1024:$s1, VEC1024:$s2)>;
def : Pat<(int_aie4_vadd32_1024  VEC1024:$s1, VEC1024:$s2, 0x1, 0xd, 0x0), (VMIN_GE_32_vec_sub_min_max_y_vaddSign1  VEC1024:$s1, VEC1024:$s2)>;

//VMAX_LT
// Note : Non-constant sign is handled in .cpp
def : Pat<(int_aie4_vadd8_512  VEC512:$s1, VEC512:$s2, 0x0, 0xe, 0x0), (VMAX_LT_8_vec_sub_min_max_vaddSign0  VEC512:$s1, VEC512:$s2)>;
def : Pat<(int_aie4_vadd8_512  VEC512:$s1, VEC512:$s2, 0x1, 0xe, 0x0), (VMAX_LT_8_vec_sub_min_max_vaddSign1  VEC512:$s1, VEC512:$s2)>;
def : Pat<(int_aie4_vadd8_1024  VEC1024:$s1, VEC1024:$s2, 0x0, 0xe, 0x0), (VMAX_LT_8_vec_sub_min_max_y_vaddSign0  VEC1024:$s1, VEC1024:$s2)>;
def : Pat<(int_aie4_vadd8_1024  VEC1024:$s1, VEC1024:$s2, 0x1, 0xe, 0x0), (VMAX_LT_8_vec_sub_min_max_y_vaddSign1  VEC1024:$s1, VEC1024:$s2)>;
def : Pat<(int_aie4_vadd16_512  VEC512:$s1, VEC512:$s2, 0x0, 0xe, 0x0), (VMAX_LT_16_vec_sub_min_max_vaddSign0  VEC512:$s1, VEC512:$s2)>;
def : Pat<(int_aie4_vadd16_512  VEC512:$s1, VEC512:$s2, 0x1, 0xe, 0x0), (VMAX_LT_16_vec_sub_min_max_vaddSign1  VEC512:$s1, VEC512:$s2)>;
def : Pat<(int_aie4_vadd16_1024  VEC1024:$s1, VEC1024:$s2, 0x0, 0xe, 0x0), (VMAX_LT_16_vec_sub_min_max_y_vaddSign0  VEC1024:$s1, VEC1024:$s2)>;
def : Pat<(int_aie4_vadd16_1024  VEC1024:$s1, VEC1024:$s2, 0x1, 0xe, 0x0), (VMAX_LT_16_vec_sub_min_max_y_vaddSign1  VEC1024:$s1, VEC1024:$s2)>;
def : Pat<(int_aie4_vadd32_512  VEC512:$s1, VEC512:$s2, 0x0, 0xe, 0x0), (VMAX_LT_32_vec_sub_min_max_vaddSign0  VEC512:$s1, VEC512:$s2)>;
def : Pat<(int_aie4_vadd32_512  VEC512:$s1, VEC512:$s2, 0x1, 0xe, 0x0), (VMAX_LT_32_vec_sub_min_max_vaddSign1  VEC512:$s1, VEC512:$s2)>;
def : Pat<(int_aie4_vadd32_1024  VEC1024:$s1, VEC1024:$s2, 0x0, 0xe, 0x0), (VMAX_LT_32_vec_sub_min_max_y_vaddSign0  VEC1024:$s1, VEC1024:$s2)>;
def : Pat<(int_aie4_vadd32_1024  VEC1024:$s1, VEC1024:$s2, 0x1, 0xe, 0x0), (VMAX_LT_32_vec_sub_min_max_y_vaddSign1  VEC1024:$s1, VEC1024:$s2)>;

//VADD_MASK_VSEL
def : Pat<(int_aie4_vadd8_mask_1024 VEC1024:$src0, VEC1024:$src1, 0x0, 0x2, VEC512: $sel, 0x0),   
            (VSEL_8_vec_add_select_y VEC1024:$src0, VEC1024:$src1, VEC512: $sel)>;
def : Pat<(int_aie4_vadd16_mask_1024 VEC1024:$src0, VEC1024:$src1, 0x0, 0x2, eL: $sel, 0x0),   
            (VSEL_16_vec_add_select_y VEC1024:$src0, VEC1024:$src1, eL: $sel)>;
def : Pat<(int_aie4_vadd32_mask_1024 VEC1024:$src0, VEC1024:$src1, 0x0, 0x2, eR: $sel, 0x0),   
            (VSEL_32_vec_add_select_y VEC1024:$src0, VEC1024:$src1, eR: $sel)>;
def : Pat<(int_aie4_vadd8_mask_512 VEC512:$src0, VEC512:$src1, 0x0, 0x2, eL: $sel, 0x0),   
            (VSEL_8_vec_add_select VEC512:$src0, VEC512:$src1, eL: $sel)>;
def : Pat<(int_aie4_vadd16_mask_512 VEC512:$src0, VEC512:$src1, 0x0, 0x2, eR: $sel, 0x0),   
            (VSEL_16_vec_add_select VEC512:$src0, VEC512:$src1, eR: $sel)>;
def : Pat<(int_aie4_vadd32_mask_512 VEC512:$src0, VEC512:$src1, 0x0, 0x2, eR: $sel, 0x0),   
            (VSEL_32_vec_add_select VEC512:$src0, VEC512:$src1, eR: $sel)>;

//VADD_MASK_VADDSUB
def : Pat<(int_aie4_vadd8_mask_1024 VEC1024:$src0, VEC1024:$src1, 0x0, 0x3, VEC512: $as, 0x0),   
            (VADDSUB_8_vec_add_select_y VEC1024:$src0, VEC1024:$src1, VEC512: $as)>;
def : Pat<(int_aie4_vadd16_mask_1024 VEC1024:$src0, VEC1024:$src1, 0x0, 0x3, eL: $as, 0x0),   
            (VADDSUB_16_vec_add_select_y VEC1024:$src0, VEC1024:$src1, eL: $as)>;
def : Pat<(int_aie4_vadd32_mask_1024 VEC1024:$src0, VEC1024:$src1, 0x0, 0x3, eR: $as, 0x0),   
            (VADDSUB_32_vec_add_select_y VEC1024:$src0, VEC1024:$src1, eR: $as)>;
def : Pat<(int_aie4_vadd8_mask_512 VEC512:$src0, VEC512:$src1, 0x0, 0x3, eL: $as, 0x0),   
            (VADDSUB_8_vec_add_select VEC512:$src0, VEC512:$src1, eL: $as)>;
def : Pat<(int_aie4_vadd16_mask_512 VEC512:$src0, VEC512:$src1, 0x0, 0x3, eR: $as, 0x0),   
            (VADDSUB_16_vec_add_select VEC512:$src0, VEC512:$src1, eR: $as)>;
def : Pat<(int_aie4_vadd32_mask_512 VEC512:$src0, VEC512:$src1, 0x0, 0x3, eR: $as, 0x0),   
            (VADDSUB_32_vec_add_select VEC512:$src0, VEC512:$src1, eR: $as)>;

// VBOR / VBAND
foreach vec256Ty = [v32i8, v16i16, v8i32] in {
  def : Pat<(vec256Ty (or VEC256:$src1, VEC256:$src2)),
            (vec256Ty (EXTRACT_SUBREG (VBOR_vec_log
                        (v32i16 (REG_SEQUENCE VEC512, VEC256:$src1, sub_256_lo)),
                        (v32i16 (REG_SEQUENCE VEC512, VEC256:$src2, sub_256_lo))),
                       sub_256_lo))>;
  def : Pat<(vec256Ty (and VEC256:$src1, VEC256:$src2)),
            (vec256Ty (EXTRACT_SUBREG (VBAND_vec_log
                        (v32i16 (REG_SEQUENCE VEC512, VEC256:$src1, sub_256_lo)),
                        (v32i16 (REG_SEQUENCE VEC512, VEC256:$src2, sub_256_lo))),
                       sub_256_lo))>;
  def : Pat<(vec256Ty (xor VEC256:$src1, VEC256:$src2)),
            (vec256Ty (EXTRACT_SUBREG (VBXOR_vec_log
                        (v32i16 (REG_SEQUENCE VEC512, VEC256:$src1, sub_256_lo)),
                        (v32i16 (REG_SEQUENCE VEC512, VEC256:$src2, sub_256_lo))),
                       sub_256_lo))>;
}
foreach vec512Ty = [v64i8, v32i16, v16i32] in {
  def : Pat<(vec512Ty (or VEC512:$src1, VEC512:$src2)), (VBOR_vec_log VEC512:$src1, VEC512:$src2)>;
  def : Pat<(vec512Ty (and VEC512:$src1, VEC512:$src2)), (VBAND_vec_log VEC512:$src1, VEC512:$src2)>;
  def : Pat<(vec512Ty (xor VEC512:$src1, VEC512:$src2)), (VBXOR_vec_log VEC512:$src1, VEC512:$src2)>;
}
foreach vec1024Ty = [v128i8, v64i16, v32i32] in {
  def : Pat<(vec1024Ty (or VEC1024:$src1, VEC1024:$src2)), (VBOR_vec_log_y VEC1024:$src1, VEC1024:$src2)>;
  def : Pat<(vec1024Ty (and VEC1024:$src1, VEC1024:$src2)), (VBAND_vec_log_y VEC1024:$src1, VEC1024:$src2)>;
  def : Pat<(vec1024Ty (xor VEC1024:$src1, VEC1024:$src2)), (VBXOR_vec_log_y VEC1024:$src1, VEC1024:$src2)>;
}

// G_AIE_BROADCAST_VECTOR
def bcst_vector_node : SDNode<"AIE4::G_AIE_BROADCAST_VECTOR",
                              SDTypeProfile<1, 1, []>>;
def : GINodeEquiv<G_AIE_BROADCAST_VECTOR, bcst_vector_node>;

// Scalar i32 src operands select the VBCST instruction according to the dst
// vector element type
def : Pat<(v64i8(bcst_vector_node(i32 eR : $s0))), (VBCST_8_vec_broadcast_x eR : $s0)>;
def : Pat<(v32i16(bcst_vector_node(i32 eR : $s0))), (VBCST_16_vec_broadcast_x eR : $s0)>;
def : Pat<(v16i32(bcst_vector_node(i32 eR : $s0))), (VBCST_32_vec_broadcast_x eR : $s0)>;
def : Pat<(v128i8(bcst_vector_node(i32 eR : $s0))), (VBCST_8_vec_broadcast_y eR : $s0)>;
def : Pat<(v64i16(bcst_vector_node(i32 eR : $s0))), (VBCST_16_vec_broadcast_y eR : $s0)>;
def : Pat<(v32i32(bcst_vector_node(i32 eR : $s0))), (VBCST_32_vec_broadcast_y eR : $s0)>;

// All-zero bits are identical for every lane width: use one opcode so
// MachineCSE can share a single zero vector.
foreach Ty = [v64i8, v32i16, v16i32] in
def : Pat<(Ty (bcst_vector_node (i32 0))),
          (VBCST_32_vec_broadcast_x (MOV_RLC_imm11_pseudo (i32 0)))>;
foreach Ty = [v128i8, v64i16, v32i32] in
def : Pat<(Ty (bcst_vector_node (i32 0))),
          (VBCST_32_vec_broadcast_y (MOV_RLC_imm11_pseudo (i32 0)))>;

// 32-bit src vector types are expected to supply defined values for each lane,
// thus select the 32-bit VBCST
def : Pat<(v64i8(bcst_vector_node(v4i8 eR : $s0))), (VBCST_32_vec_broadcast_x eR : $s0)>;
def : Pat<(v32i16(bcst_vector_node(v2i16 eR : $s0))), (VBCST_32_vec_broadcast_x eR : $s0)>;
def : Pat<(v128i8(bcst_vector_node(v4i8 eR : $s0))), (VBCST_32_vec_broadcast_y eR : $s0)>;
def : Pat<(v64i16(bcst_vector_node(v2i16 eR : $s0))), (VBCST_32_vec_broadcast_y eR : $s0)>;

// 64-bit src vector types are expected to supply defined values for each lane,
// thus select the 64-bit VBCST
def : Pat<(v64i8(bcst_vector_node(v8i8 eL : $s0))), (VBCST_64_vec_broadcast_x eL : $s0)>;
def : Pat<(v32i16(bcst_vector_node(v4i16 eL : $s0))), (VBCST_64_vec_broadcast_x eL : $s0)>;
def : Pat<(v16i32(bcst_vector_node(v2i32 eL : $s0))), (VBCST_64_vec_broadcast_x eL : $s0)>;
def : Pat<(v128i8(bcst_vector_node(v8i8 eL : $s0))), (VBCST_64_vec_broadcast_y eL : $s0)>;
def : Pat<(v64i16(bcst_vector_node(v4i16 eL : $s0))), (VBCST_64_vec_broadcast_y eL : $s0)>;
def : Pat<(v32i32(bcst_vector_node(v2i32 eL : $s0))), (VBCST_64_vec_broadcast_y eL : $s0)>;
// FIXME: Broadcast of v8i64 is supported through v2i32, which is the only case
// where the src vector element type does not match the dst vector element type.
def : Pat<(v8i64(bcst_vector_node(v2i32 eL : $s0))), (VBCST_64_vec_broadcast_x eL : $s0)>;
def : Pat<(v16i64(bcst_vector_node(v2i32 eL : $s0))), (VBCST_64_vec_broadcast_y eL : $s0)>;

// 2048-bit accumulator broadcasts: VBCST to 1024-bit VEC, combine into ACC2048.
def : Pat<(v64i32(bcst_vector_node(i32 eR : $s0))),
  (REG_SEQUENCE ACC2048,
    (VBCST_32_vec_broadcast_y eR : $s0), sub_1024_acc_lo,
    (VBCST_32_vec_broadcast_y eR : $s0), sub_1024_acc_hi)>;
def : Pat<(v64i32(bcst_vector_node(v2i32 eL : $s0))),
  (REG_SEQUENCE ACC2048,
    (VBCST_64_vec_broadcast_y eL : $s0), sub_1024_acc_lo,
    (VBCST_64_vec_broadcast_y eL : $s0), sub_1024_acc_hi)>;
def : Pat<(v32i64(bcst_vector_node(v2i32 eL : $s0))),
  (REG_SEQUENCE ACC2048,
    (VBCST_64_vec_broadcast_y eL : $s0), sub_1024_acc_lo,
    (VBCST_64_vec_broadcast_y eL : $s0), sub_1024_acc_hi)>;

// G_AIE_EXTRACT_SUBVECTOR
def extract_subvec_node : SDNode<"AIE4::G_AIE_EXTRACT_SUBVECTOR", SDTypeProfile<1, 2, []>>;
def : GINodeEquiv<G_AIE_EXTRACT_SUBVECTOR , extract_subvec_node>;
// G_AIE_EXTRACT_SUBVECTOR extracts only 32-bit or 64-bit subvector.
class ExtractSubvecPat<AIE4Inst Inst, ValueType DstTy, ValueType SrcTy, 
                       DAGOperand IdxTy> :
  Pat<(DstTy (extract_subvec_node(SrcTy VEC512:$s0), (i32 IdxTy:$idx))), 
      (Inst VEC512:$s0, IdxTy:$idx)>;

class ExtractSubvecPair<AIE4Inst inst, DAGOperand idxTy>{
  AIE4Inst Inst = inst;
  DAGOperand IdxTy = idxTy;
}

defset list<ExtractSubvecPair> ExtrSubvec32Pairs={ 
  def : ExtractSubvecPair<VEXTRACT_32_vec_extract_imm_vaddSign1, c6u>;
  def : ExtractSubvecPair<VEXTRACT_32_vec_extract_r_vaddSign1, eR>;

}

defset list<ExtractSubvecPair> ExtrSubvec64Pairs={ 
  def : ExtractSubvecPair<VEXTRACT_64_vec_extract_imm_vaddSign1, c6u>;
  def : ExtractSubvecPair<VEXTRACT_64_vec_extract_r_vaddSign1, eR>;
}

foreach Pair = ExtrSubvec32Pairs in {
  def : ExtractSubvecPat<Pair.Inst, v4i8, v64i8, Pair.IdxTy>; 
  def : ExtractSubvecPat<Pair.Inst, v2i16, v32i16, Pair.IdxTy>; 
}

foreach Pair = ExtrSubvec64Pairs in {
  def : ExtractSubvecPat<Pair.Inst, v8i8, v64i8, Pair.IdxTy>; 
  def : ExtractSubvecPat<Pair.Inst, v4i16, v32i16, Pair.IdxTy>; 
  def : ExtractSubvecPat<Pair.Inst, v2i32, v16i32, Pair.IdxTy>; 
  def : ExtractSubvecPat<Pair.Inst, v2i32, v8i64, Pair.IdxTy>; 
}

// Combine G_AIE_BROADCAST(G_AIE_EXTRACT_SUBVECTOR) into VEXTBCST
// Note:  Broadcast destination type is the same as subvector source type
class ExtBcstSubvecPat<AIE4Inst Inst, ValueType BcstDstTy, 
                      ValueType SubvecDstTy, DAGOperand IdxTy> :
  Pat<(BcstDstTy (bcst_vector_node
                      (SubvecDstTy(extract_subvec_node(BcstDstTy VEC512:$s0), 
                                                      (i32 IdxTy:$idx))))), 
      (Inst VEC512:$s0, IdxTy:$idx)>;

// Extract scalar instead of a subvector
class ExtBcstScalarPat<SDPatternOperator VextrExt, AIE4Inst Inst, ValueType BcstDstTy, 
                      ValueType ScalarDstTy, DAGOperand IdxTy> :
  Pat<(BcstDstTy (bcst_vector_node
                      (ScalarDstTy(VextrExt(BcstDstTy VEC512:$s0), 
                                           (i32 IdxTy:$idx))))), 
      (Inst VEC512:$s0, IdxTy:$idx)>;

class ExtBcstPair<AIE4Inst inst, DAGOperand idxTy>{
  AIE4Inst Inst = inst;
  DAGOperand IdxTy = idxTy;
}

defset list<ExtBcstPair> ExtBcst8Pairs={ 
  def : ExtBcstPair<VEXTBCST_8_vec_extract_broadcast_imm, c6u>;
  def : ExtBcstPair<VEXTBCST_8_vec_extract_broadcast_r, eR>;

}

defset list<ExtBcstPair> ExtBcst16Pairs={ 
  def : ExtBcstPair<VEXTBCST_16_vec_extract_broadcast_imm, c6u>;
  def : ExtBcstPair<VEXTBCST_16_vec_extract_broadcast_r, eR>;
}

defset list<ExtBcstPair> ExtBcst32Pairs={ 
  def : ExtBcstPair<VEXTBCST_32_vec_extract_broadcast_imm, c6u>;
  def : ExtBcstPair<VEXTBCST_32_vec_extract_broadcast_r, eR>;
}

defset list<ExtBcstPair> ExtBcst64Pairs={ 
  def : ExtBcstPair<VEXTBCST_64_vec_extract_broadcast_imm, c6u>;
  def : ExtBcstPair<VEXTBCST_64_vec_extract_broadcast_r, eR>;
}

foreach  Pair = ExtBcst8Pairs in {
  def : ExtBcstScalarPat<vextract_sext, Pair.Inst, v64i8, i32, Pair.IdxTy>;
  def : ExtBcstScalarPat<vextract_zext, Pair.Inst, v64i8, i32, Pair.IdxTy>;
}

foreach Pair = ExtBcst16Pairs in {
  def : ExtBcstScalarPat<vextract_sext, Pair.Inst, v32i16, i32, Pair.IdxTy>;
  def : ExtBcstScalarPat<vextract_zext,Pair.Inst, v32i16, i32, Pair.IdxTy>;
}

foreach Pair = ExtBcst32Pairs in {
  def : ExtBcstSubvecPat<Pair.Inst, v64i8, v4i8, Pair.IdxTy>;
  def : ExtBcstSubvecPat<Pair.Inst, v32i16, v2i16, Pair.IdxTy>;
  def : ExtBcstScalarPat<vextract_sext, Pair.Inst, v16i32, i32, Pair.IdxTy>;
  def : ExtBcstScalarPat<vextract_zext, Pair.Inst, v16i32, i32, Pair.IdxTy>;
}

foreach  Pair = ExtBcst64Pairs in {
  def : ExtBcstSubvecPat<Pair.Inst, v64i8, v8i8, Pair.IdxTy>;
  def : ExtBcstSubvecPat<Pair.Inst, v32i16, v4i16, Pair.IdxTy>;
  def : ExtBcstSubvecPat<Pair.Inst, v16i32, v2i32, Pair.IdxTy>;
  def : ExtBcstSubvecPat<Pair.Inst, v8i64, v2i32, Pair.IdxTy>;
}

// G_AIE_VECTOR_ICMP
def SDTAIESetCC : SDTypeProfile<1, 3, [        // setcc
  SDTCisInt<0>, SDTCisSameAs<1, 2>, SDTCisVT<3, OtherVT>
]>;

def aie_setcc : SDNode<"AIE4::G_AIE_VECTOR_ICMP", SDTAIESetCC>;
def : GINodeEquiv<G_AIE_VECTOR_ICMP, aie_setcc>;

def aie_seteq  : PatFrag<(ops node:$lhs, node:$rhs),
                     (aie_setcc node:$lhs, node:$rhs, SETEQ)>;
def aie_setgt  : PatFrag<(ops node:$lhs, node:$rhs),
                     (aie_setcc node:$lhs, node:$rhs, SETGT)>;
def aie_setugt  : PatFrag<(ops node:$lhs, node:$rhs),
                     (aie_setcc node:$lhs, node:$rhs, SETUGT)>;
def aie_setge  : PatFrag<(ops node:$lhs, node:$rhs),
                     (aie_setcc node:$lhs, node:$rhs, SETGE)>;
def aie_setuge  : PatFrag<(ops node:$lhs, node:$rhs),
                     (aie_setcc node:$lhs, node:$rhs, SETUGE)>;
def aie_setlt  : PatFrag<(ops node:$lhs, node:$rhs),
                     (aie_setcc node:$lhs, node:$rhs, SETLT)>;
def aie_setult  : PatFrag<(ops node:$lhs, node:$rhs),
                     (aie_setcc node:$lhs, node:$rhs, SETULT)>;
def aie_setle  : PatFrag<(ops node:$lhs, node:$rhs),
                     (aie_setcc node:$lhs, node:$rhs, SETLE)>;
def aie_setule  : PatFrag<(ops node:$lhs, node:$rhs),
                     (aie_setcc node:$lhs, node:$rhs, SETULE)>;
def aie_setne  : PatFrag<(ops node:$lhs, node:$rhs),
                     (aie_setcc node:$lhs, node:$rhs, SETNE)>;

// LT
def : Pat<(v64i1 (aie_setlt (v64i8 VEC512:$rs1), (v64i8 VEC512:$rs2))),
	       (VLT_8_vec_compare_vaddSign1 VEC512:$rs1, VEC512:$rs2)>;
def : Pat<(v32i1 (aie_setlt (v32i16 VEC512:$rs1), (v32i16 VEC512:$rs2))),
	       (VLT_16_vec_compare_vaddSign1 VEC512:$rs1, VEC512:$rs2)>;
def : Pat<(v32i1 (aie_setlt (v16i32 VEC512:$rs1), (v16i32 VEC512:$rs2))),
	       (VLT_32_vec_compare_vaddSign1 VEC512:$rs1, VEC512:$rs2)>;

def : Pat<(v64i1 (aie_setult (v64i8 VEC512:$rs1), (v64i8 VEC512:$rs2))),
	       (VLT_8_vec_compare_vaddSign0 VEC512:$rs1, VEC512:$rs2)>;
def : Pat<(v32i1 (aie_setult (v32i16 VEC512:$rs1), (v32i16 VEC512:$rs2))),
	       (VLT_16_vec_compare_vaddSign0 VEC512:$rs1, VEC512:$rs2)>;
def : Pat<(v32i1 (aie_setult (v16i32 VEC512:$rs1), (v16i32 VEC512:$rs2))),
	       (VLT_32_vec_compare_vaddSign0 VEC512:$rs1, VEC512:$rs2)>;

// LE
def  : Pat<(v64i1 (aie_setle (v64i8 VEC512:$rs1), (v64i8 VEC512:$rs2))),
	       (VGE_8_vec_compare_vaddSign1 VEC512:$rs2, VEC512:$rs1)>;
def  : Pat<(v32i1 (aie_setle (v32i16 VEC512:$rs1), (v32i16 VEC512:$rs2))),
	       (VGE_16_vec_compare_vaddSign1 VEC512:$rs2, VEC512:$rs1)>;
def  : Pat<(v32i1 (aie_setle (v16i32 VEC512:$rs1), (v16i32 VEC512:$rs2))),
	       (VGE_32_vec_compare_vaddSign1 VEC512:$rs2, VEC512:$rs1)>;

def  : Pat<(v64i1 (aie_setule (v64i8 VEC512:$rs1), (v64i8 VEC512:$rs2))),
	       (VGE_8_vec_compare_vaddSign0 VEC512:$rs2, VEC512:$rs1)>;
def  : Pat<(v32i1 (aie_setule (v32i16 VEC512:$rs1), (v32i16 VEC512:$rs2))),
	       (VGE_16_vec_compare_vaddSign0 VEC512:$rs2, VEC512:$rs1)>;
def  : Pat<(v32i1 (aie_setule (v16i32 VEC512:$rs1), (v16i32 VEC512:$rs2))),
	       (VGE_32_vec_compare_vaddSign0 VEC512:$rs2, VEC512:$rs1)>;

// GE
def  : Pat<(v64i1 (aie_setge (v64i8 VEC512:$rs1), (v64i8 VEC512:$rs2))),
	       (VGE_8_vec_compare_vaddSign1 VEC512:$rs1, VEC512:$rs2)>;
def  : Pat<(v32i1 (aie_setge (v32i16 VEC512:$rs1), (v32i16 VEC512:$rs2))),
	       (VGE_16_vec_compare_vaddSign1 VEC512:$rs1, VEC512:$rs2)>;
def  : Pat<(v32i1 (aie_setge (v16i32 VEC512:$rs1), (v16i32 VEC512:$rs2))),
	       (VGE_32_vec_compare_vaddSign1 VEC512:$rs1, VEC512:$rs2)>;

def  : Pat<(v64i1 (aie_setuge (v64i8 VEC512:$rs1), (v64i8 VEC512:$rs2))),
	       (VGE_8_vec_compare_vaddSign0 VEC512:$rs1, VEC512:$rs2)>;
def  : Pat<(v32i1 (aie_setuge (v32i16 VEC512:$rs1), (v32i16 VEC512:$rs2))),
	       (VGE_16_vec_compare_vaddSign0 VEC512:$rs1, VEC512:$rs2)>;
def  : Pat<(v32i1 (aie_setuge (v16i32 VEC512:$rs1), (v16i32 VEC512:$rs2))),
	       (VGE_32_vec_compare_vaddSign0 VEC512:$rs1, VEC512:$rs2)>;

// GT
def  : Pat<(v64i1 (aie_setgt (v64i8 VEC512:$rs1), (v64i8 VEC512:$rs2))),
	       (VLT_8_vec_compare_vaddSign1 VEC512:$rs2, VEC512:$rs1)>;
def  : Pat<(v32i1 (aie_setgt (v32i16 VEC512:$rs1), (v32i16 VEC512:$rs2))),
	       (VLT_16_vec_compare_vaddSign1 VEC512:$rs2, VEC512:$rs1)>;
def  : Pat<(v32i1 (aie_setgt (v16i32 VEC512:$rs1), (v16i32 VEC512:$rs2))),
	       (VLT_32_vec_compare_vaddSign1 VEC512:$rs2, VEC512:$rs1)>;

def  : Pat<(v64i1 (aie_setugt (v64i8 VEC512:$rs1), (v64i8 VEC512:$rs2))),
	       (VLT_8_vec_compare_vaddSign0 VEC512:$rs2, VEC512:$rs1)>;
def  : Pat<(v32i1 (aie_setugt (v32i16 VEC512:$rs1), (v32i16 VEC512:$rs2))),
	       (VLT_16_vec_compare_vaddSign0 VEC512:$rs2, VEC512:$rs1)>;
def  : Pat<(v32i1 (aie_setugt (v16i32 VEC512:$rs1), (v16i32 VEC512:$rs2))),
	       (VLT_32_vec_compare_vaddSign0 VEC512:$rs2, VEC512:$rs1)>;

// EQ
def  : Pat<(v64i1 (aie_seteq (v64i8 VEC512:$rs1), (v64i8 VEC512:$rs2))),
	       (VEQZ_8_vec_eqz (VSUB_8_vec_add VEC512:$rs1, VEC512:$rs2))>;
def  : Pat<(v32i1 (aie_seteq (v32i16 VEC512:$rs1), (v32i16 VEC512:$rs2))),
	       (VEQZ_16_vec_eqz (VSUB_16_vec_add VEC512:$rs1, VEC512:$rs2))>;
def  : Pat<(v32i1 (aie_seteq (v16i32 VEC512:$rs1), (v16i32 VEC512:$rs2))),
	       (VEQZ_32_vec_eqz (VSUB_32_vec_add VEC512:$rs1, VEC512:$rs2))>;

// NE
def  : Pat<(v64i1 (aie_setne (v64i8 VEC512:$rs1), (v64i8 VEC512:$rs2))),
          (REG_SEQUENCE eL,
             (XOR (EXTRACT_SUBREG
                (VEQZ_8_vec_eqz (VSUB_8_vec_add VEC512:$rs1, VEC512:$rs2)), sub_l_even),
                (MOV_RLC_imm11_pseudo (i32 -1))), sub_l_even,
              (XOR (EXTRACT_SUBREG
                (VEQZ_8_vec_eqz (VSUB_8_vec_add VEC512:$rs1, VEC512:$rs2)), sub_l_odd),
                (MOV_RLC_imm11_pseudo (i32 -1))), sub_l_odd)>;

def  : Pat<(v32i1 (aie_setne (v32i16 VEC512:$rs1), (v32i16 VEC512:$rs2))),
	       (XOR (VEQZ_16_vec_eqz (VSUB_16_vec_add VEC512:$rs1, VEC512:$rs2)), (MOV_RLC_imm11_pseudo (i32 -1)))>;
def  : Pat<(v32i1 (aie_setne (v16i32 VEC512:$rs1), (v16i32 VEC512:$rs2))),
	       (XOR (VEQZ_32_vec_eqz (VSUB_32_vec_add VEC512:$rs1, VEC512:$rs2)), (MOV_RLC_imm11_pseudo (i32 -1)))>;

// G_AIE_VSEL
def vsel_node : SDNode<"AIE4::G_AIE_VSEL",
                       SDTypeProfile<1, 3, []>>;
def : GINodeEquiv<G_AIE_VSEL, vsel_node>;

def : Pat<(v64i8(vsel_node (v64i8 VEC512:$src1), (v64i8 VEC512:$src2), (i64 eL:$lsel))), 
  (VSEL_8_vec_add_select VEC512:$src1, VEC512:$src2, eL:$lsel)>;
def : Pat<(v32i16(vsel_node (v32i16 VEC512:$src1), (v32i16 VEC512:$src2), (i32 mRS16m:$rsel))), 
  (VSEL_16_vec_add_select VEC512:$src1, VEC512:$src2, mRS16m:$rsel)>;
def : Pat<(v16i32(vsel_node (v16i32 VEC512:$src1), (v16i32 VEC512:$src2), (i32 mRS16m:$rsel))), 
  (VSEL_32_vec_add_select VEC512:$src1, VEC512:$src2, mRS16m:$rsel)>;

def SDTVSelMinMaxR : SDTypeProfile<2, 4, [
  SDTCisVT<0, v32i32>, SDTCisVT<1, i32>,
  SDTCisSameAs<0, 2>, SDTCisSameAs<0, 3>, SDTCisSameAs<1, 4>, SDTCisVT<5, i32>
]>;
def vselmaxr_node : SDNode<"AIE4::G_AIE_VSELMAXR", SDTVSelMinMaxR>;
def : GINodeEquiv<G_AIE_VSELMAXR, vselmaxr_node>;

def vselmaxr_f_node : SDNode<"AIE4::G_AIE_VSELMAXR_f", SDTVSelMinMaxR>;
def : GINodeEquiv<G_AIE_VSELMAXR_f, vselmaxr_f_node>;

def vselminr_node : SDNode<"AIE4::G_AIE_VSELMINR", SDTVSelMinMaxR>;
def : GINodeEquiv<G_AIE_VSELMINR, vselminr_node>;

def vselminr_f_node : SDNode<"AIE4::G_AIE_VSELMINR_f", SDTVSelMinMaxR>;
def : GINodeEquiv<G_AIE_VSELMINR_f, vselminr_f_node>;

class VSelMinMaxRPat<SDPatternOperator OpNode, AIE4Inst Inst> :
  Pat<(OpNode (v32i32 VEC1024:$src0), (v32i32 VEC1024:$src1),
              (i32 eR:$scalar), (i32 eR:$sel)),
      (Inst VEC1024:$src0, VEC1024:$src1, eR:$scalar, eR:$sel)>;

def : VSelMinMaxRPat<vselmaxr_node, VSELMAXR>;
def : VSelMinMaxRPat<vselmaxr_f_node, VSELMAXR_f>;
def : VSelMinMaxRPat<vselminr_node, VSELMINR>;
def : VSelMinMaxRPat<vselminr_f_node, VSELMINR_f>;

// addr intrinsics 
def : Pat<(int_aie4_load_4x16_lo VEC256:$ptr), (VLDB_4x16_load_4x_pointer_lo VEC256:$ptr)>;
def : Pat<(int_aie4_load_4x16_hi VEC256:$ptr), (VLDB_4x16_load_4x_pointer_hi VEC256:$ptr)>;
def : Pat<(int_aie4_load_4x32_lo VEC256:$ptr), (VLDB_4x32_load_4x_pointer_lo VEC256:$ptr)>;
def : Pat<(int_aie4_load_4x32_hi VEC256:$ptr), (VLDB_4x32_load_4x_pointer_hi VEC256:$ptr)>;
def : Pat<(int_aie4_load_4x64_lo VEC256:$ptr), (VLDB_4x64_load_4x_pointer_lo VEC256:$ptr)>;
def : Pat<(int_aie4_load_4x64_hi VEC256:$ptr), (VLDB_4x64_load_4x_pointer_hi VEC256:$ptr)>;
// fx2flt and flt2fx
def : Pat<(int_aie4_fx2flt eR:$s0, mS2:$m),
          (MOV_alu_mv_alu_fx2flt eR:$s0, mS2:$m)>;
def : Pat<(int_aie4_flt2fx eR:$s0, mS3:$m),
          (MOV_alu_mv_alu_flt2fx eR:$s0, mS3:$m)>;
def : Pat<(int_aie4_exp2 VEC1024:$src), (VEXP2_bf16 VEC1024:$src)>;
def : Pat<(int_aie4_exp2_bf20 VEC1024:$src), (VEXP2_fp32 VEC1024:$src)>;
def : Pat<(int_aie4_tanh VEC1024:$src), (VTANH VEC1024:$src)>;
def : Pat<(int_aie4_inv eR:$src), (INV_nlf_inv eR:$src)>;
def : Pat<(int_aie4_invsqrt eR:$src), (INVSQRT_nlf_invsqrt eR:$src)>;
def : Pat<(int_aie4_sqrtf eR:$src), (SQRT_nlf_sqrt eR:$src)>;

// Scalar fp32 comparisons. These instructions implicitly use crFPOrder, which
// controls IEEE partial order (+0 == -0) vs total order (+0 > -0). G_FCMP
// from LLVM IR always uses IEEE semantics, i.e. crFPOrder = 0, its assumed
// value: if the function writes crFPOrder, selection sets it to 0 around them.
// OGT uses lt_f with swapped operands; OLE uses ge_f with swapped operands
// (AIE4 has no dedicated gt.f / le.f instructions).
def : Pat<(i32 (setoeq f32:$s0, f32:$s1)), (EQ_f eR:$s0, eR:$s1)>;
def : Pat<(i32 (setone f32:$s0, f32:$s1)), (NE_f eR:$s0, eR:$s1)>;
def : Pat<(i32 (setolt f32:$s0, f32:$s1)), (LT_f eR:$s0, eR:$s1)>;
def : Pat<(i32 (setoge f32:$s0, f32:$s1)), (GE_f eR:$s0, eR:$s1)>;
def : Pat<(i32 (setogt f32:$s0, f32:$s1)), (LT_f eR:$s1, eR:$s0)>;
def : Pat<(i32 (setole f32:$s0, f32:$s1)), (GE_f eR:$s1, eR:$s0)>;

// DIVS
def : Pat<(int_aie4_divs mR31_divs:$sd_in, eR:$src0, eR:$src1),
          (DIVS mR31_divs:$sd_in, eR:$src0, eR:$src1)>;

// G_AIE_VSHIFT_RIGHT
def vshift_node : SDNode<"AIE4::G_AIE_VSHIFT_RIGHT",
                          SDTypeProfile<1, 3, [SDTCisVec<0>, SDTCisInt<3>,
                                              SDTCisSameAs<0,1>,
                                              SDTCisSameAs<0,2>]>>;
def : GINodeEquiv<G_AIE_VSHIFT_RIGHT, vshift_node>;


foreach Ty = [v64i8, v32i16, v16i32, v8i64] in {
def : Pat<(Ty (vshift_node VEC512:$src1, VEC512:$src2, (i32 eR:$shift))),
          (VSHIFT VEC512:$src1, VEC512:$src2, eR:$shift)>;
}

// G_AIE_[SZ]EXT_EXTRACT_VECTOR_ELT
defm : Extract_512<i32, v64i8, (i32 eR:$idx), VEXTRACT_8_vec_extract_r_vaddSign0, VEXTRACT_8_vec_extract_r_vaddSign1>;
defm : Extract_512<i32, v32i16, (i32 eR:$idx), VEXTRACT_16_vec_extract_r_vaddSign0, VEXTRACT_16_vec_extract_r_vaddSign1>;
defm : Extract_512<i32, v16i32, (i32 eR:$idx), VEXTRACT_32_vec_extract_r_vaddSign0, VEXTRACT_32_vec_extract_r_vaddSign1>;
defm : Extract_512<i64, v8i64, (i32 eR:$idx), VEXTRACT_64_vec_extract_r_vaddSign0, VEXTRACT_64_vec_extract_r_vaddSign1>;

defm : Extract_512<i32, v64i8, (i32 c6u:$idx), VEXTRACT_8_vec_extract_imm_vaddSign0, VEXTRACT_8_vec_extract_imm_vaddSign1>;
defm : Extract_512<i32, v32i16, (i32 c6u:$idx), VEXTRACT_16_vec_extract_imm_vaddSign0, VEXTRACT_16_vec_extract_imm_vaddSign1>;
defm : Extract_512<i32, v16i32, (i32 c6u:$idx), VEXTRACT_32_vec_extract_imm_vaddSign0, VEXTRACT_32_vec_extract_imm_vaddSign1>;
defm : Extract_512<i64, v8i64, (i32 c6u:$idx), VEXTRACT_64_vec_extract_imm_vaddSign0, VEXTRACT_64_vec_extract_imm_vaddSign1>;

// G_AIE_INSERT_VECTOR_ELT
def : Insert512Pat<v64i8, (i32 eR:$val), (i32 eR:$idx), VINSERT_8_mR29_insert>;
def : Insert512Pat<v32i16, (i32 eR:$val), (i32 eR:$idx), VINSERT_16_mR29_insert>;
def : Insert512Pat<v16i32, (i32 eR:$val), (i32 eR:$idx), VINSERT_32_mR29_insert>;
def : Insert512Pat<v8i64, (i64 eL:$val), (i32 eR:$idx), VINSERT_64_mR29_insert>;

// Special case: insert at index 0
// The instruction does not encode the idx register
class Insert512Imm0Pat<ValueType VecTy, dag Val, dag Idx, Instruction Inst> :
    Pat<(VecTy (vinsert VecTy:$src1, Val, Idx)),
        (Inst VecTy:$src1, Val)>;

def : Insert512Imm0Pat<v64i8, (i32 eR:$idx), (i32 0), VINSERT_8_mIdxImm0>;
def : Insert512Imm0Pat<v32i16, (i32 eR:$idx), (i32 0), VINSERT_16_mIdxImm0>;
def : Insert512Imm0Pat<v16i32, (i32 eR:$idx), (i32 0), VINSERT_32_mIdxImm0>;
def : Insert512Imm0Pat<v8i64, (i64 eL:$idx), (i32 0), VINSERT_64_mIdxImm0>;

// G_AIE_ADD_VECTOR_ELT_HI
def add_elt_hi_node : SDNode<"AIE4::G_AIE_ADD_VECTOR_ELT_HI",
                          SDTypeProfile<1, 2, [SDTCisVec<0>, SDTCisInt<2>,
                                               SDTCisSameAs<0,1>]>>;
def : GINodeEquiv<G_AIE_ADD_VECTOR_ELT_HI, add_elt_hi_node>;

def : Pat<(v64i8 (add_elt_hi_node VEC512:$vec, (i32 eR:$scalar))),
          (VPUSH_hi_8 eR:$scalar, VEC512:$vec)>;
def : Pat<(v32i16 (add_elt_hi_node VEC512:$vec, (i32 eR:$scalar))),
          (VPUSH_hi_16 eR:$scalar, VEC512:$vec)>;
def : Pat<(v16i32 (add_elt_hi_node VEC512:$vec, (i32 eR:$scalar))),
          (VPUSH_hi_32 eR:$scalar, VEC512:$vec)>;
def : Pat<(v8i64 (add_elt_hi_node VEC512:$vec, (i64 eL:$scalar))),
          (VPUSH_hi_64 eL:$scalar, VEC512:$vec)>;

// G_TRUNC

// The G_TRUNC operation can be efficiently implemented using a VSHUFFLE
// instruction. Modes 28, 26, and 24 correspond to the deinterleaved operation
// of 1, 2, and 4 bytes respectively on the concatenated src0 and src1 input
// vectors of the VSHUFFLE instruction.
class Trunc1024Pat<ValueType DstTy, ValueType SrcTy, int Mode> :
  Pat<(DstTy (trunc SrcTy:$s1)),
    (VSHUFFLE_vec_shuffle_x
      (EXTRACT_SUBREG VEC1024:$s1, sub_512_lo),
      (EXTRACT_SUBREG VEC1024:$s1, sub_512_hi),
      (MOV_RLC_imm11_pseudo (i32 Mode)))>;

def : Trunc1024Pat<v16i32, v16i64, 24>;
def : Trunc1024Pat<v32i16, v32i32, 26>;
def : Trunc1024Pat< v64i8, v64i16, 28>;

class Trunc512Pat<ValueType DstTy, ValueType SrcTy, int Mode> :
  Pat<(DstTy (trunc SrcTy:$s1)),
    (EXTRACT_SUBREG
      (VSHUFFLE_vec_shuffle_x VEC512:$s1, VEC512:$s1, (MOV_RLC_imm11_pseudo (i32 Mode))),
      sub_256_lo)>;
def : Trunc512Pat< v8i32,  v8i64, 24>;
def : Trunc512Pat<v16i16, v16i32, 26>;
def : Trunc512Pat< v32i8, v32i16, 28>;


class EventPat<AIE4Inst Inst, dag Imm> :
  Pat<(int_aie4_event Imm), (Inst)>;

def : EventPat<EVENT_event0,  (i32 0)>;
def : EventPat<EVENT_event1,  (i32 1)>;
def : EventPat<EVENT_event2,  (i32 2)>;
def : EventPat<EVENT_event3,  (i32 3)>;
def : EventPat<EVENT_event4,  (i32 4)>;
def : EventPat<EVENT_event5,  (i32 5)>;
def : EventPat<EVENT_WARNING, (i32 6)>;
def : EventPat<EVENT_ERROR,   (i32 7)>;

// staging to matrix register

def : PatInaccessibleMem<(int_aie4_staging_to_matrix_I32768), (VMOV_alu_mv_mv_swapm_mv_z)>;
def : PatInaccessibleMem<(int_aie4_staging_to_matrix_I4_I32768), (VMOV_alu_mv_mv_swapm_mv_i4_z)>;
def : PatInaccessibleMem<(int_aie4_staging_to_matrix_FP32768), (VMOV_alu_mv_mv_swapm_mv_f_z)>;
def : PatInaccessibleMem<(int_aie4_staging_to_matrix_MXINT8), (VMOV_alu_mv_mv_swapm_mv_mxi_z)>;
def : PatInaccessibleMem<(int_aie4_staging_to_matrix_MXFP8), (VMOV_alu_mv_mv_swapm_mv_mxf_z)>;
def : PatInaccessibleMem<(int_aie4_staging_to_matrix_sparse_I38912), (VMOV_alu_mv_mv_swapm_mv_q_z)>;
def : PatInaccessibleMem<(int_aie4_staging_to_matrix_sparse_FP43008), (VMOV_alu_mv_mv_swapm_mv_qf_z)>;
//MX6/sparse MX6 are part of AIE4a instruction set. They have been not merged yet
//def : PatInaccessibleMem<(int_aie4_staging_to_matrix_MX6), ()>;
//def : PatInaccessibleMem<(int_aie4_staging_to_matrix_sparse_MX6_61440), ()>;
def : PatInaccessibleMem<(int_aie4_staging_to_matrix_sparse_6144), (VMOV_alu_mv_mv_swapm_mv_q)>;

// UPS Intrinsic
// Note : Non-constant sign is handled in .cpp
foreach intr = [int_aie4_acc32_v16_I256_ups, int_aie4_acc64_v8_I256_ups] in {
  def : PatInaccessibleMem<(intr VEC256:$src,  eS:$shft, 0x0),
             (VUPS_2x_mv_ups_w2b_upsSign0 VEC256:$src,  eS:$shft)>;
  def : PatInaccessibleMem<(intr VEC256:$src,  eS:$shft, 0x1),
             (VUPS_2x_mv_ups_w2b_upsSign1 VEC256:$src,  eS:$shft)>;
}
foreach intr = [int_aie4_acc32_v32_I256_ups, int_aie4_acc64_v16_I256_ups] in {
  def : PatInaccessibleMem<(intr VEC256:$src,  eS:$shft, 0x0),
             (VUPS_4x_mv_ups_w2c_upsSign0 VEC256:$src,  eS:$shft)>;
  def : PatInaccessibleMem<(intr VEC256:$src,  eS:$shft, 0x1),
             (VUPS_4x_mv_ups_w2c_upsSign1 VEC256:$src,  eS:$shft)>;
}
foreach intr = [int_aie4_acc32_v32_I512_ups, int_aie4_acc64_v16_I512_ups] in {
  def : PatInaccessibleMem<(intr VEC512:$src,  eS:$shft, 0x0),
             (VUPS_2x_mv_ups_x2c_upsSign0 VEC512:$src,  eS:$shft)>;
  def : PatInaccessibleMem<(intr VEC512:$src,  eS:$shft, 0x1),
             (VUPS_2x_mv_ups_x2c_upsSign1 VEC512:$src,  eS:$shft)>;
}
foreach intr = [int_aie4_acc32_v64_I512_ups, int_aie4_acc64_v32_I512_ups] in {
  def : PatInaccessibleMem<(intr VEC512:$src,  eS:$shft, 0x0),
             (VUPS_4x_mv_ups_x2d_mDM_imm_upsSign0 VEC512:$src,  eS:$shft)>;
  def : PatInaccessibleMem<(intr VEC512:$src,  eS:$shft, 0x1),
             (VUPS_4x_mv_ups_x2d_mDM_imm_upsSign1 VEC512:$src,  eS:$shft)>;
}
foreach intr = [int_aie4_acc32_v64_I1024_ups, int_aie4_acc64_v32_I1024_ups] in {
  def : PatInaccessibleMem<(intr VEC1024:$src,  eS:$shft, 0x0),
             (VUPS_2x_mv_ups_y2d_mDM_imm_upsSign0 VEC1024:$src,  eS:$shft)>;
  def : PatInaccessibleMem<(intr VEC1024:$src,  eS:$shft, 0x1),
             (VUPS_2x_mv_ups_y2d_mDM_imm_upsSign1 VEC1024:$src,  eS:$shft)>;
}


// Matrix Multiply Accumulate
// Dense i8
def : PatInaccessibleMem<(int_aie4_I512_ACC2048_mmac ACC2048:$acc, VEC512:$vec, eR:$mode),
                         (MMAC_i_mmac_i_X_Z_mDM_imm ACC2048:$acc, VEC512:$vec, eR:$mode)>;
// Sparse i8
def : PatInaccessibleMem<(int_aie4_I1024_ACC2048_mmac ACC2048:$acc, VEC1024:$vec, eR:$mode),
                         (MMAC_i_mmac_i_Y_QZ_mDM_imm ACC2048:$acc, VEC1024:$vec, eR:$mode)>;
// Dense fp8
def : PatInaccessibleMem<(int_aie4_fp8_I512_ACC2048_mmac ACC2048:$acc, VEC512:$vec, eR:$mode),
                         (MMAC_f_mmac_f_X_Z_mDM_imm ACC2048:$acc, VEC512:$vec, eR:$mode)>;
// Sparse fp8
def : PatInaccessibleMem<(int_aie4_fp8_I1024_ACC2048_mmac ACC2048:$acc, VEC1024:$vec, eR:$mode),
                         (MMAC_f_mmac_f_Y_QZ_mDM_imm ACC2048:$acc, VEC1024:$vec, eR:$mode)>;
// Dense bf16 (AIE4b only)
def : PatInaccessibleMem<(int_aie4_bf16_I512_ACC2048_mmac ACC2048:$acc, VEC512:$vec, eR:$mode),
                         (MMAC_f_mmac_bf_X_Z_mDM_imm ACC2048:$acc, VEC512:$vec, eR:$mode)>;
// MXFP8 (AIE4b only)
// def : PatInaccessibleMem<(int_aie4_MXFP8_528_ACC2048_mmac ACC2048:$acc, mMXF_Xsv:$vec, eR:$mode),
//                          (MMAC_f_mmac_f_EX_GZ_mDM_imm ACC2048:$acc, mMXF_Xsv:$vec, eR:$mode)>;
// MXINT8 (AIE4b only) - combine the two mxi_w operands into mxi_x.
def : PatInaccessibleMem<(int_aie4_MXINT8_576_ACC2048_mmac ACC2048:$acc, mMXI_Wsa:$vec_lo, mMXI_Wsa:$vec_hi, eR:$mode),
                         (MMAC_f_mmac_i_EX_GZ_mDM_imm ACC2048:$acc,
                           (REG_SEQUENCE mMXI_Xsv, mMXI_Wsa:$vec_lo, sub_mxi_x_lo, mMXI_Wsa:$vec_hi, sub_mxi_x_hi),
                           eR:$mode)>;
// Sparse MX6b (AIE4a only)
// def : PatInaccessibleMem<(int_aie4_MX1536_ACC2048_mmac ACC2048:$acc, VEC1536:$vec, eR:$mode),
//                          (MMAC_f_mmac_i_MX6X_MX6Z_mDM_imm ACC2048:$acc, VEC1536:$vec, eR:$mode)>;
// Dense MX6b (AIE4a only)
// def : PatInaccessibleMem<(int_aie4_MX768_ACC2048_mmac ACC2048:$acc, VEC768:$vec, eR:$mode),
//                          (MMAC_f_mmac_i_MX6X_MX6Z_mDM_imm ACC2048:$acc, VEC768:$vec, eR:$mode)>;
def : PatInaccessibleMem<(int_aie4_expand_f8x8_8x8 VEC512:$vec),
                         (VMOV_8x8_mv_exp_x2fz VEC512:$vec)>;
def : PatInaccessibleMem<(int_aie4_expand_i8x8_8x8 VEC512:$vec),
                         (VMOV_8x8_mv_exp_x2iz VEC512:$vec)>;
def : PatInaccessibleMem<(int_aie4_expand_fconvo_ph0 VEC1024:$vec),
                         (VMOV_convo_mv_exp_y2fz VEC1024:$vec)>;
def : PatInaccessibleMem<(int_aie4_expand_fconvo_ph1 VEC512:$vec),
                         (VMOV_convo_mv_exp_x2fz_bis VEC512:$vec)>;
def : PatInaccessibleMem<(int_aie4_expand_iconvo_ph0 VEC1024:$vec),
                         (VMOV_convo_mv_exp_y2iz VEC1024:$vec)>;
def : PatInaccessibleMem<(int_aie4_expand_iconvo_ph1 VEC512:$vec),
                         (VMOV_convo_mv_exp_x2iz_bis VEC512:$vec)>;
def : PatInaccessibleMem<(int_aie4_fp8_I1024_ACC2048_mac_c ACC2048:$acc, VEC1024:$vec, eR:$mode),
                          (MMAC_f_mmac_f_Y_QZ_mDM_imm ACC2048:$acc, VEC1024:$vec, eR:$mode)>;
def : PatInaccessibleMem<(int_aie4_I1024_ACC2048_mac_c ACC2048:$acc, VEC1024:$vec, eR:$mode),
                          (MMAC_i_mmac_i_Y_QZ_mDM_imm ACC2048:$acc, VEC1024:$vec, eR:$mode)>;

// VSHUFFLE
def shuffle_vector_node : SDNode<"AIE4::G_AIE_SHUFFLE_VECTOR",
                          SDTypeProfile<1, 3, [SDTCisVec<0>, SDTCisInt<3>,
                                              SDTCisSameAs<0,1>,
                                              SDTCisSameAs<0,2>]>>;
def : GINodeEquiv<G_AIE_SHUFFLE_VECTOR, shuffle_vector_node>;


foreach Ty = [v64i8, v32i16, v16i32, v8i64] in {
def : Pat<(Ty (shuffle_vector_node VEC512:$src1, VEC512:$src2, (i32 eR:$mod))),
          (VSHUFFLE_vec_shuffle_x VEC512:$src1, VEC512:$src2, eR:$mod)>;
}

// stream mem
def : PatInaccessibleMem<(int_aie4_get_ss eR:$idx), (VMOV_mv_ss2y_pseudo (COPY_TO_REGCLASS eR:$idx, eP))>;
def : PatInaccessibleMem<(int_aie4_get_ss c11s:$idx), (VMOV_mv_ss2y_pseudo (MOV_PD_imm11_pseudo c11s:$idx))>;
def : PatInaccessibleMem<(int_aie4_get_ss_weight eR:$idx), (VMOV_mv_ss2y_pseudo (COPY_TO_REGCLASS eR:$idx, eP))>;
def : PatInaccessibleMem<(int_aie4_get_ss_weight c11s:$idx), (VMOV_mv_ss2y_pseudo (MOV_PD_imm11_pseudo c11s:$idx))>;
def : PatInaccessibleMem<(int_aie4_get_ss_activation eR:$idx), (VMOV_mv_ss2y_pseudo (COPY_TO_REGCLASS eR:$idx, eP))>;
def : PatInaccessibleMem<(int_aie4_get_ss_activation c11s:$idx), (VMOV_mv_ss2y_pseudo (MOV_PD_imm11_pseudo c11s:$idx))>;
def : PatInaccessibleMem<(int_aie4_getl_wss eR:$idx), (VMOVX_mv_wssm2v (COPY_TO_REGCLASS eR:$idx, eP))>;
def : PatInaccessibleMem<(int_aie4_getl_wss c11s:$idx), (VMOVX_mv_wssm2v (MOV_PD_imm11_pseudo c11s:$idx))>;

// Combine broadcast + shift into VPUSH_hi_64
// Match vshift with no pre-alignment (0x0) and 8-byte shift (0x8 = 64 bits)
// This is equivalent to pushing a 64-bit value into the high part of the vector
def : Pat<(int_aie4_vshift_I512_I512 (v16i32 VEC512:$s0), (v16i32 (bcst_vector_node(v2i32 eL : $s1))), 0x0, 0x8),
           (VPUSH_hi_64 eL:$s1, VEC512:$s0)>;

// VSHIFT Intrinsic (shift/shiftx/shift_bytes)
def : Pat<(int_aie4_vshift_I512_I512 VEC512:$s1, VEC512:$s2, 0x0, eR:$shift),
           (VSHIFT VEC512:$s1, VEC512:$s2, eR:$shift)>;
def : Pat<(int_aie4_vshift_bf512_bf512 VEC512:$s1, VEC512:$s2, 0x0, eR:$shift),
           (VSHIFT VEC512:$s1, VEC512:$s2, eR:$shift)>;
def : Pat<(int_aie4_vshift_I512_I512 VEC512:$s1, VEC512:$s2, mSs:$pre, eR:$shift),
           (VSHIFT_ALIGN VEC512:$s1, mSs:$pre, VEC512:$s2, eR:$shift)>;
def : Pat<(int_aie4_vshift_bf512_bf512 VEC512:$s1, VEC512:$s2, mSs:$pre, eR:$shift),
           (VSHIFT_ALIGN VEC512:$s1, mSs:$pre, VEC512:$s2, eR:$shift)>;

// VINSERT
def : Pat<(int_aie4_vinsert32_bf512 VEC512:$s1, mR29_insert:$idx, eR:$s0),
           (VINSERT_32_mR29_insert VEC512:$s1, mR29_insert:$idx, eR:$s0)>;
def : Pat<(int_aie4_vinsert64_bf512 VEC512:$s1, mR29_insert:$idx, eL:$s0),
           (VINSERT_64_mR29_insert VEC512:$s1, mR29_insert:$idx, eL:$s0)>;
def : Pat<(int_aie4_vinsert32_bf512 VEC512:$s1, 0x0, eR:$s0),
           (VINSERT_32_mIdxImm0 VEC512:$s1, eR:$s0)>;
def : Pat<(int_aie4_vinsert64_bf512 VEC512:$s1, 0x0, eL:$s0),
           (VINSERT_64_mIdxImm0 VEC512:$s1, eL:$s0)>;

// VEXTBCSTSHFL
// 16 bit
def : Pat<(int_aie4_vshuffle
              (v16i32 (bitconvert (v32bf16 (bcst_vector_node
                  (i32 (vextract_sext (v32i16 VEC512:$s0), (i32 eR:$idx))))))),
              undef, mR29_insert:$mod),
           (VEXTBCSTSHFL_16 VEC512:$s0, eR:$idx, mR29_insert:$mod)>;
//32 bit
def : Pat<(int_aie4_vshuffle
              (v16i32 (bitconvert (v32bf16 (int_aie4_vbroadcast32_bf512
                (v2bf16 (bitconvert (i32 (vextract_sext (v16i32 VEC512:$s0), (i32 eR:$idx))))))))),
              undef, mR29_insert:$mod),
           (VEXTBCSTSHFL_32 VEC512:$s0, eR:$idx, mR29_insert:$mod)>;
// 64 bit
def : Pat<(int_aie4_vshuffle
              (v16i32 (bitconvert (v32bf16 (int_aie4_vbroadcast64_bf512
                (v4bf16 (bitconvert (v2i32 (extract_subvec_node (v16i32 VEC512:$s0), (i32 eR:$idx))))))))),
              undef, mR29_insert:$mod),
           (VEXTBCSTSHFL_64 VEC512:$s0, eR:$idx, mR29_insert:$mod)>;
// 128 bit
def : Pat<(int_aie4_vshuffle
              (v16i32(int_aie4_vextract_broadcast128_I512 (v16i32 VEC512:$s0), (i32 eR:$idx))),
              undef, mR29_insert:$mod),
           (VEXTBCSTSHFL_128 VEC512:$s0, eR:$idx, mR29_insert:$mod)>;

// VBCST
def : Pat<(int_aie4_vbroadcast32_bf512 eR:$s0), (VBCST_32_vec_broadcast_x eR:$s0)>;
def : Pat<(int_aie4_vbroadcast64_bf512 eL:$s0), (VBCST_64_vec_broadcast_x eL:$s0)>;
def : Pat<(int_aie4_vbroadcast32_bf1024 eR:$s0), (VBCST_32_vec_broadcast_y eR:$s0)>;
def : Pat<(int_aie4_vbroadcast64_bf1024 eL:$s0), (VBCST_64_vec_broadcast_y eL:$s0)>;

// VEXTBCST
def : Pat<(int_aie4_vextract_broadcast128_I512 VEC512:$src, eR:$idx),
           (VEXTBCST_128_vec_extract_broadcast_r  VEC512:$src, eR:$idx)>;
def : Pat<(int_aie4_vextract_broadcast128_I512 VEC512:$src, c6u:$idx),
           (VEXTBCST_128_vec_extract_broadcast_imm  VEC512:$src, c6u:$idx)>;

// VBCSTSHFL
def : Pat<(int_aie4_vbcst_shuffle8 eR:$s0, mR29_insert:$idx),
           (VBCSTSHFL_8 eR:$s0, mR29_insert:$idx)>;
def : Pat<(int_aie4_vbcst_shuffle16 eR:$s0, mR29_insert:$idx),
           (VBCSTSHFL_16 eR:$s0, mR29_insert:$idx)>;
def : Pat<(int_aie4_vbcst_shuffle32 eR:$s0, mR29_insert:$idx),
           (VBCSTSHFL_32 eR:$s0, mR29_insert:$idx)>;
def : Pat<(int_aie4_vbcst_shuffle64 eL:$s0, mR29_insert:$idx),
           (VBCSTSHFL_64 eL:$s0, mR29_insert:$idx)>;

// VSHUFFLE
def : Pat<(int_aie4_vshuffle VEC512:$s1, VEC512:$s2, eR:$mod),
          (VSHUFFLE_vec_shuffle_x VEC512:$s1, VEC512:$s2, eR:$mod)>;

// Vector Min/Max/Add/AbsMin/AbsMax Reduce
class PatAbsMinMaxAddReduceZero<ClangBuiltin Opcode, AIE4Inst Inst> :
      Pat<(Opcode VEC1024:$src, 0x0), (Inst VEC1024:$src)>;
class PatAbsMinMaxAddReduce<ClangBuiltin Opcode, AIE4Inst Inst> :
      Pat<(Opcode VEC1024:$src), (Inst VEC1024:$src)>;
class PatAbsMinMaxAddReduceScalar<ClangBuiltin Opcode, AIE4Inst Inst> :
      Pat<(Opcode VEC1024:$src, mRm:$scalar), (Inst VEC1024:$src, mRm:$scalar)>;

// VMINR
def : PatAbsMinMaxAddReduceZero<int_aie4_min_reduce_I1024, VMINR_max_reduce>;
def : PatAbsMinMaxAddReduceScalar<int_aie4_min_reduce_I1024, VMINR_max_reduce_scalar>;
def : PatAbsMinMaxAddReduce<int_aie4_min_reduce_FP1024, VMINR_f_max_reduce>;
def : PatAbsMinMaxAddReduceScalar<int_aie4_min_reduce_FP1024_scl, VMINR_f_max_reduce_scalar>;

// VMAXR
def : PatAbsMinMaxAddReduceZero<int_aie4_max_reduce_I1024, VMAXR_max_reduce>;
def : PatAbsMinMaxAddReduceScalar<int_aie4_max_reduce_I1024, VMAXR_max_reduce_scalar>;
def : PatAbsMinMaxAddReduce<int_aie4_max_reduce_FP1024, VMAXR_f_max_reduce>;
def : PatAbsMinMaxAddReduceScalar<int_aie4_max_reduce_FP1024_scl, VMAXR_f_max_reduce_scalar>;

// VADDR
def : PatAbsMinMaxAddReduceZero<int_aie4_add_reduce_I1024, VADDR_add_red_int>;
def : PatAbsMinMaxAddReduceScalar<int_aie4_add_reduce_I1024, VADDR_add_red_scalar_int>;
def : PatAbsMinMaxAddReduce<int_aie4_add_reduce_FP1024, VADDR_f_add_red_fp32>;
def : PatAbsMinMaxAddReduceScalar<int_aie4_add_reduce_FP1024_scl, VADDR_f_add_red_scalar_fp32>;

// VABSMINR
def : PatAbsMinMaxAddReduceZero<int_aie4_abs_min_reduce_I1024, VABSMINR_max_reduce>;
def : PatAbsMinMaxAddReduceScalar<int_aie4_abs_min_reduce_I1024, VABSMINR_max_reduce_scalar>;
def : PatAbsMinMaxAddReduce<int_aie4_abs_min_reduce_FP1024, VABSMINR_f_max_reduce>;
def : PatAbsMinMaxAddReduceScalar<int_aie4_abs_min_reduce_FP1024_scl, VABSMINR_f_max_reduce_scalar>;

// VABSMAXR
def : PatAbsMinMaxAddReduceZero<int_aie4_abs_max_reduce_I1024, VABSMAXR_max_reduce>;
def : PatAbsMinMaxAddReduceScalar<int_aie4_abs_max_reduce_I1024, VABSMAXR_max_reduce_scalar>;
def : PatAbsMinMaxAddReduce<int_aie4_abs_max_reduce_FP1024, VABSMAXR_f_max_reduce>;
def : PatAbsMinMaxAddReduceScalar<int_aie4_abs_max_reduce_FP1024_scl, VABSMAXR_f_max_reduce_scalar>;

// VARGMIN
def : PatAbsMinMaxAddReduce<int_aie4_arg_min_I1024, VARGMIN>;
def : PatAbsMinMaxAddReduce<int_aie4_arg_min_FP1024, VARGMIN_f>;

// VARGMAX
def : PatAbsMinMaxAddReduce<int_aie4_arg_max_I1024, VARGMAX>;
def : PatAbsMinMaxAddReduce<int_aie4_arg_max_FP1024, VARGMAX_f>;

// We use VEC1024 for bf16 fadd/fsub operations (via custom legalization)
// These patterns match the legalized <32 x s32> vector operations
def : Pat<(v32f32 (fadd v32f32:$vec1, v32f32:$vec2)),
          (VADD_f_vadd_f32_Y_Y VEC1024:$vec1, VEC1024:$vec2, (MOV_RLC_imm11_pseudo (i32 0)))>;
def : Pat<(v32f32 (fsub v32f32:$vec1, v32f32:$vec2)),
          (VSUB_f_vsub_f32_Y_Y VEC1024:$vec1, VEC1024:$vec2, (MOV_RLC_imm11_pseudo (i32 0)))>;
