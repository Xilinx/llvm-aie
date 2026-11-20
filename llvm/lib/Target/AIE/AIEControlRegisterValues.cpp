//===- AIEControlRegisterValues.cpp - Values of control registers ---------===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//

#include "AIEControlRegisterValues.h"
#include "AIEBaseInstrInfo.h"
#include "AIEBaseRegisterInfo.h"
#include "llvm/CodeGen/GlobalISel/Utils.h"
#include "llvm/CodeGen/MachineBasicBlock.h"
#include "llvm/CodeGen/MachineFunction.h"
#include "llvm/CodeGen/MachineInstr.h"
#include "llvm/CodeGen/MachineRegisterInfo.h"
#include "llvm/MC/MCInstrDesc.h"
#include <optional>

using namespace llvm;

namespace {

const AIEBaseInstrInfo &getTII(const MachineFunction &MF) {
  return *static_cast<const AIEBaseInstrInfo *>(
      MF.getSubtarget().getInstrInfo());
}

const AIEBaseRegisterInfo &getTRI(const MachineFunction &MF) {
  return *static_cast<const AIEBaseRegisterInfo *>(
      MF.getSubtarget().getRegisterInfo());
}

/// \return the argument \p N of the intrinsic \p MI.
const MachineOperand &getIntrinsicArg(const MachineInstr &MI, unsigned N) {
  // The arguments follow the results and the intrinsic ID.
  return MI.getOperand(MI.getNumExplicitDefs() + 1 + N);
}

/// \return the control register, or the status register if \p Status, that
/// \p MI accesses, if its index is a constant that selects one.
std::optional<MCRegister> getAccessedReg(const MachineInstr &MI, bool Status) {
  const std::optional<ValueAndVReg> Idx = getIConstantVRegValWithLookThrough(
      getIntrinsicArg(MI, 0).getReg(), MI.getMF()->getRegInfo());
  if (!Idx)
    return std::nullopt;
  const AIEBaseRegisterInfo &TRI = getTRI(*MI.getMF());
  const unsigned Index = Idx->Value.getZExtValue();
  return Status ? TRI.getStatusRegister(Index) : TRI.getControlRegister(Index);
}

enum class CtrlRegWrite {
  None,
  /// A set_ctrl_reg of the register.
  Known,
  /// Another write that may change it, e.g. a call.
  Unknown,
};

/// \return how \p MI may write the control register \p Reg as the program sees
/// it. Writes of selected instructions are ignored: selection restores the
/// program's value after its instruction where the program may observe it (see
/// getCtrlRegsAccessedByFunction).
CtrlRegWrite getCtrlRegWrite(const MachineInstr &MI, MCRegister Reg) {
  if (MI.isCall() || MI.isInlineAsm())
    return CtrlRegWrite::Unknown;
  if (!getTII(*MI.getMF()).isSetCtrlReg(MI))
    return CtrlRegWrite::None;
  const std::optional<MCRegister> Target = getAccessedReg(MI, /*Status=*/false);
  if (!Target)
    return CtrlRegWrite::Unknown;
  return *Target == Reg ? CtrlRegWrite::Known : CtrlRegWrite::None;
}

/// \return the last instruction in [\p Begin, \p End) that may write the
/// control register \p Reg, if any.
const MachineInstr *getLastWrite(MCRegister Reg,
                                 MachineBasicBlock::const_instr_iterator Begin,
                                 MachineBasicBlock::const_instr_iterator End) {
  while (End != Begin)
    if (getCtrlRegWrite(*--End, Reg) != CtrlRegWrite::None)
      return &*End;
  return nullptr;
}

/// \return the last instruction before \p MI in its block that may write the
/// control register \p Reg, if any.
const MachineInstr *getLastWrite(MCRegister Reg, const MachineInstr &MI) {
  return getLastWrite(Reg, MI.getParent()->instr_begin(), MI.getIterator());
}

/// \return true if \p A is \p B or precedes it, in time linear in their
/// distance.
bool precedes(const MachineInstr &A, const MachineInstr &B) {
  assert(A.getParent() == B.getParent() && "Expected one block");
  const MachineBasicBlock::const_instr_iterator End =
      A.getParent()->instr_end();
  for (MachineBasicBlock::const_instr_iterator I = A.getIterator(),
                                               J = B.getIterator();
       ; ++I, ++J) {
    if (I == B.getIterator() || J == End)
      return true;
    if (J == A.getIterator() || I == End)
      return false;
  }
}

/// \return the value that \p Write gives \p Reg, if it is a set_ctrl_reg.
Register getWrittenValue(const MachineInstr *Write, MCRegister Reg) {
  if (!Write || getCtrlRegWrite(*Write, Reg) != CtrlRegWrite::Known)
    return Register();
  return getIntrinsicArg(*Write, 1).getReg();
}

/// \return true if \p MI may read one of the sticky \p Flags, or write it other
/// than by accumulating into it, as an implicit def does.
bool mayAccessFlags(const MachineInstr &MI, ArrayRef<MCRegister> Flags) {
  if (Flags.empty() || MI.isDebugInstr())
    return false;
  if (MI.isCall() || MI.isInlineAsm())
    return true;
  if (getTII(*MI.getMF()).accessesStatusReg(MI)) {
    const std::optional<MCRegister> Status =
        getAccessedReg(MI, /*Status=*/true);
    return !Status || is_contained(Flags, *Status);
  }
  return any_of(MI.operands(), [&](const MachineOperand &MO) {
    return MO.isReg() && MO.getReg().isPhysical() &&
           is_contained(Flags, MO.getReg().asMCReg()) &&
           !(MO.isDef() && MO.isImplicit());
  });
}

/// \return the control registers that \p Desc reads.
SmallVector<MCRegister, 4> getModes(const MCInstrDesc &Desc,
                                    const AIEBaseRegisterInfo &TRI) {
  SmallVector<MCRegister, 4> Modes;
  for (const MCPhysReg Reg : Desc.implicit_uses())
    if (TRI.isControlRegister(Reg))
      Modes.push_back(Reg);
  return Modes;
}

/// \return the status flags that \p FusedDesc sets and \p DestDesc does not.
SmallVector<MCRegister, 4> getMovedFlags(const MCInstrDesc &FusedDesc,
                                         const MCInstrDesc *DestDesc,
                                         const AIEBaseRegisterInfo &TRI) {
  SmallVector<MCRegister, 4> Flags;
  for (const MCPhysReg Reg : FusedDesc.implicit_defs())
    if (TRI.isStatusRegister(Reg) &&
        !(DestDesc && is_contained(DestDesc->implicit_defs(), Reg)))
      Flags.push_back(Reg);
  return Flags;
}

/// \return true if an instruction executing as \p FusedDesc can move across
/// \p Crossed, ignoring the flags that \p DestDesc sets, see
/// canDelayCtrlRegReader.
bool canCross(iterator_range<MachineBasicBlock::const_instr_iterator> Crossed,
              const MCInstrDesc &FusedDesc, const MCInstrDesc *DestDesc,
              const AIEBaseRegisterInfo &TRI) {
  const SmallVector<MCRegister, 4> Modes = getModes(FusedDesc, TRI);
  const SmallVector<MCRegister, 4> Flags =
      getMovedFlags(FusedDesc, DestDesc, TRI);
  if (any_of(Flags,
             [&](MCRegister Flag) { return !TRI.isReservedStickyReg(Flag); }))
    return false;
  return none_of(Crossed, [&](const MachineInstr &MI) {
    return mayAccessFlags(MI, Flags) || any_of(Modes, [&](MCRegister Mode) {
             return getCtrlRegWrite(MI, Mode) == CtrlRegWrite::Unknown;
           });
  });
}

SmallVector<CarriedCtrlReg, 4>
collectCtrlRegsToCarry(const MachineInstr &Reader, const MachineInstr &Dest,
                       const MCInstrDesc &FusedDesc, bool ReaderFirst) {
  const bool SameBlock = Reader.getParent() == Dest.getParent();
  const MachineInstr &First = ReaderFirst ? Reader : Dest;
  const MachineInstr &Second = ReaderFirst ? Dest : Reader;
  SmallVector<CarriedCtrlReg, 4> Carried;
  for (const MCRegister Reg : getModes(FusedDesc, getTRI(*Reader.getMF()))) {
    const MachineInstr *WriteAtReader;
    const MachineInstr *WriteAtDest;
    if (SameBlock) {
      const MachineInstr *Between =
          getLastWrite(Reg, First.getIterator(), Second.getIterator());
      if (!Between)
        continue;
      const MachineInstr *Before = getLastWrite(Reg, First);
      WriteAtReader = ReaderFirst ? Before : Between;
      WriteAtDest = ReaderFirst ? Between : Before;
    } else {
      WriteAtReader = getLastWrite(Reg, Reader);
      WriteAtDest = getLastWrite(Reg, Dest);
    }
    Carried.push_back({Reg, getWrittenValue(WriteAtReader, Reg),
                       getWrittenValue(WriteAtDest, Reg)});
  }
  return Carried;
}

} // namespace

