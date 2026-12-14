//===- aie4_defines.h ------------------------------------------*- C++ -*-===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2025 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//

#ifndef __AIE4_DEFINES_H__
#define __AIE4_DEFINES_H__

// Natural alignment of vectors
#define AIE_VECTOR_LDST_ALIGN 128

// TODO: Add remaining definitions
// ------------------------------------------------------------
// Status and Control Registers

#define srCarry 0
#define srSRS_of 1
#define srUPS_of 2
#define srFPMflags 3
#define srF2Iflags 4
#define srF2Fflags 5
#define srSparse_of 6
#define srFifo_of 7
#define srFifo_uf 8
#define srF2Bflags 9
#define srFPCnvFl2Fx 10
#define srFPCnvFx2Fl 11
#define srFPNlf 12
#define srFPVflags 13
#define srSS0_tlast 14
#define srSS0_cf 15
#define srSS0_tkeep 16
#define srSS1_tlast 17
#define srSS1_cf 18
#define srSS1_tkeep 19
#define srFifoa_wd 20
#define srFifob_wd 21
#define srMX6bError 22

#define crVecSat 23
#define crVecRnd 24
#define crFPMMask 25
#define crMCDEn 26
#define crSCDEn 27
#define crF2Imask 28
#define crF2Fmask 29
#define crUnpackSize 30
#define crSRSMode 31
#define crUPSMode 32
#define crPackSize 33
#define crVaddSign0 34
#define crVaddSign1 35
#define crUnpackSign0 36
#define crUnpackSign1 37
#define crPackSign0 38
#define crPackSign1 39
#define crUPSSign0 40
#define crUPSSign1 41
#define crSRSSign0 42
#define crSRSSign1 43
#define crFPConvSat 44
#define crSat 45
#define crRnd 46
#define crFPOrder 47
#define crFPCnvFl2FxMask 48
#define crFPCnvFx2FlMask 49
#define crFPNlfMask 50
#define crF2Bmask 51
#define crFPVMask 52
#define crF2BConvSat 53
#define crF2BConvEBS 54
#define crIntMMode 55

#define FP32_NAN 0x7fffffff

// scalar compare
#define cmp_sgeu 0
#define cmp_sltu 1
#define cmp_maxu 2
#define cmp_minu 3
#define cmp_sge 16
#define cmp_slt 17
#define cmp_max 18
#define cmp_min 19
#define cmp_seq 20
#define cmp_sne 21
#define cmp_ge_fp32 22
#define cmp_lt_fp32 23
#define cmp_eq_fp32 24
#define cmp_ne_fp32 25
#define cmp_max_fp32 26
#define cmp_min_fp32 27

#define FP32_NAN 0x7fffffff

// ------------------------------------------------------------
//! @addtogroup intr_gpvectorop_mode_rnd
//! @{
//! @anchor rounding_modes
//! @brief No rounding - Truncate LSB, always round down (towards negative
//! infinity)
#define rnd_floor 0
//! @brief No rounding - Always round up (towards positive infinity)
#define rnd_ceil 1
//! @brief No rounding - Truncate LSB, always round towards 0
#define rnd_sym_floor 2
//! @brief No rounding - Always round up towards infinity
#define rnd_sym_ceil 3
//! @brief Round halfway towards negative infinity
#define rnd_neg_inf 8
//! @brief Round halfway towards positive infinity
#define rnd_pos_inf 9
//! @brief Round halfway towards zero (away from infinity)
#define rnd_sym_zero 10
//! @brief Round halfway towards infinity (away from zero)
#define rnd_sym_inf 11
//! @brief Round halfway towards nearest even number
#define rnd_conv_even 12
//! @brief Round halfway towards nearest odd number
#define rnd_conv_odd 13
//! @brief Use stochastic rounding (biased rounding)
#define rnd_stochastic 16
//! @}

// ------------------------------------------------------------

// ups-size
#define ups_shrt 0
#define ups_long 1

// assign high part of UPS
#define ups_nohi 0
#define ups_dohi 1

