//===-- AIEInnerLoopPointerOptimizer.cpp - Post-inc pointer opts ----------===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//
//
// This pass optimizes pointer chains in standalone (leaf) single-block loops —
// loops with no subloops and whose header and latch are the same block.  It
// enables post-increment load/store instruction selection by transforming
// pre-increment pointer PHIs and repositioning GEPs.
//
// Invariant: the loop body is a single basic block (header == latch).
// This is enforced by InnerLoopStructure::tryBuildFrom.
//
// Optimization 1 — normalizePhiToLoadBase (Pattern 1):
//   Detects pointer PHIs whose back-edge GEP (phi + Stride) is placed at the
//   top of the loop body before any loads.  Transforms the PHI so it arrives
//   at the first load address each iteration:
//
//     Before: phi = [init | phi+S];  preinc = phi+S;  load *preinc
//     After:  phi = [init+S | phi+S];  load *phi
//
//   The one-time init shift is inserted in the preheader.  The new back-edge
//   GEP is placed at the end of the body.  Live-out PHIs and back-edge GEPs
//   are left untouched.
//
// Optimization 2 — buildPostIncChain (Pattern 2):
//   For PHIs already in load-base form (phi used directly as a memory address),
//   repositions each GEP in the post-increment chain to appear immediately
//   after the last load/store that uses the preceding chain node.  This creates
//   adjacent (load, ptr+=delta) pairs for post-increment instruction selection.
//
// Optimization 3 — splitLoadStoreCursors:
//   Gives the stores of a pointer PHI their own PHI when the PHI is also the
//   address of loads and a stored value is computed from one of these loads
//   (e.g. an in-place update).  With a single cursor, the load post-increments
//   it while the store still needs the old value, so a pointer copy is needed
//   every iteration; the copy closes a loop-carried recurrence through the
//   load-to-store latency.  With one cursor each, both accesses can
//   post-increment independently:
//
//     Before: p = phi [init | p+S];  v = load p;  store f(v), p
//     After:  p = phi [init | p+S];  q = phi [init | q+S];
//             v = load p;  store f(v), q
//
//   Runs after LSR, which would merge the two equivalent PHIs again.
//
//===----------------------------------------------------------------------===//

#include "AIE.h"
#include "Utils/AIEIRUtils.h"
#include "llvm/ADT/DenseMap.h"
#include "llvm/Analysis/LoopInfo.h"
#include "llvm/IR/Function.h"
#include "llvm/IR/IRBuilder.h"
#include "llvm/IR/Instructions.h"
#include "llvm/InitializePasses.h"
#include "llvm/Pass.h"
#include "llvm/Support/CommandLine.h"
#include "llvm/Support/Debug.h"
#include "llvm/Support/raw_ostream.h"
#include "llvm/Transforms/Utils/Local.h"

#include <utility>

using namespace llvm;

#define DEBUG_TYPE "aie-inner-loop-pointer-optimizer"

