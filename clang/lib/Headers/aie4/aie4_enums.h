//===- aie4_enums.h -------------------------------------------*- C++ -*-===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2025 Advanced Micro Devices, Inc. or its affiliates
//
//===---------------------------------------------------------------------===//

#ifndef __AIE4_ENUMS_H__
#define __AIE4_ENUMS_H__

// ------------------------------------------------------------
// Transpose/shuffle modes

// previous interleaving and deinterleaving modes

#define T512_1x2_lo 0
#define T512_1x2_hi 1
// 1024 bit transpose modes
#define T256_2x2_lo 18
#define T256_2x2_hi 19
#define T128_4x2_lo 20
#define T128_4x2_hi 21
#define T64_8x2_lo 22
#define T64_8x2_hi 23
#define T32_16x2_lo 24
#define T32_16x2_hi 25
#define T16_32x2_lo 26
#define T16_32x2_hi 27
#define T8_64x2_lo 28
#define T8_64x2_hi 29
#define T128_2x4_lo 34
#define T128_2x4_hi 35
#define T64_4x4_lo 36
#define T64_4x4_hi 37
#define T32_8x4_lo 38
#define T32_8x4_hi 39
#define T16_16x4_lo 40
#define T16_16x4_hi 41
// #define T8_32x4_lo 42
// #define T8_32x4_hi 43
#define T64_2x8_lo 50
#define T64_2x8_hi 51
#define T32_4x8_lo 52
#define T32_4x8_hi 53
#define T16_8x8_lo 54
#define T16_8x8_hi 55
// #define T8_16x8_lo 56
// #define T8_16x8_hi 57
#define T32_2x16_lo 66
#define T32_2x16_hi 67
#define T16_4x16_lo 68
#define T16_4x16_hi 69
// #define T8_8x16_lo 70
// #define T8_8x16_hi 71
#define T16_2x32_lo 82
#define T16_2x32_hi 83
// #define T8_4x32_lo 84
// #define T8_4x32_hi 85
#define T8_2x64_lo 98
#define T8_2x64_hi 99
// 512 bit transpose modes
// #define T128_2x2 108
#define T64_4x2 106
#define T32_8x2 104
#define T16_16x2 102
// #define T8_32x2 100
#define T64_2x4 92
#define T32_4x4 90
#define T16_8x4 88
#define T8_16x4 86
#define T32_2x8 76
#define T16_4x8 74
#define T8_8x8 72
#define T16_2x16 60
#define T8_4x16 58
// define T8_2x32 44
//  256 bit transpose modes
#define T16_8x2 105
#define T16_4x4 91
#define T8_8x4 89
#define T16_2x8 77
#define T8_4x8 75
// #define T64_2x2 109
// #define T32_4x2 107
// #define T8_16x2 103
// #define T32_2x4 93
// #define T8_2x16 61
//  128 bit transpose modes
#define T16_4x2 87
#define T16_2x4 101
// 1024 bit transpose modes
#define T8_1x4_flip 45
#define T16_1x2_flip 59
#define T32_1x16_flip 73

// Emulated modes for sparse MAC porting
#define T8_8x16_hilo -1
#define T8_16x8_hilo -2

#define T8_64x2 T8_64x2_lo
#define T16_32x2 T16_32x2_lo
#define T32_16x2 T32_16x2_lo
#define T64_8x2 T64_8x2_lo
#define T128_4x2 T128_4x2_lo
#define T256_2x2 T256_2x2_lo
#define T128_2x4 T128_2x4_lo
#define T64_2x8 T64_2x8_lo
#define T32_2x16 T32_2x16_lo
#define T16_2x32 T16_2x32_lo
#define T8_2x64 T8_2x64_lo
#define T512_1x2 T512_1x2_lo
#define T16_16x4 T16_16x4_lo
#define T16_4x16 T16_4x16_lo
#define T32_8x4 T32_8x4_lo
#define T32_4x8 T32_4x8_lo

