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
#include "llvm/CodeGen/VirtRegMap.h"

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

bool AIEBaseRegisterInfo::getRegAllocationHints(
    Register VirtReg, ArrayRef<MCPhysReg> Order,
    SmallVectorImpl<MCPhysReg> &Hints, const MachineFunction &MF,
    const VirtRegMap *VRM, const LiveRegMatrix *Matrix) const {
  const bool HardHints = TargetRegisterInfo::getRegAllocationHints(
      VirtReg, Order, Hints, MF, VRM, Matrix);
  const MachineRegisterInfo &MRI = MF.getRegInfo();
  auto IsAcc = [&](Register R) {
    if (!R.isVirtual())
      return false;
    const TargetRegisterClass *RC = MRI.getRegClassOrNull(R);
    return RC && isAccChainRegClass(*RC);
  };
  if (!VRM || !IsAcc(VirtReg))
    return HardHints;
  // The accumulator neighbours of R: the other whole-register accumulator
  // operands, on the other side (def <-> use), of every instruction using R.
  auto ForEachNeighbour = [&](Register R, auto Fn) {
    for (const MachineOperand &MO : MRI.reg_nodbg_operands(R)) {
      if (MO.getSubReg())
        continue;
      for (const MachineOperand &Other : MO.getParent()->operands())
        if (Other.isReg() && !Other.getSubReg() &&
            Other.isDef() != MO.isDef() && IsAcc(Other.getReg()))
          Fn(Other.getReg());
    }
  };
  // Walk the accumulator chain (an instruction's whole-register accumulator
  // def <-> use, copies included) breadth first and hint the registers already
  // assigned along it, nearest first: the chain then stays in one register.
  // A branch ends at its first assigned register, so the walk is short; the
  // cap of 64 visited registers only bounds the cost on a pathological chain
  // (a long run of unassigned copies), where the hints would be weak anyway.
  SmallSet<MCPhysReg, 4> Seen;
  Seen.insert(Hints.begin(), Hints.end());
  const unsigned NumHardHints = Hints.size();
  SmallVector<Register, 16> Work{VirtReg};
  SmallSet<Register, 16> Visited;
  Visited.insert(VirtReg);
  for (unsigned Head = 0; Head < Work.size() && Head < 64; ++Head) {
    const Register Cur = Work[Head];
    if (Cur != VirtReg && VRM->hasPhys(Cur)) {
      const MCPhysReg P = VRM->getPhys(Cur);
      if (is_contained(Order, P) && Seen.insert(P).second)
        Hints.push_back(P);
      continue; // an assigned register ends the walk on this branch
    }
    ForEachNeighbour(Cur, [&](Register R) {
      if (Visited.insert(R).second)
        Work.push_back(R);
    });
  }
  if (Hints.size() != NumHardHints)
    return HardHints;
  // Never for the pieces the allocator splits off a spilled range: they follow
  // the spill code's placement.
  if (!steerAccChainTails() || VRM->getOriginal(VirtReg) != VirtReg)
    return HardHints;
  // Only a chain's tail -- an accumulator read back in parts (stored), never
  // whole by another MAC -- is steered below; other unhinted accumulators keep
  // the allocation order, which spill code scheduling depends on.
  bool Tail = false;
  for (const MachineOperand &MO : MRI.use_nodbg_operands(VirtReg)) {
    if (!MO.getSubReg())
      return HardHints;
    Tail = true;
  }
  if (!Tail)
    return HardHints;
  // No register on this chain yet (often a long, low-weight tail value that
  // the allocator takes first). Steer it away from the registers of chains
  // that are still being allocated -- an assigned accumulator with an
  // unassigned neighbour -- or those chains find their register taken later
  // and the allocator falls back to evictions and spills.
  SmallSet<MCPhysReg, 8> Claimed;
  for (unsigned I = 0, E = MRI.getNumVirtRegs(); I != E; ++I) {
    const Register R = Register::index2VirtReg(I);
    if (!VRM->hasPhys(R) || !IsAcc(R) || Visited.count(R) ||
        MRI.reg_nodbg_empty(R))
      continue;
    bool Open = false;
    ForEachNeighbour(
        R, [&](Register N) { Open |= !VRM->hasPhys(N) && !Visited.count(N); });
    if (Open)
      Claimed.insert(VRM->getPhys(R));
  }
  if (Claimed.empty())
    return HardHints;
  for (MCPhysReg P : Order)
    if (!Claimed.count(P) && Seen.insert(P).second)
      Hints.push_back(P);
  return HardHints;
}