bool llvm::isCtrlRegAccess(const MachineInstr &MI) {
  const AIEBaseInstrInfo &TII = getTII(*MI.getMF());
  return TII.isSetCtrlReg(MI) || TII.isGetCtrlReg(MI) ||
         TII.accessesStatusReg(MI);
}

bool llvm::canDelayCtrlRegReader(const MachineInstr &Reader,
                                 const MachineInstr &Dest,
                                 const MCInstrDesc &FusedDesc,
                                 const MCInstrDesc *DestDesc) {
  return Reader.getParent() == Dest.getParent() &&
         canCross(
             make_range(std::next(Reader.getIterator()), Dest.getIterator()),
             FusedDesc, DestDesc, getTRI(*Reader.getMF()));
}

bool llvm::canAdvanceCtrlRegReader(const MachineInstr &Reader,
                                   const MachineInstr &Dest,
                                   const MCInstrDesc &FusedDesc) {
  if (Reader.getParent() != Dest.getParent())
    return false;
  const AIEBaseRegisterInfo &TRI = getTRI(*Reader.getMF());
  const auto Crossed = make_range(Dest.getIterator(), Reader.getIterator());
  if (!canCross(Crossed, FusedDesc, /*DestDesc=*/nullptr, TRI))
    return false;
  const bool CanCarry =
      getTII(*Dest.getMF()).isGenericMemOpcode(Dest.getOpcode());
  const MachineRegisterInfo &MRI = Reader.getMF()->getRegInfo();
  SmallVector<MCRegister, 4> Modes = getModes(FusedDesc, TRI);
  SmallVector<Register, 4> ValuesAtReader;
  for (const MachineInstr &MI : reverse(Crossed)) {
    if (any_of(ValuesAtReader, [&](Register Value) {
          return MI.definesRegister(Value, /*TRI=*/nullptr);
        }))
      return false;
    for (MCRegister &Mode : Modes) {
      if (!Mode || getCtrlRegWrite(MI, Mode) == CtrlRegWrite::None)
        continue;
      if (!CanCarry)
        return false;
      const Register Value = getWrittenValue(&MI, Mode);
      if (!getIConstantVRegValWithLookThrough(Value, MRI))
        ValuesAtReader.push_back(Value);
      Mode = MCRegister();
    }
  }
  return true;
}

