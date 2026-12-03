//=== ---- AIE4MCFixupKinds.h - AIE4 Specific Fixup Entries -----*- C++ -*-===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2025 Advanced Micro Devices, Inc. or its affiliates
//
//===---------------------------------------------------------------------===//

#ifndef LLVM_LIB_TARGET_AIE_MCTARGETDESC_AIE4MCFIXUPKINDS_H
#define LLVM_LIB_TARGET_AIE_MCTARGETDESC_AIE4MCFIXUPKINDS_H

#include "AIEMCFixupKinds.h"

namespace llvm {
// AIE4 Fixups
namespace AIE4 {
#define GET_FIXUPS_DECL
#include "FixupInfo/AIE4FixupInfo.inc"
} // end namespace AIE4
#define GET_FIXUPKINDS_DECL
#include "FixupInfo/AIE4FixupInfo.inc"
} // namespace llvm

#endif // LLVM_LIB_TARGET_AIE_MCTARGETDESC_AIE4MCFIXUPKINDS_H
