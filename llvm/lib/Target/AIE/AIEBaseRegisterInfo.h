//===-- AIEBaseRegisterInfo.h - Common AIE Register Information -*- C++ -*-===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2023-2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//
//
// This file contains common register code between AIE versions.
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIB_TARGET_AIE_AIEBASEREGISTERINFO_H
#define LLVM_LIB_TARGET_AIE_AIEBASEREGISTERINFO_H

#include "AIEMaxNumRegUnits.h"
#include "llvm/ADT/SmallSet.h"
#include "llvm/CodeGen/TargetRegisterInfo.h"
#include <mutex>
#include <optional>
#include <set>
#include <vector>

namespace llvm {

struct AIEBaseRegisterInfo : public TargetRegisterInfo {
  using TargetRegisterInfo::TargetRegisterInfo;

  // Properties that can be queried for a physical register.
  enum class PhysRegProperty {
    // Whether redundant assignments to this reserved register can be
    // simplified by removing WAW/WAR scheduling edges.
    Simplifiable,
    // Whether this reserved register is sticky: it retains its value
    // (or flag status) through implicit defs until an explicit reset.
    Sticky,
    // Whether this reserved register has local scope: its live range is
    // confined within a single loop iteration and does not carry a value
    // across the loop back-edge.
    LocalScope,
    ReadByCallee,
  };

  // Query a boolean property of a physical register.
  // The default implementation delegates to the existing virtual predicates
  // via the vtable, so derived classes that override those predicates
  // automatically get correct behaviour here without any further changes.
  // Derived classes may override this method directly to handle additional
  // properties (e.g. LocalScope) without adding a new virtual per
  // architecture variant.
  virtual bool hasPhysRegProperty(MCRegister PhysReg,
                                  PhysRegProperty Prop) const {
    switch (Prop) {
    case PhysRegProperty::Simplifiable:
      return isSimplifiableReservedReg(PhysReg);
    case PhysRegProperty::Sticky:
      return isReservedStickyReg(PhysReg);
    case PhysRegProperty::LocalScope:
    case PhysRegProperty::ReadByCallee:
      return false;
    }
    llvm_unreachable("Unknown PhysRegProperty");
  }

  virtual Register getStackPointerRegister() const = 0;
  /// Returns a TargetRegisterClass used for GPR RegClass.
  virtual const TargetRegisterClass *
  getGPRRegClass(const MachineFunction &MF) const {
    llvm_unreachable("Target didn't implement getGPRRegClass!");
  }
  virtual void getTargetSubRegs(std::vector<unsigned> &, unsigned Size,
                                const RegisterBank &RB) const {
    llvm_unreachable("Target didn't implement getTargetSubRegs!");
  }
  virtual unsigned getVectorRegBankID() const {
    llvm_unreachable("Target didn't implement getVectorRegBankID!");
  }
  virtual unsigned getGPRRegBankID() const {
    llvm_unreachable("Target didn't implement getGPRRegBankID!");
  }
  virtual unsigned getMODRegBankID() const {
    llvm_unreachable("Target didn't implement getMODRegBankID!");
  }
  virtual unsigned getPTRRegBankID() const {
    llvm_unreachable("Target didn't implement getPTRRegBankID!");
  }
  virtual unsigned getIDXRegBankID() const {
    llvm_unreachable("Target didn't implement getIDXRegBankID!");
  }
  /// Returns the SubReg indices that can be used to split a vreg in
  /// \p RegClassId into multiple smaller registers.
  /// Returns {NoSubRegister} if splitting is not possible.
  virtual const std::set<int> &getSubRegSplit(int RegClassId) const {
    llvm_unreachable("Target didn't implement getSubRegSplit()");
  }

  virtual SmallSet<int, 8>
  getCoveringSubRegs(const TargetRegisterClass &RC) const {
    return {};
  }

  // Whether redundant assignments to reserved registers can be simplified by
  // WAWEdges
  bool isSimplifiableReservedReg(MCRegister PhysReg) const override {
    return false;
  }

  /// Accumulator chains. A MAC may write another accumulator register than
  /// the one it reads; with every accumulator register live (an
  /// 8-accumulator GEMM block) a rotation chosen freely has to be undone at
  /// the loop back edge through the stack. getRegAllocationHints therefore
  /// hints a virtual register of a class for which isAccChainRegClass() holds
  /// to the physical registers already assigned along its chain, and -- with
  /// steerAccChainTails() -- steers an unhinted chain tail away from the
  /// registers of chains still being allocated. Both default to false: a
  /// target opts in and every other target keeps the generic hints.
  virtual bool isAccChainRegClass(const TargetRegisterClass &RC) const {
    return false;
  }
  virtual bool steerAccChainTails() const { return false; }
  bool getRegAllocationHints(Register VirtReg, ArrayRef<MCPhysReg> Order,
                             SmallVectorImpl<MCPhysReg> &Hints,
                             const MachineFunction &MF, const VirtRegMap *VRM,
                             const LiveRegMatrix *Matrix) const override;

  virtual bool isVecOrAccRegClass(const TargetRegisterClass &RC) const {
    llvm_unreachable("Target didn't implement isVecOrAccRegClass()");
  }

