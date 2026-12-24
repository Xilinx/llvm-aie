//===- ReservedRegsLICM.cpp - Machine Loop Invariant Code Motion Pass -----===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2024-2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//
//
// This pass moves the writes of simplifiable reserved registers, e.g. the
// modes, out of loops. For every such register a loop writes, it sinks the
// last write of the exiting block to the exit if the loop does not read the
// value it writes, or erases it if the exit does not read that value either.
// It then hoists the writes to the preheader if they all write the same
// invariant value and nothing reads the register before such a write, in the
// loop or after it.
//
// TODO: A loop may also save a register, write it and restore it in every
// iteration, e.g. for a scoped mode change. The save and the write could move
// to the preheader and the restore to the exit if they are the only writes of
// the register in the loop, only the instructions between them read it, and
// the loop has no calls or inline assembly. That needs a profitability check:
// in gemm_a16w8_hybrid, it lets the pipeliner use 23 stages instead of 12,
// which adds spills around the loops.
//
//===----------------------------------------------------------------------===//

#include "AIE.h"
#include "AIERedundantCtrlRegWrites.h"
#include "llvm/ADT/DenseMap.h"
#include "llvm/ADT/PostOrderIterator.h"
#include "llvm/ADT/SetVector.h"
#include "llvm/ADT/SmallPtrSet.h"
#include "llvm/ADT/Statistic.h"
#include "llvm/CodeGen/MachineFunctionPass.h"
#include "llvm/CodeGen/MachineLoopInfo.h"
#include "llvm/CodeGen/MachineRegisterInfo.h"
#include "llvm/InitializePasses.h"
#include "llvm/Support/Debug.h"

using namespace llvm;

#define DEBUG_TYPE "reserved-reg-licm"

STATISTIC(NumSunkWrites, "Number of writes of reserved registers sunk out of "
                         "loops");
STATISTIC(NumHoistedWrites, "Number of writes of reserved registers hoisted "
                            "out of loops");
STATISTIC(NumErasedWrites, "Number of writes of reserved registers erased "
                           "with an identical hoisted one");
STATISTIC(NumDeadWrites, "Number of writes of reserved registers erased since "
                         "neither their loop nor its exit reads them");

static cl::opt<bool>
    MultiBlockLoops("aie-reserved-regs-licm-multi-block", cl::Hidden,
                    cl::init(true),
                    cl::desc("Move the writes of reserved registers out of "
                             "loops of several blocks"));

namespace {

class ReservedRegsLICM : public MachineFunctionPass {
  const TargetRegisterInfo *TRI;
  MachineRegisterInfo *MRI;

  /// Whether the MachineFunction got changed
  bool Changed = false;

public:
  static char ID;
  ReservedRegsLICM() : MachineFunctionPass(ID) {}

  bool runOnMachineFunction(MachineFunction &MF) override;

  void getAnalysisUsage(AnalysisUsage &AU) const override {
    AU.addRequired<MachineLoopInfoWrapperPass>();
    AU.addPreserved<MachineLoopInfoWrapperPass>();
    MachineFunctionPass::getAnalysisUsage(AU);
  }

private:
  /// Move the writes of reserved registers out of \p L, see
  /// trySinkLastWriteOfReg() and tryHoistWritesOfReg().
  void runOnLoop(MachineLoop &L);

  /// Sink the last write of \p Reg in the exiting block of \p L to the exit.
  /// That is safe if the loop does not read the value it writes: no
  /// instruction after it in the exiting block and no other successor of the
  /// exiting block in \p L reads \p Reg first. If the exit does not read it
  /// first either, erase the write.
  bool trySinkLastWriteOfReg(MachineLoop &L, MCRegister Reg);

  /// Replace the writes of \p Reg in \p L by a single write in the preheader.
  /// That is safe if they all write the same invariant value, if no reader in
  /// \p L can observe \p Reg before such a write in an iteration, and if \p Reg
  /// is written on every path to the exits where it is live.
  bool tryHoistWritesOfReg(MachineLoop &L, MCRegister Reg);

  /// Whether \p MI, which only defines \p Reg, can move out of \p L, to its
  /// exit if \p ToExit.
  bool canMoveOutOfLoop(const MachineInstr &MI, MCRegister Reg,
                        const MachineLoop &L, bool ToExit) const;

