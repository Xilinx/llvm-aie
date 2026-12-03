//===- AIEIndexExpr.cpp - Symbolic index expression types ------*- C++ -*-===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//

#include "AIEIndexExpr.h"
#include "llvm/ADT/STLExtras.h"
#include "llvm/CodeGen/MachineBasicBlock.h"
#include "llvm/Support/Casting.h"
#include "llvm/Support/CommandLine.h"
#include "llvm/Support/Debug.h"
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <numeric>

using namespace llvm;
using namespace llvm::AIE;

static cl::opt<unsigned> IndexChoiceMaxLeaves(
    "aie-index-choice-max-leaves", cl::Hidden,
    cl::init(IndexChoiceMaxLeavesDefault),
    cl::desc("[AIE] Max number of leaves in an index choice expression"));

IndexIterationDomain::IndexIterationDomain(const MachineBasicBlock *Origin,
                                           uint64_t MaxIterations)
    : Origin(Origin), MaxIterations(MaxIterations) {
  assert(Origin && "iteration domain requires a loop origin");
  // A domain must never claim fewer iterations than the loop runs, so zero is
  // only correct for a loop that provably does not execute. Such a loop is
  // never scheduled, and admitting one here would let a caller prove two
  // identical accesses disjoint.
  assert(MaxIterations > 0 &&
         "iteration domain requires a positive iteration bound");
}

// -----------------------------------------------------------------------
// Printing
// -----------------------------------------------------------------------

void IndexExpr::print(raw_ostream &OS) const {
  switch (K) {
  case Kind::Constant:
    OS << "Constant(" << cast<ConstantIndex>(this)->getValue().value() << ")";
    break;
  case Kind::Unknown:
    OS << "Unknown(@" << static_cast<const void *>(this) << ")";
    break;
  case Kind::Addition:
    OS << "Addition(";
    cast<AdditionIndex>(this)->getBase()->print(OS);
    OS << ", " << cast<AdditionIndex>(this)->getOffset() << ")";
    break;
  case Kind::Linear:
    OS << "Linear(";
    cast<LinearIndex>(this)->getBase()->print(OS);
    OS << ", " << cast<LinearIndex>(this)->getStride() << ", BB#"
       << cast<LinearIndex>(this)->getOrigin()->getNumber() << ")";
    break;
  case Kind::Choice: {
    const auto *Choice = cast<ChoiceIndex>(this);
    OS << "Choice(BB#" << Choice->getJoin()->getNumber() << ", ";
    bool First = true;
    for (const ChoiceInput &Input : Choice->getInputs()) {
      if (!First)
        OS << ", ";
      First = false;
      OS << "BB#" << Input.Incoming->getNumber() << ": ";
      Input.Value->print(OS);
    }
    OS << ")";
    break;
  }
  }
}

#if !defined(NDEBUG) || defined(LLVM_ENABLE_DUMP)
LLVM_DUMP_METHOD void IndexExpr::dump() const {
  print(dbgs());
  dbgs() << "\n";
}
#endif

raw_ostream &llvm::AIE::operator<<(raw_ostream &OS, IndexValue V) {
  return OS << V.value();
}

raw_ostream &llvm::AIE::operator<<(raw_ostream &OS, const IndexExpr &E) {
  E.print(OS);
  return OS;
}

// -----------------------------------------------------------------------
// IndexExprContext factory methods
// -----------------------------------------------------------------------

void IndexExprContext::clear() {
  ChoiceCache.clear();
  LinearCache.clear();
  AdditionCache.clear();
  ConstantCache.fill(nullptr);
  Alloc.Reset();
}

const IndexExpr *IndexExprContext::getConstant(int Value) {
  IndexValue NV(Value);
  auto &Slot = ConstantCache[NV.value()];
  if (!Slot)
    Slot = new (Alloc) ConstantIndex(NV);
  return Slot;
}

const IndexExpr *IndexExprContext::getUnknown() {
  return new (Alloc) UnknownIndex();
}

void ChoiceIndex::Profile(FoldingSetNodeID &ID) const {
  Profile(ID, Join, getInputs());
}

void ChoiceIndex::Profile(FoldingSetNodeID &ID, const MachineBasicBlock *Join,
                          ArrayRef<ChoiceInput> Inputs) {
  ID.AddPointer(Join);
  for (const ChoiceInput &Input : Inputs) {
    ID.AddPointer(Input.Incoming);
    ID.AddPointer(Input.Value);
  }
}

