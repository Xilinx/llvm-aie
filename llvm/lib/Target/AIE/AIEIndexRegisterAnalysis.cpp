//===- AIEIndexRegisterAnalysis.cpp - Symbolic index tracking ---*- C++ -*-===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//

#include "AIEIndexRegisterAnalysis.h"
#include "AIEBaseInstrInfo.h"
#include "Utils/AIELoopUtils.h"
#include "llvm/ADT/BitVector.h"
#include "llvm/ADT/PostOrderIterator.h"
#include "llvm/ADT/STLExtras.h"
#include "llvm/CodeGen/MachineBasicBlock.h"
#include "llvm/CodeGen/MachineFunction.h"
#include "llvm/CodeGen/MachineInstr.h"
#include "llvm/CodeGen/MachineOperand.h"
#include "llvm/CodeGen/ScheduleDAG.h"
#include "llvm/CodeGen/TargetRegisterInfo.h"
#include "llvm/CodeGen/TargetSubtargetInfo.h"
#include "llvm/Support/Casting.h"
#include "llvm/Support/CommandLine.h"
#include "llvm/Support/Debug.h"
#include "llvm/Support/WithColor.h"

#define DEBUG_TYPE "aie-index-reg-analysis"

using namespace llvm;
using namespace llvm::AIE;

static cl::opt<bool> EnableRelaxedAccMatrixDeps(
    "aie-relaxed-acc-matrix-deps", cl::Hidden, cl::init(true),
    cl::desc("Remove false dependencies on accumulator matrix registers "
             "when symbolic index analysis proves disjoint element access"));

// Local alias matching IndexRegAnalysis::MIRegKey for use in the
// file-scope helpers below.
using MIRegKey = std::pair<const MachineInstr *, MCRegister>;

// -----------------------------------------------------------------------
// Index register helpers
// -----------------------------------------------------------------------

static bool isIndexReg(ArrayRef<MCPhysReg> IndexRegs, MCRegister Reg) {
  return llvm::is_contained(IndexRegs, Reg);
}

/// Return the index register \p MO reads, or nullopt when it reads none. This
/// is the operand filter shared by the two queries below, so that each can
/// stop as early as its own answer allows.
static std::optional<MCRegister> indexRegUse(ArrayRef<MCPhysReg> IndexRegs,
                                             const MachineOperand &MO) {
  if (!MO.isReg() || !MO.isUse())
    return std::nullopt;
  Register Reg = MO.getReg();
  if (!Reg.isPhysical())
    return std::nullopt;
  if (!isIndexReg(IndexRegs, Reg.asMCReg()))
    return std::nullopt;
  return Reg.asMCReg();
}

SmallVector<MCRegister, 2>
llvm::AIE::findIndexRegs(ArrayRef<MCPhysReg> IndexRegs,
                         const MachineInstr &MI) {
  SmallVector<MCRegister, 2> Result;
  for (const MachineOperand &MO : MI.operands()) {
    std::optional<MCRegister> Reg = indexRegUse(IndexRegs, MO);
    if (Reg && !llvm::is_contained(Result, *Reg))
      Result.push_back(*Reg);
  }
  return Result;
}

/// Return true if \p MI reads one of \p IndexRegs. Deliberately not phrased as
/// findIndexRegs(...).empty(): this runs on every MI of every sweep and only
/// needs the first hit, not the deduplicated set.
static bool usesIndexReg(ArrayRef<MCPhysReg> IndexRegs,
                         const MachineInstr &MI) {
  return llvm::any_of(MI.operands(), [&](const MachineOperand &MO) {
    return indexRegUse(IndexRegs, MO).has_value();
  });
}

/// Return the index registers \p MF names, in the order the target declares
/// them. A register the function never mentions cannot be read, written or
/// queried, so tracking it only inflates the per-program-point state.
static SmallVector<MCPhysReg, 8>
findUsedIndexRegs(const MachineFunction &MF, ArrayRef<MCPhysReg> IndexRegs) {
  BitVector Seen(IndexRegs.size());
  for (const MachineBasicBlock &MBB : MF)
    for (const MachineInstr &MI : MBB)
      for (const MachineOperand &MO : MI.operands()) {
        if (!MO.isReg() || !MO.getReg().isPhysical())
          continue;
        const auto *It = llvm::find(IndexRegs, MO.getReg().asMCReg());
        if (It != IndexRegs.end())
          Seen.set(std::distance(IndexRegs.begin(), It));
      }

  SmallVector<MCPhysReg, 8> Used;
  for (unsigned I = 0, E = IndexRegs.size(); I != E; ++I)
    if (Seen[I])
      Used.push_back(IndexRegs[I]);
  return Used;
}

// -----------------------------------------------------------------------
// IndexRegState
// -----------------------------------------------------------------------

void IndexRegState::clear() {
  Values.clear();
  Differences.clear();
}