enum class aie_dm_resource {
  none,
  PM,
  DM,
  DM_test,
  stack,
  a,
  b,
  c,
  d,
  ab,
  ac,
  ad,
  bc,
  bd,
  cd,
  TM
};

#define AIE_DM_RESOURCE(X)                                                     \
  __attribute__((address_space(static_cast<signed>(aie_dm_resource::X))))

#define __aie_dm_resource_stack AIE_DM_RESOURCE(stack)
#define __aie_dm_resource_a AIE_DM_RESOURCE(a)
#define __aie_dm_resource_b AIE_DM_RESOURCE(b)
#define __aie_dm_resource_c AIE_DM_RESOURCE(c)
#define __aie_dm_resource_d AIE_DM_RESOURCE(d)
#define __aie_dm_resource_ab AIE_DM_RESOURCE(ab)
#define __aie_dm_resource_ac AIE_DM_RESOURCE(ac)
#define __aie_dm_resource_ad AIE_DM_RESOURCE(ad)
#define __aie_dm_resource_bc AIE_DM_RESOURCE(bc)
#define __aie_dm_resource_bd AIE_DM_RESOURCE(bd)
#define __aie_dm_resource_cd AIE_DM_RESOURCE(cd)
#define __aie_dm_resource_TM AIE_DM_RESOURCE(TM)

#define __aie_access_always

template <typename T> struct aie_dm_resource_remove {
  using type = T;
};

template <typename T, int N>
struct aie_dm_resource_remove<T __attribute__((address_space(N)))> {
  using type = T;
};
template <typename T, int N>
struct aie_dm_resource_remove<const T __attribute__((address_space(N)))> {
  using type = const T;
};
template <typename T, int N>
struct aie_dm_resource_remove<volatile T __attribute__((address_space(N)))> {
  using type = T;
};
template <typename T, int N>
struct aie_dm_resource_remove<const volatile T
                              __attribute__((address_space(N)))> {
  using type = const T;
};

template <typename T>
using aie_dm_resource_remove_t = typename aie_dm_resource_remove<T>::type;

template <typename T, aie_dm_resource Resource> struct aie_dm_resource_set {
  using type = T;
};

template <typename T> struct aie_dm_resource_set<T, aie_dm_resource::a> {
  using type = T __aie_dm_resource_a;
};
template <typename T> struct aie_dm_resource_set<T, aie_dm_resource::b> {
  using type = T __aie_dm_resource_b;
};
template <typename T> struct aie_dm_resource_set<T, aie_dm_resource::c> {
  using type = T __aie_dm_resource_c;
};
template <typename T> struct aie_dm_resource_set<T, aie_dm_resource::d> {
  using type = T __aie_dm_resource_d;
};
template <typename T> struct aie_dm_resource_set<T, aie_dm_resource::stack> {
  using type = T __aie_dm_resource_stack;
};
template <typename T> struct aie_dm_resource_set<T, aie_dm_resource::ab> {
  using type = T __aie_dm_resource_ab;
};
template <typename T> struct aie_dm_resource_set<T, aie_dm_resource::ac> {
  using type = T __aie_dm_resource_ac;
};
template <typename T> struct aie_dm_resource_set<T, aie_dm_resource::ad> {
  using type = T __aie_dm_resource_ad;
};
template <typename T> struct aie_dm_resource_set<T, aie_dm_resource::bc> {
  using type = T __aie_dm_resource_bc;
};
template <typename T> struct aie_dm_resource_set<T, aie_dm_resource::bd> {
  using type = T __aie_dm_resource_bd;
};
template <typename T> struct aie_dm_resource_set<T, aie_dm_resource::cd> {
  using type = T __aie_dm_resource_cd;
};

template <typename T, aie_dm_resource Resource>
using aie_dm_resource_set_t =
    typename aie_dm_resource_set<aie_dm_resource_remove_t<T>, Resource>::type;

template <typename T> struct aie_dm_resource_get {
  static constexpr aie_dm_resource value = aie_dm_resource::none;
};

