//===- IntrinsicsAIE4.td - Defines AIE4 intrinsics ------*- tablegen -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2025-2026 Advanced Micro Devices, Inc. or its affiliates
//===----------------------------------------------------------------------===//
//
// This file defines all of the AIE4-specific intrinsics.
//
//===----------------------------------------------------------------------===//

//aie4
let TargetPrefix = "aie4" in {

//===----------------------------------------------------------------------===//
// non-linear float
class AIE4NLFVec : DefaultAttrsIntrinsic<[llvm_v32bf16_ty], [llvm_v32f32_ty],
      [IntrNoMem]>;
class AIE4NLFVecAcc : DefaultAttrsIntrinsic<[llvm_v32f32_ty], [llvm_v32f32_ty],
      [IntrNoMem]>;

// Get Core ID
def int_aie4_get_coreid : ClangBuiltin<"__builtin_aie4_get_coreid">, AIE2PGetCoreID;

// CLB
def int_aie4_clb : ClangBuiltin<"__builtin_aie4_clb">, AIE2PCLB;

//Locks
def int_aie4_event : ClangBuiltin<"__builtin_aie4_event">, AIE2PEventIntrinsic;
def int_aie4_acquire :
     ClangBuiltin<"__builtin_aie4_acquire">, AIE2PLockIntr;
def int_aie4_acquire_cond :
     ClangBuiltin<"__builtin_aie4_acquire_cond">, AIE2PLockCondIntr;
def int_aie4_release :
     ClangBuiltin<"__builtin_aie4_release">, AIE2PLockIntr;
def int_aie4_release_cond :
     ClangBuiltin<"__builtin_aie4_release_cond">, AIE2PLockCondIntr;
def int_aie4_acquire_ptr :
     ClangBuiltin<"__builtin_aie4_acquire_ptr">, AIE2PLockPtrIntr;
def int_aie4_acquire_cond_ptr :
     ClangBuiltin<"__builtin_aie4_acquire_cond_ptr">, AIE2PLockCondPtrIntr;
def int_aie4_release_ptr :
     ClangBuiltin<"__builtin_aie4_release_ptr">, AIE2PLockPtrIntr;
def int_aie4_release_cond_ptr :
     ClangBuiltin<"__builtin_aie4_release_cond_ptr">, AIE2PLockCondPtrIntr;
def int_aie4_done :
    ClangBuiltin<"__builtin_aie4_done">, AIE2PDoneIntr;

// Scheduling barrier
def int_aie4_sched_barrier : ClangBuiltin<"__builtin_aie4_sched_barrier">, AIE2PSchedBarrier;

// Delayed scalar moves (ISA mov.d1 .. mov.d6); bits unchanged, result visible per pipeline delay.
class AIE4Delay : DefaultAttrsIntrinsic<[llvm_i32_ty], [llvm_i32_ty], [IntrNoMem]>;
def int_aie4_delay1 : ClangBuiltin<"__builtin_aie4_delay1">, AIE4Delay;
def int_aie4_delay2 : ClangBuiltin<"__builtin_aie4_delay2">, AIE4Delay;
def int_aie4_delay3 : ClangBuiltin<"__builtin_aie4_delay3">, AIE4Delay;
def int_aie4_delay4 : ClangBuiltin<"__builtin_aie4_delay4">, AIE4Delay;
def int_aie4_delay5 : ClangBuiltin<"__builtin_aie4_delay5">, AIE4Delay;
def int_aie4_delay6 : ClangBuiltin<"__builtin_aie4_delay6">, AIE4Delay;

class AIE4DelayPtr : DefaultAttrsIntrinsic<[llvm_ptr_ty], [llvm_ptr_ty], [IntrNoMem]>;
def int_aie4_ptr_delay1 : ClangBuiltin<"__builtin_aie4_ptr_delay1">, AIE4DelayPtr;
def int_aie4_ptr_delay2 : ClangBuiltin<"__builtin_aie4_ptr_delay2">, AIE4DelayPtr;
def int_aie4_ptr_delay3 : ClangBuiltin<"__builtin_aie4_ptr_delay3">, AIE4DelayPtr;
def int_aie4_ptr_delay4 : ClangBuiltin<"__builtin_aie4_ptr_delay4">, AIE4DelayPtr;
def int_aie4_ptr_delay5 : ClangBuiltin<"__builtin_aie4_ptr_delay5">, AIE4DelayPtr;
def int_aie4_ptr_delay6 : ClangBuiltin<"__builtin_aie4_ptr_delay6">, AIE4DelayPtr;

// flt2fix and fix2flt
def int_aie4_fx2flt : ClangBuiltin<"__builtin_aie4_fx2flt">, AIE2PFX2FLT;
def int_aie4_flt2fx : ClangBuiltin<"__builtin_aie4_flt2fx">, AIE2PFLT2FX;
def int_aie4_inv : ClangBuiltin<"__builtin_aie4_inv">, AIE2PNLF;
def int_aie4_invsqrt : ClangBuiltin<"__builtin_aie4_invsqrt">, AIE2PNLF;
def int_aie4_sqrtf : ClangBuiltin<"__builtin_aie4_sqrtf">, AIE2PNLF;
def int_aie4_exp2 : ClangBuiltin<"__builtin_aie4_exp2">, AIE4NLFVec;
def int_aie4_exp2_bf20 : ClangBuiltin<"__builtin_aie4_exp2_bf20">, AIE4NLFVecAcc;
def int_aie4_tanh : ClangBuiltin<"__builtin_aie4_tanh">, AIE4NLFVec;

// DIVS
def int_aie4_divs : AIE2PDIVS;

// Read/Write for Tile Memory Map
def int_aie4_read_tm : ClangBuiltin<"__builtin_aie4_read_tm">, AIE2PReadTM;
def int_aie4_write_tm : ClangBuiltin<"__builtin_aie4_write_tm">, AIE2PWriteTM;

// Mode Settings
// Set Control Registers
def int_aie4_set_ctrl_reg : ClangBuiltin<"__builtin_aie4_set_ctrl_reg">, AIE2PSetCtrlReg;
// Get Control Registers
def int_aie4_get_ctrl_reg : ClangBuiltin<"__builtin_aie4_get_ctrl_reg">, AIE2PGetCtrlReg;

// Set Status Registers
def int_aie4_set_status_reg : ClangBuiltin<"__builtin_aie4_set_status_reg">, AIE2PSetStatusReg;
// Get Status Registers
def int_aie4_get_status_reg : ClangBuiltin<"__builtin_aie4_get_status_reg">, AIE2PGetStatusReg;

// UPS
class AIE4Acc32V64I1024I  : DefaultAttrsIntrinsic<[llvm_v64i32_ty],
                              [llvm_v64i16_ty, llvm_i32_ty, llvm_i32_ty],
                              [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4Acc64V32I1024I  : DefaultAttrsIntrinsic<[llvm_v32i64_ty],
                              [llvm_v32i32_ty, llvm_i32_ty, llvm_i32_ty],
                              [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4V32BfToV32AccFloat : DefaultAttrsIntrinsic<[llvm_v32f32_ty], [llvm_v32bf16_ty], [IntrNoMem]>;
class AIE4V64BfToV64AccFloat : DefaultAttrsIntrinsic<[llvm_v64f32_ty], [llvm_v64bf16_ty], [IntrNoMem]>;
class AIE4V32Float16ToV32AccFloat : DefaultAttrsIntrinsic<[llvm_v32f32_ty], [llvm_v32f16_ty], [IntrNoMem]>;
class AIE4V64Float16ToV64AccFloat : DefaultAttrsIntrinsic<[llvm_v64f32_ty], [llvm_v64f16_ty], [IntrNoMem]>;
class AIE4V16FloatToV32AccFloat : DefaultAttrsIntrinsic<[llvm_v32f32_ty], [llvm_v16f32_ty], [IntrNoMem]>;
class AIE4V128Float4ToV128Float8 : DefaultAttrsIntrinsic<[llvm_v128i8_ty], [llvm_v64i8_ty], [IntrNoMem]>;

def int_aie4_acc32_v16_I256_ups : ClangBuiltin<"__builtin_aie4_acc32_v16_I256_ups">,  AIE2PAcc32V16I256I;
def int_aie4_acc32_v32_I256_ups : ClangBuiltin<"__builtin_aie4_acc32_v32_I256_ups">,  AIE2PAcc32V32I256I;
def int_aie4_acc32_v32_I512_ups : ClangBuiltin<"__builtin_aie4_acc32_v32_I512_ups">,  AIE2PAcc32V32I512I;
def int_aie4_acc64_v16_I256_ups : ClangBuiltin<"__builtin_aie4_acc64_v16_I256_ups">,  AIE2PAcc64V16I256I;
def int_aie4_acc64_v16_I512_ups : ClangBuiltin<"__builtin_aie4_acc64_v16_I512_ups">,  AIE2PAcc64V16I512I;
def int_aie4_acc64_v8_I256_ups  : ClangBuiltin<"__builtin_aie4_acc64_v8_I256_ups">,   AIE2PAcc64V8I256I;
def int_aie4_acc32_v64_I512_ups : ClangBuiltin<"__builtin_aie4_acc32_v64_I512_ups">,  AIE2PAcc32V64I512I;
def int_aie4_acc64_v32_I512_ups : ClangBuiltin<"__builtin_aie4_acc64_v32_I512_ups">,  AIE2PAcc64V32I512I;
def int_aie4_acc32_v64_I1024_ups : ClangBuiltin<"__builtin_aie4_acc32_v64_I1024_ups">,  AIE4Acc32V64I1024I;
def int_aie4_acc64_v32_I1024_ups : ClangBuiltin<"__builtin_aie4_acc64_v32_I1024_ups">,  AIE4Acc64V32I1024I;
def int_aie4_v32bf16_to_v32accfloat : ClangBuiltin<"__builtin_aie4_v32bf16_to_v32accfloat">, AIE4V32BfToV32AccFloat;
def int_aie4_v64bf16_to_v64accfloat : ClangBuiltin<"__builtin_aie4_v64bf16_to_v64accfloat">, AIE4V64BfToV64AccFloat;
def int_aie4_v32float16_to_v32accfloat : ClangBuiltin<"__builtin_aie4_v32float16_to_v32accfloat">, AIE4V32Float16ToV32AccFloat;
def int_aie4_v64float16_to_v64accfloat : ClangBuiltin<"__builtin_aie4_v64float16_to_v64accfloat">, AIE4V64Float16ToV64AccFloat;
def int_aie4_v16float_to_v32accfloat : ClangBuiltin<"__builtin_aie4_v16float_to_v32accfloat">, AIE4V16FloatToV32AccFloat;
def int_aie4_v128float4_to_v128float8 : ClangBuiltin<"__builtin_aie4_v128float4_to_v128float8">, AIE4V128Float4ToV128Float8;

// VBCST.X
class AIE4VBCST32bf1024
     : DefaultAttrsIntrinsic<[llvm_v64bf16_ty], [llvm_v2bf16_ty], [IntrNoMem]>;
class AIE4VBCST64bf1024
     : Intrinsic<[llvm_v64bf16_ty], [llvm_v4bf16_ty], [IntrNoMem]>;
// VSHUFFLE - uses _BitInt types for MX types
// v64mxint8 is 2x i288, shuffle takes 2x(2xi288) inputs + mode, returns 1x(2xi288) result
class AIE4VShuffleMXINT576
      : DefaultAttrsIntrinsic<[llvm_i288_ty, llvm_i288_ty],
      [llvm_i288_ty, llvm_i288_ty, llvm_i288_ty, llvm_i288_ty, llvm_i32_ty], [IntrNoMem]>;



// Insert magnitude into v64mxint8 (288-bit blocks): takes 512-bit magnitude (as v16i32), 2x288-bit mx -> 2x288-bit result
class AIE4InsertMagnitudeV64MXInt8
      : DefaultAttrsIntrinsic<[llvm_i288_ty, llvm_i288_ty],
      [llvm_v16i32_ty, llvm_i288_ty, llvm_i288_ty], [IntrNoMem]>;

def int_aie4_insert_magnitude_v64mxint8 : AIE4InsertMagnitudeV64MXInt8;

// Insert magnitude into v128mxint8 (288-bit blocks): takes 1024-bit magnitude (as v32i32), 4x288-bit mx -> 4x288-bit result
class AIE4InsertMagnitudeV128MXInt8
      : DefaultAttrsIntrinsic<[llvm_i288_ty, llvm_i288_ty, llvm_i288_ty, llvm_i288_ty],
      [llvm_v32i32_ty, llvm_i288_ty, llvm_i288_ty, llvm_i288_ty, llvm_i288_ty], [IntrNoMem]>;

def int_aie4_insert_magnitude_v128mxint8 : AIE4InsertMagnitudeV128MXInt8;

// Insert magnitude into v64mxfp (264-bit blocks): takes 512-bit magnitude (as v16i32), 2x264-bit mx -> 2x264-bit result
class AIE4InsertMagnitudeV64MXFP
      : DefaultAttrsIntrinsic<[llvm_i264_ty, llvm_i264_ty],
      [llvm_v16i32_ty, llvm_i264_ty, llvm_i264_ty], [IntrNoMem]>;

def int_aie4_insert_magnitude_v64mxfp8 : AIE4InsertMagnitudeV64MXFP;
def int_aie4_insert_magnitude_v64mxfp6 : AIE4InsertMagnitudeV64MXFP;
def int_aie4_insert_magnitude_v64mxfp4 : AIE4InsertMagnitudeV64MXFP;

// Insert magnitude into v128mxfp (264-bit blocks): takes 1024-bit magnitude (as v32i32), 4x264-bit mx -> 4x264-bit result
class AIE4InsertMagnitudeV128MXFP
      : DefaultAttrsIntrinsic<[llvm_i264_ty, llvm_i264_ty, llvm_i264_ty, llvm_i264_ty],
      [llvm_v32i32_ty, llvm_i264_ty, llvm_i264_ty, llvm_i264_ty, llvm_i264_ty], [IntrNoMem]>;

def int_aie4_insert_magnitude_v128mxfp8 : AIE4InsertMagnitudeV128MXFP;
def int_aie4_insert_magnitude_v128mxfp6 : AIE4InsertMagnitudeV128MXFP;
def int_aie4_insert_magnitude_v128mxfp4 : AIE4InsertMagnitudeV128MXFP;

// Insert exponent into v64mxint8: takes exponent (as v2i32 for 64-bit), 2x288-bit mx -> 2x288-bit result
class AIE4InsertExponentV64MXInt8
      : DefaultAttrsIntrinsic<[llvm_i288_ty, llvm_i288_ty],
      [llvm_v2i32_ty, llvm_i288_ty, llvm_i288_ty], [IntrNoMem]>;

def int_aie4_insert_exponent_v64mxint8 : AIE4InsertExponentV64MXInt8;

// Insert exponent into v64mxfp: takes exponent (as i16 for 2 bytes), 2x264-bit mx -> 2x264-bit result
class AIE4InsertExponentV64MXFP
      : DefaultAttrsIntrinsic<[llvm_i264_ty, llvm_i264_ty],
      [llvm_i16_ty, llvm_i264_ty, llvm_i264_ty], [IntrNoMem]>;

def int_aie4_insert_exponent_v64mxfp8 : AIE4InsertExponentV64MXFP;
def int_aie4_insert_exponent_v64mxfp6 : AIE4InsertExponentV64MXFP;
def int_aie4_insert_exponent_v64mxfp4 : AIE4InsertExponentV64MXFP;

// Insert exponent into v128mxfp: takes exponent (as i32 for 4 bytes), 4x264-bit mx -> 4x264-bit result
class AIE4InsertExponentV128MXFP
      : DefaultAttrsIntrinsic<[llvm_i264_ty, llvm_i264_ty, llvm_i264_ty, llvm_i264_ty],
      [llvm_i32_ty, llvm_i264_ty, llvm_i264_ty, llvm_i264_ty, llvm_i264_ty], [IntrNoMem]>;

def int_aie4_insert_exponent_v128mxfp8 : AIE4InsertExponentV128MXFP;
def int_aie4_insert_exponent_v128mxfp6 : AIE4InsertExponentV128MXFP;
def int_aie4_insert_exponent_v128mxfp4 : AIE4InsertExponentV128MXFP;

// v64mxfp8 is 2x i264, shuffle takes 2x(2xi264) inputs + mode, returns 1x(2xi264) result
class AIE4VShuffleMXFP528
      : DefaultAttrsIntrinsic<[llvm_i264_ty, llvm_i264_ty],
      [llvm_i264_ty, llvm_i264_ty, llvm_i264_ty, llvm_i264_ty, llvm_i32_ty], [IntrNoMem]>;
class AIE4VShuffleMX768
      : DefaultAttrsIntrinsic<[llvm_v8i32_ty, llvm_v8i32_ty, llvm_v2i32_ty, llvm_v2i32_ty, llvm_i32_ty, llvm_i32_ty, llvm_i32_ty, llvm_i32_ty], 
      [llvm_v8i32_ty, llvm_v8i32_ty, llvm_v2i32_ty, llvm_v2i32_ty, llvm_i32_ty, llvm_i32_ty, llvm_i32_ty, llvm_i32_ty, 
      llvm_v8i32_ty, llvm_v8i32_ty, llvm_v2i32_ty, llvm_v2i32_ty, llvm_i32_ty, llvm_i32_ty, llvm_i32_ty, llvm_i32_ty, llvm_i32_ty], [IntrNoMem]>;

//scl2vec::shift-shiftx-shift_bytes
def int_aie4_vshift_I512_I512 : ClangBuiltin<"__builtin_aie4_vshift_I512_I512">, AIE2PVShift_I512_I512;
def int_aie4_vshift_bf512_bf512 : ClangBuiltin<"__builtin_aie4_vshift_bf512_bf512">, AIE2PVShift_bf512_bf512;
//scl2vec::insert
def int_aie4_vinsert32_bf512 : ClangBuiltin<"__builtin_aie4_vinsert_bf32_bf512">, AIE2PVInsert32_bf512;
def int_aie4_vinsert64_bf512 : ClangBuiltin<"__builtin_aie4_vinsert_bf64_bf512">, AIE2PVInsert64_bf512;

//scl2vec::broadcast:broadcast_zero:broadcast_one
def int_aie4_vbroadcast32_bf512 : ClangBuiltin<"__builtin_aie4_vbroadcast_bf32_bf512">, AIE2PVBCST32bf512;
def int_aie4_vbroadcast64_bf512 : ClangBuiltin<"__builtin_aie4_vbroadcast_bf64_bf512">, AIE2PVBCST64bf512;
def int_aie4_vbroadcast32_bf1024 : ClangBuiltin<"__builtin_aie4_vbroadcast_bf32_bf1024">, AIE4VBCST32bf1024;
def int_aie4_vbroadcast64_bf1024 : ClangBuiltin<"__builtin_aie4_vbroadcast_bf64_bf1024">, AIE4VBCST64bf1024;
//scl2vec::broadcast_elem
def int_aie4_vextract_broadcast128_I512 : ClangBuiltin<"__builtin_aie4_vextract_broadcast128_I512">, AIE2PVBCST128I512;

//scl2vec::vbcstshfl
def int_aie4_vbcst_shuffle8  : ClangBuiltin<"__builtin_aie4_vbcst_shuffle8">, AIE2PVBcstShfl_I32;
def int_aie4_vbcst_shuffle16 : ClangBuiltin<"__builtin_aie4_vbcst_shuffle16">, AIE2PVBcstShfl_I32;
def int_aie4_vbcst_shuffle32 : ClangBuiltin<"__builtin_aie4_vbcst_shuffle32">, AIE2PVBcstShfl_I32;
def int_aie4_vbcst_shuffle64 : ClangBuiltin<"__builtin_aie4_vbcst_shuffle64">, AIE2PVBcstShfl_I64;

//shuffle
def int_aie4_vshuffle : ClangBuiltin<"__builtin_aie4_vshuffle">, AIE2PVShuffle;
def int_aie4_vshuffle_MXINT576_MXINT576_MXINT576 :  AIE4VShuffleMXINT576;
def int_aie4_vshuffle_MXFP528_MXFP528_MXFP528 :  AIE4VShuffleMXFP528;
def int_aie4_vshuffle_MX768_MX768_MX768 :  AIE4VShuffleMX768;

class AIE4V64I8V64I8V64I8I32I32I32 : DefaultAttrsIntrinsic<[llvm_v64i8_ty], [llvm_v64i8_ty, llvm_v64i8_ty, llvm_i32_ty, llvm_i32_ty, llvm_v2i32_ty, llvm_i32_ty], [IntrNoMem]>;
class AIE4V32I16V32I16V32I16I32I32I32 : DefaultAttrsIntrinsic<[llvm_v32i16_ty], [llvm_v32i16_ty, llvm_v32i16_ty, llvm_i32_ty, llvm_i32_ty, llvm_i32_ty, llvm_i32_ty], [IntrNoMem]>;
class AIE4V16I32V16I32V16I32I32I32I32 : DefaultAttrsIntrinsic<[llvm_v16i32_ty], [llvm_v16i32_ty, llvm_v16i32_ty, llvm_i32_ty, llvm_i32_ty, llvm_i32_ty, llvm_i32_ty], [IntrNoMem]>;
class AIE4V128CV128CV128CI32I32V16II32 : DefaultAttrsIntrinsic<[llvm_v128i8_ty], [llvm_v128i8_ty, llvm_v128i8_ty, llvm_i32_ty, llvm_i32_ty, llvm_v16i32_ty, llvm_i32_ty], [IntrNoMem]>;
class AIE4V64SV64SV64SI32I32I32I32 : DefaultAttrsIntrinsic<[llvm_v64i16_ty], [llvm_v64i16_ty, llvm_v64i16_ty, llvm_i32_ty, llvm_i32_ty, llvm_v2i32_ty, llvm_i32_ty], [IntrNoMem]>;
class AIE4V32I32V32I32V32I32I32I32I32I32 : DefaultAttrsIntrinsic<[llvm_v32i32_ty], [llvm_v32i32_ty, llvm_v32i32_ty, llvm_i32_ty, llvm_i32_ty, llvm_i32_ty, llvm_i32_ty], [IntrNoMem]>;

// vaddsub and vsel take an input mask
def int_aie4_vadd8_mask_512: ClangBuiltin<"__builtin_aie4_vadd8_mask_512">, AIE4V64I8V64I8V64I8I32I32I32;
def int_aie4_vadd16_mask_512  : ClangBuiltin<"__builtin_aie4_vadd16_mask_512">, AIE4V32I16V32I16V32I16I32I32I32;
def int_aie4_vadd32_mask_512 : ClangBuiltin<"__builtin_aie4_vadd32_mask_512">, AIE4V16I32V16I32V16I32I32I32I32;
def int_aie4_vadd8_mask_1024 : ClangBuiltin<"__builtin_aie4_vadd8_mask_1024">, AIE4V128CV128CV128CI32I32V16II32;
def int_aie4_vadd16_mask_1024 : ClangBuiltin<"__builtin_aie4_vadd16_mask_1024">, AIE4V64SV64SV64SI32I32I32I32;
def int_aie4_vadd32_mask_1024 : ClangBuiltin<"__builtin_aie4_vadd32_mask_1024">, AIE4V32I32V32I32V32I32I32I32I32I32;

class AIE4V64I8V2I32V64I8I32I32 : DefaultAttrsIntrinsic<[llvm_v64i8_ty, llvm_v2i32_ty], [llvm_v64i8_ty, llvm_i32_ty, llvm_i32_ty], [IntrNoMem]>;
class AIE4V32I16I32V32I16I32I32 : DefaultAttrsIntrinsic<[llvm_v32i16_ty, llvm_i32_ty], [llvm_v32i16_ty, llvm_i32_ty, llvm_i32_ty], [IntrNoMem]>;
class AIE4V16I32I32V16I32I32I32 : DefaultAttrsIntrinsic<[llvm_v16i32_ty, llvm_i32_ty], [llvm_v16i32_ty, llvm_i32_ty, llvm_i32_ty], [IntrNoMem]>;
class AIE4V128I8V16I32V128I8I32I32 : DefaultAttrsIntrinsic<[llvm_v128i8_ty, llvm_v16i32_ty], [llvm_v128i8_ty, llvm_i32_ty, llvm_i32_ty], [IntrNoMem]>;
class AIE4V64I16V2I32V64I16I32I32 : DefaultAttrsIntrinsic<[llvm_v64i16_ty, llvm_v2i32_ty], [llvm_v64i16_ty, llvm_i32_ty, llvm_i32_ty], [IntrNoMem]>;
class AIE4V32I32I32V32I32I32I32 : DefaultAttrsIntrinsic<[llvm_v32i32_ty, llvm_i32_ty], [llvm_v32i32_ty, llvm_i32_ty, llvm_i32_ty], [IntrNoMem]>;

// vabs ()
def int_aie4_vabs8_512 : AIE4V64I8V2I32V64I8I32I32;
def int_aie4_vabs16_512 : AIE4V32I16I32V32I16I32I32;
def int_aie4_vabs32_512 : AIE4V16I32I32V16I32I32I32;
def int_aie4_vabs8_1024 : AIE4V128I8V16I32V128I8I32I32;
def int_aie4_vabs16_1024 : AIE4V64I16V2I32V64I16I32I32;
def int_aie4_vabs32_1024 : AIE4V32I32I32V32I32I32I32;

class AIE4V64I8V2I32V64I8V64I8I32I32I32 : DefaultAttrsIntrinsic<[llvm_v64i8_ty, llvm_v2i32_ty], [llvm_v64i8_ty, llvm_v64i8_ty, llvm_i32_ty, llvm_i32_ty, llvm_i32_ty], [IntrNoMem]>;
class AIE4V32I16I32V32I16V32I16I32I32I32 : DefaultAttrsIntrinsic<[llvm_v32i16_ty, llvm_i32_ty], [llvm_v32i16_ty, llvm_v32i16_ty, llvm_i32_ty, llvm_i32_ty, llvm_i32_ty], [IntrNoMem]>;
class AIE4V32BF16I32V32BF16V32BF16I32I32I32 : DefaultAttrsIntrinsic<[llvm_v32bf16_ty, llvm_i32_ty], [llvm_v32bf16_ty, llvm_v32bf16_ty, llvm_i32_ty, llvm_i32_ty, llvm_i32_ty], [IntrNoMem]>;
class AIE4V32FP16I32V32FP16V32FP16I32I32I32 : DefaultAttrsIntrinsic<[llvm_v32f16_ty, llvm_i32_ty], [llvm_v32f16_ty, llvm_v32f16_ty, llvm_i32_ty, llvm_i32_ty, llvm_i32_ty], [IntrNoMem]>;
class AIE4V16I32I32V16I32V16I32I32I32I32 : DefaultAttrsIntrinsic<[llvm_v16i32_ty, llvm_i32_ty], [llvm_v16i32_ty, llvm_v16i32_ty, llvm_i32_ty, llvm_i32_ty, llvm_i32_ty], [IntrNoMem]>;
class AIE4V16F32I32V16F32V16F32I32I32I32 : DefaultAttrsIntrinsic<[llvm_v16f32_ty, llvm_i32_ty], [llvm_v16f32_ty, llvm_v16f32_ty, llvm_i32_ty, llvm_i32_ty, llvm_i32_ty], [IntrNoMem]>;

class AIE4V128I8V16I32V128I8V128I8I32I32I32 : DefaultAttrsIntrinsic<[llvm_v128i8_ty, llvm_v16i32_ty], [llvm_v128i8_ty, llvm_v128i8_ty, llvm_i32_ty, llvm_i32_ty, llvm_i32_ty], [IntrNoMem]>;
class AIE4V64I16V2I32V64I16V64I16I32I32I32 : DefaultAttrsIntrinsic<[llvm_v64i16_ty, llvm_v2i32_ty], [llvm_v64i16_ty, llvm_v64i16_ty, llvm_i32_ty, llvm_i32_ty, llvm_i32_ty], [IntrNoMem]>;
class AIE4V64BF16V2I32V64BF16V64BF16I32I32I32 : DefaultAttrsIntrinsic<[llvm_v64bf16_ty, llvm_v2i32_ty], [llvm_v64bf16_ty, llvm_v64bf16_ty, llvm_i32_ty, llvm_i32_ty, llvm_i32_ty], [IntrNoMem]>;
class AIE4V64FP16V2I32V64FP16V64FP16I32I32I32 : DefaultAttrsIntrinsic<[llvm_v64f16_ty, llvm_v2i32_ty], [llvm_v64f16_ty, llvm_v64f16_ty, llvm_i32_ty, llvm_i32_ty, llvm_i32_ty], [IntrNoMem]>;
class AIE4V32I32I32V32I32V32I32I32I32I32 : DefaultAttrsIntrinsic<[llvm_v32i32_ty, llvm_i32_ty], [llvm_v32i32_ty, llvm_v32i32_ty, llvm_i32_ty, llvm_i32_ty, llvm_i32_ty], [IntrNoMem]>;
class AIE4V32F32I32V32F32V32F32I32I32I32 : DefaultAttrsIntrinsic<[llvm_v32f32_ty, llvm_i32_ty], [llvm_v32f32_ty, llvm_v32f32_ty, llvm_i32_ty, llvm_i32_ty, llvm_i32_ty], [IntrNoMem]>;

// vadd ()
def int_aie4_vadd8_512 : AIE4V64I8V2I32V64I8V64I8I32I32I32;
def int_aie4_vaddfloat8_512 : AIE4V64I8V2I32V64I8V64I8I32I32I32;
def int_aie4_vadd16_512 : AIE4V32I16I32V32I16V32I16I32I32I32;
def int_aie4_vaddbfloat16_512 : AIE4V32BF16I32V32BF16V32BF16I32I32I32; 
def int_aie4_vaddfloat16_512 : AIE4V32FP16I32V32FP16V32FP16I32I32I32;
def int_aie4_vadd32_512 : AIE4V16I32I32V16I32V16I32I32I32I32;
def int_aie4_vaddfloat_512 : AIE4V16F32I32V16F32V16F32I32I32I32;

def int_aie4_vadd8_1024 : AIE4V128I8V16I32V128I8V128I8I32I32I32;
def int_aie4_vaddfloat8_1024 : AIE4V128I8V16I32V128I8V128I8I32I32I32;
def int_aie4_vadd16_1024 : AIE4V64I16V2I32V64I16V64I16I32I32I32;
def int_aie4_vaddbfloat16_1024 : AIE4V64BF16V2I32V64BF16V64BF16I32I32I32;
def int_aie4_vaddfloat16_1024 : AIE4V64FP16V2I32V64FP16V64FP16I32I32I32;
def int_aie4_vadd32_1024 : AIE4V32I32I32V32I32V32I32I32I32I32;
def int_aie4_vaddfloat_1024 : AIE4V32F32I32V32F32V32F32I32I32I32;

// Streams
// Cascade stream read
def int_aie4_scd_read_vec : ClangBuiltin<"__builtin_aie4_scd_read_vec">, AIE2PV16I32I32I32;

// Cascade stream write
def int_aie4_mcd_write_vec : ClangBuiltin<"__builtin_aie4_mcd_write_vec">, AIE2PvV16I32I32;

// Stream mem
class AIE4V32I32I32 : DefaultAttrsIntrinsic<[llvm_v32i32_ty], [llvm_i32_ty], [IntrInaccessibleMemOnly]>;
class AIE4I32I32 : DefaultAttrsIntrinsic<[llvm_i32_ty], [llvm_i32_ty], [IntrInaccessibleMemOnly]>;
class AIE4_GET_SS_M64X64INT8 : DefaultAttrsIntrinsic<[], [llvm_i32_ty, llvm_i32_ty], [IntrWriteMem, IntrInaccessibleMemOnly]>;
class AIE4_GET_SS_M64X64FLOAT8 : DefaultAttrsIntrinsic<[], [llvm_i32_ty], [IntrWriteMem, IntrInaccessibleMemOnly]>;
def int_aie4_get_ss : ClangBuiltin<"__builtin_aie4_get_ss">, AIE4V32I32I32;
def int_aie4_get_ss_activation : ClangBuiltin<"__builtin_aie4_get_ss_activation">, AIE4V32I32I32;
def int_aie4_get_ss_weight : ClangBuiltin<"__builtin_aie4_get_ss_weight">, AIE4V32I32I32;
def int_aie4_getl_wss : ClangBuiltin<"__builtin_aie4_getl_wss">, AIE2PV16I32I32I32;
def int_aie4_get_tlast : ClangBuiltin<"__builtin_aie4_get_tlast">, AIE4I32I32;
def int_aie4_get_ss_conflict: ClangBuiltin<"__builtin_aie4_get_ss_conflict">, AIE4I32I32;
def int_aie4_get_ss_tkeep: ClangBuiltin<"__builtin_aie4_get_ss_tkeep">, AIE4I32I32;
def int_aie4_set_tlast : ClangBuiltin<"__builtin_aie4_set_tlast">, AIE2P_put_ms;
def int_aie4_set_ss_conflict: ClangBuiltin<"__builtin_aie4_set_ss_conflict">, AIE2P_put_ms;
def int_aie4_set_ss_tkeep: ClangBuiltin<"__builtin_aie4_set_ss_tkeep">, AIE2P_put_ms;
def int_aie4_get_ss_m64x64int8 : ClangBuiltin<"__builtin_aie4_get_ss_m64x64int8">, AIE4_GET_SS_M64X64INT8;
def int_aie4_get_ss_m128x64int4 : ClangBuiltin<"__builtin_aie4_get_ss_m128x64int4">, AIE4_GET_SS_M64X64INT8;
def int_aie4_get_ss_m64x64float8 : ClangBuiltin<"__builtin_aie4_get_ss_m64x64float8">, AIE4_GET_SS_M64X64FLOAT8;

// Scalar stream write with tlast
class AIE4V4I32I32 : DefaultAttrsIntrinsic<[], [llvm_v4i32_ty, llvm_i32_ty], [IntrInaccessibleMemOnly]>;
class AIE4V8I32I32 : DefaultAttrsIntrinsic<[], [llvm_v8i32_ty, llvm_i32_ty], [IntrInaccessibleMemOnly]>;
class AIE4V16I32I32 : DefaultAttrsIntrinsic<[], [llvm_v16i32_ty, llvm_i32_ty], [IntrInaccessibleMemOnly]>;
class AIE4V32MX6: DefaultAttrsIntrinsic<[], [llvm_v4i32_ty, llvm_i32_ty, llvm_i16_ty, llvm_i16_ty, llvm_i32_ty], [IntrInaccessibleMemOnly]>;
class AIE4V64MX6: DefaultAttrsIntrinsic<[], [llvm_v8i32_ty, llvm_v2i32_ty, llvm_i32_ty, llvm_i32_ty, llvm_i32_ty], [IntrInaccessibleMemOnly]>;
class AIE4V32MXFP: DefaultAttrsIntrinsic<[], [llvm_v8i32_ty, llvm_i8_ty, llvm_i32_ty, llvm_i32_ty], [IntrInaccessibleMemOnly]>;
// put_ms for v32mxfp taking i264 directly
class AIE4V32MXFP_I264: DefaultAttrsIntrinsic<[], [llvm_i264_ty, llvm_i32_ty, llvm_i32_ty], [IntrInaccessibleMemOnly]>;
class AIE4MXFPI32 : DefaultAttrsIntrinsic<[], [llvm_v32f32_ty, llvm_i32_ty, llvm_i32_ty], [IntrInaccessibleMemOnly]>;
def int_aie4_put_ms : ClangBuiltin<"__builtin_aie4_put_ms">, AIE2P_put_ms;
def int_aie4_put_ms_v4 : ClangBuiltin<"__builtin_aie4_put_ms_v4">, AIE4V4I32I32;
def int_aie4_put_ms_v8 : ClangBuiltin<"__builtin_aie4_put_ms_v8">, AIE4V8I32I32;
def int_aie4_put_ms_v16 : ClangBuiltin<"__builtin_aie4_put_ms_v16">, AIE4V16I32I32;
def int_aie4_put_ms_v32mx6: ClangBuiltin<"__builtin_aie4_put_ms_v32mx6">, AIE4V32MX6;
def int_aie4_put_ms_v64mx6: ClangBuiltin<"__builtin_aie4_put_ms_v64mx6">, AIE4V64MX6;
def int_aie4_put_ms_v32mxfp : ClangBuiltin<"__builtin_aie4_put_ms_v32mxfp">, AIE4V32MXFP;
def int_aie4_put_ms_v32mxfp_i264 : AIE4V32MXFP_I264;
def int_aie4_put_ms_mxf : ClangBuiltin<"__builtin_aie4_put_ms_mxf">, AIE4MXFPI32;
def int_aie4_put_ms_mxi : ClangBuiltin<"__builtin_aie4_put_ms_mxi">, AIE4MXFPI32;

// Stream write: Packet header and control packet header
class AIE4_packet_header : DefaultAttrsIntrinsic<[llvm_i32_ty], [llvm_i32_ty, llvm_i32_ty, llvm_i32_ty], [IntrHasSideEffects, IntrNoMem]>;
class AIE4_ctrl_packet_header : DefaultAttrsIntrinsic<[llvm_i32_ty], [llvm_i32_ty, llvm_i32_ty, llvm_i32_ty, llvm_i32_ty, llvm_i32_ty], [IntrHasSideEffects, IntrNoMem]>;
def int_aie4_packet_header: ClangBuiltin<"__builtin_aie4_packet_header">, AIE4_packet_header;
def int_aie4_ctrl_packet_header: ClangBuiltin<"__builtin_aie4_ctrl_packet_header">, AIE4_ctrl_packet_header;

// Addressing intrinsics
def int_aie4_add_2d : AIE2PAdd2D;
def int_aie4_add_3d : AIE2PAdd3D;

// LOAD_4X
def int_aie4_load_4x16_lo : ClangBuiltin<"__builtin_aie4_load_4x16_lo">, AIE2PLOAD4X;
def int_aie4_load_4x16_hi : ClangBuiltin<"__builtin_aie4_load_4x16_hi">, AIE2PLOAD4X;
def int_aie4_load_4x32_lo : ClangBuiltin<"__builtin_aie4_load_4x32_lo">, AIE2PLOAD4X;
def int_aie4_load_4x32_hi : ClangBuiltin<"__builtin_aie4_load_4x32_hi">, AIE2PLOAD4X;
def int_aie4_load_4x64_lo : ClangBuiltin<"__builtin_aie4_load_4x64_lo">, AIE2PLOAD4X;
def int_aie4_load_4x64_hi : ClangBuiltin<"__builtin_aie4_load_4x64_hi">, AIE2PLOAD4X;

class AIE4INSERT_EXP_MXFP
     : DefaultAttrsIntrinsic<[llvm_v8i32_ty, llvm_v8i32_ty, llvm_i8_ty, llvm_i8_ty], [llvm_v2i8_ty, llvm_v16i32_ty], [IntrNoMem]>;
class AIE4INSERT_EXP_WIDE_MXFP
     : DefaultAttrsIntrinsic<[llvm_v8i32_ty, llvm_v8i32_ty, llvm_v8i32_ty, llvm_v8i32_ty, llvm_i8_ty, llvm_i8_ty, llvm_i8_ty, llvm_i8_ty], [llvm_v4i8_ty, llvm_v32i32_ty], [IntrNoMem]>;
def int_aie4_insert_exp_mxfp    : AIE4INSERT_EXP_MXFP;
def int_aie4_insert_exp_wide_mxfp  : AIE4INSERT_EXP_WIDE_MXFP;
class AIE4INSERT_EXP
     : DefaultAttrsIntrinsic<[llvm_v8i32_ty, llvm_v8i32_ty, llvm_v4i8_ty, llvm_v4i8_ty], [llvm_v8i8_ty, llvm_v16i32_ty], [IntrNoMem]>;
def int_aie4_insert_exp    : AIE4INSERT_EXP;

// IntrInaccessibleMemOnly - should preserve the order, means accesses
// some kind of opaque memory. Setting IntrWriteMem, since it is writing 
// to za/zb (implicit) register.

// staging to matrix.
class AIE4STAGINGTOMATRIX 
     : DefaultAttrsIntrinsic<[], [], [IntrWriteMem, IntrInaccessibleMemOnly]>;

// When the target register is Z, the register crIntMMode is read in stage E5
class AIE4SINSRTSTAGINGBF16I1024 
     : DefaultAttrsIntrinsic<[], [llvm_v64bf16_ty, llvm_i32_ty, llvm_i32_ty], [IntrWriteMem, IntrInaccessibleMemOnly]>;
class AIE4SINSRTSTAGINGINT8I1024 
     : DefaultAttrsIntrinsic<[], [llvm_v128i8_ty, llvm_i32_ty, llvm_i32_ty], [IntrWriteMem, IntrInaccessibleMemOnly]>;
class AIE4SINSRTSTAGINGINT4I1024 
     : DefaultAttrsIntrinsic<[], [llvm_v128i8_ty, llvm_i32_ty, llvm_i32_ty], [IntrWriteMem, IntrInaccessibleMemOnly]>;
class AIE4SINSRTSTAGINGFP8I1024 
     : DefaultAttrsIntrinsic<[], [llvm_v128i8_ty, llvm_i32_ty], [IntrWriteMem, IntrInaccessibleMemOnly]>;
class AIE4_LOAD_STAGING_FP8
     : DefaultAttrsIntrinsic<[], [llvm_ptr_ty], [IntrWriteMem, IntrInaccessibleMemOnly]>;
class AIE4_LOAD_STAGING_INT8_INT32
     : DefaultAttrsIntrinsic<[], [llvm_ptr_ty, llvm_ptr_ty], [IntrWriteMem, IntrInaccessibleMemOnly]>;
class AIE4_INSERT_STAGING_SPARSITY
     : DefaultAttrsIntrinsic<[], [llvm_ptr_ty], [IntrWriteMem, IntrInaccessibleMemOnly]>;
class AIE4SINSRTSTAGINGMX1536
     : DefaultAttrsIntrinsic<[], [llvm_v8i32_ty, llvm_v8i32_ty, llvm_v8i32_ty, llvm_v8i32_ty, llvm_v2i32_ty, llvm_v2i32_ty, llvm_v2i32_ty, llvm_v2i32_ty, llvm_i32_ty, llvm_i32_ty, llvm_i32_ty, llvm_i32_ty, llvm_i32_ty, llvm_i32_ty, llvm_i32_ty, llvm_i32_ty
, llvm_i32_ty], [IntrWriteMem, IntrInaccessibleMemOnly]>;
class AIE4SINSRTSTAGINGMXINT1152
     : DefaultAttrsIntrinsic<[], [llvm_i288_ty, llvm_i288_ty, llvm_i288_ty, llvm_i288_ty, llvm_i32_ty], [IntrWriteMem, IntrInaccessibleMemOnly]>;
class AIE4SINSRTSTAGINGMXFP1056
     : DefaultAttrsIntrinsic<[], [llvm_i264_ty, llvm_i264_ty, llvm_i264_ty, llvm_i264_ty, llvm_i32_ty], [IntrWriteMem, IntrInaccessibleMemOnly]>;

def int_aie4_staging_to_matrix_I32768 
   : ClangBuiltin<"__builtin_aie4_staging_to_matrix_I32768">, AIE4STAGINGTOMATRIX;
def int_aie4_staging_to_matrix_I4_I32768 
   : ClangBuiltin<"__builtin_aie4_staging_to_matrix_I4_I32768">, AIE4STAGINGTOMATRIX;
def int_aie4_staging_to_matrix_FP32768 
   : ClangBuiltin<"__builtin_aie4_staging_to_matrix_FP32768">, AIE4STAGINGTOMATRIX;
def int_aie4_staging_to_matrix_MXINT8 
   : ClangBuiltin<"__builtin_aie4_staging_to_matrix_MXINT8">, AIE4STAGINGTOMATRIX;
def int_aie4_staging_to_matrix_MXFP8 
   : ClangBuiltin<"__builtin_aie4_staging_to_matrix_MXFP8">, AIE4STAGINGTOMATRIX;
def int_aie4_staging_to_matrix_sparse_I38912 
   : ClangBuiltin<"__builtin_aie4_staging_to_matrix_sparse_I38912">, AIE4STAGINGTOMATRIX;
def int_aie4_staging_to_matrix_sparse_FP43008 
   : ClangBuiltin<"__builtin_aie4_staging_to_matrix_sparse_FP43008">, AIE4STAGINGTOMATRIX;
def int_aie4_staging_to_matrix_MX6 
   : ClangBuiltin<"__builtin_aie4_staging_to_matrix_MX6">, AIE4STAGINGTOMATRIX;
def int_aie4_staging_to_matrix_sparse_MX6_61440 
   : ClangBuiltin<"__builtin_aie4_staging_to_matrix_sparse_MX6_61440">, AIE4STAGINGTOMATRIX;
def int_aie4_staging_to_matrix_sparse_6144 
   : ClangBuiltin<"__builtin_aie4_staging_to_matrix_sparse_6144">, AIE4STAGINGTOMATRIX;

def int_aie4_insert_staging_bf16_I1024 
   : ClangBuiltin<"__builtin_aie4_insert_staging_bf16_I1024">, AIE4SINSRTSTAGINGBF16I1024;

def int_aie4_insert_staging_int_I1024 : ClangBuiltin<"__builtin_aie4_insert_staging_int_I1024">, AIE4SINSRTSTAGINGINT8I1024;
def int_aie4_insert_staging_fp8_I1024 : ClangBuiltin<"__builtin_aie4_insert_staging_fp8_I1024">, AIE4SINSRTSTAGINGFP8I1024;
def int_aie4_insert_staging_sparsity_int32_I1024 : ClangBuiltin<"__builtin_aie4_insert_staging_sparsity_int32_I1024">, AIE4_INSERT_STAGING_SPARSITY;
def int_aie4_load_staging_int8_int32_I1024 : ClangBuiltin<"__builtin_aie4_load_staging_int8_int32_I1024">, AIE4_LOAD_STAGING_INT8_INT32;
def int_aie4_load_staging_fp8_int32_I1024 : ClangBuiltin<"__builtin_aie4_load_staging_fp8_int32_I1024">, AIE4_LOAD_STAGING_INT8_INT32;
def int_aie4_load_staging_sparse_int32_I1024 : ClangBuiltin<"__builtin_aie4_load_staging_sparse_int32_I1024">, AIE4_LOAD_STAGING_FP8;
def int_aie4_insert_staging_MX6_1536 : ClangBuiltin<"__builtin_aie4_insert_staging_MX6_1536">, AIE4SINSRTSTAGINGMX1536;
def int_aie4_insert_staging_MXINT_1152 : ClangBuiltin<"__builtin_aie4_insert_staging_MXINT_1152">, AIE4SINSRTSTAGINGMXINT1152;
def int_aie4_insert_staging_MXFP_1056 : ClangBuiltin<"__builtin_aie4_insert_staging_MXFP_1056">, AIE4SINSRTSTAGINGMXFP1056;


include "llvm/IR/IntrinsicsAIE4Mac.td"

// Pack-Unpack
class AIE4UnPackI1024I4I1 : DefaultAttrsIntrinsic<[llvm_v128i8_ty], [llvm_v32i8_ty, llvm_i32_ty], [IntrNoMem]>;
class AIE4PUnPackI1024I8I1 : DefaultAttrsIntrinsic<[llvm_v128i8_ty], [llvm_v16i8_ty, llvm_i32_ty], [IntrNoMem]>;

def int_aie4_pack_I512_I8_I16 : ClangBuiltin<"__builtin_aie4_pack_I512_I8_I16">, AIE2PPackI512I8I16;
def int_aie4_pack_I512_I4_I8 : ClangBuiltin<"__builtin_aie4_pack_I512_I4_I8">, AIE2PPackI512I4I8;
def int_aie4_pack_I1024_I8_I16 : ClangBuiltin<"__builtin_aie4_pack_I1024_I8_I16">, AIE2PPackI1024I8I16;
def int_aie4_pack_I1024_I4_I8 : ClangBuiltin<"__builtin_aie4_pack_I1024_I4_I8">, AIE2PPackI1024I4I8;
def int_aie4_unpack_I512_I16_I8 : ClangBuiltin<"__builtin_aie4_unpack_I512_I16_I8">, AIE2PUnPackI512I16I8;
def int_aie4_unpack_I512_I8_I4 : ClangBuiltin<"__builtin_aie4_unpack_I512_I8_I4">, AIE2PUnPackI512I8I4;
def int_aie4_unpack_I512_I4_I2 : ClangBuiltin<"__builtin_aie4_unpack_I512_I4_I2">, AIE2PUnPackI512I8I4;
def int_aie4_unpack_I1024_I16_I8 : ClangBuiltin<"__builtin_aie4_unpack_I1024_I16_I8">, AIE2PUnPackI1024I16I8;
def int_aie4_unpack_I1024_I8_I4 : ClangBuiltin<"__builtin_aie4_unpack_I1024_I8_I4">, AIE2PUnPackI1024I8I4;
def int_aie4_unpack_I1024_I4_I2 : ClangBuiltin<"__builtin_aie4_unpack_I1024_I4_I2">, AIE2PUnPackI1024I8I4;
def int_aie4_unpack_I1024_I4_I1 : ClangBuiltin<"__builtin_aie4_unpack_I1024_I4_I1">, AIE4UnPackI1024I4I1;
def int_aie4_unpack_I1024_I8_I2 : ClangBuiltin<"__builtin_aie4_unpack_I1024_I8_I2">, AIE4UnPackI1024I4I1;
def int_aie4_unpack_I1024_I8_I1 : ClangBuiltin<"__builtin_aie4_unpack_I1024_I8_I1">, AIE4PUnPackI1024I8I1;

// FIFO Loads
class AIE4FIFO_LD_FILL : DefaultAttrsIntrinsic<[llvm_anyptr_ty, llvm_v64i32_ty, llvm_i32_ty],
     [llvm_anyptr_ty, llvm_v64i32_ty, llvm_i32_ty],
     [IntrReadMem, IntrArgMemOnly]>;
class AIE4FIFO_LD_POP_512_Unaligned : DefaultAttrsIntrinsic<[llvm_v64i8_ty, llvm_anyptr_ty, llvm_v64i32_ty, llvm_i32_ty],
     [llvm_anyptr_ty, llvm_v64i32_ty, llvm_i32_ty],
     [IntrReadMem, IntrArgMemOnly]>;
class AIE4FIFO_LD_POP_1D_512_Unaligned : DefaultAttrsIntrinsic<[llvm_v64i8_ty, llvm_anyptr_ty, llvm_v64i32_ty, llvm_i32_ty],
     [llvm_anyptr_ty, llvm_v64i32_ty, llvm_i32_ty, llvm_i20_ty],
     [IntrReadMem, IntrArgMemOnly]>;
class AIE4FIFO_LD_POP_2D_512_Unaligned : DefaultAttrsIntrinsic<[llvm_v64i8_ty, llvm_anyptr_ty, llvm_v64i32_ty, llvm_i32_ty, llvm_i20_ty],
     [llvm_anyptr_ty, llvm_v64i32_ty, llvm_i32_ty, llvm_i20_ty, llvm_i20_ty, llvm_i20_ty, llvm_i20_ty],
     [IntrReadMem, IntrArgMemOnly]>;
class AIE4FIFO_LD_POP_3D_512_Unaligned : DefaultAttrsIntrinsic<[llvm_v64i8_ty, llvm_anyptr_ty, llvm_v64i32_ty, llvm_i32_ty, llvm_i20_ty, llvm_i20_ty],
     [llvm_anyptr_ty, llvm_v64i32_ty, llvm_i32_ty, llvm_i20_ty, llvm_i20_ty, llvm_i20_ty, llvm_i20_ty, llvm_i20_ty, llvm_i20_ty, llvm_i20_ty],
     [IntrReadMem, IntrArgMemOnly]>;
class AIE4FIFO_LD_POP_1024_Unaligned : DefaultAttrsIntrinsic<[llvm_v128i8_ty, llvm_anyptr_ty, llvm_v64i32_ty, llvm_i32_ty],
     [llvm_anyptr_ty, llvm_v64i32_ty, llvm_i32_ty],
     [IntrReadMem, IntrArgMemOnly]>;
class AIE4FIFO_LD_POP_1D_1024_Unaligned : DefaultAttrsIntrinsic<[llvm_v128i8_ty, llvm_anyptr_ty, llvm_v64i32_ty, llvm_i32_ty],
     [llvm_anyptr_ty, llvm_v64i32_ty, llvm_i32_ty, llvm_i20_ty],
     [IntrReadMem, IntrArgMemOnly]>;
class AIE4FIFO_LD_POP_2D_1024_Unaligned : DefaultAttrsIntrinsic<[llvm_v128i8_ty, llvm_anyptr_ty, llvm_v64i32_ty, llvm_i32_ty, llvm_i20_ty],
     [llvm_anyptr_ty, llvm_v64i32_ty, llvm_i32_ty, llvm_i20_ty, llvm_i20_ty, llvm_i20_ty, llvm_i20_ty],
     [IntrReadMem, IntrArgMemOnly]>;
class AIE4FIFO_LD_POP_3D_1024_Unaligned : DefaultAttrsIntrinsic<[llvm_v128i8_ty, llvm_anyptr_ty, llvm_v64i32_ty, llvm_i32_ty, llvm_i20_ty, llvm_i20_ty],
     [llvm_anyptr_ty, llvm_v64i32_ty, llvm_i32_ty, llvm_i20_ty, llvm_i20_ty, llvm_i20_ty, llvm_i20_ty, llvm_i20_ty, llvm_i20_ty, llvm_i20_ty],
     [IntrReadMem, IntrArgMemOnly]>;
class AIE4FIFO_LD_FILLX : DefaultAttrsIntrinsic<[llvm_anyptr_ty, llvm_v64i32_ty, llvm_i32_ty, llvm_v32i32_ty],
     [llvm_anyptr_ty, llvm_v64i32_ty, llvm_i32_ty, llvm_v32i32_ty, llvm_i32_ty],
     [IntrReadMem, IntrArgMemOnly]>;
class AIE4FIFO_LD_POPX : DefaultAttrsIntrinsic<[llvm_v64i8_ty, llvm_anyptr_ty, llvm_v64i32_ty, llvm_i32_ty, llvm_v32i32_ty],
     [llvm_anyptr_ty, llvm_v64i32_ty, llvm_i32_ty, llvm_v32i32_ty, llvm_i32_ty],
     [IntrReadMem, IntrArgMemOnly]>;
class AIE4FIFO_LD_POPX_1D : DefaultAttrsIntrinsic<[llvm_v64i8_ty, llvm_anyptr_ty, llvm_v64i32_ty, llvm_i32_ty, llvm_v32i32_ty],
     [llvm_anyptr_ty, llvm_v64i32_ty, llvm_i32_ty, llvm_v32i32_ty, llvm_i32_ty, llvm_i20_ty],
     [IntrReadMem, IntrArgMemOnly]>;
class AIE4FIFO_LD_POPX_2D : DefaultAttrsIntrinsic<[llvm_v64i8_ty, llvm_anyptr_ty, llvm_v64i32_ty, llvm_i32_ty, llvm_v32i32_ty, llvm_i20_ty],
     [llvm_anyptr_ty, llvm_v64i32_ty, llvm_i32_ty, llvm_v32i32_ty, llvm_i32_ty, llvm_i20_ty, llvm_i20_ty, llvm_i20_ty, llvm_i20_ty],
     [IntrReadMem, IntrArgMemOnly]>;
class AIE4FIFO_LD_POPX_3D : DefaultAttrsIntrinsic<[llvm_v64i8_ty, llvm_anyptr_ty, llvm_v64i32_ty, llvm_i32_ty, llvm_v32i32_ty, llvm_i20_ty, llvm_i20_ty],
     [llvm_anyptr_ty, llvm_v64i32_ty, llvm_i32_ty, llvm_v32i32_ty, llvm_i32_ty, llvm_i20_ty, llvm_i20_ty, llvm_i20_ty, llvm_i20_ty, llvm_i20_ty, llvm_i20_ty, llvm_i20_ty],
     [IntrReadMem, IntrArgMemOnly]>;
class AIE4FIFO_LD_POP_SS_32 : DefaultAttrsIntrinsic<[llvm_i32_ty, llvm_v64i32_ty, llvm_i32_ty, llvm_i32_ty],
     [llvm_i32_ty, llvm_v64i32_ty, llvm_i32_ty, llvm_i32_ty],
     [IntrReadMem, IntrArgMemOnly]>;
class AIE4FIFO_LD_POP_SS_512 : DefaultAttrsIntrinsic<[llvm_v64i8_ty, llvm_v64i32_ty, llvm_i32_ty, llvm_i32_ty],
     [llvm_i32_ty, llvm_v64i32_ty, llvm_i32_ty, llvm_i32_ty],
     [IntrReadMem, IntrArgMemOnly]>;
class AIE4FIFO_LD_POP_SS_1024 : DefaultAttrsIntrinsic<[llvm_v128i8_ty, llvm_v64i32_ty, llvm_i32_ty, llvm_i32_ty],
     [llvm_i32_ty, llvm_v64i32_ty, llvm_i32_ty, llvm_i32_ty],
     [IntrReadMem, IntrArgMemOnly]>;
class AIE4FIFO_LD_POP_MXINT8_1152 : Intrinsic<[llvm_anyptr_ty, llvm_v64i32_ty, llvm_i32_ty, llvm_i288_ty, llvm_i288_ty, llvm_i288_ty, llvm_i288_ty],
     [llvm_anyptr_ty, llvm_v64i32_ty, llvm_i32_ty], [IntrReadMem, IntrArgMemOnly]>;
class AIE4FIFO_LD_POP_MXFP8_1056 : Intrinsic<[llvm_anyptr_ty, llvm_v64i32_ty, llvm_i32_ty, llvm_i264_ty, llvm_i264_ty, llvm_i264_ty, llvm_i264_ty],
     [llvm_anyptr_ty, llvm_v64i32_ty, llvm_i32_ty], [IntrReadMem, IntrArgMemOnly]>;
class AIE4FIFO_LD_POP_MX6_1536 : DefaultAttrsIntrinsic<[llvm_anyptr_ty, llvm_v64i32_ty, llvm_i32_ty, llvm_v8i32_ty, llvm_v8i32_ty, llvm_v8i32_ty, llvm_v8i32_ty, llvm_v2i32_ty, llvm_v2i32_ty, llvm_v2i32_ty, llvm_v2i32_ty, llvm_i32_ty, llvm_i32_ty, llvm_i32_ty, llvm_i32_ty, llvm_i32_ty, llvm_i32_ty, llvm_i32_ty, llvm_i32_ty],
     [llvm_anyptr_ty, llvm_v64i32_ty, llvm_i32_ty], [IntrReadMem, IntrArgMemOnly]>;
class AIE4FIFO_LD_POP_1D_MXINT8_1152 : Intrinsic<[llvm_anyptr_ty, llvm_v64i32_ty, llvm_i32_ty, llvm_i288_ty, llvm_i288_ty, llvm_i288_ty, llvm_i288_ty],
     [llvm_anyptr_ty, llvm_v64i32_ty, llvm_i32_ty, llvm_i20_ty], [IntrReadMem, IntrArgMemOnly]>;
class AIE4FIFO_LD_POP_1D_MXFP8_1056 : Intrinsic<[llvm_anyptr_ty, llvm_v64i32_ty, llvm_i32_ty, llvm_i264_ty, llvm_i264_ty, llvm_i264_ty, llvm_i264_ty],
     [llvm_anyptr_ty, llvm_v64i32_ty, llvm_i32_ty, llvm_i20_ty], [IntrReadMem, IntrArgMemOnly]>;
class AIE4FIFO_LD_POP_1D_MX6_1536 : DefaultAttrsIntrinsic<[llvm_anyptr_ty, llvm_v64i32_ty, llvm_i32_ty, llvm_v8i32_ty, llvm_v8i32_ty, llvm_v8i32_ty, llvm_v8i32_ty, llvm_v2i32_ty, llvm_v2i32_ty, llvm_v2i32_ty, llvm_v2i32_ty, llvm_i32_ty, llvm_i32_ty, llvm_i32_ty, llvm_i32_ty, llvm_i32_ty, llvm_i32_ty, llvm_i32_ty, llvm_i32_ty],
     [llvm_anyptr_ty, llvm_v64i32_ty, llvm_i32_ty, llvm_i20_ty], [IntrReadMem, IntrArgMemOnly]>;
class AIE4FIFO_LD_POP_2D_MXINT8_1152 : Intrinsic<[llvm_anyptr_ty, llvm_v64i32_ty, llvm_i32_ty, llvm_i20_ty, llvm_i288_ty, llvm_i288_ty, llvm_i288_ty, llvm_i288_ty],
     [llvm_anyptr_ty, llvm_v64i32_ty, llvm_i32_ty, llvm_i20_ty, llvm_i20_ty, llvm_i20_ty, llvm_i20_ty], [IntrReadMem, IntrArgMemOnly]>;
class AIE4FIFO_LD_POP_2D_MXFP8_1056 : Intrinsic<[llvm_anyptr_ty, llvm_v64i32_ty, llvm_i32_ty, llvm_i20_ty, llvm_i264_ty, llvm_i264_ty, llvm_i264_ty, llvm_i264_ty],
     [llvm_anyptr_ty, llvm_v64i32_ty, llvm_i32_ty, llvm_i20_ty, llvm_i20_ty, llvm_i20_ty, llvm_i20_ty], [IntrReadMem, IntrArgMemOnly]>;
class AIE4FIFO_LD_POP_2D_MX6_1536 : DefaultAttrsIntrinsic<[llvm_anyptr_ty, llvm_v64i32_ty, llvm_i32_ty, llvm_i20_ty, llvm_v8i32_ty, llvm_v8i32_ty, llvm_v8i32_ty, llvm_v8i32_ty, llvm_v2i32_ty, llvm_v2i32_ty, llvm_v2i32_ty, llvm_v2i32_ty, llvm_i32_ty, llvm_i32_ty, llvm_i32_ty, llvm_i32_ty, llvm_i32_ty, llvm_i32_ty, llvm_i32_ty, llvm_i32_ty],
     [llvm_anyptr_ty, llvm_v64i32_ty, llvm_i32_ty, llvm_i20_ty, llvm_i20_ty, llvm_i20_ty, llvm_i20_ty], [IntrReadMem, IntrArgMemOnly]>;
class AIE4FIFO_LD_POP_3D_MXINT8_1152 : Intrinsic<[llvm_anyptr_ty, llvm_v64i32_ty, llvm_i32_ty, llvm_i20_ty, llvm_i20_ty, llvm_i288_ty, llvm_i288_ty, llvm_i288_ty, llvm_i288_ty],
     [llvm_anyptr_ty, llvm_v64i32_ty, llvm_i32_ty, llvm_i20_ty, llvm_i20_ty, llvm_i20_ty, llvm_i20_ty, llvm_i20_ty, llvm_i20_ty, llvm_i20_ty], [IntrReadMem, IntrArgMemOnly]>;
class AIE4FIFO_LD_POP_3D_MXFP8_1056 : Intrinsic<[llvm_anyptr_ty, llvm_v64i32_ty, llvm_i32_ty, llvm_i20_ty, llvm_i20_ty, llvm_i264_ty, llvm_i264_ty, llvm_i264_ty, llvm_i264_ty],
     [llvm_anyptr_ty, llvm_v64i32_ty, llvm_i32_ty, llvm_i20_ty, llvm_i20_ty, llvm_i20_ty, llvm_i20_ty, llvm_i20_ty, llvm_i20_ty, llvm_i20_ty], [IntrReadMem, IntrArgMemOnly]>;
class AIE4FIFO_LD_POP_3D_MX6_1536 : DefaultAttrsIntrinsic<[llvm_anyptr_ty, llvm_v64i32_ty, llvm_i32_ty, llvm_i20_ty, llvm_i20_ty, llvm_v8i32_ty, llvm_v8i32_ty, llvm_v8i32_ty, llvm_v8i32_ty, llvm_v2i32_ty, llvm_v2i32_ty, llvm_v2i32_ty, llvm_v2i32_ty, llvm_i32_ty, llvm_i32_ty, llvm_i32_ty, llvm_i32_ty, llvm_i32_ty, llvm_i32_ty, llvm_i32_ty, llvm_i32_ty],
     [llvm_anyptr_ty, llvm_v64i32_ty, llvm_i32_ty, llvm_i20_ty, llvm_i20_ty, llvm_i20_ty, llvm_i20_ty, llvm_i20_ty, llvm_i20_ty, llvm_i20_ty], [IntrReadMem, IntrArgMemOnly]>;
class AIE4FIFO_FILL_SS :  DefaultAttrsIntrinsic<[llvm_v64i32_ty, llvm_i32_ty, llvm_i32_ty],
     [llvm_i32_ty, llvm_v64i32_ty, llvm_i32_ty, llvm_i32_ty],
     [IntrReadMem, IntrArgMemOnly]>;
class AIE4FIFO_LD_POP_SS_MXINT8_1152 : Intrinsic<[llvm_v64i32_ty, llvm_i32_ty, llvm_i32_ty, llvm_i288_ty, llvm_i288_ty, llvm_i288_ty, llvm_i288_ty],
     [llvm_i32_ty, llvm_v64i32_ty, llvm_i32_ty, llvm_i32_ty], [IntrReadMem, IntrArgMemOnly]>;
class AIE4FIFO_LD_POP_SS_MXFP8_1056 : Intrinsic<[llvm_v64i32_ty, llvm_i32_ty, llvm_i32_ty, llvm_i264_ty, llvm_i264_ty, llvm_i264_ty, llvm_i264_ty],
     [llvm_i32_ty, llvm_v64i32_ty, llvm_i32_ty, llvm_i32_ty], [IntrReadMem, IntrArgMemOnly]>;
class AIE4FIFO_LD_POP_SS_MX6_1536 : DefaultAttrsIntrinsic<[llvm_v64i32_ty, llvm_i32_ty, llvm_i32_ty, llvm_v8i32_ty, llvm_v8i32_ty, llvm_v8i32_ty, llvm_v8i32_ty, llvm_v2i32_ty, llvm_v2i32_ty, llvm_v2i32_ty, llvm_v2i32_ty, llvm_i32_ty, llvm_i32_ty, llvm_i32_ty, llvm_i32_ty, llvm_i32_ty, llvm_i32_ty, llvm_i32_ty, llvm_i32_ty],
     [llvm_i32_ty, llvm_v64i32_ty, llvm_i32_ty, llvm_i32_ty], [IntrReadMem, IntrArgMemOnly]>;
class AIE4FIFO_LD_POP_SS_UNPACK :  DefaultAttrsIntrinsic<[llvm_v128i8_ty, llvm_v64i32_ty, llvm_i32_ty, llvm_i32_ty],
     [llvm_i32_ty, llvm_i32_ty, llvm_v64i32_ty, llvm_i32_ty, llvm_i32_ty],
     [IntrReadMem, IntrArgMemOnly]>;

// FIFO STORES
class AIE4FIFO_ST_PUSH_512 : DefaultAttrsIntrinsic<[llvm_anyptr_ty, llvm_v64i32_ty, llvm_i32_ty],
     [llvm_anyptr_ty, llvm_v16i32_ty, llvm_v64i32_ty, llvm_i32_ty],
     [IntrWriteMem, IntrArgMemOnly]>;
class AIE4FIFO_ST_PUSH_1024 : DefaultAttrsIntrinsic<[llvm_anyptr_ty, llvm_v64i32_ty, llvm_i32_ty],
     [llvm_anyptr_ty, llvm_v32i32_ty, llvm_v64i32_ty, llvm_i32_ty],
     [IntrWriteMem, IntrArgMemOnly]>;
class AIE4FIFO_ST_PUSH_256 : DefaultAttrsIntrinsic<[llvm_anyptr_ty, llvm_v64i32_ty, llvm_i32_ty],
     [llvm_anyptr_ty, llvm_v8i32_ty, llvm_v64i32_ty, llvm_i32_ty],
     [IntrWriteMem, IntrArgMemOnly]>;
class AIE4FIFO_ST_PUSH_MX6_384 : DefaultAttrsIntrinsic<[llvm_anyptr_ty, llvm_v64i32_ty, llvm_i32_ty],
     [llvm_anyptr_ty, llvm_v8i32_ty, llvm_v2i32_ty, llvm_i32_ty, llvm_i32_ty, llvm_v64i32_ty, llvm_i32_ty],
     [IntrWriteMem, IntrArgMemOnly]>;
class AIE4FIFO_ST_PUSH_MX6_192 : DefaultAttrsIntrinsic<[llvm_anyptr_ty, llvm_v64i32_ty, llvm_i32_ty],
     [llvm_anyptr_ty, llvm_v4i32_ty, llvm_i32_ty, llvm_i16_ty, llvm_i16_ty, llvm_v64i32_ty, llvm_i32_ty],
     [IntrWriteMem, IntrArgMemOnly]>;
class AIE4FIFO_ST_PUSH_MXINT8_576 : Intrinsic<[llvm_anyptr_ty, llvm_v64i32_ty, llvm_i32_ty],
     [llvm_anyptr_ty, llvm_i288_ty, llvm_i288_ty, llvm_v64i32_ty, llvm_i32_ty],
     [IntrWriteMem, IntrArgMemOnly]>;
class AIE4FIFO_ST_PUSH_MXINT8_288 : Intrinsic<[llvm_anyptr_ty, llvm_v64i32_ty, llvm_i32_ty],
     [llvm_anyptr_ty, llvm_i288_ty, llvm_v64i32_ty, llvm_i32_ty],
     [IntrWriteMem, IntrArgMemOnly]>;
class AIE4FIFO_ST_PUSH_MXFP8_528 : Intrinsic<[llvm_anyptr_ty, llvm_v64i32_ty, llvm_i32_ty],
     [llvm_anyptr_ty, llvm_i264_ty, llvm_i264_ty, llvm_v64i32_ty, llvm_i32_ty],
     [IntrWriteMem, IntrArgMemOnly]>;
class AIE4FIFO_ST_PUSH_MXFP8_264 : Intrinsic<[llvm_anyptr_ty, llvm_v64i32_ty, llvm_i32_ty],
     [llvm_anyptr_ty, llvm_i264_ty, llvm_v64i32_ty, llvm_i32_ty],
     [IntrWriteMem, IntrArgMemOnly]>;

class AIE4FIFO_ST_FLUSH : DefaultAttrsIntrinsic<[llvm_anyptr_ty, llvm_v64i32_ty, llvm_i32_ty],
     [llvm_anyptr_ty, llvm_v64i32_ty, llvm_i32_ty],
     [IntrWriteMem, IntrArgMemOnly]>;
class AIE4FIFO_ST_FLUSH_1D : DefaultAttrsIntrinsic<[llvm_anyptr_ty, llvm_v64i32_ty, llvm_i32_ty],
     [llvm_anyptr_ty, llvm_v64i32_ty, llvm_i32_ty, llvm_i20_ty],
     [IntrWriteMem, IntrArgMemOnly]>;
class AIE4FIFO_ST_FLUSH_2D : DefaultAttrsIntrinsic<[llvm_anyptr_ty, llvm_v64i32_ty, llvm_i32_ty, llvm_i20_ty],
     [llvm_anyptr_ty, llvm_v64i32_ty, llvm_i32_ty, llvm_i20_ty, llvm_i20_ty, llvm_i20_ty, llvm_i20_ty],
     [IntrWriteMem, IntrArgMemOnly]>;
class AIE4FIFO_ST_FLUSH_3D : DefaultAttrsIntrinsic<[llvm_anyptr_ty, llvm_v64i32_ty, llvm_i32_ty, llvm_i20_ty, llvm_i20_ty],
     [llvm_anyptr_ty, llvm_v64i32_ty, llvm_i32_ty, llvm_i20_ty, llvm_i20_ty, llvm_i20_ty, llvm_i20_ty, llvm_i20_ty, llvm_i20_ty, llvm_i20_ty],
     [IntrWriteMem, IntrArgMemOnly]>;

def int_aie4_fifo_ld_fill: AIE4FIFO_LD_FILL;
def int_aie4_fifo_ld_pop_512_unaligned: AIE4FIFO_LD_POP_512_Unaligned;
def int_aie4_fifo_ld_pop_1d_512_unaligned: AIE4FIFO_LD_POP_1D_512_Unaligned;
def int_aie4_fifo_ld_pop_2d_512_unaligned: AIE4FIFO_LD_POP_2D_512_Unaligned;
def int_aie4_fifo_ld_pop_3d_512_unaligned: AIE4FIFO_LD_POP_3D_512_Unaligned;
def int_aie4_fifo_ld_pop_1024_unaligned: AIE4FIFO_LD_POP_1024_Unaligned;
def int_aie4_fifo_ld_pop_1d_1024_unaligned: AIE4FIFO_LD_POP_1D_1024_Unaligned;
def int_aie4_fifo_ld_pop_2d_1024_unaligned: AIE4FIFO_LD_POP_2D_1024_Unaligned;
def int_aie4_fifo_ld_pop_3d_1024_unaligned: AIE4FIFO_LD_POP_3D_1024_Unaligned;
def int_aie4_fifo_ld_fillx: AIE4FIFO_LD_FILLX;
def int_aie4_fifo_ld_popx: AIE4FIFO_LD_POPX;
def int_aie4_fifo_ld_popx_1d: AIE4FIFO_LD_POPX_1D;
def int_aie4_fifo_ld_popx_2d: AIE4FIFO_LD_POPX_2D;
def int_aie4_fifo_ld_popx_3d: AIE4FIFO_LD_POPX_3D;
def int_aie4_fifo_ld_pop_ss_32: AIE4FIFO_LD_POP_SS_32;
def int_aie4_fifo_ld_pop_ss_512: AIE4FIFO_LD_POP_SS_512;
def int_aie4_fifo_ld_pop_ss_1024: AIE4FIFO_LD_POP_SS_1024;
def int_aie4_fifo_ld_pop_MXINT8_1152: AIE4FIFO_LD_POP_MXINT8_1152;
def int_aie4_fifo_ld_pop_MXINT8_EBS8_1152: AIE4FIFO_LD_POP_MXINT8_1152;
def int_aie4_fifo_ld_pop_MXFP8_1056: AIE4FIFO_LD_POP_MXFP8_1056;
def int_aie4_fifo_ld_pop_MXFP6_800: AIE4FIFO_LD_POP_MXFP8_1056;
def int_aie4_fifo_ld_pop_MXFP4_544: AIE4FIFO_LD_POP_MXFP8_1056;
def int_aie4_fifo_ld_pop_MX6_1536: AIE4FIFO_LD_POP_MX6_1536;
def int_aie4_fifo_ld_pop_1d_MXINT8_1152: AIE4FIFO_LD_POP_1D_MXINT8_1152;
def int_aie4_fifo_ld_pop_1d_MXINT8_EBS8_1152: AIE4FIFO_LD_POP_1D_MXINT8_1152;
def int_aie4_fifo_ld_pop_1d_MXFP8_1056: AIE4FIFO_LD_POP_1D_MXFP8_1056;
def int_aie4_fifo_ld_pop_1d_MXFP6_800: AIE4FIFO_LD_POP_1D_MXFP8_1056;
def int_aie4_fifo_ld_pop_1d_MXFP4_544: AIE4FIFO_LD_POP_1D_MXFP8_1056;
def int_aie4_fifo_ld_pop_1d_MX6_1536: AIE4FIFO_LD_POP_1D_MX6_1536;
def int_aie4_fifo_ld_pop_2d_MXINT8_1152: AIE4FIFO_LD_POP_2D_MXINT8_1152;
def int_aie4_fifo_ld_pop_2d_MXINT8_EBS8_1152: AIE4FIFO_LD_POP_2D_MXINT8_1152;
def int_aie4_fifo_ld_pop_2d_MXFP8_1056: AIE4FIFO_LD_POP_2D_MXFP8_1056;
def int_aie4_fifo_ld_pop_2d_MXFP6_800: AIE4FIFO_LD_POP_2D_MXFP8_1056;
def int_aie4_fifo_ld_pop_2d_MXFP4_544: AIE4FIFO_LD_POP_2D_MXFP8_1056;
def int_aie4_fifo_ld_pop_2d_MX6_1536: AIE4FIFO_LD_POP_2D_MX6_1536;
def int_aie4_fifo_ld_pop_3d_MXINT8_1152: AIE4FIFO_LD_POP_3D_MXINT8_1152;
def int_aie4_fifo_ld_pop_3d_MXINT8_EBS8_1152: AIE4FIFO_LD_POP_3D_MXINT8_1152;
def int_aie4_fifo_ld_pop_3d_MXFP8_1056: AIE4FIFO_LD_POP_3D_MXFP8_1056;
def int_aie4_fifo_ld_pop_3d_MXFP6_800: AIE4FIFO_LD_POP_3D_MXFP8_1056;
def int_aie4_fifo_ld_pop_3d_MXFP4_544: AIE4FIFO_LD_POP_3D_MXFP8_1056;
def int_aie4_fifo_ld_pop_3d_MX6_1536: AIE4FIFO_LD_POP_3D_MX6_1536;
def int_aie4_fifo_ld_pop_ss_MXINT8_1152: AIE4FIFO_LD_POP_SS_MXINT8_1152;
def int_aie4_fifo_ld_pop_ss_MXINT8_EBS8_1152: AIE4FIFO_LD_POP_SS_MXINT8_1152;
def int_aie4_fifo_ld_pop_ss_MXFP8_1056: AIE4FIFO_LD_POP_SS_MXFP8_1056;
def int_aie4_fifo_ld_pop_ss_MXFP6_800: AIE4FIFO_LD_POP_SS_MXFP8_1056;
def int_aie4_fifo_ld_pop_ss_MXFP4_544: AIE4FIFO_LD_POP_SS_MXFP8_1056;
def int_aie4_fifo_ld_pop_ss_MX6_1536: AIE4FIFO_LD_POP_SS_MX6_1536;
def int_aie4_fifo_fill_ss: AIE4FIFO_FILL_SS;
def int_aie4_fifo_ld_pop_ss_unpack_4x: AIE4FIFO_LD_POP_SS_UNPACK;
def int_aie4_fifo_ld_pop_ss_unpack_8x: AIE4FIFO_LD_POP_SS_UNPACK;

// FIFO Stores
def int_aie4_fifo_st_push_512: AIE4FIFO_ST_PUSH_512;
def int_aie4_fifo_st_push_1024: AIE4FIFO_ST_PUSH_1024;
def int_aie4_fifo_st_push_FP6_192: AIE4FIFO_ST_PUSH_256;
def int_aie4_fifo_st_push_FP6_384: AIE4FIFO_ST_PUSH_512;
def int_aie4_fifo_st_push_MX6_384: AIE4FIFO_ST_PUSH_MX6_384;
def int_aie4_fifo_st_push_MX6_192: AIE4FIFO_ST_PUSH_MX6_192;
def int_aie4_fifo_st_push_MXINT8_576: AIE4FIFO_ST_PUSH_MXINT8_576;
def int_aie4_fifo_st_push_MXINT8_288: AIE4FIFO_ST_PUSH_MXINT8_288;
def int_aie4_fifo_st_push_MXFP8_528: AIE4FIFO_ST_PUSH_MXFP8_528;
def int_aie4_fifo_st_push_MXFP6_400: AIE4FIFO_ST_PUSH_MXFP8_528;
def int_aie4_fifo_st_push_MXFP4_272: AIE4FIFO_ST_PUSH_MXFP8_528;
def int_aie4_fifo_st_push_MXFP8_264: AIE4FIFO_ST_PUSH_MXFP8_264;
def int_aie4_fifo_st_push_MXFP6_200: AIE4FIFO_ST_PUSH_MXFP8_264;
def int_aie4_fifo_st_push_MXFP4_136: AIE4FIFO_ST_PUSH_MXFP8_264;
def int_aie4_fifo_st_flush: AIE4FIFO_ST_FLUSH;
def int_aie4_fifo_st_flush_conv: AIE4FIFO_ST_FLUSH;
def int_aie4_fifo_st_flush_1d: AIE4FIFO_ST_FLUSH_1D;
def int_aie4_fifo_st_flush_1d_conv: AIE4FIFO_ST_FLUSH_1D;
def int_aie4_fifo_st_flush_2d: AIE4FIFO_ST_FLUSH_2D;
def int_aie4_fifo_st_flush_2d_conv: AIE4FIFO_ST_FLUSH_2D;
def int_aie4_fifo_st_flush_3d: AIE4FIFO_ST_FLUSH_3D;
def int_aie4_fifo_st_flush_3d_conv: AIE4FIFO_ST_FLUSH_3D;

// SRS
class AIE4I128V32Acc32I
	 : DefaultAttrsIntrinsic<[llvm_v16i8_ty], [llvm_v32i32_ty, llvm_i32_ty, llvm_i32_ty],
					 [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4I128V16Acc64I
	 : DefaultAttrsIntrinsic<[llvm_v16i8_ty], [llvm_v16i64_ty, llvm_i32_ty, llvm_i32_ty],
					 [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4I1024V32Acc64I
	 : DefaultAttrsIntrinsic<[llvm_v32i32_ty], [llvm_v32i64_ty, llvm_i32_ty, llvm_i32_ty],
					 [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4I1024V64Acc32I
	 : DefaultAttrsIntrinsic<[llvm_v64i16_ty], [llvm_v64i32_ty, llvm_i32_ty, llvm_i32_ty],
					 [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4I256V64Acc32I
	 : DefaultAttrsIntrinsic<[llvm_v32i8_ty], [llvm_v64i32_ty, llvm_i32_ty, llvm_i32_ty],
					 [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4I256V32Acc64I
	 : DefaultAttrsIntrinsic<[llvm_v32i8_ty], [llvm_v32i64_ty, llvm_i32_ty, llvm_i32_ty],
					 [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4V32AccFloatToV32MX6 : DefaultAttrsIntrinsic<[llvm_v4i32_ty, llvm_i32_ty, llvm_i16_ty, llvm_i16_ty],
                                          [llvm_v32f32_ty],
                                          [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4V64AccFloatToV64MX6 : DefaultAttrsIntrinsic<[llvm_v8i32_ty, llvm_v2i32_ty, llvm_i32_ty, llvm_i32_ty],
                                          [llvm_v64f32_ty],
                                          [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4V64AccFloatToV64Bf : DefaultAttrsIntrinsic<[llvm_v64bf16_ty],
                                          [llvm_v64f32_ty],
                                          [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4V16AccFloatToV16Float16 : DefaultAttrsIntrinsic<[llvm_v16f16_ty],
                                          [llvm_v16f32_ty],
                                          [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4V32AccFloatToV32Float16 : DefaultAttrsIntrinsic<[llvm_v32f16_ty],
                                          [llvm_v32f32_ty],
                                          [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4V64AccFloatToV64Float16 : DefaultAttrsIntrinsic<[llvm_v64f16_ty],
                                          [llvm_v64f32_ty],
                                          [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4V32AccFloatToV32Float8 : DefaultAttrsIntrinsic<[llvm_v32i8_ty],
                                          [llvm_v32f32_ty, llvm_i32_ty],
                                          [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4V64AccFloatToV64Float8 : DefaultAttrsIntrinsic<[llvm_v64i8_ty],
                                          [llvm_v64f32_ty, llvm_i32_ty],
                                          [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4V32AccFloatToV32Float4 : DefaultAttrsIntrinsic<[llvm_v32i8_ty],
                                          [llvm_v32f32_ty, llvm_i32_ty],
                                          [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4V64AccFloatToV64Float4 : DefaultAttrsIntrinsic<[llvm_v32i8_ty],
                                          [llvm_v64f32_ty, llvm_i32_ty],
                                          [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4V64Float16ToV64Float8 : DefaultAttrsIntrinsic<[llvm_v64i8_ty],
                                          [llvm_v64f16_ty],
                                          [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4V64Bfloat16ToV64Float8 : DefaultAttrsIntrinsic<[llvm_v64i8_ty],
                                          [llvm_v64bf16_ty, llvm_i32_ty],
                                          [IntrReadMem, IntrInaccessibleMemOnly]>;
// MX type conversion intrinsics - return _BitInt types directly
// v32 variants return: (exp_out, i288_out)
// v64 variants return: (exp_out, i288_out0, i288_out1)
class AIE4V32AccFloatToV32MXInt8 : Intrinsic<[llvm_i32_ty, llvm_i288_ty],
                                          [llvm_v32f32_ty, llvm_i32_ty],
                                          [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4V64AccFloatToV64MXInt8 : Intrinsic<[llvm_v2i32_ty, llvm_i288_ty, llvm_i288_ty],
                                          [llvm_v64f32_ty, llvm_v2i32_ty],
                                          [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4V32AccFloatToV32MXFP8 : Intrinsic<[llvm_i32_ty, llvm_i264_ty],
                                          [llvm_v32f32_ty, llvm_i32_ty],
                                          [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4V64AccFloatToV64MXFP8 : Intrinsic<[llvm_v2i32_ty, llvm_i264_ty, llvm_i264_ty],
                                          [llvm_v64f32_ty, llvm_v2i32_ty],
                                          [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4MaxExpV32AccFloat : DefaultAttrsIntrinsic<[llvm_i32_ty], [llvm_v32f32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4MaxExpV64AccFloat : DefaultAttrsIntrinsic<[llvm_v2i32_ty], [llvm_v64f32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4FloatToFloat8 : DefaultAttrsIntrinsic<[llvm_i32_ty], [llvm_float_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;

def int_aie4_I128_v32_acc32_srs : ClangBuiltin<"__builtin_aie4_I128_v32_acc32_srs">, AIE4I128V32Acc32I;
def int_aie4_I128_v16_acc64_srs : ClangBuiltin<"__builtin_aie4_I128_v16_acc64_srs">, AIE4I128V16Acc64I;
def int_aie4_I256_v16_acc32_srs : ClangBuiltin<"__builtin_aie4_I256_v16_acc32_srs">, AIE2PI256V16Acc32I;
def int_aie4_I256_v16_acc64_srs : ClangBuiltin<"__builtin_aie4_I256_v16_acc64_srs">, AIE2PI256V16Acc64I;
def int_aie4_I256_v32_acc32_srs : ClangBuiltin<"__builtin_aie4_I256_v32_acc32_srs">, AIE2PI256V32Acc32I;
def int_aie4_I256_v8_acc64_srs  : ClangBuiltin<"__builtin_aie4_I256_v8_acc64_srs">, AIE2PI256V8Acc64I;
def int_aie4_I256_v64_acc32_srs  : ClangBuiltin<"__builtin_aie4_I256_v64_acc32_srs">, AIE4I256V64Acc32I;
def int_aie4_I256_v32_acc64_srs  : ClangBuiltin<"__builtin_aie4_I256_v32_acc64_srs">, AIE4I256V32Acc64I;
def int_aie4_I512_v16_acc64_srs : ClangBuiltin<"__builtin_aie4_I512_v16_acc64_srs">, AIE2PI512V16Acc64I;
def int_aie4_I512_v32_acc32_srs : ClangBuiltin<"__builtin_aie4_I512_v32_acc32_srs">, AIE2PI512V32Acc32I;
def int_aie4_I512_v32_acc64_srs : ClangBuiltin<"__builtin_aie4_I512_v32_acc64_srs">, AIE2PI512V32Acc64I;
def int_aie4_I512_v64_acc32_srs : ClangBuiltin<"__builtin_aie4_I512_v64_acc32_srs">, AIE2PI512V64Acc32I;
def int_aie4_I1024_v32_acc64_srs : ClangBuiltin<"__builtin_aie4_I1024_v32_acc64_srs">, AIE4I1024V32Acc64I;
def int_aie4_I1024_v64_acc32_srs : ClangBuiltin<"__builtin_aie4_I1024_v64_acc32_srs">, AIE4I1024V64Acc32I;

def int_aie4_v32accfloat_to_v32mx6 : AIE4V32AccFloatToV32MX6;
def int_aie4_v32accfloat_to_v32mx6b : AIE4V32AccFloatToV32MX6;
def int_aie4_v64accfloat_to_v64mx6 : AIE4V64AccFloatToV64MX6;
def int_aie4_v64accfloat_to_v64mx6b : AIE4V64AccFloatToV64MX6;

def int_aie4_v16accfloat_to_v16bfloat16 : ClangBuiltin<"__builtin_aie4_v16accfloat_to_v16bfloat16">, AIE2PV16AccFloatToV16Bf;
def int_aie4_v32accfloat_to_v32bfloat16 : ClangBuiltin<"__builtin_aie4_v32accfloat_to_v32bfloat16">, AIE2PV32AccFloatToV32Bf;
def int_aie4_v64accfloat_to_v64bfloat16 : ClangBuiltin<"__builtin_aie4_v64accfloat_to_v64bfloat16">, AIE4V64AccFloatToV64Bf;
def int_aie4_v16accfloat_to_v16float16 : ClangBuiltin<"__builtin_aie4_v16accfloat_to_v16float16">, AIE4V16AccFloatToV16Float16;
def int_aie4_v32accfloat_to_v32float16 : ClangBuiltin<"__builtin_aie4_v32accfloat_to_v32float16">, AIE4V32AccFloatToV32Float16;
def int_aie4_v64accfloat_to_v64float16 : ClangBuiltin<"__builtin_aie4_v64accfloat_to_v64float16">, AIE4V64AccFloatToV64Float16;

def int_aie4_v32accfloat_to_v32float8 : ClangBuiltin<"__builtin_aie4_v32accfloat_to_v32float8">, AIE4V32AccFloatToV32Float8;
def int_aie4_v64accfloat_to_v64float8 : ClangBuiltin<"__builtin_aie4_v64accfloat_to_v64float8">, AIE4V64AccFloatToV64Float8;
def int_aie4_v32accfloat_to_v32float6 : ClangBuiltin<"__builtin_aie4_v32accfloat_to_v32float6">, AIE4V32AccFloatToV32Float8;
def int_aie4_v64accfloat_to_v64float6 : ClangBuiltin<"__builtin_aie4_v64accfloat_to_v64float6">, AIE4V64AccFloatToV64Float8;
def int_aie4_v32accfloat_to_v32float4 : ClangBuiltin<"__builtin_aie4_v32accfloat_to_v32float4">, AIE4V32AccFloatToV32Float4;
def int_aie4_v64accfloat_to_v64float4 : ClangBuiltin<"__builtin_aie4_v64accfloat_to_v64float4">, AIE4V64AccFloatToV64Float4;

def int_aie4_v64float16_to_v64float8 : ClangBuiltin<"__builtin_aie4_v64float16_to_v64float8">, AIE4V64Float16ToV64Float8;
def int_aie4_v64bfloat16_to_v64float8 : ClangBuiltin<"__builtin_aie4_v64bfloat16_to_v64float8">, AIE4V64Bfloat16ToV64Float8;

// float to int
// v32float -> vNintM conversions
class AIE4V32FloatToV32Int32 : DefaultAttrsIntrinsic<[llvm_v32i32_ty], [llvm_v32f32_ty, llvm_i32_ty, llvm_i32_ty],
                                         [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4V32FloatToV32Int16 : DefaultAttrsIntrinsic<[llvm_v32i16_ty], [llvm_v32f32_ty, llvm_i32_ty, llvm_i32_ty],
                                         [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4V32FloatToV32Int8 : DefaultAttrsIntrinsic<[llvm_v32i8_ty], [llvm_v32f32_ty, llvm_i32_ty, llvm_i32_ty],
                                        [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4V32FloatToV32Int4 : DefaultAttrsIntrinsic<[llvm_v16i8_ty], [llvm_v32f32_ty, llvm_i32_ty, llvm_i32_ty],
                                        [IntrReadMem, IntrInaccessibleMemOnly]>;

// v16float -> vNintM conversions
class AIE4V16FloatToV16Int32 : DefaultAttrsIntrinsic<[llvm_v16i32_ty], [llvm_v16f32_ty, llvm_i32_ty, llvm_i32_ty],
                                         [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4V16FloatToV16Int16 : DefaultAttrsIntrinsic<[llvm_v16i16_ty], [llvm_v16f32_ty, llvm_i32_ty, llvm_i32_ty],
                                         [IntrReadMem, IntrInaccessibleMemOnly]>;

// v64float16 -> vNintM conversions
class AIE4V64Float16ToV64Int16 : DefaultAttrsIntrinsic<[llvm_v64i16_ty], [llvm_v64f16_ty, llvm_i32_ty, llvm_i32_ty],
                                           [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4V64Float16ToV64Int8 : DefaultAttrsIntrinsic<[llvm_v64i8_ty], [llvm_v64f16_ty, llvm_i32_ty, llvm_i32_ty],
                                          [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4V64Float16ToV64Int4 : DefaultAttrsIntrinsic<[llvm_v32i8_ty], [llvm_v64f16_ty, llvm_i32_ty, llvm_i32_ty],
                                          [IntrReadMem, IntrInaccessibleMemOnly]>;

// v32float16 -> vNintM conversions
class AIE4V32Float16ToV32Int16 : DefaultAttrsIntrinsic<[llvm_v32i16_ty], [llvm_v32f16_ty, llvm_i32_ty, llvm_i32_ty],
                                           [IntrReadMem, IntrInaccessibleMemOnly]>;

// v64bfloat16 -> vNintM conversions
class AIE4V64BFloat16ToV64Int16 : DefaultAttrsIntrinsic<[llvm_v64i16_ty], [llvm_v64bf16_ty, llvm_i32_ty, llvm_i32_ty],
                                            [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4V64BFloat16ToV64Int8 : DefaultAttrsIntrinsic<[llvm_v64i8_ty], [llvm_v64bf16_ty, llvm_i32_ty, llvm_i32_ty],
                                           [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4V64BFloat16ToV64Int4 : DefaultAttrsIntrinsic<[llvm_v32i8_ty], [llvm_v64bf16_ty, llvm_i32_ty, llvm_i32_ty],
                                           [IntrReadMem, IntrInaccessibleMemOnly]>;

// v32bfloat16 -> vNintM conversions
class AIE4V32BFloat16ToV32Int16 : DefaultAttrsIntrinsic<[llvm_v32i16_ty], [llvm_v32bf16_ty, llvm_i32_ty, llvm_i32_ty],
                                            [IntrReadMem, IntrInaccessibleMemOnly]>;

def int_aie4_v32float_to_v32int32 : ClangBuiltin<"__builtin_aie4_v32float_to_v32int32">, AIE4V32FloatToV32Int32;
def int_aie4_v32float_to_v32int16 : ClangBuiltin<"__builtin_aie4_v32float_to_v32int16">, AIE4V32FloatToV32Int16;
def int_aie4_v32float_to_v32int8 : ClangBuiltin<"__builtin_aie4_v32float_to_v32int8">, AIE4V32FloatToV32Int8;
def int_aie4_v32float_to_v32int4 : ClangBuiltin<"__builtin_aie4_v32float_to_v32int4">, AIE4V32FloatToV32Int4;

def int_aie4_v16float_to_v16int32 : ClangBuiltin<"__builtin_aie4_v16float_to_v16int32">, AIE4V16FloatToV16Int32;
def int_aie4_v16float_to_v16int16 : ClangBuiltin<"__builtin_aie4_v16float_to_v16int16">, AIE4V16FloatToV16Int16;

def int_aie4_v64float16_to_v64int16 : ClangBuiltin<"__builtin_aie4_v64float16_to_v64int16">, AIE4V64Float16ToV64Int16;
def int_aie4_v64float16_to_v64int8 : ClangBuiltin<"__builtin_aie4_v64float16_to_v64int8">, AIE4V64Float16ToV64Int8;
def int_aie4_v64float16_to_v64int4 : ClangBuiltin<"__builtin_aie4_v64float16_to_v64int4">, AIE4V64Float16ToV64Int4;

def int_aie4_v32float16_to_v32int16 : ClangBuiltin<"__builtin_aie4_v32float16_to_v32int16">, AIE4V32Float16ToV32Int16;

def int_aie4_v64bfloat16_to_v64int16 : ClangBuiltin<"__builtin_aie4_v64bfloat16_to_v64int16">, AIE4V64BFloat16ToV64Int16;
def int_aie4_v64bfloat16_to_v64int8 : ClangBuiltin<"__builtin_aie4_v64bfloat16_to_v64int8">, AIE4V64BFloat16ToV64Int8;
def int_aie4_v64bfloat16_to_v64int4 : ClangBuiltin<"__builtin_aie4_v64bfloat16_to_v64int4">, AIE4V64BFloat16ToV64Int4;

def int_aie4_v32bfloat16_to_v32int16 : ClangBuiltin<"__builtin_aie4_v32bfloat16_to_v32int16">, AIE4V32BFloat16ToV32Int16;

// One intrinsic per exponent block size: the block size is not encoded in the
// instruction but in the crF2BConvEBS control register, which instruction
// selection programs from the intrinsic that is used.
def int_aie4_v32accfloat_to_v32mxint8_ebs8 : AIE4V32AccFloatToV32MXInt8;
def int_aie4_v64accfloat_to_v64mxint8_ebs8 : AIE4V64AccFloatToV64MXInt8;
def int_aie4_v32accfloat_to_v32mxint8_ebs16 : AIE4V32AccFloatToV32MXInt8;
def int_aie4_v64accfloat_to_v64mxint8_ebs16 : AIE4V64AccFloatToV64MXInt8;
def int_aie4_v32accfloat_to_v32mxint8_ebs32 : AIE4V32AccFloatToV32MXInt8;
def int_aie4_v64accfloat_to_v64mxint8_ebs32 : AIE4V64AccFloatToV64MXInt8;

def int_aie4_v32accfloat_to_v32mxfp8 : AIE4V32AccFloatToV32MXFP8;
def int_aie4_v64accfloat_to_v64mxfp8 : AIE4V64AccFloatToV64MXFP8;
def int_aie4_v32accfloat_to_v32mxfp6 : AIE4V32AccFloatToV32MXFP8;
def int_aie4_v64accfloat_to_v64mxfp6 : AIE4V64AccFloatToV64MXFP8;
def int_aie4_v32accfloat_to_v32mxfp4 : AIE4V32AccFloatToV32MXFP8;
def int_aie4_v64accfloat_to_v64mxfp4 : AIE4V64AccFloatToV64MXFP8;

def int_aie4_float_to_fp8: ClangBuiltin<"__builtin_aie4_float8_to_fp8">, AIE4FloatToFloat8;

def int_aie4_max_exp_v32mxint8_v32accfloat : ClangBuiltin<"__builtin_aie4_max_exp_v32mxint8_v32accfloat">, AIE4MaxExpV32AccFloat;
def int_aie4_max_exp_v64mxint8_v64accfloat : ClangBuiltin<"__builtin_aie4_max_exp_v64mxint8_v64accfloat">, AIE4MaxExpV64AccFloat;
def int_aie4_max_exp_v32mxfp8_v32accfloat : ClangBuiltin<"__builtin_aie4_max_exp_v32mxfp8_v32accfloat">, AIE4MaxExpV32AccFloat;
def int_aie4_max_exp_v64mxfp8_v64accfloat : ClangBuiltin<"__builtin_aie4_max_exp_v64mxfp8_v64accfloat">, AIE4MaxExpV64AccFloat;
def int_aie4_max_exp_v32mxfp6_v32accfloat : ClangBuiltin<"__builtin_aie4_max_exp_v32mxfp6_v32accfloat">, AIE4MaxExpV32AccFloat;
def int_aie4_max_exp_v64mxfp6_v64accfloat : ClangBuiltin<"__builtin_aie4_max_exp_v64mxfp6_v64accfloat">, AIE4MaxExpV64AccFloat;
def int_aie4_max_exp_v32mxfp4_v32accfloat : ClangBuiltin<"__builtin_aie4_max_exp_v32mxfp4_v32accfloat">, AIE4MaxExpV32AccFloat;
def int_aie4_max_exp_v64mxfp4_v64accfloat : ClangBuiltin<"__builtin_aie4_max_exp_v64mxfp4_v64accfloat">, AIE4MaxExpV64AccFloat;

// Accumulator Matrix Intrinsics.
class AIE4M32X64ACC32V64ACC32EXT
    : DefaultAttrsIntrinsic<[llvm_v64i32_ty], [llvm_v2048i32_ty, llvm_i32_ty], [IntrNoMem]>;
def int_aie4_m32x64acc32_v64acc32_ext
    : ClangBuiltin<"__builtin_aie4_m32x64acc32_v64acc32_ext">, AIE4M32X64ACC32V64ACC32EXT;

class AIE4M32X64ACC32V64ACC32UPD
    : DefaultAttrsIntrinsic<[llvm_v2048i32_ty], [llvm_v2048i32_ty, llvm_v64i32_ty, llvm_i32_ty], [IntrNoMem]>;

def int_aie4_m32x64acc32_v64acc32_upd
    : ClangBuiltin<"__builtin_aie4_m32x64acc32_v64acc32_upd">, AIE4M32X64ACC32V64ACC32UPD;


class AIE4IntV32Int : DefaultAttrsIntrinsic<[llvm_i32_ty], [llvm_v32i32_ty], [IntrNoMem]>;
class AIE4FloatV32Float : DefaultAttrsIntrinsic<[llvm_float_ty], [llvm_v32f32_ty], [IntrNoMem]>;
class AIE4IntV32Float : DefaultAttrsIntrinsic<[llvm_i32_ty], [llvm_v32f32_ty], [IntrNoMem]>;
class AIE4IntV32IntScl : DefaultAttrsIntrinsic<[llvm_i32_ty], [llvm_v32i32_ty, llvm_i32_ty], [IntrNoMem]>;
class AIE4FloatV32FloatScl : DefaultAttrsIntrinsic<[llvm_float_ty], [llvm_v32f32_ty, llvm_float_ty], [IntrNoMem]>;

def int_aie4_min_reduce_I1024 : ClangBuiltin<"__builtin_aie4_min_reduce_I1024">, AIE4IntV32IntScl;
def int_aie4_min_reduce_FP1024 : ClangBuiltin<"__builtin_aie4_min_reduce_FP1024">, AIE4FloatV32Float;
def int_aie4_min_reduce_FP1024_scl : ClangBuiltin<"__builtin_aie4_min_reduce_FP1024_scl">, AIE4FloatV32FloatScl;

def int_aie4_max_reduce_I1024 : ClangBuiltin<"__builtin_aie4_max_reduce_I1024">, AIE4IntV32IntScl;
def int_aie4_max_reduce_FP1024 : ClangBuiltin<"__builtin_aie4_max_reduce_FP1024">, AIE4FloatV32Float;
def int_aie4_max_reduce_FP1024_scl : ClangBuiltin<"__builtin_aie4_max_reduce_FP1024_scl">, AIE4FloatV32FloatScl;

def int_aie4_add_reduce_I1024 : ClangBuiltin<"__builtin_aie4_add_reduce_I1024">, AIE4IntV32IntScl;
def int_aie4_add_reduce_FP1024 : ClangBuiltin<"__builtin_aie4_add_reduce_FP1024">, AIE4FloatV32Float;
def int_aie4_add_reduce_FP1024_scl : ClangBuiltin<"__builtin_aie4_add_reduce_FP1024_scl">, AIE4FloatV32FloatScl;

def int_aie4_abs_min_reduce_I1024 : ClangBuiltin<"__builtin_aie4_abs_min_reduce_I1024">, AIE4IntV32IntScl;
def int_aie4_abs_min_reduce_FP1024 : ClangBuiltin<"__builtin_aie4_abs_min_reduce_FP1024">, AIE4FloatV32Float;
def int_aie4_abs_min_reduce_FP1024_scl : ClangBuiltin<"__builtin_aie4_abs_min_reduce_FP1024_scl">, AIE4FloatV32FloatScl;

def int_aie4_abs_max_reduce_I1024 : ClangBuiltin<"__builtin_aie4_abs_max_reduce_I1024">, AIE4IntV32IntScl;
def int_aie4_abs_max_reduce_FP1024 : ClangBuiltin<"__builtin_aie4_abs_max_reduce_FP1024">, AIE4FloatV32Float;
def int_aie4_abs_max_reduce_FP1024_scl : ClangBuiltin<"__builtin_aie4_abs_max_reduce_FP1024_scl">, AIE4FloatV32FloatScl;

def int_aie4_arg_min_I1024 : ClangBuiltin<"__builtin_aie4_arg_min_I1024">, AIE4IntV32Int;
def int_aie4_arg_max_I1024 : ClangBuiltin<"__builtin_aie4_arg_max_I1024">, AIE4IntV32Int;

def int_aie4_arg_min_FP1024 : ClangBuiltin<"__builtin_aie4_arg_min_FP1024">, AIE4IntV32Float;
def int_aie4_arg_max_FP1024 : ClangBuiltin<"__builtin_aie4_arg_max_FP1024">, AIE4IntV32Float;

// Loop-versioning trip-count guard threshold. See IntrinsicsAIE2.td.
def int_aie4_loop_version_threshold : AIELoopVersionThreshold;

} // TargetPrefix = "aie4"