const IndexExpr *IndexRegState::get(MCRegister Reg) const {
  auto It = Values.find(Reg);
  if (It == Values.end())
    return nullptr;
  return It->second;
}

void IndexRegState::set(MCRegister Reg, const IndexExpr *V) { Values[Reg] = V; }

const IndexExpr *IndexRegState::getDifference(MCRegister A,
                                              MCRegister B) const {
  assert(A != B && "a register's difference with itself is zero by definition "
                   "and is not stored");
  auto It = Differences.find({A, B});
  return It == Differences.end() ? nullptr : It->second;
}

void IndexRegState::setDifference(MCRegister A, MCRegister B,
                                  const IndexExpr *V) {
  assert(A != B && "a register's difference with itself is zero by definition "
                   "and is not stored");
  Differences[{A, B}] = V;
}

void IndexRegState::setAllUnknown(ArrayRef<MCPhysReg> IndexRegs) {
  for (MCPhysReg Reg : IndexRegs) {
    Values[Reg] = nullptr;
    for (MCPhysReg Other : IndexRegs)
      if (Other != Reg)
        setDifference(Reg, Other, nullptr);
  }
}

void IndexRegState::print(ArrayRef<MCPhysReg> IndexRegs, raw_ostream &OS,
                          const TargetRegisterInfo *TRI) const {
  for (MCPhysReg Reg : IndexRegs) {
    auto It = Values.find(Reg);
    if (It == Values.end())
      continue;
    if (TRI)
      OS << printReg(Reg, TRI);
    else
      OS << "$idx";
    OS << " = ";
    if (It->second)
      OS << *It->second;
    else
      OS << "Unknown";
    OS << "  ";
  }
}

/// Print one direction per register pair, skipping pairs without a usable
/// relation. \p Lookup supplies A - B so that both a state and the recorded
/// per-MI relations can be printed the same way. \p TRI is required: without
/// register names every pair renders identically.
static void printDifferenceMatrix(
    ArrayRef<MCPhysReg> IndexRegs, raw_ostream &OS,
    const TargetRegisterInfo &TRI,
    function_ref<const IndexExpr *(MCRegister, MCRegister)> Lookup) {
  for (unsigned RegAIdx = 0; RegAIdx < IndexRegs.size(); ++RegAIdx) {
    for (unsigned RegBIdx = RegAIdx + 1; RegBIdx < IndexRegs.size();
         ++RegBIdx) {
      MCPhysReg A = IndexRegs[RegAIdx];
      MCPhysReg B = IndexRegs[RegBIdx];
      const IndexExpr *Difference = Lookup(A, B);
      if (!Difference || isa<UnknownIndex>(Difference))
        continue;
      OS << printReg(A, &TRI) << '-' << printReg(B, &TRI) << " = "
         << *Difference << "  ";
    }
  }
}

void IndexRegState::printDifferences(ArrayRef<MCPhysReg> IndexRegs,
                                     raw_ostream &OS,
                                     const TargetRegisterInfo &TRI) const {
  printDifferenceMatrix(IndexRegs, OS, TRI, [this](MCRegister A, MCRegister B) {
    return getDifference(A, B);
  });
}

/// Shift a tracked difference by \p Offset, propagating "not tracked".
static const IndexExpr *offsetDifference(IndexExprContext &Ctx,
                                         const IndexExpr *Difference,
                                         int64_t Offset) {
  return Difference ? Ctx.getAddition(Difference, Offset) : nullptr;
}

