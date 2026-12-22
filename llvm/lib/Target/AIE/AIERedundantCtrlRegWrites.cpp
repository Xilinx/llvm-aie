//===- AIERedundantCtrlRegWrites.cpp - Redundant ctrl reg writes ----------===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//
/// \file
/// Removes the writes of control and status registers that do not change them,
/// and the copies out of them that an earlier copy can replace:
///
///   $crsat = MOVX 1
///   %a = COPY $crsat
///   $crsat = COPY %a    ; removed: $crsat still holds 1
///   %b = COPY $crsat    ; removed: %a replaces %b
//
//===----------------------------------------------------------------------===//

#include "AIERedundantCtrlRegWrites.h"
#include "llvm/ADT/DenseMap.h"
#include "llvm/ADT/STLExtras.h"
#include "llvm/CodeGen/MachineBasicBlock.h"
#include "llvm/CodeGen/MachineFunction.h"
#include "llvm/CodeGen/MachineInstr.h"
#include "llvm/CodeGen/MachineRegisterInfo.h"
#include "llvm/CodeGen/TargetRegisterInfo.h"
#include <optional>
#include <variant>

using namespace llvm;

namespace {

/// Information about definitions of physical registers that can be tracked by
/// PhysRegCopyTracker.
struct TrackablePhysRegRedefinitions {
  std::variant<Register, int64_t> VirtRegOrConstant;
  MCRegister PhysReg;
  bool IsPhysRegDef; // Whether PhysReg is being redefined.
};

/// Track SSA copies and constant initializations of simple physical registers.
/// Simple means they don't have sub or super registers.
class PhysRegCopyTracker {
  DenseMap<MCRegister, std::variant<Register, int64_t>> LastAssigns;
  const TargetRegisterInfo &TRI;

public:
  PhysRegCopyTracker(const MachineRegisterInfo &MRI)
      : TRI(*MRI.getTargetRegisterInfo()) {
    assert(MRI.isSSA() && "PhysRegCopyTracker can only track SSA copies");
  }

  /// Invalidate the copies of \p Reg.
  void invalidateCopies(MCRegister Reg) { LastAssigns.erase(Reg); }

  /// Invalidate copies for any reg defined by \p MI
  void invalidateDefCopies(const MachineInstr &MI) {
    // A callee may write the reserved registers, which are not callee-saved,
    // and so may inline assembly.
    if (MI.isCall() || MI.isInlineAsm()) {
      LastAssigns.clear();
      return;
    }
    for (const MachineOperand &MO : MI.all_defs()) {
      if (MO.getReg().isPhysical()) {
        invalidateCopies(MO.getReg());
      }
    }
  }

  /// Track that \p VirtRegOrConstant represents the current value of
  /// \p PhysReg.
  void
  trackPhysRegCurrentValue(MCRegister PhysReg,
                           std::variant<Register, int64_t> VirtRegOrConstant) {
    assert(range_size(TRI.regunits(PhysReg)) == 1 && "Phys reg has aliases.");
    LastAssigns[PhysReg] = VirtRegOrConstant;
  }

  /// Return true if \p PhysReg currently contains \p VirtRegOrConstant
  bool isDefinedBy(MCRegister PhysReg,
                   std::variant<Register, int64_t> VirtRegOrConstant) const {
    if (auto It = LastAssigns.find(PhysReg); It != LastAssigns.end())
      return It->second == VirtRegOrConstant;

    return false;
  }

  /// If it exists, return a virtual register that holds a copy of \p PhysReg.
  std::optional<Register> getVirtualCopy(MCRegister PhysReg) const {
    if (auto It = LastAssigns.find(PhysReg); It != LastAssigns.end())
      if (std::holds_alternative<Register>(It->second))
        return std::get<Register>(It->second);

    return {};
  }
};

} // end anonymous namespace

