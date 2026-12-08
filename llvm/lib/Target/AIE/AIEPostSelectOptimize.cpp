//=== AIEPostSelectOptimize.cpp ----------------------------------------===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2024-2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//
/// \file
/// This pass does post-instruction-selection optimizations in the GlobalISel
/// pipeline, before the rest of codegen runs.
//
// More specifically, it erases redundant copies
// We have 2 cases of such copies.
// 1. Identity copies (assignments to self).
// See Test 1 : "crfpmask_multiple" func in
// CodeGen/AIE/aie2/GlobalISel/post-select-optimize-erase-physregs.mir
// E.g. Transform -
// %0 = COPY $crsat               |   |    |   %0 = COPY $crsat
// $crsat = COPY %0               |   |    |   ---------------------------
// %1 = opcode implicit $crsat    |   |    |   %1 = opcode implicit $crsat
// $crsat = COPY %0               |   |    |   ---------------------------
// %2 = opcode implicit $crsat    |   |    |   %2 = opcode implicit $crsat
// %10 = COPY $crsat              |-> to ->|   %10 = COPY $crsat
// $crsat = COPY %10              |   |    |   ---------------------------
// %3 = opcode implicit $crsat    |   |    |   %3 = opcode implicit $crsat
// $crsat = COPY %0               |   |    |   ---------------------------
// %4 = opcode implicit $crsat    |   |    |   %4 = opcode implicit $crsat
//

#include "AIEBaseInstrInfo.h"
#include "AIEBaseRegisterBankInfo.h"
#include "AIEBaseRegisterInfo.h"
#include "AIECombinerHelper.h"
#include "Utils/AIELoopUtils.h"
#include "llvm/ADT/DenseMap.h"
#include "llvm/ADT/DepthFirstIterator.h"
#include "llvm/ADT/PostOrderIterator.h"
#include "llvm/ADT/SmallPtrSet.h"
#include "llvm/ADT/Statistic.h"
#include "llvm/CodeGen/GlobalISel/Utils.h"
#include "llvm/CodeGen/MachineBasicBlock.h"
#include "llvm/CodeGen/MachineDominators.h"
#include "llvm/CodeGen/MachineFunctionPass.h"
#include "llvm/CodeGen/MachineInstr.h"
#include "llvm/CodeGen/MachineInstrBuilder.h"
#include "llvm/CodeGen/MachineModuleInfo.h"
#include "llvm/CodeGen/MachineOperand.h"
#include "llvm/CodeGen/MachineRegisterInfo.h"
#include "llvm/CodeGen/TargetInstrInfo.h"
#include "llvm/CodeGen/TargetPassConfig.h"
#include "llvm/IR/GlobalValue.h"
#include "llvm/Support/Debug.h"
#include "llvm/Support/ErrorHandling.h"
#include <optional>
#include <variant>

using namespace llvm;

#define DEBUG_TYPE "aie-post-select-optimize"

STATISTIC(NumRedundantWrites,
          "Number of redundant writes of control and status registers");
STATISTIC(NumReusedCopies, "Number of copies out of control and status "
                           "registers replaced by earlier ones");
STATISTIC(NumBlockLocalFunctions,
          "Number of functions whose control and status register values are "
          "only tracked within blocks");

static cl::opt<bool>
    EnablePostSelectOptimize("aie-post-select-opt", cl::Hidden, cl::init(true),
                             cl::desc("Enable post select optimize."));

static cl::opt<bool> Assume4xLoadReadOnlyData(
    "assume-4xload-ro-data", cl::Hidden, cl::init(true),
    cl::desc("Assumes that the 4x load instructions access read-only data"));

static cl::opt<unsigned> MaxCtrlRegDataflowIterations(
    "aie-ctrl-reg-max-dataflow-iterations", cl::Hidden, cl::init(64),
    cl::desc("Only track the values of control and status registers within "
             "blocks if tracking them across blocks takes more dataflow "
             "iterations"));

namespace {

struct MovedImm {
  unsigned Opcode;
  int64_t Imm;

  bool operator==(const MovedImm &Other) const {
    return Opcode == Other.Opcode && Imm == Other.Imm;
  }
  bool operator!=(const MovedImm &Other) const { return !(*this == Other); }
};

using RegValue = std::variant<Register, MovedImm>;

struct RegFact {
  RegValue Value;
  Register Holder;

  bool operator==(const RegFact &Other) const {
    return Value == Other.Value && Holder == Other.Holder;
  }
  bool operator!=(const RegFact &Other) const { return !(*this == Other); }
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
  bool stepWrite(MachineInstr &MI, RegFacts &Facts);
  bool stepCopyOut(MachineInstr &MI, RegFacts &Facts);
  void step(MachineInstr &MI, RegFacts &Facts);
  RegFacts getFactsIn(const MachineBasicBlock &MBB, bool Global) const;
  bool walk(ReversePostOrderTraversal<MachineFunction *> &RPOT, bool Global);

