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
#include "llvm/ADT/DenseMap.h"
#include "llvm/ADT/PostOrderIterator.h"
#include "llvm/ADT/Statistic.h"
#include "llvm/CodeGen/GlobalISel/Utils.h"
#include "llvm/CodeGen/MachineBasicBlock.h"
#include "llvm/CodeGen/MachineFunction.h"
#include "llvm/CodeGen/MachineInstr.h"
#include "llvm/CodeGen/MachineRegisterInfo.h"
#include "llvm/MC/MCInstrDesc.h"
#include "llvm/Support/CommandLine.h"
#include "llvm/Support/Debug.h"
#include <optional>
#include <variant>

using namespace llvm;

#define DEBUG_TYPE "aie-ctrl-reg-values"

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

//===----------------------------------------------------------------------===//
// Redundant writes
//===----------------------------------------------------------------------===//
//
// A forward dataflow analysis computes, at each point, the value that each
// tracked register holds on every path: an immediate moved into it, or a
// virtual register copied into it. A write of the value that the register
// already holds is redundant. So is a copy out of the register when an earlier
// copy out of it in the same block still holds that value.
//
//===----------------------------------------------------------------------===//

STATISTIC(NumRedundantWrites,
          "Number of redundant writes of control and status registers");
STATISTIC(NumReusedCopies, "Number of copies out of control and status "
                           "registers replaced by earlier ones");
STATISTIC(NumBlockLocalFunctions,
          "Number of functions whose control and status register values are "
          "only tracked within blocks");

static cl::opt<unsigned> MaxCtrlRegDataflowIterations(
    "aie-ctrl-reg-max-dataflow-iterations", cl::Hidden, cl::init(64),
    cl::desc("Only track the values of control and status registers within "
             "blocks if tracking them across blocks takes more dataflow "
             "iterations"));

namespace {

/// An immediate that an instruction of opcode \p Opcode moves into a register.
struct MovedImm {
  unsigned Opcode;
  int64_t Imm;

  bool operator==(const MovedImm &Other) const {
    return Opcode == Other.Opcode && Imm == Other.Imm;
  }
  bool operator!=(const MovedImm &Other) const { return !(*this == Other); }
};

/// The value that a write gives a register: the virtual register copied into
/// it, or the immediate moved into it.
using WrittenValue = std::variant<Register, MovedImm>;

/// What is known about a tracked register at a program point.
struct KnownValue {
  WrittenValue Value;
  /// A virtual register defined in the current block that holds Value, if any.
  /// It may replace a later copy out of the register in the block.
  Register CopyInBlock;

  bool operator==(const KnownValue &Other) const {
    return Value == Other.Value && CopyInBlock == Other.CopyInBlock;
  }
  bool operator!=(const KnownValue &Other) const { return !(*this == Other); }
};

/// The values that the tracked registers hold at a program point.
class KnownValues {
public:
  /// \return the value known for \p Reg, or null.
  KnownValue *find(MCRegister Reg) {
    auto It = Values.find(Reg);
    return It == Values.end() ? nullptr : &It->second;
  }

  /// \return the value known for \p Reg, which is \p V if none was.
  KnownValue &findOrInsert(MCRegister Reg, const KnownValue &V) {
    return Values.try_emplace(Reg, V).first->second;
  }

  void set(MCRegister Reg, const KnownValue &V) {
    Values.insert_or_assign(Reg, V);
  }

  /// Keep the values that \p Other also knows, at a merge of paths.
  void meet(const KnownValues &Other) {
    forgetIf([&](MCRegister Reg, const KnownValue &V) {
      auto It = Other.Values.find(Reg);
      return It == Other.Values.end() || It->second.Value != V.Value;
    });
  }

  /// Forget the values copied from \p VReg, which gets a new value.
  void forgetValue(Register VReg) {
    forgetIf([&](MCRegister, const KnownValue &V) {
      return V.Value == WrittenValue(VReg);
    });
  }

