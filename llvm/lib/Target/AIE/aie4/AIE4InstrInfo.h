//===----- AIE4InstrInfo.h -AIE4 Instruction Information *- C++ -----*-===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2025-2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//
//
// This file contains the AIE4 implementation of the TargetInstrInfo
// class.
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIB_TARGET_AIE4_AIE4INSTRINFO_H
#define LLVM_LIB_TARGET_AIE4_AIE4INSTRINFO_H

#include "AIE4RegisterInfo.h"
#include "AIEBaseInstrInfo.h"
#include "llvm/CodeGen/TargetInstrInfo.h"

#define GET_INSTRINFO_HEADER
#include "AIE4GenInstrInfo.inc"

namespace llvm {

/// Operand indices of the index-register operands (uses and defs) of an AIE4
/// generic instruction. Defined next to the register bank mapping.
SmallVector<unsigned, 4> getAIE4IdxOperandIndices(const MachineInstr &MI);

class AIE4InstrInfo : public AIE4GenInstrInfo {
  const AIE4RegisterInfo RegInfo;

public:
  explicit AIE4InstrInfo(const TargetSubtargetInfo &STI);

  const AIE4RegisterInfo &getRegisterInfo() const { return RegInfo; }

  unsigned getReturnOpcode() const override;
  unsigned getMvSclMultiSlotPseudoOpcode() const override;
  bool isSetCtrlReg(const MachineInstr &MI) const override;
  bool isGetCtrlReg(const MachineInstr &MI) const override;
  bool accessesStatusReg(const MachineInstr &MI) const override;
  unsigned getSetStatusRegisterOpcode() const override;
  SmallVector<unsigned, 2>
  getMovesImmToCtrlReg(MCRegister CtrlReg) const override;
  std::optional<int64_t> getMoveImmOperand(unsigned Opcode,
                                           int64_t Imm) const override;
  unsigned getAddrIntrinsic2D() const override;
  unsigned getAddrIntrinsic3D() const override;
  unsigned getIdOnlyLockIntrinsic(unsigned PtrIntrinsicID) const override;
  unsigned getPtrAdd2DOpcode() const override;
  unsigned getPtrAdd3DOpcode() const override;
  unsigned getOppositeBranchOpcode(unsigned Opc) const override;
  unsigned getJumpOpcode() const override;
  unsigned getExtractCallingConvArgOpcode() const override;

  std::optional<int> getFirstMemoryCycle(unsigned SchedClass) const override;

  std::optional<int> getLastMemoryCycle(unsigned SchedClass) const override;

  /// Return cycles for core to stall after lock instruction.
  virtual int getCoreStallCycleAfterLock() const override;

  bool isAcquire(unsigned Opc) const override;
  bool isRelease(unsigned Opc) const override;
  int getCoreResumeCycleAfterAcquireStore() const override;
  int getCoreResumeCycleAfterAcquireLoad() const override;
  int getCoreResumeCycleAfterReleaseStore() const override;
  int getCoreResumeCycleAfterReleaseLoad() const override;
  std::optional<int>
  getLastMemoryCycleForLockOrdering(unsigned SchedClass,
                                    bool IsLoadOnly) const override;

  std::optional<int>
  getLoadReleaseLockOrderingDelay(unsigned SchedClass) const override;

  std::optional<int>
  getFirstMemoryCycleForLockOrdering(unsigned SchedClass) const override;

  bool isTMAccessSchedClass(unsigned SchedClass) const override;

  int getMinFirstMemoryCycle() const override;
  int getMaxFirstMemoryCycle() const override;
  int getMinLastMemoryCycle() const override;
  int getMaxLastMemoryCycle() const override;

  SmallVector<int, 2> getMemoryCycles(unsigned SchedClass) const override;

  VarItinInterface getVarItinInterface() const override;

  /// Handles the ACC32768/ACC65536 bank copies, which are expanded through the
  /// per-bank register aliases and therefore cannot be described in the
  /// generated copy table; everything else goes to AIEBaseInstrInfo.
  void copyPhysReg(MachineBasicBlock &MBB, MachineBasicBlock::iterator MBBI,
                   const DebugLoc &DL, Register DstReg, Register SrcReg,
                   bool KillSrc, bool RenamableDest = false,
                   bool RenamableSrc = false) const override;

protected:
  const CopyTableView &getCopyTable() const override;

public:
  Register isLoadFromStackSlot(const MachineInstr &MI,
                               int &FrameIndex) const override;
  Register isStoreToStackSlot(const MachineInstr &MI,
                              int &FrameIndex) const override;

