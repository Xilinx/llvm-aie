//===- AIERegDefUseTracker.h - Track Register Live Ranges ----------------===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2025-2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//
//
// This file contains declarations for tracking and analyzing register live
// ranges in a MachineBasicBlock. The tracker performs the following:
// - Identifies register definitions and uses that form live ranges
// - Merges aliasing register accesses into unified live ranges
// - Filters out unsafe ranges (tied operands, live-in/out, implicit uses)
// - Computes appropriate register classes for each live range
// - Optionally replaces physical registers with virtual registers for testing
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIB_TARGET_AIE_AIEREGDEFUSETRACKER_H
#define LLVM_LIB_TARGET_AIE_AIEREGDEFUSETRACKER_H

#include "AIEBaseInstrInfo.h"
#include "AIEBaseRegisterInfo.h"
#include "AIEMaxNumRegUnits.h"
#include "llvm/ADT/ArrayRef.h"
#include "llvm/ADT/DenseMap.h"
#include "llvm/ADT/DenseSet.h"
#include "llvm/ADT/SmallVector.h"
#include "llvm/ADT/iterator_range.h"
#include "llvm/CodeGen/Register.h"
#include "llvm/MC/MCRegister.h"
#include <limits>

namespace llvm {

struct LaneBitmask;
class MachineBasicBlock;
class MachineFunction;
class MachineInstr;
class MachineOperand;
class TargetRegisterInfo;
class TargetRegisterClass;

/// Represents a register operand with its sub-register index
class RegOperandInfo {
  MachineOperand *Operand;
  unsigned SubRegIdx;

public:
  RegOperandInfo(MachineOperand *Op, unsigned SubIdx = 0)
      : Operand(Op), SubRegIdx(SubIdx) {}

  MachineOperand *getOperand() const { return Operand; }
  unsigned getSubRegIdx() const { return SubRegIdx; }
};

/// Compute the allocatable register class whose registers can replace
/// \p BaseReg in all of \p Operands, each of which accesses \p BaseReg or its
/// sub-register at the given index. Returns nullptr if there is none.
const TargetRegisterClass *computeOperandsRegisterClass(
    MCRegister BaseReg, ArrayRef<RegOperandInfo> Operands,
    const AIEBaseInstrInfo *TII, const TargetRegisterInfo *TRI);

/// Structure representing a live range for a register
/// A live range can have multiple definitions (e.g., when different
/// sub-registers are defined separately) and multiple uses
class RegLiveRange {
  // All definitions that contribute to this live range
  SmallVector<RegOperandInfo, 4> Defs;

  // All uses of this live range
  SmallVector<RegOperandInfo, 4> Uses;

  // Base register for this live range (largest register that covers all
  // operands)
  MCRegister BaseReg = MCRegister::NoRegister;

  // Register class that satisfies all constraints for this live range.
  const TargetRegisterClass *RegisterClass = nullptr;

  // Explicit set of admissible physical registers for this live range.
  // This represents the semantic constraint: which registers can be used
  // based on instruction encoding. Initially populated from RegisterClass,
  // but can be further constrained by per-LR requirements (e.g., bypass).
  // Note: this is separate from availability - PostRegAlloc intersects this
  // with the global available registers set to get candidates.
  DenseSet<MCRegister> AdmissibleRegs;

  // Union of register units of AdmissibleRegs. Valid after analyze().
  PartSet AdmissibleRegUnits;

  // Virtual register assigned to this live range (if virtualized)
  Register VReg;

  // Whether this live range can be virtualized (physical register operands
  // replaced with virtual registers).  Non-virtualizable ranges are tracked
  // for liveness and interference purposes but their operands remain physical
  // throughout scheduling and register allocation.
  bool IsVirtualizable = true;

  // Whether this live range is scarce (has exactly 1 available register)
  bool IsScarce = false;

  // Whether this live range is reserved (virtualizable but register reserved).
  // This is used for disjoint live ranges that share a physical register with
  // subsequent full defs. Other ranges on the same register can be virtualized,
  // but that physical register is not made available to the register allocator.
  // The reserved range only exists to make all uses of the register covered.
  // Improvement from the reserved feature is marginal.
  bool IsReserved = false;