  /// Forget the values of the registers that \p MI modifies.
  void forgetModifiedBy(const MachineInstr &MI, const TargetRegisterInfo &TRI) {
    forgetIf([&](MCRegister Reg, const KnownValue &) {
      return MI.modifiesRegister(Reg, &TRI);
    });
  }

  void forgetAll() { Values.clear(); }

  /// Forget the copies at the end of a block: they do not dominate the blocks
  /// where paths merge.
  void forgetCopiesInBlock() {
    for (auto &[Reg, V] : Values)
      V.CopyInBlock = Register();
  }

  bool operator==(const KnownValues &Other) const {
    return Values == Other.Values;
  }

private:
  template <typename PredT> void forgetIf(PredT Pred) {
    SmallVector<MCRegister, 8> Forgotten;
    for (const auto &[Reg, V] : Values)
      if (Pred(Reg, V))
        Forgotten.push_back(Reg);
    for (const MCRegister Reg : Forgotten)
      Values.erase(Reg);
  }

  SmallDenseMap<MCRegister, KnownValue, 8> Values;
};

class RedundantWriteRemover {
public:
  RedundantWriteRemover(MachineFunction &MF)
      : MF(MF), MRI(MF.getRegInfo()), TRI(*MRI.getTargetRegisterInfo()),
        RPOT(&MF) {
    assert(MRI.isSSA() && "Expected SSA");
  }

  bool run();

private:
  /// Whether the values of \p Reg are tracked: a simplifiable reserved
  /// register of one register unit, which a write of it replaces entirely.
  bool isTracked(Register Reg) const {
    return Reg.isPhysical() && TRI.isSimplifiableReservedReg(Reg) &&
           range_size(TRI.regunits(Reg)) == 1;
  }

  /// \return the copy that replaces \p Copy, or \p Copy if it stays.
  Register getReplacement(Register Copy) const {
    auto It = ReplacedCopies.find(Copy);
    return It == ReplacedCopies.end() ? Copy : It->second;
  }

  std::optional<KnownValue> getPlainWrite(const MachineInstr &MI) const;
  bool isCopyOut(const MachineInstr &MI) const;
  void visitWrite(MachineInstr &MI, const KnownValue &Write,
                  KnownValues &Known);
  void visitCopyOut(MachineInstr &MI, KnownValues &Known);
  void transfer(MachineInstr &MI, KnownValues &Known);
  KnownValues transferBlock(MachineBasicBlock &MBB);
  KnownValues getKnownAtEntry(const MachineBasicBlock &MBB) const;
  bool solve();
  void collectRedundant();
  bool rewrite();

  MachineFunction &MF;
  MachineRegisterInfo &MRI;
  const TargetRegisterInfo &TRI;
  ReversePostOrderTraversal<MachineFunction *> RPOT;
  /// The values known at the end of each block walked.
  DenseMap<const MachineBasicBlock *, KnownValues> KnownAtExit;
  /// For a virtual register copied out of a tracked register, that register
  /// and the value it held. Writing it back writes that value.
  DenseMap<Register, std::pair<MCRegister, WrittenValue>> CopiedOutValues;
  /// Whether the walk records the redundant instructions. Only the final walk
  /// does, over the solution of the dataflow.
  bool Recording = false;
  SmallVector<MachineInstr *, 16> RedundantWrites;
  SmallVector<MachineInstr *, 16> RedundantCopies;
  /// The copies out of tracked registers and the earlier ones replacing them.
  DenseMap<Register, Register> ReplacedCopies;
};

} // namespace

static bool isPlainMove(const MachineInstr &MI) {
  return (MI.isCopy() || MI.isMoveImmediate()) &&
         MI.getNumExplicitDefs() == 1 && MI.getNumOperands() == 2;
}