template <typename T> struct aie_dm_resource_get<T __aie_dm_resource_a> {
  static constexpr aie_dm_resource value = aie_dm_resource::a;
};
template <typename T> struct aie_dm_resource_get<const T __aie_dm_resource_a> {
  static constexpr aie_dm_resource value = aie_dm_resource::a;
};
template <typename T>
struct aie_dm_resource_get<volatile T __aie_dm_resource_a> {
  static constexpr aie_dm_resource value = aie_dm_resource::a;
};
template <typename T>
struct aie_dm_resource_get<const volatile T __aie_dm_resource_a> {
  static constexpr aie_dm_resource value = aie_dm_resource::a;
};

template <typename T> struct aie_dm_resource_get<T __aie_dm_resource_b> {
  static constexpr aie_dm_resource value = aie_dm_resource::b;
};
template <typename T> struct aie_dm_resource_get<const T __aie_dm_resource_b> {
  static constexpr aie_dm_resource value = aie_dm_resource::b;
};
template <typename T>
struct aie_dm_resource_get<volatile T __aie_dm_resource_b> {
  static constexpr aie_dm_resource value = aie_dm_resource::b;
};
template <typename T>
struct aie_dm_resource_get<const volatile T __aie_dm_resource_b> {
  static constexpr aie_dm_resource value = aie_dm_resource::b;
};

template <typename T> struct aie_dm_resource_get<T __aie_dm_resource_c> {
  static constexpr aie_dm_resource value = aie_dm_resource::c;
};
template <typename T> struct aie_dm_resource_get<const T __aie_dm_resource_c> {
  static constexpr aie_dm_resource value = aie_dm_resource::c;
};
template <typename T>
struct aie_dm_resource_get<volatile T __aie_dm_resource_c> {
  static constexpr aie_dm_resource value = aie_dm_resource::c;
};
template <typename T>
struct aie_dm_resource_get<const volatile T __aie_dm_resource_c> {
  static constexpr aie_dm_resource value = aie_dm_resource::c;
};

template <typename T> struct aie_dm_resource_get<T __aie_dm_resource_d> {
  static constexpr aie_dm_resource value = aie_dm_resource::d;
};
template <typename T> struct aie_dm_resource_get<const T __aie_dm_resource_d> {
  static constexpr aie_dm_resource value = aie_dm_resource::d;
};
template <typename T>
struct aie_dm_resource_get<volatile T __aie_dm_resource_d> {
  static constexpr aie_dm_resource value = aie_dm_resource::d;
};
template <typename T>
struct aie_dm_resource_get<const volatile T __aie_dm_resource_d> {
  static constexpr aie_dm_resource value = aie_dm_resource::d;
};

template <typename T> struct aie_dm_resource_get<T __aie_dm_resource_stack> {
  static constexpr aie_dm_resource value = aie_dm_resource::stack;
};
template <typename T>
struct aie_dm_resource_get<const T __aie_dm_resource_stack> {
  static constexpr aie_dm_resource value = aie_dm_resource::stack;
};
template <typename T>
struct aie_dm_resource_get<volatile T __aie_dm_resource_stack> {
  static constexpr aie_dm_resource value = aie_dm_resource::stack;
};
template <typename T>
struct aie_dm_resource_get<const volatile T __aie_dm_resource_stack> {
  static constexpr aie_dm_resource value = aie_dm_resource::stack;
};

template <typename T> struct aie_dm_resource_get<T __aie_dm_resource_ab> {
  static constexpr aie_dm_resource value = aie_dm_resource::ab;
};
template <typename T> struct aie_dm_resource_get<const T __aie_dm_resource_ab> {
  static constexpr aie_dm_resource value = aie_dm_resource::ab;
};
template <typename T>
struct aie_dm_resource_get<volatile T __aie_dm_resource_ab> {
  static constexpr aie_dm_resource value = aie_dm_resource::ab;
};
template <typename T>
struct aie_dm_resource_get<const volatile T __aie_dm_resource_ab> {
  static constexpr aie_dm_resource value = aie_dm_resource::ab;
};

