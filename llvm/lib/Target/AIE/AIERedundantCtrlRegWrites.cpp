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
#include "llvm/ADT/SmallVector.h"
#include "llvm/ADT/Statistic.h"
#include "llvm/CodeGen/MachineBasicBlock.h"
#include "llvm/CodeGen/MachineFunction.h"
#include "llvm/CodeGen/MachineInstr.h"
#include "llvm/CodeGen/MachineRegisterInfo.h"
#include "llvm/CodeGen/TargetRegisterInfo.h"
#include "llvm/Support/Debug.h"
#include <optional>
#include <utility>
#include <variant>

using namespace llvm;

#define DEBUG_TYPE "aie-redundant-ctrl-reg-writes"

STATISTIC(NumRedundantWrites,
          "Number of redundant writes of control and status registers");
STATISTIC(NumReusedCopies, "Number of copies out of control and status "
                           "registers replaced by earlier ones");

namespace {

/// An opcode and the immediate that it moves. Opcodes extend immediates
/// differently, e.g. MOVX sign-extends 5 bits.
using MovedImm = std::pair<unsigned, int64_t>;

/// Stands for the contents of a register: the immediate or virtual register
/// last written into it, or the first copy out of it if that is unknown.
/// - The same value means the same contents, but only in the same register:
///   each keeps only some bits of what is written into it.
/// - The def of a virtual register dominates the points where it is a value, so
///   a loop does not redefine it in between.
using RegValue = std::variant<Register, MovedImm>;

/// What is known about a register at a point.
struct RegFact {
  RegValue Value;
  /// A copy out of the register that still has its exact contents, if any. It
  /// dominates the rest of the block, and replaces the later copies there.
  Register Holder;
};

using RegFacts = SmallDenseMap<MCRegister, RegFact, 8>;

class RedundantRegWriteRemover {
public:
  RedundantRegWriteRemover(MachineFunction &MF)
      : MF(MF), MRI(MF.getRegInfo()), TRI(*MRI.getTargetRegisterInfo()) {
    assert(MRI.isSSA() && "Expected SSA");
  }

  bool run();

private:
  bool isTracked(Register Reg) const {
    return Reg.isPhysical() && TRI.isSimplifiableReservedReg(Reg) &&
           range_size(TRI.regunits(Reg)) == 1;
  }

  Register getFinalReg(Register Reg) const {
    auto It = Reuse.find(Reg);
    return It == Reuse.end() ? Reg : It->second;
  }

  std::optional<RegFact> getWrite(const MachineInstr &MI) const;
  bool visitWrite(MachineInstr &MI, RegFacts &Facts);
  bool visitCopyOut(MachineInstr &MI, RegFacts &Facts);
  void transfer(MachineInstr &MI, RegFacts &Facts);
  bool rewrite();

  MachineFunction &MF;
  MachineRegisterInfo &MRI;
  const TargetRegisterInfo &TRI;
  /// The register that each virtual register was copied out of, and the value
  /// it had: writing the copy back restores that value.
  DenseMap<Register, std::pair<MCRegister, RegValue>> ReadValues;
  SmallVector<MachineInstr *, 16> RedundantWrites;
  /// The redundant copies, and the holders that replace them.
  DenseMap<Register, Register> Reuse;
};

} // end anonymous namespace

static bool isPlainMove(const MachineInstr &MI) {
  return (MI.isCopy() || MI.isMoveImmediate()) &&
         MI.getNumExplicitDefs() == 1 && MI.getNumOperands() == 2;
}

/// \return the value that \p MI moves into a whole register, if that is all it
/// does.
static std::optional<RegValue> getMovedValue(const MachineInstr &MI) {
  if (!isPlainMove(MI) || MI.getOperand(0).getSubReg())
    return std::nullopt;
  const MachineOperand &Src = MI.getOperand(1);
  if (MI.isCopy() && Src.getReg().isVirtual() && !Src.getSubReg())
    return Src.getReg();
  if (MI.isMoveImmediate() && Src.isImm() && !MI.hasUnmodeledSideEffects())
    return MovedImm(MI.getOpcode(), Src.getImm());
  return std::nullopt;
}

