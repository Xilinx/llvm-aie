//===- aie4b_aie_api_compat.h ------------------------------------*- C++-*-===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2025-2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//

#ifndef __AIE4B_AIE_API_COMPAT_H
#define __AIE4B_AIE_API_COMPAT_H
// clang-format off
inline __attribute__((always_inline)) int zeroextend4(int );
inline __attribute__((always_inline)) int signextend4(int );
inline __attribute__((always_inline)) int zeroextend1(int );
inline __attribute__((always_inline)) int signextend1(int );
inline __attribute__((always_inline)) int zeroextend2(int );
inline __attribute__((always_inline)) int signextend2(int );
inline __attribute__((always_inline)) v32float6 extract_v32float6(v64float6 , int );
inline __attribute__((always_inline)) v64float6 insert(v64float6 , int , v32float6 );
inline __attribute__((always_inline)) v64float6 set_v64float6(int , v32float6 );
inline __attribute__((always_inline)) v64float6 concat(v32float6 , v32float6 );
inline __attribute__((always_inline)) v32float6 extract_v32float6(v128float6 , int );
inline __attribute__((always_inline)) v128float6 insert(v128float6 , int , v32float6 );
inline __attribute__((always_inline)) v128float6 set_v128float6(int , v32float6 );
inline __attribute__((always_inline)) v128float6 concat(v32float6 , v32float6 , v32float6 , v32float6 );
inline __attribute__((always_inline)) v64float6 extract_v64float6(v128float6 , int );
inline __attribute__((always_inline)) v128float6 insert(v128float6 , int , v64float6 );
inline __attribute__((always_inline)) v128float6 set_v128float6(int , v64float6 );
inline __attribute__((always_inline)) v128float6 concat(v64float6 , v64float6 );
inline __attribute__((always_inline)) v16float6 extract_v16float6(v64float6 , int );
inline __attribute__((always_inline)) v64float6 set_v64float6(int , v16float6 );
inline __attribute__((always_inline)) v16float6 extract_v16float6(v32float6 , int );
inline __attribute__((always_inline)) v32float6 set_v32float6(int , v16float6 );
inline __attribute__((always_inline)) v64float6 insert(v64float6 , int , v16float6 );
inline __attribute__((always_inline)) v32float6 insert(v32float6 , int , v16float6 );
inline __attribute__((always_inline)) v64float6 concat(v16float6 , v16float6 , v16float6 , v16float6 );
inline __attribute__((always_inline)) v32float6 concat(v16float6 , v16float6 );
inline __attribute__((always_inline)) v16accfloat broadcast_accfloat(float );
inline __attribute__((always_inline)) v128float4 insert(v128float4 , int , v2float4 );
inline __attribute__((always_inline)) v128float4 insert(v128float4 , int , v4float4 );
inline __attribute__((always_inline)) v128float4 insert(v128float4 , int , v8float4 );
inline __attribute__((always_inline)) v128float4 insert(v128float4 , int , v16float4 );
inline __attribute__((always_inline)) v2float4 extract_v2float4(v128float4 , int , int );
inline __attribute__((always_inline)) v4float4 extract_v4float4(v128float4 , int , int );
inline __attribute__((always_inline)) v8float4 extract_v8float4(v128float4 , int , int );
inline __attribute__((always_inline)) v16float4 extract_v16float4(v128float4 , int , int );
inline __attribute__((always_inline)) v16float4 extract_mask64(v128float4 , int , int );
inline __attribute__((always_inline)) v2float4 extract_v2float4(v128float4 , int );
inline __attribute__((always_inline)) v4float4 extract_v4float4(v128float4 , int );
inline __attribute__((always_inline)) v8float4 extract_v8float4(v128float4 , int );
inline __attribute__((always_inline)) v16float4 extract_v16float4(v128float4 , int );
inline __attribute__((always_inline)) int scalar_abs(int );
inline __attribute__((always_inline)) int max_(int , int );
inline __attribute__((always_inline)) unsigned int max_(unsigned int , unsigned int );
inline __attribute__((always_inline)) float max_(float , float );
inline __attribute__((always_inline)) float max_(float , float , int );
inline __attribute__((always_inline)) int min_(int , int );
inline __attribute__((always_inline)) unsigned int min_(unsigned int , unsigned int );
inline __attribute__((always_inline)) float min_(float , float );
inline __attribute__((always_inline)) float min_(float , float , int );
inline __attribute__((always_inline)) bool ge(float , float );
inline __attribute__((always_inline)) bool ge(float , float , int );
inline __attribute__((always_inline)) bool lt(float , float );
inline __attribute__((always_inline)) bool lt(float , float , int );
inline __attribute__((always_inline)) bool eq(float , float );
inline __attribute__((always_inline)) bool eq(float , float , int );
inline __attribute__((always_inline)) bool ne(float , float );
inline __attribute__((always_inline)) bool ne(float , float , int );
inline __attribute__((always_inline)) bool le(float , float );
inline __attribute__((always_inline)) bool le(float , float , int );
inline __attribute__((always_inline)) bool gt(float , float );
inline __attribute__((always_inline)) bool gt(float , float , int );
inline __attribute__((always_inline)) void dstep(unsigned int , unsigned int , unsigned int & , unsigned int & , unsigned int );
inline __attribute__((always_inline)) unsigned int me_clz(int );
inline __attribute__((always_inline)) unsigned int me_clz(unsigned int );
inline __attribute__((always_inline)) void nop(unsigned int );
inline __attribute__((always_inline)) void nop();
inline __attribute__((always_inline)) int compute_ewise_control(int , int , int , int , int , int , int , int , int , int );
inline __attribute__((always_inline)) void * add_2d_int(void * , int , int , addr_t , addr_t , addr_t & );
inline __attribute__((always_inline)) void * add_2d_byte_int(void * , int , int , addr_t , addr_t , addr_t & );
inline __attribute__((always_inline)) void * add_3d_int(void * , int , int , int , addr_t , addr_t , addr_t & , addr_t , addr_t , addr_t & );
inline __attribute__((always_inline)) void * add_3d_byte_int(void * , int , int , int , addr_t , addr_t , addr_t & , addr_t , addr_t , addr_t & );
inline __attribute__((always_inline)) v32int8 load_4x16_lo(v8uint32 );
inline __attribute__((always_inline)) v32int8 load_4x16_hi(v8uint32 );
inline __attribute__((always_inline)) v16int16 load_4x32_lo(v8uint32 );
inline __attribute__((always_inline)) v16int16 load_4x32_hi(v8uint32 );
inline __attribute__((always_inline)) v8int32 load_4x64_lo(v8uint32 );
inline __attribute__((always_inline)) v8int32 load_4x64_hi(v8uint32 );
inline __attribute__((always_inline)) void fifo_ld_pop_ss_to_v128int8_sparse_staging(int , fifo_state_t & , unsigned int );
inline __attribute__((always_inline)) void fifo_ld_pop_ss_to_v128uint8_sparse_staging(int , fifo_state_t & , unsigned int );
inline __attribute__((always_inline)) void fifo_ld_pop_ss_to_v128float8_sparse_staging(int , fifo_state_t & , unsigned int );
inline __attribute__((always_inline)) unsigned long long get_cycles();
inline __attribute__((always_inline)) void event2();
inline __attribute__((always_inline)) void event3();
inline __attribute__((always_inline)) void event4();
inline __attribute__((always_inline)) void event5();
// clang-format on

#endif // __AIE4B_AIE_API_COMPAT_H