  /// The blocks in which \p Reg is live on entry.
  const SmallPtrSet<const MachineBasicBlock *, 8> &getLiveIns(MCRegister Reg);

  MachineFunction *MF = nullptr;
  DenseMap<MCRegister, SmallPtrSet<const MachineBasicBlock *, 8>> LiveIns;
};

} // end anonymous namespace

char ReservedRegsLICM::ID;

char &llvm::ReservedRegsLICMID = ReservedRegsLICM::ID;

INITIALIZE_PASS_BEGIN(ReservedRegsLICM, DEBUG_TYPE,
                      "Machine LICM for reserved regs", false, false)
INITIALIZE_PASS_DEPENDENCY(MachineLoopInfoWrapperPass)
INITIALIZE_PASS_END(ReservedRegsLICM, DEBUG_TYPE,
                    "Machine LICM for reserved regs", false, false)

llvm::FunctionPass *llvm::createReservedRegsLICMPass() {
  return new ReservedRegsLICM();
}

static MCRegister getSinglePhysRegDef(const MachineInstr &MI) {
  if (MI.getNumDefs() == 1 && MI.getNumExplicitDefs() == 1) {
    const MachineOperand &MO = MI.getOperand(0);
    if (MO.getReg().isPhysical())
      return MO.getReg().asMCReg();
  }
  return MCRegister();
}

/// Move \p MI before \p Pos in \p MBB.
static void moveInstruction(MachineInstr &MI, MachineBasicBlock &MBB,
                            MachineBasicBlock::iterator Pos) {
  LLVM_DEBUG(dbgs() << "Moving to " << printMBBReference(MBB) << " from "
                    << printMBBReference(*MI.getParent()) << ": " << MI);
  MBB.splice(Pos, MI.getParent(), MI);
  // Out of its block, the location of MI would mislead debuggers and
  // profiles.
  MI.setDebugLoc(DebugLoc());
}

/// \return the blocks in which the reserved register \p Reg is live on entry.
/// Calls, returns and inline assembly read it.
static SmallPtrSet<const MachineBasicBlock *, 8>
computeRegLiveIns(const MachineFunction &MF, MCRegister Reg) {
  const TargetRegisterInfo &TRI = *MF.getSubtarget().getRegisterInfo();
  // A callee and the caller work with the control registers, and inline
  // assembly may read them.
  auto Reads = [&](const MachineInstr &MI) {
    return MI.isCall() || MI.isReturn() || MI.isInlineAsm() ||
           MI.readsRegister(Reg, &TRI);
  };
  // Upward-exposed reads and whether the block writes Reg.
  DenseMap<const MachineBasicBlock *, std::pair<bool, bool>> UseDef;
  for (const MachineBasicBlock &MBB : MF) {
    bool Use = false;
    bool Def = false;
    for (const MachineInstr &MI : MBB) {
      if (MI.isDebugInstr())
        continue;
      if (!Def && Reads(MI))
        Use = true;
      if (MI.modifiesRegister(Reg, &TRI))
        Def = true;
    }
    UseDef[&MBB] = {Use, Def};
  }
  SmallPtrSet<const MachineBasicBlock *, 8> Live;
  for (bool Changed = true; Changed;) {
    Changed = false;
    for (const MachineBasicBlock *MBB : post_order(&MF)) {
      if (Live.contains(MBB))
        continue;
      auto [Use, Def] = UseDef[MBB];
      const bool LiveOut = any_of(
          MBB->successors(), [&](auto *Succ) { return Live.contains(Succ); });
      if (Use || (LiveOut && !Def)) {
        Live.insert(MBB);
        Changed = true;
      }
    }
  }
  return Live;
}

bool ReservedRegsLICM::runOnMachineFunction(MachineFunction &MF) {
  if (skipFunction(MF.getFunction()))
    return false;

  const TargetSubtargetInfo &ST = MF.getSubtarget();
  TRI = ST.getRegisterInfo();
  MRI = &MF.getRegInfo();
  assert(MRI->isSSA() && "ReservedRegsLICM can only deal with SSA vregs");

  LLVM_DEBUG(dbgs() << "******** Reserved register LICM: " << MF.getName()
                    << " ********\n");

  MachineLoopInfo &MLI = getAnalysis<MachineLoopInfoWrapperPass>().getLI();
  this->MF = &MF;
  LiveIns.clear();
  Changed = false;

  SmallVector<MachineLoop *, 4> Loops = MLI.getLoopsInPreorder();
  for (MachineLoop *L : reverse(Loops)) {
    runOnLoop(*L);
  }

  // A hoisted write may now write the value of a write before the loop.
  if (Changed)
    removeRedundantCtrlRegWrites(MF);
  return Changed;
}

