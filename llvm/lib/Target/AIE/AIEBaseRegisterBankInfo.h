//===- AIEBaseRegisterBankInfo.h --------------------------------*- C++ -*-===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2023-2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//
/// \file
/// This file declares the targeting of the RegisterBankInfo class for AIE.
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIB_TARGET_AIE_AIEBASEREGISTERBANKINFO_H
#define LLVM_LIB_TARGET_AIE_AIEBASEREGISTERBANKINFO_H

#include "llvm/CodeGen/RegisterBankInfo.h"
#include "llvm/TargetParser/Triple.h"
#include <unordered_set>

namespace llvm {

/// Base class to contain common register bank selection code for
/// all AIE versions.
class AIEBaseRegisterBankInfo : public RegisterBankInfo {
public:
  using RegisterBankInfo::RegisterBankInfo;

protected:
  enum PartialMappingIdx {
    PMI_None = -1,
    PMI_GPR = 1,
    PMI_PTR = 2,
    PMI_MOD = 3,
    PMI_CB = 4,
    PMI_GPR64 = 5,
    PMI_VREG256 = 8,
    PMI_VREG512 = 9,
    PMI_VREG1024 = 10,
    PMI_ACC256 = 11,
    PMI_ACC512 = 12,
    PMI_ACC1024 = 13,
    PMI_VREGMin = PMI_VREG256,
    PMI_Min = PMI_GPR,
    PMI_VREG128 = 14,
    PMI_ACC2048 = 15,
    PMI_FIFO512 = 16,
    PMI_FIFO1024 = 17,
    PMI_FIFO2048 = 18,
    PMI_ACC65536 = 19,
    PMI_IDX = 20,
    PMI_ACC32768 = 21,
    PMI_MXI_W = 22, // 288-bit MX integer (mxi_w)
    PMI_MXI_X = 23, // 576-bit MX integer (mxi_x)
    PMI_MXI_Y = 24, // 1152-bit MX integer (mxi_y)
    PMI_MXF_W = 25, // 264-bit MX float (mxf_w)
    PMI_MXF_X = 26, // 528-bit MX float (mxf_x)
    PMI_MXF_Y = 27, // 1056-bit MX float (mxf_y)
  };

  static unsigned getRegBankBaseIdxOffset(unsigned RBIdx, unsigned Size);

  /// Get the pointer to the ValueMapping representing the RegisterBank
  /// at \p RBIdx with a size of \p Size.
  ///
  /// The returned mapping works for instructions with the same kind of
  /// operands for up to 3 operands.
  ///
  /// \pre \p RBIdx != PartialMappingIdx::None
  virtual const RegisterBankInfo::ValueMapping *
  getValueMapping(PartialMappingIdx RBIdx, unsigned Size) const = 0;

  /// See RegisterBankInfo::applyMapping.
  void applyMappingImpl(MachineIRBuilder &Builder,
                        const OperandsMapper &OpdMapper) const override;

  /// Get an instruction mapping where all the operands map to
  /// the same register bank and have similar size.
  ///
  /// \pre MI.getNumOperands() <= 3
  ///
  /// \return An InstructionMappings with a statically allocated
  /// OperandsMapping.
  const InstructionMapping &
  getSameKindOfOperandsMapping(const MachineInstr &MI) const;

  virtual PartialMappingIdx getPartialMappingIdx(const LLT &Ty) const;
  virtual PartialMappingIdx getAccPartialMappingIdx(const LLT &Ty) const;
  virtual PartialMappingIdx getVecPartialMappingIdx(const LLT &Ty) const;

public:
  InstructionMappings
  getInstrAlternativeMappings(const MachineInstr &MI) const override;

  const InstructionMapping &
  getInstrMapping(const MachineInstr &MI) const override;

  bool requiresGPRRegBank(const MachineInstr &MI,
                          const MachineRegisterInfo &MRI, unsigned Depth) const;

  bool requiresPTRRegBank(const MachineInstr &MI,
                          const MachineRegisterInfo &MRI, unsigned Depth) const;

  /// Consulted while mapping a G_TRUNC / G_PTRTOINT, before the pointer add
  /// itself is assigned banks. Override to return true when \p MI is a
  /// G_PTR_ADD that should keep its offset in the GPR file so it can be
  /// selected as ADDM_NC. The default is false (keep PADD / MOD).
  virtual bool shouldSelectPtrAddAsAddmNc(const MachineInstr &MI,
                                          const MachineRegisterInfo &MRI) const;

  /// Return the register bank preferred by the users of the vector \p Reg, if
  /// any.
  virtual std::optional<const RegisterBank *>
  getPreferredRegBankForVectorTy(const MachineRegisterInfo &MRI,
                                 const TargetRegisterInfo &TRI,
                                 Register Reg) const;

  using RegisterUsedAsSpecificBankFcn =
      std::function<bool(const MachineInstr &MI, const MachineRegisterInfo &MRI,
                         const TargetRegisterInfo &TRI, Register Reg)>;
  bool registerBankLookAheadSearch(
      RegisterUsedAsSpecificBankFcn RegisterUsedAsSpecificBank,
      const MachineRegisterInfo &MRI, const TargetRegisterInfo &TRI,
      Register Reg) const;
  bool registerBankLookAheadSearch(
      RegisterUsedAsSpecificBankFcn RegisterUsedAsSpecificBank,
      const MachineRegisterInfo &MRI, const TargetRegisterInfo &TRI,
      Register Reg, std::unordered_set<MachineInstr *> &VisitedMIs) const;

protected:
  // AIE specific generic instructions have target-specific OpCodes
  virtual void setAIEGenericInstrMapping(
      const MachineInstr &MI, SmallVector<unsigned, 4> &OpSize,
      SmallVector<PartialMappingIdx, 4> &OpRegBankIdx) const = 0;

  // Final stage of getInstrMapping for reuse in derived classes
  const InstructionMapping &getInstrMappingFinal(
      const MachineInstr &MI, unsigned Cost,
      const SmallVector<unsigned, 4> &OpSize,
      const SmallVector<PartialMappingIdx, 4> &OpRegBankIdx) const;

  /// Map a shuffle intrinsic whose result is preferably used in \p AccRegBank
  /// so that it can be selected to its accumulator-destination form. Operands
  /// after the intrinsic ID keep their default mapping. Return nullptr to fall
  /// back to the regular intrinsic mapping.
  const InstructionMapping *
  getAccDstShuffleMapping(const MachineInstr &MI,
                          const RegisterBank &AccRegBank) const;
};

} // end namespace llvm

#endif // LLVM_LIB_TARGET_AIE_AIEBASEREGISTERBANKINFO_H