static std::optional<MovedImm> getMovedImm(const MachineInstr &MI) {
  if (!MI.isMoveImmediate() || MI.hasUnmodeledSideEffects() ||
      !MI.getOperand(1).isImm())
    return std::nullopt;
  return MovedImm{MI.getOpcode(), MI.getOperand(1).getImm()};
}

/// \return the value that \p MI writes into a tracked register, if it is a
/// plain move into one.
std::optional<KnownValue>
RedundantWriteRemover::getPlainWrite(const MachineInstr &MI) const {
  if (!isPlainMove(MI))
    return std::nullopt;
  const MachineOperand &Dst = MI.getOperand(0);
  if (Dst.getSubReg() || !isTracked(Dst.getReg()))
    return std::nullopt;
  if (std::optional<MovedImm> Imm = getMovedImm(MI))
    return KnownValue{*Imm, Register()};
  const MachineOperand &Src = MI.getOperand(1);
  if (!MI.isCopy() || !Src.getReg().isVirtual() || Src.getSubReg())
    return std::nullopt;
  // Writing back a copy out of the register writes the value it held then.
  if (auto It = CopiedOutValues.find(Src.getReg());
      It != CopiedOutValues.end() && It->second.first == Dst.getReg().asMCReg())
    return KnownValue{It->second.second, getReplacement(Src.getReg())};
  return KnownValue{Src.getReg(), Register()};
}

/// \return true if \p MI is a plain copy of a tracked register into a virtual
/// register.
bool RedundantWriteRemover::isCopyOut(const MachineInstr &MI) const {
  if (!isPlainMove(MI) || !MI.isCopy())
    return false;
  const MachineOperand &Dst = MI.getOperand(0);
  const MachineOperand &Src = MI.getOperand(1);
  return Dst.getReg().isVirtual() && !Dst.getSubReg() && !Src.getSubReg() &&
         isTracked(Src.getReg());
}

/// \p MI writes \p Write into a tracked register. It is redundant if the
/// register already holds that value.
void RedundantWriteRemover::visitWrite(MachineInstr &MI,
                                       const KnownValue &Write,
                                       KnownValues &Known) {
  const MCRegister Reg = MI.getOperand(0).getReg().asMCReg();
  KnownValue *Current = Known.find(Reg);
  if (!Current || Current->Value != Write.Value) {
    Known.set(Reg, Write);
    return;
  }
  // The value stays, and the copy written back may now hold it in the block.
  if (!Current->CopyInBlock)
    Current->CopyInBlock = Write.CopyInBlock;
  if (Recording)
    RedundantWrites.push_back(&MI);
}

/// \p MI copies a tracked register into a virtual register. It is redundant if
/// an earlier copy of the same class in the block holds that value.
void RedundantWriteRemover::visitCopyOut(MachineInstr &MI, KnownValues &Known) {
  const Register Copy = MI.getOperand(0).getReg();
  const MCRegister Reg = MI.getOperand(1).getReg().asMCReg();
  // An unknown value is from now on the one that Copy holds.
  KnownValue &Current = Known.findOrInsert(Reg, KnownValue{Copy, Register()});
  CopiedOutValues[Copy] = {Reg, Current.Value};
  if (!Current.CopyInBlock) {
    Current.CopyInBlock = Copy;
    return;
  }
  if (!Recording ||
      MRI.getRegClassOrNull(Current.CopyInBlock) != MRI.getRegClassOrNull(Copy))
    return;
  assert(!ReplacedCopies.contains(Current.CopyInBlock) &&
         "Expected the earlier copy to be kept");
  ReplacedCopies[Copy] = Current.CopyInBlock;
  RedundantCopies.push_back(&MI);
}

/// Update \p Known with the effect of \p MI.
void RedundantWriteRemover::transfer(MachineInstr &MI, KnownValues &Known) {
  if (MI.isDebugInstr())
    return;
  for (const MachineOperand &MO : MI.all_defs())
    if (MO.getReg().isVirtual())
      Known.forgetValue(MO.getReg());
  if (std::optional<KnownValue> Write = getPlainWrite(MI)) {
    visitWrite(MI, *Write, Known);
    return;
  }
  if (isCopyOut(MI)) {
    visitCopyOut(MI, Known);
    return;
  }
  if (MI.isCall() || MI.isInlineAsm()) {
    Known.forgetAll();
    return;
  }
  Known.forgetModifiedBy(MI, TRI);
}

