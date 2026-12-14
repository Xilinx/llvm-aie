//===- AIEIndexExpr.h - Symbolic index expression types --------*- C++ -*-===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//
//
// Expression-based symbolic value tracking for index registers. Used to
// determine whether two instructions access provably disjoint indices,
// enabling removal of false dependencies during post-RA scheduling.
//
// The index space wraps at a compile-time modulus (IndexModulus).
//
// Expression kinds:
//   Constant(c)             -- known integer value (mod IndexModulus)
//   Unknown                 -- opaque value; pointer identity distinguishes
//                              distinct unknowns
//   Addition(base, offset)  -- base expression plus a constant offset
//   Linear(base, stride, origin) -- base varies linearly with the iteration
//                              count of the loop headed by origin
//   Choice(join, pred0: value0, ...) -- the value selected by a CFG join
//
// All expressions are immutable and allocated via IndexExprContext, which
// owns the storage and canonicalizes / deduplicates where appropriate.
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIB_TARGET_AIE_AIEINDEXEXPR_H
#define LLVM_LIB_TARGET_AIE_AIEINDEXEXPR_H

#include "llvm/ADT/ArrayRef.h"
#include "llvm/ADT/DenseMap.h"
#include "llvm/ADT/FoldingSet.h"
#include "llvm/Support/Allocator.h"
#include "llvm/Support/raw_ostream.h"
#include <array>
#include <cstdint>
#include <optional>

namespace llvm {
class MachineBasicBlock;
} // namespace llvm

namespace llvm::AIE {

/// The modulus of the index register space. Indices wrap at this value.
static constexpr unsigned IndexModulus = 32;

/// Default cap on the number of leaves of a ChoiceIndex tree, overridable with
/// -aie-index-choice-max-leaves. Joins that would exceed the cap yield no
/// information instead, bounding expression growth in the fixed-point analysis
/// that builds these trees. Doubles as the inline capacity of input vectors.
static constexpr unsigned IndexChoiceMaxLeavesDefault = 4;

/// A value in the modular index space [0, IndexModulus).
/// Wraps an unsigned integer, normalizing on construction.
class IndexValue {
public:
  explicit IndexValue(int V) : Value(unsigned(V) % IndexModulus) {}
  IndexValue() : Value(0) {}

  int value() const { return Value; }

  bool operator==(const IndexValue &O) const { return Value == O.Value; }
  bool operator!=(const IndexValue &O) const { return Value != O.Value; }

  IndexValue operator+(IndexValue O) const {
    return IndexValue(Value + O.Value);
  }
  IndexValue operator-(IndexValue O) const {
    return IndexValue(Value - O.Value);
  }

  /// Return true if this value is zero.
  bool isZero() const { return Value == 0; }

private:
  int Value;
};

raw_ostream &operator<<(raw_ostream &OS, IndexValue V);

/// Restrict one loop origin to the iteration interval [0, MaxIterations).
class IndexIterationDomain {
public:
  IndexIterationDomain(const MachineBasicBlock *Origin, uint64_t MaxIterations);

  const MachineBasicBlock *getOrigin() const { return Origin; }
  uint64_t getMaxIterations() const { return MaxIterations; }

private:
  const MachineBasicBlock *Origin;
  uint64_t MaxIterations;
};

// -----------------------------------------------------------------------
// Expression types
// -----------------------------------------------------------------------

/// Base class for all symbolic index expressions.
class IndexExpr {
public:
  enum class Kind { Constant, Unknown, Addition, Linear, Choice };

  Kind getKind() const { return K; }

  void print(raw_ostream &OS) const;

#if !defined(NDEBUG) || defined(LLVM_ENABLE_DUMP)
  LLVM_DUMP_METHOD void dump() const;
#endif

protected:
  explicit IndexExpr(Kind K) : K(K) {}

private:
  Kind K;
};

raw_ostream &operator<<(raw_ostream &OS, const IndexExpr &E);

/// A known constant value (mod IndexModulus).
class ConstantIndex : public IndexExpr {
  IndexValue Value;

public:
  explicit ConstantIndex(IndexValue Value)
      : IndexExpr(Kind::Constant), Value(Value) {}

  IndexValue getValue() const { return Value; }

  static bool classof(const IndexExpr *E) {
    return E->getKind() == Kind::Constant;
  }
};

/// An opaque unknown value. Pointer identity distinguishes distinct unknowns.
class UnknownIndex : public IndexExpr {
public:
  UnknownIndex() : IndexExpr(Kind::Unknown) {}

  static bool classof(const IndexExpr *E) {
    return E->getKind() == Kind::Unknown;
  }
};

/// An expression plus a constant offset (mod IndexModulus).
/// Canonical form guarantees: Base is always an UnknownIndex,
/// and Offset is in [1, 31].
class AdditionIndex : public IndexExpr {
  const IndexExpr *Base;
  IndexValue Offset;

public:
  AdditionIndex(const IndexExpr *Base, IndexValue Offset)
      : IndexExpr(Kind::Addition), Base(Base), Offset(Offset) {}

  const IndexExpr *getBase() const { return Base; }
  IndexValue getOffset() const { return Offset; }

