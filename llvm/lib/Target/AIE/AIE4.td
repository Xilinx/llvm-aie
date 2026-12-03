//===- AIE4.td - Describe the AIE4 Target Machine *- tablegen -------*-===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2025-2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//

include "llvm/Target/Target.td"

def FeatureAIE4a: SubtargetFeature<"aie4a", "IsAIE4a", "true", "AIE4a">;
def FeatureAIE4b: SubtargetFeature<"aie4b", "IsAIE4b", "true", "AIE4b">;

// AIE-specific TableGen interfaces
include "llvm/Target/AIETarget.td"

// includes extra definitions for the usage of the CodeGenFormat Backend
include "llvm/Target/CodeGenFormat.td"

def ptr0 : PtrValueType<i20, 0>;

//===----------------------------------------------------------------------===//
// Registers, calling conventions, instruction descriptions.
//===----------------------------------------------------------------------===//

include "aie4/AIE4RegisterInfo.td"

// Pseudo instructions with pointer operands use the pointer register class.
defm : RemapAllTargetPseudoPointerOperands<eP>;
include "aie4/AIE4Schedule.td"
include "aie4/AIE4CallingConv.td"
include "aie4/AIE4RegisterBanks.td"

class AIEGenericInstruction : GenericInstruction {
  let Namespace = "AIE4";
}

include "AIEInstrGISel.td"
include "aie4/AIE4InstrInfo.td"
include "aie4/AIE4CopyMaterialization.td"

include "AIECombine.td"

//===----------------------------------------------------------------------===//
// AIEngine AIE4 processors supported.
//===----------------------------------------------------------------------===//

def : ProcessorModel<"aie4a", AIE4SchedModel, [FeatureAIE4a]>;
def : ProcessorModel<"aie4b", AIE4SchedModel, [FeatureAIE4b]>;

//===----------------------------------------------------------------------===//
// Define the AIE4Engine target.
//===----------------------------------------------------------------------===//

def AIE4InstrInfo : InstrInfo {
  let guessInstructionProperties = 0;
}

def AIE4AsmParser : AsmParser {
  let ShouldEmitMatchRegisterAltName = 1;
  let AllowDuplicateRegisterNames = 1;
}

def AIE4AsmWriter : AsmWriter {
  int PassSubtarget = 1;
}

def AIECodeGenFormat : CodeGenFormat {
}

def AIE4 : Target {
  let InstructionSet = AIE4InstrInfo;
  let AssemblyParsers = [AIE4AsmParser];
  let AssemblyWriters = [AIE4AsmWriter];
  let AllowRegisterRenaming = 1;
}
