//===-- AIESinkPreheaderLoads.cpp - Sink invariant loads back into loops --===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
//
// LICM hoists every loop-invariant load to the preheader, whatever their
// number. When the hoisted vector loads hold more bytes than the vector
// register file, the register allocator spills them right after the
// preheader and reloads them in the loop: one load + one store + one load
// instead of one load per iteration, and AIE local memory serves the original
// address as fast as the stack slot. This pass moves such loads back next to
// their first use in the loop, when the loop never writes the loaded memory.
//
//===----------------------------------------------------------------------===//

#include "AIE.h"
#include "llvm/Analysis/AliasAnalysis.h"
#include "llvm/Analysis/LoopInfo.h"
#include "llvm/Analysis/MemoryLocation.h"
#include "llvm/IR/Instructions.h"
#include "llvm/IR/Module.h"
#include "llvm/InitializePasses.h"
#include "llvm/Pass.h"
#include "llvm/Support/CommandLine.h"
#include "llvm/Support/Debug.h"

using namespace llvm;

#define DEBUG_TYPE "aie-sink-preheader-loads"

static cl::opt<unsigned> SinkThresholdBytes(
    "aie-sink-preheader-loads-bytes",
    cl::desc("Sink a preheader's invariant vector loads back into the loop "
             "when they hold more than this many bytes (0: never)"),
    cl::init(768), cl::Hidden);

namespace {

class AIESinkPreheaderLoads : public FunctionPass {
public:
  static char ID;
  AIESinkPreheaderLoads() : FunctionPass(ID) {}
  bool runOnFunction(Function &F) override;
  void getAnalysisUsage(AnalysisUsage &AU) const override {
    AU.addRequired<LoopInfoWrapperPass>();
    AU.addRequired<AAResultsWrapperPass>();
    AU.addPreserved<LoopInfoWrapperPass>();
    AU.setPreservesCFG();
  }
  StringRef getPassName() const override { return "AIE sink preheader loads"; }
};

// The single block of L (not of a loop inside L) holding every user of Ld,
// none of them a PHI; null otherwise.
BasicBlock *useBlockInLoop(const LoadInst &Ld, const Loop &L,
                           const LoopInfo &LI) {
  BasicBlock *UseBB = nullptr;
  for (const User *U : Ld.users()) {
    const auto *UI = dyn_cast<Instruction>(U);
    if (!UI || isa<PHINode>(UI) || (UseBB && UseBB != UI->getParent()))
      return nullptr;
    UseBB = const_cast<BasicBlock *>(UI->getParent());
  }
  if (!UseBB || LI.getLoopFor(UseBB) != &L)
    return nullptr;
  return UseBB;
}

bool loopMayWrite(const Loop &L, const LoadInst &Ld, AAResults &AA) {
  const MemoryLocation Loc = MemoryLocation::get(&Ld);
  for (const BasicBlock *BB : L.blocks())
    for (const Instruction &I : *BB)
      if (I.mayWriteToMemory() && isModSet(AA.getModRefInfo(&I, Loc)))
        return true;
  return false;
}

bool sinkInto(Loop &L, const LoopInfo &LI, AAResults &AA,
              const DataLayout &DL) {
  BasicBlock *Preheader = L.getLoopPreheader();
  if (!Preheader)
    return false;
  SmallVector<std::pair<LoadInst *, BasicBlock *>, 32> Cands;
  uint64_t Bytes = 0;
  for (Instruction &I : *Preheader) {
    auto *Ld = dyn_cast<LoadInst>(&I);
    if (!Ld || !Ld->isSimple() || !Ld->getType()->isVectorTy())
      continue;
    BasicBlock *UseBB = useBlockInLoop(*Ld, L, LI);
    if (!UseBB || loopMayWrite(L, *Ld, AA))
      continue;
    Cands.push_back({Ld, UseBB});
    Bytes += DL.getTypeStoreSize(Ld->getType()).getFixedValue();
  }
  if (Bytes <= SinkThresholdBytes)
    return false;
  LLVM_DEBUG(dbgs() << "AIESinkPreheaderLoads: " << Cands.size() << " loads ("
                    << Bytes << " B) back into " << L.getHeader()->getName()
                    << "\n");
  for (auto [Ld, UseBB] : Cands) {
    for (Instruction &I : *UseBB) {
      if (is_contained(I.operands(), Ld)) {
        Ld->moveBefore(I.getIterator());
        break;
      }
    }
  }
  return true;
}

} // namespace

bool AIESinkPreheaderLoads::runOnFunction(Function &F) {
  if (skipFunction(F) || SinkThresholdBytes == 0)
    return false;
  const LoopInfo &LI = getAnalysis<LoopInfoWrapperPass>().getLoopInfo();
  AAResults &AA = getAnalysis<AAResultsWrapperPass>().getAAResults();
  const DataLayout &DL = F.getDataLayout();
  bool Changed = false;
  for (Loop *L : LI.getLoopsInPreorder())
    Changed |= sinkInto(*L, LI, AA, DL);
  return Changed;
}

char AIESinkPreheaderLoads::ID = 0;
char &llvm::AIESinkPreheaderLoadsID = AIESinkPreheaderLoads::ID;
INITIALIZE_PASS_BEGIN(AIESinkPreheaderLoads, DEBUG_TYPE,
                      "AIE sink preheader loads", false, false)
INITIALIZE_PASS_DEPENDENCY(LoopInfoWrapperPass)
INITIALIZE_PASS_DEPENDENCY(AAResultsWrapperPass)
INITIALIZE_PASS_END(AIESinkPreheaderLoads, DEBUG_TYPE,
                    "AIE sink preheader loads", false, false)

FunctionPass *llvm::createAIESinkPreheaderLoads() {
  return new AIESinkPreheaderLoads();
}