template <typename T> struct aie_dm_resource_get<T __aie_dm_resource_ac> {
  static constexpr aie_dm_resource value = aie_dm_resource::ac;
};
template <typename T> struct aie_dm_resource_get<const T __aie_dm_resource_ac> {
  static constexpr aie_dm_resource value = aie_dm_resource::ac;
};
template <typename T>
struct aie_dm_resource_get<volatile T __aie_dm_resource_ac> {
  static constexpr aie_dm_resource value = aie_dm_resource::ac;
};
template <typename T>
struct aie_dm_resource_get<const volatile T __aie_dm_resource_ac> {
  static constexpr aie_dm_resource value = aie_dm_resource::ac;
};

template <typename T> struct aie_dm_resource_get<T __aie_dm_resource_ad> {
  static constexpr aie_dm_resource value = aie_dm_resource::ad;
};
template <typename T> struct aie_dm_resource_get<const T __aie_dm_resource_ad> {
  static constexpr aie_dm_resource value = aie_dm_resource::ad;
};
template <typename T>
struct aie_dm_resource_get<volatile T __aie_dm_resource_ad> {
  static constexpr aie_dm_resource value = aie_dm_resource::ad;
};
template <typename T>
struct aie_dm_resource_get<const volatile T __aie_dm_resource_ad> {
  static constexpr aie_dm_resource value = aie_dm_resource::ad;
};

template <typename T> struct aie_dm_resource_get<T __aie_dm_resource_bc> {
  static constexpr aie_dm_resource value = aie_dm_resource::bc;
};
template <typename T> struct aie_dm_resource_get<const T __aie_dm_resource_bc> {
  static constexpr aie_dm_resource value = aie_dm_resource::bc;
};
template <typename T>
struct aie_dm_resource_get<volatile T __aie_dm_resource_bc> {
  static constexpr aie_dm_resource value = aie_dm_resource::bc;
};
template <typename T>
struct aie_dm_resource_get<const volatile T __aie_dm_resource_bc> {
  static constexpr aie_dm_resource value = aie_dm_resource::bc;
};

template <typename T> struct aie_dm_resource_get<T __aie_dm_resource_bd> {
  static constexpr aie_dm_resource value = aie_dm_resource::bd;
};
template <typename T> struct aie_dm_resource_get<const T __aie_dm_resource_bd> {
  static constexpr aie_dm_resource value = aie_dm_resource::bd;
};
template <typename T>
struct aie_dm_resource_get<volatile T __aie_dm_resource_bd> {
  static constexpr aie_dm_resource value = aie_dm_resource::bd;
};
template <typename T>
struct aie_dm_resource_get<const volatile T __aie_dm_resource_bd> {
  static constexpr aie_dm_resource value = aie_dm_resource::bd;
};

template <typename T> struct aie_dm_resource_get<T __aie_dm_resource_cd> {
  static constexpr aie_dm_resource value = aie_dm_resource::cd;
};
template <typename T> struct aie_dm_resource_get<const T __aie_dm_resource_cd> {
  static constexpr aie_dm_resource value = aie_dm_resource::cd;
};
template <typename T>
struct aie_dm_resource_get<volatile T __aie_dm_resource_cd> {
  static constexpr aie_dm_resource value = aie_dm_resource::cd;
};
template <typename T>
struct aie_dm_resource_get<const volatile T __aie_dm_resource_cd> {
  static constexpr aie_dm_resource value = aie_dm_resource::cd;
};

template <typename T>
static constexpr aie_dm_resource aie_dm_resource_get_v =
    aie_dm_resource_get<T>::value;

template <typename T, aie_dm_resource Resource>
static constexpr bool aie_dm_resource_is_same_v =
    (Resource == aie_dm_resource_get_v<T>);

enum class aie_stream_mode {
  none,      // no special mode
  weight,    // weight mode
  activation // activation mode
};

enum class aie_stream_resource_in { none, a, b };
enum class aie_stream_resource_out { none, a, b };

#define __aie_stream_resource_in_a
#define __aie_stream_resource_in_b
#define __aie_stream_resource_out_a
#define __aie_stream_resource_out_b

template <typename T> struct aie_stream_resource_remove {
  using type = T;
};

