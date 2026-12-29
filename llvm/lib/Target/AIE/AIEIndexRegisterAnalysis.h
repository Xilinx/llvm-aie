//===- AIEIndexRegisterAnalysis.h - Symbolic index tracking -----*- C++ -*-===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//
//
// Whole-function symbolic tracking of index register values. Computes
// symbolic IndexExpr values at every MI that uses an index register,
// using RPO fixed-point dataflow analysis with loop-aware widening.
//
// The analysis is consumed by a scheduler mutation that removes false
// dependencies on accumulator matrix registers when two instructions
// provably access disjoint element indices.
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIB_TARGET_AIE_AIEINDEXREGISTERANALYSIS_H
#define LLVM_LIB_TARGET_AIE_AIEINDEXREGISTERANALYSIS_H

#include "AIEIndexExpr.h"
#include "llvm/ADT/ArrayRef.h"
#include "llvm/ADT/DenseMap.h"
#include "llvm/ADT/STLFunctionalExtras.h"
#include "llvm/ADT/SmallVector.h"
#include "llvm/CodeGen/Register.h"
#include <optional>

namespace llvm {
struct AIEBaseInstrInfo;
class MachineBasicBlock;
class MachineFunction;
class MachineInstr;
class SDep;
class TargetRegisterInfo;
} // namespace llvm

namespace llvm::AIE {

// -----------------------------------------------------------------------
// Index register effect classification
// -----------------------------------------------------------------------

/// Describes the effect of a single MI on an index register.
struct IndexRegEffect {
  enum Kind {
    /// No effect on any index register.
    None,
    /// Set destination to a constant immediate: Dst = Imm.
    SetConstant,
    /// Add immediate offset: Dst = Src + Imm.
    AddImm,
    /// Destination set to an unknown value.
    SetUnknown,
  };

  Kind K = None;
  MCRegister Dst;
  MCRegister Src;
  int64_t Imm = 0;

  static IndexRegEffect none() { return {}; }
  static IndexRegEffect setConstant(MCRegister Dst, int64_t Imm) {
    return {SetConstant, Dst, {}, Imm};
  }
  static IndexRegEffect addImm(MCRegister Dst, MCRegister Src, int64_t Imm) {
    return {AddImm, Dst, Src, Imm};
  }
  static IndexRegEffect setUnknown(MCRegister Dst) {
    return {SetUnknown, Dst, {}, 0};
  }
};

// -----------------------------------------------------------------------
// Index register helpers
// -----------------------------------------------------------------------

/// Find all index registers used by \p MI.
/// Returns a list of index registers that appear as use operands.
SmallVector<MCRegister, 2> findIndexRegs(ArrayRef<MCPhysReg> IndexRegs,
                                         const MachineInstr &MI);

/// A directed register pair (A, B) denoting the difference A - B. Both
/// directions are tracked separately because negating an IndexExpr is not a
/// closed operation in this domain.
using IndexRegPair = std::pair<MCRegister, MCRegister>;
using MIRegPairKey = std::pair<const MachineInstr *, IndexRegPair>;
using MBBRegPairKey = std::pair<const MachineBasicBlock *, IndexRegPair>;

// -----------------------------------------------------------------------
// Index register state
// -----------------------------------------------------------------------

/// Tracks symbolic values for all index registers at a program point.
/// A nullptr value means fully unknown (no identity).
class IndexRegState {
public:
  void clear();
  const IndexExpr *get(MCRegister Reg) const;
  void set(MCRegister Reg, const IndexExpr *V);

  /// Return the symbolic difference A - B, or null when it is not tracked.
  /// A and B must differ: a register's difference with itself is zero by
  /// definition and is not stored. IndexRegAnalysis::getIndexDifference is
  /// the layer that resolves a self-pair for callers.
  const IndexExpr *getDifference(MCRegister A, MCRegister B) const;
  void setDifference(MCRegister A, MCRegister B, const IndexExpr *V);

  /// Set all index registers to nullptr (fully unknown).
  void setAllUnknown(ArrayRef<MCPhysReg> IndexRegs);

  /// Build a fresh state with every index register set to fully unknown.
  static IndexRegState allUnknown(ArrayRef<MCPhysReg> IndexRegs) {
    IndexRegState S;
    S.setAllUnknown(IndexRegs);
    return S;
  }

  /// Update state according to the effect of \p MI on index registers.
  void interpretMI(ArrayRef<MCPhysReg> IndexRegs, const AIEBaseInstrInfo &TII,
                   const MachineInstr &MI, IndexExprContext &Ctx);

  void print(ArrayRef<MCPhysReg> IndexRegs, raw_ostream &OS,
             const TargetRegisterInfo *TRI = nullptr) const;

  /// Print the pairs with a usable relation, one direction per pair.
  void printDifferences(ArrayRef<MCPhysReg> IndexRegs, raw_ostream &OS,
                        const TargetRegisterInfo &TRI) const;

  bool operator==(const IndexRegState &O) const {
    return Values == O.Values && Differences == O.Differences;
  }

private:
  DenseMap<MCRegister, const IndexExpr *> Values;
  DenseMap<IndexRegPair, const IndexExpr *> Differences;
};

// -----------------------------------------------------------------------
// Whole-function index register analysis
// -----------------------------------------------------------------------

/// Whole-function analysis: computes symbolic index register values at every
/// MI that uses an index register, plus per-MBB entry/exit states.
/// Loop headers are detected via RPO backedge analysis (no MachineLoopInfo
/// dependency). Iteration strides are encoded in Linear expressions.
class IndexRegAnalysis {
public:
  /// Run the analysis over the entire MachineFunction.
  void analyzeFunction(MachineFunction &MF, const AIEBaseInstrInfo &TII);