void IndexRegState::interpretMI(ArrayRef<MCPhysReg> IndexRegs,
                                const AIEBaseInstrInfo &TII,
                                const MachineInstr &MI, IndexExprContext &Ctx) {
  if (MI.isCall()) {
    setAllUnknown(IndexRegs);
    return;
  }

  auto Effects = TII.classifyIndexRegEffects(MI);
  // Dst - Reg and Reg - Dst, in that order.
  using DifferencePair = std::pair<const IndexExpr *, const IndexExpr *>;
  // Relate Dst to every other tracked register. Both directions of a pair are
  // written together, so the sign relationship between them appears once per
  // case rather than once per store.
  auto RelateToOthers = [&](MCRegister Dst,
                            function_ref<DifferencePair(MCRegister)> Relate) {
    for (MCPhysReg Reg : IndexRegs) {
      if (Reg == Dst)
        continue;
      auto [DstMinusReg, RegMinusDst] = Relate(Reg);
      setDifference(Dst, Reg, DstMinusReg);
      setDifference(Reg, Dst, RegMinusDst);
    }
  };
  for (const auto &E : Effects) {
    switch (E.K) {
    case IndexRegEffect::SetConstant: {
      const IndexExpr *NewValue = Ctx.getConstant(E.Imm);
      set(E.Dst, NewValue);
      // Only registers whose value is a bare constant get a relation here.
      // A loop counter (constant leaf under Linear wrappers) has an exact
      // difference this misses; an Unknown leaf has none worth storing, since
      // isDisjointFrom rejects a mismatched leaf against the queried zero.
      RelateToOthers(E.Dst, [&](MCRegister Reg) -> DifferencePair {
        std::optional<IndexValue> RegMinusDst;
        if (const IndexExpr *Other = get(Reg))
          RegMinusDst = tryComputeOffset(*NewValue, *Other);
        if (!RegMinusDst)
          return {nullptr, nullptr};
        return {Ctx.getConstant(-RegMinusDst->value()),
                Ctx.getConstant(RegMinusDst->value())};
      });
      break;
    }
    case IndexRegEffect::AddImm: {
      set(E.Dst, Ctx.getAddition(get(E.Src), E.Imm));
      // Dst inherits Src's relations, shifted by Imm. The self-pair is not
      // stored, so resolve it on read: Reg == Src is how Dst - Src = Imm is
      // derived. RelateToOthers skipping Dst also keeps every write off the
      // slots these reads use, which is what makes reading in place correct
      // when Dst and Src are the same register.
      auto DifferenceOrZero = [&](MCRegister A, MCRegister B) {
        return A == B ? Ctx.getConstant(0) : getDifference(A, B);
      };
      RelateToOthers(E.Dst, [&](MCRegister Reg) -> DifferencePair {
        return {offsetDifference(Ctx, DifferenceOrZero(E.Src, Reg), E.Imm),
                offsetDifference(Ctx, DifferenceOrZero(Reg, E.Src), -E.Imm)};
      });
      break;
    }
    case IndexRegEffect::SetUnknown:
      // nullptr is promoted to a cached Unknown by promoteUnknowns.
      set(E.Dst, nullptr);
      RelateToOthers(E.Dst, [](MCRegister) -> DifferencePair {
        return {nullptr, nullptr};
      });
      break;
    case IndexRegEffect::None:
      break;
    }
  }

  // The target hook must list all effects explicitly. Assert that no
  // index register def was missed.
  assert([&]() {
    for (const MachineOperand &MO : MI.operands()) {
      if (!MO.isReg() || !MO.isDef())
        continue;
      Register Reg = MO.getReg();
      if (Reg.isPhysical() && isIndexReg(IndexRegs, Reg.asMCReg()) &&
          !llvm::any_of(Effects, [&](const IndexRegEffect &E) {
            return E.Dst == Reg.asMCReg();
          }))
        return false;
    }
    return true;
  }() && "classifyIndexRegEffects missed an index register def");
}

// -----------------------------------------------------------------------
// Meet logic
// -----------------------------------------------------------------------

/// Meet an entry-edge value with a backedge value at a loop header.
/// Acts as a widening operator: detects the per-iteration stride and
/// wraps \p EntryVal in a Linear.
///
/// \p PrevEntry is the value the loop body actually consumed on the
/// previous fixed-point sweep. The stride is BackedgeVal - PrevEntry.
/// We always widen around \p EntryVal (the current forward-edge meet),
/// not PrevEntry, so that progress from enclosing loops propagates
/// through this header. Cache deduplication ensures pointer stability
/// when nothing changed, so convergence works without special-casing.
static const IndexExpr *meetLoopHeader(const IndexExpr *EntryVal,
                                       const IndexExpr *BackedgeVal,
                                       const MachineBasicBlock *Header,
                                       const IndexExpr *PrevEntry,
                                       IndexExprContext &Ctx) {
  assert(EntryVal && "EntryVal should always be promoted by promoteUnknowns");

  // Exit states never hold null, so only a header with several backedges can
  // land here: their join exceeded the choice cap.
  if (!BackedgeVal)
    return nullptr;

  // Forward and backedge agree. No widening needed.
  if (EntryVal == BackedgeVal)
    return EntryVal;

  // Compute per-iteration stride: the body consumed PrevEntry on the
  // previous sweep and produced BackedgeVal.
  assert(PrevEntry && "PrevEntry should always be promoted by promoteUnknowns");
  auto Delta = tryComputeOffset(*PrevEntry, *BackedgeVal);
  if (!Delta)
    return nullptr;

  // The transfer function is deterministic for a fixed input, but projection
  // resolves a predecessor's counter on its exit edge, so what reaches this
  // header changes between sweeps as an enclosing loop settles. A stride that
  // contradicts the one this header already carries is a recurrence we cannot
  // describe, not a broken invariant.
  if (const auto *L = dyn_cast<LinearIndex>(PrevEntry))
    if (L->getOrigin() == Header && L->getStride() != *Delta)
      return nullptr;

  // Widen around the current entry value. EntryVal may have changed
  // since the previous sweep (e.g. an upstream loop stabilized), but
  // the stride is a property of this loop body's transfer function
  // and remains valid regardless.
  return Ctx.getLinear(EntryVal, Delta->value(), Header);
}

