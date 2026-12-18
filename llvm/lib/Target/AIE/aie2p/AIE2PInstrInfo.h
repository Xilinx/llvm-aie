//===-- AIE2PInstrInfo.h - AIE2p Instruction Information *- C++ -------*-===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2024-2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//
//
// This file contains the AIE2p implementation of the TargetInstrInfo
// class.
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIB_TARGET_AIE2P_AIE2PINSTRINFO_H
#define LLVM_LIB_TARGET_AIE2P_AIE2PINSTRINFO_H

#include "AIE2PRegisterInfo.h"
#include "AIEBaseInstrInfo.h"
#include "llvm/CodeGen/TargetInstrInfo.h"

#define GET_INSTRINFO_HEADER
#include "AIE2PGenInstrInfo.inc"

namespace llvm {

class AIE2PInstrInfo : public AIE2PGenInstrInfo {
  const AIE2PRegisterInfo RegInfo;

public:
  explicit AIE2PInstrInfo(const TargetSubtargetInfo &STI);

  const AIE2PRegisterInfo &getRegisterInfo() const { return RegInfo; }

  unsigned getReturnOpcode() const override;
  unsigned getCallOpcode(const MachineFunction &CallerF, bool IsIndirect,
                         bool IsTailCall) const override;
  unsigned getNopOpcode() const override;
  unsigned getMvSclOpcode() const override;
  unsigned getAddrIntrinsic2D() const override;
  unsigned getAddrIntrinsic3D() const override;
  unsigned getIdOnlyLockIntrinsic(unsigned PtrIntrinsicID) const override;
  unsigned getPtrAdd2DOpcode() const override;
  unsigned getPtrAdd3DOpcode() const override;
  unsigned getMvSclMultiSlotPseudoOpcode() const override;
  std::optional<int64_t> getMoveImmOperand(unsigned Opcode,
                                           int64_t Imm) const override;
  bool isSetCtrlReg(const MachineInstr &MI) const override;
  bool isGetCtrlReg(const MachineInstr &MI) const override;
  bool accessesStatusReg(const MachineInstr &MI) const override;
  unsigned getAddSclOpcode() const override;
  unsigned getOppositeBranchOpcode(unsigned Opc) const override;
  unsigned getJumpOpcode() const override;
  unsigned getPseudoMoveOpcode() const override;
  std::optional<unsigned> getConstantMovOpcode(MachineRegisterInfo &MRI,
                                               unsigned int Reg,
                                               APInt &Val) const override;
  unsigned getMoveToMSOpcode(MachineInstr &I,
                             unsigned ConstTLastVal) const override;
  Register getSSStatusReg() const override;
  Register getMSStatusReg() const override;
  Register getPackSignCReg() const override;
  Register getUnpackSignCReg() const override;
  unsigned getCycleSeparatorOpcode() const override;
  unsigned getGenericAddVectorEltOpcode() const override;
  unsigned getGenericInsertVectorEltOpcode() const override;
  unsigned getGenericExtractVectorEltOpcode(bool SignExt) const override;
  unsigned getGenericPadVectorOpcode() const override;
  unsigned getGenericUnpadVectorOpcode() const override;
  unsigned getGenericBroadcastVectorOpcode() const override;
  unsigned getGenericPostIncLoadOpcode() const override;
  unsigned getGenericPostIncStoreOpcode() const override;
  unsigned getGenericVSelOpcode() const override;
  unsigned getGenericVShiftOpcode() const override;
  unsigned getGenericShuffleVectorOpcode() const override;
  unsigned getShuffleModeInterleave128() const override;
  bool isVShuffle(unsigned Opcode) const override;
  unsigned getGenericExtractSubvectorOpcode() const override;
  unsigned getGenericIntegerComparisonOpcode() const override;
  bool isLock(unsigned Opc) const override;
  std::optional<unsigned> getDoneLatency(unsigned) const override;
  bool isDelayedSchedBarrier(const MachineInstr &MI) const override;
  bool isSchedBarrier(const MachineInstr &MI) const override;

  unsigned getScalarRegSize() const override;
  unsigned getBasicVecRegSize() const override;

  unsigned getBasicVectorBitSize() const override;
  unsigned getMaxVectorBitSize() const override;
  unsigned getMaxSupportedLdStIncSize() const override;
  unsigned getMaxLoadStoreSize() const override;

  virtual unsigned
  getNumReservedDelaySlots(const MachineInstr &MI) const override;

  unsigned getMachineBlockAlignmentBytes() const override { return 16; }