  MachineFunction &MF;
  MachineRegisterInfo &MRI;
  const TargetRegisterInfo &TRI;
  DenseMap<const MachineBasicBlock *, RegFacts> Out;
  DenseMap<Register, std::pair<MCRegister, RegValue>> ReadValues;
  SmallVector<MachineInstr *, 16> ToErase;
  DenseMap<Register, Register> Reuse;
};

class AIEPostSelectOptimize : public MachineFunctionPass {
public:
  static char ID;
  AIEPostSelectOptimize();
  StringRef getPassName() const override { return "AIE Post Select Optimizer"; }
  bool runOnMachineFunction(MachineFunction &MF) override;
  void getAnalysisUsage(AnalysisUsage &AU) const override;
};
} // end anonymous namespace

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

std::optional<RegFact>
RedundantRegWriteRemover::getWrite(const MachineInstr &MI) const {
  const MachineOperand &Dst = MI.getOperand(0);
  if (Dst.getSubReg() || !isTracked(Dst.getReg()))
    return std::nullopt;
  if (std::optional<MovedImm> Imm = getMovedImm(MI))
    return RegFact{*Imm, Register()};
  const MachineOperand &Src = MI.getOperand(1);
  if (!MI.isCopy() || !Src.getReg().isVirtual() || Src.getSubReg())
    return std::nullopt;
  if (auto It = ReadValues.find(Src.getReg());
      It != ReadValues.end() && It->second.first == Dst.getReg().asMCReg())
    return RegFact{It->second.second, getFinalReg(Src.getReg())};
  return RegFact{Src.getReg(), Register()};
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

static void meetFacts(RegFacts &Facts, const RegFacts &Other) {
  eraseFactsIf(Facts, [&](MCRegister Reg, const RegFact &Fact) {
    auto It = Other.find(Reg);
    return It == Other.end() || It->second.Value != Fact.Value;
  });
}

static void killVRegDef(RegFacts &Facts, Register VReg) {
  eraseFactsIf(Facts, [&](MCRegister, const RegFact &Fact) {
    return Fact.Value == RegValue(VReg);
  });
}

RegFacts RedundantRegWriteRemover::getFactsIn(const MachineBasicBlock &MBB,
                                              bool Global) const {
  RegFacts In;
  if (!Global || &MBB == &MF.front())
    return In;
  bool First = true;
  for (const MachineBasicBlock *Pred : MBB.predecessors()) {
    auto It = Out.find(Pred);
    if (It == Out.end())
      continue;
    if (First)
      In = It->second;
    else
      meetFacts(In, It->second);
    First = false;
  }
  return In;
}

bool RedundantRegWriteRemover::stepWrite(MachineInstr &MI, RegFacts &Facts) {
  const std::optional<RegFact> Write = getWrite(MI);
  if (!Write)
    return false;
  auto [It, Inserted] = Facts.try_emplace(MI.getOperand(0).getReg(), *Write);
  if (Inserted)
    return true;
  RegFact &Fact = It->second;
  if (Fact.Value != Write->Value) {
    Fact = *Write;
    return true;
  }
  if (!Fact.Holder)
    Fact.Holder = Write->Holder;
  ToErase.push_back(&MI);
  return true;
}

bool RedundantRegWriteRemover::stepCopyOut(MachineInstr &MI, RegFacts &Facts) {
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
    return true;
  }
  if (MRI.getRegClassOrNull(Fact.Holder) == MRI.getRegClassOrNull(Copy)) {
    assert(!Reuse.contains(Fact.Holder) && "Expected the holder to be kept");
    Reuse[Copy] = Fact.Holder;
    ToErase.push_back(&MI);
  }
  return true;
}

void RedundantRegWriteRemover::step(MachineInstr &MI, RegFacts &Facts) {
  if (MI.isDebugInstr())
    return;
  for (const MachineOperand &MO : MI.all_defs())
    if (MO.getReg().isVirtual())
      killVRegDef(Facts, MO.getReg());
  if (isPlainMove(MI) && (stepWrite(MI, Facts) || stepCopyOut(MI, Facts)))
    return;
  if (MI.isCall() || MI.isInlineAsm()) {
    Facts.clear();
    return;
  }
  eraseFactsIf(Facts, [&](MCRegister Reg, const RegFact &) {
    return MI.modifiesRegister(Reg, &TRI);
  });
}

bool RedundantRegWriteRemover::walk(
    ReversePostOrderTraversal<MachineFunction *> &RPOT, bool Global) {
  ReadValues.clear();
  ToErase.clear();
  Reuse.clear();
  bool Changed = false;
  for (MachineBasicBlock *MBB : RPOT) {
    RegFacts Facts = getFactsIn(*MBB, Global);
    for (MachineInstr &MI : *MBB)
      step(MI, Facts);
    if (!Global)
      continue;
    for (auto &[Reg, Fact] : Facts)
      Fact.Holder = Register();
    auto [It, Inserted] = Out.try_emplace(MBB, Facts);
    if (!Inserted && It->second == Facts)
      continue;
    It->second = std::move(Facts);
    Changed = true;
  }
  return Changed;
}