MachineInstr *llvm::findFlagAccess(MachineInstr &Reader, MachineInstr &Dest,
                                   const MCInstrDesc &FusedDesc,
                                   const MCInstrDesc *DestDesc) {
  if (Reader.getParent() != Dest.getParent())
    return nullptr;
  const SmallVector<MCRegister, 4> Flags =
      getMovedFlags(FusedDesc, DestDesc, getTRI(*Reader.getMF()));
  for (MachineInstr &MI :
       make_range(std::next(Reader.getIterator()), Dest.getIterator()))
    if (mayAccessFlags(MI, Flags))
      return &MI;
  return nullptr;
}

static BitVector getCtrlRegsUsedByFunction(const MachineFunction &MF,
                                           bool Reads) {
  const AIEBaseInstrInfo &TII = getTII(MF);
  const AIEBaseRegisterInfo &TRI = getTRI(MF);
  BitVector Regs(TRI.getNumRegs());
  for (const MachineBasicBlock &MBB : MF)
    for (const MachineInstr &MI : MBB) {
      if (MI.isInlineAsm()) {
        if (Reads)
          return Regs.set();
        for (const MachineOperand &MO : MI.all_defs())
          if (MO.getReg().isPhysical())
            for (MCRegAliasIterator AI(MO.getReg(), &TRI, true); AI.isValid();
                 ++AI)
              Regs.set(*AI);
        continue;
      }
      if (!TII.isSetCtrlReg(MI) && !(Reads && TII.isGetCtrlReg(MI)))
        continue;
      const std::optional<MCRegister> Reg =
          getAccessedReg(MI, /*Status=*/false);
      if (!Reg)
        return Regs.set();
      Regs.set(*Reg);
    }
  return Regs;
}

BitVector llvm::getCtrlRegsAccessedByFunction(const MachineFunction &MF) {
  return getCtrlRegsUsedByFunction(MF, /*Reads=*/true);
}

BitVector llvm::getCtrlRegsWrittenByFunction(const MachineFunction &MF) {
  return getCtrlRegsUsedByFunction(MF, /*Reads=*/false);
}

SmallVector<CarriedCtrlReg, 4>
llvm::getCtrlRegsToCarry(const MachineInstr &Reader, const MachineInstr &Dest,
                         const MCInstrDesc &FusedDesc) {
  const bool SameBlock = Reader.getParent() == Dest.getParent();
  const bool ReaderFirst = SameBlock && precedes(Reader, Dest);
  assert((!SameBlock || ReaderFirst ||
          canAdvanceCtrlRegReader(Reader, Dest, FusedDesc)) &&
         "Expected FusedDesc to let Reader move up to Dest");
  return collectCtrlRegsToCarry(Reader, Dest, FusedDesc, ReaderFirst);
}
