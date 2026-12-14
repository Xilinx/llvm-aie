//===- aiebase_typedefs.h ---------------------------------------*- C++ -*-===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2023-2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//

#ifndef __AIEBASE_TYPEDEFS_H
#define __AIEBASE_TYPEDEFS_H

#ifndef __COMPLEXINT_H__
#define __COMPLEXINT_H__

#include <stdbool.h>
#include <stdint.h>

struct cint16 {
#ifdef __cplusplus
  cint16(short re, short im = 0) : real(re), imag(im) {}
  cint16() = default;
#endif
  short real;
  short imag;
};
#ifdef __cplusplus
extern "C" {
#endif
#if (!defined(__AIENGINE__) && !defined(__PTHREAD_API__)) ||                   \
    defined(__PL_KERNEL__)
struct cint16 {
  short real;
  short imag;
};
#endif

#define COMPLEX_TYPE(type)                                                     \
  typedef struct {                                                             \
    type real;                                                                 \
    type imag;                                                                 \
  } c##type

COMPLEX_TYPE(int8_t);
COMPLEX_TYPE(int32_t);
COMPLEX_TYPE(int64_t);
COMPLEX_TYPE(uint8_t);
COMPLEX_TYPE(uint16_t);
COMPLEX_TYPE(uint32_t);
COMPLEX_TYPE(uint64_t);

typedef struct {
  float real;
  float imag;
} cfloat_t;

typedef cfloat_t cfloat;

#undef COMPLEX_TYPE

#define COMPLEX_TYPEDEF(type) typedef c##type##_t c##type;

COMPLEX_TYPEDEF(int8)
COMPLEX_TYPEDEF(int32)
COMPLEX_TYPEDEF(int64)
COMPLEX_TYPEDEF(uint8)
COMPLEX_TYPEDEF(uint16)
COMPLEX_TYPEDEF(uint32)
COMPLEX_TYPEDEF(uint64)

typedef struct cint16 cint16_t;
#undef COMPLEX_TYPEDEF

// cascade types - currently defined using int64_t
typedef struct {
  int64_t real;
  int64_t imag;
} cacc48_t;
typedef cacc48_t cacc48;
typedef int64_t acc48_t;
typedef acc48_t acc48;

#ifdef __cplusplus
};
#endif
inline int as_int(cuint16_t v) { return *(int *)&v; }
#endif // __COMPLEXINT_H__

#include <stdint.h>
// type alignment in bytes
#if __AIEARCH__ == 42 || __AIEARCH__ == 40
#define __MIN_ALIGNMENT_16 16
#define __MIN_ALIGNMENT_32 32
#define __MIN_ALIGNMENT_64 64
#define __MIN_ALIGNMENT_128 128
#define __MIN_ALIGNMENT_256 128
#elif __AIEARCH__ == 21 || __AIEARCH__ == 22
#define __MIN_ALIGNMENT_16 16
#define __MIN_ALIGNMENT_32 32
#define __MIN_ALIGNMENT_64 64
#define __MIN_ALIGNMENT_128 64
#define __MIN_ALIGNMENT_256 64
#else
#define __MIN_ALIGNMENT_16 16
#define __MIN_ALIGNMENT_32 32
#define __MIN_ALIGNMENT_64 32
#define __MIN_ALIGNMENT_128 32
#define __MIN_ALIGNMENT_256 32
#endif

// Scalar types
typedef bool uint1_t;
typedef unsigned char uint8;
typedef signed char int8;
typedef unsigned short uint16;
typedef signed short int16;
typedef unsigned int uint32;
typedef signed int int32;

#if __AIEARCH__ == 42 || __AIEARCH__ == 40
typedef uint1_t uint1;
#endif

// BitInt Types
typedef unsigned _BitInt(2) uint2_t;
typedef signed _BitInt(2) int2_t;

#if __AIEARCH__ == 42 || __AIEARCH__ == 40
typedef int2_t int2;
typedef uint2_t uint2;
#endif

typedef signed _BitInt(4) int4_t;
typedef unsigned _BitInt(4) uint4_t;
#if __AIEARCH__ == 42 || __AIEARCH__ == 40
typedef int4_t int4;
typedef uint4_t uint4;
#endif
typedef signed _BitInt(5) int5_t;
typedef unsigned _BitInt(5) uint5_t;
typedef signed _BitInt(6) int6_t;
typedef unsigned _BitInt(6) uint6_t;
typedef signed _BitInt(8) bint8_t;
typedef unsigned _BitInt(8) buint8_t;
// Complex BitInt Types
typedef signed _BitInt(32) v2cint16 __attribute__((__vector_size__(8)));
typedef unsigned _BitInt(32) v2cuint16 __attribute__((__vector_size__(8)));
typedef signed _BitInt(32) v4cint16 __attribute__((__vector_size__(16)));
typedef unsigned _BitInt(32) v4cuint16 __attribute__((__vector_size__(16)));
typedef signed _BitInt(32) v8cint16 __attribute__((__vector_size__(32)));
typedef unsigned _BitInt(32) v8cuint16 __attribute__((__vector_size__(32)));
typedef signed _BitInt(32) v16cint16 __attribute__((__vector_size__(64)));
typedef unsigned _BitInt(32) v16cuint16 __attribute__((__vector_size__(64)));
typedef signed _BitInt(32) v32cint16 __attribute__((__vector_size__(128)));
typedef unsigned _BitInt(32) v32cuint16 __attribute__((__vector_size__(128)));
typedef signed _BitInt(64) v2cint32 __attribute__((__vector_size__(16)));
typedef unsigned _BitInt(64) v2cuint32 __attribute__((__vector_size__(16)));
typedef signed _BitInt(64) v4cint32 __attribute__((__vector_size__(32)));
typedef unsigned _BitInt(64) v4cuint32 __attribute__((__vector_size__(32)));
typedef signed _BitInt(64) v8cint32 __attribute__((__vector_size__(64)));
typedef unsigned _BitInt(64) v8cuint32 __attribute__((__vector_size__(64)));
typedef signed _BitInt(64) v16cint32 __attribute__((__vector_size__(128)));
typedef unsigned _BitInt(64) v16cuint32 __attribute__((__vector_size__(128)));

// Vector types
typedef float v64float __attribute__((__vector_size__(256)))
__attribute__((aligned(__MIN_ALIGNMENT_256)));
typedef float v32float __attribute__((__vector_size__(128)))
__attribute__((aligned(__MIN_ALIGNMENT_128)));
typedef float v16float __attribute__((__vector_size__(64)))
__attribute__((aligned(__MIN_ALIGNMENT_64)));
typedef float v8float __attribute__((__vector_size__(32)))
__attribute__((aligned(__MIN_ALIGNMENT_32)));
typedef float v4float __attribute__((__vector_size__(16)))
__attribute__((aligned(__MIN_ALIGNMENT_16)));