  // Unique ID for this live range (for debugging/tracking)
  // Use -1 as sentinel for invalid/cleared ranges
  int ID = -1;

  // Index: position of this live range in the final LiveRanges vector
  // after all filtering.  Set once at the end of analyze().
  unsigned Index = 0;

public:
  /// Construct a live range with the given ID and base register.
  RegLiveRange(int ID, MCRegister BaseReg) : BaseReg(BaseReg), ID(ID) {}

  void addDef(MachineOperand *DefOp, unsigned SubRegIdx);
  void addUse(MachineOperand *UseOp, unsigned SubRegIdx);

  /// Get the number of definitions
  size_t getNumDefs() const { return Defs.size(); }

  /// Get the number of uses
  size_t getNumUses() const { return Uses.size(); }

  /// Iterator access to definitions
  auto defs() const { return llvm::make_range(Defs.begin(), Defs.end()); }

  /// Iterator access to uses
  auto uses() const { return llvm::make_range(Uses.begin(), Uses.end()); }

  /// Iterator across all defs and uses.
  auto operands() const {
    return llvm::concat<const RegOperandInfo>(Uses, Defs);
  }

  /// Get the base register for this live range.
  MCRegister getBaseReg() const { return BaseReg; }

  /// Get the register class for this live range.
  const TargetRegisterClass *getRegisterClass() const { return RegisterClass; }

  /// Get the admissible physical registers for this live range.
  const DenseSet<MCRegister> &getAdmissibleRegs() const {
    return AdmissibleRegs;
  }

  /// Get the union of register units of AdmissibleRegs. Valid after analyze().
  const PartSet &getAdmissibleRegUnits() const { return AdmissibleRegUnits; }

  /// Fill AdmissibleRegUnits with the union of register units of
  /// AdmissibleRegs. Called once at the end of analyze().
  void fillAdmissibleRegUnits(const AIEBaseRegisterInfo *TRI);

  /// Get the virtual register assigned to this live range
  Register getVReg() const { return VReg; }

  /// Set the virtual register for this live range
  void setVReg(Register R) { VReg = R; }

  /// Return the index: position of this live range in the
  /// RegLiveRangeTracker::LiveRanges vector after all filtering.
  /// Used as the key in event schedules and liveness maps.
  unsigned getIndex() const { return Index; }

  /// Set the index.  Called once by RegLiveRangeTracker::analyze().
  void setIndex(unsigned I) { Index = I; }

  /// Check if this live range can be virtualized.
  bool isVirtualizable() const { return IsVirtualizable; }

  /// Set whether this live range can be virtualized.
  void setIsVirtualizable(bool V) { IsVirtualizable = V; }

  /// Check if this live range is scarce (has exactly 1 available register)
  bool isScarce() const { return IsScarce; }

  /// Set whether this live range is scarce
  void setIsScarce(bool Scarce) { IsScarce = Scarce; }

  /// Check if this live range is reserved (virtualizable but register reserved)
  bool isReserved() const { return IsReserved; }

  /// Set whether this live range is reserved
  void setIsReserved(bool Reserved) { IsReserved = Reserved; }

  /// Get the unique ID for this live range.
  int getID() const { return ID; }

  /// Set the register class and populate AdmissibleRegs.
  /// AdmissibleRegs is initially populated from the register class membership.
  void setRegisterClass(const TargetRegisterClass *RC);

  /// Set AdmissibleRegs to {BaseReg} for non-virtualizable ranges that bypass
  /// register class computation.
  void setAdmissibleRegsToBaseReg() {
    AdmissibleRegs.clear();
    if (BaseReg.isValid())
      AdmissibleRegs.insert(BaseReg);
  }