namespace {

cl::opt<bool> EnableInnerLoopPointerOpt(
    "aie-enable-inner-loop-pointer-opt",
    cl::desc("Enable inner loop pointer optimization"), cl::init(true),
    cl::Hidden);

cl::opt<bool> EnablePhiNormalization(
    "aie-enable-phi-normalization",
    cl::desc("Enable pre-increment phi normalization to load-base form"),
    cl::init(true), cl::Hidden);

cl::opt<bool> EnablePostIncChain(
    "aie-enable-post-inc-chain",
    cl::desc("Enable post-increment GEP chain building for direct phi uses"),
    cl::init(true), cl::Hidden);

cl::opt<unsigned> MaxFoldedShiftsPerLoop(
    "aie-ilpo-max-folded-shifts",
    cl::desc("Maximum number of normalized phis per inner loop whose init "
             "offset is folded into a hoisted variable shift"),
    cl::init(1), cl::Hidden);

cl::opt<bool> EnableLoadStoreCursorSplit(
    "aie-enable-load-store-cursor-split",
    cl::desc("Give the stores of a pointer phi their own phi when the stored "
             "value depends on a load through the same phi"),
    cl::init(true), cl::Hidden);

cl::opt<unsigned> MaxCursorSplitsPerLoop(
    "aie-ilpo-max-cursor-splits",
    cl::desc("Maximum number of load/store cursor splits per inner loop"),
    cl::init(2), cl::Hidden);

//===----------------------------------------------------------------------===//
// Local helpers
//===----------------------------------------------------------------------===//

/// Returns the constant integer last index of \p GEP, or nullptr if the last
/// index is not a compile-time constant.
ConstantInt *getConstantGEPLastIndex(const GetElementPtrInst *GEP) {
  return dyn_cast<ConstantInt>(GEP->getOperand(GEP->getNumOperands() - 1));
}

/// Returns true if \p V is used as a direct memory address (possibly through
/// a transparent chain of AddrSpaceCasts) without an intervening GEP.
/// This identifies Pattern 2 (load-base form) so that normalizePhiToLoadBase
/// can skip PHIs that are already in that form.
bool hasDirectMemAccess(Value *V) {
  for (User *U : V->users()) {
    if (AIEIRUtils::isMemoryAddressOperand(V, U))
      return true;
    if (isa<AddrSpaceCastInst>(U) && hasDirectMemAccess(U))
      return true;
  }
  return false;
}

/// Returns true if \p U is the address operand of a load or a store. A store
/// of the pointer itself, even to itself, is a value use.
bool isMemoryAddressUse(const Use &U) {
  if (const auto *LI = dyn_cast<LoadInst>(U.getUser()))
    return U.getOperandNo() == LI->getPointerOperandIndex();
  if (const auto *SI = dyn_cast<StoreInst>(U.getUser()))
    return U.getOperandNo() == SI->getPointerOperandIndex();
  return false;
}

/// Recursively validates the use-def tree rooted at \p V and collects all
/// constant-index GEPs (excluding \p ExcludeGEP) into \p SiblingGEPs.
///
/// Each node in the tree must be one of:
///   - GetElementPtrInst with a constant last index (collected, then recurse)
///   - AddrSpaceCastInst (transparent wrapper, recurse into its users)
///   - LoadInst / StoreInst address operand (terminal — OK)
///
/// A GEP that belongs to a different block than \p Body, or has a
/// non-constant last index, causes the function to return false immediately.
/// Any other use, including a store of the node as a value, also returns
/// false.
bool collectValidUsers(Value *V, GetElementPtrInst *ExcludeGEP,
                       BasicBlock *Body,
                       SmallVectorImpl<GetElementPtrInst *> &SiblingGEPs) {
  for (const Use &VUse : V->uses()) {
    User *const U = VUse.getUser();
    if (auto *GEP = dyn_cast<GetElementPtrInst>(U)) {
      if (GEP == ExcludeGEP)
        continue;
      if (GEP->getParent() != Body || !AIEIRUtils::isSimpleI8GEP(GEP) ||
          !getConstantGEPLastIndex(GEP))
        return false;
      SiblingGEPs.push_back(GEP);
      if (!collectValidUsers(GEP, ExcludeGEP, Body, SiblingGEPs))
        return false;
    } else if (isa<AddrSpaceCastInst>(U)) {
      if (!collectValidUsers(U, ExcludeGEP, Body, SiblingGEPs))
        return false;
    } else if (!isMemoryAddressUse(VUse)) {
      return false; // Not a memory-address use (or unrecognized user type).
    }
  }
  return true;
}

/// Returns true if any user of \p V appears strictly between \p From
/// (exclusive) and \p To (inclusive) in the basic block instruction list.
/// This is used to check whether moving \p V past \p To would break a
/// def-use chain.
bool hasUserBetween(Value *V, Instruction *From, Instruction *To) {
  SmallPtrSet<Instruction *, 8> Users;
  for (User *U : V->users())
    if (auto *I = dyn_cast<Instruction>(U))
      Users.insert(I);
  // Walk instructions after From up to and including To.
  for (auto It = std::next(From->getIterator()),
            End = std::next(To->getIterator());
       It != End; ++It) {
    if (Users.contains(&*It))
      return true;
  }
  return false;
}

/// Returns the chain-link GEP in \p Body with the smallest positive constant
/// offset that uses \p Node as its pointer operand, or nullptr if none exists.
/// Selecting the smallest offset ensures the chain is built in ascending order
/// (phi -> +64 -> +128 ...) regardless of LLVM's use-list iteration order.
GetElementPtrInst *findNextChainGEP(Value *Node, BasicBlock *Body) {
  GetElementPtrInst *Best = nullptr;
  int64_t BestOff = INT64_MAX;
  for (User *U : Node->users()) {
    auto *const GEP = dyn_cast<GetElementPtrInst>(U);
    if (!GEP || GEP->getParent() != Body)
      continue;
    int64_t Off = 0;
    if (AIEIRUtils::isChainLinkCandidate(GEP, Off) && Off < BestOff) {
      Best = GEP;
      BestOff = Off;
    }
  }
  return Best;
}

/// Returns the preheader of the outermost loop around \p L (including \p L)
/// in which \p Stride is invariant.
BasicBlock *getShiftOffsetInsertionPoint(Loop *L, Value *Stride) {
  BasicBlock *Best = L->getLoopPreheader();
  for (Loop *Outer = L->getParentLoop(); Outer;
       Outer = Outer->getParentLoop()) {
    BasicBlock *const PH = Outer->getLoopPreheader();
    if (!PH || !Outer->isLoopInvariant(Stride))
      break;
    Best = PH;
  }
  return Best;
}

/// Returns true if the value stored by \p SI is computed, within one iteration
/// of \p Body, from one of \p Loads. The walk stops at PHIs: a value that only
/// reaches the store through a PHI comes from a previous iteration.
bool storedValueDependsOn(const StoreInst *SI,
                          const SmallPtrSetImpl<const Instruction *> &Loads,
                          const BasicBlock *Body) {
  SmallVector<const Instruction *, 16> Worklist;
  SmallPtrSet<const Instruction *, 16> Visited;
  auto Push = [&](const Value *V) {
    const auto *I = dyn_cast<Instruction>(V);
    if (I && I->getParent() == Body && !isa<PHINode>(I) &&
        Visited.insert(I).second)
      Worklist.push_back(I);
  };
  Push(SI->getValueOperand());
  while (!Worklist.empty()) {
    const Instruction *const I = Worklist.pop_back_val();
    if (Loads.contains(I))
      return true;
    for (const Value *Op : I->operands())
      Push(Op);
  }
  return false;
}

/// Returns the counterpart of \p V, a node of a cursor's address tree, on the
/// cursor that \p VMap maps the original cursor to. GEPs and addrspacecasts
/// are cloned on demand, right after the original, and recorded in \p VMap.
Value *getSplitCursorAddress(Value *V, DenseMap<Value *, Value *> &VMap) {
  if (Value *const Mapped = VMap.lookup(V))
    return Mapped;
  auto *const I = cast<Instruction>(V);
  assert((isa<GetElementPtrInst>(I) || isa<AddrSpaceCastInst>(I)) &&
         "Unexpected node in a cursor address tree");
  Value *const NewBase = getSplitCursorAddress(I->getOperand(0), VMap);
  Instruction *const Clone = I->clone();
  Clone->setOperand(0, NewBase);
  Clone->setName(I->getName() + ".st");
  Clone->insertAfter(I->getIterator());
  VMap[V] = Clone;
  return Clone;
}

//===----------------------------------------------------------------------===//
// InnerLoopStructure
//===----------------------------------------------------------------------===//

/// Represents the structure of a standalone single-block loop:
///   preheader -> Body (header == latch)
///
/// Invariant enforced by tryBuildFrom: the loop has no subloops, has a
/// preheader, and has a single latch that is the same block as the header.
class InnerLoopStructure {
  /// The single loop block (header == latch == body).
  BasicBlock *Body = nullptr;
  Loop *TheLoop = nullptr;

public:
  /// Try to build an InnerLoopStructure from \p L.
  /// Returns std::nullopt if the loop has subloops, no preheader, no single
  /// latch, or the latch is not the same block as the header (not
  /// single-block).
  static std::optional<InnerLoopStructure> tryBuildFrom(Loop *L);