#if __AIEARCH__ != 42 && __AIEARCH__ != 40
// AIE4 defines the 64-bit element vectors with int64_t elements below.
typedef int32_t v16int64 __attribute__((__vector_size__(128)))
__attribute__((aligned(__MIN_ALIGNMENT_128)));
typedef uint32_t v16uint64 __attribute__((__vector_size__(128)))
__attribute__((aligned(__MIN_ALIGNMENT_128)));
typedef int32_t v8int64 __attribute__((__vector_size__(64)))
__attribute__((aligned(__MIN_ALIGNMENT_64)));
typedef uint32_t v8uint64 __attribute__((__vector_size__(64)))
__attribute__((aligned(__MIN_ALIGNMENT_64)));
typedef int32_t v4int64 __attribute__((__vector_size__(32)))
__attribute__((aligned(__MIN_ALIGNMENT_32)));
typedef uint32_t v4uint64 __attribute__((__vector_size__(32)))
__attribute__((aligned(__MIN_ALIGNMENT_32)));
#endif

typedef int32_t v32int32 __attribute__((__vector_size__(128)))
__attribute__((aligned(__MIN_ALIGNMENT_128)));
typedef int16_t v64int16 __attribute__((__vector_size__(128)))
__attribute__((aligned(__MIN_ALIGNMENT_128)));
typedef int8_t v128int8 __attribute__((__vector_size__(128)))
__attribute__((aligned(__MIN_ALIGNMENT_128)));
typedef uint32_t v32uint32 __attribute__((__vector_size__(128)))
__attribute__((aligned(__MIN_ALIGNMENT_128)));
typedef uint16_t v64uint16 __attribute__((__vector_size__(128)))
__attribute__((aligned(__MIN_ALIGNMENT_128)));
typedef uint8_t v128uint8 __attribute__((__vector_size__(128)))
__attribute__((aligned(__MIN_ALIGNMENT_128)));

typedef int32_t v16int32 __attribute__((__vector_size__(64)))
__attribute__((aligned(__MIN_ALIGNMENT_64)));
typedef int16_t v32int16 __attribute__((__vector_size__(64)))
__attribute__((aligned(__MIN_ALIGNMENT_64)));
typedef int8_t v64int8 __attribute__((__vector_size__(64)))
__attribute__((aligned(__MIN_ALIGNMENT_64)));
typedef char v64char __attribute__((__vector_size__(64)))
__attribute__((aligned(__MIN_ALIGNMENT_64)));
typedef uint32_t v16uint32 __attribute__((__vector_size__(64)))
__attribute__((aligned(__MIN_ALIGNMENT_64)));
typedef uint16_t v32uint16 __attribute__((__vector_size__(64)))
__attribute__((aligned(__MIN_ALIGNMENT_64)));
typedef uint8_t v64uint8 __attribute__((__vector_size__(64)))
__attribute__((aligned(__MIN_ALIGNMENT_64)));

typedef int32_t v8int32 __attribute__((__vector_size__(32)))
__attribute__((aligned(__MIN_ALIGNMENT_32)));
typedef int16_t v16int16 __attribute__((__vector_size__(32)))
__attribute__((aligned(__MIN_ALIGNMENT_32)));
typedef int8_t v32int8 __attribute__((__vector_size__(32)))
__attribute__((aligned(__MIN_ALIGNMENT_32)));
typedef uint32_t v8uint32 __attribute__((__vector_size__(32)))
__attribute__((aligned(__MIN_ALIGNMENT_32)));
typedef uint16_t v16uint16 __attribute__((__vector_size__(32)))
__attribute__((aligned(__MIN_ALIGNMENT_32)));
typedef uint8_t v32uint8 __attribute__((__vector_size__(32)))
__attribute__((aligned(__MIN_ALIGNMENT_32)));

typedef int32_t v4int32 __attribute__((__vector_size__(16)))
__attribute__((aligned(__MIN_ALIGNMENT_16)));
typedef int16_t v8int16 __attribute__((__vector_size__(16)))
__attribute__((aligned(__MIN_ALIGNMENT_16)));
typedef int8_t v16int8 __attribute__((__vector_size__(16)))
__attribute__((aligned(__MIN_ALIGNMENT_16)));
typedef uint32_t v4uint32 __attribute__((__vector_size__(16)))
__attribute__((aligned(__MIN_ALIGNMENT_16)));
typedef uint16_t v8uint16 __attribute__((__vector_size__(16)))
__attribute__((aligned(__MIN_ALIGNMENT_16)));
typedef uint8_t v16uint8 __attribute__((__vector_size__(16)))
__attribute__((aligned(__MIN_ALIGNMENT_16)));

#if __AIEARCH__ == 10
typedef __acc48 v8acc48 __attribute__((__vector_size__(48)));
typedef __acc48 v4acc80 __attribute__((__vector_size__(48)));
typedef __acc48 v16acc48 __attribute__((__vector_size__(96)));
typedef __acc48 v8acc80 __attribute__((__vector_size__(96)));
#endif //__AIEARCH__ == 10

/*64-bit type is handled as v2int32 */
typedef int32_t v2int32 __attribute__((__vector_size__(8)));

#if (__AIEARCH__ == 20) || (__AIEARCH__ == 21) || (__AIEARCH__ == 22) ||       \
    (__AIEARCH__ == 42) || (__AIEARCH__ == 40)