  /// Merge another live range into this one.
  /// Copies all defs and uses from Other into this range.
  /// Updates BaseReg to the smallest register that contains all operands from
  /// both ranges. This handles sibling registers (e.g., cml4 and cmh4) by
  /// finding their common super-register (dm4).
  /// Other is NOT cleared after the merge (caller must do that if needed).
  /// @param Other The live range to merge from.
  /// @param TRI Target register info for computing sub-register indices.
  /// Returns false if no common super-register can be found to contain all
  /// operand registers from both ranges, in which case neither range is
  /// modified.
  bool mergeFrom(const RegLiveRange &Other, const TargetRegisterInfo *TRI);

  /// Expand the base register to include an external register.
  /// This is used for registers that affect the live range's base (e.g.,
  /// live-out sentinels) but don't have corresponding operands.
  /// If ExtReg is larger than BaseReg, or if they are siblings requiring
  /// a common super-register, BaseReg is updated accordingly.
  /// Existing operands have their SubRegIdx values recomputed.
  /// @param ExtReg The external register to include.
  /// @param TRI Target register info for computing sub-register indices.
  /// Returns false if ExtReg neither contains nor is contained by BaseReg and
  /// no common super-register can be found, in which case the range is not
  /// modified.
  bool expandBaseToInclude(MCRegister ExtReg, const TargetRegisterInfo *TRI);

  /// Clear all state, making this an invalid/empty range.
  void clear();

  /// Check if this live range is valid.
  bool isValid() const { return ID >= 0; }

  /// Dump a brief summary of this live range for debugging.
  void dumpBrief(const TargetRegisterInfo *TRI) const;
};

/// Tracker for register live ranges in a MachineBasicBlock
class RegLiveRangeTracker {
  MachineFunction *MF;
  const AIEBaseRegisterInfo *TRI;
  const AIEBaseInstrInfo *TII;

  // List of all live ranges found in the block
  SmallVector<RegLiveRange, 16> LiveRanges;

  // All physical register operands in the block
  SmallVector<MachineOperand *, 32> AllPhysRegOperands;

  // Track whether registers have been virtualized
  bool RegistersVirtualized = false;

  // Register units available for reallocation (computed during analyze). A
  // register is available if all its units are in this set.
  PartSet AvailableUnits;

  // Cached most promising scarce range set (computed during analyze)
  std::vector<const RegLiveRange *> MostPromisingScarceRanges;

  // Counter for assigning unique IDs to live ranges
  int NextLiveRangeID = 0;

  // Set to true once analyze() has been called; guards the once-only
  // invariant enforced by the assert at the top of analyze().
  bool AnalysisDone = false;

  // When set, non-virtualizable ranges whose base register has this property
  // are kept in the live range list instead of being discarded. This is used
  // to track implicit-use live ranges for registers whose scheduling
  // dependencies were removed by simplifyReservedRegDeps.
  std::optional<AIEBaseRegisterInfo::PhysRegProperty> ImplicitRangesProperty;

  // The units of the reserved registers whose value crosses an iteration of
  // the loop. Live-in and live-out lists do not record reserved registers.
  PartSet CrossingReservedUnits;

  /// Get the sub-register index if AccessReg is a sub-register of BaseReg
  /// Returns 0 if AccessReg is not a sub-register of BaseReg
  unsigned getSubRegIndex(MCRegister AccessReg, MCRegister BaseReg) const;

  /// Return the set of register units of \p Reg.
  const PartSet &getRegUnits(MCRegister Reg) const;

  /// Return the union of the register units of all registers in \p Regs.
  PartSet getRegUnits(const DenseSet<MCRegister> &Regs) const;

  /// Return the set of register units of \p Reg that are covered by \p Lanes.
  /// Units without lane information are always included.
  PartSet getRegUnits(MCRegister Reg, LaneBitmask Lanes) const;

  /// Return the union of the register units covered by the live-in entries of
  /// \p MBB, respecting their lane masks, and of CrossingReservedUnits.
  PartSet getLiveInUnits(const MachineBasicBlock &MBB) const;

  /// Return the union of the register units covered by the live-out entries of
  /// \p MBB, respecting their lane masks, and of CrossingReservedUnits.
  PartSet getLiveOutUnits(const MachineBasicBlock &MBB) const;

