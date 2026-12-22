//===-- AIEBaseSubtarget.h - Define Subtarget for AIEx ----------*- C++ -*-===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2023-2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//
//
// This file declares the AIEx specific subclass of TargetSubtargetInfo.
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIB_TARGET_AIE_AIEBASESUBTARGET_H
#define LLVM_LIB_TARGET_AIE_AIEBASESUBTARGET_H

#include "AIEBaseAddrSpaceInfo.h"
#include "AIEBaseInstrInfo.h"
#include "Utils/AIEBaseInfo.h"
#include "llvm/CodeGen/MachineScheduler.h"
#include "llvm/CodeGen/ScheduleDAGMutation.h"
#include "llvm/CodeGen/TargetSubtargetInfo.h"
#include "llvm/CodeGenTypes/MachineValueType.h"
#include "llvm/IR/Intrinsics.h"
#include "llvm/MC/MCInstrItineraries.h"

namespace llvm {

class CallBase;
namespace AIE {
class InterBlockScheduling;
} // namespace AIE
class TargetRegisterInfo;
class TargetFrameLowering;
class TargetInstrInfo;
struct AIEBaseInstrInfo;
class InstrItineraryData;
class ScheduleDAGMutation;
class SUnit;
class SDep;

class AIEBaseSubtarget : public TargetSubtargetInfo {
  AIEABI::ABI TargetABI = AIEABI::ABI_VITIS;

public:
  using TargetSubtargetInfo::TargetSubtargetInfo;

  static const AIEBaseSubtarget &get(const MachineFunction &MF);
  const AIEBaseInstrInfo *getInstrInfo() const override = 0;
  virtual const AIEBaseAddrSpaceInfo &getAddrSpaceInfo() const = 0;
  AIEABI::ABI getTargetABI() const { return TargetABI; }
  bool isAIE1() const { return getTargetTriple().isAIE1(); }
  bool isAIE2() const { return getTargetTriple().isAIE2(); }
  bool isAIE2P() const { return getTargetTriple().isAIE2P(); }
  bool isAIE2PS() const { return getTargetTriple().isAIE2PS(); }
  bool isAIE4() const { return getTargetTriple().isAIE4(); }

  void getSMSMutations(std::vector<std::unique_ptr<ScheduleDAGMutation>>
                           &Mutations) const override {
    Mutations = AIEBaseSubtarget::getSMSMutationsImpl(getTargetTriple());
  }
  /// Hook for the generic post-RA list scheduler. The AIE post-RA machine
  /// scheduler gets its mutations from getPostRAMutationsImpl instead, since
  /// those need the inter-block state.
  void getPostRAMutations(std::vector<std::unique_ptr<ScheduleDAGMutation>>
                              &Mutations) const override {
    Mutations = AIEBaseSubtarget::getListSchedMutationsImpl(getTargetTriple());
  }

  void overrideSchedPolicy(MachineSchedPolicy &Policy,
                           const SchedRegion &Region) const override;

  /// DAG mutations for the post-RA list scheduler (AIE1 only). It has no
  /// inter-block state.
  static std::vector<std::unique_ptr<ScheduleDAGMutation>>
  getListSchedMutationsImpl(const Triple &TT);

  /// Required DAG mutations during Post-RA scheduling. \p IB is the inter-block
  /// state of the function being scheduled.
  static std::vector<std::unique_ptr<ScheduleDAGMutation>>
  getPostRAMutationsImpl(const Triple &TT, AAResults *AA,
                         AIE::InterBlockScheduling &IB);

  /// DAG mutations for pre-built pipeliner graphs. \p IB is the inter-block
  /// state of the function being scheduled.
  static std::vector<std::unique_ptr<ScheduleDAGMutation>>
  getPostPipelinerDAGMutationsImpl(const Triple &TT, AAResults *AA,
                                   const AIE::InterBlockScheduling &IB);

  /// Required DAG mutations for InterBlock dependence analysis. These graphs
  /// span two regions and have no block of their own, so there is no
  /// inter-block state for the mutations to consult.
  static std::vector<std::unique_ptr<ScheduleDAGMutation>>
  getDDGMutationsImpl(const Triple &TT, bool ExactLatencies,
                      AAResults *AA = nullptr);

  /// Required DAG mutations during Pre-RA scheduling.
  static std::vector<std::unique_ptr<ScheduleDAGMutation>>
  getPreRAMutationsImpl(const Triple &TT);

  /// Required DAG mutations during software pipelining.
  static std::vector<std::unique_ptr<ScheduleDAGMutation>>
  getSMSMutationsImpl(const Triple &TT);

  /// Whether to enable the pre-RA MachinePipeliner. This can be disabled to let
  /// the post-RA pipeliner handle the scheduling.
  bool enableMachinePipeliner() const override;

  bool enableWindowScheduler() const override;

  unsigned getCriticalPathLimit() const override;
  unsigned classifyGlobalReference(const GlobalValue *GV,
                                   const TargetMachine &TM) const;

  // All AIE targets need post scheduling for correct instruction timing
  bool forcePostRAScheduling() const override { return true; }

  /// See TargetSubtargetInfo::getSpillGroupOriginal. Forwards to the side map
  /// in AIEMachineFunctionInfo populated by AIE register-rewriter passes when
  /// they sever the VRM split-from chain for correctness.
  std::optional<Register>
  getSpillGroupOriginal(const MachineFunction &MF,
                        Register VirtReg) const override;

  /// For alias-analysis root tracing: returns true when \p Call is a fifo
  /// *load* intrinsic supported on \p TT. On success, \p InPtrIdx is the
  /// operand that supplies the updated buffer pointer (always 0 for current
  /// targets).
  static bool getFifoLoadAliasRootPtrOperand(const Triple &TT,
                                             const CallBase *Call,
                                             unsigned &InPtrIdx);
};
} // namespace llvm

#endif // LLVM_LIB_TARGET_AIE_AIEBASESUBTARGET_H