template <typename T, int N>
struct aie_stream_resource_remove<T __attribute__((address_space(N)))> {
  using type = T;
};
template <typename T, int N>
struct aie_stream_resource_remove<const T __attribute__((address_space(N)))> {
  using type = const T;
};
template <typename T, int N>
struct aie_stream_resource_remove<volatile T
                                  __attribute__((address_space(N)))> {
  using type = T;
};
template <typename T, int N>
struct aie_stream_resource_remove<const volatile T
                                  __attribute__((address_space(N)))> {
  using type = const T;
};

template <typename T>
using aie_stream_resource_remove_t =
    typename aie_stream_resource_remove<T>::type;

template <typename T, aie_stream_resource_in Resource>
struct aie_stream_resource_in_set {
  using type = T;
};

template <typename T, aie_stream_resource_out Resource>
struct aie_stream_resource_out_set {
  using type = T;
};

template <typename T, aie_stream_resource_in Resource>
using aie_stream_resource_in_set_t =
    typename aie_stream_resource_in_set<aie_stream_resource_remove_t<T>,
                                        Resource>::type;

template <typename T, aie_stream_resource_out Resource>
using aie_stream_resource_out_set_t =
    typename aie_stream_resource_out_set<aie_stream_resource_remove_t<T>,
                                         Resource>::type;

template <typename T> struct aie_stream_resource_in_get {
  static constexpr aie_stream_resource_in value = aie_stream_resource_in::none;
};

template <typename T> struct aie_stream_resource_out_get {
  static constexpr aie_stream_resource_out value =
      aie_stream_resource_out::none;
};

template <typename T>
static constexpr aie_stream_resource_in aie_stream_resource_in_get_v =
    aie_stream_resource_in_get<T>::value;

template <typename T>
static constexpr aie_stream_resource_out aie_stream_resource_out_get_v =
    aie_stream_resource_out_get<T>::value;

template <typename T, aie_stream_resource_in Resource>
static constexpr bool aie_stream_resource_in_is_same_v =
    (Resource == aie_stream_resource_in_get_v<T>);

template <typename T, aie_stream_resource_out Resource>
static constexpr bool aie_stream_resource_out_is_same_v =
    (Resource == aie_stream_resource_out_get_v<T>);

#define FOR_0_2(m, s) m(0) s m(1) s m(2)

#define FOR_0_3(m, s) m(0) s m(1) s m(2) s m(3)

#define FOR_0_5(m, s) m(0) s m(1) s m(2) s m(3) s m(4) s m(5)

#define FOR_0_15(m, s)                                                         \
  m(0) s m(1) s m(2) s m(3) s m(4) s m(5) s m(6) s m(7) s m(8) s m(9) s m(10)  \
      s m(11) s m(12) s m(13) s m(14) s m(15)

#define FOR_1_31(m, s)                                                         \
  m(1) s m(2) s m(3) s m(4) s m(5) s m(6) s m(7) s m(8) s m(9) s m(10) s m(11) \
      s m(12) s m(13) s m(14) s m(15) s m(16) s m(17) s m(18) s m(19) s m(20)  \
          s m(21) s m(22) s m(23) s m(24) s m(25) s m(26) s m(27) s m(28)      \
              s m(29) s m(30) s m(31)

#define FOR_0_31(m, s)                                                         \
  m(0) s m(1) s m(2) s m(3) s m(4) s m(5) s m(6) s m(7) s m(8) s m(9) s m(10)  \
      s m(11) s m(12) s m(13) s m(14) s m(15) s m(16) s m(17) s m(18) s m(19)  \
          s m(20) s m(21) s m(22) s m(23) s m(24) s m(25) s m(26) s m(27)      \
              s m(28) s m(29) s m(30) s m(31)

#define FOR_0_35(m, s)                                                         \
  m(0) s m(1) s m(2) s m(3) s m(4) s m(5) s m(6) s m(7) s m(8) s m(9) s m(10)  \
      s m(11) s m(12) s m(13) s m(14) s m(15) s m(16) s m(17) s m(18) s m(19)  \
          s m(20) s m(21) s m(22) s m(23) s m(24) s m(25) s m(26) s m(27)      \
              s m(28) s m(29) s m(30) s m(31) s m(32) s m(33) s m(34) s m(35)