  /// Compute the register class for a live range based on all its operands
  void computeRegisterClass(RegLiveRange &LR) const;

  /// First-stage safety filtering.
  bool hasTiedOperands(const RegLiveRange &LR) const;

  /// Check if a live range is fully defined in the block, given the register
  /// units \p TopLiveUnits of the range that are still live at the top of the
  /// block. Intersects them with the block's live-in units to determine if the
  /// register is truly defined within the block or comes from outside.
  /// This can discriminate between a truly undefined register (not in live-in,
  /// safe to virtualize) and a register defined outside the loop (in live-in,
  /// should be rejected to preserve loop-carried values).
  static bool isFullyDefined(const PartSet &TopLiveUnits,
                             const PartSet &LiveInUnits);

  /// Return the union of the register units of all operands of \p LR.
  PartSet getOperandUnits(const RegLiveRange &LR) const;

  /// Second-stage full coverage pruning
  void pruneByFullCoverage();

  /// Return true if no physical register operand that is not held by a live
  /// range shares register units with the operands of any live range.
  bool isFullyCovered() const;

  /// Return true if the register units of all operands of every live range
  /// are covered by the units of the range's base register. This is the
  /// invariant that merging and base expansion must maintain.
  bool isBaseCoveringOperands() const;

  //===--------------------------------------------------------------------===//
  // Analyze helper methods (decomposition of analyze())
  //===--------------------------------------------------------------------===//

  /// State passed through the liveness scan.
  /// Groups the mutable state that is threaded through the backward scan.
  struct LivenessScanState {
    /// The register units that are still live above the current scan point,
    /// per live range, indexed like LiveRanges. Absorbed and discarded ranges
    /// hold no units. After every merge step the sets of all live ranges are
    /// pairwise disjoint.
    SmallVector<PartSet, 16> LiveUnits;

    /// The union of the live units of all live ranges. It is a summary that
    /// lets an access that overlaps no live range skip the scan over all
    /// ranges.
    PartSet AllLive;

    /// Live units that no live range owns. Only a def removes units from
    /// here, and no range ever takes them over. A def whose units overlap
    /// them makes the range of that def reserved. Units enter through
    /// initUnownedUnits (live-outs) and discardLiveRange.
    PartSet UnownedUnits;

    /// Register units of the registers used implicitly.
    PartSet ImplicitUnits;

    /// Semantic order of the instruction the scan is currently processing.
    unsigned CurrentOrder = 0;

    /// Value of FirstDefOrder for a register unit that is not defined in the
    /// block. It compares greater than any semantic order.
    static constexpr unsigned NotDefined = std::numeric_limits<unsigned>::max();

    /// For each register unit, indexed by RegUnit, the semantic order of the
    /// first instruction that defines it, or NotDefined. Sized and filled by
    /// collectOperandsAndFirstDefs.
    SmallVector<unsigned, TotalNumRegUnits> FirstDefOrder;
  };

  /// Merge the live ranges aliasing the access \p MO into \p LRIdx and update
  /// the live units: a def kills its units, a use makes them live. This is
  /// the single merge step shared by defs and uses.
  void mergeAliasingLiveRanges(unsigned LRIdx, const MachineOperand &MO,
                               LivenessScanState &State);

  /// Helper to find the most promising scarce range set.
  /// Called by analyze() to populate MostPromisingScarceRanges.
  std::vector<const RegLiveRange *> findMostPromisingScarceRanges() const;

  /// Collect base registers from RESERVED live ranges.
  DenseSet<MCRegister> collectReservedBaseRegs() const;

  /// Populate AvailableUnits from non-reserved live ranges: the units of the
  /// base registers that don't overlap with reserved.
  void computeAvailableUnits(const DenseSet<MCRegister> &ReservedRegs);

  /// Return true if all units of \p Reg are available for reallocation.
  bool isAvailable(MCRegister Reg) const;