typedef int32_t addr_t;
/* bfloat16 type */
typedef __bf16 bfloat16;
/* 8-bit types */
typedef buint8_t v2uint4;
typedef bint8_t v2int4;
/* 16-bit types */
typedef uint8_t v2uint8 __attribute__((__vector_size__(2)));
typedef int8_t v2int8 __attribute__((__vector_size__(2)));
typedef buint8_t v4uint4 __attribute__((__vector_size__(2)));
typedef bint8_t v4int4 __attribute__((__vector_size__(2)));
/* 32-bit types */
typedef uint16_t v2uint16 __attribute__((__vector_size__(4)));
typedef int16_t v2int16 __attribute__((__vector_size__(4)));
typedef uint8_t v4uint8 __attribute__((__vector_size__(4)));
typedef int8_t v4int8 __attribute__((__vector_size__(4)));
typedef buint8_t v8uint4 __attribute__((__vector_size__(4)));
typedef bint8_t v8int4 __attribute__((__vector_size__(4)));
/* 64-bit types */
typedef uint32_t mask64 __attribute__((__vector_size__(8)));
typedef uint32_t v2uint32 __attribute__((__vector_size__(8)));
typedef int16_t v4int16 __attribute__((__vector_size__(8)));
typedef uint16_t v4uint16 __attribute__((__vector_size__(8)));
typedef uint8_t v8uint8 __attribute__((__vector_size__(8)));
typedef int8_t v8int8 __attribute__((__vector_size__(8)));
typedef char v8char __attribute__((__vector_size__(8)));
typedef buint8_t v16uint4 __attribute__((__vector_size__(8)));
typedef bint8_t v16int4 __attribute__((__vector_size__(8)));
/* vector types */
typedef buint8_t v32uint4 __attribute__((__vector_size__(16)));
typedef bint8_t v32int4 __attribute__((__vector_size__(16)));
typedef buint8_t v64uint4 __attribute__((__vector_size__(32)));
typedef bint8_t v64int4 __attribute__((__vector_size__(32)));
typedef buint8_t v128uint4 __attribute__((__vector_size__(64)));
typedef bint8_t v128int4 __attribute__((__vector_size__(64)));
typedef buint8_t v256uint4 __attribute__((__vector_size__(128)));
typedef bint8_t v256int4 __attribute__((__vector_size__(128)));
/* accumulator types in aiev2 */
typedef __acc32 acc32;
typedef __acc64 acc64;
typedef acc32 v8acc32 __attribute__((__vector_size__(32)))
__attribute__((aligned(__MIN_ALIGNMENT_32)));
typedef acc32 v16acc32 __attribute__((__vector_size__(64)))
__attribute__((aligned(__MIN_ALIGNMENT_64)));
typedef acc32 v32acc32 __attribute__((__vector_size__(128)))
__attribute__((aligned(__MIN_ALIGNMENT_128)));
typedef acc64 v4acc64 __attribute__((__vector_size__(32)))
__attribute__((aligned(__MIN_ALIGNMENT_32)));
typedef acc64 v8acc64 __attribute__((__vector_size__(64)))
__attribute__((aligned(__MIN_ALIGNMENT_64)));
typedef acc64 v16acc64 __attribute__((__vector_size__(128)))
__attribute__((aligned(__MIN_ALIGNMENT_128)));
/* accumulator float types in aiev2 */
typedef __accfloat accfloat;
typedef accfloat v8accfloat __attribute__((__vector_size__(32)))
__attribute__((aligned(__MIN_ALIGNMENT_32)));
typedef accfloat v16accfloat __attribute__((__vector_size__(64)))
__attribute__((aligned(__MIN_ALIGNMENT_64)));
typedef accfloat v32accfloat __attribute__((__vector_size__(128)))
__attribute__((aligned(__MIN_ALIGNMENT_128)));
/* vector bfloat16 types in aiev2 */
typedef __bf16 v2bfloat16 __attribute__((__vector_size__(4)));
typedef __bf16 v4bfloat16 __attribute__((__vector_size__(8)));
typedef __bf16 v8bfloat16 __attribute__((__vector_size__(16)));
typedef __bf16 v16bfloat16 __attribute__((__vector_size__(32)))
__attribute__((aligned(__MIN_ALIGNMENT_32)));
typedef __bf16 v32bfloat16 __attribute__((__vector_size__(64)))
__attribute__((aligned(__MIN_ALIGNMENT_64)));
typedef __bf16 v64bfloat16 __attribute__((__vector_size__(128)))
__attribute__((aligned(__MIN_ALIGNMENT_128)));
/*Sparse vector types*/
typedef unsigned _BitInt(128) sparsity_t __attribute__((aligned(16)));
/* sparse vector types in aiev2*/
struct v256int4_sparse {
  v128int4 data;
  sparsity_t mask;
} __attribute__((packed)) __attribute__((aligned(16)))
__attribute__((return_in_regs)) __attribute__((is_sparse));
struct v128int8_sparse {
  v64int8 data;
  sparsity_t mask;
} __attribute__((packed)) __attribute__((aligned(16)))
__attribute__((return_in_regs)) __attribute__((is_sparse));
struct v64int16_sparse {
  v32int16 data;
  sparsity_t mask;
} __attribute__((packed)) __attribute__((aligned(16)))
__attribute__((return_in_regs)) __attribute__((is_sparse));
struct v256uint4_sparse {
  v128uint4 data;
  sparsity_t mask;
} __attribute__((packed)) __attribute__((aligned(16)))
__attribute__((return_in_regs)) __attribute__((is_sparse));
struct v128uint8_sparse {
  v64uint8 data;
  sparsity_t mask;
} __attribute__((packed)) __attribute__((aligned(16)))
__attribute__((return_in_regs)) __attribute__((is_sparse));
struct v64uint16_sparse {
  v32uint16 data;
  sparsity_t mask;
} __attribute__((packed)) __attribute__((aligned(16)))
__attribute__((return_in_regs)) __attribute__((is_sparse));
struct v64bfloat16_sparse {
  v32bfloat16 data;
  sparsity_t mask;
} __attribute__((packed)) __attribute__((aligned(16)))
__attribute__((return_in_regs)) __attribute__((is_sparse));

/*
Compressed vector types are defined as a struct of an integer.
The integer in the struct does not represent anything and is never used.
These types are used to overload the compressed load intrinsics and
represent pointers to the memory location where the compressed vector is
to be loaded from (e.g. v64int4_compress *& is used instead of
v64int4_compress).
*/
/*Compressed 256-bit integer vector types*/
struct v64int4_compress {
  int x;
};
struct v32int8_compress {
  int x;
};
struct v16int16_compress {
  int x;
};
struct v64uint4_compress {
  int x;
};
struct v32uint8_compress {
  int x;
};
struct v16uint16_compress {
  int x;
};
struct v8int32_compress {
  int x;
};
struct v8uint32_compress {
  int x;
};

/*Compressed 512-bit integer vector types*/
struct v128int4_compress {
  int x;
};
struct v64int8_compress {
  int x;
};
struct v32int16_compress {
  int x;
};
struct v128uint4_compress {
  int x;
};
struct v64uint8_compress {
  int x;
};
struct v32uint16_compress {
  int x;
};
struct v16int32_compress {
  int x;
};
struct v16uint32_compress {
  int x;
};

/*Compressed floating-point vector types*/
struct v16bfloat16_compress {
  int x;
};
struct v32bfloat16_compress {
  int x;
};
/*Compressed sparse vector types*/
struct v256int4_sparse_compress {
  int x;
};
struct v128int8_sparse_compress {
  int x;
};
struct v64int16_sparse_compress {
  int x;
};
struct v256uint4_sparse_compress {
  int x;
};
struct v128uint8_sparse_compress {
  int x;
};
struct v64uint16_sparse_compress {
  int x;
};
struct v64bfloat16_sparse_compress {
  int x;
};

#endif //(__AIEARCH__ == 20) || (__AIEARCH__ == 21) || (__AIEARCH__ == 22) ||
       //(__AIEARCH__ == 42) || (__AIEARCH__ == 40)

#if (__AIEARCH__ == 21) || (__AIEARCH__ == 22) || (__AIEARCH__ == 42) ||       \
    (__AIEARCH__ == 40)
typedef float v2float __attribute__((__vector_size__(8)));
typedef acc32 v64acc32 __attribute__((__vector_size__(256)))
__attribute__((aligned(__MIN_ALIGNMENT_256)));
typedef acc64 v32acc64 __attribute__((__vector_size__(256)))
__attribute__((aligned(__MIN_ALIGNMENT_256)));
typedef accfloat v64accfloat __attribute__((__vector_size__(256)))
__attribute__((aligned(__MIN_ALIGNMENT_256)));
typedef int32_t v64int32 __attribute__((__vector_size__(256)))
__attribute__((aligned(__MIN_ALIGNMENT_256)));