bool RedundantRegWriteRemover::run() {
  ReversePostOrderTraversal<MachineFunction *> RPOT(&MF);
  unsigned Iterations = 0;
  while (Iterations < MaxCtrlRegDataflowIterations &&
         walk(RPOT, /*Global=*/true))
    ++Iterations;
  if (Iterations == MaxCtrlRegDataflowIterations) {
    LLVM_DEBUG(dbgs() << "Tracking control and status register values within "
                         "blocks only\n");
    ++NumBlockLocalFunctions;
    walk(RPOT, /*Global=*/false);
  }
  for (MachineInstr *MI : ToErase) {
    LLVM_DEBUG(dbgs() << "Erasing redundant " << *MI);
    MI->eraseFromParent();
  }
  for (const auto &[Copy, Holder] : Reuse) {
    LLVM_DEBUG(dbgs() << "Replacing " << printReg(Copy, &TRI) << " by "
                      << printReg(Holder, &TRI) << '\n');
    MRI.replaceRegWith(Copy, Holder);
    MRI.clearKillFlags(Holder);
  }
  NumReusedCopies += Reuse.size();
  NumRedundantWrites += ToErase.size() - Reuse.size();
  return !ToErase.empty();
}

void AIEPostSelectOptimize::getAnalysisUsage(AnalysisUsage &AU) const {
  AU.addRequired<TargetPassConfig>();
  AU.addRequired<MachineModuleInfoWrapperPass>();
  AU.setPreservesCFG();
}

AIEPostSelectOptimize::AIEPostSelectOptimize() : MachineFunctionPass(ID) {
  initializeAIEPostSelectOptimizePass(*PassRegistry::getPassRegistry());
}

/// Collect all the subregs used by a chain of INSERT_SUBREG instructions.
std::map<int, Register> collectSubregsChain(const MachineInstr &MI) {
  const MachineRegisterInfo &MRI = MI.getMF()->getRegInfo();
  std::map<int, Register> Subregs;

  // Recursively traverse INSERT_SUBREG chains in a same MBB.
  // E.g. %5:vec512 = INSERT_SUBREG %0, %1, %subreg.sub_256_hi
  //      %6:vec512 = INSERT_SUBREG %5, %2, %subreg.sub_256_lo
  std::function<void(const MachineInstr &)> Impl = [&](const MachineInstr &MI) {
    if (MI.getOpcode() == TargetOpcode::REG_SEQUENCE) {
      // The source of the INSERT_SUBREG chain is a REG_SEQUENCE. Collect all
      // its subregs.
      for (unsigned OpIdx = 1; OpIdx < MI.getNumOperands(); OpIdx += 2) {
        Subregs.try_emplace(MI.getOperand(OpIdx + 1).getImm(),
                            MI.getOperand(OpIdx).getReg());
      }
      return;
    }

    // Recursively follow INSERT_SUBREG chain
    assert(MI.getOpcode() == TargetOpcode::INSERT_SUBREG);
    Subregs.try_emplace(MI.getOperand(3).getImm(), MI.getOperand(2).getReg());
    MachineInstr &SrcMI = *MRI.getVRegDef(MI.getOperand(1).getReg());
    if (SrcMI.getParent() == MI.getParent() &&
        (SrcMI.getOpcode() == TargetOpcode::INSERT_SUBREG ||
         SrcMI.getOpcode() == TargetOpcode::REG_SEQUENCE))
      Impl(SrcMI);
  };

  Impl(MI);
  return Subregs;
}

SmallSet<int, 8> getMapKeys(const std::map<int, Register> &Map) {
  SmallSet<int, 8> Keys;
  for (const auto &[Key, Value] : Map)
    Keys.insert(Key);
  return Keys;
}

/// Look for INSERT_SUBREG that can be rewritten as REG_SEQUENCE
bool combineINSERT_SUBREG(MachineBasicBlock &MBB) {
  const MachineRegisterInfo &MRI = MBB.getParent()->getRegInfo();
  const TargetInstrInfo &TII = *MBB.getParent()->getSubtarget().getInstrInfo();
  auto &TRI =
      *static_cast<const AIEBaseRegisterInfo *>(MRI.getTargetRegisterInfo());
  bool Changed = false;

  for (MachineInstr &MI : make_early_inc_range(reverse(MBB))) {
    if (MI.getOpcode() != TargetOpcode::INSERT_SUBREG)
      continue;
    std::map<int, Register> Subregs = collectSubregsChain(MI);
    Register DstReg = MI.getOperand(0).getReg();
    const TargetRegisterClass *DstRC = MRI.getRegClass(DstReg);

    // Skip MI if it isn't a chain of INSERT_SUBREG that can be rewritten as
    // a REG_SEQUENCE instruction.
    if (Subregs.empty() ||
        getMapKeys(Subregs) != TRI.getCoveringSubRegs(*DstRC))
      continue;

    MachineInstrBuilder MIB = BuildMI(
        MBB, MI, MI.getDebugLoc(), TII.get(TargetOpcode::REG_SEQUENCE), DstReg);
    for (const auto &[SubregIdx, Reg] : Subregs) {
      MIB.addReg(Reg).addImm(SubregIdx);
    }
    MI.eraseFromParent();
    Changed = true;
  }

  return Changed;
}