  /// Add caller-saved registers that are completely unused in the block.
  /// Uses AllPhysRegOperands member for used registers, and iterates
  /// MBB.liveins() and MBB.liveouts() directly.
  /// @param MBB The machine basic block (for live-in/out iteration).
  /// @param ImplicitUnits Register units of the registers used implicitly.
  /// @param ReservedRegs Reserved base registers.
  void addUnusedCallerSavedRegs(MachineBasicBlock &MBB,
                                const PartSet &ImplicitUnits,
                                const DenseSet<MCRegister> &ReservedRegs);

  /// Mark live ranges as scarce if they have exactly 1 available register.
  void markScarceRanges();

  /// Return true if an instruction before the one being scanned, in semantic
  /// order, defines any of the register units in \p Units. Answered from
  /// FirstDefOrder, so the cost is linear in the number of units, not in the
  /// number of instructions.
  bool areUnitsDefinedBefore(const PartSet &Units,
                             const LivenessScanState &State) const;

  /// Collect the physical register operands and compute FirstDefOrder.
  /// Also populates ImplicitUnits.
  void collectOperandsAndFirstDefs(ArrayRef<MachineInstr *> SemanticOrder,
                                   LivenessScanState &State);

  /// Initialize the unowned units from the live-out registers.
  void initUnownedUnits(const MachineBasicBlock &MBB, LivenessScanState &State);

  /// Make the live units \p Units dead: remove them from AllLive and from the
  /// range that holds them. The live units of the ranges are pairwise
  /// disjoint, so the scan over the ranges stops as soon as all of them have
  /// been found.
  void killLiveUnits(const PartSet &Units, LivenessScanState &State) const;

  /// Return true if the live units of all live ranges are pairwise disjoint,
  /// discarded or absorbed ranges hold no live units, and AllLive is exactly
  /// their union.
  bool areLiveUnitsDisjoint(const LivenessScanState &State) const;

  /// Return true if the access \p MO to the registers with units \p RegUnits
  /// belongs to the live range \p LRIdx, whose live units overlap \p RegUnits.
  /// A read of the register a range is based on does not belong to it if the
  /// range's units were partially redefined and have no producer above: the
  /// read then starts a new range that takes over those units.
  bool isJoinableAccess(unsigned LRIdx, const PartSet &RegUnits,
                        const MachineOperand &MO,
                        const LivenessScanState &State) const;

  /// Select the first live range an access to \p RegUnits joins.
  std::optional<unsigned>
  selectLiveRangeToJoin(const PartSet &RegUnits, const MachineOperand &MO,
                        const LivenessScanState &State) const;

  /// Return the live ranges other than \p ExceptIdx whose live units overlap
  /// \p Units.
  SmallVector<unsigned, 4>
  findOverlappingLiveRanges(unsigned ExceptIdx, const PartSet &Units,
                            const LivenessScanState &State) const;

  /// Absorb the live ranges \p SrcIdxs into \p TargetIdx. Returns false if a
  /// merge fails, in which case both ranges are discarded.
  bool absorbLiveRanges(unsigned TargetIdx, ArrayRef<unsigned> SrcIdxs,
                        LivenessScanState &State);

  /// Return the units that are still live, in any live range or the unowned
  /// units, at the top of the block once the scan is complete.
  PartSet getTopLiveUnits(const LivenessScanState &State) const;

  /// Expand the base of \p LRIdx if \p Reg is a strict super-register of it.
  void expandBaseForAccess(unsigned LRIdx, MCRegister Reg);

  /// Expand the base of \p LR to the widest super-register of it whose units
  /// are all live, given the live units \p Live and the units of the base.
  void expandBaseWithin(RegLiveRange &LR, const PartSet &Live) const;

  /// Create a live range for an access to \p Reg that joins no existing range.
  unsigned createLiveRange(MCRegister Reg, const MachineOperand &MO,
                           LivenessScanState &State);

  /// Get or create a live range for a register operand.
  /// Returns the live range index.
  unsigned getOrCreateLiveRangeForOperand(MCRegister Reg, MachineOperand *MO,
                                          LivenessScanState &State);

  /// Process a single register operand: attach it to a live range, merge the
  /// aliasing ranges and update the live units.
  void processOperand(MachineOperand &MO, LivenessScanState &State);

