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
#include "llvm/CodeGen/LiveIntervals.h"

using namespace llvm;

bool AIEBaseRegisterInfo::shouldCoalesce(
    MachineInstr *MI, const TargetRegisterClass *SrcRC, unsigned SubReg,
    const TargetRegisterClass *DstRC, unsigned DstSubReg,
    const TargetRegisterClass *NewRC, LiveIntervals &LIS) const {
  return TargetRegisterInfo::shouldCoalesce(MI, SrcRC, SubReg, DstRC, DstSubReg,
                                            NewRC, LIS);
}

bool AIEBaseRegisterInfo::isTypeLegalForClass(const TargetRegisterClass &RC,
                                              LLT T) const {
  // Note: With the current TableGen backend, isTypeLegalForClass will never
  // return true when LLT is a LLT::pointer type. In most cases, that is fine,
  // because the MachineVerifier will use getMinimalPhysRegClass() as a fallback
  // mechanism to derive type information (e.g. the register size).
  //
  // However, this function will be needed as long as there will be classes with
  // both GPR and PTR types. When that happens, TableGen can create subclasses
  // with the pointer registers contained in the mixed classes. The problem is
  // that those classes will have the properties of the mixed class, i.e. they
  // will represent 32-bit registers. This means that if a pointer register is
  // part of a mixed PTR/GPR class, its size will be considered as 32 bits.
  // (Thus making the Machine verifier shout.)
  // One way around the problem is to specifically mention that LLT::pointer
  // types are legal on pointer classes. That way, the fallback mechanism using
  // getMinimalPhysRegClass() isn't used.
  //
  // TLDR: for pointer registers which are part of mixed PTR/GPR classes, there
  // needs to be specific handling here of the legal register classes. The same
  // is also applicable for modifiers in compound register classes.
  std::optional<Scalar20RegClassIDs> IDs = getScalar20RegClassIDs();
  if (!IDs)
    return TargetRegisterInfo::isTypeLegalForClass(RC, T);
  const unsigned ID = RC.getID();

  // PTR/MOD registers obviously support pointers, in any address space.
  if (T.isPointer() && T.getSizeInBits() == 20 &&
      (ID == IDs->Ptr || ID == IDs->Mod || ID == IDs->Special))
    return true;

  // Scalars of 20 bits fit in PTRs
  if (T == LLT::scalar(20)) {
    // 20-bit scalars cannot be allowed on 32-bit reg classes, otherwise llvm
    // will consider that a PTR reg copied as a scalar is 32 bits.
    // FIXME: We should not mix PTRs and GPRs in reg classes.
    return ID == IDs->Ptr || ID == IDs->Mod;
  }

  return TargetRegisterInfo::isTypeLegalForClass(RC, T);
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