const SmallPtrSet<const MachineBasicBlock *, 8> &
ReservedRegsLICM::getLiveIns(MCRegister Reg) {
  auto It = LiveIns.find(Reg);
  if (It == LiveIns.end())
    It = LiveIns.try_emplace(Reg, computeRegLiveIns(*MF, Reg)).first;
  return It->second;
}

void ReservedRegsLICM::runOnLoop(MachineLoop &L) {
  if (L.getNumBlocks() != 1 && !MultiBlockLoops)
    return;
  SmallVector<MCRegister, 4> Regs;
  for (const MachineBasicBlock *MBB : L.blocks())
    for (const MachineInstr &MI : *MBB)
      if (MCRegister Reg = getSinglePhysRegDef(MI);
          Reg && TRI->isSimplifiableReservedReg(Reg) &&
          !is_contained(Regs, Reg))
        Regs.push_back(Reg);
  for (MCRegister Reg : Regs) {
    // Both change where the register is live, and a sunk write may leave
    // writes of a single value to hoist.
    if (trySinkLastWriteOfReg(L, Reg)) {
      LiveIns.erase(Reg);
      Changed = true;
    }
    if (tryHoistWritesOfReg(L, Reg)) {
      LiveIns.erase(Reg);
      Changed = true;
    }
  }
}

bool ReservedRegsLICM::trySinkLastWriteOfReg(MachineLoop &L, MCRegister Reg) {
  MachineBasicBlock *Exiting = L.getExitingBlock();
  MachineBasicBlock *Exit = L.getExitBlock();
  if (!Exiting || !Exit)
    return false;

  MachineInstr *Last = nullptr;
  for (MachineInstr &MI : reverse(*Exiting)) {
    if (MI.isDebugInstr())
      continue;
    if (MI.isCall() || MI.isInlineAsm() || MI.readsRegister(Reg, TRI))
      return false;
    if (MI.modifiesRegister(Reg, TRI)) {
      if (getSinglePhysRegDef(MI) != Reg)
        return false;
      Last = &MI;
      break;
    }
  }
  if (!Last || !canMoveOutOfLoop(*Last, Reg, L, /*ToExit=*/true))
    return false;

  for (const MachineBasicBlock *Succ : Exiting->successors())
    if (L.contains(Succ) && getLiveIns(Reg).contains(Succ)) {
      LLVM_DEBUG(dbgs() << "  " << printReg(Reg, TRI) << " is live in "
                        << printMBBReference(*Succ) << "\n");
      return false;
    }

  if (!getLiveIns(Reg).contains(Exit)) {
    LLVM_DEBUG(dbgs() << "Erasing dead " << *Last);
    Last->eraseFromParent();
    ++NumDeadWrites;
    return true;
  }

  if (!Exit->getSinglePredecessor()) {
    if (!Exiting->canSplitCriticalEdge(Exit))
      return false;
    // Note SplitCriticalEdge will also update MachineLoopInfo.
    Exit = Exiting->SplitCriticalEdge(Exit, *this);
    assert(Exit);
    // The live-in sets do not know the new block.
    LiveIns.clear();
    LLVM_DEBUG(dbgs() << "Created dedicated exit: " << printMBBReference(*Exit)
                      << "\n");
  }
  moveInstruction(*Last, *Exit, Exit->getFirstNonPHI());
  for (const MachineOperand &MO : Last->all_uses())
    if (MO.getReg().isVirtual())
      MRI->clearKillFlags(MO.getReg());
  ++NumSunkWrites;
  return true;
}