const IndexExpr *IndexExprContext::getAddition(const IndexExpr *Base,
                                               int Offset) {
  assert(Base && "getAddition called with null Base");

  IndexValue NOffset(Offset);

  // Addition(x, 0) => x.
  if (NOffset.isZero())
    return Base;

  // Keeping choices at the root lets the leaf decomposition below assume
  // that no Addition or Linear ever wraps one.
  if (const auto *Choice = dyn_cast<ChoiceIndex>(Base)) {
    SmallVector<ChoiceInput, IndexChoiceMaxLeavesDefault> Inputs;
    for (const ChoiceInput &Input : Choice->getInputs())
      Inputs.push_back({Input.Incoming, getAddition(Input.Value, Offset)});
    return getChoice(Choice->getJoin(), Inputs);
  }

  // Addition(Constant(c), n) => Constant(c + n).
  if (const auto *C = dyn_cast<ConstantIndex>(Base))
    return getConstant((C->getValue() + NOffset).value());

  // Addition(Addition(x, k), n) => Addition(x, k + n).
  if (const auto *A = dyn_cast<AdditionIndex>(Base))
    return getAddition(A->getBase(), (A->getOffset() + NOffset).value());

  // Addition(Linear(x, s, hdr), n) => Linear(Addition(x, n), s, hdr).
  if (const auto *L = dyn_cast<LinearIndex>(Base))
    return getLinear(getAddition(L->getBase(), Offset), L->getStride().value(),
                     L->getOrigin());

  // Canonicalization complete, look up or create in cache.
  AdditionKey Key{Base, NOffset.value()};
  auto &Slot = AdditionCache[Key];
  if (!Slot)
    Slot = new (Alloc) AdditionIndex(Base, NOffset);
  return Slot;
}

const IndexExpr *IndexExprContext::getLinear(const IndexExpr *Base, int Stride,
                                             const MachineBasicBlock *Origin) {
  assert(Base && "getLinear called with null Base");

  IndexValue NStride(Stride);

  // Linear(x, 0, _) => x.
  if (NStride.isZero())
    return Base;

  if (const auto *Choice = dyn_cast<ChoiceIndex>(Base)) {
    SmallVector<ChoiceInput, IndexChoiceMaxLeavesDefault> Inputs;
    for (const ChoiceInput &Input : Choice->getInputs())
      Inputs.push_back(
          {Input.Incoming, getLinear(Input.Value, Stride, Origin)});
    return getChoice(Choice->getJoin(), Inputs);
  }

  // Canonicalization complete, look up or create in cache.
  LinearKey Key{Base, NStride.value(), Origin};
  auto &Slot = LinearCache[Key];
  if (!Slot)
    Slot = new (Alloc) LinearIndex(Base, NStride, Origin);
  return Slot;
}

/// Count the leaves of \p Expr, stopping early once \p Limit is exceeded.
static unsigned countChoiceLeaves(const IndexExpr *Expr, unsigned Limit) {
  const auto *Choice = dyn_cast<ChoiceIndex>(Expr);
  if (!Choice)
    return 1;

  unsigned Count = 0;
  for (const ChoiceInput &Input : Choice->getInputs()) {
    Count += countChoiceLeaves(Input.Value, Limit - Count);
    if (Count > Limit)
      return Count;
  }
  return Count;
}

const IndexExpr *IndexExprContext::getChoice(const MachineBasicBlock *Join,
                                             ArrayRef<ChoiceInput> Inputs) {
  assert(Join && "getChoice called with null join");
  assert(!Inputs.empty() && "getChoice called without inputs");
  assert(
      llvm::all_of(
          Inputs, [](const ChoiceInput &I) { return I.Incoming && I.Value; }) &&
      "getChoice called with an incomplete input");

  // The FoldingSet lookup below only recognizes two choices over the same
  // edges as one node if their inputs come in a canonical order. Block
  // numbers give one that does not depend on how the caller walked the
  // predecessors, and that is reproducible across runs.
  SmallVector<ChoiceInput, IndexChoiceMaxLeavesDefault> SortedInputs(Inputs);
  llvm::sort(SortedInputs, [](const ChoiceInput &A, const ChoiceInput &B) {
    return A.Incoming->getNumber() < B.Incoming->getNumber();
  });

  // Duplicated predecessors are invalid MIR, rejected by the machine verifier.
  assert(std::adjacent_find(SortedInputs.begin(), SortedInputs.end(),
                            [](const ChoiceInput &A, const ChoiceInput &B) {
                              return A.Incoming == B.Incoming;
                            }) == SortedInputs.end() &&
         "getChoice called with duplicate incoming blocks");

  // Collapse choices with equal input values into that value
  const IndexExpr *CommonValue = SortedInputs.front().Value;
  if (llvm::all_of(SortedInputs, [CommonValue](const ChoiceInput &I) {
        return I.Value == CommonValue;
      }))
    return CommonValue;

  // Enforce choice leaf limit
  unsigned Leaves = 0;
  for (const ChoiceInput &Input : SortedInputs) {
    Leaves += countChoiceLeaves(Input.Value, IndexChoiceMaxLeaves - Leaves);
    if (Leaves > IndexChoiceMaxLeaves)
      return nullptr;
  }

  FoldingSetNodeID ID;
  ChoiceIndex::Profile(ID, Join, SortedInputs);
  void *InsertPos = nullptr;
  if (auto *Node = ChoiceCache.FindNodeOrInsertPos(ID, InsertPos))
    return Node;

  auto *Storage = Alloc.Allocate<ChoiceInput>(SortedInputs.size());
  llvm::copy(SortedInputs, Storage);
  auto *Node = new (Alloc) ChoiceIndex(Join, Storage, SortedInputs.size());
  ChoiceCache.InsertNode(Node, InsertPos);
  return Node;
}