/*
Unaligned vector types are defined as a struct with one unused int member.
This gives the struct a 4-byte size for correct word-sized offset
computations.
These types are used to overload the unaligned load intrinsics and
represent pointers to the memory location where the unaligned vector is
to be loaded from (e.g. v512uint4_sparse_unaligned *& is used instead of
v512uint4_sparse_unaligned).
*/
struct v512uint4_sparse_unaligned { int _d; };
struct v256uint4_sparse_unaligned { int _d; };
struct v256uint8_sparse_unaligned { int _d; };
struct v128uint8_sparse_unaligned { int _d; };
struct v128uint16_sparse_unaligned { int _d; };
struct v64uint16_sparse_unaligned { int _d; };
struct v512int4_sparse_unaligned { int _d; };
struct v256int4_sparse_unaligned { int _d; };
struct v256int8_sparse_unaligned { int _d; };
struct v128int8_sparse_unaligned { int _d; };
struct v128int16_sparse_unaligned { int _d; };
struct v64int16_sparse_unaligned { int _d; };

#endif // (__AIEARCH__ == 21) || (__AIEARCH__ == 22) || (__AIEARCH__ == 42) ||
       // (__AIEARCH__ == 40)

#if (__AIEARCH__ == 21) || (__AIEARCH__ == 22)

typedef v32int32 sparse_fifo_t;
struct fifo_state_t {
  sparse_fifo_t fifo;
  int pos;
  v16int32 extra;
} __attribute__((return_in_regs));

struct v256bfp16ebs16_sparse_unaligned { int _d; };
struct v256bfp16ebs8_sparse_unaligned { int _d; };
struct v128bfp16ebs16_sparse_unaligned { int _d; };
struct v128bfp16ebs8_sparse_unaligned { int _d; };
struct v128bfp16ebs16_unaligned { int _d; };
struct v128bfp16ebs8_unaligned { int _d; };
struct v64bfp16ebs16_unaligned { int _d; };
struct v64bfp16ebs8_unaligned { int _d; };
struct v64mx9_unaligned { int _d; };
struct v128mx6_unaligned { int _d; };
struct v64mx6_unaligned { int _d; };
struct v128mx4_unaligned { int _d; };
struct v64mx4_unaligned { int _d; };
struct v256mx6_unaligned { int _d; };
struct v256mx4_unaligned { int _d; };

#endif // (__AIEARCH__ == 21) || (__AIEARCH__ == 22)

#if (__AIEARCH__ == 21)
/* Block floating-point(bpf16) */
// v64bfp16ebs16: The data is four blocks in bfp16ebs16 format and is written to
// an EX register. The mantissas of the four blocks are written to the X part of
// the register. The exponents are written to the E part of the register. As the
// size of the E register (64 bits) is twice of the size of the exponents (32
// bits), the exponent for each block is stored twice in the E register:
// exp0::exp0::exp1::exp1::exp2::exp2::exp3::exp3
struct v64bfp16ebs16 {
  v64int8 mantissa;
  v8int8 exponent;
} __attribute__((packed)) __attribute__((return_in_regs))
__attribute__((aligned(8)));
struct v64bfp16ebs8 {
  v64int8 mantissa;
  v8int8 exponent;
} __attribute__((packed)) __attribute__((return_in_regs))
__attribute__((aligned(8)));
struct v128bfp16ebs16 {
  v64int8 mantissaX0;
  v64int8 mantissaX1;
  v8int8 exponentE0;
  v8int8 exponentE1;
} __attribute__((packed)) __attribute__((return_in_regs))
__attribute__((aligned(8)));
struct v128bfp16ebs8 {
  v64int8 mantissaX0;
  v64int8 mantissaX1;
  v8int8 exponentE0;
  v8int8 exponentE1;
} __attribute__((packed)) __attribute__((return_in_regs))
__attribute__((aligned(8)));

#endif // __AIEARCH__ == 21

// Bidirectional casts for struct-wrapped vector types.
#ifdef __cplusplus
#define _AIE_VEC_STRUCT_CONV(STRUCT_NAME, DATA_T)                              \
  template <typename _T> explicit constexpr operator _T() const {              \
    return __builtin_bit_cast(_T, data);                                       \
  }                                                                            \
  constexpr STRUCT_NAME(DATA_T v) : data(v) {}                                 \
  STRUCT_NAME() = default;
#else
#define _AIE_VEC_STRUCT_CONV(STRUCT_NAME, DATA_T)
#endif

#if (__AIEARCH__ == 40) || (__AIEARCH__ == 42)
/* Accumulator Matrix Types */
typedef acc32 m32x64acc32_t __attribute__((__vector_size__(8192)))
__attribute__((aligned(__MIN_ALIGNMENT_256)));
#ifdef __cplusplus
class m32x64acc32 {
  m32x64acc32_t data;

  // Proxy class for element access
  class v64acc32ref_t {
    m32x64acc32_t &ref;
    uint5_t idx;

  public:
    v64acc32ref_t(m32x64acc32_t &r, uint5_t i) : ref(r), idx(i) {}
    operator v64acc32() const {
      return __builtin_aie4_m32x64acc32_v64acc32_ext(ref, idx);
    }
    v64acc32ref_t &operator=(v64acc32 v) {
      ref = __builtin_aie4_m32x64acc32_v64acc32_upd(ref, v, idx);
      return *this;
    }
    v64acc32ref_t &operator=(const v64acc32ref_t &r) {
      return *this = static_cast<v64acc32>(r);
    }
  };

public:
  m32x64acc32() = default;
  m32x64acc32(m32x64acc32_t d) noexcept : data(d) {}
  operator m32x64acc32_t() const noexcept { return data; }

  // Element access operator
  v64acc32ref_t operator[](uint5_t idx) noexcept { return {data, idx}; }
  const v64acc32ref_t operator[](uint5_t idx) const noexcept {
    return {const_cast<m32x64acc32_t &>(data), idx};
  }
};
#else
typedef m32x64acc32_t m32x64acc32;
#endif
typedef accfloat m32x64accfloat_t __attribute__((__vector_size__(8192)))
__attribute__((aligned(__MIN_ALIGNMENT_256)));
#ifdef __cplusplus
class m32x64accfloat {
  m32x64accfloat_t data;

  // Proxy class for element access
  class v64accfloatref_t {
    m32x64accfloat_t &ref;
    uint5_t idx;

  public:
    v64accfloatref_t(m32x64accfloat_t &r, uint5_t i) : ref(r), idx(i) {}
    operator v64accfloat() const {
      return __builtin_aie4_m32x64acc32_v64acc32_ext(ref, idx);
    }
    v64accfloatref_t &operator=(v64accfloat v) {
      ref = __builtin_aie4_m32x64acc32_v64acc32_upd(ref, v, idx);
      return *this;
    }
    v64accfloatref_t &operator=(const v64accfloatref_t &r) {
      return *this = static_cast<v64accfloat>(r);
    }
  };

public:
  m32x64accfloat() = default;
  m32x64accfloat(m32x64accfloat_t d) noexcept : data(d) {}
  operator m32x64accfloat_t() const noexcept { return data; }

  // Element access operator
  v64accfloatref_t operator[](uint5_t idx) noexcept { return {data, idx}; }
  const v64accfloatref_t operator[](uint5_t idx) const noexcept {
    return {const_cast<m32x64accfloat_t &>(data), idx};
  }
};
#else
typedef m32x64accfloat_t m32x64accfloat;
#endif