  /// Process def operands for a single instruction (reverse pass).
  void processDefsInInstruction(MachineInstr &MI, LivenessScanState &State);

  /// Apply the kill flags of MI's register uses (reverse pass). A killed use
  /// means that none of its units is live after MI, so a later read of those
  /// units observes an undefined value. Remove such units from the live
  /// ranges so that the uses of MI start a new live range instead of joining
  /// the later one.
  void applyKillsInInstruction(MachineInstr &MI, LivenessScanState &State);

  /// Process use operands for a single instruction (reverse pass).
  void processUsesInInstruction(MachineInstr &MI, LivenessScanState &State);

  /// Return the index in LiveRanges of the range that holds \p MO as a def or
  /// use, or std::nullopt if no range holds it.
  std::optional<unsigned>
  findLiveRangeOfOperand(const MachineOperand *MO) const;

  /// Absorb SrcIdx into TargetIdx: merge the two live ranges and their live
  /// units. Clears LR[SrcIdx] on success.  Returns false if the merge fails,
  /// in which case neither range is modified.
  bool absorbLiveRange(unsigned TargetIdx, unsigned SrcIdx,
                       LivenessScanState &State);

  /// Drop a live range that could not be merged with an overlapping one. Its
  /// live units join the unowned units.
  void discardLiveRange(unsigned LRIdx, LivenessScanState &State);

  /// Merge the per-sub-register live ranges of a composite physical register
  /// into a single LR.  Called at the end of use processing for each
  /// instruction: any use-use tied operand group (DstOps empty in
  /// getTiedRegInfo) represents sub-registers of the same composite register
  /// that must be allocated together.  Without this merge, sub-registers
  /// defined by separate instructions would be virtualized independently and
  /// PostRegAlloc could assign incompatible halves.
  void mergeCompositeSubregLRs(MachineInstr &MI, LivenessScanState &State);

  /// Perform the liveness scan over all instructions.
  void performLivenessScan(ArrayRef<MachineInstr *> SemanticOrder,
                           LivenessScanState &State);

  /// Apply first-stage safety filtering to live ranges.
  void applySafetyFiltering(const MachineBasicBlock &MBB,
                            const LivenessScanState &State);

  /// Compute register classes and apply register class filtering.
  void computeRegisterClassesAndFilter();

  //===--------------------------------------------------------------------===//
  // Schedule class-preserving register class refinement
  //===--------------------------------------------------------------------===//

  /// Information about an instruction with variable itineraries.
  /// Used during register class refinement to preserve schedule class
  /// determinism.
  struct VarItinInstrInfo {
    /// The RC requirements for each operand from the original physreg match.
    ArrayRef<OperandRCRequirement> OrigOperandRCs;
  };

  /// Map from instruction to its variable itinerary info.
  using VarItinInstrMap = DenseMap<MachineInstr *, VarItinInstrInfo>;

  /// Stage 2 of register class refinement: collect instructions with variable
  /// itineraries and record their original schedule classes.
  void collectVariableItinInstructions(VarItinInstrMap &VarItinInstrs) const;

  /// Stage 3 of register class refinement: check if schedule classes changed
  /// and narrow LR register classes to restore the original schedule class.
  /// When narrowing is impossible (no common subclass), the LR's register
  /// class is set to null, marking it for removal from virtualization
  /// candidates. Null-RC LRs are treated as their original physical registers
  /// in subsequent iterations.
  /// Returns true if any register class was narrowed or nulled.
  bool checkAndRefineSchedClasses(const VarItinInstrMap &VarItinInstrs);

  /// Orchestrate the three-stage register class refinement algorithm.
  /// Called at the end of computeRegisterClassesAndFilter().
  void refineRegisterClassesForSchedClass();

  /// Finalize available registers and scarcity after all filtering.
  void finalizeAvailabilityAndScarcity(MachineBasicBlock &MBB,
                                       const LivenessScanState &State);

public:
  RegLiveRangeTracker(MachineFunction &MF);

