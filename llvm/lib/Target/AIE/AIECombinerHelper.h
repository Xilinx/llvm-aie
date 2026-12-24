//=== lib/CodeGen/GlobalISel/AIECombinerHelper.h --------------------------===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2023-2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIB_TARGET_AIE_AIECOMBINERHELPER_H
#define LLVM_LIB_TARGET_AIE_AIECOMBINERHELPER_H

#include "AIEPtrModOptimizer.h"
#include "llvm/CodeGen/GlobalISel/CombinerHelper.h"
#include "llvm/CodeGen/GlobalISel/MachineIRBuilder.h"
#include "llvm/CodeGen/MachineInstr.h"
#include <array>
namespace llvm {

struct AIEBaseInstrInfo;

struct ShuffleMaskValidity {
  bool IsValid;
  // Holds mask indices that don't satisfy the mask constraints
  SmallVector<unsigned, 4> MaskExceptions;
};

struct FrequentIndexResult {
  unsigned FrequentIdx;
  unsigned NonMatchingCount;
};

struct AIEConcatUnmergeCombineMatchData {
  // Concat Instruction's MBB where the G_CONCAT of ConcatSub[0] through
  // ConcatSub[n-1] should be created.
  MachineBasicBlock *NewConcatMBB = nullptr;
  // Concat Source Registers.
  SmallVector<Register, 4> ConcatSubVecs;

  // The MBB of the PHIs feeding the G_CONCAT, where the new PHI is created.
  // It may differ from the G_CONCAT's MBB (e.g. a loop header whose PHIs are
  // concatenated in the latch, after an inner loop).
  MachineBasicBlock *PhiMBB = nullptr;

  // PHI component of the backedge
  // Register for the PHI Source operand 2 sitting in the backedge path.
  std::optional<Register> UnmergeSourceReg;

  // The PHI incoming block associated with the unmerge (back-edge) operand.
  // This is the actual CFG predecessor of the PHI for that operand, which is
  // not necessarily the block where the unmerge source is defined.
  MachineBasicBlock *UnmergeIncomingMBB = nullptr;
};

/// The mask is represented by a sawtooth function F with Period, Height and
/// Amplitude, i.e., F(idx + Period) = F(idx) = Height + idx * Amplitude, where
/// idx >= 0.
/// Example: mask = (4, 6, 8, 4, 6, 8) <=> Height=4, Amplitude=2, Period=3
class MaskMatch {
public:
  MaskMatch(unsigned MaskHeight, unsigned MaskPeriod = 0, int MaskAmplitude = 1)
      : Period{MaskPeriod}, Height{MaskHeight}, Amplitude{MaskAmplitude} {}

  bool isValidMask(ArrayRef<int> Mask) const;
  ShuffleMaskValidity getShuffleMaskValidity(ArrayRef<int> Mask) const;

  unsigned getHeight() const { return Height; }

  static bool isMaskWithAllUndefs(ArrayRef<int> Mask);
  static std::optional<unsigned> getHeight(ArrayRef<int> Mask, unsigned Period);
  static std::optional<int> getUniqueIndex(ArrayRef<int> Mask);
  static bool isMaskWithinRangeOrUndef(ArrayRef<int> Mask, int MinValue,
                                       int MaxValue);
  static std::optional<FrequentIndexResult>
  getFrequentIndexResult(ArrayRef<int> Mask, unsigned MinFrequency);