typedef int64_t v4int64 __attribute__((__vector_size__(32)))
__attribute__((aligned(__MIN_ALIGNMENT_32)));
typedef uint64_t v4uint64 __attribute__((__vector_size__(32)))
__attribute__((aligned(__MIN_ALIGNMENT_32)));
typedef int64_t v8int64 __attribute__((__vector_size__(64)))
__attribute__((aligned(__MIN_ALIGNMENT_64)));
typedef uint64_t v8uint64 __attribute__((__vector_size__(64)))
__attribute__((aligned(__MIN_ALIGNMENT_64)));
typedef int64_t v16int64 __attribute__((__vector_size__(128)))
__attribute__((aligned(__MIN_ALIGNMENT_128)));
typedef uint64_t v16uint64 __attribute__((__vector_size__(128)))
__attribute__((aligned(__MIN_ALIGNMENT_128)));

typedef v64int32 sparse_fifo_t;
struct fifo_state_t {
  sparse_fifo_t fifo;
  int pos;
  v32int32 extra;
  uint6_t words;
} __attribute__((return_in_regs));

typedef uint32_t mask512 __attribute__((__vector_size__(64)));

struct v64int2 {
  v16int8 data;
  _AIE_VEC_STRUCT_CONV(v64int2, v16int8)
} __attribute__((return_in_regs));
struct v64uint2 {
  v16uint8 data;
  _AIE_VEC_STRUCT_CONV(v64uint2, v16uint8)
} __attribute__((return_in_regs));
struct v128int2 {
  v32int8 data;
  _AIE_VEC_STRUCT_CONV(v128int2, v32int8)
} __attribute__((return_in_regs));
struct v128uint2 {
  v32uint8 data;
  _AIE_VEC_STRUCT_CONV(v128uint2, v32uint8)
} __attribute__((return_in_regs));
struct v256int2 {
  v64int8 data;
  _AIE_VEC_STRUCT_CONV(v256int2, v64int8)
} __attribute__((return_in_regs));
struct v256uint2 {
  v64uint8 data;
  _AIE_VEC_STRUCT_CONV(v256uint2, v64uint8)
} __attribute__((return_in_regs));
struct v512int2 {
  v128int8 data;
  _AIE_VEC_STRUCT_CONV(v512int2, v128int8)
} __attribute__((return_in_regs));
struct v512uint2 {
  v128uint8 data;
  _AIE_VEC_STRUCT_CONV(v512uint2, v128uint8)
} __attribute__((return_in_regs));

struct v128int1 {
  v16int8 data;
  _AIE_VEC_STRUCT_CONV(v128int1, v16int8)
} __attribute__((return_in_regs));
struct v128uint1 {
  v16uint8 data;
  _AIE_VEC_STRUCT_CONV(v128uint1, v16uint8)
} __attribute__((return_in_regs));
struct v256int1 {
  v32int8 data;
  _AIE_VEC_STRUCT_CONV(v256int1, v32int8)
} __attribute__((return_in_regs));
struct v256uint1 {
  v32uint8 data;
  _AIE_VEC_STRUCT_CONV(v256uint1, v32uint8)
} __attribute__((return_in_regs));
struct v512int1 {
  v64int8 data;
  _AIE_VEC_STRUCT_CONV(v512int1, v64int8)
} __attribute__((return_in_regs));
struct v512uint1 {
  v64uint8 data;
  _AIE_VEC_STRUCT_CONV(v512uint1, v64uint8)
} __attribute__((return_in_regs));
struct v1024int1 {
  v128int8 data;
  _AIE_VEC_STRUCT_CONV(v1024int1, v128int8)
} __attribute__((return_in_regs));
struct v1024uint1 {
  v128uint8 data;
  _AIE_VEC_STRUCT_CONV(v1024uint1, v128uint8)
} __attribute__((return_in_regs));

struct v128int4_unaligned { int _d; };
struct v128uint4_unaligned { int _d; };
struct v64int8_unaligned { int _d; };
struct v64uint8_unaligned { int _d; };
struct v32int16_unaligned { int _d; };
struct v32uint16_unaligned { int _d; };
struct v16int32_unaligned { int _d; };
struct v16uint32_unaligned { int _d; };
struct v64float8_unaligned { int _d; };
struct v32bfloat16_unaligned { int _d; };
struct v512int1_unaligned { int _d; };
struct v512uint1_unaligned { int _d; };
struct v256int2_unaligned { int _d; };
struct v256uint2_unaligned { int _d; };
struct v256int4_unaligned { int _d; };
struct v256uint4_unaligned { int _d; };
struct v128int8_unaligned { int _d; };
struct v128uint8_unaligned { int _d; };
struct v64int16_unaligned { int _d; };
struct v64uint16_unaligned { int _d; };
struct v32int32_unaligned { int _d; };
struct v32uint32_unaligned { int _d; };
struct v128float8_unaligned { int _d; };
struct v64bfloat16_unaligned { int _d; };

#endif // (__AIEARCH__ == 40) || (__AIEARCH__ == 42)

#if (__AIEARCH__ == 22) || (__AIEARCH__ == 40) || (__AIEARCH__ == 42)

/* fp8 type */
typedef struct float8 {
  unsigned _BitInt(8) data;

#if defined(__cplusplus) && (__AIEARCH__ == 40 || __AIEARCH__ == 42)
  constexpr float8() : data(0) {}
  constexpr float8(uint8_t bits) : data(bits) {}
  constexpr inline float8(float f);
  inline operator float() const;
#endif
} fp8;

/* Vector data types using 8-bit floating point (fp8) */
struct v2float8 {
  v2int8 data;
  _AIE_VEC_STRUCT_CONV(v2float8, v2int8)
} __attribute__((return_in_regs));

struct v4float8 {
  int32_t data;
} __attribute__((return_in_regs));

struct v8float8 {
  v8int8 data;
  _AIE_VEC_STRUCT_CONV(v8float8, v8int8)
} __attribute__((return_in_regs));

struct v16float8 {
  v16int8 data;
  _AIE_VEC_STRUCT_CONV(v16float8, v16int8)
} __attribute__((return_in_regs));

struct v32float8 {
  v32int8 data;
  _AIE_VEC_STRUCT_CONV(v32float8, v32int8)
} __attribute__((return_in_regs));

struct v64float8 {
  v64int8 data;
  _AIE_VEC_STRUCT_CONV(v64float8, v64int8)
} __attribute__((return_in_regs));

struct v128float8 {
  v128int8 data;
  _AIE_VEC_STRUCT_CONV(v128float8, v128int8)
} __attribute__((return_in_regs));

struct v256float8 {
  v64acc32 data;
  _AIE_VEC_STRUCT_CONV(v256float8, v64acc32)
} __attribute__((return_in_regs));

/*  fp16 type */
typedef _Float16 float16;

/* Vector data types using 16-bit floating point (fp16) */
typedef float16 v2float16 __attribute__((__vector_size__(4)));
typedef float16 v4float16 __attribute__((__vector_size__(8)));
typedef float16 v8float16 __attribute__((__vector_size__(16)));
typedef float16 v16float16 __attribute__((__vector_size__(32)))
__attribute__((aligned(__MIN_ALIGNMENT_32)));
typedef float16 v32float16 __attribute__((__vector_size__(64)))
__attribute__((aligned(__MIN_ALIGNMENT_64)));
typedef float16 v64float16 __attribute__((__vector_size__(128)))
__attribute__((aligned(__MIN_ALIGNMENT_128)));
typedef float16 v128float16 __attribute__((__vector_size__(256)))
__attribute__((aligned(__MIN_ALIGNMENT_256)));