#define DINTLV_lo_8o16 T8_64x2_lo
#define DINTLV_lo_16o32 T16_32x2_lo
#define DINTLV_lo_32o64 T32_16x2_lo
#define DINTLV_lo_64o128 T64_8x2_lo
#define DINTLV_lo_128o256 T128_4x2_lo
#define DINTLV_lo_256o512 T256_2x2_lo
#define DINTLV_lo_512o1024 T512_1x2_lo
#define DINTLV_hi_8o16 T8_64x2_hi
#define DINTLV_hi_16o32 T16_32x2_hi
#define DINTLV_hi_32o64 T32_16x2_hi
#define DINTLV_hi_64o128 T64_8x2_hi
#define DINTLV_hi_128o256 T128_4x2_hi
#define DINTLV_hi_256o512 T256_2x2_hi
#define DINTLV_hi_512o1024 T512_1x2_hi

#define INTLV_lo_8o16 T8_2x64_lo
#define INTLV_lo_16o32 T16_2x32_lo
#define INTLV_lo_32o64 T32_2x16_lo
#define INTLV_lo_64o128 T64_2x8_lo
#define INTLV_lo_128o256 T128_2x4_lo
#define INTLV_lo_256o512 T256_2x2_lo
#define INTLV_lo_512o1024 T512_1x2_lo
#define INTLV_hi_8o16 T8_2x64_hi
#define INTLV_hi_16o32 T16_2x32_hi
#define INTLV_hi_32o64 T32_2x16_hi
#define INTLV_hi_64o128 T64_2x8_hi
#define INTLV_hi_128o256 T128_2x4_hi
#define INTLV_hi_256o512 T256_2x2_hi
#define INTLV_hi_512o1024 T512_1x2_hi

// Interleave opcodes
#define INTLV_NONE 0
#define INTLV_X 1
#define INTLV_MX6 2
#define INTLV_MXI 3
#define INTLV_MXF 4

// ------------------------------------------------------------
// Parameters for UPS and SRS

#define ACC_MODE_32 0
#define ACC_MODE_64 1

// (SCALE_SIZE_HALF/SCALE_SIZE_FULL corresponds to x4/x2)

#define UPS_SCALE_SIZE_HALF 0
#define UPS_SCALE_SIZE_FULL 1

#define SRS_SCALE_SIZE_DIV8 0
#define SRS_SCALE_SIZE_DIV4 1
#define SRS_SCALE_SIZE_DIV2 2

#ifdef __PROCESS_ENUMS__
enum eSRSScaleSize {
  srs_scale_size_div8 NML("fourth") = SRS_SCALE_SIZE_DIV8,
  srs_scale_size_div4 NML("half") = SRS_SCALE_SIZE_DIV4,
  srs_scale_size_div2 NML("full") = SRS_SCALE_SIZE_DIV2
};
#endif

// ------------------------------------------------------------
// Accumulator modes

#define ADDSUB_ADD 0
#define ADDSUB_SUB 1

#define ACCMASK_ZERO 1
#define ACCMASK_PASS 0

// ------------------------------------------------------------
// SCD positions

#define SCD_0 0
#define SCD_1 1
#define SCD_2 2
#define SCD_3 3

// ------------------------------------------------------------
// Vector adder modes

#define VADD 0
#define VSUB 1
#define VSEL 2
#define VADDSUB 3
#define VBAND 4
#define VBOR 5
#define VBXOR 6
#define VABS_GTZ 7
#define VMAXDIFF_LT 8
#define VSUB_LT 9
#define VSUB_GE 10
#define VBNEG_LTZ 11
#define VEQZ 12
#define VMIN_GE 13
#define VMAX_LT 14
#define VLT 15
#define VNEG_GTZ 16
#define VGE 17
#define VMIN_GE_BF16 20
#define VMIN_GE_FP16 21
#define VMIN_GE_FP8 23
#define VMAX_LT_BF16 24
#define VMAX_LT_FP16 25
#define VMAX_LT_FP8 27
#define VMIN_GE_FP32 36
#define VMAX_LT_FP32 37
#define VLT_BF16 40
#define VLT_FP16 41
#define VLT_FP8 43
#define VGE_BF16 44
#define VGE_FP16 45
#define VGE_FP8 47
#define VGE_FP32 48
#define VLT_FP32 49

// ------------------------------------------------------------
// scalar-to-vector modes

#define S2V_WIDE_8 0
#define S2V_WIDE_16 1
#define S2V_WIDE_32 2
#define S2V_WIDE_64 3
#define S2V_WIDE_128 4