  BasicBlock *getBody() const { return Body; }
  BasicBlock *getPreheader() const { return TheLoop->getLoopPreheader(); }
  Loop *getLoop() const { return TheLoop; }
};

std::optional<InnerLoopStructure> InnerLoopStructure::tryBuildFrom(Loop *L) {
  // Must be a leaf loop (no subloops)
  if (!L->getSubLoops().empty()) {
    LLVM_DEBUG(dbgs() << "ILPO: Loop has subloops, skipping\n");
    return std::nullopt;
  }
  if (!L->getLoopPreheader()) {
    LLVM_DEBUG(dbgs() << "ILPO: Loop has no preheader, skipping\n");
    return std::nullopt;
  }
  BasicBlock *const Latch = L->getLoopLatch();
  if (!Latch) {
    LLVM_DEBUG(dbgs() << "ILPO: Loop has no single latch, skipping\n");
    return std::nullopt;
  }
  // Enforce the single-block invariant: header must be the latch.
  if (Latch != L->getHeader()) {
    LLVM_DEBUG(dbgs() << "ILPO: Loop latch != header (not single-block), "
                         "skipping\n");
    return std::nullopt;
  }

  InnerLoopStructure ILS;
  ILS.TheLoop = L;
  ILS.Body = L->getHeader();

  LLVM_DEBUG(dbgs() << "ILPO: Found single-block standalone loop:\n"
                    << "  Body (header/latch): " << ILS.Body->getName() << "\n"
                    << "  Preheader: " << ILS.getPreheader()->getName()
                    << "\n");
  return ILS;
}

//===----------------------------------------------------------------------===//
// Pass
//===----------------------------------------------------------------------===//

class AIEInnerLoopPointerOptimizer : public FunctionPass {
public:
  static char ID;
  AIEInnerLoopPointerOptimizer() : FunctionPass(ID) {}

  bool runOnFunction(Function &F) override;

  void getAnalysisUsage(AnalysisUsage &AU) const override {
    AU.addRequired<LoopInfoWrapperPass>();
    AU.addPreserved<LoopInfoWrapperPass>();
  }