/// Resolve the counter of \p Loop to its last iteration, turning a value that
/// varies across the loop into the single value leaving it.
///
/// Only a Linear at the root is resolved. A value that has since been widened
/// by an enclosing loop keeps its counter, which costs precision but stays
/// sound.
static const IndexExpr *projectLoopExit(const IndexExpr *Expr,
                                        const MachineBasicBlock *Loop,
                                        int64_t TripCount,
                                        IndexExprContext &Ctx) {
  if (!Expr)
    return nullptr;

  if (const auto *Choice = dyn_cast<ChoiceIndex>(Expr)) {
    SmallVector<ChoiceInput, IndexChoiceMaxLeavesDefault> Inputs;
    for (const ChoiceInput &Input : Choice->getInputs())
      Inputs.push_back(
          {Input.Incoming, projectLoopExit(Input.Value, Loop, TripCount, Ctx)});
    return Ctx.getChoice(Choice->getJoin(), Inputs);
  }

  if (const auto *Linear = dyn_cast<LinearIndex>(Expr))
    if (Linear->getOrigin() == Loop) {
      const int64_t Iterations = (TripCount - 1) % IndexModulus;
      return Ctx.getAddition(Linear->getBase(),
                             Iterations * Linear->getStride().value());
    }

  return Expr;
}

// -----------------------------------------------------------------------
// Single-MBB analysis
// -----------------------------------------------------------------------

/// Result of analyzing a single MBB: the exit state and per-MI snapshots
/// of index register values at each use point.
struct IndexRegAnalysisResult {
  IndexRegState ExitState;
  DenseMap<MIRegKey, const IndexExpr *> MIIndexValues;
  DenseMap<MIRegPairKey, const IndexExpr *> MIIndexDifferences;
};

/// Promote nullptr register values to cached Unknown expressions.
template <typename KeyT, typename MakeKeyFn>
static void promoteUnknowns(IndexRegState &State, ArrayRef<MCPhysReg> IndexRegs,
                            IndexExprContext &Ctx,
                            DenseMap<KeyT, const IndexExpr *> &Cache,
                            MakeKeyFn MakeKey) {
  for (MCPhysReg Reg : IndexRegs) {
    if (State.get(Reg) == nullptr) {
      auto Key = MakeKey(Reg);
      auto &Slot = Cache[Key];
      if (!Slot)
        Slot = Ctx.getUnknown();
      State.set(Reg, Slot);
    }
  }
}

/// Promote null differences to cached Unknown expressions, for the same
/// convergence reason as promoteUnknowns. Self-pairs are never stored, so
/// there is nothing to promote for them; getIndexDifference resolves them to
/// zero on read.
template <typename KeyT, typename MakeKeyFn>
static void promoteUnknownDifferences(IndexRegState &State,
                                      ArrayRef<MCPhysReg> IndexRegs,
                                      IndexExprContext &Ctx,
                                      DenseMap<KeyT, const IndexExpr *> &Cache,
                                      MakeKeyFn MakeKey) {
  for (MCPhysReg A : IndexRegs) {
    for (MCPhysReg B : IndexRegs) {
      if (A == B)
        continue;
      if (State.getDifference(A, B))
        continue;
      auto &Slot = Cache[MakeKey(A, B)];
      if (!Slot)
        Slot = Ctx.getUnknown();
      State.setDifference(A, B, Slot);
    }
  }
}

/// Analyze a single MBB: walk instructions in order, snapshot index register
/// values at each use, and return exit state plus per-MI snapshots.
///
/// Entry-level nullptr -> Unknown promotion is done by the caller
/// (analyzeFunction) before invoking this function. Mid-block promotions
/// (after instructions that produce nullptr) are handled here using
/// the MidBlockUnknownCache for stable pointers across iterations.
static IndexRegAnalysisResult
analyzeMBB(ArrayRef<MCPhysReg> IndexRegs, const AIEBaseInstrInfo &TII,
           const MachineBasicBlock &MBB, const IndexRegState &EntryState,
           IndexExprContext &Ctx,
           DenseMap<MIRegKey, const IndexExpr *> &MidBlockCache,
           DenseMap<MIRegPairKey, const IndexExpr *> &MidBlockDifferenceCache) {
  IndexRegAnalysisResult Result;
  IndexRegState State = EntryState;

  for (const MachineInstr &MI : MBB) {
    // Snapshot the whole state: an instruction is a query point for every
    // tracked register, not only the ones it uses.
    if (usesIndexReg(IndexRegs, MI)) {
      for (MCPhysReg Reg : IndexRegs)
        Result.MIIndexValues[{&MI, Reg}] = State.get(Reg);
      for (MCPhysReg A : IndexRegs)
        for (MCPhysReg B : IndexRegs)
          if (A != B)
            Result.MIIndexDifferences[{&MI, {A, B}}] =
                State.getDifference(A, B);
    }

    State.interpretMI(IndexRegs, TII, MI, Ctx);

    // Promote nullptr values produced by this MI to cached Unknowns.
    promoteUnknowns(State, IndexRegs, Ctx, MidBlockCache,
                    [&MI](MCPhysReg Reg) -> MIRegKey { return {&MI, Reg}; });
    promoteUnknownDifferences(State, IndexRegs, Ctx, MidBlockDifferenceCache,
                              [&MI](MCPhysReg A, MCPhysReg B) -> MIRegPairKey {
                                return {&MI, {A, B}};
                              });
  }

  Result.ExitState = State;
  return Result;
}

