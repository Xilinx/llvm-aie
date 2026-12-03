//===- aie4_streams_mem.h --------------------------------------*- C++ -*-===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2025-2026 Advanced Micro Devices, Inc. or its affiliates
//
//===---------------------------------------------------------------------===//

#ifndef __AIE4_STREAMS_MEM_H__
#define __AIE4_STREAMS_MEM_H__

#define GET_SET_SR_SS_REGS(T, FUNC_SUFFIX)                                     \
  INTRINSIC(T) get_##FUNC_SUFFIX(int idx_ss) {                                 \
    return __builtin_aie4_get_##FUNC_SUFFIX(idx_ss);                           \
  }                                                                            \
  INTRINSIC(void) set_##FUNC_SUFFIX(int idx_ss, T val) {                       \
    return __builtin_aie4_set_##FUNC_SUFFIX(idx_ss, val);                      \
  }

GET_SET_SR_SS_REGS(bool, tlast)
GET_SET_SR_SS_REGS(bool, ss_conflict)
GET_SET_SR_SS_REGS(int, ss_tkeep)

#undef GET_SET_SR_SS_REGS

// Type, Function, Suffix, Resource
#define GET_SS_INNER(T, F, S, R)                                               \
  INTRINSIC(T) get_ss_##T##S##R() { return {__builtin_aie4_##F##S(0)}; }       \
  INTRINSIC(T) get_ss_##T##S##R(int idx_ss) {                                  \
    return {__builtin_aie4_##F##S(idx_ss)};                                    \
  }                                                                            \
  INTRINSIC(T) get_ss_##T##S##R(int idx_ss, bool &tlast) {                     \
    T tmp = {__builtin_aie4_##F##S(idx_ss)};                                   \
    tlast = get_tlast(idx_ss);                                                 \
    return tmp;                                                                \
  }                                                                            \
  INTRINSIC(T)                                                                 \
  get_ss_##T##S##R(int idx_ss, bool &tlast, bool &conflict, int &words_read) { \
    T tmp = {__builtin_aie4_##F##S(idx_ss)};                                   \
    tlast = get_tlast(idx_ss);                                                 \
    conflict = get_ss_conflict(idx_ss);                                        \
    words_read = get_ss_tkeep(idx_ss);                                         \
    return tmp;                                                                \
  }

#define GET_SS_RSRC(T, F)                                                      \
  GET_SS_INNER(T, F, , )                                                       \
  GET_SS_INNER(T, F, , _rsrca)                                                 \
  GET_SS_INNER(T, F, , _rsrcb)

#define GET_SS(T, F, S)                                                        \
  GET_SS_INNER(T, F, S, )                                                      \
  GET_SS_INNER(T, F, S, _rsrca)                                                \
  GET_SS_INNER(T, F, S, _rsrcb)

// ss_1024_int1
GET_SS_RSRC(v1024int1, get_ss)
GET_SS_RSRC(v1024uint1, get_ss)

// ss_1024_int2
GET_SS_RSRC(v512int2, get_ss)
GET_SS_RSRC(v512uint2, get_ss)

// ss_1024_int4
GET_SS_RSRC(v256int4, get_ss) // might cause stalls (Y regs)
GET_SS(v256int4, get_ss, _weight)
GET_SS(v256int4, get_ss, _activation) // once every odd cycle  (Y regs)
GET_SS_RSRC(v256uint4, get_ss)
GET_SS(v256uint4, get_ss, _weight)
GET_SS(v256uint4, get_ss, _activation)

// ss_1024_int8
GET_SS_RSRC(v128int8, get_ss)
GET_SS(v128int8, get_ss, _weight)
GET_SS(v128int8, get_ss, _activation)
GET_SS_RSRC(v128uint8, get_ss)
GET_SS(v128uint8, get_ss, _weight)
GET_SS(v128uint8, get_ss, _activation)

// ss_1024_int16
GET_SS_RSRC(v64int16, get_ss)
GET_SS(v64int16, get_ss, _weight)
GET_SS(v64int16, get_ss, _activation)
GET_SS_RSRC(v64uint16, get_ss)
GET_SS(v64uint16, get_ss, _weight)
GET_SS(v64uint16, get_ss, _activation)

// ss_1024_int32
GET_SS_RSRC(v32int32, get_ss)
GET_SS(v32int32, get_ss, _weight)
GET_SS(v32int32, get_ss, _activation)
GET_SS_RSRC(v32uint32, get_ss)
GET_SS(v32uint32, get_ss, _weight)
GET_SS(v32uint32, get_ss, _activation)