/// This function takes one REG_SEQUENCE MI as the main parameter.
/// Then, the consumer of this instruction is analyzed to see if it
/// is a load (LoadUses), then its inputs will be mapped back to MI.
/// For example:
///   A = REG_SEQUENCE (x, y) <- analyzed MI
///   ??<data> ??<ptr> = LOAD (??, A)
/// Will result in:
///   LoadUses[x] = MI;
///   LoadUses[y] = MI;
/// Alternatively, if MI is used by a store, we simply add MI
/// parameters to the NonLoadUses set. We call this set as NonLoadUses
/// because it can also catch other situations, like PADDs for example.
/// Note that we use an asymmetric tracking because we plan to duplicate
/// registers for load uses, keeping stores with the original registers. Also,
/// note that an input register (used in REG_SEQUENCE) will  only be considered
/// for duplication (for load) if it is defined outside the current basic block.
/// This last rule is important to not create a worst scenario for the
/// coalescer.
static void collectIteratorComponentsUsage(
    MachineInstr &MI, const Register DstReg,
    DenseMap<Register, SmallPtrSet<MachineInstr *, 8>> &LoadUses,
    SmallSet<Register, 8> &NonLoadUses, MachineRegisterInfo &MRI) {

  // Take first-use instruction, that will be only one due to the
  // way we lower addressing register's use:
  // A  =  REG_SEQUENCE __
  // __ =  LOAD/STORE (__, A)
  MachineInstr *UseMI = MRI.use_begin(DstReg)->getParent();

  for (auto &Operand : MI.operands()) {
    // Ignore first operand (def.).
    if (!Operand.isReg() || Operand.getReg() == DstReg)
      continue;

    const Register Reg = Operand.getReg();
    MachineInstr *DefMI = MRI.getUniqueVRegDef(Reg);

    // Ignore internal definitions (same MBB).
    if (DefMI && DefMI->getParent() == MI.getParent())
      continue;

    if (UseMI->mayLoad())
      LoadUses[Reg].insert(&MI);
    else
      NonLoadUses.insert(Reg);
  }
}

/// This function does the real duplication. We can consider the following
/// example, where we can see how the code is changed:
///  bb.0.entry:
///  successors: %bb.1
///  liveins: $p0, $p1, $r0
///    ???
///    %2:em = MOV_PD_imm10_pseudo 10
///    + %new2:em PseudoMove %2
///    %3:edn = MOV_PD_imm10_pseudo 12
///    + %new3:edn PseudoMove %3
///    %4:edj = MOV_PD_imm10_pseudo 14
///    + %new4:edj PseudoMove %4
///    LoopStart ???
///    PseudoJ_jump_imm %bb.1
///  bb.1:
///  successors: %bb.1, ???
///    - %7:ed = REG_SEQUENCE %2, %subreg.sub_mod,
///    -         %3, %subreg.sub_dim_size, %4, %subreg.sub_dim_stride,
///    -         ???, %subreg.sub_dim_count
///    + %7:ed = REG_SEQUENCE %new2, %subreg.sub_mod,
///    +         %new3, %subreg.sub_dim_size, %new4, %subreg.sub_dim_stride,
///    +         ???, %subreg.sub_dim_count
///    ???, ???, ??? = VLDA_2D_dmw_lda_w ???, %7
///    %11:ed = REG_SEQUENCE %2, %subreg.sub_mod,
///             %3, %subreg.sub_dim_size, %4, %subreg.sub_dim_stride,
///             ???, %subreg.sub_dim_count
///    ???, ??? = VST_2D_dmw_sts_w ???, ???, %11
///    PseudoLoopEnd <mcsymbol .L_LEnd11>, %bb.1
///    PseudoJ_jump_imm ???
static bool tryToDuplicateLoadUse(
    DenseMap<Register, SmallPtrSet<MachineInstr *, 8>> &LoadUses,
    SmallSet<Register, 8> &NonLoadUses, MachineRegisterInfo &MRI,
    const AIEBaseInstrInfo *TII, const AIEBaseRegisterInfo *TRI,
    const AIEBaseRegisterBankInfo *RBI) {

  bool Changed = false;
  for (auto &RegMILoad : LoadUses) {
    const Register Reg = RegMILoad.first;
    if (!NonLoadUses.contains(Reg))
      continue;

    // Used by both loads and stores. We will duplicate for
    // load use.
    MachineInstr *DefReg = MRI.getUniqueVRegDef(Reg);

    MachineBasicBlock::iterator InsertPoint = DefReg->getIterator();
    Register DstReg = MRI.createVirtualRegister(MRI.getRegClass(Reg));
    // Here we cannot use COPY, because Machine CSE will run
    // PerformTrivialCopyPropagation and our work will disappear.
    // smoothly.
    MachineInstr *MI =
        BuildMI(*DefReg->getParent(), ++InsertPoint, DefReg->getDebugLoc(),
                TII->get(TII->getPseudoMoveOpcode()), DstReg)
            .addReg(Reg);

    // AIE's PseudoMove instruction takes compound register classes which
    // contains registers of different sizes. We need to use the right classes
    // to avoid the MachineVerifier complaining about mismatching sizes.
    constrainSelectedInstRegOperands(*MI, *TII, *TRI, *RBI);

    for (MachineInstr *UseMI : RegMILoad.second) {
      for (auto &Operand : UseMI->operands()) {
        if (Operand.isReg() && Operand.getReg() == Reg)
          Operand.setReg(DstReg);
      }
    }
    Changed = true;
  }
  return Changed;
}