#endif // (__AIEARCH__ == 22) || (__AIEARCH__ == 40) || (__AIEARCH__ == 42)

#if __AIEARCH__ == 22

typedef float16 fp16;

/* bf8 type */
typedef struct bfloat8 {
  unsigned _BitInt(8) data;
} bf8;

/* Vector data types using 8-bit brain floating point (bfp8) */
struct v2bfloat8 {
  v2int8 data;
  _AIE_VEC_STRUCT_CONV(v2bfloat8, v2int8)
} __attribute__((return_in_regs));

struct v4bfloat8 {
  int32_t data;
} __attribute__((return_in_regs));

struct v8bfloat8 {
  v8int8 data;
  _AIE_VEC_STRUCT_CONV(v8bfloat8, v8int8)
} __attribute__((return_in_regs));

struct v16bfloat8 {
  v16int8 data;
  _AIE_VEC_STRUCT_CONV(v16bfloat8, v16int8)
} __attribute__((return_in_regs));

struct v32bfloat8 {
  v32int8 data;
  _AIE_VEC_STRUCT_CONV(v32bfloat8, v32int8)
} __attribute__((return_in_regs));

struct v64bfloat8 {
  v64int8 data;
  _AIE_VEC_STRUCT_CONV(v64bfloat8, v64int8)
} __attribute__((return_in_regs));

struct v128bfloat8 {
  v128int8 data;
  _AIE_VEC_STRUCT_CONV(v128bfloat8, v128int8)
} __attribute__((return_in_regs));

struct v256bfloat8 {
  v64acc32 data;
  _AIE_VEC_STRUCT_CONV(v256bfloat8, v64acc32)
} __attribute__((return_in_regs));

/*
Block floating point(BFP)

In addition to new bfp11 and bfp13 types, there are other basic difference
for block floating point types in aie2ps. No more ebs8(exponent block
sharing), only ebs16 is supported In addition to the mantissas and exponents,
every two mantissas share a sub-tile shift bit, which will be used to
decrease the shared exponent by one for the pair of mantissas. New G register
is introduced.
*/

/*
BFP16(aka mx9)
v64mx9:
4 blocks of 16 8-bit mantissas, 1 8-bitshared exponent along with 64-bit
sub-tile shift bits.

* 4 X 16  X 8 --> X
* 4 X  1  X 8 --> E(64-bit, replicate 32-bits)
* 64(with zero padding) --> G
*/

// 320 bit
struct v32mx9 {
  v8int32 mantissa;
  int32_t tileShift;
  int32_t exponent;
} __attribute__((packed)) __attribute__((return_in_regs))
__attribute__((aligned(8)));

// 640 bit
struct v64mx9 {
  v16int32 mantissa;
  v2int32 tileShift;
  v2int32 exponent;
} __attribute__((packed)) __attribute__((return_in_regs))
__attribute__((aligned(8)));

// 1280 bit
struct v128mx9 {
  v16int32 mantissaX0;
  v16int32 mantissaX1;
  v2int32 tileShiftG0;
  v2int32 tileShiftG1;
  v2int32 exponentE0;
  v2int32 exponentE1;
} __attribute__((packed)) __attribute__((return_in_regs))
__attribute__((aligned(8)));

// 2560 bit
struct v256mx9 {
  struct v128mx9 l, h;
} __attribute__((packed)) __attribute__((return_in_regs))
__attribute__((aligned(8)));

/*
BFP13(aka mx6)
v128mx6:
8 blocks of 16 4-bit mantissas(LSB), 16 1-bit mantissa(sign bit, MSB), 1
8-bit shared exponent along with 64-bit sub-tile shift bits.

* 8 X 16 X 4 --> X
* 8 X 16 X 1 --> F
* 8 X  1 X 8 --> E
* 64-bit     --> G
*/

// 384 bit
struct v64mx6 {
  v8int32 mantissa;
  v2int32 sign;
  int32 tileShift;
  int32 exponent;
} __attribute__((packed)) __attribute__((return_in_regs))
__attribute__((aligned(8)));

// 768 bit
struct v128mx6 {
  v8int32 mantissaX0;
  v8int32 mantissaX1;
  v2int32 signF0;
  v2int32 signF1;
  int32 tileShiftG0;
  int32 tileShiftG1;
  int32 exponentE0;
  int32 exponentE1;
} __attribute__((packed)) __attribute__((return_in_regs))
__attribute__((aligned(8)));

// 1536 bit
struct v256mx6 {
  v8int32 mantissaX0;
  v8int32 mantissaX1;
  v8int32 mantissaX2;
  v8int32 mantissaX3;
  v2int32 signF0;
  v2int32 signF1;
  v2int32 signF2;
  v2int32 signF3;
  int32 tileShiftG0;
  int32 tileShiftG1;
  int32 tileShiftG2;
  int32 tileShiftG3;
  int32 exponentE0;
  int32 exponentE1;
  int32 exponentE2;
  int32 exponentE3;
} __attribute__((packed)) __attribute__((return_in_regs))
__attribute__((aligned(8)));

/*
BFP11(aka mx4)
bfp11 is emulated using bfp13.  bfp11 has 3 mantissa bits, so zeroing the 2
msb bits of bfp13 to make it bfp11.
*/

// 384 bit
struct v64mx4 {
  v8int32 mantissa;
  v2int32 sign;
  int32 tileShift;
  int32 exponent;
} __attribute__((packed)) __attribute__((return_in_regs))
__attribute__((aligned(8)));

// 768 bit
struct v128mx4 {
  v8int32 mantissaX0;
  v8int32 mantissaX1;
  v2int32 signF0;
  v2int32 signF1;
  int32 tileShiftG0;
  int32 tileShiftG1;
  int32 exponentE0;
  int32 exponentE1;
} __attribute__((packed)) __attribute__((return_in_regs))
__attribute__((aligned(8)));

// 1536 bit
struct v256mx4 {
  v8int32 mantissaX0;
  v8int32 mantissaX1;
  v8int32 mantissaX2;
  v8int32 mantissaX3;
  v2int32 signF0;
  v2int32 signF1;
  v2int32 signF2;
  v2int32 signF3;
  int32 tileShiftG0;
  int32 tileShiftG1;
  int32 tileShiftG2;
  int32 tileShiftG3;
  int32 exponentE0;
  int32 exponentE1;
  int32 exponentE2;
  int32 exponentE3;
} __attribute__((packed)) __attribute__((return_in_regs))
__attribute__((aligned(8)));

typedef struct v32mx9 v32bfp16p;
typedef struct v64mx9 v64bfp16p;
typedef struct v128mx9 v128bfp16p;
typedef struct v256mx9 v256bfp16p;
typedef struct v64mx6 v64bfp13p;
typedef struct v128mx6 v128bfp13p;
typedef struct v256mx6 v256bfp13p;
typedef struct v64mx4 v64bfp11p;
typedef struct v128mx4 v128bfp11p;
typedef struct v256mx4 v256bfp11p;