  StringRef getPassName() const override {
    return "AIE Inner Loop Pointer Optimizer";
  }

private:
  LoopInfo *LI = nullptr;

  bool runOnLoop(Loop *L);
  bool tryOptimizeLoop(InnerLoopStructure &ILS);
  bool normalizePhiToLoadBase(InnerLoopStructure &ILS);
  bool splitLoadStoreCursors(InnerLoopStructure &ILS);
  bool buildPostIncChain(InnerLoopStructure &ILS);
};

} // end anonymous namespace

char AIEInnerLoopPointerOptimizer::ID = 0;
char &llvm::AIEInnerLoopPointerOptimizerID = AIEInnerLoopPointerOptimizer::ID;

INITIALIZE_PASS_BEGIN(AIEInnerLoopPointerOptimizer, DEBUG_TYPE,
                      "AIE Inner Loop Pointer Optimizer", false, false)
INITIALIZE_PASS_DEPENDENCY(LoopInfoWrapperPass)
INITIALIZE_PASS_END(AIEInnerLoopPointerOptimizer, DEBUG_TYPE,
                    "AIE Inner Loop Pointer Optimizer", false, false)

bool AIEInnerLoopPointerOptimizer::runOnFunction(Function &F) {
  if (!EnableInnerLoopPointerOpt)
    return false;
  LLVM_DEBUG(dbgs() << "ILPO: Running on " << F.getName() << "\n");
  LI = &getAnalysis<LoopInfoWrapperPass>().getLoopInfo();
  bool Changed = false;
  // Collect all loops and visit leaf loops. tryBuildFrom rejects non-leaf ones.
  SmallVector<Loop *, 8> Worklist;
  for (Loop *L : *LI)
    Worklist.push_back(L);
  while (!Worklist.empty()) {
    Loop *L = Worklist.pop_back_val();
    for (Loop *SubL : *L)
      Worklist.push_back(SubL);
    Changed |= runOnLoop(L);
  }
  return Changed;
}

bool AIEInnerLoopPointerOptimizer::runOnLoop(Loop *L) {
  auto ILS = InnerLoopStructure::tryBuildFrom(L);
  if (!ILS)
    return false;
  return tryOptimizeLoop(*ILS);
}

bool AIEInnerLoopPointerOptimizer::tryOptimizeLoop(InnerLoopStructure &ILS) {
  LLVM_DEBUG(dbgs() << "ILPO: Optimizing loop body: "
                    << ILS.getBody()->getName() << "\n");
  bool Changed = false;
  if (EnablePhiNormalization)
    Changed |= normalizePhiToLoadBase(ILS);
  if (EnableLoadStoreCursorSplit)
    Changed |= splitLoadStoreCursors(ILS);
  if (EnablePostIncChain)
    Changed |= buildPostIncChain(ILS);
  return Changed;
}