/// This optimization prevents the coalescing and copy propagation of
/// Addressing registers in loops with shared descriptors for load and stores.
//  This is important to avoid unnecessary COPYs of such descriptors when
//  they are coalesced.
bool duplicateAdressingRegs(MachineBasicBlock &MBB, MachineRegisterInfo &MRI) {

  const TargetSubtargetInfo &ST = MBB.getParent()->getSubtarget();
  const AIEBaseInstrInfo *TII =
      static_cast<const AIEBaseInstrInfo *>(ST.getInstrInfo());
  const AIEBaseRegisterInfo *TRI =
      static_cast<const AIEBaseRegisterInfo *>(ST.getRegisterInfo());
  const AIEBaseRegisterBankInfo *RBI =
      static_cast<const AIEBaseRegisterBankInfo *>(ST.getRegBankInfo());

  assert(TII->getPseudoMoveOpcode() &&
         "Target must have a PseudoMove instruction");

  // We consider only loops here.
  if (!AIELoopUtils::isSingleMBBLoop(&MBB))
    return false;

  DenseMap<Register, SmallPtrSet<MachineInstr *, 8>> LoadUses;
  SmallSet<Register, 8> NonLoadUses;
  const TargetRegisterClass *Iter2DRC = TRI->get2DIteratorRegClass();
  const TargetRegisterClass *Iter3DRC = TRI->get3DIteratorRegClass();

  // The first part, collect interesting cases.
  for (MachineInstr &MI : MBB) {
    if (MI.getOpcode() != TargetOpcode::REG_SEQUENCE)
      continue;

    const Register DstReg = MI.getOperand(0).getReg();
    const TargetRegisterClass *RC = MRI.getRegClass(DstReg);

    if (RC != Iter2DRC && RC != Iter3DRC)
      continue;

    collectIteratorComponentsUsage(MI, DstReg, LoadUses, NonLoadUses, MRI);
  }

  // The second part, filter the real useful cases,
  // registers used in both load and stores (or non load uses).
  // Then duplicate those registers.
  return tryToDuplicateLoadUse(LoadUses, NonLoadUses, MRI, TII, TRI, RBI);
}

using Operation = AIEBaseInstrInfo::AbstractOp::OperationType;
using AbstractOp = AIEBaseInstrInfo::AbstractOp;
using OptionalOp = std::optional<AbstractOp>;

// Verify if an instruction has a GlobalValue (GV) as operand. In case of
// true result, add such GV to the GVSet. Under some circumstances, such
// GV operand can also be virtually retrieved.
bool hasGlobalValue(MachineInstr *MI, SmallPtrSet<const Value *, 4> &GVSet,
                    MachineRegisterInfo &MRI) {

  MI = getDefIgnoringCopiesAndBitcasts(MI->getOperand(1).getReg(), MRI);

  // We need an instruction that explicitly moves a global
  // to a register (move immediate).
  if (MI->isMoveImmediate()) {
    const MachineOperand *MO = MI->uses().begin();

    if (MO->isGlobal()) {
      GVSet.insert(MO->getGlobal());
      return true;
    }
  }

  if (!Assume4xLoadReadOnlyData)
    return false;

  // In the context of memory access, we cannot definitively determine the
  // original value beyond this point (it may reside in another CU, for
  // example). However, since the affected instructions are intended for
  // accessing read-only tables, we can optimistically assign a common
  // artificial value that symbolizes a fictional global variable. Be mindful
  // that if these instructions are used to access read/write data or exceed the
  // bounds of the allocated table, the behavior will be undefined.
  //
  // Furthermore, we can address two additional scenarios:
  // 1. Loading the pointer from an external source.
  // 2. Copying the pointer from a physical register.
  // By limiting our focus in this manner, we streamline the search space to a
  // well-known structure.
  if (!MI->mayLoad() && !MI->isCopy())
    return false;

  if (MI->isCopy() && !MI->getOperand(1).getReg().isPhysical())
    return false;

  // This is a transient variable that will be discarded in the end.
  Module &M = *MI->getMF()->getFunction().getParent();
  auto *GV = M.getOrInsertGlobal("__aie_common_lookup_table",
                                 PointerType::getUnqual(M.getContext()));

  GVSet.insert(GV);
  return true;
}