// -----------------------------------------------------------------------
// areDisjoint / tryComputeOffset
// -----------------------------------------------------------------------

namespace {

/// Linear decomposition of an expression for disjointness analysis.
/// Every canonical expression composed of Constant, Unknown, Addition,
/// and Linear nodes decomposes into:
///   Linear*(Addition?(leaf))
/// where leaf is Constant or Unknown.
///
/// We extract the leaf and offset, plus collect the chain of
/// (stride, origin) pairs from the Linear wrappers.
///
/// If the expression contains node kinds that don't fit this linear
/// model, decomposition returns std::nullopt.
struct LinearDecomposedIndexExpr {
  /// The leaf: nullptr for Constant-based expressions,
  /// or the Unknown pointer for Unknown-based expressions.
  const IndexExpr *Leaf = nullptr;
  /// The constant offset accumulated from Addition and Constant.
  IndexValue Offset;
  /// Chain of (stride, origin) pairs, peeled from the expression tree
  /// outside-in. The ordering reflects construction order and does not
  /// correspond to loop nesting depth. isDisjointFrom matches entries
  /// by Origin, so the order is irrelevant for disjointness.
  SmallVector<std::pair<IndexValue, const MachineBasicBlock *>, 2> Linears;

  /// Return true if this expression is provably disjoint from \p Other
  /// (mod IndexModulus). Conservative: returns false when unsure.
  ///
  /// Each Origin represents an independent iteration counter; Linears are
  /// matched by Origin via the ByOrigin map, not by their position in the
  /// chain. This makes the check independent of expression nesting order.
  ///
  /// Nested Linears arise when a value depends on multiple loops -- for
  /// example, an inner-loop register initialized from an outer-loop Linear,
  /// or a register carried across consecutive loops. A Linear whose loop
  /// has already exited is still sound: its iteration count is frozen at
  /// an unknown value, so the expression is at least as conservative as
  /// Unknown but may be more precise (the stride still constrains which
  /// residues mod IndexModulus are reachable).
  ///
  /// Example: consider two nested loops with origins BB1 (outer, stride 6)
  /// and BB2 (inner, stride 3). An index register used in the inner loop
  /// might have the expression:
  ///   A = Linear(Linear(Constant(0), stride=6, BB1), stride=3, BB2)
  /// which decomposes to {Leaf=nullptr, Offset=0, Linears=[(6,BB1),(3,BB2)]}.
  /// A second register in the same context might be:
  ///   B = Linear(Linear(Constant(1), stride=6, BB1), stride=3, BB2)
  /// decomposing to {Leaf=nullptr, Offset=1, Linears=[(6,BB1),(3,BB2)]}.
  /// The effective stride differences are both zero (6-6=0 for BB1,
  /// 3-3=0 for BB2), so GCD stays 32. Offset difference is 1, and
  /// 1 % 32 != 0, so they are disjoint.
  /// Now consider a third register:
  ///   C = Linear(Linear(Constant(3), stride=6, BB1), stride=9, BB2)
  /// decomposing to {Leaf=nullptr, Offset=3, Linears=[(6,BB1),(9,BB2)]}.
  /// Comparing A vs C: BB1 effective stride = 6-6 = 0, BB2 effective
  /// stride = 3-9 = 26 (mod 32). GCD(26, 32) = 2. Offset diff = 0-3 =
  /// 29 (mod 32), and 29 % 2 != 0, so A and C are disjoint.
  ///
  /// Correctness of this layer does not depend on CFG shape (nested,
  /// sequential, or irreducible). The analysis that builds these
  /// expressions is responsible for deciding which expressions to build;
  /// once built, this check is purely algebraic.
  bool isDisjointFrom(const LinearDecomposedIndexExpr &Other,
                      std::optional<IndexIterationDomain> Domain) const {
    // Different leaves are incomparable.
    // Constant-based (nullptr) vs Unknown-based, or two different Unknowns.
    if (Leaf != Other.Leaf)
      return false;

    // Same leaf. The difference between the two values is:
    //   (Offset - Other.Offset) + sum_over_origins(k_i * (strideA_i -
    //   strideB_i))
    // where same-origin Linears share iteration counter k_i.
    //
    // Match Linears by Origin and compute effective stride differences.
    // For Origins appearing on only one side, the other side's stride is 0.
    // The set of reachable differences is the multiples of
    //   gcd(effective_stride_1, ..., effective_stride_n, IndexModulus).
    // Disjoint iff the offset difference is not a multiple of that GCD.
    DenseMap<const MachineBasicBlock *, std::pair<IndexValue, IndexValue>>
        ByOrigin; // IndexValue default-constructs to zero.
    for (auto &[Stride, Origin] : Linears)
      ByOrigin[Origin].first = ByOrigin[Origin].first + Stride;
    for (auto &[Stride, Origin] : Other.Linears)
      ByOrigin[Origin].second = ByOrigin[Origin].second + Stride;

    int G = IndexModulus;
    unsigned NumVaryingOrigins = 0;
    const MachineBasicBlock *VaryingOrigin = nullptr;
    IndexValue VaryingStride;
    for (auto &[Origin, Strides] : ByOrigin) {
      IndexValue Eff = Strides.first - Strides.second;
      if (!Eff.isZero()) {
        G = std::gcd(G, Eff.value());
        ++NumVaryingOrigins;
        VaryingOrigin = Origin;
        VaryingStride = Eff;
      }
    }

    IndexValue Diff = Offset - Other.Offset;
    if ((Diff.value() % G) != 0)
      return true;

    // The domain bounds the iterations of its own origin only, so it can
    // bound the scan below only when that origin is the single varying one.
    if (!Domain || NumVaryingOrigins != 1 ||
        VaryingOrigin != Domain->getOrigin())
      return false;

    // Exactly one origin varies here, so G is already
    // gcd(IndexModulus, VaryingStride) and the sequence repeats every
    // IndexModulus / G iterations. Scanning further would revisit values.
    const uint64_t Period = IndexModulus / G;
    const uint64_t Iterations =
        std::min<uint64_t>(Domain->getMaxIterations(), Period);
    IndexValue IterationDiff = Diff;
    for (uint64_t Iteration = 0; Iteration < Iterations; ++Iteration) {
      if (IterationDiff.isZero())
        return false;
      IterationDiff = IterationDiff + VaryingStride;
    }
    return true;
  }
};

/// Try to decompose a canonical expression into its linear components.
/// Returns std::nullopt if the expression contains node kinds that
/// don't fit the linear model.
static std::optional<LinearDecomposedIndexExpr>
linearDecompose(const IndexExpr &E) {
  LinearDecomposedIndexExpr D;

  // Peel off enclosing Linear wrappers.
  const IndexExpr *Cur = &E;
  while (const auto *L = dyn_cast<LinearIndex>(Cur)) {
    D.Linears.push_back({L->getStride(), L->getOrigin()});
    Cur = L->getBase();
  }

  // Peel off the optional Addition.
  if (const auto *A = dyn_cast<AdditionIndex>(Cur)) {
    D.Offset = A->getOffset();
    Cur = A->getBase();
  }

  // What remains must be a Constant or Unknown leaf.
  if (const auto *C = dyn_cast<ConstantIndex>(Cur)) {
    D.Leaf = nullptr;
    // Canonicalization folds Addition(Constant, n) into Constant,
    // so D.Offset is zero here. We add defensively.
    D.Offset = D.Offset + C->getValue();
  } else if (isa<UnknownIndex>(Cur)) {
    D.Leaf = Cur;
  } else {
    return std::nullopt;
  }

  return D;
}

/// Disjointness for two expressions that are known not to be choices.
static bool areScalarDisjoint(const IndexExpr &A, const IndexExpr &B,
                              std::optional<IndexIterationDomain> Domain) {
  // Same pointer -> same value -> not disjoint.
  if (&A == &B)
    return false;

  auto DA = linearDecompose(A);
  auto DB = linearDecompose(B);
  if (DA && DB)
    return DA->isDisjointFrom(*DB, Domain);

  return false;
}

/// Constant offset for two expressions that are known not to be choices.
static std::optional<IndexValue> tryComputeScalarOffset(const IndexExpr &A,
                                                        const IndexExpr &B) {
  auto DA = linearDecompose(A);
  auto DB = linearDecompose(B);
  if (!DA || !DB)
    return std::nullopt;

  if (DA->Leaf != DB->Leaf)
    return std::nullopt;
  if (DA->Linears != DB->Linears)
    return std::nullopt;

  return DB->Offset - DA->Offset;
}

/// Accumulate \p Delta into \p Common, failing if the two disagree.
/// A choice only has a constant offset if every alternative shares it.
static bool mergeOffset(std::optional<IndexValue> &Common,
                        std::optional<IndexValue> Delta) {
  if (!Delta)
    return false;
  if (Common && *Common != *Delta)
    return false;
  Common = *Delta;
  return true;
}

/// Two choices at the same join with the same incoming blocks are resolved by
/// one and the same runtime edge, so their inputs may be compared edge by edge
/// rather than all-pairs.
static bool haveSameChoiceDomain(const ChoiceIndex &A, const ChoiceIndex &B) {
  if (A.getJoin() != B.getJoin() ||
      A.getInputs().size() != B.getInputs().size())
    return false;
  // A loop header meets its forward edges and its backedges separately, so one
  // join can carry two choices over equally many but different edges.
  return llvm::all_of(
      llvm::zip_equal(A.getInputs(), B.getInputs()), [](auto Pair) {
        return std::get<0>(Pair).Incoming == std::get<1>(Pair).Incoming;
      });
}

static std::optional<IndexValue> tryComputeOffsetImpl(const IndexExpr &A,
                                                      const IndexExpr &B) {
  const auto *ChoiceA = dyn_cast<ChoiceIndex>(&A);
  const auto *ChoiceB = dyn_cast<ChoiceIndex>(&B);
  std::optional<IndexValue> Common;

  if (ChoiceA && ChoiceB && haveSameChoiceDomain(*ChoiceA, *ChoiceB)) {
    for (auto [InputA, InputB] :
         llvm::zip_equal(ChoiceA->getInputs(), ChoiceB->getInputs()))
      if (!mergeOffset(Common,
                       tryComputeOffsetImpl(*InputA.Value, *InputB.Value)))
        return std::nullopt;
    return Common;
  }

  if (ChoiceA) {
    for (const ChoiceInput &Input : ChoiceA->getInputs())
      if (!mergeOffset(Common, tryComputeOffsetImpl(*Input.Value, B)))
        return std::nullopt;
    return Common;
  }
  if (ChoiceB) {
    for (const ChoiceInput &Input : ChoiceB->getInputs())
      if (!mergeOffset(Common, tryComputeOffsetImpl(A, *Input.Value)))
        return std::nullopt;
    return Common;
  }

  return tryComputeScalarOffset(A, B);
}

} // anonymous namespace