  /// Process a MachineBasicBlock to find all register live ranges.
  ///
  /// May only be called once per tracker instance: each tracker is
  /// constructed for a single loop block and analyzed exactly once.
  ///
  /// @param MBB The machine basic block to analyze.
  /// @param SemanticOrder The semantic instruction order (required - must be
  ///                      non-empty).
  void analyze(MachineBasicBlock &MBB, ArrayRef<MachineInstr *> SemanticOrder);

  /// Get all live ranges
  ArrayRef<RegLiveRange> getLiveRanges() const { return LiveRanges; }

  /// Return the live range at index \p Index.
  /// Equivalent to getLiveRanges()[Index].
  const RegLiveRange &operator[](unsigned Index) const {
    return LiveRanges[Index];
  }

  /// Return the index of the live range that owns operand \p MO as a def
  /// or use, or std::nullopt if not found.
  std::optional<unsigned> getIndexForOperand(const MachineOperand *MO) const;

  /// Dump the live range information for debugging.
  /// @param Header Optional header string to print before the dump.
  /// @param ShowAvailableRegs If false, suppress the available register set
  ///        section. Pass false when dumping before
  ///        finalizeAvailabilityAndScarcity() has run.
  void dump(const char *Header = nullptr, bool ShowAvailableRegs = true) const;

  /// Overlap policy for virtualization with respect to RESERVED ranges.
  enum class OverlapPolicy {
    /// Do not virtualize any range that overlaps a RESERVED base register.
    /// This is the safe default that prevents regressions.
    DisallowOverlapWithReservedBase,
    /// Allow virtualizing ranges that overlap RESERVED bases.
    /// This enables the RESERVED semantics for disjoint ranges sharing a base.
    AllowOverlapWithReservedBase
  };

  /// Replace filtered physical registers with virtual registers.
  /// This modifies the MachineBasicBlock and updates LiveRanges with VReg info.
  /// RESERVED and non-virtualizable ranges are never virtualized.
  /// Other ranges may be filtered based on the policy.
  /// This is a non-destructive operation that supports partial virtualization.
  void virtualizeFilteredPhysRegs(
      OverlapPolicy Policy = OverlapPolicy::DisallowOverlapWithReservedBase);

  /// Get the register units available for reallocation.
  /// Valid after analyze().
  const PartSet &getAvailableUnits() const { return AvailableUnits; }

  /// Rewrite virtual registers to physical registers using the provided
  /// mapping.
  /// @param VRegToPhysMap Mapping from virtual registers to physical registers
  void rewriteToPhysRegs(const DenseMap<Register, MCRegister> &VRegToPhysMap);

  /// Restore original physical registers from virtual registers
  /// Uses the LiveRanges to map VRegs back to their original PhysRegs
  /// This is a convenience method that builds the mapping and calls
  /// rewriteToPhysRegs
  void restoreOriginalPhysRegs();

  /// Check if registers are currently virtualized
  bool areRegistersVirtualized() const;

  /// Get the most promising scarce range set for packing.
  /// Returns the cached value computed during analyze().
  /// An empty vector signals that no such set could be found.
  const std::vector<const RegLiveRange *> &
  getMostPromisingScarceRanges() const {
    return MostPromisingScarceRanges;
  }

  /// Retain non-virtualizable live ranges whose base register has \p Prop.
  /// By default all non-virtualizable ranges are discarded; calling this
  /// before analyze() keeps those that carry \p Prop (e.g. LocalScope),
  /// preserving liveness information for registers whose scheduling
  /// dependencies were removed by simplifyReservedRegDeps.
  void trackImplicitRanges(AIEBaseRegisterInfo::PhysRegProperty Prop) {
    ImplicitRangesProperty = Prop;
  }
};

/// \return the units of the reserved registers whose value crosses an
/// iteration of the loop whose body is \p Body: the body reads them before
/// writing them, or does not read their last write.
PartSet getReservedUnitsCrossingIterations(ArrayRef<MachineInstr *> Body,
                                           const MachineRegisterInfo &MRI);

} // end namespace llvm

#endif // LLVM_LIB_TARGET_AIE_AIEREGDEFUSETRACKER_H