#endif //__AIEARCH__ == 22

#if __AIEARCH__ == 40

/*
MX6
v128mx6:
8 blocks of 16 4-bit mantissas(LSB), 16 1-bit mantissa(sign bit, MSB), 1
8-bit shared exponent along with 64-bit sub-tile shift bits.
* 8 X 16 X 4 --> X
* 8 X 16 X 1 --> XS
* 8 X  1 X 8 --> XEG
* 64-bit     --> XP
*/

// 192 bit
struct v32mx6 {
  v4int32 mantissaX;
  int32 signXS;
  int16_t tileShiftXP;
  int16_t exponentXEG;
} __attribute__((packed)) __attribute__((return_in_regs));

// 384 bit
struct v64mx6 {
  v8int32 mantissaX;
  v2int32 signXS;
  int32 tileShiftXP;
  int32 exponentXEG;
} __attribute__((packed)) __attribute__((return_in_regs));

// 768 bit
struct v128mx6 {
  v8int32 mantissaX0;
  v2int32 signXS0;
  int32 tileShiftXP0;
  int32 exponentXEG0;
  v8int32 mantissaX1;
  v2int32 signXS1;
  int32 tileShiftXP1;
  int32 exponentXEG1;
} __attribute__((packed)) __attribute__((return_in_regs));

// 1536 bit
struct v256mx6 {
  v8int32 mantissaX0;
  v2int32 signXS0;
  int32 tileShiftXP0;
  int32 exponentXEG0;
  v8int32 mantissaX1;
  v2int32 signXS1;
  int32 tileShiftXP1;
  int32 exponentXEG1;
  v8int32 mantissaX2;
  v2int32 signXS2;
  int32 tileShiftXP2;
  int32 exponentXEG2;
  v8int32 mantissaX3;
  v2int32 signXS3;
  int32 tileShiftXP3;
  int32 exponentXEG3;
} __attribute__((packed)) __attribute__((return_in_regs));

/*
mx6b
v128mx6b:
4 blocks of 32 4-bit mantissas(LSB), 32 1-bit mantissa(sign bit, MSB),
2 identical 8-bit shared exponent along with 64-bit sub-tile shift bits.

* 4 X 32 X 4 --> X
* 4 X 32 X 1 --> XS
* 4 X  2 X 8 --> XEG
* 4 X  2 X 8 --> XP
*/

// 192 bit
struct v32mx6b {
  v4int32 mantissaX;
  int32 signXS;
  int16_t tileShiftXP;
  int16_t exponentXEG;
} __attribute__((packed)) __attribute__((return_in_regs));

// 384 bit
struct v64mx6b {
  v8int32 mantissaX;
  v2int32 signXS;
  int32 tileShiftXP;
  int32 exponentXEG;
} __attribute__((packed)) __attribute__((return_in_regs));

// 768 bit
struct v128mx6b {
  v8int32 mantissaX0;
  v2int32 signXS0;
  int32 tileShiftXP0;
  int32 exponentXEG0;
  v8int32 mantissaX1;
  v2int32 signXS1;
  int32 tileShiftXP1;
  int32 exponentXEG1;
} __attribute__((packed)) __attribute__((return_in_regs));

// 1536 bit
struct v256mx6b {
  v8int32 mantissaX0;
  v2int32 signXS0;
  int32 tileShiftXP0;
  int32 exponentXEG0;
  v8int32 mantissaX1;
  v2int32 signXS1;
  int32 tileShiftXP1;
  int32 exponentXEG1;
  v8int32 mantissaX2;
  v2int32 signXS2;
  int32 tileShiftXP2;
  int32 exponentXEG2;
  v8int32 mantissaX3;
  v2int32 signXS3;
  int32 tileShiftXP3;
  int32 exponentXEG3;
} __attribute__((packed)) __attribute__((return_in_regs));

struct v32mx6_unaligned { int _d; };
struct v32mx6b_unaligned { int _d; };
struct v64mx6_unaligned { int _d; };
struct v64mx6b_unaligned { int _d; };
struct v128mx6_unaligned {
  int _d;
};
struct v128mx6b_unaligned {
  int _d;
};
struct v256mx6_unaligned { int _d; };
struct v256mx6b_unaligned { int _d; };

typedef struct v256mx6 v256mx6_z;
typedef struct v256mx6b v256mx6b_z;
typedef struct v256mx6_unaligned v256mx6_z_unaligned;
typedef struct v256mx6b_unaligned v256mx6b_z_unaligned;

#endif // __AIEARCH__ == 40

#if __AIEARCH__ == 42

/* fp6 type */
typedef struct float6 {
  unsigned _BitInt(8) data;
} fp6;

/* Vector data types using 6-bit floating point (fp6) */
struct v2float6 {
  v2int8 data;
} __attribute__((return_in_regs));

struct v4float6 {
  int32_t data;
} __attribute__((return_in_regs));

struct v8float6 {
  v8int8 data;
} __attribute__((return_in_regs));

struct v16float6 {
  v16int8 data;
} __attribute__((return_in_regs));

struct v32float6 {
  v32int8 data;
} __attribute__((return_in_regs));

struct v64float6 {
  v64int8 data;
} __attribute__((return_in_regs));

struct v128float6 {
  v128int8 data;
} __attribute__((return_in_regs));

struct v256float6 {
  v64acc32 data;
} __attribute__((return_in_regs));

/* fp4 type */
typedef struct float4 {
  unsigned _BitInt(4) data;
} fp4;

/* Vector data types using 4-bit floating point (fp4) */
struct v2float4 {
  v2int4 data;
} __attribute__((return_in_regs));

struct v4float4 {
  v4int4 data;
} __attribute__((return_in_regs));

struct v8float4 {
  v8int4 data;
} __attribute__((return_in_regs));

struct v16float4 {
  v16int4 data;
} __attribute__((return_in_regs));

struct v32float4 {
  v32int4 data;
} __attribute__((return_in_regs));

struct v64float4 {
  v64int4 data;
} __attribute__((return_in_regs));

struct v128float4 {
#ifdef __cplusplus
  explicit operator v128uint4() const { return {data}; }
#endif
  v128int4 data;
} __attribute__((return_in_regs));

struct v256float4 {
#ifdef __cplusplus
  explicit operator v256uint4() const { return {data}; }
#endif
  v256int4 data;
} __attribute__((return_in_regs));

struct v512float4 {
  v64acc32 data;
} __attribute__((return_in_regs));

/*
mxint8
v64mxint8_ebs8:
8 blocks of 8 8-bit magnitudes, 8-bit shared scale (exponent). 8-bit magnitude
contain is one sign bit, one integer bit, and six fractional bits.

All mxint8_ebs32, mxint8_ebs16, and mxint8_ebs8 are stored in the same format.
The exponents for ebs32 and ebs16 are replicated four times and two times,
respectively.

* 8 X 8 X 8 --> X
* 8 X 1 X 8 --> XEG
*/