// -----------------------------------------------------------------------
// Whole-function analysis
// -----------------------------------------------------------------------

std::optional<IndexRegState> IndexRegAnalysis::meetPredecessors(
    const MachineBasicBlock *MBB,
    function_ref<bool(const MachineBasicBlock *)> Accept) const {
  SmallVector<std::pair<const MachineBasicBlock *, const IndexRegState *>, 4>
      Preds;
  for (const MachineBasicBlock *Pred : MBB->predecessors()) {
    if (!Accept(Pred))
      continue;
    auto It = MBBExitStates.find(Pred);
    if (It == MBBExitStates.end())
      // An accepted predecessor has no exit state yet (not processed in
      // this sweep). In practice this only happens for backedge
      // predecessors on the first sweep, when none of them have been
      // visited. Return nullopt so the caller knows the meet is
      // incomplete rather than silently computing a partial result.
      return std::nullopt;
    Preds.emplace_back(Pred, &It->second);
  }
  if (Preds.empty())
    return std::nullopt;

  // A predecessor that is itself a loop has finished iterating on this edge,
  // so its counter resolves to the last iteration. The self edge is the
  // backedge, where it has not finished.
  SmallVector<std::optional<int64_t>, 4> ExitCounts;
  for (auto [Pred, State] : Preds)
    ExitCounts.push_back(Pred == MBB
                             ? std::nullopt
                             : AIELoopUtils::getExactTripCount(*Pred, *TII));

  auto ProjectedInput = [&](unsigned I, const IndexExpr *V) -> ChoiceInput {
    const MachineBasicBlock *Pred = Preds[I].first;
    if (!ExitCounts[I])
      return {Pred, V};
    return {Pred, projectLoopExit(V, Pred, *ExitCounts[I], Ctx)};
  };

  IndexRegState Result;
  for (MCPhysReg Reg : IndexRegs) {
    SmallVector<ChoiceInput, IndexChoiceMaxLeavesDefault> Inputs;
    for (unsigned PredIdx = 0, PredsSize = Preds.size(); PredIdx != PredsSize;
         ++PredIdx)
      Inputs.push_back(
          ProjectedInput(PredIdx, Preds[PredIdx].second->get(Reg)));
    Result.set(Reg, Ctx.getChoice(MBB, Inputs));
  }
  for (MCPhysReg A : IndexRegs) {
    for (MCPhysReg B : IndexRegs) {
      if (A == B)
        continue;
      SmallVector<ChoiceInput, IndexChoiceMaxLeavesDefault> Inputs;
      for (unsigned I = 0, E = Preds.size(); I != E; ++I)
        Inputs.push_back(
            ProjectedInput(I, Preds[I].second->getDifference(A, B)));
      Result.setDifference(A, B, Ctx.getChoice(MBB, Inputs));
    }
  }
  return Result;
}