/// Returns whether the operands of \p MI can be tracked by PhysRegCopyTracker
std::optional<TrackablePhysRegRedefinitions>
getTrackablePhysRegDefsAndCopies(const MachineInstr &MI,
                                 const TargetRegisterInfo &TRI) {

  if (MI.isMoveImmediate()) {
    Register DstReg = MI.getOperand(0).getReg();
    if (TRI.isSimplifiableReservedReg(DstReg)) {
      const int64_t ImmValue = MI.getOperand(1).getImm();
      return TrackablePhysRegRedefinitions{ImmValue, DstReg,
                                           /*InvalidatePhysReg=*/true};
    }
    return {};
  }

  if (!MI.isCopy())
    return {};
  // TODO: A copy of a subregister holds another value than a copy of the
  // register, but is tracked as one. Selection does not copy subregisters to
  // these physical registers.

  // We can track the operands of a copy if one is virtual and the other is a
  // safe-to-simplify physical register. This is dictated by PhysRegCopyTracker.
  auto CanTrackCopyOps = [&](Register Op1, Register Op2) {
    return Op1.isVirtual() && Op2.isPhysical() &&
           TRI.isSimplifiableReservedReg(Op2);
  };

  auto [DstReg, SrcReg] = MI.getFirst2Regs();
  if (CanTrackCopyOps(DstReg, SrcReg)) {
    return TrackablePhysRegRedefinitions{DstReg, SrcReg,
                                         /*InvalidatePhysReg=*/false};
  }
  if (CanTrackCopyOps(SrcReg, DstReg)) {
    // Here the phys reg is redefined. Notify PhysRegCopyTracker to invalidate
    // its tracked copies.
    return TrackablePhysRegRedefinitions{SrcReg, DstReg,
                                         /*InvalidatePhysReg=*/true};
  }
  return {};
}

/// Returns true if \p MI is a COPY that was eliminated.
bool trySimplifyCopy(MachineInstr &MI, const PhysRegCopyTracker &CT) {

  if (MI.isCopy()) {
    auto [DstReg, SrcReg] = MI.getFirst2Regs();
    if (DstReg.isPhysical() && CT.isDefinedBy(DstReg, SrcReg)) {
      // Assigning to DstReg a copy of itself. Just remove MI.
      MI.eraseFromParent();
      return true;
    }
    if (std::optional<Register> EquivVirtSrc;
        SrcReg.isPhysical() && (EquivVirtSrc = CT.getVirtualCopy(SrcReg))) {
      // Avoid defining a new VReg if another available one has the same value.
      // TODO: SrcReg may keep only some bits of the VReg that it was assigned
      // from, e.g. crSat keeps 2. The replacement is exact only if DstReg is
      // just written back, whole, to SrcReg.
      MI.getMF()->getRegInfo().replaceRegWith(DstReg, *EquivVirtSrc);
      MI.eraseFromParent();
      return true;
    }
    return false;
  }

  if (MI.isMoveImmediate()) {
    Register DstReg = MI.getOperand(0).getReg();
    MachineOperand &SrcMO = MI.getOperand(1);
    // Skip relocations.
    if (!SrcMO.isImm())
      return false;

    const int64_t ImmValue = SrcMO.getImm();
    if (DstReg.isPhysical() && CT.isDefinedBy(DstReg, ImmValue)) {
      // Assigning to DstReg a previously assigned value. Just remove MI.
      MI.eraseFromParent();
      return true;
    }
    return false;
  }

  return false;
}

/// Remove copies to phys regs that are redundant.
bool removeRedundantCopies(MachineBasicBlock &MBB,
                           const MachineRegisterInfo &MRI) {
  const TargetRegisterInfo &TRI = *MRI.getTargetRegisterInfo();
  bool Changed = false;
  PhysRegCopyTracker CT(MRI);

  /// Go through all instructions to collect copies and simplify redundant ones.
  for (MachineInstr &MI : make_early_inc_range(MBB)) {
    if (trySimplifyCopy(MI, CT)) {
      Changed = true;
    } else if (auto Ops = getTrackablePhysRegDefsAndCopies(MI, TRI)) {
      if (Ops->IsPhysRegDef) {
        // PhysReg is redefined: Track the copy but invalidate previous ones.
        CT.invalidateCopies(Ops->PhysReg);
      }
      CT.trackPhysRegCurrentValue(Ops->PhysReg, Ops->VirtRegOrConstant);
    } else {
      // For any other instruction, be conservative and invalidate copies for
      // the phys regs that MI defines.
      CT.invalidateDefCopies(MI);
    }
  }

  return Changed;
}

bool llvm::removeRedundantCtrlRegWrites(MachineFunction &MF) {
  bool Changed = false;
  for (MachineBasicBlock &MBB : MF)
    Changed |= removeRedundantCopies(MBB, MF.getRegInfo());
  return Changed;
}
