//=== AIEBaseRegisterInfo.cpp - Common AIE Register Information -*- C++ -*-===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2025-2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//
//
// This file contains common register code between AIE versions.
//
//===----------------------------------------------------------------------===//

#include "AIEBaseRegisterInfo.h"
#include "AIEBaseInstrInfo.h"
#include "AIEBaseSubtarget.h"
#include "Utils/AIELoopUtils.h"
#include "llvm/ADT/BitVector.h"
#include "llvm/CodeGen/LiveIntervals.h"
#include "llvm/Support/Debug.h"

#define DEBUG_TYPE "aie-reginfo"

using namespace llvm;

bool AIEBaseRegisterInfo::shouldCoalesce(
    MachineInstr *MI, const TargetRegisterClass *SrcRC, unsigned SubReg,
    const TargetRegisterClass *DstRC, unsigned DstSubReg,
    const TargetRegisterClass *NewRC, LiveIntervals &LIS) const {
  return TargetRegisterInfo::shouldCoalesce(MI, SrcRC, SubReg, DstRC, DstSubReg,
                                            NewRC, LIS);
}

const PartSet &AIEBaseRegisterInfo::getRegUnitSet(MCRegister Reg) const {
  // The register info is shared by all machine functions, which may be
  // processed concurrently. The table is built once and only read afterwards.
  std::call_once(RegUnitSetsBuilt, [this] {
    RegUnitSets.resize(getNumRegs());
    for (unsigned RegIdx = 1, E = getNumRegs(); RegIdx < E; ++RegIdx)
      for (MCRegUnitIterator UI(MCRegister::from(RegIdx), this); UI.isValid();
           ++UI)
        RegUnitSets[RegIdx].set(RegUnit(*UI));
  });
  return RegUnitSets.at(Reg.id());
}

void AIEBaseRegisterInfo::rankPressureSets() {
  const unsigned NumPSets = getNumRegPressureSets();
  BitVector Priority(NumPSets);
  // Mark the base pressure set of each vector, accumulator and FIFO class. A
  // class's pressure-set list is -1 terminated and sorted so that the first
  // entry is the set with the fewest register units that contains the class.
  // Several classes can share the same base set, and a class can have an empty
  // list (only -1), which is skipped.
  for (const TargetRegisterClass *RC : regclasses()) {
    if (!isVecOrAccRegClass(*RC) && !isFifoRegClass(*RC))
      continue;
    const int *PSets = getRegClassPressureSets(RC);
    if (PSets && *PSets != -1)
      Priority.set(*PSets);
  }

  PSetRanks.assign(NumPSets, 0);
  // Priority sets get ranks 0..k-1 in ID order, where k is the number of
  // priority sets.
  unsigned Rank = 0;
  for (unsigned PSet = 0; PSet < NumPSets; ++PSet) {
    if (Priority.test(PSet)) {
      PSetRanks[PSet] = Rank++;
      LLVM_DEBUG(dbgs() << "Priority PSet " << getRegPressureSetName(PSet)
                        << " rank=" << PSetRanks[PSet] << '\n');
    }
  }
  // All other sets get the remaining ranks k..N-1, again in ID order. Rank
  // continues from k, so the result is a permutation of the set IDs.
  for (unsigned PSet = 0; PSet < NumPSets; ++PSet) {
    if (!Priority.test(PSet))
      PSetRanks[PSet] = Rank++;
  }
}
