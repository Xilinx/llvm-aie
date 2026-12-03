//===- AIE4CompositeFormatsInclude.td ----------------------*- tablegen -*-===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2025 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//

class AIE4_instr16_Composite<dag slot_ins> : AIE4CompositeInst<slot_ins>
{
  bits<16> Inst;
  bits<1> instr16;
  let Inst = {instr16, dontcare{10-1}, 0b01100};
  let Size = 2;
}

class AIE4__instr16__nop<dag slot_ins>
  : AIE4_instr16_Composite<slot_ins>
{
  // Only slot
  bits<1> nop16;
  // There is just one insn which is nop
  let instr16 = {nop16};
}

class AIE4_instr256_Composite<dag slot_ins> : AIE4CompositeInst<slot_ins> 
{
 bits<256> Inst;
 bits<254> instr256;
 let Inst = {instr256, 0b11};
 let Size = 32;
}

// Split the large 95-bit 'dontcare' field into smaller segments to satisfy the APInt
// extraction constraint (numBits <= 64). 
// The original layout {nop, dontcare{95-1}, ...} caused APInt::extractBitsAsZExtValue()
// to trigger an assertion ("Illegal bit extraction") because it attempted to extract a
// 95-bit field, violating `assert(numBits <= 64 && "Illegal bit extraction")`.
//
// By splitting the 'dontcare' field into {dontcare{31-1}, nop, dontcare{64-1}}, 
// each extracted segment now stays within the 64-bit limit, avoiding the APInt assertion.

class AIE4__instr256__lda__ldb__st__lng__vec1__vec2<dag slot_ins>
 : AIE4_instr256_Composite<slot_ins>
{
 // Base Slots
 bits<23> lda;
 bits<19> ldb;
 bits<22> st;
 bits<42> lng;
 bits<26> vec1;
 bits<23> vec2;
 bits<1> nop;
 // Intermediate fields
 // Hierarchical definition
 let instr256 = {dontcare{31-1}, nop, dontcare{64-1}, lda, ldb, st, lng, 0b000, vec1, vec2};
}

class AIE4__instr256__lda__ldb__st__alu__mv__vec1__vec2<dag slot_ins>
 : AIE4_instr256_Composite<slot_ins>
{
 // Base Slots
 bits<23> lda;
 bits<19> ldb;
 bits<22> st;
 bits<21> alu;
 bits<23> mv;
 bits<26> vec1;
 bits<23> vec2;
 bits<1> nop;
 // Intermediate fields
 // Hierarchical definition
 let instr256 = {dontcare{31-1}, nop, dontcare{64-1}, lda, ldb, st, alu, mv, 0b1, vec1, vec2};
}

// nop_slot has all don't care bits
def I16_NOP : AIE4__instr16__nop<(ins nop_slot:$nop16)>;
def I256_NOP_LDA_LDB_ST_LNG_VEC1_VEC2 : AIE4__instr256__lda__ldb__st__lng__vec1__vec2<(ins nop_slot:$nop, lda_slot:$lda, ldb_slot:$ldb, st_slot:$st, lng_slot:$lng, vec1_slot:$vec1, vec2_slot:$vec2)>;
def I256_NOP_LDA_LDB_ST_ALU_MV_VEC1_VEC2 : AIE4__instr256__lda__ldb__st__alu__mv__vec1__vec2<(ins nop_slot:$nop, lda_slot:$lda, ldb_slot:$ldb, st_slot:$st, alu_slot:$alu, mv_slot:$mv, vec1_slot:$vec1, vec2_slot:$vec2)>;

