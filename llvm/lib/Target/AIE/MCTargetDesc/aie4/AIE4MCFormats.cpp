//===- AIE4MCFormats.cpp --------------------------------------*- C++ -*-===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2025 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//

#include "AIE4MCTargetDesc.h"
#include "AIEMCFormats.h"

#undef DEBUG_TYPE
#define DEBUG_TYPE "mcformats"

namespace llvm {

#define GET_FORMATS_PACKETS_TABLE
#define GET_FORMATS_SLOTS_DEFS
#define GET_FORMATS_SLOTINFOS_MAPPING
#define GET_OPCODE_FORMATS_INDEX_FUNC
#define GET_ALTERNATE_INST_OPCODE_FUNC
#include "AIE4GenFormats.inc"
namespace AIE4 {
#define GET_FORMATS_FORMATS_DEFS
#include "AIE4GenFormats.inc"
} // namespace AIE4

/***************** AIEMCFormats *******************/

const MCFormatDesc *AIE4MCFormats::getMCFormats() const {
  return AIE4::Formats;
}

const PacketFormats &AIE4MCFormats::getPacketFormats() const { return Formats; }

ArrayRef<bool> AIE4MCFormats::getIsFormatAvailable() const {
  return FormatAvailable;
}

SmallVector<MCSlotKind, 2> AIE4MCFormats::getLoadSlotKinds() const {
  return {MCSlotKind::AIE4_SLOT_LDB, MCSlotKind::AIE4_SLOT_LDA};
}

} // end namespace llvm