// Recognize BROADCAST (GLOBAL)
bool visitVBroadcast(const AbstractOp &VBroadcast, const AIEBaseInstrInfo *TII,
                     MachineRegisterInfo &MRI,
                     SmallPtrSet<const Value *, 4> &GVSet) {
  assert(VBroadcast.Type == Operation::VECTOR_BROADCAST &&
         "Wrong abstract operation.");
  return hasGlobalValue(MRI.getVRegDef(VBroadcast.ScalarSrcRegs[0]), GVSet,
                        MRI);
}

// Recognize SELECT ((SELECT | BROADCAST), ((SELECT | BROADCAST)))
bool visitVSelect(const AbstractOp &VSelect, const AIEBaseInstrInfo *TII,
                  MachineRegisterInfo &MRI,
                  SmallPtrSet<const Value *, 4> &GVSet) {

  assert(VSelect.Type == Operation::VECTOR_SELECT &&
         "Wrong abstract operation.");

  bool Success = true;
  for (const Register Reg : VSelect.VectorSrcRegs) {
    OptionalOp VOp = TII->parseAbstractOp(*MRI.getVRegDef(Reg));
    // We don't recognize this! Here we cannot have anything different
    // from SELECT or BROADCAST.
    if (!VOp)
      return false;
    if (VOp->Type == Operation::VECTOR_SELECT)
      Success &= visitVSelect(*VOp, TII, MRI, GVSet);
    else if (VOp->Type == Operation::VECTOR_BROADCAST)
      Success &= visitVBroadcast(*VOp, TII, MRI, GVSet);
    else
      return false;
  }

  return Success;
}

// Recognize ADD ((ADD | SELECT), Unknown)
bool visitAddressVector(const AbstractOp &VOp, const AIEBaseInstrInfo *TII,
                        MachineRegisterInfo &MRI,
                        SmallPtrSet<const Value *, 4> &GVSet) {

  if (VOp.Type == Operation::VECTOR_SELECT)
    return visitVSelect(VOp, TII, MRI, GVSet);
  if (VOp.Type != Operation::VECTOR_ADD)
    return false;

  return any_of(VOp.VectorSrcRegs, [&](Register SrcReg) {
    OptionalOp VOp = TII->parseAbstractOp(*MRI.getVRegDef(SrcReg));
    return VOp && visitAddressVector(*VOp, TII, MRI, GVSet);
  });
}

// Follow the chain up starting for ADD or directly from SELECT.
bool traverseVecPointerChain(Register Reg, SmallPtrSet<const Value *, 4> &GVSet,
                             const AIEBaseInstrInfo *TII,
                             MachineRegisterInfo &MRI) {
  const MachineInstr *MI = MRI.getVRegDef(Reg);
  // Skip through chains of virtual-register copies (including subregister
  // extracts) so we reach the defining operation.
  while (MI->isCopy() && MI->getOperand(1).getReg().isVirtual())
    MI = MRI.getVRegDef(MI->getOperand(1).getReg());

  OptionalOp VOp = TII->parseAbstractOp(*MI);
  if (!VOp)
    return false;

  return visitAddressVector(*VOp, TII, MRI, GVSet);
}

/// This optimization tries to propagate GlobalValues as MMO of load operations
/// when they are missing.
bool fixLoadMemOpInfo(MachineFunction &MF, MachineBasicBlock &MBB,
                      MachineRegisterInfo &MRI) {

  const TargetSubtargetInfo &ST = MBB.getParent()->getSubtarget();
  const AIEBaseInstrInfo *TII =
      static_cast<const AIEBaseInstrInfo *>(ST.getInstrInfo());

  bool Changed = false;

  for (MachineInstr &MI : MBB) {
    // Fast skip non-load operations.
    if (!MI.mayLoad())
      continue;

    OptionalOp VOp = TII->parseAbstractOp(MI);
    if (!VOp)
      continue;

    if (VOp->Type != Operation::VECTOR_XWAY_LOAD)
      continue;

    SmallPtrSet<const Value *, 4> GVSet;
    if (traverseVecPointerChain(VOp->VectorSrcRegs[0], GVSet, TII, MRI)) {
      // Add gathered GlobalValues as MMOs.
      for (auto GV : GVSet) {
        // As we only know the base pointer and nothing about the
        // result of the address calculation, we simply don't assume
        // size/alignment/offset, so we prevent AA from inferring wrong
        // information.
        MachineMemOperand *PtrLoadMMO = MF.getMachineMemOperand(
            MachinePointerInfo(GV), MachineMemOperand::MOLoad, LLT(), Align());
        MI.addMemOperand(MF, PtrLoadMMO);
        Changed = true;
      }
    }
  }
  return Changed;
}