  void storeRegToStackSlot(MachineBasicBlock &MBB,
                           MachineBasicBlock::iterator MBBI, Register SrcReg,
                           bool IsKill, int FrameIndex,
                           const TargetRegisterClass *RC, Register VReg,
                           MachineInstr::MIFlag Flags) const override;

  void loadRegFromStackSlot(MachineBasicBlock &MBB,
                            MachineBasicBlock::iterator MBBI, Register DstReg,
                            int FrameIndex, const TargetRegisterClass *RC,
                            Register VReg, unsigned SubReg,
                            MachineInstr::MIFlag Flags) const override;
  unsigned getOffsetMemOpcode(unsigned BaseMemOpcode) const override;
  unsigned getAddSclOpcode() const override;
  unsigned getMvSclOpcode() const override;
  unsigned getPseudoMoveOpcode() const override;
  std::optional<unsigned> getConstantMovOpcode(MachineRegisterInfo &MRI,
                                               unsigned int Reg,
                                               APInt &Val) const override;
  std::optional<unsigned>
  getCombinedPostIncOpcode(MachineInstr &BaseMemI, MachineInstr &PtrAddI,
                           TypeSize Size) const override;
  bool isIConst(unsigned Opc) const override;
  bool isBooleanNoOp(unsigned Opc) const override;
  bool isBooleanNot(unsigned Opc) const override;
  bool isConstStep(const MachineInstr &MI, int64_t &Step) const override;
  bool isOffsetInImmediateRange(unsigned Opcode, unsigned LoadStoreSize,
                                std::optional<APInt> Immediate) const override;
  std::optional<PseudoBranchExpandInfo>
  getPseudoBranchExpandInfo(const MachineInstr &MI) const override;
  bool useJNZDPCRelTarget(const MachineFunction &MF) const override;
  unsigned getOpCode(MachineInstr &MI) const override;
  Register getVaddSignControlRegister() const override;
  unsigned getCallOpcode(const MachineFunction &CallerF, bool IsIndirect,
                         bool IsTailCall) const override;
  Register getUPSModeControlRegister() const override;
  Register getUPSSignControlRegister() const override;

  ArrayRef<MCPhysReg> getIndexRegisters() const override;
  ArrayRef<MCPhysReg> getAccumulatorMatrixRegisters() const override;
  SmallVector<AIE::IndexRegEffect, 2>
  classifyIndexRegEffects(const MachineInstr &MI) const override;

  SmallVector<AutoIncIdxOperandIndices, 2>
  getAutoIncIdxPrePostPairs(const MachineInstr &MI) const override;

  SmallVector<IndexedAutoIncChannel, 2>
  getIndexedAutoIncChannels(const MachineInstr &MI) const override;

  SmallVector<unsigned, 4>
  getIndexOperandIndices(const MachineInstr &MI) const override;

  std::optional<ZOLSupport> getZOLSupport() const override;
  std::optional<JNZDSupport> getJNZDSupport() const override;
  std::optional<unsigned> getLoopVersionThresholdOpcode() const override;
  std::optional<IfConvSupport> getIfConvSupport() const override;

  unsigned getBasicVectorBitSize() const override;
  unsigned getMaxSupportedLdStIncSize() const override;
  unsigned getMaxLoadStoreSize() const override;
  unsigned getScalarRegSize() const override;
  unsigned getBasicVecRegSize() const override;
  std::pair<unsigned, unsigned>
  decomposeMachineOperandsTargetFlags(unsigned TF) const override;
  ArrayRef<std::pair<unsigned, const char *>>
  getSerializableDirectMachineOperandTargetFlags() const override;
  unsigned getGenericAddVectorEltOpcode() const override;
  unsigned getGenericInsertVectorEltOpcode() const override;
  unsigned getGenericExtractVectorEltOpcode(bool SignExt) const override;
  unsigned getGenericPadVectorOpcode() const override;
  unsigned getGenericUnpadVectorOpcode() const override;
  unsigned getGenericBroadcastVectorOpcode() const override;
  unsigned getGenericVSelOpcode() const override;
  unsigned getGenericVSelMinMaxReduceOpcode(bool IsMax,
                                            bool IsInt) const override;
  unsigned getGenericVShiftOpcode() const override;
  unsigned getGenericShuffleVectorOpcode() const override;
  unsigned getShuffleModeInterleave128() const override;
  bool isVShuffle(unsigned Opcode) const override;
  unsigned getGenericExtractSubvectorOpcode() const override;
  unsigned getGenericIntegerComparisonOpcode() const override;
  unsigned getGenericPostIncLoadOpcode() const override;
  unsigned getGenericPostIncMatrixInsertOpcode() const override;
  unsigned getGenericPostIncMatrixExtractOpcode() const override;
  unsigned getGenericIndexedMatrixInsertOpcode() const override;
  unsigned getGenericIndexedMatrixExtractOpcode() const override;
  unsigned
  getGenericIndexedMatrixLoadStoreOpcode(unsigned Opc,
                                         bool IsPostInc) const override;
  unsigned getGenericIndexAddOpcode() const override;
  unsigned getGenericIndexedStagingInsertOpcode() const override;
  unsigned getGenericPostIncStagingInsertOpcode() const override;
  unsigned getGenericIndexedStagingLoadOpcode(unsigned Opc,
                                              bool IsPostInc) const override;
  std::optional<unsigned>
  getUpdateValueOperandIdx(unsigned Opcode) const override;
  unsigned
  getGenericIndexedMatrixDstSrcOpcode(bool HasSideEffects) const override;
  unsigned
  getGenericPostIncMatrixDstSrcOpcode(bool HasSideEffects) const override;
  std::optional<unsigned>
  getGenericMXStagingFifoLoadOpcode(unsigned NumDims, bool IsStreaming,
                                    bool IsAutoInc) const override;
  std::optional<unsigned>
  getGenericStagingStreamLoadOpcode(bool IsAutoInc) const override;
  bool isPostincIndexedLoadStoreOpcode(unsigned Opcode) const override;
  virtual bool isNonIndexedModeLoadOpcode(unsigned Opcode) const override;
  unsigned getMoveToMSOpcode(MachineInstr &I,
                             unsigned ConstTLastVal) const override;