#define FOR_0_36(m, s)                                                         \
  m(0) s m(1) s m(2) s m(3) s m(4) s m(5) s m(6) s m(7) s m(8) s m(9) s m(10)  \
      s m(11) s m(12) s m(13) s m(14) s m(15) s m(16) s m(17) s m(18) s m(19)  \
          s m(20) s m(21) s m(22) s m(23) s m(24) s m(25) s m(26) s m(27)      \
              s m(28) s m(29) s m(30) s m(31) s m(32) s m(33) s m(34) s m(35)  \
                  s m(36)

#define FOR_0_37(m, s)                                                         \
  m(0) s m(1) s m(2) s m(3) s m(4) s m(5) s m(6) s m(7) s m(8) s m(9) s m(10)  \
      s m(11) s m(12) s m(13) s m(14) s m(15) s m(16) s m(17) s m(18) s m(19)  \
          s m(20) s m(21) s m(22) s m(23) s m(24) s m(25) s m(26) s m(27)      \
              s m(28) s m(29) s m(30) s m(31) s m(32) s m(33) s m(34) s m(35)  \
                  s m(36) s m(37)

#define FOR_0_39(m, s)                                                         \
  m(0) s m(1) s m(2) s m(3) s m(4) s m(5) s m(6) s m(7) s m(8) s m(9) s m(10)  \
      s m(11) s m(12) s m(13) s m(14) s m(15) s m(16) s m(17) s m(18) s m(19)  \
          s m(20) s m(21) s m(22) s m(23) s m(24) s m(25) s m(26) s m(27)      \
              s m(28) s m(29) s m(30) s m(31) s m(32) s m(33) s m(34) s m(35)  \
                  s m(36) s m(37) s m(38) s m(39)

#define FOR_0_42(m, s)                                                         \
  m(0) s m(1) s m(2) s m(3) s m(4) s m(5) s m(6) s m(7) s m(8) s m(9) s m(10)  \
      s m(11) s m(12) s m(13) s m(14) s m(15) s m(16) s m(17) s m(18) s m(19)  \
          s m(20) s m(21) s m(22) s m(23) s m(24) s m(25) s m(26) s m(27)      \
              s m(28) s m(29) s m(30) s m(31) s m(32) s m(33) s m(34) s m(35)  \
                  s m(36) s m(37) s m(38) s m(39) s m(40) s m(41) s m(42)

#define FOR_0_47(m, s)                                                         \
  m(0) s m(1) s m(2) s m(3) s m(4) s m(5) s m(6) s m(7) s m(8) s m(9) s m(10)  \
      s m(11) s m(12) s m(13) s m(14) s m(15) s m(16) s m(17) s m(18) s m(19)  \
          s m(20) s m(21) s m(22) s m(23) s m(24) s m(25) s m(26) s m(27)      \
              s m(28) s m(29) s m(30) s m(31) s m(32) s m(33) s m(34) s m(35)  \
                  s m(36) s m(37) s m(38) s m(39) s m(40) s m(41) s m(42)      \
                      s m(43) s m(44) s m(45) s m(46) s m(47)

#define FOR_0_59(m, s)                                                         \
  m(0) s m(1) s m(2) s m(3) s m(4) s m(5) s m(6) s m(7) s m(8) s m(9) s m(10)  \
      s m(11) s m(12) s m(13) s m(14) s m(15) s m(16) s m(17) s m(18) s m(19)  \
          s m(20) s m(21) s m(22) s m(23) s m(24) s m(25) s m(26) s m(27)      \
              s m(28) s m(29) s m(30) s m(31) s m(32) s m(33) s m(34) s m(35)  \
                  s m(36) s m(37) s m(38) s m(39) s m(40) s m(41) s m(42)      \
                      s m(43) s m(44) s m(45) s m(46) s m(47) s m(48) s m(49)  \
                          s m(50) s m(51) s m(52) s m(53) s m(54) s m(55)      \
                              s m(56) s m(57) s m(58) s m(59)