/// Normalize pre-increment pointer PHIs to load-base form (Pattern 1).
///
/// Detects PHIs whose back-edge value is a constant- or invariant-stride i8
/// GEP rooted directly on the PHI (pre-increment pattern), and shifts the PHI
/// so that it lands on the first memory-access address each iteration.
///
///   Before:
///     preheader: ...
///     body:
///       %phi    = phi ptr [ %init, %preheader ], [ %preinc, %body ]
///       %preinc = getelementptr i8, ptr %phi, i20 S    ; back-edge GEP first
///       %mem1   = load/store ..., ptr %preinc           ; accesses phi+S
///       %gep2   = getelementptr i8, ptr %phi, i20 S+D  ; sibling GEP
///       %mem2   = load/store ..., ptr %gep2             ; accesses phi+S+D
///
///   After:
///     preheader:
///       %phi.shifted.init = getelementptr i8, ptr %init, i20 S
///     body:
///       %phi    = phi ptr [ %phi.shifted.init, %preheader ], [ %phi.back,
///       %body ] %mem1   = load/store ..., ptr %phi              ; accesses phi
///       (=old+S) %gep2   = getelementptr i8, ptr %phi, i20 D    ; offset
///       adjusted: S+D-S=D %mem2   = load/store ..., ptr %gep2             ;
///       accesses phi+D (=old+S+D) %phi.back = getelementptr i8, ptr %phi, i20
///       S  ; at end of body
///
/// Safety guards:
///   - Live-out PHIs and live-out back-edge GEPs are skipped.
///   - Variable-stride candidates with siblings are skipped.
bool AIEInnerLoopPointerOptimizer::normalizePhiToLoadBase(
    InnerLoopStructure &ILS) {
  LLVM_DEBUG(dbgs() << "ILPO: Normalizing pre-increment PHIs to load base\n");

  BasicBlock *const Body = ILS.getBody();
  BasicBlock *const Preheader = ILS.getPreheader();
  Loop *const L = ILS.getLoop();
  Type *const Int8Ty = Type::getInt8Ty(Body->getContext());
  bool Changed = false;
  unsigned NumFoldedShifts = 0;

  // Returns true when V has at least one user outside the loop.
  auto IsLiveOut = [&](Value *V) {
    return llvm::any_of(V->users(), [&](User *U) {
      auto *I = dyn_cast<Instruction>(U);
      return I && !L->contains(I->getParent());
    });
  };

  for (PHINode &Phi : Body->phis()) {
    if (!Phi.getType()->isPointerTy())
      continue;

    // --- Structural check ---
    // Back-edge value must be an i8 GEP directly off the phi with a positive
    // constant or a loop-invariant stride. isChainLinkCandidate already
    // requires a simple i8 GEP, but only on the constant-stride path below;
    // a variable stride never reaches it, so the shape is checked here.
    Value *const BackVal = Phi.getIncomingValueForBlock(Body);
    auto *BackGEP = dyn_cast<GetElementPtrInst>(BackVal);
    if (!BackGEP || BackGEP->getPointerOperand() != &Phi ||
        !AIEIRUtils::isSimpleI8GEP(BackGEP))
      continue;
    Value *const StrideVal = BackGEP->getOperand(1);
    const auto *const StrideCI = dyn_cast<ConstantInt>(StrideVal);
    if (StrideCI) {
      int64_t ConstantStride = 0;
      if (!AIEIRUtils::isChainLinkCandidate(BackGEP, ConstantStride))
        continue;
    } else if (!L->isLoopInvariant(StrideVal)) {
      continue;
    }

    // --- Pattern check ---
    // Skip PHIs that are already in load-base form (Pattern 2): the phi (or
    // any transparent AddrSpaceCast of it) is used directly by a load/store
    // without an intervening GEP.
    if (hasDirectMemAccess(&Phi)) {
      LLVM_DEBUG(dbgs() << "ILPO:   Skip phi (already Pattern 2): " << Phi
                        << "\n");
      continue;
    }

    // --- Safety checks ---
    if (IsLiveOut(&Phi)) {
      LLVM_DEBUG(dbgs() << "ILPO:   Skip phi (live-out): " << Phi << "\n");
      continue;
    }
    if (IsLiveOut(BackGEP)) {
      LLVM_DEBUG(dbgs() << "ILPO:   Skip phi (back-edge GEP live-out): " << Phi
                        << "\n");
      continue;
    }

    // --- User tree validation ---
    // Recursively validate all users of the phi (excluding the back-edge GEP).
    // Collect adjustable sibling GEPs; bail out if any unrecognized user is
    // found (e.g. a non-constant GEP, a cast-then-GEP we cannot adjust, etc.).
    SmallVector<GetElementPtrInst *, 4> SiblingGEPs;
    if (!collectValidUsers(&Phi, BackGEP, Body, SiblingGEPs)) {
      LLVM_DEBUG(dbgs() << "ILPO:   Skip phi (unhandled user): " << Phi
                        << "\n");
      continue;
    }
    if (!StrideCI && !SiblingGEPs.empty()) {
      LLVM_DEBUG(dbgs() << "ILPO:   Skip phi (variable stride with siblings): "
                        << Phi << "\n");
      continue;
    }

    LLVM_DEBUG(dbgs() << "ILPO:   Normalizing phi: " << Phi
                      << "\n           stride = " << *StrideVal << "\n");

    // --- Transform ---
    // Pointer and index of the preheader add, new_init = base + index.
    // A "base + C" init folds into one pointer add from base,
    // base + (C + Stride), instead of two pointer adds. The scalar add is
    // hoisted above this loop; in the inner preheader it would sit on the
    // critical path of every outer iteration, and two independent pointer
    // adds are cheaper there. Each folded shift keeps a modifier register
    // live across the outer loops.
    auto FoldedInit = [&]() -> std::pair<Value *, Value *> {
      Value *Base = Phi.getIncomingValueForBlock(Preheader);
      Value *Index = StrideVal;
      auto *InitGEP = dyn_cast<GetElementPtrInst>(Base);
      Value *const Offset = InitGEP ? InitGEP->getOperand(1) : nullptr;
      const bool CanFoldOffset =
          !StrideCI && NumFoldedShifts < MaxFoldedShiftsPerLoop && InitGEP &&
          AIEIRUtils::isSimpleI8GEP(InitGEP) && isa<ConstantInt>(Offset) &&
          Offset->getType() == StrideVal->getType();
      if (!CanFoldOffset)
        return {Base, Index};
      BasicBlock *const OffsetBB = getShiftOffsetInsertionPoint(L, StrideVal);
      if (!OffsetBB || OffsetBB == Preheader)
        return {Base, Index};
      IRBuilder<> OffsetBuilder(OffsetBB->getTerminator());
      Index =
          OffsetBuilder.CreateAdd(Offset, StrideVal, Phi.getName() + ".shift");
      ++NumFoldedShifts;
      return {InitGEP->getPointerOperand(), Index};
    };
    auto [ShiftBase, Shift] = FoldedInit();
    IRBuilder<> PreheaderBuilder(Preheader->getTerminator());
    Value *const NewInit = PreheaderBuilder.CreateGEP(
        Int8Ty, ShiftBase, Shift, Phi.getName() + ".shifted.init");
    Phi.setIncomingValueForBlock(Preheader, NewInit);

    // Phi now lands at the same address BackGEP used to compute.
    // Replace all BackGEP uses with Phi so loads use Phi directly.
    BackGEP->replaceAllUsesWith(&Phi);
    BackGEP->eraseFromParent();

    // Adjust direct sibling GEPs for the shifted PHI. Variable-stride
    // candidates have no siblings.
    for (GetElementPtrInst *GEP : SiblingGEPs) {
      if (GEP->getPointerOperand() != &Phi)
        continue;
      const ConstantInt *const OldCI = getConstantGEPLastIndex(GEP);
      const int64_t NewOffset =
          OldCI->getSExtValue() - StrideCI->getSExtValue();
      LLVM_DEBUG(dbgs() << "ILPO:   Adjusting sibling GEP offset: "
                        << OldCI->getSExtValue() << " -> " << NewOffset
                        << "\n");
      GEP->setOperand(GEP->getNumOperands() - 1,
                      ConstantInt::get(OldCI->getType(), NewOffset));
    }

    // Insert the new back-edge advancement at the END of the body.
    // Placing it last lets buildPostIncChain later reposition it after loads.
    IRBuilder<> BodyBuilder(Body->getTerminator());
    GetElementPtrInst *const NewBack =
        cast<GetElementPtrInst>(BodyBuilder.CreateGEP(Int8Ty, &Phi, StrideVal,
                                                      Phi.getName() + ".back"));
    NewBack->setIsInBounds(true);
    Phi.setIncomingValueForBlock(Body, NewBack);

    LLVM_DEBUG(dbgs() << "ILPO:   Inserted new back-edge GEP: " << *NewBack
                      << "\n");
    Changed = true;
  }
  return Changed;
}