/// \return the values known at the end of \p MBB.
KnownValues RedundantWriteRemover::transferBlock(MachineBasicBlock &MBB) {
  KnownValues Known = getKnownAtEntry(MBB);
  for (MachineInstr &MI : MBB)
    transfer(MI, Known);
  Known.forgetCopiesInBlock();
  return Known;
}

/// \return the values known on entry to \p MBB: those known at the end of all
/// its predecessors walked so far.
KnownValues
RedundantWriteRemover::getKnownAtEntry(const MachineBasicBlock &MBB) const {
  KnownValues Known;
  // Nothing is known on entry to the function.
  if (&MBB == &MF.front())
    return Known;
  bool First = true;
  for (const MachineBasicBlock *Pred : MBB.predecessors()) {
    // A predecessor not walked yet, through a back edge, is ignored. The
    // solver walks again until nothing changes.
    auto It = KnownAtExit.find(Pred);
    if (It == KnownAtExit.end())
      continue;
    if (First)
      Known = It->second;
    else
      Known.meet(It->second);
    First = false;
  }
  return Known;
}

/// Walk the blocks until the values known at their ends do not change.
/// \return false if that takes more than MaxCtrlRegDataflowIterations walks.
bool RedundantWriteRemover::solve() {
  for (unsigned Walk = 0; Walk < MaxCtrlRegDataflowIterations; ++Walk) {
    bool Changed = false;
    for (MachineBasicBlock *MBB : RPOT) {
      KnownValues Known = transferBlock(*MBB);
      auto [It, Inserted] = KnownAtExit.try_emplace(MBB, Known);
      if (!Inserted && It->second == Known)
        continue;
      It->second = std::move(Known);
      Changed = true;
    }
    if (!Changed)
      return true;
  }
  return false;
}

/// Walk the blocks once more, from the values known at their entries, and
/// record the redundant writes and copies.
void RedundantWriteRemover::collectRedundant() {
  Recording = true;
  for (MachineBasicBlock *MBB : RPOT)
    transferBlock(*MBB);
}

/// Erase the redundant writes and copies.
bool RedundantWriteRemover::rewrite() {
  for (MachineInstr *MI : RedundantWrites) {
    LLVM_DEBUG(dbgs() << "Erasing redundant " << *MI);
    MI->eraseFromParent();
  }
  for (MachineInstr *MI : RedundantCopies) {
    LLVM_DEBUG(dbgs() << "Erasing redundant " << *MI);
    MI->eraseFromParent();
  }
  for (const auto &[Copy, Earlier] : ReplacedCopies) {
    LLVM_DEBUG(dbgs() << "Replacing " << printReg(Copy, &TRI) << " by "
                      << printReg(Earlier, &TRI) << '\n');
    MRI.replaceRegWith(Copy, Earlier);
    MRI.clearKillFlags(Earlier);
  }
  NumRedundantWrites += RedundantWrites.size();
  NumReusedCopies += ReplacedCopies.size();
  return !RedundantWrites.empty() || !RedundantCopies.empty();
}

bool RedundantWriteRemover::run() {
  if (!solve()) {
    LLVM_DEBUG(dbgs() << "Tracking control and status register values within "
                         "blocks only\n");
    ++NumBlockLocalFunctions;
    // With nothing known at the end of any block, nothing is known at the
    // entry of any block either.
    KnownAtExit.clear();
  }
  collectRedundant();
  return rewrite();
}

bool llvm::removeRedundantCtrlRegWrites(MachineFunction &MF) {
  return RedundantWriteRemover(MF).run();
}