/* mxint8_ebs8 */
// 288 bit
struct v32mxint8_ebs8 {
  _BitInt(288) data;
} __attribute__((return_in_regs));

// 576 bit
struct v64mxint8_ebs8 {
  struct v32mxint8_ebs8 l;
  _BitInt(224) : 224;
  struct v32mxint8_ebs8 h;
} __attribute__((return_in_regs));

// 1152 bit
struct v128mxint8_ebs8 {
  struct v64mxint8_ebs8 l;
  _BitInt(224) : 224;
  struct v64mxint8_ebs8 h;
} __attribute__((return_in_regs));

/* mxint8_ebs16 */
// 288 bit
struct v32mxint8_ebs16 {
  _BitInt(288) data;
} __attribute__((return_in_regs));

// 576 bit
struct v64mxint8_ebs16 {
  struct v32mxint8_ebs16 l;
  _BitInt(224) : 224;
  struct v32mxint8_ebs16 h;
} __attribute__((return_in_regs));

// 1152 bit
struct v128mxint8_ebs16 {
  struct v64mxint8_ebs16 l;
  _BitInt(224) : 224;
  struct v64mxint8_ebs16 h;
} __attribute__((return_in_regs));

/* mxint8_ebs32 */
// 288 bit
struct v32mxint8_ebs32 {
  _BitInt(288) data;
} __attribute__((return_in_regs));

// 576 bit
struct v64mxint8_ebs32 {
  struct v32mxint8_ebs32 l;
  _BitInt(224) : 224;
  struct v32mxint8_ebs32 h;
} __attribute__((return_in_regs));

// 1152 bit
struct v128mxint8_ebs32 {
  struct v64mxint8_ebs32 l;
  _BitInt(224) : 224;
  struct v64mxint8_ebs32 h;
} __attribute__((return_in_regs));

/*
mxfp8
v64mxfp8:
2 blocks of 32 8-bit magnitudes, 8-bit shared scale (exponent). 8-bit magnitude
contain E4M3 or E5M2 (and 1-bit sign). ExMy: Notation for a scalar format with
one sign bit, x exponent bits, and y mantissa bits.

* 2 X 32 X 8 --> X
* 2 X  1 X 8 --> XEG
*/

// 264 bit
struct v32mxfp8 {
  _BitInt(264) data;
} __attribute__((aie_exact_bitint_layout, return_in_regs));

// 528 bit
struct v64mxfp8 {
  struct v32mxfp8 l;
  _BitInt(248) : 248;
  struct v32mxfp8 h;
} __attribute__((aie_exact_bitint_layout, return_in_regs));

// 1056 bit
struct v128mxfp8 {
  struct v64mxfp8 l;
  _BitInt(248) : 248;
  struct v64mxfp8 h;
} __attribute__((aie_exact_bitint_layout, return_in_regs));

/* mxfp6
Both mxfp6 and mxfp4 are emulated using mxfp8 */
// 264 bit
struct v32mxfp6 {
  _BitInt(264) data;
} __attribute__((aie_exact_bitint_layout, return_in_regs));

// 528 bit
struct v64mxfp6 {
  struct v32mxfp6 l;
  _BitInt(248) : 248;
  struct v32mxfp6 h;
} __attribute__((aie_exact_bitint_layout, return_in_regs));

// 1056 bit
struct v128mxfp6 {
  struct v64mxfp6 l;
  _BitInt(248) : 248;
  struct v64mxfp6 h;
} __attribute__((aie_exact_bitint_layout, return_in_regs));

/* mxfp4 */
// 264 bit
struct v32mxfp4 {
  _BitInt(264) data;
} __attribute__((aie_exact_bitint_layout, return_in_regs));

// 528 bit
struct v64mxfp4 {
  struct v32mxfp4 l;
  _BitInt(248) : 248;
  struct v32mxfp4 h;
} __attribute__((aie_exact_bitint_layout, return_in_regs));

// 1056 bit
struct v128mxfp4 {
  struct v64mxfp4 l;
  _BitInt(248) : 248;
  struct v64mxfp4 h;
} __attribute__((aie_exact_bitint_layout, return_in_regs));

typedef struct v32mxint8_ebs8 v32bfp16;
typedef struct v32mxint8_ebs32 v32mxint8;
typedef struct v64mxint8_ebs8 v64bfp16;
typedef struct v64mxint8_ebs32 v64mxint8;
typedef struct v128mxint8_ebs8 v128bfp16;
typedef struct v128mxint8_ebs32 v128mxint8;

typedef char v4char __attribute__((__vector_size__(4)));
typedef char v2char __attribute__((__vector_size__(2)));

struct v32float6_unaligned { int _d; };
struct v64float6_unaligned { int _d; };
struct v128float6_unaligned { int _d; };

struct v32mxint8_ebs32_unaligned { int _d; };
struct v32mxint8_ebs16_unaligned { int _d; };
struct v32mxint8_ebs8_unaligned { int _d; };
struct v32mxfp8_unaligned { int _d; };
struct v32mxfp6_unaligned { int _d; };
struct v32mxfp4_unaligned { int _d; };
struct v64mxint8_ebs32_unaligned { int _d; };
struct v64mxint8_ebs16_unaligned { int _d; };
struct v64mxint8_ebs8_unaligned { int _d; };
struct v64mxfp8_unaligned { int _d; };
struct v64mxfp6_unaligned { int _d; };
struct v64mxfp4_unaligned { int _d; };
struct v128mxint8_ebs32_unaligned { int _d; };
struct v128mxint8_ebs16_unaligned { int _d; };
struct v128mxint8_ebs8_unaligned { int _d; };
struct v128mxfp8_unaligned { int _d; };
struct v128mxfp6_unaligned { int _d; };
struct v128mxfp4_unaligned { int _d; };

typedef struct v128float8 v128float8_z;
typedef struct v128mxfp8 v128mxfp8_z;
typedef struct v128mxint8_ebs32 v128mxint8_ebs32_z;
typedef struct v128mxint8_ebs16 v128mxint8_ebs16_z;
typedef struct v128mxint8_ebs8 v128mxint8_ebs8_z;
typedef struct v128float6_unaligned v128float6_z_unaligned;
typedef struct v32mxint8_ebs8_unaligned v32bfp16_unaligned;
typedef struct v32mxint8_ebs32_unaligned v32mxint8_unaligned;
typedef struct v64mxint8_ebs8_unaligned v64bfp16_unaligned;
typedef struct v64mxint8_ebs32_unaligned v64mxint8_unaligned;
typedef struct v128mxfp8_unaligned v128mxfp8_z_unaligned;
typedef struct v128mxfp6_unaligned v128mxfp6_z_unaligned;
typedef struct v128mxfp4_unaligned v128mxfp4_z_unaligned;
typedef struct v128mxint8_ebs32_unaligned v128mxint8_ebs32_z_unaligned;
typedef struct v128mxint8_ebs16_unaligned v128mxint8_ebs16_z_unaligned;
typedef struct v128mxint8_ebs8_unaligned v128mxint8_ebs8_z_unaligned;

#endif // __AIEARCH__ == 42

#undef _AIE_VEC_STRUCT_CONV

#endif /*  __AIEBASE_TYPEDEFS_H */