  /// Look up the symbolic value of \p Reg at \p MI for the given
  /// \p Iteration. Answers for every tracked register, not only the ones
  /// \p MI uses, at any MI that reads an index register.
  /// Iteration 0 returns the value as computed for the first
  /// loop iteration. For Iteration > 0, the outermost Linear stride is
  /// used to project across iterations via getAddition(V, Iteration * stride).
  const IndexExpr *getIndexValue(const MachineInstr *MI, MCRegister Reg,
                                 int Iteration = 0) const;

  /// Return the symbolic difference A - B at the point immediately before
  /// \p MI, or null when no relation was found for the pair.
  const IndexExpr *getIndexDifference(const MachineInstr *MI, MCRegister A,
                                      MCRegister B) const;

  /// Return a bounded iteration domain for \p LoopBlock when a finite upper
  /// bound is known.
  std::optional<IndexIterationDomain>
  getIterationDomain(const MachineBasicBlock *LoopBlock) const;

  /// Check whether two MIs accessing accumulator matrix registers via
  /// index operands are provably disjoint. \p IterA and \p IterB are
  /// loop iteration offsets used to project each value across iterations
  /// of its outermost Linear stride. \p Domain optionally bounds the proof to
  /// a known number of iterations.
  bool areAccessesDisjoint(
      const MachineInstr *MIA, MCRegister IdxRegA, int IterA,
      const MachineInstr *MIB, MCRegister IdxRegB, int IterB,
      std::optional<IndexIterationDomain> Domain = std::nullopt) const;

  /// Return true if the dependence \p Dep of \p MI is on an accumulator matrix
  /// register and every index register of \p MI provably selects another
  /// element than every index register of the predecessor. \p Iter and
  /// \p PredIter are the loop iterations of the two instructions. Always false
  /// with -aie-relaxed-acc-matrix-deps=0.
  bool isFalseAccumulatorDep(
      const SDep &Dep, const MachineInstr &MI, int Iter = 0, int PredIter = 0,
      std::optional<IndexIterationDomain> Domain = std::nullopt) const;

private:
  /// Mutable because const queries (getIndexValue) may allocate new
  /// expressions. This is safe because the context only grows and never
  /// invalidates existing expression pointers.
  mutable IndexExprContext Ctx;
  const AIEBaseInstrInfo *TII = nullptr;
  /// The index registers the analyzed function names, not every register the
  /// target declares.
  SmallVector<MCPhysReg, 8> IndexRegs;

  using MIRegKey = std::pair<const MachineInstr *, MCRegister>;
  using MBBRegKey = std::pair<const MachineBasicBlock *, MCRegister>;

  DenseMap<const MachineBasicBlock *, IndexRegState> MBBEntryStates;
  DenseMap<const MachineBasicBlock *, IndexRegState> MBBExitStates;
  DenseMap<MIRegKey, const IndexExpr *> AllMIIndexValues;

  /// Only pairs with a usable relation are kept; an Unknown difference is the
  /// common case and is represented by the absence of an entry.
  DenseMap<MIRegPairKey, const IndexExpr *> AllMIIndexDifferences;

  /// Cached Unknown expressions for stable pointer identity across
  /// fixed-point iterations. Entry-level promotions are keyed by
  /// (MBB, Register); mid-block promotions by (MI, Register).
  DenseMap<MBBRegKey, const IndexExpr *> EntryUnknownCache;
  DenseMap<MIRegKey, const IndexExpr *> MidBlockUnknownCache;
  DenseMap<MBBRegPairKey, const IndexExpr *> EntryDifferenceUnknownCache;
  DenseMap<MIRegPairKey, const IndexExpr *> MidBlockDifferenceUnknownCache;

  /// Meet the exit states of all predecessors of \p MBB for which
  /// \p Accept returns true, recording one choice per index register.
  /// Returns std::nullopt if no accepted predecessor has a recorded
  /// exit state yet.
  std::optional<IndexRegState>
  meetPredecessors(const MachineBasicBlock *MBB,
                   function_ref<bool(const MachineBasicBlock *)> Accept) const;

  /// Compute the entry state of \p MBB by combining its predecessors'
  /// exit states. \p RPOIndex is used to distinguish backedges (header
  /// blocks combine forward and backedge meets via meetLoopHeader).
  IndexRegState computeEntryState(
      const MachineBasicBlock *MBB,
      const DenseMap<const MachineBasicBlock *, unsigned> &RPOIndex);

  /// Try to prove the two accesses disjoint from the tracked relation between
  /// the registers rather than from their absolute values, which say nothing
  /// about each other once they decompose to unrelated Unknown leaves.
  bool
  areRelationallyDisjoint(const MachineInstr *MIA, MCRegister IdxRegA,
                          int IterA, const MachineInstr *MIB,
                          MCRegister IdxRegB, int IterB,
                          std::optional<IndexIterationDomain> Domain) const;

  /// Drop all per-function state and start over with a fresh context.
  void reset();
};

} // namespace llvm::AIE

#endif // LLVM_LIB_TARGET_AIE_AIEINDEXREGISTERANALYSIS_H
