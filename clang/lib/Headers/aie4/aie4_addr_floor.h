//===- aie4_addr_floor.h ------------------------------------------*- C++
//-*-===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2025-2026 Advanced Micro Devices, Inc. or its affiliates
//
//===---------------------------------------------------------------------===//

#ifndef __AIE4_ADDR_FLOOR_H__
#define __AIE4_ADDR_FLOOR_H__

#define ADDR_FLOOR_RESOURCE(T, RES)                                            \
  INTRINSIC(T RES *) floor(T RES *ptr) { return ptr; }

#define ADDR_FLOOR(T)                                                          \
  ADDR_FLOOR_RESOURCE(T, )                                                     \
  ADDR_FLOOR_RESOURCE(T, __aie_dm_resource_stack)                              \
  ADDR_FLOOR_RESOURCE(T, __aie_dm_resource_a)                                  \
  ADDR_FLOOR_RESOURCE(T, __aie_dm_resource_b)                                  \
  ADDR_FLOOR_RESOURCE(T, __aie_dm_resource_c)                                  \
  ADDR_FLOOR_RESOURCE(T, __aie_dm_resource_d)                                  \
  ADDR_FLOOR_RESOURCE(T, __aie_dm_resource_ab)                                 \
  ADDR_FLOOR_RESOURCE(T, __aie_dm_resource_ac)                                 \
  ADDR_FLOOR_RESOURCE(T, __aie_dm_resource_ad)                                 \
  ADDR_FLOOR_RESOURCE(T, __aie_dm_resource_bc)                                 \
  ADDR_FLOOR_RESOURCE(T, __aie_dm_resource_bd)                                 \
  ADDR_FLOOR_RESOURCE(T, __aie_dm_resource_cd)

ADDR_FLOOR(v2float)
ADDR_FLOOR(v32int4)
ADDR_FLOOR(v32uint4)
ADDR_FLOOR(v16int8)
ADDR_FLOOR(v16uint8)
ADDR_FLOOR(v8int16)
ADDR_FLOOR(v8uint16)
ADDR_FLOOR(v4int32)
ADDR_FLOOR(v4uint32)
ADDR_FLOOR(v8bfloat16)
ADDR_FLOOR(v8float16)
ADDR_FLOOR(v16float8)
ADDR_FLOOR(v4float)
ADDR_FLOOR(v64int4)
ADDR_FLOOR(v64uint4)
ADDR_FLOOR(v32int8)
ADDR_FLOOR(v32uint8)
ADDR_FLOOR(v16int16)
ADDR_FLOOR(v16uint16)
ADDR_FLOOR(v8int32)
ADDR_FLOOR(v8uint32)
ADDR_FLOOR(v8accfloat)
ADDR_FLOOR(v8acc32)
ADDR_FLOOR(v4acc64)
ADDR_FLOOR(v16bfloat16)
ADDR_FLOOR(v16float16)
ADDR_FLOOR(v32float8)
ADDR_FLOOR(v8float)
ADDR_FLOOR(v128int4)
ADDR_FLOOR(v128uint4)
ADDR_FLOOR(v64int8)
ADDR_FLOOR(v64uint8)
ADDR_FLOOR(v32int16)
ADDR_FLOOR(v32uint16)
ADDR_FLOOR(v16int32)
ADDR_FLOOR(v16uint32)
ADDR_FLOOR(v16accfloat)
ADDR_FLOOR(v16acc32)
ADDR_FLOOR(v8acc64)
ADDR_FLOOR(v32bfloat16)
ADDR_FLOOR(v32float16)
ADDR_FLOOR(v64float8)
ADDR_FLOOR(v16float)
ADDR_FLOOR(v256int4)
ADDR_FLOOR(v256uint4)
ADDR_FLOOR(v128int8)
ADDR_FLOOR(v128uint8)
ADDR_FLOOR(v64int16)
ADDR_FLOOR(v64uint16)
ADDR_FLOOR(v32int32)
ADDR_FLOOR(v32uint32)
ADDR_FLOOR(v32accfloat)
ADDR_FLOOR(v32acc32)
ADDR_FLOOR(v16acc64)
ADDR_FLOOR(v64bfloat16)
ADDR_FLOOR(v64float16)
ADDR_FLOOR(v128float8)
ADDR_FLOOR(v32float)
ADDR_FLOOR(v64int2)
ADDR_FLOOR(v64uint2)
ADDR_FLOOR(v128int2)
ADDR_FLOOR(v128uint2)
ADDR_FLOOR(v256int2)
ADDR_FLOOR(v256uint2)
ADDR_FLOOR(v512int2)
ADDR_FLOOR(v512uint2)
ADDR_FLOOR(v128int1)
ADDR_FLOOR(v128uint1)
ADDR_FLOOR(v256int1)
ADDR_FLOOR(v256uint1)
ADDR_FLOOR(v512int1)
ADDR_FLOOR(v512uint1)
ADDR_FLOOR(v1024int1)
ADDR_FLOOR(v1024uint1)

#endif // __AIE4_ADDR_FLOOR_H__
