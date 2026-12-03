//==----AIE4TargetMachine.h -Define TargetMachine for AIE4 ----*- C++-*-==//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2025-2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//
//
// This file declares the AIE4 specific subclass of TargetMachine.
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIB_TARGET_AIE_AIE4TARGETMACHINE_H
#define LLVM_LIB_TARGET_AIE_AIE4TARGETMACHINE_H

#include "AIE4Subtarget.h"
#include "AIEBaseTargetMachine.h"
#include "MCTargetDesc/aie4/AIE4MCTargetDesc.h"
#include "llvm/CodeGen/TargetPassConfig.h"
#include "llvm/IR/DataLayout.h"
#include "llvm/Target/TargetMachine.h"
#include <optional>

namespace llvm {

class AIE4TargetMachine : public AIEBaseTargetMachine {
  AIE4Subtarget Subtarget;
  virtual void anchor();

public:
  AIE4TargetMachine(const Target &T, const Triple &TT, StringRef CPU,
                    StringRef FS, const TargetOptions &Options,
                    std::optional<Reloc::Model> RM,
                    std::optional<CodeModel::Model> CM, CodeGenOptLevel OL,
                    bool JIT);
  const AIE4Subtarget *getSubtargetImpl(const Function &) const override {
    return &Subtarget;
  }
  const AIEBaseSubtarget *getAIESubtarget() const override {
    return &Subtarget;
  }
  TargetTransformInfo getTargetTransformInfo(const Function &F) const override;
  TargetPassConfig *createPassConfig(PassManagerBase &PM) override;
  bool targetSchedulesPostRAScheduling() const override { return true; }
};

} // namespace llvm

#endif