std::optional<IndexValue> llvm::AIE::tryComputeOffset(const IndexExpr &A,
                                                      const IndexExpr &B) {
  return tryComputeOffsetImpl(A, B);
}

bool llvm::AIE::areDisjoint(const IndexExpr &A, const IndexExpr &B,
                            std::optional<IndexIterationDomain> Domain) {
  const auto *ChoiceA = dyn_cast<ChoiceIndex>(&A);
  const auto *ChoiceB = dyn_cast<ChoiceIndex>(&B);
  if (ChoiceA && ChoiceB && haveSameChoiceDomain(*ChoiceA, *ChoiceB))
    return llvm::all_of(
        llvm::zip_equal(ChoiceA->getInputs(), ChoiceB->getInputs()),
        [Domain](auto Pair) {
          return areDisjoint(*std::get<0>(Pair).Value, *std::get<1>(Pair).Value,
                             Domain);
        });

  // Unrelated joins: the alternatives are not correlated, so every pairing
  // has to be disjoint.
  if (ChoiceA) {
    for (const ChoiceInput &Input : ChoiceA->getInputs())
      if (!areDisjoint(*Input.Value, B, Domain))
        return false;
    return true;
  }
  if (ChoiceB) {
    for (const ChoiceInput &Input : ChoiceB->getInputs())
      if (!areDisjoint(A, *Input.Value, Domain))
        return false;
    return true;
  }

  return areScalarDisjoint(A, B, Domain);
}