IndexRegState IndexRegAnalysis::computeEntryState(
    const MachineBasicBlock *MBB,
    const DenseMap<const MachineBasicBlock *, unsigned> &RPOIndex) {
  // Identify which predecessor edges are backedges in the RPO ordering.
  // In irreducible flow the classification may be arbitrary, but the
  // analysis remains sound because incompatible structures cause
  // tryComputeOffset to fail in meetLoopHeader, preventing spurious Linears.
  unsigned MBBIdx = RPOIndex.lookup(MBB);
  auto IsBackedge = [&RPOIndex, MBBIdx](const MachineBasicBlock *Pred) {
    auto It = RPOIndex.find(Pred);
    return It != RPOIndex.end() && It->second >= MBBIdx;
  };

  bool IsHeader = llvm::any_of(MBB->predecessors(), IsBackedge);

  if (!IsHeader) {
    if (auto Meet = meetPredecessors(
            MBB, [](const MachineBasicBlock *) { return true; }))
      return *Meet;
    return IndexRegState::allUnknown(IndexRegs);
  }

  // Loop header: meet forward and backedge predecessors separately.
  auto EntryMeet = meetPredecessors(
      MBB, [&](const MachineBasicBlock *P) { return !IsBackedge(P); });
  auto BackedgeMeet = meetPredecessors(
      MBB, [&](const MachineBasicBlock *P) { return IsBackedge(P); });

  // No forward info (e.g. entry block with a self-loop). Start unknown.
  if (!EntryMeet)
    return IndexRegState::allUnknown(IndexRegs);

  // Promote now so meetLoopHeader has a base to widen around.
  promoteUnknowns(*EntryMeet, IndexRegs, Ctx, EntryUnknownCache,
                  [MBB](MCPhysReg Reg) -> MBBRegKey { return {MBB, Reg}; });
  promoteUnknownDifferences(*EntryMeet, IndexRegs, Ctx,
                            EntryDifferenceUnknownCache,
                            [MBB](MCPhysReg A, MCPhysReg B) -> MBBRegPairKey {
                              return {MBB, {A, B}};
                            });

  // No backedge info yet (first sweep). Use the forward entry value
  // without widening.
  if (!BackedgeMeet)
    return *EntryMeet;

  const IndexRegState &PrevEntry = MBBEntryStates[MBB];
  IndexRegState NewEntry;
  for (MCPhysReg Reg : IndexRegs)
    NewEntry.set(Reg,
                 meetLoopHeader(EntryMeet->get(Reg), BackedgeMeet->get(Reg),
                                MBB, PrevEntry.get(Reg), Ctx));
  for (MCPhysReg A : IndexRegs)
    for (MCPhysReg B : IndexRegs)
      if (A != B)
        NewEntry.setDifference(
            A, B,
            meetLoopHeader(EntryMeet->getDifference(A, B),
                           BackedgeMeet->getDifference(A, B), MBB,
                           PrevEntry.getDifference(A, B), Ctx));
  return NewEntry;
}

void IndexRegAnalysis::reset() {
  Ctx.clear();
  MBBEntryStates.clear();
  MBBExitStates.clear();
  AllMIIndexValues.clear();
  AllMIIndexDifferences.clear();
  EntryUnknownCache.clear();
  MidBlockUnknownCache.clear();
  EntryDifferenceUnknownCache.clear();
  MidBlockDifferenceUnknownCache.clear();
}

