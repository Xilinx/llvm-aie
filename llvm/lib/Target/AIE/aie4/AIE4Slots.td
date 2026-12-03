//===-AIE4Slots.td -----------------------------------------*- tablegen -*-===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2025 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//
//* Automatically generated file, do not edit! *

let Namespace = "AIE4" in
{
  def lng_slot : InstSlot<"Lng", 42> {
   let FieldToFind = "lng";
  }

  def ldb_slot : InstSlot<"Ldb", 19> {
   let FieldToFind = "ldb";
  }

  def alu_slot : InstSlot<"Alu", 21> {
   let FieldToFind = "alu";
  }

  def vec2_slot : InstSlot<"Vec2", 23> {
   let FieldToFind = "vec2";
  }

  def vec1_slot : InstSlot<"Vec1", 26> {
   let FieldToFind = "vec1";
  }

  def lda_slot : InstSlot<"Lda", 23> {
   let FieldToFind = "lda";
  }

  def mv_slot : InstSlot<"Mv", 23> {
   let FieldToFind = "mv";
  }

  def st_slot : InstSlot<"St", 22> {
   let FieldToFind = "st";
  }

}

// Include manually written file defining a target's slot instruction
include "aie4/AIE4SlotsInclude.td"

class AIE4Inst<dag outs, dag ins, string opcodestr, string argstr>
    : AIEBaseInst <outs, ins, [], opcodestr, argstr, "AIE4"> {}

class AIE4SlotInst<InstSlot slot, dag outs, dag ins, string opcodestr, string argstr>
    : AIE4Inst <outs, ins, opcodestr, argstr> {

  let Slot = slot;

  // We use the slotname for the decode namespace, so that we will not have
  // any conflicts between the coding of distinct slots.
  let DecoderNamespace = slot.SlotName;

  // The Size of a slot is mostly irrelevant, except in instructions that
  // need relocation. There we make a search for the smallest format in which
  // it fits, and then translate it to the slot where we need it.
  // We code the smallest size of a format that contains the slot, which are
  // always the stand-alone instructions. The default Size here covers most
  // slots; outliers are 2 for the 16 bit Nop slot and 8 for the Lng slot.
  // Please also note that the slot decoder table name will include the bitsize
  // as a suffix.
  let Size = 4;
}

class AIE4_inst_lng_instr64<dag outs, dag ins, string opcodestr, string argstr>
  : AIE4SlotInst<lng_slot, outs, ins, opcodestr, argstr> {
  bits<42> lng;
  bits<42> Inst = lng;
  let Size = 8;
}

class AIE4_inst_ldb_instr32<dag outs, dag ins, string opcodestr, string argstr>
  : AIE4SlotInst<ldb_slot, outs, ins, opcodestr, argstr> {
  bits<19> ldb;
  bits<19> Inst = ldb;
}

class AIE4_inst_alu_instr32<dag outs, dag ins, string opcodestr, string argstr>
  : AIE4SlotInst<alu_slot, outs, ins, opcodestr, argstr> {
  bits<21> alu;
  bits<21> Inst = alu;
}

class AIE4_inst_vec2_instr32<dag outs, dag ins, string opcodestr, string argstr>
  : AIE4SlotInst<vec2_slot, outs, ins, opcodestr, argstr> {
  bits<23> vec2;
  bits<23> Inst = vec2;
}

class AIE4_inst_vec1_instr32<dag outs, dag ins, string opcodestr, string argstr>
  : AIE4SlotInst<vec1_slot, outs, ins, opcodestr, argstr> {
  bits<26> vec1;
  bits<26> Inst = vec1;
}

class AIE4_inst_lda_instr32<dag outs, dag ins, string opcodestr, string argstr>
  : AIE4SlotInst<lda_slot, outs, ins, opcodestr, argstr> {
  bits<23> lda;
  bits<23> Inst = lda;
}

class AIE4_inst_mv_instr32<dag outs, dag ins, string opcodestr, string argstr>
  : AIE4SlotInst<mv_slot, outs, ins, opcodestr, argstr> {
  bits<23> mv;
  bits<23> Inst = mv;
}

class AIE4_inst_st_instr32<dag outs, dag ins, string opcodestr, string argstr>
  : AIE4SlotInst<st_slot, outs, ins, opcodestr, argstr> {
  bits<22> st;
  bits<22> Inst = st;
}