#define S2V_MODE_ZERO 0
#define S2V_MODE_UPD 1
#define S2V_MODE_BCST 2
#define S2V_MODE_SHL 3
#define S2V_MODE_SHR 4
#define S2V_MODE_ONE 7

// ------------------------------------------------------------
// SRS modes

#define SAT_MODE_TRUNC 0
#define SAT_MODE_SAT 1
#define SAT_MODE_SYMSAT 3

// ------------------------------------------------------------
// Packing/Unpacking sizes

#define PACK_SIZE_4 0 // 4-> 8b
#define PACK_SIZE_8 1 // 8->16b
#define PACK_SIZE_1 2 // 1-> 4b
#define PACK_SIZE_2 3 // 2-> 4b

#define UNPACK_DST_SIZE_8 0  // 4-> 8b
#define UNPACK_DST_SIZE_16 1 // 8->16b
#define UNPACK_DST_SIZE_4 2  // 1-> 4b // or 3 should support both

// ---------------------------------------------------------------------
// Parameter dynamic sign

#define DYN_SIGN_DYNAMIC 0
#define DYN_SIGN_SIGNED 1

// ---------------------------------------------------------------------
// MAC control

#define AMODE_I32 0
#define AMODE_I64 1
#define AMODE_FP32 2

#define BMODE_FP32_BFP13 0
#define BMODE_FP32_BFP16 1
#define BMODE_FP32_BF9 2
#define BMODE_FP32_BF20 3

#define BMODE_I32_8x8 0   /*           AMODE_I32              */
#define BMODE_I32_16x16 1 /*           AMODE_I32              */

#define BMODE_I64_16x16 1 /*                    AMODE_I64     */
#define BMODE_I64_32x16 0 /*                    AMODE_I64     */

#define BMODE_ACC_DEFAULT_I32 BMODE_I32_8x8
#define BMODE_ACC_DEFAULT_I64 BMODE_I64_32x16
#define BMODE_ACC_DEFAULT_FP32 BMODE_FP32_BF20

#define PMODE_8x8_1_8x8_8x8 0
#define PMODE_8x8_1_4x8_8x16 1
#define PMODE_16x16_1_8x2_2x8 2
#define PMODE_16x16_2_4x4_4x8 3

#define PMODE_8x8_1_elem_2 4
#define PMODE_16x16_1_elem 5
#define PMODE_16x16_2_elem_2 6

#define PMODE_8x8_1_conv_8x8_8ch 7
#define PMODE_8x8_1_conv_64x8 8
#define PMODE_16x16_2_conv_32x4 9
#define PMODE_16x16_2_conv_4x4_8ch 10

#define PMODE_32x16_2_4x2_2x8 11
#define PMODE_32x16_2_elem_cplx 12
#define PMODE_16x16_2_elem_2_cplx 13

#define PMODE_8x8_1_4x8_8x16T 14

#define PMODE_BFP13xBFP13_1_4x16_16x16T 15
#define PMODE_BF9xBF9_1_8x8_8x8 16
#define PMODE_BF20xBF20_1_elem_1 17
#define PMODE_BF20xBF20_1_4x8_8x8 18

// --------
#define PMODE_LAST_NON_SPARSE 18
// --------

#define PMODE_8x8_1_8x16_16x8T_sparse 19
#define PMODE_8x8_1_4x16_16x16T_sparse 20
#define PMODE_16x16_2_4x8_8x8T_sparse 21
#define PMODE_BF9xBF9_1_4x16_16x16T_sparse 22
#define PMODE_BF20xBF20_1_4x16_16x8T_sparse 23

// --------

#define VARIANT_8x8_1_8x8_8x8 0
#define VARIANT_8x8_1_elem_2 1
#define VARIANT_8x8_1_conv_8x8_8ch 2
#define VARIANT_8x8_1_conv_64x8 4
#define VARIANT_8x8_1_8x16_16x8T_sparse 5
#define VARIANT_8x8_1_4x8_8x16 6
#define VARIANT_8x8_1_4x16_16x16T_sparse 7

#define VARIANT_16x16_1_8x2_2x8 0
#define VARIANT_16x16_1_elem 1

