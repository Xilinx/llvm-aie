//===- AIEControlRegisterValues.h - Values of control registers -*- C++ -*-===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//
//
// Helpers for folds that move an instruction that reads control registers
// (modes) and sets status flags, e.g. an srs into its store or an ups into its
// load. Modes written in between are carried: the moved instruction sees their
// values at its original position. Flags are not, so nothing may observe them.
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIB_TARGET_AIE_AIECONTROLREGISTERVALUES_H
#define LLVM_LIB_TARGET_AIE_AIECONTROLREGISTERVALUES_H

#include "llvm/ADT/BitVector.h"
#include "llvm/ADT/SmallVector.h"
#include "llvm/CodeGen/Register.h"
#include "llvm/MC/MCRegister.h"

namespace llvm {

class MachineFunction;
class MachineInstr;
class MCInstrDesc;

/// A control register that a moved instruction reads, with its values at the
/// original position and at the destination, if a set_ctrl_reg gives them.
struct CarriedCtrlReg {
  MCRegister Reg;
  Register AtReader;
  Register AtDest;
};

/// \return true if \p Reader can move down to \p Dest in its block, where it
/// executes as \p FusedDesc: its modes are only written by set_ctrl_reg in
/// between, and the flags it sets beyond \p DestDesc, the selection of \p Dest
/// alone, are sticky and only accumulated in between.
bool canDelayCtrlRegReader(const MachineInstr &Reader, const MachineInstr &Dest,
                           const MCInstrDesc &FusedDesc,
                           const MCInstrDesc *DestDesc = nullptr);

/// \return true if \p Reader can move up to just before \p Dest in its block,
/// where it executes as \p FusedDesc: as for canDelayCtrlRegReader, nothing in
/// between may set a mode it reads, unless \p Dest is a load or store and the
/// value at \p Reader is a constant or defined before \p Dest.
bool canAdvanceCtrlRegReader(const MachineInstr &Reader,
                             const MachineInstr &Dest,
                             const MCInstrDesc &FusedDesc);

/// \return true if \p MI is a set_ctrl_reg, get_ctrl_reg, set_status_reg or
/// get_status_reg intrinsic.
bool isCtrlRegAccess(const MachineInstr &MI);

/// \return the first instruction between \p Reader and \p Dest in their block
/// that may read a status flag that \p FusedDesc sets and \p DestDesc does not,
/// or write it other than by accumulating into it, if any.
MachineInstr *findFlagAccess(MachineInstr &Reader, MachineInstr &Dest,
                             const MCInstrDesc &FusedDesc,
                             const MCInstrDesc *DestDesc);

/// The control registers that a function accesses itself, before instruction
/// selection: with a set_ctrl_reg or get_ctrl_reg, or with inline assembly or
/// one of an unknown index, which may access any of them. Calls do not count:
/// a callee may only rely on the registers that hold a value across calls.
struct CtrlRegsUsedByFunction {
  BitVector Accessed;
  /// As above, except that inline assembly only writes the registers that it
  /// defines.
  BitVector Written;
};

/// \return the control registers that \p MF accesses and writes itself.
CtrlRegsUsedByFunction getCtrlRegsUsedByFunction(const MachineFunction &MF);

/// \return the control registers that \p FusedDesc reads and that the program
/// may write between \p Reader and \p Dest: those written in between, or all of
/// them if \p Reader is in another block. They are carried even if equal at
/// both, to restore them after the writes of the selection of \p FusedDesc.
SmallVector<CarriedCtrlReg, 4> getCtrlRegsToCarry(const MachineInstr &Reader,
                                                  const MachineInstr &Dest,
                                                  const MCInstrDesc &FusedDesc);

/// Remove the selected writes of simplifiable reserved registers that write
/// the value the register already holds on every path, and the copies out of
/// such a register when a virtual register in the same block already holds its
/// value.
bool removeRedundantCtrlRegWrites(MachineFunction &MF);

} // namespace llvm

#endif // LLVM_LIB_TARGET_AIE_AIECONTROLREGISTERVALUES_H