  static bool classof(const IndexExpr *E) {
    return E->getKind() == Kind::Addition;
  }
};

/// A linearly varying expression: base + k * stride at iteration k of the
/// backedge targeting Origin.
/// Canonical form guarantees: Stride is in [1, 31].
class LinearIndex : public IndexExpr {
  const IndexExpr *Base;
  IndexValue Stride;
  const MachineBasicBlock *Origin;

public:
  LinearIndex(const IndexExpr *Base, IndexValue Stride,
              const MachineBasicBlock *Origin)
      : IndexExpr(Kind::Linear), Base(Base), Stride(Stride), Origin(Origin) {}

  const IndexExpr *getBase() const { return Base; }
  IndexValue getStride() const { return Stride; }
  const MachineBasicBlock *getOrigin() const { return Origin; }

  static bool classof(const IndexExpr *E) {
    return E->getKind() == Kind::Linear;
  }
};

struct ChoiceInput {
  const MachineBasicBlock *Incoming;
  const IndexExpr *Value;

  bool operator==(const ChoiceInput &Other) const {
    return Incoming == Other.Incoming && Value == Other.Value;
  }
};

/// A CFG join with one value per incoming predecessor.
/// Canonical form guarantees: Inputs are sorted by incoming block number,
/// each incoming block appears once, and at least two distinct values remain.
class ChoiceIndex : public IndexExpr, public FoldingSetNode {
  const MachineBasicBlock *Join;
  const ChoiceInput *Inputs;
  unsigned NumInputs;

public:
  ChoiceIndex(const MachineBasicBlock *Join, const ChoiceInput *Inputs,
              unsigned NumInputs)
      : IndexExpr(Kind::Choice), Join(Join), Inputs(Inputs),
        NumInputs(NumInputs) {}

  const MachineBasicBlock *getJoin() const { return Join; }
  ArrayRef<ChoiceInput> getInputs() const { return {Inputs, NumInputs}; }

  void Profile(FoldingSetNodeID &ID) const;
  static void Profile(FoldingSetNodeID &ID, const MachineBasicBlock *Join,
                      ArrayRef<ChoiceInput> Inputs);

  static bool classof(const IndexExpr *E) {
    return E->getKind() == Kind::Choice;
  }
};

// -----------------------------------------------------------------------
// Context (factory + storage)
// -----------------------------------------------------------------------

/// Owns all IndexExpr nodes and provides canonicalizing factory methods.
/// Expressions are immutable and pointer-comparable after creation.
class IndexExprContext {
public:
  IndexExprContext() = default;
  IndexExprContext(const IndexExprContext &) = delete;
  IndexExprContext &operator=(const IndexExprContext &) = delete;
  IndexExprContext(IndexExprContext &&) = delete;
  IndexExprContext &operator=(IndexExprContext &&) = delete;

  /// Drop all expressions and caches owned by this context, invalidating
  /// every expression pointer handed out so far.
  void clear();

  /// Return the canonical Constant expression for \p Value (mod IndexModulus).
  /// Deduplicated: same value yields same pointer.
  const IndexExpr *getConstant(int Value);

  /// Allocate a fresh Unknown expression. Each call returns a new
  /// instance; distinct pointers represent distinct unknown values.
  const IndexExpr *getUnknown();

  /// Return base + offset (mod IndexModulus), applying canonicalization rules.
  const IndexExpr *getAddition(const IndexExpr *Base, int Offset);

  /// Return a linear expression base + k * stride for the loop at
  /// \p Origin, applying canonicalization rules.
  const IndexExpr *getLinear(const IndexExpr *Base, int Stride,
                             const MachineBasicBlock *Origin);

  /// Return a canonical CFG choice for \p Join, or nullptr when the tree would
  /// exceed the leaf cap. Callers treat that nullptr as "no
  /// information". \p Inputs must be non-empty and must give exactly one
  /// non-null value to each incoming block.
  const IndexExpr *getChoice(const MachineBasicBlock *Join,
                             ArrayRef<ChoiceInput> Inputs);

private:
  BumpPtrAllocator Alloc;
  std::array<ConstantIndex *, IndexModulus> ConstantCache = {};
  using AdditionKey = std::pair<const IndexExpr *, int>;
  DenseMap<AdditionKey, AdditionIndex *> AdditionCache;
  using LinearKey =
      std::tuple<const IndexExpr *, int, const MachineBasicBlock *>;
  DenseMap<LinearKey, LinearIndex *> LinearCache;
  FoldingSet<ChoiceIndex> ChoiceCache;
};

/// Return true if two symbolic index expressions are provably disjoint
/// (mod IndexModulus). Conservative: returns false when unsure.
bool areDisjoint(const IndexExpr &A, const IndexExpr &B,
                 std::optional<IndexIterationDomain> Domain = std::nullopt);

/// Try to compute the constant offset delta (mod IndexModulus) such that B = A
/// + delta. Returns the delta if the two expressions have the same structure
/// (same leaf and same linear chain) but differ only in offset.
/// Returns std::nullopt if not expressible as a constant offset.
std::optional<IndexValue> tryComputeOffset(const IndexExpr &A,
                                           const IndexExpr &B);

} // namespace llvm::AIE

#endif // LLVM_LIB_TARGET_AIE_AIEINDEXEXPR_H
