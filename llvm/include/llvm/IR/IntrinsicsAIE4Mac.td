//===- IntrinsicsAIE4Mac.td - Defines AIE4 intrinsics ------*- tablegen -*-===//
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

/// mac-mul class.
//add.f
class AIE4_ADD_FP32
    : DefaultAttrsIntrinsic<[llvm_float_ty],
                            [llvm_float_ty, llvm_float_ty],
                            [IntrReadMem, IntrInaccessibleMemOnly]>;
//vmul.f, vnegmul.f
class AIE4_BF16_I1024_BF16_BF16_I1024_MUL_EWISE_64B
    : DefaultAttrsIntrinsic<[llvm_v64bf16_ty],
                            [llvm_v64bf16_ty, llvm_bfloat_ty, llvm_i32_ty],
                            [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_BF16_I1024_BF16_BF16_I1024_NEGMUL_EWISE_64B
    : DefaultAttrsIntrinsic<[llvm_v64bf16_ty],
                            [llvm_v64bf16_ty, llvm_bfloat_ty, llvm_i32_ty],
                            [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_BF16_I1024_BF16_FP16_I1024_MUL_EWISE_64
    : DefaultAttrsIntrinsic<[llvm_v64f16_ty],
                            [llvm_v64bf16_ty, llvm_bfloat_ty, llvm_i32_ty],
                            [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_BF16_I1024_BF16_FP16_I1024_NEGMUL_EWISE_64
    : DefaultAttrsIntrinsic<[llvm_v64f16_ty],
                            [llvm_v64bf16_ty, llvm_bfloat_ty, llvm_i32_ty],
                            [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_BF16_I1024_BF16_I1024_BF16_I1024_MUL_EWISE_64B
    : DefaultAttrsIntrinsic<[llvm_v64bf16_ty], [llvm_v64bf16_ty, llvm_v64bf16_ty, llvm_i32_ty],
                            [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_BF16_I1024_BF16_I1024_BF16_I1024_NEGMUL_EWISE_64B
    : DefaultAttrsIntrinsic<[llvm_v64bf16_ty], [llvm_v64bf16_ty, llvm_v64bf16_ty, llvm_i32_ty],
                            [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_BF16_I1024_BF16_I1024_FP16_I1024_MUL_EWISE_64
    : DefaultAttrsIntrinsic<[llvm_v64f16_ty], [llvm_v64bf16_ty, llvm_v64bf16_ty, llvm_i32_ty],
                            [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_BF16_I1024_BF16_I1024_FP16_I1024_NEGMUL_EWISE_64
    : DefaultAttrsIntrinsic<[llvm_v64f16_ty], [llvm_v64bf16_ty, llvm_v64bf16_ty, llvm_i32_ty],
                            [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_BF16_I1024_FP16_BF16_I1024_MUL_EWISE_64B
    : DefaultAttrsIntrinsic<[llvm_v64bf16_ty], [llvm_v64bf16_ty, llvm_f16_ty, llvm_i32_ty],
                            [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_BF16_I1024_FP16_BF16_I1024_NEGMUL_EWISE_64B
    : DefaultAttrsIntrinsic<[llvm_v64bf16_ty], [llvm_v64bf16_ty, llvm_f16_ty, llvm_i32_ty],
                            [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_BF16_I1024_FP16_FP16_I1024_MUL_EWISE_64
    : DefaultAttrsIntrinsic<[llvm_v64f16_ty], [llvm_v64bf16_ty, llvm_f16_ty, llvm_i32_ty],
                            [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_BF16_I1024_FP16_FP16_I1024_NEGMUL_EWISE_64
    : DefaultAttrsIntrinsic<[llvm_v64f16_ty], [llvm_v64bf16_ty, llvm_f16_ty, llvm_i32_ty],
                            [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_BF16_I1024_FP16_I1024_BF16_I1024_MUL_EWISE_64B
    : DefaultAttrsIntrinsic<[llvm_v64bf16_ty], [llvm_v64bf16_ty, llvm_v64f16_ty, llvm_i32_ty],
                            [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_BF16_I1024_FP16_I1024_BF16_I1024_NEGMUL_EWISE_64B
    : DefaultAttrsIntrinsic<[llvm_v64bf16_ty], [llvm_v64bf16_ty, llvm_v64f16_ty, llvm_i32_ty],
                            [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_BF16_I1024_FP16_I1024_FP16_I1024_MUL_EWISE_64
    : DefaultAttrsIntrinsic<[llvm_v64f16_ty], [llvm_v64bf16_ty, llvm_v64f16_ty, llvm_i32_ty],
                            [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_BF16_I1024_FP16_I1024_FP16_I1024_NEGMUL_EWISE_64
    : DefaultAttrsIntrinsic<[llvm_v64f16_ty], [llvm_v64bf16_ty, llvm_v64f16_ty, llvm_i32_ty],
                            [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_BF16_I512_ACC2048_MMAC
    : DefaultAttrsIntrinsic<[llvm_v64f32_ty], [llvm_v64f32_ty, llvm_v32bf16_ty, llvm_i32_ty],
                            [IntrReadMem, IntrInaccessibleMemOnly]>;
//vmac.f, vmsc.f
class AIE4_BF16_I512_BF16_ACC1024_FP_MAC_EWISE
    : DefaultAttrsIntrinsic<[llvm_v32f32_ty], [llvm_v32bf16_ty, llvm_bfloat_ty, llvm_v32f32_ty, llvm_i32_ty],
                            [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_BF16_I512_BF16_ACC1024_FP_MSC_EWISE
    : DefaultAttrsIntrinsic<[llvm_v32f32_ty], [llvm_v32bf16_ty, llvm_bfloat_ty, llvm_v32f32_ty, llvm_i32_ty],
                            [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_BF16_I512_BF16_ACC1024_FP_MUL_EWISE
    : DefaultAttrsIntrinsic<[llvm_v32f32_ty], [llvm_v32bf16_ty, llvm_bfloat_ty, llvm_i32_ty],
                            [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_BF16_I512_BF16_ACC1024_FP_NEGMUL_EWISE
    : DefaultAttrsIntrinsic<[llvm_v32f32_ty], [llvm_v32bf16_ty, llvm_bfloat_ty, llvm_i32_ty],
                            [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_BF16_I512_BF16_I512_ACC1024_FP_MAC_EWISE
    : DefaultAttrsIntrinsic<[llvm_v32f32_ty], [llvm_v32bf16_ty, llvm_v32bf16_ty, llvm_v32f32_ty, llvm_i32_ty],
                            [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_BF16_I512_BF16_I512_ACC1024_FP_MSC_EWISE
    : DefaultAttrsIntrinsic<[llvm_v32f32_ty], [llvm_v32bf16_ty, llvm_v32bf16_ty, llvm_v32f32_ty, llvm_i32_ty],
                            [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_BF16_I512_BF16_I512_ACC1024_FP_MUL_EWISE
    : DefaultAttrsIntrinsic<[llvm_v32f32_ty], [llvm_v32bf16_ty, llvm_v32bf16_ty, llvm_i32_ty],
                            [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_BF16_I512_BF16_I512_ACC1024_FP_NEGMUL_EWISE
    : DefaultAttrsIntrinsic<[llvm_v32f32_ty], [llvm_v32bf16_ty, llvm_v32bf16_ty, llvm_i32_ty],
                            [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_BF16_I512_FP16_ACC1024_FP_MAC_EWISE
    : DefaultAttrsIntrinsic<[llvm_v32f32_ty], [llvm_v32bf16_ty, llvm_f16_ty, llvm_v32f32_ty, llvm_i32_ty],
                            [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_BF16_I512_FP16_ACC1024_FP_MSC_EWISE
    : DefaultAttrsIntrinsic<[llvm_v32f32_ty], [llvm_v32bf16_ty, llvm_f16_ty, llvm_v32f32_ty, llvm_i32_ty],
                            [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_BF16_I512_FP16_ACC1024_FP_MUL_EWISE
    : DefaultAttrsIntrinsic<[llvm_v32f32_ty], [llvm_v32bf16_ty, llvm_f16_ty, llvm_i32_ty],
                            [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_BF16_I512_FP16_ACC1024_FP_NEGMUL_EWISE
    : DefaultAttrsIntrinsic<[llvm_v32f32_ty], [llvm_v32bf16_ty, llvm_f16_ty, llvm_i32_ty],
                            [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_BF16_I512_FP16_I512_ACC1024_FP_MAC_EWISE
    : DefaultAttrsIntrinsic<[llvm_v32f32_ty], [llvm_v32bf16_ty, llvm_v32f16_ty, llvm_v32f32_ty, llvm_i32_ty],
                            [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_BF16_I512_FP16_I512_ACC1024_FP_MSC_EWISE
    : DefaultAttrsIntrinsic<[llvm_v32f32_ty], [llvm_v32bf16_ty, llvm_v32f16_ty, llvm_v32f32_ty, llvm_i32_ty],
                            [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_BF16_I512_FP16_I512_ACC1024_FP_MUL_EWISE
    : DefaultAttrsIntrinsic<[llvm_v32f32_ty], [llvm_v32bf16_ty, llvm_v32f16_ty, llvm_i32_ty],
                            [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_BF16_I512_FP16_I512_ACC1024_FP_NEGMUL_EWISE
    : DefaultAttrsIntrinsic<[llvm_v32f32_ty], [llvm_v32bf16_ty, llvm_v32f16_ty, llvm_i32_ty],
                            [IntrReadMem, IntrInaccessibleMemOnly]>;

// The following six intrinsics write to either the f_za or za matrix registers, 
// which are implicit. To prevent the optimizer from reordering or eliminating them, 
// we must mark them with [IntrWriteMem, IntrInaccessibleMemOnly].
// Since these intrinsics take no parameters and return void, without this attribute 
// they could otherwise be treated as dead code.

class AIE4_EXPAND_F8X8_8X8
    : DefaultAttrsIntrinsic<[], [llvm_v64i8_ty], [IntrWriteMem, IntrInaccessibleMemOnly]>;
class AIE4_EXPAND_FCONVO_PH0
    : DefaultAttrsIntrinsic<[], [llvm_v128i8_ty], [IntrWriteMem, IntrInaccessibleMemOnly]>;
class AIE4_EXPAND_FCONVO_PH1
    : DefaultAttrsIntrinsic<[], [llvm_v64i8_ty], [IntrWriteMem, IntrInaccessibleMemOnly]>;
class AIE4_EXPAND_I8X8_8X8
    : DefaultAttrsIntrinsic<[], [llvm_v64i8_ty], [IntrWriteMem, IntrInaccessibleMemOnly]>;
class AIE4_EXPAND_ICONVO_PH0
    : DefaultAttrsIntrinsic<[], [llvm_v128i8_ty], [IntrWriteMem, IntrInaccessibleMemOnly]>;
class AIE4_EXPAND_ICONVO_PH1
    : DefaultAttrsIntrinsic<[], [llvm_v64i8_ty], [IntrWriteMem, IntrInaccessibleMemOnly]>;
class AIE4_VMOV_TO_Q_ROW
    : DefaultAttrsIntrinsic<[], [llvm_i32_ty, llvm_v32i32_ty],
                            [IntrWriteMem, IntrInaccessibleMemOnly,
                             ImmArg<ArgIndex<0>>]>;
class AIE4_FP16_I1024_BF16_BF16_I1024_MUL_EWISE_64B
    : DefaultAttrsIntrinsic<[llvm_v64bf16_ty], [llvm_v64f16_ty, llvm_bfloat_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_FP16_I1024_BF16_BF16_I1024_NEGMUL_EWISE_64B
    : DefaultAttrsIntrinsic<[llvm_v64bf16_ty], [llvm_v64f16_ty, llvm_bfloat_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_FP16_I1024_BF16_FP16_I1024_MUL_EWISE_64
    : DefaultAttrsIntrinsic<[llvm_v64f16_ty], [llvm_v64f16_ty, llvm_bfloat_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_FP16_I1024_BF16_FP16_I1024_NEGMUL_EWISE_64
    : DefaultAttrsIntrinsic<[llvm_v64f16_ty], [llvm_v64f16_ty, llvm_bfloat_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_FP16_I1024_BF16_I1024_BF16_I1024_MUL_EWISE_64B
    : DefaultAttrsIntrinsic<[llvm_v64bf16_ty], [llvm_v64f16_ty, llvm_v64bf16_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_FP16_I1024_BF16_I1024_BF16_I1024_NEGMUL_EWISE_64B
    : DefaultAttrsIntrinsic<[llvm_v64bf16_ty], [llvm_v64f16_ty, llvm_v64bf16_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_FP16_I1024_BF16_I1024_FP16_I1024_MUL_EWISE_64
    : DefaultAttrsIntrinsic<[llvm_v64f16_ty], [llvm_v64f16_ty, llvm_v64bf16_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_FP16_I1024_BF16_I1024_FP16_I1024_NEGMUL_EWISE_64
    : DefaultAttrsIntrinsic<[llvm_v64f16_ty], [llvm_v64f16_ty, llvm_v64bf16_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_FP16_I1024_FP16_BF16_I1024_MUL_EWISE_64B
    : DefaultAttrsIntrinsic<[llvm_v64bf16_ty], [llvm_v64f16_ty, llvm_f16_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_FP16_I1024_FP16_BF16_I1024_NEGMUL_EWISE_64B
    : DefaultAttrsIntrinsic<[llvm_v64bf16_ty], [llvm_v64f16_ty, llvm_f16_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_FP16_I1024_FP16_FP16_I1024_MUL_EWISE_64
    : DefaultAttrsIntrinsic<[llvm_v64f16_ty], [llvm_v64f16_ty, llvm_f16_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_FP16_I1024_FP16_FP16_I1024_NEGMUL_EWISE_64
    : DefaultAttrsIntrinsic<[llvm_v64f16_ty], [llvm_v64f16_ty, llvm_f16_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_FP16_I1024_FP16_I1024_BF16_I1024_MUL_EWISE_64B
    : DefaultAttrsIntrinsic<[llvm_v64bf16_ty], [llvm_v64f16_ty, llvm_v64f16_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_FP16_I1024_FP16_I1024_BF16_I1024_NEGMUL_EWISE_64B
    : DefaultAttrsIntrinsic<[llvm_v64bf16_ty], [llvm_v64f16_ty, llvm_v64f16_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_FP16_I1024_FP16_I1024_FP16_I1024_MUL_EWISE_64
    : DefaultAttrsIntrinsic<[llvm_v64f16_ty], [llvm_v64f16_ty, llvm_v64f16_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_FP16_I1024_FP16_I1024_FP16_I1024_NEGMUL_EWISE_64
    : DefaultAttrsIntrinsic<[llvm_v64f16_ty], [llvm_v64f16_ty, llvm_v64f16_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_FP16_I512_BF16_ACC1024_FP_MAC_EWISE
    : DefaultAttrsIntrinsic<[llvm_v32f32_ty], [llvm_v32f16_ty, llvm_bfloat_ty, llvm_v32f32_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_FP16_I512_BF16_ACC1024_FP_MSC_EWISE
    : DefaultAttrsIntrinsic<[llvm_v32f32_ty], [llvm_v32f16_ty, llvm_bfloat_ty, llvm_v32f32_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_FP16_I512_BF16_ACC1024_FP_MUL_EWISE
    : DefaultAttrsIntrinsic<[llvm_v32f32_ty], [llvm_v32f16_ty, llvm_bfloat_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_FP16_I512_BF16_ACC1024_FP_NEGMUL_EWISE
    : DefaultAttrsIntrinsic<[llvm_v32f32_ty], [llvm_v32f16_ty, llvm_bfloat_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_FP16_I512_BF16_I512_ACC1024_FP_MAC_EWISE
    : DefaultAttrsIntrinsic<[llvm_v32f32_ty], [llvm_v32f16_ty, llvm_v32bf16_ty, llvm_v32f32_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_FP16_I512_BF16_I512_ACC1024_FP_MSC_EWISE
    : DefaultAttrsIntrinsic<[llvm_v32f32_ty], [llvm_v32f16_ty, llvm_v32bf16_ty, llvm_v32f32_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_FP16_I512_BF16_I512_ACC1024_FP_MUL_EWISE
    : DefaultAttrsIntrinsic<[llvm_v32f32_ty], [llvm_v32f16_ty, llvm_v32bf16_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_FP16_I512_BF16_I512_ACC1024_FP_NEGMUL_EWISE
    : DefaultAttrsIntrinsic<[llvm_v32f32_ty], [llvm_v32f16_ty, llvm_v32bf16_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_FP16_I512_BF16_I512_FP32_ACC1024_FP_MAC_EWISE
    : DefaultAttrsIntrinsic<[llvm_v32f32_ty], [llvm_v32f16_ty, llvm_v32bf16_ty, llvm_float_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_FP16_I512_BF16_I512_FP32_ACC1024_FP_MSC_EWISE
    : DefaultAttrsIntrinsic<[llvm_v32f32_ty], [llvm_v32f16_ty, llvm_v32bf16_ty, llvm_float_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_FP16_I512_FP16_ACC1024_FP_MAC_EWISE
    : DefaultAttrsIntrinsic<[llvm_v32f32_ty], [llvm_v32f16_ty, llvm_f16_ty, llvm_v32f32_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_FP16_I512_FP16_ACC1024_FP_MSC_EWISE
    : DefaultAttrsIntrinsic<[llvm_v32f32_ty], [llvm_v32f16_ty, llvm_f16_ty, llvm_v32f32_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_FP16_I512_FP16_ACC1024_FP_MUL_EWISE
    : DefaultAttrsIntrinsic<[llvm_v32f32_ty], [llvm_v32f16_ty, llvm_f16_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_FP16_I512_FP16_ACC1024_FP_NEGMUL_EWISE
    : DefaultAttrsIntrinsic<[llvm_v32f32_ty], [llvm_v32f16_ty, llvm_f16_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_FP16_I512_FP16_I512_ACC1024_FP_MAC_EWISE
    : DefaultAttrsIntrinsic<[llvm_v32f32_ty], [llvm_v32f16_ty, llvm_v32f16_ty, llvm_v32f32_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_FP16_I512_FP16_I512_ACC1024_FP_MSC_EWISE
    : DefaultAttrsIntrinsic<[llvm_v32f32_ty], [llvm_v32f16_ty, llvm_v32f16_ty, llvm_v32f32_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_FP16_I512_FP16_I512_ACC1024_FP_MUL_EWISE
    : DefaultAttrsIntrinsic<[llvm_v32f32_ty], [llvm_v32f16_ty, llvm_v32f16_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_FP16_I512_FP16_I512_ACC1024_FP_NEGMUL_EWISE
    : DefaultAttrsIntrinsic<[llvm_v32f32_ty], [llvm_v32f16_ty, llvm_v32f16_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_FP16_I512_FP16_I512_FP32_ACC1024_FP_MAC_EWISE
    : DefaultAttrsIntrinsic<[llvm_v32f32_ty], [llvm_v32f16_ty, llvm_v32f16_ty, llvm_float_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_FP16_I512_FP16_I512_FP32_ACC1024_FP_MSC_EWISE
    : DefaultAttrsIntrinsic<[llvm_v32f32_ty], [llvm_v32f16_ty, llvm_v32f16_ty, llvm_float_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;

//mmac.f
class AIE4_FP8_I1024_ACC2048_MAC_C
    : DefaultAttrsIntrinsic<[llvm_v64f32_ty], [llvm_v64f32_ty, llvm_v128i8_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_FP8_I1024_ACC2048_MMAC
    : DefaultAttrsIntrinsic<[llvm_v64f32_ty], [llvm_v64f32_ty, llvm_v128i8_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;

//vmac.f, vmac.f, vmul.f, vnegmul.f
class AIE4_FP8_I256_FP8_ACC1024_FP_MAC_EWISE
    : DefaultAttrsIntrinsic<[llvm_v32f32_ty], [llvm_v32i8_ty, llvm_i32_ty, llvm_v32f32_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_FP8_I256_FP8_ACC1024_FP_MSC_EWISE
    : DefaultAttrsIntrinsic<[llvm_v32f32_ty], [llvm_v32i8_ty, llvm_i32_ty, llvm_v32f32_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_FP8_I256_FP8_ACC1024_FP_MUL_EWISE
    : DefaultAttrsIntrinsic<[llvm_v32f32_ty], [llvm_v32i8_ty, llvm_i32_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_FP8_I256_FP8_ACC1024_FP_NEGMUL_EWISE
    : DefaultAttrsIntrinsic<[llvm_v32f32_ty], [llvm_v32i8_ty, llvm_i32_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_FP8_I256_FP8_I256_ACC1024_FP_MAC_EWISE
    : DefaultAttrsIntrinsic<[llvm_v32f32_ty], [llvm_v32i8_ty, llvm_v32i8_ty, llvm_v32f32_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_FP8_I256_FP8_I256_ACC1024_FP_MSC_EWISE
    : DefaultAttrsIntrinsic<[llvm_v32f32_ty], [llvm_v32i8_ty, llvm_v32i8_ty, llvm_v32f32_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_FP8_I256_FP8_I256_ACC1024_FP_MUL_EWISE
    : DefaultAttrsIntrinsic<[llvm_v32f32_ty], [llvm_v32i8_ty, llvm_v32i8_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_FP8_I256_FP8_I256_ACC1024_FP_NEGMUL_EWISE
    : DefaultAttrsIntrinsic<[llvm_v32f32_ty], [llvm_v32i8_ty, llvm_v32i8_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_FP8_I256_FP8_I256_FP32_ACC1024_FP_MAC_EWISE
    : DefaultAttrsIntrinsic<[llvm_v32f32_ty], [llvm_v32i8_ty, llvm_v32i8_ty, llvm_float_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_FP8_I256_FP8_I256_FP32_ACC1024_FP_MSC_EWISE
    : DefaultAttrsIntrinsic<[llvm_v32f32_ty], [llvm_v32i8_ty, llvm_v32i8_ty, llvm_float_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;

//mmac.f
class AIE4_FP8_I512_ACC2048_MMAC
    : DefaultAttrsIntrinsic<[llvm_v64f32_ty], [llvm_v64f32_ty, llvm_v64i8_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;

//mmac.i, mmac.i performs an implicit read of the q_zb register (Record).
// Therefore, it is marked with IntrReadMem and IntrInaccessibleMemOnly.
class AIE4_I1024_ACC2048_MAC_C
    : DefaultAttrsIntrinsic<[llvm_v64i32_ty], [llvm_v64i32_ty, llvm_v128i8_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_I1024_ACC2048_MMAC
    : DefaultAttrsIntrinsic<[llvm_v64i32_ty], [llvm_v64i32_ty, llvm_v128i8_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;

//vmac.f, vmsc, vmac, vmsc.f, vmul.f, vnegmul.f, vmul, vnegmul
class AIE4_I1024_FP32_ACC1024_FP_MAC_EWISE
    : DefaultAttrsIntrinsic<[llvm_v32f32_ty], [llvm_v32i32_ty, llvm_float_ty, llvm_v32f32_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_I1024_FP32_ACC1024_FP_MSC_EWISE
    : DefaultAttrsIntrinsic<[llvm_v32f32_ty], [llvm_v32i32_ty, llvm_float_ty, llvm_v32f32_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_I1024_FP32_ACC1024_FP_MUL_EWISE
    : DefaultAttrsIntrinsic<[llvm_v32f32_ty], [llvm_v32i32_ty, llvm_float_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_I1024_FP32_ACC1024_FP_NEGMUL_EWISE
    : DefaultAttrsIntrinsic<[llvm_v32f32_ty], [llvm_v32i32_ty, llvm_float_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_I1024_I1024_ACC1024_FP_MAC_EWISE
    : DefaultAttrsIntrinsic<[llvm_v32f32_ty], [llvm_v32f32_ty, llvm_v32f32_ty, llvm_v32f32_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_I1024_I1024_ACC1024_FP_MSC_EWISE
    : DefaultAttrsIntrinsic<[llvm_v32f32_ty], [llvm_v32f32_ty, llvm_v32f32_ty, llvm_v32f32_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_I1024_I1024_ACC1024_FP_MUL_EWISE
    : DefaultAttrsIntrinsic<[llvm_v32f32_ty], [llvm_v32f32_ty, llvm_v32f32_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_I1024_I1024_ACC1024_FP_NEGMUL_EWISE
    : DefaultAttrsIntrinsic<[llvm_v32f32_ty], [llvm_v32f32_ty, llvm_v32f32_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_I1024_I1024_FP32_ACC1024_FP_MAC_EWISE
    : DefaultAttrsIntrinsic<[llvm_v32f32_ty], [llvm_v32f32_ty, llvm_v32f32_ty, llvm_float_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_I1024_I1024_FP32_ACC1024_FP_MSC_EWISE
    : DefaultAttrsIntrinsic<[llvm_v32f32_ty], [llvm_v32f32_ty, llvm_v32f32_ty, llvm_float_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_BF16_I512_FP16_I512_FP32_ACC1024_FP_MAC_EWISE
    : DefaultAttrsIntrinsic<[llvm_v32f32_ty], [llvm_v32bf16_ty, llvm_v32f16_ty, llvm_float_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_BF16_I512_FP16_I512_FP32_ACC1024_FP_MSC_EWISE
    : DefaultAttrsIntrinsic<[llvm_v32f32_ty], [llvm_v32bf16_ty, llvm_v32f16_ty, llvm_float_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_BF16_I512_BF16_I512_FP32_ACC1024_FP_MAC_EWISE
    : DefaultAttrsIntrinsic<[llvm_v32f32_ty], [llvm_v32bf16_ty, llvm_v32bf16_ty, llvm_float_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_BF16_I512_BF16_I512_FP32_ACC1024_FP_MSC_EWISE
    : DefaultAttrsIntrinsic<[llvm_v32f32_ty], [llvm_v32bf16_ty, llvm_v32bf16_ty, llvm_float_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_I256_CHAR_ACC1024_MAC_EWISE
    : DefaultAttrsIntrinsic<[llvm_v32i32_ty], [llvm_v32i8_ty, llvm_i32_ty, llvm_v32i32_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_I256_CHAR_ACC1024_MSC_EWISE
    : DefaultAttrsIntrinsic<[llvm_v32i32_ty], [llvm_v32i8_ty, llvm_i32_ty, llvm_v32i32_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_I256_CHAR_ACC1024_MUL_EWISE
    : DefaultAttrsIntrinsic<[llvm_v32i32_ty], [llvm_v32i8_ty, llvm_i32_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_I256_CHAR_ACC1024_NEGMUL_EWISE
    : DefaultAttrsIntrinsic<[llvm_v32i32_ty], [llvm_v32i8_ty, llvm_i32_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_I256_I256_ACC1024_MAC_EWISE
    : DefaultAttrsIntrinsic<[llvm_v32i32_ty], [llvm_v32i8_ty, llvm_v32i8_ty, llvm_v32i32_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_I256_I256_ACC1024_MSC_EWISE
    : DefaultAttrsIntrinsic<[llvm_v32i32_ty], [llvm_v32i8_ty, llvm_v32i8_ty, llvm_v32i32_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_I256_I256_ACC1024_MUL_EWISE
    : DefaultAttrsIntrinsic<[llvm_v32i32_ty], [llvm_v32i8_ty, llvm_v32i8_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_I256_I256_ACC1024_NEGMUL_EWISE
    : DefaultAttrsIntrinsic<[llvm_v32i32_ty], [llvm_v32i8_ty, llvm_v32i8_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_I256_I256_I32_ACC1024_MAC_EWISE
    : DefaultAttrsIntrinsic<[llvm_v32i32_ty], [llvm_v32i8_ty, llvm_v32i8_ty, llvm_i32_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_I256_I256_I32_ACC1024_MSC_EWISE
    : DefaultAttrsIntrinsic<[llvm_v32i32_ty], [llvm_v32i8_ty, llvm_v32i8_ty, llvm_i32_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;

//mmac.i, mmac.i performs an implicit read of the q_zb register (Record).
// Therefore, it is marked with IntrReadMem and IntrInaccessibleMemOnly.
class AIE4_I512_ACC2048_MMAC
    : DefaultAttrsIntrinsic<[llvm_v64i32_ty], [llvm_v64i32_ty, llvm_v64i8_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;

//vmac.f, vmsc, vmac, vmsc.f, vmul.f, vnegmul.f, vmul.f.64, vnegmul.f.64, vmul, vnegmul
class AIE4_I512_I256_ACC1024_MAC_EWISE
    : DefaultAttrsIntrinsic<[llvm_v16i64_ty], [llvm_v16i32_ty, llvm_v16i16_ty, llvm_v16i64_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_I512_I256_ACC1024_MSC_EWISE
    : DefaultAttrsIntrinsic<[llvm_v16i64_ty], [llvm_v16i32_ty, llvm_v16i16_ty, llvm_v16i64_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_I512_I256_ACC1024_MUL_EWISE
    : DefaultAttrsIntrinsic<[llvm_v16i64_ty], [llvm_v16i32_ty, llvm_v16i16_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_I512_I256_ACC1024_NEGMUL_EWISE
    : DefaultAttrsIntrinsic<[llvm_v16i64_ty], [llvm_v16i32_ty, llvm_v16i16_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_I512_I256_I64_ACC1024_MAC_EWISE
    : DefaultAttrsIntrinsic<[llvm_v16i64_ty], [llvm_v16i32_ty, llvm_v16i16_ty, llvm_v2i32_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_I512_I256_I64_ACC1024_MSC_EWISE
    : DefaultAttrsIntrinsic<[llvm_v16i64_ty], [llvm_v16i32_ty, llvm_v16i16_ty, llvm_v2i32_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_I512_I512_ACC1024_MAC_EWISE
    : DefaultAttrsIntrinsic<[llvm_v32i32_ty], [llvm_v32i16_ty, llvm_v32i16_ty, llvm_v32i32_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_I512_I512_ACC1024_MSC_EWISE
    : DefaultAttrsIntrinsic<[llvm_v32i32_ty], [llvm_v32i16_ty, llvm_v32i16_ty, llvm_v32i32_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_I512_I512_ACC1024_MUL_EWISE
    : DefaultAttrsIntrinsic<[llvm_v32i32_ty], [llvm_v32i16_ty, llvm_v32i16_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_I512_I512_ACC1024_NEGMUL_EWISE
    : DefaultAttrsIntrinsic<[llvm_v32i32_ty], [llvm_v32i16_ty, llvm_v32i16_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_I512_I512_I32_ACC1024_MAC_EWISE
    : DefaultAttrsIntrinsic<[llvm_v32i32_ty], [llvm_v32i16_ty, llvm_v32i16_ty, llvm_i32_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_I512_I512_I32_ACC1024_MSC_EWISE
    : DefaultAttrsIntrinsic<[llvm_v32i32_ty], [llvm_v32i16_ty, llvm_v32i16_ty, llvm_i32_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_I512_I512_I64_ACC1024_MAC_EWISE
    : DefaultAttrsIntrinsic<[llvm_v16i64_ty], [llvm_v32i16_ty, llvm_v32i16_ty, llvm_v2i32_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_I512_I512_I64_ACC1024_MSC_EWISE
    : DefaultAttrsIntrinsic<[llvm_v16i64_ty], [llvm_v32i16_ty, llvm_v32i16_ty, llvm_v2i32_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_I512_INT_ACC1024_MAC_EWISE
    : DefaultAttrsIntrinsic<[llvm_v16i64_ty], [llvm_v16i32_ty, llvm_i32_ty, llvm_v16i64_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_I512_INT_ACC1024_MSC_EWISE
    : DefaultAttrsIntrinsic<[llvm_v16i64_ty], [llvm_v16i32_ty, llvm_i32_ty, llvm_v16i64_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_I512_INT_ACC1024_MUL_EWISE
    : DefaultAttrsIntrinsic<[llvm_v16i64_ty], [llvm_v16i32_ty, llvm_i32_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_I512_INT_ACC1024_NEGMUL_EWISE
    : DefaultAttrsIntrinsic<[llvm_v16i64_ty], [llvm_v16i32_ty, llvm_i32_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_I512_SHORT_ACC1024_MAC_EWISE
    : DefaultAttrsIntrinsic<[llvm_v16i64_ty], [llvm_v16i32_ty, llvm_i32_ty, llvm_v16i64_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_I512_SHORT_ACC1024_MSC_EWISE
    : DefaultAttrsIntrinsic<[llvm_v16i64_ty], [llvm_v16i32_ty, llvm_i32_ty, llvm_v16i64_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_I512_SHORT_ACC1024_MUL_EWISE
    : DefaultAttrsIntrinsic<[llvm_v16i64_ty], [llvm_v16i32_ty, llvm_i32_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_I512_SHORT_ACC1024_NEGMUL_EWISE
    : DefaultAttrsIntrinsic<[llvm_v16i64_ty], [llvm_v16i32_ty, llvm_i32_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;

//mac.f
class AIE4_MAC_FP32 : DefaultAttrsIntrinsic<[llvm_float_ty], [llvm_float_ty, llvm_float_ty, llvm_float_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_MSC_FP32 : DefaultAttrsIntrinsic<[llvm_float_ty], [llvm_float_ty, llvm_float_ty, llvm_float_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_MUL_FP32 : DefaultAttrsIntrinsic<[llvm_float_ty], [llvm_float_ty, llvm_float_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;

//mmac.f
class AIE4_MX1536_ACC2048_MMAC
    : DefaultAttrsIntrinsic<[llvm_v64f32_ty], [llvm_v64f32_ty, llvm_v8i32_ty, llvm_v8i32_ty, llvm_v8i32_ty, llvm_v8i32_ty, llvm_v2i32_ty, llvm_v2i32_ty, llvm_v2i32_ty, llvm_v2i32_ty, llvm_i32_ty, llvm_i32_ty, llvm_i32_ty, llvm_i32_ty, llvm_i32_ty, llvm_i32_ty, llvm_i32_ty, llvm_i32_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_MX768_ACC2048_MMAC
    : DefaultAttrsIntrinsic<[llvm_v64f32_ty], [llvm_v64f32_ty, llvm_v8i32_ty, llvm_v8i32_ty, llvm_v2i32_ty, llvm_v2i32_ty, llvm_i32_ty, llvm_i32_ty, llvm_i32_ty, llvm_i32_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
// v64mxfp8 = 2x i264, v64mxint8 = 2x i288
class AIE4_MXFP8_528_ACC2048_MMAC
    : DefaultAttrsIntrinsic<[llvm_v64f32_ty], [llvm_v64f32_ty, llvm_i264_ty, llvm_i264_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_MXINT8_576_ACC2048_MMAC
    : DefaultAttrsIntrinsic<[llvm_v64f32_ty], [llvm_v64f32_ty, llvm_i288_ty, llvm_i288_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;

// negmul.f, sub.f
class AIE4_NEGMUL_FP32 : DefaultAttrsIntrinsic<[llvm_float_ty], [llvm_float_ty, llvm_float_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_SUB_FP32 : DefaultAttrsIntrinsic<[llvm_float_ty], [llvm_float_ty, llvm_float_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;

//vadd, vadd.f
class AIE4_VADD32F_I1024_I1024
    : DefaultAttrsIntrinsic<[llvm_v32f32_ty], [llvm_v32f32_ty, llvm_v32f32_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_VADD32F_I1024_FP32
    : DefaultAttrsIntrinsic<[llvm_v32f32_ty], [llvm_v32f32_ty, llvm_float_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_VADD32F_ACC1024_ACC1024
    : DefaultAttrsIntrinsic<[llvm_v32f32_ty], [llvm_v32f32_ty, llvm_v32f32_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_VADD32F_ACC1024_FP32
    : DefaultAttrsIntrinsic<[llvm_v32f32_ty], [llvm_v32f32_ty, llvm_float_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_VADD32_I1024_I1024
    : DefaultAttrsIntrinsic<[llvm_v32i32_ty], [llvm_v32i32_ty, llvm_v32i32_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_VADD32_ACC1024_ACC1024
    : DefaultAttrsIntrinsic<[llvm_v32i32_ty], [llvm_v32i32_ty, llvm_v32i32_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_VADD32_I1024_I32
    : DefaultAttrsIntrinsic<[llvm_v32i32_ty], [llvm_v32i32_ty, llvm_i32_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_VADD32_ACC1024_I32
    : DefaultAttrsIntrinsic<[llvm_v32i32_ty], [llvm_v32i32_ty, llvm_i32_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_VADD64_ACC1024_ACC1024
    : DefaultAttrsIntrinsic<[llvm_v16i64_ty], [llvm_v16i64_ty, llvm_v16i64_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_VADD64_ACC1024_I64
    : DefaultAttrsIntrinsic<[llvm_v16i64_ty], [llvm_v16i64_ty, llvm_v2i32_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_VADD64_I1024_I1024
    : DefaultAttrsIntrinsic<[llvm_v16i64_ty], [llvm_v16i64_ty, llvm_v16i64_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_VADD64_I1024_I64
    : DefaultAttrsIntrinsic<[llvm_v32i32_ty],
                            [llvm_v32i32_ty, llvm_v2i32_ty, llvm_i32_ty],
                            [IntrReadMem, IntrInaccessibleMemOnly]>;

//vadd witout conf reg, no saturation being done.
class AIE4_VADD_S32 : DefaultAttrsIntrinsic<[llvm_v32i32_ty], [llvm_v32i32_ty, llvm_v32i32_ty], [IntrNoMem]>;
//vneg.f
class AIE4_VNEG32F_I1024
    : DefaultAttrsIntrinsic<[llvm_v32f32_ty], [llvm_v32f32_ty, llvm_i32_ty], [IntrNoMem]>;
class AIE4_VNEG32F_ACC1024
    : DefaultAttrsIntrinsic<[llvm_v32f32_ty], [llvm_v32f32_ty, llvm_i32_ty], [IntrNoMem]>;

//vneg
class AIE4_VNEG32S_I1024
    : DefaultAttrsIntrinsic<[llvm_v32i32_ty], [llvm_v32i32_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_VNEG64S_I1024
    : DefaultAttrsIntrinsic<[llvm_v16i64_ty], [llvm_v16i64_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_VNEG32S_ACC1024
    : DefaultAttrsIntrinsic<[llvm_v32i32_ty], [llvm_v32i32_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_VNEG64S_ACC1024
    : DefaultAttrsIntrinsic<[llvm_v16i64_ty], [llvm_v16i64_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;

// VNEG <ydst>, <ysrc0>, no saturation being done.
class AIE4_VNEG_S32 : DefaultAttrsIntrinsic<[llvm_v32i32_ty], [llvm_v32i32_ty], [IntrNoMem]>;
class AIE4_VSUB32_I1024_I1024
    : DefaultAttrsIntrinsic<[llvm_v32i32_ty], [llvm_v32i32_ty, llvm_v32i32_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_VSUB32_I1024_I32
    : DefaultAttrsIntrinsic<[llvm_v32i32_ty], [llvm_v32i32_ty, llvm_i32_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_VSUB32_ACC1024_I32
    : DefaultAttrsIntrinsic<[llvm_v32i32_ty], [llvm_v32i32_ty, llvm_i32_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_VSUB32_ACC1024_ACC1024
    : DefaultAttrsIntrinsic<[llvm_v32i32_ty], [llvm_v32i32_ty, llvm_v32i32_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_VSUB32F_I1024_I1024
    : DefaultAttrsIntrinsic<[llvm_v32f32_ty], [llvm_v32f32_ty, llvm_v32f32_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_VSUB32F_I1024_FP32
    : DefaultAttrsIntrinsic<[llvm_v32f32_ty], [llvm_v32f32_ty, llvm_float_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_VSUB32F_ACC1024_ACC1024
    : DefaultAttrsIntrinsic<[llvm_v32f32_ty], [llvm_v32f32_ty, llvm_v32f32_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_VSUB32F_ACC1024_FP32
    : DefaultAttrsIntrinsic<[llvm_v32f32_ty], [llvm_v32f32_ty, llvm_float_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_VSUB64_ACC1024_ACC1024
    : DefaultAttrsIntrinsic<[llvm_v16i64_ty], [llvm_v16i64_ty, llvm_v16i64_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_VSUB64_ACC1024_I64
    : DefaultAttrsIntrinsic<[llvm_v16i64_ty], [llvm_v16i64_ty, llvm_v2i32_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_VSUB64_I1024_I1024
    : DefaultAttrsIntrinsic<[llvm_v16i64_ty], [llvm_v16i64_ty, llvm_v16i64_ty, llvm_i32_ty], [IntrReadMem, IntrInaccessibleMemOnly]>;
class AIE4_VSUB64_I1024_I64
    : DefaultAttrsIntrinsic<[llvm_v32i32_ty],
                            [llvm_v32i32_ty, llvm_v2i32_ty, llvm_i32_ty],
                            [IntrReadMem, IntrInaccessibleMemOnly]>;
//vsub without conf, no saturation
class AIE4_VSUB_S32
    : DefaultAttrsIntrinsic<[llvm_v32i32_ty],
                            [llvm_v32i32_ty, llvm_v32i32_ty],
                            [IntrNoMem]>;

/// mac-mul def
def int_aie4_add_fp32 : ClangBuiltin<"__builtin_aie4_add_fp32">, AIE4_ADD_FP32;
def int_aie4_bf16_I1024_bf16_bf16_I1024_mul_ewise_64b_conf
    : ClangBuiltin<
          "__builtin_aie4_bf16_I1024_bf16_bf16_I1024_mul_ewise_64b_conf">,
      AIE4_BF16_I1024_BF16_BF16_I1024_MUL_EWISE_64B;
def int_aie4_bf16_I1024_bf16_bf16_I1024_negmul_ewise_64b_conf
    : ClangBuiltin<
          "__builtin_aie4_bf16_I1024_bf16_bf16_I1024_negmul_ewise_64b_conf">,
      AIE4_BF16_I1024_BF16_BF16_I1024_NEGMUL_EWISE_64B;
def int_aie4_bf16_I1024_bf16_fp16_I1024_mul_ewise_64_conf
    : ClangBuiltin<
          "__builtin_aie4_bf16_I1024_bf16_fp16_I1024_mul_ewise_64_conf">,
      AIE4_BF16_I1024_BF16_FP16_I1024_MUL_EWISE_64;
def int_aie4_bf16_I1024_bf16_fp16_I1024_negmul_ewise_64_conf
    : ClangBuiltin<
          "__builtin_aie4_bf16_I1024_bf16_fp16_I1024_negmul_ewise_64_conf">,
      AIE4_BF16_I1024_BF16_FP16_I1024_NEGMUL_EWISE_64;
def int_aie4_bf16_I1024_bf16_I1024_bf16_I1024_mul_ewise_64b_conf
    : ClangBuiltin<
          "__builtin_aie4_bf16_I1024_bf16_I1024_bf16_I1024_mul_ewise_64b_conf">,
      AIE4_BF16_I1024_BF16_I1024_BF16_I1024_MUL_EWISE_64B;
def int_aie4_bf16_I1024_bf16_I1024_bf16_I1024_negmul_ewise_64b_conf
    : ClangBuiltin<"__builtin_aie4_bf16_I1024_bf16_I1024_bf16_I1024_negmul_ewise_64b_conf">,
      AIE4_BF16_I1024_BF16_I1024_BF16_I1024_NEGMUL_EWISE_64B;
def int_aie4_bf16_I1024_bf16_I1024_fp16_I1024_mul_ewise_64_conf
    : ClangBuiltin<
          "__builtin_aie4_bf16_I1024_bf16_I1024_fp16_I1024_mul_ewise_64_conf">,
      AIE4_BF16_I1024_BF16_I1024_FP16_I1024_MUL_EWISE_64;
def int_aie4_bf16_I1024_bf16_I1024_fp16_I1024_negmul_ewise_64_conf
    : ClangBuiltin<"__builtin_aie4_bf16_I1024_bf16_I1024_fp16_I1024_negmul_ewise_64_conf">,
      AIE4_BF16_I1024_BF16_I1024_FP16_I1024_NEGMUL_EWISE_64;
def int_aie4_bf16_I1024_fp16_bf16_I1024_mul_ewise_64b_conf
    : ClangBuiltin<
          "__builtin_aie4_bf16_I1024_fp16_bf16_I1024_mul_ewise_64b_conf">,
      AIE4_BF16_I1024_FP16_BF16_I1024_MUL_EWISE_64B;
def int_aie4_bf16_I1024_fp16_bf16_I1024_negmul_ewise_64b_conf
    : ClangBuiltin<
          "__builtin_aie4_bf16_I1024_fp16_bf16_I1024_negmul_ewise_64b_conf">,
      AIE4_BF16_I1024_FP16_BF16_I1024_NEGMUL_EWISE_64B;
def int_aie4_bf16_I1024_fp16_fp16_I1024_mul_ewise_64_conf
    : ClangBuiltin<
          "__builtin_aie4_bf16_I1024_fp16_fp16_I1024_mul_ewise_64_conf">,
      AIE4_BF16_I1024_FP16_FP16_I1024_MUL_EWISE_64;
def int_aie4_bf16_I1024_fp16_fp16_I1024_negmul_ewise_64_conf
    : ClangBuiltin<
          "__builtin_aie4_bf16_I1024_fp16_fp16_I1024_negmul_ewise_64_conf">,
      AIE4_BF16_I1024_FP16_FP16_I1024_NEGMUL_EWISE_64;
def int_aie4_bf16_I1024_fp16_I1024_bf16_I1024_mul_ewise_64b_conf
    : ClangBuiltin<
          "__builtin_aie4_bf16_I1024_fp16_I1024_bf16_I1024_mul_ewise_64b_conf">,
      AIE4_BF16_I1024_FP16_I1024_BF16_I1024_MUL_EWISE_64B;
def int_aie4_bf16_I1024_fp16_I1024_bf16_I1024_negmul_ewise_64b_conf
    : ClangBuiltin<"__builtin_aie4_bf16_I1024_fp16_I1024_bf16_I1024_negmul_ewise_64b_conf">,
      AIE4_BF16_I1024_FP16_I1024_BF16_I1024_NEGMUL_EWISE_64B;
def int_aie4_bf16_I1024_fp16_I1024_fp16_I1024_mul_ewise_64_conf
    : ClangBuiltin<
          "__builtin_aie4_bf16_I1024_fp16_I1024_fp16_I1024_mul_ewise_64_conf">,
      AIE4_BF16_I1024_FP16_I1024_FP16_I1024_MUL_EWISE_64;
def int_aie4_bf16_I1024_fp16_I1024_fp16_I1024_negmul_ewise_64_conf
    : ClangBuiltin<"__builtin_aie4_bf16_I1024_fp16_I1024_fp16_I1024_negmul_ewise_64_conf">,
      AIE4_BF16_I1024_FP16_I1024_FP16_I1024_NEGMUL_EWISE_64;
def int_aie4_bf16_I512_ACC2048_mmac
    : ClangBuiltin<"__builtin_aie4_bf16_I512_ACC2048_mmac">,
      AIE4_BF16_I512_ACC2048_MMAC;
def int_aie4_bf16_I512_bf16_ACC1024_fp_mac_ewise_conf
    : ClangBuiltin<"__builtin_aie4_bf16_I512_bf16_ACC1024_fp_mac_ewise_conf">,
      AIE4_BF16_I512_BF16_ACC1024_FP_MAC_EWISE;
def int_aie4_bf16_I512_bf16_ACC1024_fp_msc_ewise_conf
    : ClangBuiltin<"__builtin_aie4_bf16_I512_bf16_ACC1024_fp_msc_ewise_conf">,
      AIE4_BF16_I512_BF16_ACC1024_FP_MSC_EWISE;
def int_aie4_bf16_I512_bf16_ACC1024_fp_mul_ewise_conf
    : ClangBuiltin<"__builtin_aie4_bf16_I512_bf16_ACC1024_fp_mul_ewise_conf">,
      AIE4_BF16_I512_BF16_ACC1024_FP_MUL_EWISE;
def int_aie4_bf16_I512_bf16_ACC1024_fp_negmul_ewise_conf
    : ClangBuiltin<
          "__builtin_aie4_bf16_I512_bf16_ACC1024_fp_negmul_ewise_conf">,
      AIE4_BF16_I512_BF16_ACC1024_FP_NEGMUL_EWISE;
def int_aie4_bf16_I512_bf16_I512_ACC1024_fp_mac_ewise_conf
    : ClangBuiltin<
          "__builtin_aie4_bf16_I512_bf16_I512_ACC1024_fp_mac_ewise_conf">,
      AIE4_BF16_I512_BF16_I512_ACC1024_FP_MAC_EWISE;
def int_aie4_bf16_I512_bf16_I512_ACC1024_fp_msc_ewise_conf
    : ClangBuiltin<
          "__builtin_aie4_bf16_I512_bf16_I512_ACC1024_fp_msc_ewise_conf">,
      AIE4_BF16_I512_BF16_I512_ACC1024_FP_MSC_EWISE;
def int_aie4_bf16_I512_bf16_I512_ACC1024_fp_mul_ewise_conf
    : ClangBuiltin<
          "__builtin_aie4_bf16_I512_bf16_I512_ACC1024_fp_mul_ewise_conf">,
      AIE4_BF16_I512_BF16_I512_ACC1024_FP_MUL_EWISE;
def int_aie4_bf16_I512_bf16_I512_ACC1024_fp_negmul_ewise_conf
    : ClangBuiltin<
          "__builtin_aie4_bf16_I512_bf16_I512_ACC1024_fp_negmul_ewise_conf">,
      AIE4_BF16_I512_BF16_I512_ACC1024_FP_NEGMUL_EWISE;
def int_aie4_bf16_I512_fp16_ACC1024_fp_mac_ewise_conf
    : ClangBuiltin<"__builtin_aie4_bf16_I512_fp16_ACC1024_fp_mac_ewise_conf">,
      AIE4_BF16_I512_FP16_ACC1024_FP_MAC_EWISE;
def int_aie4_bf16_I512_fp16_ACC1024_fp_msc_ewise_conf
    : ClangBuiltin<"__builtin_aie4_bf16_I512_fp16_ACC1024_fp_msc_ewise_conf">,
      AIE4_BF16_I512_FP16_ACC1024_FP_MSC_EWISE;
def int_aie4_bf16_I512_fp16_ACC1024_fp_mul_ewise_conf
    : ClangBuiltin<"__builtin_aie4_bf16_I512_fp16_ACC1024_fp_mul_ewise_conf">,
      AIE4_BF16_I512_FP16_ACC1024_FP_MUL_EWISE;
def int_aie4_bf16_I512_fp16_ACC1024_fp_negmul_ewise_conf
    : ClangBuiltin<
          "__builtin_aie4_bf16_I512_fp16_ACC1024_fp_negmul_ewise_conf">,
      AIE4_BF16_I512_FP16_ACC1024_FP_NEGMUL_EWISE;
def int_aie4_bf16_I512_fp16_I512_ACC1024_fp_mac_ewise_conf
    : ClangBuiltin<
          "__builtin_aie4_bf16_I512_fp16_I512_ACC1024_fp_mac_ewise_conf">,
      AIE4_BF16_I512_FP16_I512_ACC1024_FP_MAC_EWISE;
def int_aie4_bf16_I512_fp16_I512_ACC1024_fp_msc_ewise_conf
    : ClangBuiltin<
          "__builtin_aie4_bf16_I512_fp16_I512_ACC1024_fp_msc_ewise_conf">,
      AIE4_BF16_I512_FP16_I512_ACC1024_FP_MSC_EWISE;
def int_aie4_bf16_I512_fp16_I512_ACC1024_fp_mul_ewise_conf
    : ClangBuiltin<
          "__builtin_aie4_bf16_I512_fp16_I512_ACC1024_fp_mul_ewise_conf">,
      AIE4_BF16_I512_FP16_I512_ACC1024_FP_MUL_EWISE;
def int_aie4_bf16_I512_fp16_I512_ACC1024_fp_negmul_ewise_conf
    : ClangBuiltin<
          "__builtin_aie4_bf16_I512_fp16_I512_ACC1024_fp_negmul_ewise_conf">,
      AIE4_BF16_I512_FP16_I512_ACC1024_FP_NEGMUL_EWISE;
def int_aie4_expand_f8x8_8x8 : ClangBuiltin<"__builtin_aie4_expand_f8x8_8x8">,
                               AIE4_EXPAND_F8X8_8X8;
def int_aie4_expand_fconvo_ph0
    : ClangBuiltin<"__builtin_aie4_expand_fconvo_ph0">,
      AIE4_EXPAND_FCONVO_PH0;
def int_aie4_expand_fconvo_ph1
    : ClangBuiltin<"__builtin_aie4_expand_fconvo_ph1">,
      AIE4_EXPAND_FCONVO_PH1;
def int_aie4_expand_i8x8_8x8 : ClangBuiltin<"__builtin_aie4_expand_i8x8_8x8">,
                               AIE4_EXPAND_I8X8_8X8;
def int_aie4_expand_iconvo_ph0
    : ClangBuiltin<"__builtin_aie4_expand_iconvo_ph0">,
      AIE4_EXPAND_ICONVO_PH0;
def int_aie4_expand_iconvo_ph1
    : ClangBuiltin<"__builtin_aie4_expand_iconvo_ph1">,
      AIE4_EXPAND_ICONVO_PH1;
def int_aie4_vmov_to_q_row
    : ClangBuiltin<"__builtin_aie4_vmov_to_q_row">,
      AIE4_VMOV_TO_Q_ROW;
def int_aie4_fp16_I1024_bf16_bf16_I1024_mul_ewise_64b_conf
    : ClangBuiltin<
          "__builtin_aie4_fp16_I1024_bf16_bf16_I1024_mul_ewise_64b_conf">,
      AIE4_FP16_I1024_BF16_BF16_I1024_MUL_EWISE_64B;
def int_aie4_fp16_I1024_bf16_bf16_I1024_negmul_ewise_64b_conf
    : ClangBuiltin<
          "__builtin_aie4_fp16_I1024_bf16_bf16_I1024_negmul_ewise_64b_conf">,
      AIE4_FP16_I1024_BF16_BF16_I1024_NEGMUL_EWISE_64B;
def int_aie4_fp16_I1024_bf16_fp16_I1024_mul_ewise_64_conf
    : ClangBuiltin<
          "__builtin_aie4_fp16_I1024_bf16_fp16_I1024_mul_ewise_64_conf">,
      AIE4_FP16_I1024_BF16_FP16_I1024_MUL_EWISE_64;
def int_aie4_fp16_I1024_bf16_fp16_I1024_negmul_ewise_64_conf
    : ClangBuiltin<
          "__builtin_aie4_fp16_I1024_bf16_fp16_I1024_negmul_ewise_64_conf">,
      AIE4_FP16_I1024_BF16_FP16_I1024_NEGMUL_EWISE_64;
def int_aie4_fp16_I1024_bf16_I1024_bf16_I1024_mul_ewise_64b_conf
    : ClangBuiltin<
          "__builtin_aie4_fp16_I1024_bf16_I1024_bf16_I1024_mul_ewise_64b_conf">,
      AIE4_FP16_I1024_BF16_I1024_BF16_I1024_MUL_EWISE_64B;
def int_aie4_fp16_I1024_bf16_I1024_bf16_I1024_negmul_ewise_64b_conf
    : ClangBuiltin<"__builtin_aie4_fp16_I1024_bf16_I1024_bf16_I1024_negmul_"
                   "ewise_64b_conf">,
      AIE4_FP16_I1024_BF16_I1024_BF16_I1024_NEGMUL_EWISE_64B;
def int_aie4_fp16_I1024_bf16_I1024_fp16_I1024_mul_ewise_64_conf
    : ClangBuiltin<
          "__builtin_aie4_fp16_I1024_bf16_I1024_fp16_I1024_mul_ewise_64_conf">,
      AIE4_FP16_I1024_BF16_I1024_FP16_I1024_MUL_EWISE_64;
def int_aie4_fp16_I1024_bf16_I1024_fp16_I1024_negmul_ewise_64_conf
    : ClangBuiltin<"__builtin_aie4_fp16_I1024_bf16_I1024_fp16_I1024_negmul_ewise_64_conf">,
      AIE4_FP16_I1024_BF16_I1024_FP16_I1024_NEGMUL_EWISE_64;
def int_aie4_fp16_I1024_fp16_bf16_I1024_mul_ewise_64b_conf
    : ClangBuiltin<
          "__builtin_aie4_fp16_I1024_fp16_bf16_I1024_mul_ewise_64b_conf">,
      AIE4_FP16_I1024_FP16_BF16_I1024_MUL_EWISE_64B;
def int_aie4_fp16_I1024_fp16_bf16_I1024_negmul_ewise_64b_conf
    : ClangBuiltin<
          "__builtin_aie4_fp16_I1024_fp16_bf16_I1024_negmul_ewise_64b_conf">,
      AIE4_FP16_I1024_FP16_BF16_I1024_NEGMUL_EWISE_64B;
def int_aie4_fp16_I1024_fp16_fp16_I1024_mul_ewise_64_conf
    : ClangBuiltin<
          "__builtin_aie4_fp16_I1024_fp16_fp16_I1024_mul_ewise_64_conf">,
      AIE4_FP16_I1024_FP16_FP16_I1024_MUL_EWISE_64;
def int_aie4_fp16_I1024_fp16_fp16_I1024_negmul_ewise_64_conf
    : ClangBuiltin<
          "__builtin_aie4_fp16_I1024_fp16_fp16_I1024_negmul_ewise_64_conf">,
      AIE4_FP16_I1024_FP16_FP16_I1024_NEGMUL_EWISE_64;
def int_aie4_fp16_I1024_fp16_I1024_bf16_I1024_mul_ewise_64b_conf
    : ClangBuiltin<
          "__builtin_aie4_fp16_I1024_fp16_I1024_bf16_I1024_mul_ewise_64b_conf">,
      AIE4_FP16_I1024_FP16_I1024_BF16_I1024_MUL_EWISE_64B;
def int_aie4_fp16_I1024_fp16_I1024_bf16_I1024_negmul_ewise_64b_conf
    : ClangBuiltin<"__builtin_aie4_fp16_I1024_fp16_I1024_bf16_I1024_negmul_"
                   "ewise_64b_conf">,
      AIE4_FP16_I1024_FP16_I1024_BF16_I1024_NEGMUL_EWISE_64B;
def int_aie4_fp16_I1024_fp16_I1024_fp16_I1024_mul_ewise_64_conf
    : ClangBuiltin<
          "__builtin_aie4_fp16_I1024_fp16_I1024_fp16_I1024_mul_ewise_64_conf">,
      AIE4_FP16_I1024_FP16_I1024_FP16_I1024_MUL_EWISE_64;
def int_aie4_fp16_I1024_fp16_I1024_fp16_I1024_negmul_ewise_64_conf
    : ClangBuiltin<"__builtin_aie4_fp16_I1024_fp16_I1024_fp16_I1024_negmul_ewise_64_conf">,
      AIE4_FP16_I1024_FP16_I1024_FP16_I1024_NEGMUL_EWISE_64;
def int_aie4_fp16_I512_bf16_ACC1024_fp_mac_ewise_conf
    : ClangBuiltin<"__builtin_aie4_fp16_I512_bf16_ACC1024_fp_mac_ewise_conf">,
      AIE4_FP16_I512_BF16_ACC1024_FP_MAC_EWISE;
def int_aie4_fp16_I512_bf16_ACC1024_fp_msc_ewise_conf
    : ClangBuiltin<"__builtin_aie4_fp16_I512_bf16_ACC1024_fp_msc_ewise_conf">,
      AIE4_FP16_I512_BF16_ACC1024_FP_MSC_EWISE;
def int_aie4_fp16_I512_bf16_ACC1024_fp_mul_ewise_conf
    : ClangBuiltin<"__builtin_aie4_fp16_I512_bf16_ACC1024_fp_mul_ewise_conf">,
      AIE4_FP16_I512_BF16_ACC1024_FP_MUL_EWISE;
def int_aie4_fp16_I512_bf16_ACC1024_fp_negmul_ewise_conf
    : ClangBuiltin<
          "__builtin_aie4_fp16_I512_bf16_ACC1024_fp_negmul_ewise_conf">,
      AIE4_FP16_I512_BF16_ACC1024_FP_NEGMUL_EWISE;
def int_aie4_fp16_I512_bf16_I512_ACC1024_fp_mac_ewise_conf
    : ClangBuiltin<
          "__builtin_aie4_fp16_I512_bf16_I512_ACC1024_fp_mac_ewise_conf">,
      AIE4_FP16_I512_BF16_I512_ACC1024_FP_MAC_EWISE;
def int_aie4_fp16_I512_bf16_I512_ACC1024_fp_msc_ewise_conf
    : ClangBuiltin<
          "__builtin_aie4_fp16_I512_bf16_I512_ACC1024_fp_msc_ewise_conf">,
      AIE4_FP16_I512_BF16_I512_ACC1024_FP_MSC_EWISE;
def int_aie4_fp16_I512_bf16_I512_ACC1024_fp_mul_ewise_conf
    : ClangBuiltin<
          "__builtin_aie4_fp16_I512_bf16_I512_ACC1024_fp_mul_ewise_conf">,
      AIE4_FP16_I512_BF16_I512_ACC1024_FP_MUL_EWISE;
def int_aie4_fp16_I512_bf16_I512_ACC1024_fp_negmul_ewise_conf
    : ClangBuiltin<
          "__builtin_aie4_fp16_I512_bf16_I512_ACC1024_fp_negmul_ewise_conf">,
      AIE4_FP16_I512_BF16_I512_ACC1024_FP_NEGMUL_EWISE;
def int_aie4_fp16_I512_bf16_I512_fp32_ACC1024_fp_mac_ewise_conf
    : ClangBuiltin<
          "__builtin_aie4_fp16_I512_bf16_I512_fp32_ACC1024_fp_mac_ewise_conf">,
      AIE4_FP16_I512_BF16_I512_FP32_ACC1024_FP_MAC_EWISE;
def int_aie4_fp16_I512_bf16_I512_fp32_ACC1024_fp_msc_ewise_conf
    : ClangBuiltin<
          "__builtin_aie4_fp16_I512_bf16_I512_fp32_ACC1024_fp_msc_ewise_conf">,
      AIE4_FP16_I512_BF16_I512_FP32_ACC1024_FP_MSC_EWISE;
def int_aie4_fp16_I512_fp16_ACC1024_fp_mac_ewise_conf
    : ClangBuiltin<"__builtin_aie4_fp16_I512_fp16_ACC1024_fp_mac_ewise_conf">,
      AIE4_FP16_I512_FP16_ACC1024_FP_MAC_EWISE;
def int_aie4_fp16_I512_fp16_ACC1024_fp_msc_ewise_conf
    : ClangBuiltin<"__builtin_aie4_fp16_I512_fp16_ACC1024_fp_msc_ewise_conf">,
      AIE4_FP16_I512_FP16_ACC1024_FP_MSC_EWISE;
def int_aie4_fp16_I512_fp16_ACC1024_fp_mul_ewise_conf
    : ClangBuiltin<"__builtin_aie4_fp16_I512_fp16_ACC1024_fp_mul_ewise_conf">,
      AIE4_FP16_I512_FP16_ACC1024_FP_MUL_EWISE;
def int_aie4_fp16_I512_fp16_ACC1024_fp_negmul_ewise_conf
    : ClangBuiltin<
          "__builtin_aie4_fp16_I512_fp16_ACC1024_fp_negmul_ewise_conf">,
      AIE4_FP16_I512_FP16_ACC1024_FP_NEGMUL_EWISE;
def int_aie4_fp16_I512_fp16_I512_ACC1024_fp_mac_ewise_conf
    : ClangBuiltin<
          "__builtin_aie4_fp16_I512_fp16_I512_ACC1024_fp_mac_ewise_conf">,
      AIE4_FP16_I512_FP16_I512_ACC1024_FP_MAC_EWISE;
def int_aie4_fp16_I512_fp16_I512_ACC1024_fp_msc_ewise_conf
    : ClangBuiltin<
          "__builtin_aie4_fp16_I512_fp16_I512_ACC1024_fp_msc_ewise_conf">,
      AIE4_FP16_I512_FP16_I512_ACC1024_FP_MSC_EWISE;
def int_aie4_fp16_I512_fp16_I512_ACC1024_fp_mul_ewise_conf
    : ClangBuiltin<
          "__builtin_aie4_fp16_I512_fp16_I512_ACC1024_fp_mul_ewise_conf">,
      AIE4_FP16_I512_FP16_I512_ACC1024_FP_MUL_EWISE;
def int_aie4_fp16_I512_fp16_I512_ACC1024_fp_negmul_ewise_conf
    : ClangBuiltin<
          "__builtin_aie4_fp16_I512_fp16_I512_ACC1024_fp_negmul_ewise_conf">,
      AIE4_FP16_I512_FP16_I512_ACC1024_FP_NEGMUL_EWISE;
def int_aie4_fp16_I512_fp16_I512_fp32_ACC1024_fp_mac_ewise_conf
    : ClangBuiltin<
          "__builtin_aie4_fp16_I512_fp16_I512_fp32_ACC1024_fp_mac_ewise_conf">,
      AIE4_FP16_I512_FP16_I512_FP32_ACC1024_FP_MAC_EWISE;
def int_aie4_fp16_I512_fp16_I512_fp32_ACC1024_fp_msc_ewise_conf
    : ClangBuiltin<
          "__builtin_aie4_fp16_I512_fp16_I512_fp32_ACC1024_fp_msc_ewise_conf">,
      AIE4_FP16_I512_FP16_I512_FP32_ACC1024_FP_MSC_EWISE;
def int_aie4_fp8_I1024_ACC2048_mac_c
    : ClangBuiltin<"__builtin_aie4_fp8_I1024_ACC2048_mac_c">,
      AIE4_FP8_I1024_ACC2048_MAC_C;
def int_aie4_fp8_I1024_ACC2048_mmac
    : ClangBuiltin<"__builtin_aie4_fp8_I1024_ACC2048_mmac">,
      AIE4_FP8_I1024_ACC2048_MMAC;
def int_aie4_fp8_I256_fp8_ACC1024_fp_mac_ewise_conf
    : ClangBuiltin<"__builtin_aie4_fp8_I256_fp8_ACC1024_fp_mac_ewise_conf">,
      AIE4_FP8_I256_FP8_ACC1024_FP_MAC_EWISE;
def int_aie4_fp8_I256_fp8_ACC1024_fp_msc_ewise_conf
    : ClangBuiltin<"__builtin_aie4_fp8_I256_fp8_ACC1024_fp_msc_ewise_conf">,
      AIE4_FP8_I256_FP8_ACC1024_FP_MSC_EWISE;
def int_aie4_fp8_I256_fp8_ACC1024_fp_mul_ewise_conf
    : ClangBuiltin<"__builtin_aie4_fp8_I256_fp8_ACC1024_fp_mul_ewise_conf">,
      AIE4_FP8_I256_FP8_ACC1024_FP_MUL_EWISE;
def int_aie4_fp8_I256_fp8_ACC1024_fp_negmul_ewise_conf
    : ClangBuiltin<"__builtin_aie4_fp8_I256_fp8_ACC1024_fp_negmul_ewise_conf">,
      AIE4_FP8_I256_FP8_ACC1024_FP_NEGMUL_EWISE;
def int_aie4_fp8_I256_fp8_I256_ACC1024_fp_mac_ewise_conf
    : ClangBuiltin<
          "__builtin_aie4_fp8_I256_fp8_I256_ACC1024_fp_mac_ewise_conf">,
      AIE4_FP8_I256_FP8_I256_ACC1024_FP_MAC_EWISE;
def int_aie4_fp8_I256_fp8_I256_ACC1024_fp_msc_ewise_conf
    : ClangBuiltin<
          "__builtin_aie4_fp8_I256_fp8_I256_ACC1024_fp_msc_ewise_conf">,
      AIE4_FP8_I256_FP8_I256_ACC1024_FP_MSC_EWISE;
def int_aie4_fp8_I256_fp8_I256_ACC1024_fp_mul_ewise_conf
    : ClangBuiltin<
          "__builtin_aie4_fp8_I256_fp8_I256_ACC1024_fp_mul_ewise_conf">,
      AIE4_FP8_I256_FP8_I256_ACC1024_FP_MUL_EWISE;
def int_aie4_fp8_I256_fp8_I256_ACC1024_fp_negmul_ewise_conf
    : ClangBuiltin<
          "__builtin_aie4_fp8_I256_fp8_I256_ACC1024_fp_negmul_ewise_conf">,
      AIE4_FP8_I256_FP8_I256_ACC1024_FP_NEGMUL_EWISE;
def int_aie4_fp8_I256_fp8_I256_fp32_ACC1024_fp_mac_ewise_conf
    : ClangBuiltin<
          "__builtin_aie4_fp8_I256_fp8_I256_fp32_ACC1024_fp_mac_ewise_conf">,
      AIE4_FP8_I256_FP8_I256_FP32_ACC1024_FP_MAC_EWISE;
def int_aie4_fp8_I256_fp8_I256_fp32_ACC1024_fp_msc_ewise_conf
    : ClangBuiltin<
          "__builtin_aie4_fp8_I256_fp8_I256_fp32_ACC1024_fp_msc_ewise_conf">,
      AIE4_FP8_I256_FP8_I256_FP32_ACC1024_FP_MSC_EWISE;
def int_aie4_fp8_I512_ACC2048_mmac
    : ClangBuiltin<"__builtin_aie4_fp8_I512_ACC2048_mmac">,
      AIE4_FP8_I512_ACC2048_MMAC;
def int_aie4_I1024_ACC2048_mac_c
    : ClangBuiltin<"__builtin_aie4_I1024_ACC2048_mac_c">,
      AIE4_I1024_ACC2048_MAC_C;
def int_aie4_I1024_ACC2048_mmac
    : ClangBuiltin<"__builtin_aie4_I1024_ACC2048_mmac">,
      AIE4_I1024_ACC2048_MMAC;
def int_aie4_I1024_fp32_ACC1024_fp_mac_ewise_conf
    : ClangBuiltin<"__builtin_aie4_I1024_fp32_ACC1024_fp_mac_ewise_conf">,
      AIE4_I1024_FP32_ACC1024_FP_MAC_EWISE;
def int_aie4_I1024_fp32_ACC1024_fp_msc_ewise_conf
    : ClangBuiltin<"__builtin_aie4_I1024_fp32_ACC1024_fp_msc_ewise_conf">,
      AIE4_I1024_FP32_ACC1024_FP_MSC_EWISE;
def int_aie4_I1024_fp32_ACC1024_fp_mul_ewise_conf
    : ClangBuiltin<"__builtin_aie4_I1024_fp32_ACC1024_fp_mul_ewise_conf">,
      AIE4_I1024_FP32_ACC1024_FP_MUL_EWISE;
def int_aie4_I1024_fp32_ACC1024_fp_negmul_ewise_conf
    : ClangBuiltin<"__builtin_aie4_I1024_fp32_ACC1024_fp_negmul_ewise_conf">,
      AIE4_I1024_FP32_ACC1024_FP_NEGMUL_EWISE;
def int_aie4_I1024_I1024_ACC1024_fp_mac_ewise_conf
    : ClangBuiltin<"__builtin_aie4_I1024_I1024_ACC1024_fp_mac_ewise_conf">,
      AIE4_I1024_I1024_ACC1024_FP_MAC_EWISE;
def int_aie4_I1024_I1024_ACC1024_fp_msc_ewise_conf
    : ClangBuiltin<"__builtin_aie4_I1024_I1024_ACC1024_fp_msc_ewise_conf">,
      AIE4_I1024_I1024_ACC1024_FP_MSC_EWISE;
def int_aie4_I1024_I1024_ACC1024_fp_mul_ewise_conf
    : ClangBuiltin<"__builtin_aie4_I1024_I1024_ACC1024_fp_mul_ewise_conf">,
      AIE4_I1024_I1024_ACC1024_FP_MUL_EWISE;
def int_aie4_I1024_I1024_ACC1024_fp_negmul_ewise_conf
    : ClangBuiltin<"__builtin_aie4_I1024_I1024_ACC1024_fp_negmul_ewise_conf">,
      AIE4_I1024_I1024_ACC1024_FP_NEGMUL_EWISE;
def int_aie4_I1024_I1024_fp32_ACC1024_fp_mac_ewise_conf
    : ClangBuiltin<"__builtin_aie4_I1024_I1024_fp32_ACC1024_fp_mac_ewise_conf">,
      AIE4_I1024_I1024_FP32_ACC1024_FP_MAC_EWISE;
def int_aie4_I1024_I1024_fp32_ACC1024_fp_msc_ewise_conf
    : ClangBuiltin<"__builtin_aie4_I1024_I1024_fp32_ACC1024_fp_msc_ewise_conf">,
      AIE4_I1024_I1024_FP32_ACC1024_FP_MSC_EWISE;
def int_aie4_bf16_I512_fp16_I512_fp32_ACC1024_fp_mac_ewise_conf
    : ClangBuiltin<
          "__builtin_aie4_bf16_I512_fp16_I512_fp32_ACC1024_fp_mac_ewise_conf">,
      AIE4_BF16_I512_FP16_I512_FP32_ACC1024_FP_MAC_EWISE;
def int_aie4_bf16_I512_fp16_I512_fp32_ACC1024_fp_msc_ewise_conf
    : ClangBuiltin<
          "__builtin_aie4_bf16_I512_fp16_I512_fp32_ACC1024_fp_msc_ewise_conf">,
      AIE4_BF16_I512_FP16_I512_FP32_ACC1024_FP_MSC_EWISE;
def int_aie4_bf16_I512_bf16_I512_fp32_ACC1024_fp_mac_ewise_conf
    : ClangBuiltin<
          "__builtin_aie4_bf16_I512_bf16_I512_fp32_ACC1024_fp_mac_ewise_conf">,
      AIE4_BF16_I512_BF16_I512_FP32_ACC1024_FP_MAC_EWISE;
def int_aie4_bf16_I512_bf16_I512_fp32_ACC1024_fp_msc_ewise_conf
    : ClangBuiltin<
          "__builtin_aie4_bf16_I512_bf16_I512_fp32_ACC1024_fp_msc_ewise_conf">,
      AIE4_BF16_I512_BF16_I512_FP32_ACC1024_FP_MSC_EWISE;
def int_aie4_I256_char_ACC1024_mac_ewise_conf
    : ClangBuiltin<"__builtin_aie4_I256_char_ACC1024_mac_ewise_conf">,
      AIE4_I256_CHAR_ACC1024_MAC_EWISE;
def int_aie4_I256_char_ACC1024_msc_ewise_conf
    : ClangBuiltin<"__builtin_aie4_I256_char_ACC1024_msc_ewise_conf">,
      AIE4_I256_CHAR_ACC1024_MSC_EWISE;
def int_aie4_I256_char_ACC1024_mul_ewise_conf
    : ClangBuiltin<"__builtin_aie4_I256_char_ACC1024_mul_ewise_conf">,
      AIE4_I256_CHAR_ACC1024_MUL_EWISE;
def int_aie4_I256_char_ACC1024_negmul_ewise_conf
    : ClangBuiltin<"__builtin_aie4_I256_char_ACC1024_negmul_ewise_conf">,
      AIE4_I256_CHAR_ACC1024_NEGMUL_EWISE;
def int_aie4_I256_I256_ACC1024_mac_ewise_conf
    : ClangBuiltin<"__builtin_aie4_I256_I256_ACC1024_mac_ewise_conf">,
      AIE4_I256_I256_ACC1024_MAC_EWISE;
def int_aie4_I256_I256_ACC1024_msc_ewise_conf
    : ClangBuiltin<"__builtin_aie4_I256_I256_ACC1024_msc_ewise_conf">,
      AIE4_I256_I256_ACC1024_MSC_EWISE;
def int_aie4_I256_I256_ACC1024_mul_ewise_conf
    : ClangBuiltin<"__builtin_aie4_I256_I256_ACC1024_mul_ewise_conf">,
      AIE4_I256_I256_ACC1024_MUL_EWISE;
def int_aie4_I256_I256_ACC1024_negmul_ewise_conf
    : ClangBuiltin<"__builtin_aie4_I256_I256_ACC1024_negmul_ewise_conf">,
      AIE4_I256_I256_ACC1024_NEGMUL_EWISE;
def int_aie4_I256_I256_I32_ACC1024_mac_ewise_conf
    : ClangBuiltin<"__builtin_aie4_I256_I256_I32_ACC1024_mac_ewise_conf">,
      AIE4_I256_I256_I32_ACC1024_MAC_EWISE;
def int_aie4_I256_I256_I32_ACC1024_msc_ewise_conf
    : ClangBuiltin<"__builtin_aie4_I256_I256_I32_ACC1024_msc_ewise_conf">,
      AIE4_I256_I256_I32_ACC1024_MSC_EWISE;
def int_aie4_I512_ACC2048_mmac
    : ClangBuiltin<"__builtin_aie4_I512_ACC2048_mmac">,
      AIE4_I512_ACC2048_MMAC;
def int_aie4_I512_I256_ACC1024_mac_ewise_conf
    : ClangBuiltin<"__builtin_aie4_I512_I256_ACC1024_mac_ewise_conf">,
      AIE4_I512_I256_ACC1024_MAC_EWISE;
def int_aie4_I512_I256_ACC1024_msc_ewise_conf
    : ClangBuiltin<"__builtin_aie4_I512_I256_ACC1024_msc_ewise_conf">,
      AIE4_I512_I256_ACC1024_MSC_EWISE;
def int_aie4_I512_I256_ACC1024_mul_ewise_conf
    : ClangBuiltin<"__builtin_aie4_I512_I256_ACC1024_mul_ewise_conf">,
      AIE4_I512_I256_ACC1024_MUL_EWISE;
def int_aie4_I512_I256_ACC1024_negmul_ewise_conf
    : ClangBuiltin<"__builtin_aie4_I512_I256_ACC1024_negmul_ewise_conf">,
      AIE4_I512_I256_ACC1024_NEGMUL_EWISE;
def int_aie4_I512_I256_I64_ACC1024_mac_ewise_conf
    : ClangBuiltin<"__builtin_aie4_I512_I256_I64_ACC1024_mac_ewise_conf">,
      AIE4_I512_I256_I64_ACC1024_MAC_EWISE;
def int_aie4_I512_I256_I64_ACC1024_msc_ewise_conf
    : ClangBuiltin<"__builtin_aie4_I512_I256_I64_ACC1024_msc_ewise_conf">,
      AIE4_I512_I256_I64_ACC1024_MSC_EWISE;
def int_aie4_I512_I512_ACC1024_mac_ewise_conf
    : ClangBuiltin<"__builtin_aie4_I512_I512_ACC1024_mac_ewise_conf">,
      AIE4_I512_I512_ACC1024_MAC_EWISE;
def int_aie4_I512_I512_ACC1024_msc_ewise_conf
    : ClangBuiltin<"__builtin_aie4_I512_I512_ACC1024_msc_ewise_conf">,
      AIE4_I512_I512_ACC1024_MSC_EWISE;
def int_aie4_I512_I512_ACC1024_mul_ewise_conf
    : ClangBuiltin<"__builtin_aie4_I512_I512_ACC1024_mul_ewise_conf">,
      AIE4_I512_I512_ACC1024_MUL_EWISE;
def int_aie4_I512_I512_ACC1024_negmul_ewise_conf
    : ClangBuiltin<"__builtin_aie4_I512_I512_ACC1024_negmul_ewise_conf">,
      AIE4_I512_I512_ACC1024_NEGMUL_EWISE;
def int_aie4_I512_I512_I32_ACC1024_mac_ewise_conf
    : ClangBuiltin<"__builtin_aie4_I512_I512_I32_ACC1024_mac_ewise_conf">,
      AIE4_I512_I512_I32_ACC1024_MAC_EWISE;
def int_aie4_I512_I512_I32_ACC1024_msc_ewise_conf
    : ClangBuiltin<"__builtin_aie4_I512_I512_I32_ACC1024_msc_ewise_conf">,
      AIE4_I512_I512_I32_ACC1024_MSC_EWISE;
def int_aie4_I512_I512_I64_ACC1024_mac_ewise_conf
    : ClangBuiltin<"__builtin_aie4_I512_I512_I64_ACC1024_mac_ewise_conf">,
      AIE4_I512_I512_I64_ACC1024_MAC_EWISE;
def int_aie4_I512_I512_I64_ACC1024_msc_ewise_conf
    : ClangBuiltin<"__builtin_aie4_I512_I512_I64_ACC1024_msc_ewise_conf">,
      AIE4_I512_I512_I64_ACC1024_MSC_EWISE;
def int_aie4_I512_int_ACC1024_mac_ewise_conf
    : ClangBuiltin<"__builtin_aie4_I512_int_ACC1024_mac_ewise_conf">,
      AIE4_I512_INT_ACC1024_MAC_EWISE;
def int_aie4_I512_int_ACC1024_msc_ewise_conf
    : ClangBuiltin<"__builtin_aie4_I512_int_ACC1024_msc_ewise_conf">,
      AIE4_I512_INT_ACC1024_MSC_EWISE;
def int_aie4_I512_int_ACC1024_mul_ewise_conf
    : ClangBuiltin<"__builtin_aie4_I512_int_ACC1024_mul_ewise_conf">,
      AIE4_I512_INT_ACC1024_MUL_EWISE;
def int_aie4_I512_int_ACC1024_negmul_ewise_conf
    : ClangBuiltin<"__builtin_aie4_I512_int_ACC1024_negmul_ewise_conf">,
      AIE4_I512_INT_ACC1024_NEGMUL_EWISE;
def int_aie4_I512_short_ACC1024_mac_ewise_conf
    : ClangBuiltin<"__builtin_aie4_I512_short_ACC1024_mac_ewise_conf">,
      AIE4_I512_SHORT_ACC1024_MAC_EWISE;
def int_aie4_I512_short_ACC1024_msc_ewise_conf
    : ClangBuiltin<"__builtin_aie4_I512_short_ACC1024_msc_ewise_conf">,
      AIE4_I512_SHORT_ACC1024_MSC_EWISE;
def int_aie4_I512_short_ACC1024_mul_ewise_conf
    : ClangBuiltin<"__builtin_aie4_I512_short_ACC1024_mul_ewise_conf">,
      AIE4_I512_SHORT_ACC1024_MUL_EWISE;
def int_aie4_I512_short_ACC1024_negmul_ewise_conf
    : ClangBuiltin<"__builtin_aie4_I512_short_ACC1024_negmul_ewise_conf">,
      AIE4_I512_SHORT_ACC1024_NEGMUL_EWISE;
def int_aie4_mac_fp32 : ClangBuiltin<"__builtin_aie4_mac_fp32">, AIE4_MAC_FP32;
def int_aie4_msc_fp32 : ClangBuiltin<"__builtin_aie4_msc_fp32">, AIE4_MSC_FP32;
def int_aie4_mul_fp32 : ClangBuiltin<"__builtin_aie4_mul_fp32">, AIE4_MUL_FP32;
def int_aie4_MX1536_ACC2048_mmac
    : ClangBuiltin<"__builtin_aie4_MX1536_ACC2048_mmac">,
      AIE4_MX1536_ACC2048_MMAC;
def int_aie4_MX768_ACC2048_mmac
    : ClangBuiltin<"__builtin_aie4_MX768_ACC2048_mmac">,
      AIE4_MX768_ACC2048_MMAC;
def int_aie4_MXFP8_528_ACC2048_mmac
    : ClangBuiltin<"__builtin_aie4_MXFP8_528_ACC2048_mmac">,
      AIE4_MXFP8_528_ACC2048_MMAC;
def int_aie4_MXINT8_576_ACC2048_mmac
    : ClangBuiltin<"__builtin_aie4_MXINT8_576_ACC2048_mmac">,
      AIE4_MXINT8_576_ACC2048_MMAC;
def int_aie4_negmul_fp32 : ClangBuiltin<"__builtin_aie4_negmul_fp32">,
                           AIE4_NEGMUL_FP32;
def int_aie4_sub_fp32 : ClangBuiltin<"__builtin_aie4_sub_fp32">, AIE4_SUB_FP32;
def int_aie4_vadd32f_I1024_I1024
    : ClangBuiltin<"__builtin_aie4_vadd32f_I1024_I1024">,
      AIE4_VADD32F_I1024_I1024;
def int_aie4_vadd32f_I1024_fp32
    : ClangBuiltin<"__builtin_aie4_vadd32f_I1024_fp32">,
      AIE4_VADD32F_I1024_FP32;
def int_aie4_vadd32f_ACC1024_ACC1024
    : ClangBuiltin<"__builtin_aie4_vadd32f_ACC1024_ACC1024">,
      AIE4_VADD32F_ACC1024_ACC1024;
def int_aie4_vadd32f_ACC1024_fp32
    : ClangBuiltin<"__builtin_aie4_vadd32f_ACC1024_fp32">,
      AIE4_VADD32F_ACC1024_FP32;
def int_aie4_vadd32_I1024_I1024
    : ClangBuiltin<"__builtin_aie4_vadd32_I1024_I1024">,
      AIE4_VADD32_I1024_I1024;
def int_aie4_vadd32_ACC1024_ACC1024
    : ClangBuiltin<"__builtin_aie4_vadd32_ACC1024_ACC1024">,
      AIE4_VADD32_ACC1024_ACC1024;
def int_aie4_vadd32_I1024_I32 : ClangBuiltin<"__builtin_aie4_vadd32_I1024_I32">,
                                AIE4_VADD32_I1024_I32;
def int_aie4_vadd32_ACC1024_I32
    : ClangBuiltin<"__builtin_aie4_vadd32_ACC1024_I32">,
      AIE4_VADD32_ACC1024_I32;
def int_aie4_vadd64_ACC1024_ACC1024
    : ClangBuiltin<"__builtin_aie4_vadd64_ACC1024_ACC1024">,
      AIE4_VADD64_ACC1024_ACC1024;
def int_aie4_vadd64_ACC1024_I64
    : ClangBuiltin<"__builtin_aie4_vadd64_ACC1024_I64">,
      AIE4_VADD64_ACC1024_I64;
def int_aie4_vadd64_I1024_I1024
    : ClangBuiltin<"__builtin_aie4_vadd64_I1024_I1024">,
      AIE4_VADD64_I1024_I1024;
def int_aie4_vadd64_I1024_I64 : ClangBuiltin<"__builtin_aie4_vadd64_I1024_I64">,
                                AIE4_VADD64_I1024_I64;
def int_aie4_vadd_s32 : ClangBuiltin<"__builtin_aie4_vadd_s32">, AIE4_VADD_S32;
def int_aie4_vneg32f_I1024 : ClangBuiltin<"__builtin_aie4_vneg32f_I1024">,
                             AIE4_VNEG32F_I1024;
def int_aie4_vneg32f_ACC1024 : ClangBuiltin<"__builtin_aie4_vneg32f_ACC1024">,
                               AIE4_VNEG32F_ACC1024;
def int_aie4_vneg32s_I1024 : ClangBuiltin<"__builtin_aie4_vneg32s_I1024">,
                             AIE4_VNEG32S_I1024;
def int_aie4_vneg64s_I1024 : ClangBuiltin<"__builtin_aie4_vneg64s_I1024">,
                             AIE4_VNEG64S_I1024;
def int_aie4_vneg32s_ACC1024 : ClangBuiltin<"__builtin_aie4_vneg32s_ACC1024">,
                               AIE4_VNEG32S_ACC1024;
def int_aie4_vneg64s_ACC1024 : ClangBuiltin<"__builtin_aie4_vneg64s_ACC1024">,
                               AIE4_VNEG64S_ACC1024;
def int_aie4_vneg_s32 : ClangBuiltin<"__builtin_aie4_vneg_s32">, AIE4_VNEG_S32;
def int_aie4_vsub32_I1024_I1024
    : ClangBuiltin<"__builtin_aie4_vsub32_I1024_I1024">,
      AIE4_VSUB32_I1024_I1024;
def int_aie4_vsub32_I1024_I32 : ClangBuiltin<"__builtin_aie4_vsub32_I1024_I32">,
                                AIE4_VSUB32_I1024_I32;
def int_aie4_vsub32_ACC1024_I32
    : ClangBuiltin<"__builtin_aie4_vsub32_ACC1024_I32">,
      AIE4_VSUB32_ACC1024_I32;
def int_aie4_vsub32_ACC1024_ACC1024
    : ClangBuiltin<"__builtin_aie4_vsub32_ACC1024_ACC1024">,
      AIE4_VSUB32_ACC1024_ACC1024;
def int_aie4_vsub32f_I1024_I1024
    : ClangBuiltin<"__builtin_aie4_vsub32f_I1024_I1024">,
      AIE4_VSUB32F_I1024_I1024;
def int_aie4_vsub32f_I1024_fp32
    : ClangBuiltin<"__builtin_aie4_vsub32f_I1024_fp32">,
      AIE4_VSUB32F_I1024_FP32;
def int_aie4_vsub32f_ACC1024_ACC1024
    : ClangBuiltin<"__builtin_aie4_vsub32f_ACC1024_ACC1024">,
      AIE4_VSUB32F_ACC1024_ACC1024;
def int_aie4_vsub32f_ACC1024_fp32
    : ClangBuiltin<"__builtin_aie4_vsub32f_ACC1024_fp32">,
      AIE4_VSUB32F_ACC1024_FP32;
def int_aie4_vsub64_ACC1024_ACC1024
    : ClangBuiltin<"__builtin_aie4_vsub64_ACC1024_ACC1024">,
      AIE4_VSUB64_ACC1024_ACC1024;
def int_aie4_vsub64_ACC1024_I64
    : ClangBuiltin<"__builtin_aie4_vsub64_ACC1024_I64">,
      AIE4_VSUB64_ACC1024_I64;
def int_aie4_vsub64_I1024_I1024
    : ClangBuiltin<"__builtin_aie4_vsub64_I1024_I1024">,
      AIE4_VSUB64_I1024_I1024;
def int_aie4_vsub64_I1024_I64 : ClangBuiltin<"__builtin_aie4_vsub64_I1024_I64">,
                                AIE4_VSUB64_I1024_I64;
def int_aie4_vsub_s32 : ClangBuiltin<"__builtin_aie4_vsub_s32">, AIE4_VSUB_S32;