bool ReservedRegsLICM::tryHoistWritesOfReg(MachineLoop &L, MCRegister Reg) {
  MachineBasicBlock *Preheader = L.getLoopPreheader();
  if (!Preheader) {
    LLVM_DEBUG(dbgs() << "  Loop has no preheader.\n");
    return false;
  }

  // The writes of Reg in L. Several writes must all write the same value.
  SmallSetVector<MachineInstr *, 4> Writes;
  for (MachineBasicBlock *MBB : L.blocks())
    for (MachineInstr &MI : *MBB) {
      if (MI.isCall() || MI.isInlineAsm())
        return false;
      if (MI.modifiesRegister(Reg, TRI))
        Writes.insert(&MI);
    }
  if (Writes.empty())
    return false;
  if (!all_of(Writes, [&](const MachineInstr *MI) {
        return MI->isIdenticalTo(*Writes.front());
      }))
    return false;

  // Whether Reg was written on every path from the header to the end of each
  // block, in the current iteration.
  const MachineBasicBlock *Header = L.getHeader();
  DenseMap<const MachineBasicBlock *, bool> WrittenOut;
  auto WrittenIn = [&](const MachineBasicBlock *MBB) {
    if (MBB == Header)
      return false;
    bool Written = true;
    for (const MachineBasicBlock *Pred : MBB->predecessors())
      if (auto It = WrittenOut.find(Pred); It != WrittenOut.end())
        Written &= It->second;
    return Written;
  };
  for (bool Iterate = true; Iterate;) {
    Iterate = false;
    for (MachineBasicBlock *MBB : L.blocks()) {
      const bool Written =
          WrittenIn(MBB) ||
          any_of(*MBB, [&](MachineInstr &MI) { return Writes.contains(&MI); });
      auto [It, Inserted] = WrittenOut.try_emplace(MBB, Written);
      if (Inserted || It->second != Written) {
        It->second = Written;
        Iterate = true;
      }
    }
  }

  // No reader in the loop may observe the value Reg has on entry to the loop.
  for (MachineBasicBlock *MBB : L.blocks()) {
    bool Written = WrittenIn(MBB);
    for (MachineInstr &MI : *MBB) {
      if (Writes.contains(&MI)) {
        Written = true;
        continue;
      }
      if (!Written && !MI.isDebugInstr() && MI.readsRegister(Reg, TRI)) {
        LLVM_DEBUG(dbgs() << "  " << printReg(Reg, TRI)
                          << " is read before it is written: " << MI);
        return false;
      }
    }
  }

  // Nor may a reader after the loop.
  SmallVector<std::pair<MachineBasicBlock *, MachineBasicBlock *>, 4> ExitEdges;
  L.getExitEdges(ExitEdges);
  for (auto [Exiting, Exit] : ExitEdges)
    if (!WrittenOut.lookup(Exiting) && getLiveIns(Reg).contains(Exit)) {
      LLVM_DEBUG(dbgs() << "  " << printReg(Reg, TRI)
                        << " may be live out unwritten to "
                        << printMBBReference(*Exit) << "\n");
      return false;
    }

  // Hoist an invariant write, and remove the others.
  auto ToHoist = find_if(Writes, [&](const MachineInstr *MI) {
    return canMoveOutOfLoop(*MI, Reg, L, /*ToExit=*/false);
  });
  if (ToHoist == Writes.end())
    return false;
  MachineInstr *Hoisted = *ToHoist;
  for (MachineInstr *MI : Writes)
    if (MI != Hoisted)
      MI->eraseFromParent();
  moveInstruction(*Hoisted, *Preheader, Preheader->getFirstTerminator());
  ++NumHoistedWrites;
  NumErasedWrites += Writes.size() - 1;
  return true;
}

bool ReservedRegsLICM::canMoveOutOfLoop(const MachineInstr &MI, MCRegister Reg,
                                        const MachineLoop &L,
                                        bool ToExit) const {
  // Check if it's safe to move the instruction.
  bool DontMoveAcrossStore = true;
  if (MI.mayLoadOrStore() || !MI.isSafeToMove(DontMoveAcrossStore)) {
    LLVM_DEBUG(dbgs() << "LICM: Instruction not safe to move: " << MI);
    return false;
  }

  // Then verify all operands are loop invariant, unless sinking to the exit
  auto IsInvariantOperand = [&](const MachineOperand &MO) -> bool {
    if (MO.isImm())
      return true;
    if (MO.isReg()) {
      if (MO.isDef())
        return MO.getReg() == Reg;
      if (!MO.getReg().isVirtual())
        return false;
      const MachineInstr *Def = MRI->getUniqueVRegDef(MO.getReg());
      return ToExit || !Def || !L.contains(Def);
    }
    return false;
  };
  if (!all_of(MI.operands(), IsInvariantOperand)) {
    LLVM_DEBUG(dbgs() << "LICM: Operands not loop invariant: " << MI);
    return false;
  }
  return true;
}