  bool isJNZ(unsigned Opc) const override;
  bool isJZ(unsigned Opc) const override;
  bool isCall(unsigned Opc) const override;
  bool jumpsToUnknown(unsigned Opcode) const override;
  bool isIConst(unsigned Opc) const override;
  bool isBooleanNoOp(unsigned Opc) const override;
  bool isBooleanNot(unsigned Opc) const override;
  bool isConstStep(const MachineInstr &MI, int64_t &Step) const override;
  bool isGenericOffsetMemOpcode(unsigned Opcode) const override;
  bool isGenericPostIncMemOpcode(unsigned Opcode) const override;
  bool isGenericMemOpcode(unsigned Opcode) const override;
  bool isFifoStoreConvOpcode(unsigned Opcode) const override;

  int isRoundRobinSlotCandidate(MachineInstr &MI) const override;

  bool verifyGenericInstruction(const MachineInstr &MI,
                                StringRef &ErrInfo) const override;
  bool verifyMemOperand(const MachineInstr &MI,
                        StringRef &ErrInfo) const override;

  unsigned getOffsetMemOpcode(unsigned BaseMemOpcode) const override;
  std::optional<unsigned>
  getCombinedPostIncOpcode(MachineInstr &BaseMemI, MachineInstr &PtrAddI,
                           TypeSize Size) const override;
  std::optional<unsigned>
  getStoreFlushConvOpcode(unsigned StoreFlushOpcode) const override;
  unsigned getOpCode(MachineInstr &MI) const override;
  Register getVaddSignControlRegister() const override;
  Register getUPSModeControlRegister() const override;
  Register getUPSSignControlRegister() const override;

  virtual std::optional<ZOLSupport> getZOLSupport() const override;
  virtual std::optional<JNZDSupport> getJNZDSupport() const override;
  std::optional<unsigned> getLoopVersionThresholdOpcode() const override;
  virtual std::optional<IfConvSupport> getIfConvSupport() const override;

  bool isOffsetInImmediateRange(unsigned Opcode, unsigned LoadStoreSize,
                                std::optional<APInt> Immediate) const override;

  std::optional<int> getFirstMemoryCycle(unsigned SchedClass) const override;

  std::optional<int> getLastMemoryCycle(unsigned SchedClass) const override;

  int getMinFirstMemoryCycle() const override;
  int getMaxFirstMemoryCycle() const override;
  int getMinLastMemoryCycle() const override;
  int getMaxLastMemoryCycle() const override;

  SmallVector<int, 2> getMemoryCycles(unsigned SchedClass) const override;

  VarItinInterface getVarItinInterface() const override;

  SmallVector<TiedRegOperands, 4>
  getTiedRegInfo(unsigned Opcode) const override;

  std::optional<unsigned>
  getOpcodeWithAtomicOperands(unsigned Opcode) const override;

  TiedRegOperands getTiedRegInfoForSplitting(unsigned Opcode) const override;

  std::optional<unsigned>
  getOpcodeWithTupleOperands(unsigned Opcode) const override;

  std::optional<PseudoBranchExpandInfo>
  getPseudoBranchExpandInfo(const MachineInstr &MI) const override;

  /// Allocate and return a hazard recognizer to use for this target when
  /// scheduling the machine instructions after register allocation.
  ScheduleHazardRecognizer *
  CreateTargetPostRAHazardRecognizer(const InstrItineraryData *II,
                                     const ScheduleDAG *DAG) const override;
  ScheduleHazardRecognizer *
  CreateTargetMIHazardRecognizer(const InstrItineraryData *II,
                                 const ScheduleDAGMI *DAG) const override;

protected:
  const CopyTableView &getCopyTable() const override;

public:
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

  bool expandPostRAPseudo(MachineInstr &MI) const override;

  /// Concrete opcode a 512-bit composed spill pseudo takes, selected from the
  /// register class of its data operand \p Reg. expandPostRAPseudo retags the
  /// pseudo with it, and eliminateFrameIndex needs the same answer earlier --
  /// see getSpillImmOffsetStep in AIE2PRegisterInfo.cpp.
  unsigned getComposed512SpillOpcode(unsigned PseudoOpc, Register Reg) const;

  // Implement MIR serialization of target flags
  std::pair<unsigned, unsigned>
  decomposeMachineOperandsTargetFlags(unsigned TF) const override;

  ArrayRef<std::pair<unsigned, const char *>>
  getSerializableDirectMachineOperandTargetFlags() const override;

  bool canHoistCheapInst(const MachineInstr &MI) const override;

  std::optional<const AbstractOp>
  parseAbstractOp(const MachineInstr &MI) const override;

  // Public because eliminateFrameIndex uses it as the out-of-range fallback.
  AIERegOffsetSpillInstrInfo
  getRegOffsetSpillInstrInfoFromImmOffset(const unsigned Opcode) const override;

protected:
  SmallVector<AIEPseudoExpandInfo, 4>
  getSpillPseudoExpandInfo(const TargetRegisterInfo &TRI,
                           MachineInstr &MI) const override;
  SmallVector<AIEPseudoExpandInfo, 4>
  getSpillPseudoExpandInfoByOpcode(unsigned Opcode) const override;
};
} // namespace llvm
#endif
