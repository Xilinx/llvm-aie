//===- aie4a_aie_api_compat.h -----------------------------------*- C++-*-===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2025-2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//

#ifndef __AIE4A_AIE_API_COMPAT_H
#define __AIE4A_AIE_API_COMPAT_H

// clang-format off
inline __attribute__((always_inline)) int zeroextend4(int );
inline __attribute__((always_inline)) int signextend4(int );
inline __attribute__((always_inline)) int zeroextend1(int );
inline __attribute__((always_inline)) int signextend1(int );
inline __attribute__((always_inline)) int zeroextend2(int );
inline __attribute__((always_inline)) int signextend2(int );
inline __attribute__((always_inline)) v64mx6 insert_shft(v64mx6 , v16int4 );
inline __attribute__((always_inline)) v64mx6 insert_data(v64mx6 , v64int4 );
inline __attribute__((always_inline)) v64int4 extract_data(v64mx6 );
inline __attribute__((always_inline)) v64mx6b insert_shft(v64mx6b , v16int4 );
inline __attribute__((always_inline)) v64mx6b insert_data(v64mx6b , v64int4 );
inline __attribute__((always_inline)) v64int4 extract_data(v64mx6b );
inline __attribute__((always_inline)) v128mx6 insert_shft(v128mx6 , v32int4 );
inline __attribute__((always_inline)) v128mx6 insert_data(v128mx6 , v128int4 );
inline __attribute__((always_inline)) v128int4 extract_data(v128mx6 );
inline __attribute__((always_inline)) v128mx6b insert_shft(v128mx6b , v32int4 );
inline __attribute__((always_inline)) v128mx6b insert_data(v128mx6b , v128int4 );
inline __attribute__((always_inline)) v128int4 extract_data(v128mx6b );
inline __attribute__((always_inline)) v256mx6 insert_shft_l(v256mx6 , v32int4 );
inline __attribute__((always_inline)) v256mx6 insert_shft_h(v256mx6 , v32int4 );
inline __attribute__((always_inline)) v256mx6 insert_data(v256mx6 , v256int4 );
inline __attribute__((always_inline)) v256int4 extract_data(v256mx6 );
inline __attribute__((always_inline)) v256mx6b insert_shft_l(v256mx6b , v32int4 );
inline __attribute__((always_inline)) v256mx6b insert_shft_h(v256mx6b , v32int4 );
inline __attribute__((always_inline)) v256mx6b insert_data(v256mx6b , v256int4 );
inline __attribute__((always_inline)) v256int4 extract_data(v256mx6b );
inline __attribute__((always_inline)) v16accfloat broadcast_accfloat(float );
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
inline __attribute__((always_inline)) void fifo_ld_reset(v128int8_sparse_unaligned *& , fifo_state_t & );
inline __attribute__((always_inline)) void fifo_ld_fill(v128int8_sparse_unaligned *& , fifo_state_t & );
inline __attribute__((always_inline)) void fifo_ld_reset(v128uint8_sparse_unaligned *& , fifo_state_t & );
inline __attribute__((always_inline)) void fifo_ld_fill(v128uint8_sparse_unaligned *& , fifo_state_t & );
inline __attribute__((always_inline)) void fifo_ld_reset(v128float8_sparse_unaligned *& , fifo_state_t & );
inline __attribute__((always_inline)) void fifo_ld_fill(v128float8_sparse_unaligned *& , fifo_state_t & );
inline __attribute__((always_inline)) void fifo_ld_reset(v256mx6b_sparse_unaligned *& , fifo_state_t & );
inline __attribute__((always_inline)) void fifo_ld_fill(v256mx6b_sparse_unaligned *& , fifo_state_t & );
inline __attribute__((always_inline)) void fifo_ld_pop_staging(v128int8_sparse_unaligned *& , fifo_state_t & , unsigned int );
inline __attribute__((always_inline)) void fifo_ld_pop_1d_byte_staging(v128int8_sparse_unaligned *& , fifo_state_t & , int , unsigned int );
inline __attribute__((always_inline)) void fifo_ld_pop_2d_byte_staging(v128int8_sparse_unaligned *& , fifo_state_t & , int , int , addr_t & , int , unsigned int );
inline __attribute__((always_inline)) void fifo_ld_pop_3d_byte_staging(v128int8_sparse_unaligned *& , fifo_state_t & , int , int , addr_t & , int , int , addr_t & , int , unsigned int );
inline __attribute__((always_inline)) void fifo_ld_pop_staging(v128uint8_sparse_unaligned *& , fifo_state_t & , unsigned int );
inline __attribute__((always_inline)) void fifo_ld_pop_1d_byte_staging(v128uint8_sparse_unaligned *& , fifo_state_t & , int , unsigned int );
inline __attribute__((always_inline)) void fifo_ld_pop_2d_byte_staging(v128uint8_sparse_unaligned *& , fifo_state_t & , int , int , addr_t & , int , unsigned int );
inline __attribute__((always_inline)) void fifo_ld_pop_3d_byte_staging(v128uint8_sparse_unaligned *& , fifo_state_t & , int , int , addr_t & , int , int , addr_t & , int , unsigned int );
inline __attribute__((always_inline)) void fifo_ld_pop_staging(v128float8_sparse_unaligned *& , fifo_state_t & , unsigned int );
inline __attribute__((always_inline)) void fifo_ld_pop_1d_byte_staging(v128float8_sparse_unaligned *& , fifo_state_t & , int , unsigned int );
inline __attribute__((always_inline)) void fifo_ld_pop_2d_byte_staging(v128float8_sparse_unaligned *& , fifo_state_t & , int , int , addr_t & , int , unsigned int );
inline __attribute__((always_inline)) void fifo_ld_pop_3d_byte_staging(v128float8_sparse_unaligned *& , fifo_state_t & , int , int , addr_t & , int , int , addr_t & , int , unsigned int );
inline __attribute__((always_inline)) void fifo_ld_pop_staging(v256mx6b_sparse_unaligned *& , fifo_state_t & , unsigned int );
inline __attribute__((always_inline)) void fifo_ld_pop_1d_byte_staging(v256mx6b_sparse_unaligned *& , fifo_state_t & , int , unsigned int );
inline __attribute__((always_inline)) void fifo_ld_pop_2d_byte_staging(v256mx6b_sparse_unaligned *& , fifo_state_t & , int , int , addr_t & , int , unsigned int );
inline __attribute__((always_inline)) void fifo_ld_pop_3d_byte_staging(v256mx6b_sparse_unaligned *& , fifo_state_t & , int , int , addr_t & , int , int , addr_t & , int , unsigned int );
inline __attribute__((always_inline)) void fifo_ld_pop_ss_to_v128int8_sparse_staging(int , fifo_state_t & , unsigned int );
inline __attribute__((always_inline)) void fifo_ld_pop_ss_to_v128uint8_sparse_staging(int , fifo_state_t & , unsigned int );
inline __attribute__((always_inline)) void fifo_ld_pop_ss_to_v128float8_sparse_staging(int , fifo_state_t & , unsigned int );
inline __attribute__((always_inline)) void fifo_ld_pop_ss_to_v256mx6b_sparse_staging(int , fifo_state_t & , unsigned int );
inline __attribute__((always_inline)) v128float8 fifo_ld_pop_ss_rsrca_v128float6_to_v128float8(int , fifo_state_t & );
inline __attribute__((always_inline)) v128float8 fifo_ld_pop_ss_rsrcb_v128float6_to_v128float8(int , fifo_state_t & );
inline __attribute__((always_inline)) void fifo_ld_pop_ss_rsrca_v128float6_to_v128float8_staging(int , fifo_state_t & , unsigned int );
inline __attribute__((always_inline)) void fifo_ld_pop_ss_rsrcb_v128float6_to_v128float8_staging(int , fifo_state_t & , unsigned int );
inline __attribute__((always_inline)) unsigned long long get_cycles();
inline __attribute__((always_inline)) void event2();
inline __attribute__((always_inline)) void event3();
inline __attribute__((always_inline)) void event4();
inline __attribute__((always_inline)) void event5();
// clang-format on

#endif // __AIE4A_AIE_API_COMPAT_H