#define VARIANT_16x16_2_4x4_4x8 0
#define VARIANT_16x16_2_elem_2 2
#define VARIANT_16x16_2_conv_32x4 3
#define VARIANT_16x16_2_conv_4x4_8ch 1
#define VARIANT_16x16_2_elem_2_cplx 4
#define VARIANT_16x16_2_4x8_8x8T_sparse 5

#define VARIANT_BF20xBF20_1_elem_1 1
#define VARIANT_BF20xBF20_1_4x8_8x8 2
#define VARIANT_BF20xBF20_1_4x16_16x8T_sparse 3

#define VARIANT_BF9xBF9_1_8x8_8x8 0
#define VARIANT_BF9xBF9_1_4x16_16x16T_sparse 1

#define VARIANT_32x16_2_4x2_2x8 0
#define VARIANT_32x16_2_elem_cplx 1

#define VARIANT_BFP16xBFP16_1_4x8_8x16T 6

#define VARIANT_BFP13xBFP13_1_4x16_16x16T 0

#define MUL_BCAST_SZ_8 0
#define MUL_BCAST_SZ_16 1
#define MUL_BCAST_SZ_32 2

#define VCTRL_TYPE_INT 0
#define VCTRL_TYPE_FP 1
#define VCTRL_TYPE_BFP13 2
#define VCTRL_TYPE_BFP16 3

#define VCTRL_INST_VMAC 0
#define VCTRL_INST_VADDMAC 1
#define VCTRL_INST_VMUL 2
#define VCTRL_INST_VACC 3
#define VCTRL_INST_VMOV 4
#define VCTRL_INST_VNEG 5
#define VCTRL_INST_VCLR 6
#define VCTRL_INST_IDLE 7

#define VCTRL_SIZE_FULL 0
#define VCTRL_SIZE_HALF 1

#define VCTRL_A_X 0
#define VCTRL_A_Y 1

#define VCTRL_B_X 0
#define VCTRL_B_Y 1
#define VCTRL_B_R 2
#define VCTRL_B_QX 3
#define VCTRL_B_QY 4
// ------------------------------------------------------------
// Load 4x sizes

#define LOAD_4x16 0
#define LOAD_4x32 1
#define LOAD_4x64 2

// ------------------------------------------------------------
// Load 4x pointer offset

#define LOAD_4x_POINTER_LO 0
#define LOAD_4x_POINTER_HI 1

// ------------------------------------------------------------
// Load FIFO

#define _FIFO_LD_FILL 0
#define _FIFO_LD_POP 1
#define _FIFO_LD_FILLX 2
#define _FIFO_LD_POPX 3

#define _FIFO_LD_Y 0
#define _FIFO_LD_X 1
#define _FIFO_LD_Z 2
#define _FIFO_LD_MX6Y 3
#define _FIFO_LD_QZ 4
#define _FIFO_LD_MX6Z 5
#define _FIFO_LD_QMX6Z 6
#define _FIFO_LD_MXFP4 7
#define _FIFO_LD_MXFP6 8
#define _FIFO_LD_MXI 9
#define _FIFO_LD_MXIB 10
#define _FIFO_LD_MXF 11
#define _FIFO_LD_FP6 12
#define _FIFO_LD_R 13
#define _FIFO_LD_V 14
#define _FIFO_LD_W 15

#define FIFO_STEP_INT_1B 0
#define FIFO_STEP_INT_2B 1
#define FIFO_STEP_INT_4B 2

// ------------------------------------------------------------
// Store FIFO

#define _FIFO_ST_FLUSH 0
#define _FIFO_ST_PUSH 1

#ifdef __PROCESS_ENUMS__
enum eStFifo {
  Fifo_st_flush NML("FLUSH") = _FIFO_ST_FLUSH,
  Fifo_st_push NML("PUSH") = _FIFO_ST_PUSH
};
#endif

#define _FIFO_ST_X 0
#define _FIFO_ST_Y 1
#define _FIFO_ST_MXFP4X 2
#define _FIFO_ST_MXFP4W 3
#define _FIFO_ST_MXFP6X 4
#define _FIFO_ST_MXFP6W 5
#define _FIFO_ST_MX6W 6
#define _FIFO_ST_MX6Wy 7
#define _FIFO_ST_MXI8X 8
#define _FIFO_ST_MXI8BX 9
#define _FIFO_ST_MXF8X 10
#define _FIFO_ST_MXI8W 11
#define _FIFO_ST_MXI8BW 12
#define _FIFO_ST_MXF8W 13
#define _FIFO_ST_FP6X 14
#define _FIFO_ST_FP6W 15