/// Give the stores of a shared load/store cursor their own pointer PHI.
///
/// Candidates are pointer PHIs whose back-edge value is a GEP by a
/// loop-invariant stride used only by the PHI, whose user tree only consists
/// of constant-offset GEPs, addrspacecasts and memory addresses in the loop
/// body, and that are the address of at least one load and of at least one
/// store whose value depends on one of these loads in the same iteration.
///
///   Before:
///     %p      = phi ptr [ %init, %preheader ], [ %p.next, %body ]
///     %p.hi   = getelementptr i8, ptr %p, i20 64
///     %v      = load ..., ptr %p.hi
///     %p.next = getelementptr i8, ptr %p, i20 S
///     store f(%v), ptr %p.hi
///
///   After:
///     %p         = phi ptr [ %init, %preheader ], [ %p.next, %body ]
///     %p.st      = phi ptr [ %init, %preheader ], [ %p.next.st, %body ]
///     %p.hi      = getelementptr i8, ptr %p, i20 64
///     %p.hi.st   = getelementptr i8, ptr %p.st, i20 64
///     %v         = load ..., ptr %p.hi
///     %p.next    = getelementptr i8, ptr %p, i20 S
///     store f(%v), ptr %p.hi.st
///     %p.next.st = getelementptr i8, ptr %p.st, i20 S   ; at end of body
///
/// All stores of the cursor move to the new PHI; the loads stay. Each split
/// keeps one more pointer register live in the loop, so at most
/// aie-ilpo-max-cursor-splits PHIs are split per loop.
bool AIEInnerLoopPointerOptimizer::splitLoadStoreCursors(
    InnerLoopStructure &ILS) {
  LLVM_DEBUG(dbgs() << "ILPO: Splitting shared load/store cursors\n");

  BasicBlock *const Body = ILS.getBody();
  BasicBlock *const Preheader = ILS.getPreheader();
  Loop *const L = ILS.getLoop();

  struct Candidate {
    PHINode *Phi;
    GetElementPtrInst *BackGEP;
    SmallVector<StoreInst *, 4> Stores;
  };
  SmallVector<Candidate, 2> Candidates;

  for (PHINode &Phi : Body->phis()) {
    if (Candidates.size() >= MaxCursorSplitsPerLoop)
      break;
    if (!Phi.getType()->isPointerTy() || Phi.getNumIncomingValues() != 2)
      continue;

    // --- Structural check ---
    // The back-edge value must be phi + loop-invariant stride, and nothing
    // else may use it: the new PHI repeats the same address sequence.
    auto *const BackGEP =
        dyn_cast<GetElementPtrInst>(Phi.getIncomingValueForBlock(Body));
    if (!BackGEP || BackGEP->getPointerOperand() != &Phi ||
        !AIEIRUtils::isSimpleI8GEP(BackGEP) || !BackGEP->hasOneUse() ||
        !L->isLoopInvariant(BackGEP->getOperand(1)))
      continue;

    // --- User tree validation ---
    SmallVector<GetElementPtrInst *, 4> AddressGEPs;
    if (!collectValidUsers(&Phi, BackGEP, Body, AddressGEPs))
      continue;

    // --- Memory accesses of the cursor ---
    SmallPtrSet<const Instruction *, 8> Loads;
    SmallVector<StoreInst *, 4> Stores;
    bool AllInBody = true;
    auto CollectAccesses = [&](Value *Node) {
      for (Instruction *MemI : AIEIRUtils::collectMemUsers(Node)) {
        AllInBody &= MemI->getParent() == Body;
        if (auto *const SI = dyn_cast<StoreInst>(MemI))
          Stores.push_back(SI);
        else
          Loads.insert(MemI);
      }
    };
    CollectAccesses(&Phi);
    for (GetElementPtrInst *GEP : AddressGEPs)
      CollectAccesses(GEP);
    if (!AllInBody || Loads.empty() || Stores.empty())
      continue;

    // --- Profitability ---
    // Only a store that waits for a load of the same cursor turns the shared
    // post-increment into a recurrence.
    if (llvm::none_of(Stores, [&](const StoreInst *SI) {
          return storedValueDependsOn(SI, Loads, Body);
        })) {
      LLVM_DEBUG(dbgs() << "ILPO:   Skip phi (no store depends on a load): "
                        << Phi << "\n");
      continue;
    }

    Candidates.push_back({&Phi, BackGEP, std::move(Stores)});
  }

  // --- Transform ---
  for (Candidate &C : Candidates) {
    LLVM_DEBUG(dbgs() << "ILPO:   Splitting store cursor off phi: " << *C.Phi
                      << "\n");
    PHINode *const StorePhi =
        PHINode::Create(C.Phi->getType(), 2, C.Phi->getName() + ".st",
                        std::next(C.Phi->getIterator()));
    auto *const StoreBack = cast<GetElementPtrInst>(C.BackGEP->clone());
    StoreBack->setOperand(0, StorePhi);
    StoreBack->setName(C.BackGEP->getName() + ".st");
    // Placed last, like normalizePhiToLoadBase does; buildPostIncChain then
    // moves the chain GEPs after the stores that use them.
    StoreBack->insertBefore(Body->getTerminator()->getIterator());
    StorePhi->addIncoming(C.Phi->getIncomingValueForBlock(Preheader),
                          Preheader);
    StorePhi->addIncoming(StoreBack, Body);

    DenseMap<Value *, Value *> VMap;
    VMap[C.Phi] = StorePhi;
    SmallVector<WeakTrackingVH, 4> OldAddresses;
    for (StoreInst *SI : C.Stores) {
      OldAddresses.push_back(SI->getPointerOperand());
      SI->setOperand(SI->getPointerOperandIndex(),
                     getSplitCursorAddress(SI->getPointerOperand(), VMap));
    }
    // Address nodes that only fed the stores are dead now.
    RecursivelyDeleteTriviallyDeadInstructionsPermissive(OldAddresses);
  }
  return !Candidates.empty();
}

