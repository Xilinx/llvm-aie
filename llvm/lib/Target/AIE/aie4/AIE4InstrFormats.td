//===-- AIE4InstrFormats.td - AIE4 Instruction Formats -----*- tablegen -*-===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2025 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//

include "AIEBaseInstrFormats.td"
include "aie4/AIE4Slots.td"

// Pseudo instructions
class Pseudo<dag outs, dag ins, string opcodestr = "",
             string argstr = "">
    : AIE4Inst<outs, ins, opcodestr, argstr>, AIEPseudoInstrAttributes {}

class AIE4_inst_nop_instr16<dag outs, dag ins, string opcodestr, string argstr>
  : AIE4SlotInst<nop_slot, outs, ins, opcodestr, argstr> {
  bits<1> nop; 
  bits<1> Inst = nop;
  let Size = 2;
}

class AIE4_nop_nop_inst_nop < dag outs, dag ins, string opcodestr = "", string argstr = "">:
    AIE4_inst_nop_instr16 <outs, ins, opcodestr, argstr> {
  let nop = {0b0};
}

// MultiSlot Pseudo instruction: Use this to define Pseudo for multi slot instructions
// This instruction could be materialized to different VLIW slots.
class MultiSlot_Pseudo<dag outs, dag ins, string opcodestr = "",
             string argstr = "", list<AIE4Inst> insts = []>
    : AIE4Inst<outs, ins, opcodestr, argstr>{
  let isPseudo = 1;
  bits<1> isMultiSlotPseudo = 1;
  list<AIE4Inst> materializableInto = insts;
  let isCodeGenOnly = 1;
  let isComposite = 0;
}