// ------------------------------------------------------------
// BFP accuracy modes

#define BFP_ACC_MODE_16 0
#define BFP_ACC_MODE_13 1
#define BFP_ACC_MODE_11 2

// ------------------------------------------------------------
// Convert from fp32 modes

#define FP32_TO_MODE_BF16 0
#define FP32_TO_MODE_FP16 1
#define FP32_TO_MODE_FP8 3

#define FP32_TO_MODE_FP4 2
#define FP32_TO_MODE_FP6 4

// Convert from fp16 modes
#define FP16_TO_MODE_FP8 0
#define BF16_TO_MODE_FP8 1

#define FP32_FROM_MODE_BF16 0
#define FP32_FROM_MODE_FP16 1

#define FP8_FROM_MODE_FP4 0
#define FP8_FROM_MODE_FP6 1

#define SCD_RANGE_2 0
#define SCD_RANGE_4 1

#define FP8_OVF_MODE_NAN 0
#define FP8_OVF_MODE_SAT 1

#define FP6_OVF_MODE_NAN 0
#define FP6_OVF_MODE_SAT 1

#define FP4_OVF_MODE_NAN 0
#define FP4_OVF_MODE_SAT 1

#define FP8_HUGE_OFFSET 0
#define FP8_INF_OFFSET 1

#define ACTIVITY_BFP16 0
#define ACTIVITY_BFP13 1
#define ACTIVITY_INT 2
#define ACTIVITY_FP 3

// Defines for EWISE MAC

#define AMODE_INT 0
#define AMODE_FP 1
#define AMODE_I_FP 2

#define VMAC_8x8 0
#define VMAC_16x16 1
#define VMAC_32x16 2
#define VMAC_32x32 3

#define VMAC_16x16_a VMAC_16x16
#define VMAC_16x16_b VMAC_32x16 /*Reused for 64fp16 muls*/

#define VACCMODE_I32 0
#define VACCMODE_I64 1
#define VACCMODE_2xFP32 2
#define VACCMODE_FP32 3

#define VMAC_CONV_FP32 0
#define VMAC_CONV_INT 1
#define VMAC_CONV_FP16 2
#define VMAC_CONV_BF16 3
#define VMAC_CONV_FP8 4

#define VMUL_CONV_FP 0
#define VMUL_CONV_BF 1

// ------------------------------------------------------------

#define MAC_MODE_UU8 0
#define MAC_MODE_US8 1
#define MAC_MODE_SU8 2
#define MAC_MODE_SS8 3
#define MAC_MODE_UU4 4
#define MAC_MODE_US4 5
#define MAC_MODE_SU4 6
#define MAC_MODE_SS4 7
#define MAC_MODE_FP8 11
#define MAC_MODE_FP8_E2M6 12

// ------------------------------------------------------------
// max reduce modes

#define MAXR_MIN 0
#define MAXR_MAX 1
#define MAXR_ABSMIN 2
#define MAXR_ABSMAX 3

#define MAXR_INT 0
#define MAXR_FP32 1

// ------------------------------------------------------------

#define XPND_COL_BCAST 0
#define XPND_8x8_8x8 1
#define XPND_CONVO_PH0 2
#define XPND_CONVO_PH1 3

// ------------------------------------------------------------
// FP32 orders

#define FP32_PAR_ORDER 0
#define FP32_TOT_ORDER 1

// ------------------------------------------------------------

#define OCP_MXINT8 0
#define OCP_MXFP8 1
#define OCP_MXFP6 2
#define OCP_MXFP4 3

// ------------------------------------------------------------

#define OCP_EBS8 0
#define OCP_EBS16 1
#define OCP_EBS32 2

#define MX6_EBS16 0
#define MX6_EBS32 1

// ------------------------------------------------------------

#define MMAC_UINT4 0
#define MMAC_INT4 1
#define MMAC_UINT8 2
#define MMAC_INT8 3

// ------------------------------------------------------------
enum eMacDType { dtype4x4 = 0, dtype8x8 = 1 };

#endif // __AIE4_ENUMS_H__