void IndexRegAnalysis::analyzeFunction(MachineFunction &MF,
                                       const AIEBaseInstrInfo &InstrInfo) {
  TII = &InstrInfo;
  IndexRegs = findUsedIndexRegs(MF, TII->getIndexRegisters());

  reset();

  // Compute RPO traversal order and assign RPO indices.
  SmallVector<MachineBasicBlock *, 32> RPO;
  DenseMap<const MachineBasicBlock *, unsigned> RPOIndex;
  for (MachineBasicBlock *MBB :
       ReversePostOrderTraversal<MachineFunction *>(&MF)) {
    RPOIndex[MBB] = RPO.size();
    RPO.push_back(MBB);
  }

  for (const MachineBasicBlock &MBB : MF)
    MBBEntryStates[&MBB].setAllUnknown(IndexRegs);

  // Single RPO fixed-point. Loop headers are detected by RPO backedge
  // analysis: an edge P -> B where RPOIndex[P] >= RPOIndex[B] is a
  // backedge, making B a loop header.
  //
  // Convergence takes three RPO sweeps for a single loop level: one to
  // propagate forward values, one to widen each header with a Linear
  // (meetLoopHeader), and one to confirm stability. Differences are
  // recomputed from the values of the same sweep and widened by the same
  // operator, so they never settle later than the values do. Nesting and
  // irreducible flow cost more iterations. If the analysis still has not
  // converged the result is conservatively discarded by the check below.
  constexpr int MaxIterations = 10;
  bool Changed = true;
  for (int Iter = 0; Iter < MaxIterations && Changed; ++Iter) {
    Changed = false;

    for (MachineBasicBlock *MBB : RPO) {
      IndexRegState NewEntry = computeEntryState(MBB, RPOIndex);

      // Promote nullptr values to cached Unknown expressions for stable
      // pointer identity across iterations.
      promoteUnknowns(NewEntry, IndexRegs, Ctx, EntryUnknownCache,
                      [MBB](MCPhysReg Reg) -> MBBRegKey { return {MBB, Reg}; });
      promoteUnknownDifferences(
          NewEntry, IndexRegs, Ctx, EntryDifferenceUnknownCache,
          [MBB](MCPhysReg A, MCPhysReg B) -> MBBRegPairKey {
            return {MBB, {A, B}};
          });

      IndexRegState &OldEntry = MBBEntryStates[MBB];
      if (!(NewEntry == OldEntry)) {
        OldEntry = NewEntry;
        Changed = true;
      }

      auto Result =
          analyzeMBB(IndexRegs, *TII, *MBB, NewEntry, Ctx, MidBlockUnknownCache,
                     MidBlockDifferenceUnknownCache);
      MBBExitStates[MBB] = Result.ExitState;
      for (auto &[Key, Val] : Result.MIIndexValues)
        AllMIIndexValues[Key] = Val;
      // Erase rather than skip: a later sweep can degrade a pair an earlier
      // one resolved, and a stale precise relation would be unsound.
      for (auto &[Key, Val] : Result.MIIndexDifferences) {
        if (Val && !isa<UnknownIndex>(Val))
          AllMIIndexDifferences[Key] = Val;
        else
          AllMIIndexDifferences.erase(Key);
      }
    }
  }
  if (Changed) {
    // Convergence failure means downstream consumers cannot trust any
    // recorded value. Drop everything so getIndexValue returns nullptr
    // and disjointness queries conservatively answer "not disjoint".
    WithColor::warning() << "AIE index register analysis did not converge "
                            "for function '"
                         << MF.getName() << "'; results discarded\n";
    reset();
    return;
  }

  LLVM_DEBUG({
    const TargetRegisterInfo *TRI = MF.getSubtarget().getRegisterInfo();
    dbgs() << "=== Index Register Analysis Results for '" << MF.getName()
           << "' ===\n";
    for (const MachineBasicBlock &MBB : MF) {
      dbgs() << "BB#" << MBB.getNumber() << " entry: ";
      MBBEntryStates[&MBB].print(IndexRegs, dbgs(), TRI);
      dbgs() << "\n";
      dbgs() << "BB#" << MBB.getNumber() << " entry differences: ";
      MBBEntryStates[&MBB].printDifferences(IndexRegs, dbgs(), *TRI);
      dbgs() << "\n";
      dbgs() << "BB#" << MBB.getNumber() << " exit:  ";
      MBBExitStates[&MBB].print(IndexRegs, dbgs(), TRI);
      dbgs() << "\n";
      dbgs() << "BB#" << MBB.getNumber() << " exit differences:  ";
      MBBExitStates[&MBB].printDifferences(IndexRegs, dbgs(), *TRI);
      dbgs() << "\n";
      // Every tracked register at every query point, which is what the
      // per-MI snapshot records and what a state print cannot show.
      for (const MachineInstr &MI : MBB) {
        if (!usesIndexReg(IndexRegs, MI))
          continue;
        dbgs() << "BB#" << MBB.getNumber() << " before "
               << TII->getName(MI.getOpcode()) << " values: ";
        for (MCPhysReg Reg : IndexRegs)
          if (const IndexExpr *V = getIndexValue(&MI, Reg))
            dbgs() << printReg(Reg, TRI) << " = " << *V << "  ";
        dbgs() << "\n";
        dbgs() << "BB#" << MBB.getNumber() << " before "
               << TII->getName(MI.getOpcode()) << " differences: ";
        printDifferenceMatrix(IndexRegs, dbgs(), *TRI,
                              [&](MCRegister A, MCRegister B) {
                                return getIndexDifference(&MI, A, B);
                              });
        dbgs() << "\n";
      }
    }
  });
}

const IndexExpr *IndexRegAnalysis::getIndexDifference(const MachineInstr *MI,
                                                      MCRegister A,
                                                      MCRegister B) const {
  // The self-difference is zero by definition and is not stored. Resolve it
  // here so callers comparing a register against itself across iterations
  // still get a usable relation.
  if (A == B)
    return Ctx.getConstant(0);
  auto It = AllMIIndexDifferences.find({MI, {A, B}});
  return It == AllMIIndexDifferences.end() ? nullptr : It->second;
}

const IndexExpr *IndexRegAnalysis::getIndexValue(const MachineInstr *MI,
                                                 MCRegister Reg,
                                                 int Iteration) const {
  auto It = AllMIIndexValues.find({MI, Reg});
  if (It == AllMIIndexValues.end())
    return nullptr;

  const IndexExpr *V = It->second;
  if (Iteration == 0 || !V)
    return V;

  // Project each alternative separately: the choice itself does not depend on
  // the iteration, only the values selected by it do.
  auto Project = [&](auto &Self, const IndexExpr *E) -> const IndexExpr * {
    if (const auto *Choice = dyn_cast<ChoiceIndex>(E)) {
      SmallVector<ChoiceInput, IndexChoiceMaxLeavesDefault> Inputs;
      for (const ChoiceInput &Input : Choice->getInputs())
        Inputs.push_back({Input.Incoming, Self(Self, Input.Value)});
      return Ctx.getChoice(Choice->getJoin(), Inputs);
    }

    // A Linear from an enclosing loop describes a stride per iteration of
    // that loop, not of the one containing this MI.
    int Stride = 0;
    if (const auto *L = dyn_cast<LinearIndex>(E))
      if (L->getOrigin() == MI->getParent())
        Stride = L->getStride().value();
    return Ctx.getAddition(E, Iteration * Stride);
  };
  return Project(Project, V);
}