#define FOR_32_63(m, s)                                                        \
  m(32) s m(33) s m(34) s m(35) s m(36) s m(37) s m(38) s m(39) s m(40)        \
      s m(41) s m(42) s m(43) s m(44) s m(45) s m(46) s m(47) s m(48) s m(49)  \
          s m(50) s m(51) s m(52) s m(53) s m(54) s m(55) s m(56) s m(57)      \
              s m(58) s m(59) s m(60) s m(61) s m(62) s m(63)

#define FOR_0_63(m, s)                                                         \
  m(0) s m(1) s m(2) s m(3) s m(4) s m(5) s m(6) s m(7) s m(8) s m(9) s m(10)  \
      s m(11) s m(12) s m(13) s m(14) s m(15) s m(16) s m(17) s m(18) s m(19)  \
          s m(20) s m(21) s m(22) s m(23) s m(24) s m(25) s m(26) s m(27)      \
              s m(28) s m(29) s m(30) s m(31) s m(32) s m(33) s m(34) s m(35)  \
                  s m(36) s m(37) s m(38) s m(39) s m(40) s m(41) s m(42)      \
                      s m(43) s m(44) s m(45) s m(46) s m(47) s m(48) s m(49)  \
                          s m(50) s m(51) s m(52) s m(53) s m(54) s m(55)      \
                              s m(56) s m(57) s m(58) s m(59) s m(60) s m(61)  \
                                  s m(62) s m(63)

#define FOR2_0_15(m, s)                                                        \
  m(0, 1, 0) s m(2, 3, 1) s m(4, 5, 2) s m(6, 7, 3) s m(8, 9, 4)               \
      s m(10, 11, 5) s m(12, 13, 6) s m(14, 15, 7) s m(16, 17, 8)              \
          s m(18, 19, 9) s m(20, 21, 10) s m(22, 23, 11) s m(24, 25, 12)       \
              s m(26, 27, 13) s m(28, 29, 14) s m(30, 31, 15)

#define FOR2_0_31(m, s)                                                        \
  m(0, 1, 0) s m(2, 3, 1) s m(4, 5, 2) s m(6, 7, 3) s m(8, 9, 4)               \
      s m(10, 11, 5) s m(12, 13, 6) s m(14, 15, 7) s m(16, 17, 8)              \
          s m(18, 19, 9) s m(20, 21, 10) s m(22, 23, 11) s m(24, 25, 12)       \
              s m(26, 27, 13) s m(28, 29, 14) s m(30, 31, 15) s m(32, 33, 16)  \
                  s m(34, 35, 17) s m(36, 37, 18) s m(38, 39, 19)              \
                      s m(40, 41, 20) s m(42, 43, 21) s m(44, 45, 22)          \
                          s m(46, 47, 23) s m(48, 49, 24) s m(50, 51, 25)      \
                              s m(52, 53, 26) s m(54, 55, 27) s m(56, 57, 28)  \
                                  s m(58, 59, 29) s m(60, 61, 30)              \
                                      s m(62, 63, 31)

#define FOR2_0_31_outer(m, s)                                                  \
  m(0, 32) s m(1, 33) s m(2, 34) s m(3, 35) s m(4, 36) s m(5, 37) s m(6, 38)   \
      s m(7, 39) s m(8, 40) s m(9, 41) s m(10, 42) s m(11, 43) s m(12, 44)     \
          s m(13, 45) s m(14, 46) s m(15, 47) s m(16, 48) s m(17, 49)          \
              s m(18, 50) s m(19, 51) s m(20, 52) s m(21, 53) s m(22, 54)      \
                  s m(23, 55) s m(24, 56) s m(25, 57) s m(26, 58) s m(27, 59)  \
                      s m(28, 60) s m(29, 61) s m(30, 62) s m(31, 63) s

#define SEP_VBAR |
#define SEP_EMPT
#define SEP_COMM ,
#define SEP_SEMC ;

#define NEVER_INLINE __attribute__((noinline))
#define ALWAYS_INLINE inline __attribute__((always_inline))

#define CN clobbers_not()

#endif // __AIE4_DEFINES_H__
