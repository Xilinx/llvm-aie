//===- AIE4RegisterBank.td -------------------------------*- tablegen -*-===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2025-2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//
//
//
//===----------------------------------------------------------------------===//

def PTRRegBank : RegisterBank<"PTRRegBank", [eP, eSpecial20]>;
def MODRegBank : RegisterBank<"MODRegBank", [mDm]>;
def GPRRegBank : RegisterBank<"GPRRegBank", [eR, eL]>;
def IDXRegBank : RegisterBank<"IDXRegBank", [eI]>;
def VRegBank : RegisterBank<"VRegBank", [VEC128, VEC256, VEC512, VEC1024, mMXI_Wsa, mMXI_Xsm, mMXI_Ysa]>;
def AccRegBank : RegisterBank<"AccRegBank", [ACC512, ACC1024, ACC2048, ACC65536]>;
def FifoRegBank : RegisterBank<"FifoRegBank", [FIFO1024, FIFO2048]>;