/// Reposition and re-root post-increment GEPs (Pattern 2).
///
/// For each pointer PHI used directly as a load address, this function
/// performs two sweeps over the GEP chain:
///   phi -> GEP1 (phi+d1) -> GEP2 (GEP1+d2) -> ...
///
/// Sweep 1 — Reposition:
///   Move each GEP to appear immediately after the last load that uses the
///   preceding chain node.  This creates adjacent (load, ptr+=delta) pairs
///   that allow the backend to select post-increment load instructions.
///
/// Sweep 2 — Re-root:
///   After repositioning, GEPs that are still rooted on the PHI with an
///   absolute offset (e.g. phi+128) are rewritten to be rooted on the
///   preceding GEP with a relative offset (e.g. gep1+64).  This exposes
///   the uniform step size that the backend needs for post-increment
///   instruction selection.
///
/// Example (two loads, stride split into two equal steps d1=d2=64):
///   Before:
///     %gep1  = getelementptr i8, ptr %phi,  i20 64  ; placed early
///     %gep2  = getelementptr i8, ptr %phi,  i20 128 ; absolute offset
///     %load1 = load ..., ptr %phi                    ; load at phi
///     %load2 = load ..., ptr %gep1                   ; load at phi+64
///
///   After Sweep 1 (reposition):
///     %load1 = load ..., ptr %phi                    ; load at phi
///     %gep1  = getelementptr i8, ptr %phi,  i20 64  ; after last load of phi
///     %load2 = load ..., ptr %gep1                   ; load at phi+64
///     %gep2  = getelementptr i8, ptr %phi,  i20 128 ; after last load of gep1
///
///   After Sweep 2 (re-root):
///     %load1 = load ..., ptr %phi                    ; load at phi
///     %gep1  = getelementptr i8, ptr %phi,  i20 64  ; phi + 64
///     %load2 = load ..., ptr %gep1                   ; load at phi+64
///     %gep2  = getelementptr i8, ptr %gep1, i20 64  ; gep1 + 64 (re-rooted)
bool AIEInnerLoopPointerOptimizer::buildPostIncChain(InnerLoopStructure &ILS) {
  LLVM_DEBUG(dbgs() << "ILPO: Building post-increment GEP chains\n");

  BasicBlock *const Body = ILS.getBody();
  bool Changed = false;

  for (PHINode &Phi : Body->phis()) {
    if (!Phi.getType()->isPointerTy())
      continue;

    // Only handle PHIs with direct memory uses (Pattern 2).
    if (AIEIRUtils::collectMemUsers(&Phi).empty())
      continue;

    LLVM_DEBUG(dbgs() << "ILPO:   Processing phi with direct mem uses: " << Phi
                      << "\n");

    // --- Sweep 1: Reposition ---
    // Walk the GEP chain: phi -> GEP1 -> GEP2 -> ...
    // For each node, move its successor GEP to just after the node's last load,
    // then step to that GEP and repeat.
    for (Value *Node = &Phi;;) {
      GetElementPtrInst *const NextGEP = findNextChainGEP(Node, Body);
      if (!NextGEP)
        break;

      const SmallVector<Instruction *, 4> MemUsers =
          AIEIRUtils::collectMemUsers(Node);
      Instruction *const LastLoad = AIEIRUtils::findLastInBlock(MemUsers, Body);
      if (!LastLoad)
        break;

      if (NextGEP->comesBefore(LastLoad)) {
        // Safety: do not move the GEP past any instruction that uses it.
        // E.g. if a load between the GEP and LastLoad uses the GEP result,
        // moving the GEP would place the definition after its use.
        if (hasUserBetween(NextGEP, NextGEP, LastLoad)) {
          LLVM_DEBUG(dbgs() << "ILPO:   Skip move (user between GEP and "
                               "insertion point):\n"
                            << "         GEP:   " << *NextGEP << "\n"
                            << "         After: " << *LastLoad << "\n");
        } else {
          LLVM_DEBUG(dbgs() << "ILPO:   Moving GEP after last load:\n"
                            << "         GEP:   " << *NextGEP << "\n"
                            << "         After: " << *LastLoad << "\n");
          NextGEP->moveAfter(LastLoad);
          Changed = true;
        }
      }

      Node = NextGEP;
    }

    // --- Sweep 2: Re-root ---
    // Walk the chain again.  For each GEP that is still rooted on the PHI
    // with an absolute offset, rewrite it to be rooted on the preceding GEP
    // with a relative offset (AbsOffset - PrevGEPOffset).
    // This converts "phi + 128" into "gep1 + 64" when gep1 = phi + 64.
    int64_t PrevOffset = 0; // cumulative offset of the previous chain node
    for (Value *Node = &Phi;;) {
      GetElementPtrInst *const NextGEP = findNextChainGEP(Node, Body);
      if (!NextGEP)
        break;

      // Only re-root GEPs that are still anchored on the PHI.
      if (NextGEP->getPointerOperand() == &Phi) {
        const ConstantInt *const CI = getConstantGEPLastIndex(NextGEP);
        if (CI) {
          const int64_t AbsOffset = CI->getSExtValue();
          const int64_t RelOffset = AbsOffset - PrevOffset;
          LLVM_DEBUG(dbgs() << "ILPO:   Re-rooting GEP: phi+" << AbsOffset
                            << " -> prev+" << RelOffset << "\n");
          NextGEP->setOperand(0, Node); // re-root on the previous chain node
          NextGEP->setOperand(NextGEP->getNumOperands() - 1,
                              ConstantInt::get(CI->getType(), RelOffset));
          Changed = true;
        }
      }

      // Advance: the cumulative offset of NextGEP from phi.
      const ConstantInt *const CI = getConstantGEPLastIndex(NextGEP);
      PrevOffset = CI ? CI->getSExtValue() + PrevOffset : 0;
      Node = NextGEP;
    }
  }
  return Changed;
}

namespace llvm {
FunctionPass *createAIEInnerLoopPointerOptimizerPass() {
  return new AIEInnerLoopPointerOptimizer();
}
} // namespace llvm