  virtual bool isFifoPhysReg(const Register Reg) const {
    llvm_unreachable("Target didn't implement isFifoPhysReg()");
  }

  // Whether a reserved register is sticky. We consider a register as
  // sticky when associated with implicit defs of instructions and they
  // keep their result(s) (or flag status) until an explicit reset.
  virtual bool isReservedStickyReg(MCRegister PhysReg) const {
    llvm_unreachable("Target didn't implement isReservedStickyReg!");
  }

  /// Returns the control register used for UNPACK sign control
  virtual Register getUnpackSignCtrlReg() const {
    llvm_unreachable("Target didn't implement getUnpackSignCtrlReg!");
  }

  /// Returns the control register used for PACK sign control
  virtual Register getPackSignCtrlReg() const {
    llvm_unreachable("Target didn't implement getPackSignCtrlReg!");
  }

  /// Returns the control register used for PACK size control
  virtual Register getPackSizeCtrlReg() const {
    llvm_unreachable("Target didn't implement getPackSizeCtrlReg!");
  }

  /// Returns the control register used for SRS sign control
  virtual Register getSRSSignCtrlReg() const {
    llvm_unreachable("Target didn't implement getSRSSignCtrlReg!");
  }

  /// Returns the control register used for SRS mode control
  virtual Register getSRSModeCtrlReg() const {
    llvm_unreachable("Target didn't implement getSRSModeCtrlReg!");
  }

  /// \return the value of \p Reg that selected instructions assume and that it
  /// holds across calls, if any, e.g. 0 for the sign register of an unsigned
  /// srs.
  virtual std::optional<int64_t> getAssumedCtrlRegValue(MCRegister Reg) const {
    return std::nullopt;
  }

  /// Given a register bank and operand type, return the smallest register class
  /// that can hold a value on that bank.
  virtual const TargetRegisterClass &
  getMinClassForRegBank(const RegisterBank &RB, LLT Ty) const {
    llvm_unreachable("Target didn't implement getMinClassForRegBank!");
  }

#if 0
  /// Returns a BitVector of the intersection of GPR RegClass
  /// and CalleeSaved Registers
  virtual BitVector
  getCalleeSavedGPRRegClass(const MachineFunction &MF,
                            const TargetRegisterInfo *TRI) const {
    llvm_unreachable("Target didn't implement getGPRCalleeSavedRegClass!");
  }
#endif

  virtual const TargetRegisterClass *get2DIteratorRegClass() const {
    llvm_unreachable("Target didn't implement get2DIteratorRegClass!");
  }

  virtual const TargetRegisterClass *get3DIteratorRegClass() const {
    llvm_unreachable("Target didn't implement get3DIteratorRegClass!");
  }
  virtual const TargetRegisterClass *getAddrCountRegClass() const {
    llvm_unreachable("Target didn't implement getAddrCountRegClass!");
  }

  bool shouldCoalesce(MachineInstr *MI, const TargetRegisterClass *SrcRC,
                      unsigned SubReg, const TargetRegisterClass *DstRC,
                      unsigned DstSubReg, const TargetRegisterClass *NewRC,
                      LiveIntervals &LIS) const override;

  virtual unsigned matchControlRegisterBitwidth(Register CtrlReg,
                                                unsigned SrcConstVal) const {
    llvm_unreachable("Target didn't implement matchControlRegisterBitwidth!");
  }
  /// \return the control register that index \p Idx of the set_ctrl_reg and
  /// get_ctrl_reg intrinsics selects, if any.
  virtual std::optional<MCRegister> getControlRegister(unsigned Idx) const {
    return std::nullopt;
  }
  /// Whether \p PhysReg is a control register: a mode or sign that
  /// instructions read implicitly.
  virtual bool isControlRegister(MCRegister PhysReg) const {
    llvm_unreachable("Target didn't implement isControlRegister!");
  }
  /// \return the status register that index \p Idx of the set_status_reg and
  /// get_status_reg intrinsics selects, if any.
  virtual std::optional<MCRegister> getStatusRegister(unsigned Idx) const {
    return std::nullopt;
  }
  /// Whether \p PhysReg is a status register: flags that instructions set
  /// implicitly.
  virtual bool isStatusRegister(MCRegister PhysReg) const {
    llvm_unreachable("Target didn't implement isStatusRegister!");
  }
  virtual unsigned matchStatusRegisterBitwidth(Register StatusReg,
                                               unsigned SrcConstVal) const {
    llvm_unreachable("Target didn't implement matchStatusRegisterBitwidth!");
  }

  /// Return the set of register units of \p Reg. The table is specific to this
  /// target's register info. It is built on first use and persists for the
  /// lifetime of this object, so it is shared by all functions compiled with
  /// it.
  const PartSet &getRegUnitSet(MCRegister Reg) const;

private:
  mutable std::once_flag RegUnitSetsBuilt;
  mutable std::vector<PartSet> RegUnitSets;
};

template <int N, unsigned step> bool isEncodableAsNegativeInt(int Value) {
  return isInt<N + ConstantLog2<step>() + 1>(Value);
}

} // namespace llvm

#endif // LLVM_LIB_TARGET_AIE_AIEBASEREGISTERINFO_H