  Register getPackSignCReg() const override;
  Register getUnpackSignCReg() const override;

  unsigned getMaxVectorBitSize() const override;

  bool verifyGenericInstruction(const MachineInstr &MI,
                                StringRef &ErrInfo) const override;
  bool expandPostRAPseudo(MachineInstr &MI) const override;

  SmallVector<TiedRegOperands, 4>
  getTiedRegInfo(unsigned Opcode) const override;
  TiedRegOperands getTiedRegInfoForSplitting(unsigned Opcode) const override;

  std::optional<unsigned>
  getOpcodeWithAtomicOperands(unsigned Opcode) const override;

  std::optional<unsigned>
  getOpcodeWithTupleOperands(unsigned Opcode) const override;

  void expandAccMatrixSpillPseudo(MachineInstr &MI,
                                  const TargetRegisterInfo &TRI) const;

  ScheduleHazardRecognizer *
  CreateTargetPostRAHazardRecognizer(const InstrItineraryData *II,
                                     const ScheduleDAG *DAG) const override;
  bool supportsNative1024Broadcast() const override;
  unsigned getEarliestAccessStage(MCRegister Reg) const override;
  std::optional<const AbstractOp>
  parseAbstractOp(const MachineInstr &MI) const override;

protected:
  SmallVector<AIEPseudoExpandInfo, 4>
  getSpillPseudoExpandInfo(const TargetRegisterInfo &TRI,
                           MachineInstr &MI) const override;
  SmallVector<AIEPseudoExpandInfo, 4>
  getSpillPseudoExpandInfoByOpcode(unsigned Opcode) const override;
  AIERegOffsetSpillInstrInfo
  getRegOffsetSpillInstrInfoFromImmOffset(const unsigned Opcode) const override;

  unsigned getMachineBlockAlignmentBytes() const override { return 32; }
  unsigned getCycleSeparatorOpcode() const override;
  bool isJNZ(unsigned Opc) const override;
  bool isJZ(unsigned Opc) const override;
  bool isCall(unsigned Opc) const override;
  bool jumpsToUnknown(unsigned Opcode) const override;
  // Lock instruction identification (required for LockDelays mutation)
  bool isLock(unsigned Opc) const override;
  std::optional<unsigned> getDoneLatency(unsigned Opc) const override;
  virtual unsigned
  getNumReservedDelaySlots(const MachineInstr &MI) const override;
  ScheduleHazardRecognizer *
  CreateTargetMIHazardRecognizer(const InstrItineraryData *II,
                                 const ScheduleDAGMI *DAG) const override;
  bool isDelayedSchedBarrier(const MachineInstr &MI) const override;
  bool isSchedBarrier(const MachineInstr &MI) const override;
  bool canHoistCheapInst(const MachineInstr &MI) const override;
  unsigned getNopOpcode() const override;
  bool isGenericOffsetMemOpcode(unsigned Opcode) const override;
  bool isGenericPostIncMemOpcode(unsigned Opcode) const override;
  bool isGenericMemOpcode(unsigned Opcode) const override;
  std::optional<IndexedMemAddrOperands>
  getIndexedMemAddrOperands(const MachineInstr &MI) const override;
};
} // namespace llvm
#endif