  unsigned getMaskValue(unsigned Idx) const {
    unsigned BaseIdx = Period == 0 ? Idx : Idx % Period;
    return Height + BaseIdx * Amplitude;
  }

protected:
  unsigned Period = 0;
  unsigned Height = 0;
  /// Negative amplitude can be used for reverse mask patterns.
  int Amplitude = 1;
};

struct AIESingleDiffLaneBuildVectorMatchData {
  /// Destination register of G_BUILD_VECTOR
  Register DstVecReg;
  /// The repeated register
  Register SplatReg;
  /// Register for the differing element
  Register DifferingReg;
  /// Lane index of the single differing element
  unsigned DifferingIndex;
};

/// Match data for combine_alternating_build_vector.
/// Describes a G_BUILD_VECTOR whose operands form a repeating sub-pattern of
/// length Period. The Period elements are packed into a single scalar of
/// MergedBits width and then broadcast into the full vector.
struct AIEAlternatingBuildVectorMatchData {
  /// Destination register of the G_BUILD_VECTOR.
  Register DstVecReg;
  /// The repeating period element registers (length = Period).
  SmallVector<Register, 4> PeriodElts;
  /// Width in bits of the merged scalar (= ElemBits * Period).
  unsigned MergedBits;
};

/// \return whether Concat-Unmerge-PHI combine pattern based on  \p ConcatI is
/// found.
bool matchConcatUnmergePhis(MachineInstr &ConcatI, MachineRegisterInfo &MRI,
                            CombinerHelper &Helper,
                            AIEConcatUnmergeCombineMatchData &MatchInfo);
/// apply Concat-Unmerge-PHI Combiner
void applyConcatUnmergePhis(MachineInstr &ConcatI, MachineRegisterInfo &MRI,
                            MachineIRBuilder &B,
                            AIEConcatUnmergeCombineMatchData &MatchInfo,
                            GISelChangeObserver &Observer);

/// Look for any PtrAdd instruction that use the same base as \a MI that can be
/// combined with it and stores the combine in \a MatchInfo
/// \return true if an instruction is found
bool matchLdStInc(MachineInstr &MI, MachineRegisterInfo &MRI,
                  CombinerHelper &Helper, const TargetInstrInfo &TII,
                  AIE::Combiner &MatchInfo);
/// Combines \a MI and the instruction stored in \a GlobalCombinerPtr
void applyLdStInc(MachineInstr &MI, MachineRegisterInfo &MRI,
                  CombinerHelper &Helper, MachineIRBuilder &B,
                  GISelChangeObserver &Observer,
                  AIE::FoundCombiners *GlobalCombinerPtr);
/// Applies \a MatchInfo, the combine that matchLdStInc found for \a MI
void applyLdStInc(MachineInstr &MI, MachineRegisterInfo &MRI,
                  CombinerHelper &Helper, MachineIRBuilder &B,
                  GISelChangeObserver &Observer,
                  const AIE::Combiner &MatchInfo);
/// Lower an upd/ext intrinsic to its target indexed instruction
/// (G_AIE_EXTRACT_MATRIX_INDEXED / G_AIE_INSERT_MATRIX_INDEXED). The
/// idx+1 → autoinc promotion is handled separately by
/// matchIndexedToAutoInc / applyIndexedToAutoInc.
bool matchUpdExt(MachineInstr &MI, MachineRegisterInfo &MRI,
                 const TargetInstrInfo &TII, unsigned &MatchInfo);
void applyUpdExt(MachineInstr &MI, MachineRegisterInfo &MRI,
                 CombinerHelper &Helper, MachineIRBuilder &B,
                 GISelChangeObserver &Observer, unsigned &MatchInfo);
/// Lower insert_staging intrinsics (bf16/int/fp8) to
/// G_AIE_INSERT_STAGING_INDEXED. The idx+1 → autoinc promotion is handled
/// separately by matchIndexedToAutoInc / applyIndexedToAutoInc.
bool matchStagingInsert(MachineInstr &MI, MachineRegisterInfo &MRI,
                        const TargetInstrInfo &TII, unsigned &MatchInfo);
void applyStagingInsert(MachineInstr &MI, MachineRegisterInfo &MRI,
                        CombinerHelper &Helper, MachineIRBuilder &B,
                        GISelChangeObserver &Observer, unsigned &MatchInfo);
/// The G_AIE_ADD_IDX %idx, 1 that combine_indexed_to_autoinc absorbs, together
/// with the opcode the root becomes and the def position the post-incremented
/// index takes in it.
struct IndexedToAutoIncMatch {
  MachineInstr *AddMI = nullptr;
  unsigned AutoIncOpcode = 0;
  unsigned PostIncDefIdx = 0;
};
/// Match a G_AIE_..._INDEXED whose index register has a G_ADD %x, 1 that
/// can be absorbed as a post-increment, upgrading the instruction to the
/// corresponding G_AIE_..._AUTOINC. Instructions with two index channels are
/// upgraded one channel at a time.
bool matchIndexedToAutoInc(MachineInstr &MI, MachineRegisterInfo &MRI,
                           const TargetInstrInfo &TII,
                           IndexedToAutoIncMatch &MatchInfo);
void applyIndexedToAutoInc(MachineInstr &MI, MachineRegisterInfo &MRI,
                           MachineIRBuilder &B, GISelChangeObserver &Observer,
                           const TargetInstrInfo &TII,
                           IndexedToAutoIncMatch &MatchInfo);
/// Keeps index-register values in their own type (s5) instead of s32.
///
/// Index operands of the G_AIE_* indexed instructions only use the low 5 bits
/// of their index. The pre-legalizer combiner truncates the index operand of
/// the intrinsics to s5, and \c narrowTruncToIndex rebuilds the computation of
/// a truncated scalar of any width >= 5 (constants, adds of constants as
/// G_AIE_ADD_IDX, masks, extensions and loop-carried PHIs) in s5, leaving the
/// wide computation to its other users. The post-legalizer combiners only see
/// s5 index operands. The s5 values are mapped to the index register bank by
/// RegBankSelect.
class AIEIndexNarrower {
public:
  /// Rebuild a G_TRUNC to s5 of a narrowable computation in s5.
  bool narrowTruncToIndex(MachineInstr &MI, MachineRegisterInfo &MRI,
                          CombinerHelper &Helper, MachineIRBuilder &B,
                          GISelChangeObserver &Observer);

private:
  /// Clones of wide values computed in s5, valid as long as they have a def.
  DenseMap<Register, Register> Cache;
};

/// Match data for combine_vselmaxmin.
/// Holds the vadd32.mask VSEL def and the combined G_AIE_VSEL[MAX/MIN]R opcode.
struct VselMaxMinMatchData {
  MachineInstr *VselMI = nullptr;
  unsigned CombinedOpcode = 0;
};
/// Match a max/min reduce intrinsic fed by vadd32.mask mode=2 (VSEL) for
/// fusion into G_AIE_VSEL[MAX/MIN]R.
bool matchVselMaxMin(MachineInstr &MI, MachineRegisterInfo &MRI,
                     CombinerHelper &Helper, const AIEBaseInstrInfo &TII,
                     VselMaxMinMatchData &MatchInfo);
/// Fuse the matched reduce and VSEL into G_AIE_VSEL[MAX/MIN]R.
void applyVselMaxMin(MachineInstr &MI, MachineRegisterInfo &MRI,
                     CombinerHelper &Helper, MachineIRBuilder &B,
                     GISelChangeObserver &Observer,
                     VselMaxMinMatchData &MatchInfo);
/// Look for G_AIE_INSERT_MATRIX_* with insert operand defined in a
/// different basic block and  sink the  instruction just above
/// G_AIE_INSERT_MATRIX_* \return true if the pattern is found
bool matchSinkInsertMatrixOperand(
    MachineInstr &MI, MachineRegisterInfo &MRI, GISelChangeObserver &Observer,
    CombinerHelper &Helper, std::function<void(MachineIRBuilder &)> &MatchInfo);
/// Look for any G_AIE_INSERT_MATRIX_INDEXED/POSTINC instruction that consumes
/// the loaded value of \a MI.
/// \return true if an instruction is found
bool matchMatrixUpdLoad(MachineInstr &MI, MachineRegisterInfo &MRI,
                        CombinerHelper &Helper, const TargetInstrInfo &TII,
                        std::pair<bool, MachineInstr *> &MatchInfo);
void applyMatrixUpdLoad(MachineInstr &MI, MachineRegisterInfo &MRI,
                        CombinerHelper &Helper, MachineIRBuilder &B,
                        GISelChangeObserver &Observer,
                        std::pair<bool, MachineInstr *> &MatchInfo);
/// Look for any G_AIE_INSERT_STAGING_INDEXED/AUTOINC instruction that consumes
/// the loaded value of \a MI.
/// \return true if an instruction is found
bool matchStagingUpdLoad(MachineInstr &MI, MachineRegisterInfo &MRI,
                         CombinerHelper &Helper, const TargetInstrInfo &TII,
                         std::pair<bool, MachineInstr *> &MatchInfo);
void applyStagingUpdLoad(MachineInstr &MI, MachineRegisterInfo &MRI,
                         CombinerHelper &Helper, MachineIRBuilder &B,
                         GISelChangeObserver &Observer,
                         std::pair<bool, MachineInstr *> &MatchInfo);
/// The stream read feeding a staging insert, and the bitcasts in between.
struct StagingInsertStreamMatch {
  MachineInstr *StreamRead = nullptr;
  SmallVector<MachineInstr *, 2> Casts;
  /// Whether the insert, and hence the fused instruction, post-increments the
  /// index.
  bool IsAutoInc = false;
};
/// Match a G_AIE_INSERT_STAGING_INDEXED/AUTOINC \p MI that inserts the value of
/// a stream read that has no other use, for fusion into
/// G_AIE_(AUTOINC_)INDEXED_STAGING_SS_LOAD.
bool matchStagingInsertStream(MachineInstr &MI, MachineRegisterInfo &MRI,
                              const TargetInstrInfo &TII,
                              StagingInsertStreamMatch &MatchInfo);
void applyStagingInsertStream(MachineInstr &MI, MachineRegisterInfo &MRI,
                              MachineIRBuilder &B,
                              GISelChangeObserver &Observer,
                              const TargetInstrInfo &TII,
                              StagingInsertStreamMatch &MatchInfo);
/// Match MX fifo_ld_pop followed by insert_staging for fusion into
/// G_AIE_MX_INDEXED_STAGING_FIFO_LOAD. Absorbing a following idx + 1 into the
/// autoinc form is left to combine_indexed_to_autoinc.
bool matchMXStagingUpdLoad(MachineInstr &MI, MachineRegisterInfo &MRI,
                           CombinerHelper &Helper, const TargetInstrInfo &TII,
                           MachineInstr *&MatchInfo);
void applyMXStagingUpdLoad(MachineInstr &MI, MachineRegisterInfo &MRI,
                           CombinerHelper &Helper, MachineIRBuilder &B,
                           GISelChangeObserver &Observer,
                           const TargetInstrInfo &TII,
                           MachineInstr *&MatchInfo);
/// Look for any G_AIE_EXTRACT_MATRIX_INDEXED/POSTINC instruction that consumed
/// by the \a MI.
/// \return true if an instruction is found
bool matchMatrixExtStore(MachineInstr &MI, MachineRegisterInfo &MRI,
                         CombinerHelper &Helper, const TargetInstrInfo &TII,
                         std::pair<bool, MachineInstr *> &MatchInfo);
void applyMatrixExtStore(MachineInstr &MI, MachineRegisterInfo &MRI,
                         CombinerHelper &Helper, MachineIRBuilder &B,
                         GISelChangeObserver &Observer,
                         std::pair<bool, MachineInstr *> &MatchInfo);
/// Look for any intrinsic instruction that can be combined with matrix
/// update/extract
/// \return true if an instruction is found
bool matchMatrixIntrinsicIndexed(
    MachineInstr &MI, MachineRegisterInfo &MRI, CombinerHelper &Helper,
    const TargetInstrInfo &TII,
    std::pair<std::optional<SmallVector<MachineInstr *, 4>>, MachineInstr *>
        &MatchInfo);
void applyMatrixIntrinsicIndexed(
    MachineInstr &MI, MachineRegisterInfo &MRI, CombinerHelper &Helper,
    MachineIRBuilder &B, GISelChangeObserver &Observer,
    std::pair<std::optional<SmallVector<MachineInstr *, 4>>, MachineInstr *>
        &MatchInfo);
/// Eliminate redundant pre-index adds by rewriting G_ADD uses of the
/// pre-increment index register in terms of the AUTOINC's post-index def.
bool matchPreIdxAddToPostIdx(MachineInstr &MI, MachineRegisterInfo &MRI,
                             CombinerHelper &Helper,
                             const AIEBaseInstrInfo &TII, Register &MatchInfo);
void applyPreIdxAddToPostIdx(MachineInstr &MI, MachineRegisterInfo &MRI,
                             CombinerHelper &Helper, MachineIRBuilder &B,
                             GISelChangeObserver &Observer,
                             Register &MatchInfo);

/// Look for  with G_IMPLICIT_DEF source operands
/// \return true if such an instruction is found
bool matchAddVecEltUndef(MachineInstr &MI, MachineRegisterInfo &MRI,
                         const TargetInstrInfo &TII);
/// Combine G_AIE_ADD_VECTOR_ELT_HI with COPY
void applyAddVecEltUndef(MachineInstr &MI, MachineRegisterInfo &MRI,
                         MachineIRBuilder &B, GISelChangeObserver &Observer);
/// combine G_GLOBAL_VALUE with G_CONSTANT and store in \a MatchData
/// \return true if it is possible to combine
void applyGlobalValOffset(MachineInstr &MI, MachineRegisterInfo &MRI,
                          MachineIRBuilder &B, GISelChangeObserver &Observer,
                          uint64_t &MatchInfo);
bool matchGlobalValOffset(MachineInstr &MI, MachineRegisterInfo &MRI,
                          uint64_t &MatchInfo);
/// Combine G_SHUFFLE_VECTOR(G_BUILD_VECTOR (VAL, UNDEF, ...), mask<0,0,...>)
/// idiom into G_AIE_BROADCAST
bool matchBroadcastElement(MachineInstr &MI, MachineRegisterInfo &MRI,
                           std::pair<Register, Register> &MatchInfo);
bool matchShuffleToBroadcast(MachineInstr &MI, MachineRegisterInfo &MRI,
                             const AIEBaseInstrInfo &TII, BuildFnTy &MatchInfo);
/// Combine G_SHUFFLE_VECTOR(G_BUILD_VECTOR (VAL, UNDEF, ...), mask<0,0,...>)
/// idiom into G_AIE_VSEL
bool matchShuffleToVSel(MachineInstr &MI, MachineRegisterInfo &MRI,
                        const AIEBaseInstrInfo &TII, BuildFnTy &MatchInfo);
/// Combine a shuffle vector with a mask that extracts the only element from
/// the first source vector and broadcasts it.
bool matchShuffleToExtractBroadcast(MachineInstr &MI, MachineRegisterInfo &MRI,
                                    const AIEBaseInstrInfo &TII,
                                    BuildFnTy &MatchInfo);
/// \return true if \a MemI and \a Dest can be combined into one instruction
/// built at \a Dest's position.
///
/// \param FoldsLoad The caller folds \a MemI, which getFoldableDef returned,
/// into \a Dest: the copies and bitcasts in between die, and the caller fixes
/// the debug instructions (fixDebugUsesOfFoldedLoad).
bool canDelayMemOp(MachineInstr &MemI, MachineInstr &Dest,
                   const MachineRegisterInfo &MRI, bool FoldsLoad = false);
/// \return true if \a MemI and \a Dest can be combined into one instruction
/// built at \a MemI's position, which executes as \a FusedDesc.
///
/// \param SideEffectsAreChecked When false (the default), asserts that \a Dest
/// is not a G_INTRINSIC_W_SIDE_EFFECTS and does not load/store. Set it if the
/// only side effects of \a Dest are the control and status register accesses
/// of \a FusedDesc, which this checks.
bool canAdvanceOp(MachineInstr &MemI, MachineInstr &Dest,
                  const MachineRegisterInfo &MRI, const MCInstrDesc &FusedDesc,
                  bool SideEffectsAreChecked = false);
/// Find the def instruction for \p Reg, folding away any trivial copies and
/// bitcasts. May return nullptr if \p Reg is not a generic virtual register.
MachineInstr *getDefIgnoringCopiesAndBitcasts(Register Reg,
                                              const MachineRegisterInfo &MRI);
/// \return the instruction that defines \p Reg, looking through copies and
/// bitcasts, if a fold into \p User can take it away: it is in the block of
/// \p User, and nothing but \p User gets its value. Debug uses do not count.
/// The caller has to check the other results of the instruction, if any.
MachineInstr *getFoldableDef(const MachineInstr &User, Register Reg,
                             const MachineRegisterInfo &MRI);

bool matchExtractVecEltAndExt(MachineInstr &MI, MachineRegisterInfo &MRI,
                              std::pair<MachineInstr *, bool> &MatchInfo);
void applyExtractVecEltAndExt(MachineInstr &MI, MachineRegisterInfo &MRI,
                              MachineIRBuilder &B,
                              std::pair<MachineInstr *, bool> &MatchInfo,
                              GISelChangeObserver &Observer);

bool matchSplatVector(MachineInstr &MI, MachineRegisterInfo &MRI,
                      std::pair<Register, Register> &MatchInfo);
bool applySplatVector(MachineInstr &MI, MachineRegisterInfo &MRI,
                      MachineIRBuilder &B,
                      std::pair<Register, Register> &MatchInfo,
                      GISelChangeObserver &Observer);

bool matchSingleDiffLaneBuildVector(
    MachineInstr &MI, MachineRegisterInfo &MRI,
    AIESingleDiffLaneBuildVectorMatchData &MatchInfo);
bool applySingleDiffLaneBuildVector(
    MachineInstr &MI, MachineRegisterInfo &MRI, MachineIRBuilder &B,
    AIESingleDiffLaneBuildVectorMatchData &MatchInfo,
    GISelChangeObserver &Observer);

bool matchSymmetricBuildVector(MachineInstr &MI, MachineRegisterInfo &MRI,
                               GISelChangeObserver &Observer,
                               BuildFnTy &MatchInfo);

bool matchUnpadVector(MachineInstr &MI, MachineRegisterInfo &MRI,
                      const AIEBaseInstrInfo &TII);
void applyUnpadVector(MachineInstr &MI, MachineRegisterInfo &MRI,
                      MachineIRBuilder &B, GISelChangeObserver &Observer);

bool matchPadVector(MachineInstr &MI, MachineRegisterInfo &MRI,
                    const AIEBaseInstrInfo &TII, Register &MatchedInputVector);
bool matchConcatPadVector(MachineInstr &MI, MachineRegisterInfo &MRI,
                          const AIEBaseInstrInfo &TII,
                          Register &MatchedInputVector);
void applyPadVector(MachineInstr &MI, MachineRegisterInfo &MRI,
                    MachineIRBuilder &B, Register MatchedInputVector,
                    GISelChangeObserver &Observer);
bool tryToCombineVectorShiftsByZero(MachineInstr &MI, MachineRegisterInfo &MRI,
                                    GISelChangeObserver &Observer);
bool tryToCombineVShiftsToShuffles(MachineInstr &MI, MachineRegisterInfo &MRI,
                                   MachineIRBuilder &B,
                                   const AIEBaseInstrInfo &TII,
                                   GISelChangeObserver &Observer);

bool matchExtractConcat(MachineInstr &MI, MachineRegisterInfo &MRI,
                        const AIEBaseInstrInfo &TII, Register &MatchInfo);
void applyExtractConcat(MachineInstr &MI, MachineRegisterInfo &MRI,
                        MachineIRBuilder &B, Register &MatchInfo,
                        GISelChangeObserver &Observer);

bool matchUnmergeConcat(MachineInstr &MI, MachineRegisterInfo &MRI,
                        const AIEBaseInstrInfo &TII,
                        std::pair<MachineInstr *, unsigned> &MatchInfo);
void applyUnmergeConcat(MachineInstr &MI, MachineRegisterInfo &MRI,
                        MachineIRBuilder &B,
                        std::pair<MachineInstr *, unsigned> &MatchInfo,
                        GISelChangeObserver &Observer);

bool matchCSEVectorOp(MachineInstr &MI, MachineRegisterInfo &MRI,
                      CombinerHelper &Helper, Register &MatchInfo);

bool matchUpdToConcat(MachineInstr &MI, MachineRegisterInfo &MRI,
                      const AIEBaseInstrInfo &TII,
                      std::map<unsigned, Register> &IndexRegMap);
void applyUpdToConcat(MachineInstr &MI, MachineRegisterInfo &MRI,
                      MachineIRBuilder &B,
                      std::map<unsigned, Register> &IndexRegMap,
                      GISelChangeObserver &Observer);

bool matchLoadStoreSplit(GLoadStore &MI, MachineRegisterInfo &MRI,
                         const AIEBaseInstrInfo &TII, unsigned &MaxMemSize);
void applyLoadStoreSplit(GLoadStore &MI, MachineRegisterInfo &MRI,
                         MachineIRBuilder &B, const unsigned MaxMemSize,
                         GISelChangeObserver &Observer);

bool matchOffsetLoadStorePtrAdd(MachineInstr &MI, MachineRegisterInfo &MRI,
                                const AIEBaseInstrInfo &TII,
                                std::pair<Register, int64_t> &RegOffset);

void applyOffsetLoadStorePtrAdd(MachineInstr &MI, MachineRegisterInfo &MRI,
                                MachineIRBuilder &B,
                                const std::pair<Register, int64_t> &RegOffset,
                                GISelChangeObserver &Observer);

bool matchOffsetLoadStoreSharePtrAdd(MachineInstr &MI, MachineRegisterInfo &MRI,
                                     CombinerHelper &Helper,
                                     const AIEBaseInstrInfo &TII,
                                     Register &PtrAddReg);

void applyOffsetLoadStoreSharePtrAdd(MachineInstr &MI, MachineRegisterInfo &MRI,
                                     MachineIRBuilder &B, Register &PtrAddReg,
                                     GISelChangeObserver &Observer);

bool matchShuffleToExtractSubvec(MachineInstr &MI, MachineRegisterInfo &MRI,
                                 const AIEBaseInstrInfo &TII,
                                 BuildFnTy &MatchInfo);

bool matchShuffleToConcatExtractedSubvectors(MachineInstr &MI,
                                             MachineRegisterInfo &MRI,
                                             const AIEBaseInstrInfo &TII,
                                             BuildFnTy &MatchInfo);

bool matchShuffleToCopy(MachineInstr &MI, MachineRegisterInfo &MRI,
                        BuildFnTy &MatchInfo);
bool matchShuffleBcstToCopy(MachineInstr &MI, MachineRegisterInfo &MRI,
                            const TargetInstrInfo &TII, BuildFnTy &MatchInfo);

bool matchMostlySequentialShuffleWithInsertions(MachineInstr &MI,
                                                MachineRegisterInfo &MRI,
                                                BuildFnTy &MatchInfo);

bool matchPairedExtracts(MachineInstr &MI, MachineRegisterInfo &MRI,
                         CombinerHelper &Helper, const TargetInstrInfo &TII,
                         GISelChangeObserver &Observer, BuildFnTy &MatchInfo);

bool matchShuffleToExtractInsertEltToBroadcast(MachineInstr &MI,
                                               MachineRegisterInfo &MRI,
                                               BuildFnTy &MatchInfo);

bool matchBroadcastToShl(MachineInstr &MI, MachineRegisterInfo &MRI,
                         const AIEBaseInstrInfo &TII, BuildFnTy &MatchInfo);

/// Match a vector multiplication by the splat of a constant other than zero.
bool matchSplatMulToAdd(MachineInstr &MI, MachineRegisterInfo &MRI,
                        const AIEBaseInstrInfo &TII, BuildFnTy &MatchInfo);

bool matchNarrowPhi(MachineInstr &Phi, MachineRegisterInfo &MRI,
                    CombinerHelper &Helper, GISelChangeObserver &Observer,
                    BuildFnTy &MatchInfo);

bool matchNarrowTruncConstant(MachineInstr &MI, MachineRegisterInfo &MRI,
                              GISelChangeObserver &Observer,
                              BuildFnTy &MatchInfo);

bool matchNarrowZext(MachineInstr &MI, MachineRegisterInfo &MRI,
                     GISelChangeObserver &Observer, BuildFnTy &MatchInfo);

bool matchWidenFMul(MachineInstr &MI, MachineRegisterInfo &MRI,
                    GISelChangeObserver &Observer, BuildFnTy &MatchInfo);

bool matchCombineExtAndTrunc(MachineInstr &MI, MachineRegisterInfo &MRI,
                             BuildFnTy &MatchInfo);

bool matchConstLoad(MachineInstr &MI, MachineRegisterInfo &MRI,
                    GISelChangeObserver &Observer, BuildFnTy &MatchInfo);

bool matchBitcastUnmerge(MachineInstr &Phi, MachineRegisterInfo &MRI,
                         const AIEBaseInstrInfo &TII,
                         GISelChangeObserver &Observer, BuildFnTy &MatchInfo);

bool matchPhiBitcast(MachineInstr &Phi, MachineRegisterInfo &MRI,
                     CombinerHelper &Helper, const AIEBaseInstrInfo &TII,
                     GISelChangeObserver &Observer, BuildFnTy &MatchInfo);

bool matchPhiOfUndef(MachineInstr &MI, MachineRegisterInfo &MRI,
                     GISelChangeObserver &Observer, BuildFnTy &MatchInfo);

bool matchPhiOfUnpads(GPhi &Phi, MachineRegisterInfo &MRI,
                      const AIEBaseInstrInfo &TII,
                      GISelChangeObserver &Observer, BuildFnTy &MatchInfo);

bool matchAlignMemset(MachineInstr &MI, MachineRegisterInfo &MRI,
                      const AIEBaseInstrInfo &TII,
                      GISelChangeObserver &Observer, BuildFnTy &MatchInfo);

bool matchPeelMemset(MachineInstr &MI, MachineRegisterInfo &MRI,
                     const AIEBaseInstrInfo &TII, GISelChangeObserver &Observer,
                     BuildFnTy &MatchInfo);

bool matchSequentialStores(GStore &MI, MachineRegisterInfo &MRI,
                           GISelChangeObserver &Observer, BuildFnTy &MatchInfo);

bool matchSplitConcatStore(MachineInstr &MI, MachineRegisterInfo &MRI,
                           const AIEBaseInstrInfo &TII, BuildFnTy &MatchInfo);

bool matchNarrowTruncLoad(MachineInstr &Phi, MachineRegisterInfo &MRI,
                          CombinerHelper &Helper, GISelChangeObserver &Observer,
                          BuildFnTy &MatchInfo);

bool matchLoadInttoptrFold(MachineInstr &MI, MachineRegisterInfo &MRI,
                           CombinerHelper &Helper,
                           GISelChangeObserver &Observer, BuildFnTy &MatchInfo);

bool matchExtractVecEltAssertBcst(MachineInstr &MI, MachineRegisterInfo &MRI,
                                  const AIEBaseInstrInfo &TII,
                                  GISelChangeObserver &Observer,
                                  BuildFnTy &MatchInfo);

bool matchExtractBroadcastToScalar(MachineInstr &MI, MachineRegisterInfo &MRI,
                                   const AIEBaseInstrInfo &TII,
                                   BuildFnTy &MatchInfo);

/// Check if a scalar register contains an MSB-only constant
/// (0x80 for s8, 0x8000 for s16, 0x80000000 for s32)
/// The element type is determined from the broadcast vector destination
/// register
bool matchMsbScalar(Register ScalarReg, Register BroadcastReg,
                    MachineRegisterInfo &MRI);

/// Match vector fneg(fabs x) and rewrite to or(x, splat(signmask)).
bool matchFnegFabsToOr(MachineInstr &MI, MachineRegisterInfo &MRI,
                       BuildFnTy &MatchInfo);

bool matchInsertExtractVectorEltToCopy(MachineInstr &MI,
                                       MachineRegisterInfo &MRI,
                                       const AIEBaseInstrInfo &TII,
                                       BuildFnTy &MatchInfo);

bool matchBroadcastExtractToCopy(MachineInstr &MI, MachineRegisterInfo &MRI,
                                 const AIEBaseInstrInfo &TII,
                                 BuildFnTy &MatchInfo);

bool matchVSelToUnmergeConcatOrCopy(MachineInstr &MI, MachineRegisterInfo &MRI,
                                    const AIEBaseInstrInfo &TII,
                                    BuildFnTy &MatchInfo);

bool matchCopyOfImplicitDef(MachineInstr &MI, MachineRegisterInfo &MRI);
void applyCopyOfImplicitDef(MachineInstr &MI, MachineRegisterInfo &MRI,
                            MachineIRBuilder &B, GISelChangeObserver &Observer);

/// Match a G_BUILD_VECTOR whose operands form a repeating sub-pattern of
/// length Period (e.g., [a, b, a, b, ...] for Period=2). The Period elements
/// are packed into a merged scalar and then broadcast via
/// G_AIE_BROADCAST_VECTOR to avoid full scalarization.
/// Only matches vectors >= 128 bits. Skips pure splats (Period=1).
bool matchAlternatingBuildVector(MachineInstr &MI, MachineRegisterInfo &MRI,
                                 const AIEBaseInstrInfo &TII,
                                 AIEAlternatingBuildVectorMatchData &MatchInfo);
void applyAlternatingBuildVector(MachineInstr &MI, MachineRegisterInfo &MRI,
                                 MachineIRBuilder &B,
                                 AIEAlternatingBuildVectorMatchData &MatchInfo,
                                 GISelChangeObserver &Observer);

/// Match and split a 512-bit SRS intrinsic that feeds stores through BITCAST
/// and UNMERGE. This enables later SRS+STORE fusion in instruction selection.
/// Pattern matched:
///   %srs:_(<64 x s8>) = G_INTRINSIC_W_SIDE_EFFECTS
///       intrinsic(@llvm.aie2ps.I512.v64.acc32.srs), %acc(<64 x s32>), %shift,
///       %sign
///   %bitcast:_(<16 x s32>) = G_BITCAST %srs
///   %lo:_(<8 x s32>), %hi:_(<8 x s32>) = G_UNMERGE_VALUES %bitcast
///   G_STORE %lo, %ptr1
///   G_STORE %hi, %ptr2
/// Transforms to:
///   %acc_lo:_(<32 x s32>), %acc_hi:_(<32 x s32>) = G_UNMERGE_VALUES %acc
///   %srs_lo:_(<32 x s8>) = G_INTRINSIC_W_SIDE_EFFECTS
///       intrinsic(@llvm.aie2ps.I256.v32.acc32.srs), %acc_lo, %shift, %sign
///   %srs_hi:_(<32 x s8>) = G_INTRINSIC_W_SIDE_EFFECTS
///       intrinsic(@llvm.aie2ps.I256.v32.acc32.srs), %acc_hi, %shift, %sign
///   %lo:_(<8 x s32>) = G_BITCAST %srs_lo
///   %hi:_(<8 x s32>) = G_BITCAST %srs_hi
///   G_STORE %lo, %ptr1
///   G_STORE %hi, %ptr2
bool matchSplitIntrinsicForStore(MachineInstr &MI, MachineRegisterInfo &MRI,
                                 const AIEBaseInstrInfo &TII,
                                 BuildFnTy &MatchInfo);

bool matchVShiftChainToCopy(MachineInstr &MI, MachineRegisterInfo &MRI,
                            const AIEBaseInstrInfo &TII, BuildFnTy &MatchInfo);

bool matchPadUnpadToCopy(MachineInstr &MI, MachineRegisterInfo &MRI,
                         const AIEBaseInstrInfo &TII, BuildFnTy &MatchInfo);

bool matchUnpadPadToCopy(MachineInstr &MI, MachineRegisterInfo &MRI,
                         const AIEBaseInstrInfo &TII, BuildFnTy &MatchInfo);

bool matchUnpadUnmerge(MachineInstr &MI, MachineRegisterInfo &MRI,
                       const AIEBaseInstrInfo &TII, CombinerHelper &Helper,
                       GISelChangeObserver &Observer, BuildFnTy &MatchInfo);

bool matchPadUnpadFusion(MachineInstr &MI, MachineRegisterInfo &MRI,
                         const AIEBaseInstrInfo &TII, BuildFnTy &MatchInfo);

bool matchPadPadFusion(MachineInstr &MI, MachineRegisterInfo &MRI,
                       const AIEBaseInstrInfo &TII, BuildFnTy &MatchInfo);

bool matchUnpadUnpadFusion(MachineInstr &MI, MachineRegisterInfo &MRI,
                           const AIEBaseInstrInfo &TII, BuildFnTy &MatchInfo);

bool matchConcatUnpadFusion(MachineInstr &MI, MachineRegisterInfo &MRI,
                            const AIEBaseInstrInfo &TII, BuildFnTy &MatchInfo);

bool matchFlattenNestedConcat(MachineInstr &MI, MachineRegisterInfo &MRI,
                              const AIEBaseInstrInfo &TII,
                              BuildFnTy &MatchInfo);

/// Match redundant exact widen/narrow conversion pairs and eliminate them.
/// Controlled by -aie-combine-redundant-widen-narrow-conversions flag.
bool matchRedundantWidenNarrowConversion(MachineInstr &MI,
                                         MachineRegisterInfo &MRI,
                                         const AIEBaseInstrInfo &TII,
                                         BuildFnTy &MatchInfo);

/// Match a pattern of chained G_PTR_ADD operations where both offsets
/// come from non-constant sources, like G_TRUNC/G_ZEXTLOAD of s32 values. The
/// pattern:
///   %195:modregbank(s20) = G_TRUNC %1021(s32)
///   %201:modregbank(s20) = G_TRUNC %164(s32)
///   %337:ptrregbank(p0) = G_PTR_ADD %335, %195(s20)
///   %339:ptrregbank(p0) = G_PTR_ADD %337, %201(s20)
/// Can be optimized to:
///   %combined:_(s32) = G_ADD %1021(s32), %164(s32)
///   %offset:modregbank(s20) = G_TRUNC %combined(s32)
///   %339:ptrregbank(p0) = G_PTR_ADD %335, %offset(s20)
/// Requires one s32 source to dominate the other for safe insertion.
bool matchChainedPtrAddWithNonConstOffsets(MachineInstr &MI,
                                           MachineRegisterInfo &MRI,
                                           CombinerHelper &Helper,
                                           BuildFnTy &MatchInfo);

/// Match a pattern of G_AIE_POSTINC_LOAD/STORE followed by G_PTR_ADD where both
/// offsets come from G_TRUNC of s32 values. The pattern:
///   %offset1:_(s20) = G_TRUNC %src1(s32)
///   %offset2:_(s20) = G_TRUNC %src2(s32)
///   %data:_(<32 x s16>), %ptr1:_(p0) = G_AIE_POSTINC_LOAD %base, %offset1(s20)
///   %ptr2:_(p0) = G_PTR_ADD %ptr1, %offset2(s20)
/// Can be optimized to:
///   %combined:_(s32) = G_ADD %src1(s32), %src2(s32)
///   %offset:_(s20) = G_TRUNC %combined(s32)
///   %data:_(<32 x s16>), %ptr2:_(p0) = G_AIE_POSTINC_LOAD %base, %offset(s20)
/// Requires the POSTINC's pointer output to have only one use (the
/// PTR_ADD) and one s32 source to dominate the other for safe insertion.
bool matchPostIncLoadStorePtrAddWithTrunc(MachineInstr &MI,
                                          MachineRegisterInfo &MRI,
                                          CombinerHelper &Helper,
                                          const AIEBaseInstrInfo &TII,
                                          GISelChangeObserver &Observer,
                                          BuildFnTy &MatchInfo);

struct PairedConcatMatrixInsertMatchData {
  MachineInstr *LoInsert = nullptr;
  MachineInstr *ExtractMI = nullptr;
  Register OrigMatReg;
  Register ValLo;
  Register ValHi;
  Register LoValReg;
  Register IdxIn;
  bool IsPostInc = false;
};

bool matchExtractAfterInsert(MachineInstr &MI, MachineRegisterInfo &MRI,
                             CombinerHelper &Helper, const TargetInstrInfo &TII,
                             Register &MatchInfo);
void applyExtractAfterInsert(MachineInstr &MI, MachineRegisterInfo &MRI,
                             CombinerHelper &Helper, MachineIRBuilder &B,
                             GISelChangeObserver &Observer,
                             Register &MatchInfo);

bool matchPairedConcatMatrixInsert(
    MachineInstr &MI, MachineRegisterInfo &MRI, const TargetInstrInfo &TII,
    PairedConcatMatrixInsertMatchData &MatchInfo);
void applyPairedConcatMatrixInsert(
    MachineInstr &MI, MachineRegisterInfo &MRI, CombinerHelper &Helper,
    MachineIRBuilder &B, GISelChangeObserver &Observer,
    PairedConcatMatrixInsertMatchData &MatchInfo);

bool matchNarrowMatrixExtract(MachineInstr &MI, MachineRegisterInfo &MRI,
                              CombinerHelper &Helper,
                              const TargetInstrInfo &TII,
                              MachineInstr *&MatchInfo);
void applyNarrowMatrixExtract(MachineInstr &MI, MachineRegisterInfo &MRI,
                              CombinerHelper &Helper, MachineIRBuilder &B,
                              GISelChangeObserver &Observer,
                              MachineInstr *&MatchInfo);

/// Extract-rooted variant of the narrow-matrix-extract combine. Matches a wide
/// G_AIE_EXTRACT_MATRIX_INDEXED/AUTOINC on an ACC65536 matrix whose 2048-bit
/// result is consumed (optionally through a single G_BITCAST) only by two or
/// more G_UNMERGE_VALUES into 1024-bit halves, and rewrites it to split the
/// matrix once and extract each ACC32768 half directly. Unlike the
/// G_UNMERGE-rooted matchNarrowMatrixExtract, this handles a post-inc extract
/// feeding multiple unmerges (the post-incremented index is materialized once
/// as idx + 1). The single-consumer case is left to the unmerge-rooted variant,
/// which preserves the autoinc.
bool matchNarrowMatrixExtractSrc(MachineInstr &MI, MachineRegisterInfo &MRI,
                                 const TargetInstrInfo &TII);
void applyNarrowMatrixExtractSrc(MachineInstr &MI, MachineRegisterInfo &MRI,
                                 MachineIRBuilder &B,
                                 GISelChangeObserver &Observer);

/// AIE-specific reassociation of G_PTR_ADD chains with constant offsets.
/// Unlike the upstream reassoc_ptradd, this variant only triggers when the
/// intermediate pointer (LHS of the root PTR_ADD) has exactly one use.
/// This prevents breaking addressing mode opportunities for loops where the
/// intermediate pointer feeds both memory operations and subsequent PTR_ADDs.
bool matchAIEReassocPtrAdd(MachineInstr &MI, MachineRegisterInfo &MRI,
                           CombinerHelper &Helper, BuildFnTy &MatchInfo);

/// A pointer of the form Base & ~(MaskAlign - 1).
class MaskedPointer {
public:
  Register Base;
  Align MaskAlign;
};

/// Match \p MI as Q = P & ~(M - 1), either as G_PTRMASK or as the integer
/// idiom G_INTTOPTR (G_AND (G_PTRTOINT P), C) that legalization produces,
/// possibly with copies, extensions and truncations that keep the pointer-width
/// low bits intact. \p MI must be a G_PTRMASK or G_INTTOPTR.
std::optional<MaskedPointer> matchMaskedPointer(const MachineInstr &MI,
                                                const MachineRegisterInfo &MRI);

/// Match the definition of \p PtrReg as Q = P & ~(M - 1). Unlike the overload
/// above, this accepts any register: it returns std::nullopt if \p PtrReg has
/// no definition or its definition is neither a G_PTRMASK nor a G_INTTOPTR.
std::optional<MaskedPointer> matchMaskedPointer(Register PtrReg,
                                                const MachineRegisterInfo &MRI);

/// \return the number of bytes that the memory access of \p MemI touches, if
/// it has a single memory operand of known, non-scalable size.
std::optional<unsigned> getMemAccessBytes(const MachineInstr &MemI);

/// Match \p PtrReg as Q = P & ~(M - 1) where an access of \p NumAccessBytes
/// bytes by the instruction \p Opcode ignores the address bits that the mask
/// clears, so that accessing through P is equivalent to accessing through Q.
std::optional<MaskedPointer>
matchAbsorbableMaskedPointer(Register PtrReg, const MachineRegisterInfo &MRI,
                             const AIEBaseInstrInfo &TII, unsigned Opcode,
                             unsigned NumAccessBytes);

/// \return whether no transitive user of \p Root, looking through PHIs,
/// pointer arithmetic, integer casts and masks, depends on the \p MaskAlign
/// low bits of \p Root.
bool allUsersIgnoreLowBits(Register Root, Align MaskAlign,
                           const MachineRegisterInfo &MRI,
                           const AIEBaseInstrInfo &TII);

/// Match a pointer mask Q = P & ~(M - 1) that every transitive user ignores,
/// where P = G_PTR_ADD B, C is computed in another block, C is a multiple of M
/// and B is used in the block of the mask. \p MatchInfo builds Q = B + C.
bool matchRerootAbsorbedPtrMask(MachineInstr &MI, MachineRegisterInfo &MRI,
                                const AIEBaseInstrInfo &TII,
                                BuildFnTy &MatchInfo);

/// Match a pointer mask Q = P & ~(M - 1), as G_PTRMASK or as its legalized
/// G_INTTOPTR form, such that every transitive user of Q ignores the low
/// log2(M) bits. Q can then be replaced by P. \p MatchInfo is set to P.
bool matchAbsorbPtrMask(MachineInstr &MI, MachineRegisterInfo &MRI,
                        const AIEBaseInstrInfo &TII, Register &MatchInfo);

/// Match Q = G_PTR_ADD (P & ~(M - 1)), C where C is a multiple of M and every
/// user of Q ignores the low bits of its address. Then Q can be computed from
/// the unmasked pointer as G_PTR_ADD P, C, which exposes the pointer chain to
/// the post-increment and offset combines. \p MatchInfo always builds a new
/// G_PTR_ADD P, C.
bool matchPtrAddOfAbsorbedMask(MachineInstr &MI, MachineRegisterInfo &MRI,
                               CombinerHelper &Helper,
                               const AIEBaseInstrInfo &TII,
                               BuildFnTy &MatchInfo);

} // namespace llvm

#endif