// Replace the VST.FLUSH opcode with VST.FLUSH.CONV if it is chained with
// VST.PUSH.CONV. The CONV variant behaves identically to the normal variant but
// all actions are delayed by one pipeline stage.
bool modifyStoreFlush(MachineBasicBlock &MBB, MachineRegisterInfo &MRI) {
  const TargetInstrInfo *TII = MBB.getParent()->getSubtarget().getInstrInfo();
  const AIEBaseInstrInfo *AIEII = static_cast<const AIEBaseInstrInfo *>(TII);
  bool Changed = false;

  // Helper function to recursively update VST.FLUSH to VST.FLUSH.CONV
  std::function<void(const Register)> Impl = [&](const Register UseReg) {
    for (MachineInstr &UseMI : MRI.use_instructions(UseReg)) {
      std::optional<unsigned> StoreFlushConvOpcode =
          AIEII->getStoreFlushConvOpcode(UseMI.getOpcode());
      if (StoreFlushConvOpcode) {
        UseMI.setDesc(TII->get(*StoreFlushConvOpcode));
        Changed = true;
        // Update the opcode for the next dependent instruction in the chain
        const Register UseDstReg = UseMI.getOperand(0).getReg();
        Impl(UseDstReg);
      }
    }
  };

  for (MachineInstr &MI : MBB) {
    if (AIEII->isFifoStoreConvOpcode(MI.getOpcode())) {
      const Register DstReg = MI.getOperand(0).getReg();
      Impl(DstReg);
    }
  }

  return Changed;
}

/// True if every bit of virtual register Reg comes from an IMPLICIT_DEF.
static bool isFullyUndef(Register Reg, const MachineRegisterInfo &MRI,
                         unsigned Depth = 0) {
  if (!Reg.isVirtual() || Depth > 8)
    return false;

  const MachineInstr *Def = MRI.getVRegDef(Reg);
  if (!Def)
    return false;

  switch (Def->getOpcode()) {
  case TargetOpcode::IMPLICIT_DEF:
    return true;
  case TargetOpcode::COPY: {
    const MachineOperand &Src = Def->getOperand(1);
    return Src.isReg() && isFullyUndef(Src.getReg(), MRI, Depth + 1);
  }
  case TargetOpcode::REG_SEQUENCE:
    // REG_SEQUENCE operands: (dst, v0, sub0, v1, sub1, ...)
    for (unsigned I = 1, E = Def->getNumOperands(); I < E; I += 2) {
      if (!Def->getOperand(I).isReg() ||
          !isFullyUndef(Def->getOperand(I).getReg(), MRI, Depth + 1))
        return false;
    }
    return Def->getNumOperands() > 1;
  default:
    return false;
  }
}

/// If src2 of a VSHUFFLE is fully undef, rewrite it as an undef use of src1 so
/// register allocation does not assign an unrelated register to the don't-care
/// operand.
static bool foldUndefShuffleSrc(MachineBasicBlock &MBB,
                                MachineRegisterInfo &MRI) {
  const AIEBaseInstrInfo *TII = static_cast<const AIEBaseInstrInfo *>(
      MBB.getParent()->getSubtarget().getInstrInfo());
  bool Changed = false;

  for (MachineInstr &MI : MBB) {
    if (!TII->isVShuffle(MI.getOpcode()))
      continue;

    MachineOperand &S2 = MI.getOperand(2);
    if (!isFullyUndef(S2.getReg(), MRI))
      continue;

    MachineOperand &S1 = MI.getOperand(1);
    LLVM_DEBUG(dbgs() << "Folding undef shuffle src2 into undef src1: ";
               MI.dump());
    S2.setReg(S1.getReg());
    S2.setIsUndef(true);
    S2.setIsKill(false);
    Changed = true;
  }

  return Changed;
}