std::optional<IndexIterationDomain>
IndexRegAnalysis::getIterationDomain(const MachineBasicBlock *LoopBlock) const {
  if (!LoopBlock)
    return std::nullopt;
  auto UpperBound = AIELoopUtils::getIterationUpperBound(*LoopBlock);
  if (!UpperBound)
    return std::nullopt;
  return IndexIterationDomain(LoopBlock, *UpperBound);
}

bool IndexRegAnalysis::areRelationallyDisjoint(
    const MachineInstr *MIA, MCRegister IdxRegA, int IterA,
    const MachineInstr *MIB, MCRegister IdxRegB, int IterB,
    std::optional<IndexIterationDomain> Domain) const {
  const IndexExpr *Relation = getIndexDifference(MIA, IdxRegA, IdxRegB);
  const IndexExpr *AAtA = getIndexValue(MIA, IdxRegA);
  const IndexExpr *BAtA = getIndexValue(MIA, IdxRegB);
  const IndexExpr *BAtB = getIndexValue(MIB, IdxRegB);
  const IndexExpr *AAtIterA = getIndexValue(MIA, IdxRegA, IterA);
  const IndexExpr *BAtIterB = getIndexValue(MIB, IdxRegB, IterB);
  if (!Relation || !AAtA || !BAtA || !BAtB || !AAtIterA || !BAtIterB)
    return false;

  // Relation is A - B at MIA in iteration 0. Move B to MIB and both registers
  // to the queried iterations:
  //   A@MIA,IterA - B@MIB,IterB
  //     = Relation - (B@MIB - B@MIA) + (A@IterA - A@0) - (B@IterB - B@0)
  // Each correction is an offset between two values of a single register,
  // which is what tryComputeOffset can supply even where the two registers
  // have nothing in common.
  auto BPositionDelta = tryComputeOffset(*BAtA, *BAtB);
  auto AIterationDelta = tryComputeOffset(*AAtA, *AAtIterA);
  auto BIterationDelta = tryComputeOffset(*BAtB, *BAtIterB);
  if (!BPositionDelta || !AIterationDelta || !BIterationDelta)
    return false;

  const int Adjustment = -BPositionDelta->value() + AIterationDelta->value() -
                         BIterationDelta->value();
  const IndexExpr *Difference = Ctx.getAddition(Relation, Adjustment);
  if (!areDisjoint(*Difference, *Ctx.getConstant(0), Domain))
    return false;

  LLVM_DEBUG(dbgs() << "proved relationally disjoint: " << *Difference
                    << " != 0\n");
  return true;
}

bool IndexRegAnalysis::areAccessesDisjoint(
    const MachineInstr *MIA, MCRegister IdxRegA, int IterA,
    const MachineInstr *MIB, MCRegister IdxRegB, int IterB,
    std::optional<IndexIterationDomain> Domain) const {
  if (areRelationallyDisjoint(MIA, IdxRegA, IterA, MIB, IdxRegB, IterB, Domain))
    return true;

  const IndexExpr *VA = getIndexValue(MIA, IdxRegA, IterA);
  if (!VA)
    return false;
  const IndexExpr *VB = getIndexValue(MIB, IdxRegB, IterB);
  if (!VB)
    return false;
  return areDisjoint(*VA, *VB, Domain);
}

bool IndexRegAnalysis::isFalseAccumulatorDep(
    const SDep &Dep, const MachineInstr &MI, int Iter, int PredIter,
    std::optional<IndexIterationDomain> Domain) const {
  // Targets without index registers don't run the analysis.
  if (!EnableRelaxedAccMatrixDeps || !TII)
    return false;

  const SDep::Kind K = Dep.getKind();
  if (K != SDep::Anti && K != SDep::Output && K != SDep::Data)
    return false;
  const auto *TRI = MI.getMF()->getSubtarget().getRegisterInfo();
  if (llvm::none_of(TII->getAccumulatorMatrixRegisters(), [&](MCPhysReg AR) {
        return TRI->regsOverlap(Dep.getReg(), AR);
      }))
    return false;

  const MachineInstr &PredMI = *Dep.getSUnit()->getInstr();
  const auto IdxRegs = findIndexRegs(TII->getIndexRegisters(), MI);
  const auto PredIdxRegs = findIndexRegs(TII->getIndexRegisters(), PredMI);
  if (IdxRegs.empty() || PredIdxRegs.empty())
    return false;

  // Conservatively require every (idx, idx) pair to be provably disjoint.
  // Instructions with multiple eI operands (e.g. MMAC with two indices) must
  // agree on all pairings.
  return llvm::all_of(IdxRegs, [&](MCRegister A) {
    return llvm::all_of(PredIdxRegs, [&](MCRegister B) {
      return areAccessesDisjoint(&MI, A, Iter, &PredMI, B, PredIter, Domain);
    });
  });
}