// ss_1024_float8
GET_SS_RSRC(v128float8, get_ss)
GET_SS(v128float8, get_ss, _weight)
GET_SS(v128float8, get_ss, _activation)

// ss_1024_bfloat16
GET_SS_RSRC(v64bfloat16, get_ss)
GET_SS(v64bfloat16, get_ss, _weight)
GET_SS(v64bfloat16, get_ss, _activation)

// ss_1024_float
GET_SS_RSRC(v32float, get_ss)
GET_SS(v32float, get_ss, _weight)
GET_SS(v32float, get_ss, _activation)

#ifdef ME_HAS_FP6_FP4
// ss_1024_fp4_fp6
GET_SS_RSRC(v256float4, get_ss)
GET_SS(v256float4, get_ss, _weight)
GET_SS(v256float4, get_ss, _activation)
#endif

// ss_512_int1
GET_SS_RSRC(v512int1, getl_wss)
GET_SS_RSRC(v512uint1, getl_wss)

// ss_512_int2
GET_SS_RSRC(v256int2, getl_wss)
GET_SS_RSRC(v256uint2, getl_wss)

// ss_512_int4
GET_SS_RSRC(v128int4, getl_wss)
GET_SS_RSRC(v128uint4, getl_wss)

// ss_512_int8
GET_SS_RSRC(v64int8, getl_wss)
GET_SS_RSRC(v64uint8, getl_wss)

// ss_512_int16
GET_SS_RSRC(v32int16, getl_wss)
GET_SS_RSRC(v32uint16, getl_wss)

// ss_512_int32
GET_SS_RSRC(v16int32, getl_wss)
GET_SS_RSRC(v16uint32, getl_wss)

// ss_512_bfloat16
GET_SS_RSRC(v32bfloat16, getl_wss)

// ss_512_float
GET_SS_RSRC(v16float, getl_wss)

// ss_512_float8
GET_SS_RSRC(v64float8, getl_wss)

#ifdef ME_HAS_FP6_FP4
// ss_512_fp4_fp6
GET_SS_RSRC(v128float4, getl_wss)
#endif

#undef GET_SS
#undef GET_SS_INNER
#undef GET_SS_RSRC

// aie_core.h
// Helper template for get_ss.
template <typename T, typename... Types> struct is_one_of_impl {
  static constexpr bool value = (__is_same(T, Types) || ...);
};

template <typename T, typename... Types>
constexpr bool is_one_of = is_one_of_impl<T, Types...>::value;

template <typename T> constexpr bool is_stream_1k_supported() {
  return is_one_of<T, v1024int1, v1024uint1, v512int2, v512uint2, v256int4,
                   v256uint4, v128int8, v128uint8, v64int16, v64uint16,
                   v32int32, v32uint32, v32float, v64bfloat16, v128float8
#ifdef ME_HAS_FP6_FP4
                   ,
                   v256float4
#endif
                   >;
}

template <typename T> constexpr bool is_stream_512b_supported() {
  return is_one_of<T, v512int1, v512uint1, v256int2, v256uint2, v128int4,
                   v128uint4, v64int8, v64uint8, v32int16, v32uint16, v16int32,
                   v16uint32, v16float, v32bfloat16, v64float8
#ifdef ME_HAS_FP6_FP4
                   ,
                   v128float4
#endif
                   >;
}

template <typename T,
          aie_stream_resource_in Resource = aie_stream_resource_in::none,
          aie_stream_mode Mode = aie_stream_mode::none>
INTRINSIC(T)
get_ss(int idx) {
  static_assert(Resource == aie_stream_resource_in::a ||
                    Resource == aie_stream_resource_in::b ||
                    Resource == aie_stream_resource_in::none,
                "Invalid stream resource");
  static_assert(Mode == aie_stream_mode::none ||
                    Mode == aie_stream_mode::weight ||
                    Mode == aie_stream_mode::activation,
                "Invalid stream suffix");
  if constexpr (is_stream_512b_supported<T>())
    return __builtin_bit_cast(T, __builtin_aie4_getl_wss(idx));
  if constexpr (is_stream_1k_supported<T>()) {
    if constexpr (Mode == aie_stream_mode::weight)
      return __builtin_bit_cast(T, __builtin_aie4_get_ss_weight(idx));
    if constexpr (Mode == aie_stream_mode::activation)
      return __builtin_bit_cast(T, __builtin_aie4_get_ss_activation(idx));
    return __builtin_bit_cast(T, __builtin_aie4_get_ss(idx));
  }

  static_assert(is_stream_512b_supported<T>() || is_stream_1k_supported<T>(),
                "Invalid type for get_ss.");
}

#endif // __AIE4_STREAMS_MEM_H__