template <typename PredT>
static void eraseFactsIf(RegFacts &Facts, PredT Pred) {
  SmallVector<MCRegister, 8> Erased;
  for (const auto &[Reg, Fact] : Facts)
    if (Pred(Reg, Fact))
      Erased.push_back(Reg);
  for (const MCRegister Reg : Erased)
    Facts.erase(Reg);
}

std::optional<RegFact>
RedundantRegWriteRemover::getWrite(const MachineInstr &MI) const {
  const Register Dst = MI.getOperand(0).getReg();
  const std::optional<RegValue> Value = getMovedValue(MI);
  if (!Value || !isTracked(Dst))
    return std::nullopt;
  if (const Register *Src = std::get_if<Register>(&*Value))
    if (auto It = ReadValues.find(*Src);
        It != ReadValues.end() && It->second.first == Dst.asMCReg())
      return RegFact{It->second.second, getFinalReg(*Src)};
  return RegFact{*Value, Register()};
}

bool RedundantRegWriteRemover::visitWrite(MachineInstr &MI, RegFacts &Facts) {
  const std::optional<RegFact> Write = getWrite(MI);
  if (!Write)
    return false;
  auto [It, Inserted] = Facts.try_emplace(MI.getOperand(0).getReg(), *Write);
  RegFact &Fact = It->second;
  if (Inserted || Fact.Value != Write->Value) {
    Fact = *Write;
    return true;
  }
  if (!Fact.Holder)
    Fact.Holder = Write->Holder;
  RedundantWrites.push_back(&MI);
  return true;
}

bool RedundantRegWriteRemover::visitCopyOut(MachineInstr &MI, RegFacts &Facts) {
  const MachineOperand &Dst = MI.getOperand(0);
  const MachineOperand &Src = MI.getOperand(1);
  if (!MI.isCopy() || !Dst.getReg().isVirtual() || Dst.getSubReg() ||
      Src.getSubReg() || !isTracked(Src.getReg()))
    return false;
  const Register Copy = Dst.getReg();
  const MCRegister Reg = Src.getReg();
  RegFact &Fact =
      Facts.try_emplace(Reg, RegFact{Copy, Register()}).first->second;
  ReadValues[Copy] = {Reg, Fact.Value};
  if (!Fact.Holder) {
    Fact.Holder = Copy;
  } else if (MRI.getRegClassOrNull(Fact.Holder) ==
             MRI.getRegClassOrNull(Copy)) {
    assert(!Reuse.contains(Fact.Holder) && "Expected the holder to be kept");
    Reuse[Copy] = Fact.Holder;
  }
  return true;
}

void RedundantRegWriteRemover::transfer(MachineInstr &MI, RegFacts &Facts) {
  if (MI.isDebugInstr())
    return;
  if (isPlainMove(MI) && (visitWrite(MI, Facts) || visitCopyOut(MI, Facts)))
    return;
  if (MI.isCall() || MI.isInlineAsm()) {
    Facts.clear();
    return;
  }
  eraseFactsIf(Facts, [&](MCRegister Reg, const RegFact &) {
    return MI.modifiesRegister(Reg, &TRI);
  });
}

bool RedundantRegWriteRemover::rewrite() {
  for (MachineInstr *MI : RedundantWrites) {
    LLVM_DEBUG(dbgs() << "Erasing redundant " << *MI);
    MI->eraseFromParent();
  }
  for (const auto &[Copy, Holder] : Reuse) {
    LLVM_DEBUG(dbgs() << "Replacing " << printReg(Copy, &TRI) << " by "
                      << printReg(Holder, &TRI) << '\n');
    MRI.getVRegDef(Copy)->eraseFromParent();
    MRI.replaceRegWith(Copy, Holder);
    MRI.clearKillFlags(Holder);
  }
  NumRedundantWrites += RedundantWrites.size();
  NumReusedCopies += Reuse.size();
  return !RedundantWrites.empty() || !Reuse.empty();
}

bool RedundantRegWriteRemover::run() {
  for (MachineBasicBlock &MBB : MF) {
    RegFacts Facts;
    for (MachineInstr &MI : MBB)
      transfer(MI, Facts);
  }
  return rewrite();
}

bool llvm::removeRedundantCtrlRegWrites(MachineFunction &MF) {
  return RedundantRegWriteRemover(MF).run();
}