static bool combineSubRegCopyToSuperregCopy(MachineBasicBlock &MBB,
                                            MachineRegisterInfo &MRI) {
  const TargetInstrInfo *TII = MBB.getParent()->getSubtarget().getInstrInfo();
  auto &TRI =
      *static_cast<const AIEBaseRegisterInfo *>(MRI.getTargetRegisterInfo());
  bool Changed = false;

  for (MachineInstr &MI : make_early_inc_range(reverse(MBB))) {
    if (!MI.isRegSequence())
      continue;

    LLVM_DEBUG(llvm::dbgs() << "SubregCopyToSuperRegCopy visiting ");
    LLVM_DEBUG(MI.dump());
    Register CommonSrcReg;
    // TODO: We may want to check that the list covers the whole superregister
    // lest we run the risk of replacing an undefined register with the defined
    // source subreg.
    for (unsigned I = 1; I < MI.getNumExplicitOperands(); I += 2) {

      const Register SrcReg = MI.getOperand(I).getReg();
      const unsigned SubRegIdx = MI.getOperand(I + 1).getImm();

      auto *SubRegDef = MRI.getVRegDef(SrcReg);
      if (!SubRegDef || !SubRegDef->isCopy()) {
        LLVM_DEBUG(llvm::dbgs() << "Src has no def or is not a COPY. Skip\n");
        CommonSrcReg = {};
        break;
      }

      if (!SubRegDef->getOperand(1).getSubReg()) {
        LLVM_DEBUG(llvm::dbgs() << "Src COPY is not a subreg COPY. Skip\n");
        CommonSrcReg = {};
        break;
      }

      const unsigned SrcSubRegIdx = SubRegDef->getOperand(1).getSubReg();

      if (SubRegIdx != SrcSubRegIdx) {
        LLVM_DEBUG(llvm::dbgs() << "SubReg indexes are not the same. Skip\n");
        CommonSrcReg = {};
        break;
      }

      Register SubRegCopySrc = SubRegDef->getOperand(1).getReg();
      if (CommonSrcReg && SubRegCopySrc != CommonSrcReg) {
        LLVM_DEBUG(llvm::dbgs()
                   << "REG_SEQUENCE from different sources. Skip\n");
        CommonSrcReg = {};
        break;
      }
      CommonSrcReg = SubRegCopySrc;
    }

    if (CommonSrcReg) {
      Register DstReg = MI.getOperand(0).getReg();
      const TargetRegisterClass *DstRC = MRI.getRegClass(DstReg);

      if (CommonSrcReg.isPhysical()) {
        if (!DstRC->contains(CommonSrcReg)) {
          LLVM_DEBUG(llvm::dbgs()
                     << "Physical src reg not in dst reg class. Skip\n");
          continue;
        }
      } else {
        const TargetRegisterClass *SrcRC = MRI.getRegClass(CommonSrcReg);
        if (TRI.getRegSizeInBits(*DstRC) != TRI.getRegSizeInBits(*SrcRC)) {
          LLVM_DEBUG(llvm::dbgs() << "Size mismatch. Skip\n");
          continue;
        }
      }

      LLVM_DEBUG(llvm::dbgs() << "Folding ");
      LLVM_DEBUG(MI.dump());
      LLVM_DEBUG(llvm::dbgs() << "into superreg COPY\n");
      auto MIB =
          BuildMI(MBB, MI, MI.getDebugLoc(), TII->get(TargetOpcode::COPY),
                  MI.getOperand(0).getReg())
              .addReg(CommonSrcReg);
      LLVM_DEBUG(MIB->dump());
      MI.eraseFromParent();
      Changed = true;
    }
  }
  return Changed;
}

bool AIEPostSelectOptimize::runOnMachineFunction(MachineFunction &MF) {
  LLVM_DEBUG(dbgs() << "\n******* POST I-SEL OPTIMIZATION PASS *******\n"
                    << "********** Function: " << MF.getName() << '\n');
  if (MF.getProperties().hasProperty(
          MachineFunctionProperties::Property::FailedISel))
    return false;
  assert(MF.getProperties().hasProperty(
             MachineFunctionProperties::Property::Selected) &&
         "Expected a selected MF");

  if (!EnablePostSelectOptimize)
    return false;

  bool Changed = false;

  // 0. Fold REG_SEQUENCE (COPY %0.sub_bfp16_x), %subreg.sub_bfp16_x,
  // (%0.sub_bfp16_e), %subreg.sub_bfp16_e) into COPY %0
  for (MachineBasicBlock &MBB : MF) {
    Changed |= combineSubRegCopyToSuperregCopy(MBB, MF.getRegInfo());
  }

  // 1. Turn INSERT_SUBREG into REG_SEQUENCE when possible
  for (MachineBasicBlock &MBB : MF) {
    Changed |= combineINSERT_SUBREG(MBB);
  }

  // 2. Simplify reserved register assignments
  Changed |= RedundantRegWriteRemover(MF).run();

  // 3. Duplicate addressing registers.
  // As we use getPseudoMoveOpcode from TII, that is only available
  // in AIE2.
  if (!MF.getTarget().getTargetTriple().isAIE1()) {
    for (MachineBasicBlock &MBB : MF) {
      Changed |= duplicateAdressingRegs(MBB, MF.getRegInfo());
    }
  }

  // 4. Fix MMO for load instructions that don't use pointers
  // registers (use vector instead, for example).
  for (MachineBasicBlock &MBB : MF) {
    Changed |= fixLoadMemOpInfo(MF, MBB, MF.getRegInfo());
  }

  // 5. Convert store flush instructions only on AIE2P/AIE2PS targets: when
  // VST.FLUSH and VST.PUSH.CONV are chained, replace VST.FLUSH with
  // VST.FLUSH.CONV
  if (MF.getTarget().getTargetTriple().isAIE2P() ||
      MF.getTarget().getTargetTriple().isAIE2PS()) {
    for (MachineBasicBlock &MBB : MF) {
      Changed |= modifyStoreFlush(MBB, MF.getRegInfo());
    }
  }

  // 6. Fold a fully-undef VSHUFFLE src2 into an undef use of src1.
  for (MachineBasicBlock &MBB : MF) {
    Changed |= foldUndefShuffleSrc(MBB, MF.getRegInfo());
  }

  return Changed;
}

char AIEPostSelectOptimize::ID = 0;
INITIALIZE_PASS_BEGIN(AIEPostSelectOptimize, DEBUG_TYPE,
                      "Optimize AIE selected instructions", false, false)
INITIALIZE_PASS_END(AIEPostSelectOptimize, DEBUG_TYPE,
                    "Optimize AIE selected instructions", false, false)

namespace llvm {
FunctionPass *createAIEPostSelectOptimize() {
  return new AIEPostSelectOptimize();
}
} // end namespace llvm
