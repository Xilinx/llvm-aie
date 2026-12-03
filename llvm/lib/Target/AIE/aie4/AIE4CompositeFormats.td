//===-AIE4CompositeFormats.td ------------------------------*- tablegen -*-===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2025 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//
//* Automatically generated file, do not edit! *

class AIE4CompositeInst<dag slot_ins>
 : AIE4Inst<(outs), slot_ins, "opcodestr", "argstr">
{
  let isComposite = true;
  let hasSideEffects = 0;
  let mayLoad = 0;
  let mayStore = 0;

  let AsmVariantName = "NonParsable";
  let DecoderNamespace = "Formats";
}


include "aie4/AIE4CompositeFormatsInclude.td"

class AIE4_instr32_Composite<dag slot_ins> : AIE4CompositeInst<slot_ins> 
{
 bits<32> Inst;
 bits<27> instr32;
 let Inst = {instr32, 0b11100};
 let Size = 4;
}

class AIE4_instr48_Composite<dag slot_ins> : AIE4CompositeInst<slot_ins> 
{
 bits<48> Inst;
 bits<44> instr48;
 let Inst = {instr48, 0b0000};
 let Size = 6;
}

class AIE4_instr64_Composite<dag slot_ins> : AIE4CompositeInst<slot_ins> 
{
 bits<64> Inst;
 bits<60> instr64;
 let Inst = {instr64, 0b0100};
 let Size = 8;
}

class AIE4_instr80_Composite<dag slot_ins> : AIE4CompositeInst<slot_ins> 
{
 bits<80> Inst;
 bits<76> instr80;
 let Inst = {instr80, 0b1000};
 let Size = 10;
}

class AIE4_instr96_Composite<dag slot_ins> : AIE4CompositeInst<slot_ins> 
{
 bits<96> Inst;
 bits<92> instr96;
 let Inst = {instr96, 0b0001};
 let Size = 12;
}

class AIE4_instr112_Composite<dag slot_ins> : AIE4CompositeInst<slot_ins> 
{
 bits<112> Inst;
 bits<108> instr112;
 let Inst = {instr112, 0b0101};
 let Size = 14;
}

class AIE4_instr128_Composite<dag slot_ins> : AIE4CompositeInst<slot_ins> 
{
 bits<128> Inst;
 bits<124> instr128;
 let Inst = {instr128, 0b1001};
 let Size = 16;
}

class AIE4_instr144_Composite<dag slot_ins> : AIE4CompositeInst<slot_ins> 
{
 bits<144> Inst;
 bits<140> instr144;
 let Inst = {instr144, 0b1101};
 let Size = 18;
}

class AIE4_instr160_Composite<dag slot_ins> : AIE4CompositeInst<slot_ins> 
{
 bits<160> Inst;
 bits<158> instr160;
 let Inst = {instr160, 0b10};
 let Size = 20;
}

class AIE4__instr32__lda<dag slot_ins>
 : AIE4_instr32_Composite<slot_ins>
{
 // Base Slots
 bits<23> lda;
 // Intermediate fields
 bits<27> inst_lda;
 // Hierarchical definition
 let instr32 = {inst_lda};
 let inst_lda = {lda, 0b0001};
}

class AIE4__instr32__ldb<dag slot_ins>
 : AIE4_instr32_Composite<slot_ins>
{
 // Base Slots
 bits<19> ldb;
 // Intermediate fields
 bits<27> inst_ldb;
 // Hierarchical definition
 let instr32 = {inst_ldb};
 let inst_ldb = {ldb, 0b00110101};
}

class AIE4__instr32__alu<dag slot_ins>
 : AIE4_instr32_Composite<slot_ins>
{
 // Base Slots
 bits<21> alu;
 // Intermediate fields
 bits<27> inst_alu;
 // Hierarchical definition
 let instr32 = {inst_alu};
 let inst_alu = {alu, 0b010101};
}

class AIE4__instr32__mv<dag slot_ins>
 : AIE4_instr32_Composite<slot_ins>
{
 // Base Slots
 bits<23> mv;
 // Intermediate fields
 bits<27> inst_mv;
 // Hierarchical definition
 let instr32 = {inst_mv};
 let inst_mv = {mv, 0b0011};
}

class AIE4__instr32__st<dag slot_ins>
 : AIE4_instr32_Composite<slot_ins>
{
 // Base Slots
 bits<22> st;
 // Intermediate fields
 bits<27> inst_st;
 // Hierarchical definition
 let instr32 = {inst_st};
 let inst_st = {st, 0b00101};
}

class AIE4__instr32__vec1<dag slot_ins>
 : AIE4_instr32_Composite<slot_ins>
{
 // Base Slots
 bits<26> vec1;
 // Intermediate fields
 bits<27> inst_vec1;
 // Hierarchical definition
 let instr32 = {inst_vec1};
 let inst_vec1 = {vec1, 0b0};
}

class AIE4__instr32__vec2<dag slot_ins>
 : AIE4_instr32_Composite<slot_ins>
{
 // Base Slots
 bits<23> vec2;
 // Intermediate fields
 bits<27> inst_vec2;
 // Hierarchical definition
 let instr32 = {inst_vec2};
 let inst_vec2 = {vec2, 0b1011};
}

class AIE4__instr48__ldb__lda<dag slot_ins>
 : AIE4_instr48_Composite<slot_ins>
{
 // Base Slots
 bits<19> ldb;
 bits<23> lda;
 // Intermediate fields
 bits<44> inst_lda_ldb;
 // Hierarchical definition
 let instr48 = {inst_lda_ldb};
 let inst_lda_ldb = {ldb, lda, 0b01};
}

class AIE4__instr48__ldb__alu<dag slot_ins>
 : AIE4_instr48_Composite<slot_ins>
{
 // Base Slots
 bits<19> ldb;
 bits<21> alu;
 // Intermediate fields
 bits<44> inst_ldb_alu;
 // Hierarchical definition
 let instr48 = {inst_ldb_alu};
 let inst_ldb_alu = {ldb, alu, 0b0011};
}

class AIE4__instr48__st__alu<dag slot_ins>
 : AIE4_instr48_Composite<slot_ins>
{
 // Base Slots
 bits<22> st;
 bits<21> alu;
 // Intermediate fields
 bits<44> inst_st_alu;
 // Hierarchical definition
 let instr48 = {inst_st_alu};
 let inst_st_alu = {st, alu, 0b0};
}

class AIE4__instr64__lda__vec1<dag slot_ins>
 : AIE4_instr64_Composite<slot_ins>
{
 // Base Slots
 bits<23> lda;
 bits<26> vec1;
 // Intermediate fields
 bits<60> inst_lda_vec1;
 // Hierarchical definition
 let instr64 = {inst_lda_vec1};
 let inst_lda_vec1 = {lda, 0b000000, vec1, 0b00000};
}

class AIE4__instr64__ldb__vec1<dag slot_ins>
 : AIE4_instr64_Composite<slot_ins>
{
 // Base Slots
 bits<19> ldb;
 bits<26> vec1;
 // Intermediate fields
 bits<60> inst_ldb_vec1;
 // Hierarchical definition
 let instr64 = {inst_ldb_vec1};
 let inst_ldb_vec1 = {ldb, 0b0000000000, vec1, 0b10001};
}

class AIE4__instr64__lda__vec2<dag slot_ins>
 : AIE4_instr64_Composite<slot_ins>
{
 // Base Slots
 bits<23> lda;
 bits<23> vec2;
 // Intermediate fields
 bits<60> inst_lda_vec2;
 // Hierarchical definition
 let instr64 = {inst_lda_vec2};
 let inst_lda_vec2 = {lda, 0b000000, vec2, 0b000, 0b00010};
}

class AIE4__instr64__ldb__vec2<dag slot_ins>
 : AIE4_instr64_Composite<slot_ins>
{
 // Base Slots
 bits<19> ldb;
 bits<23> vec2;
 // Intermediate fields
 bits<60> inst_ldb_vec2;
 // Hierarchical definition
 let instr64 = {inst_ldb_vec2};
 let inst_ldb_vec2 = {ldb, 0b0000000000, vec2, 0b000, 0b10011};
}

class AIE4__instr64__ldb__st<dag slot_ins>
 : AIE4_instr64_Composite<slot_ins>
{
 // Base Slots
 bits<19> ldb;
 bits<22> st;
 // Intermediate fields
 bits<60> inst_ldb_st;
 // Hierarchical definition
 let instr64 = {inst_ldb_st};
 let inst_ldb_st = {ldb, 0b00000, st, 0b000000000, 0b00011};
}

class AIE4__instr64__ldb__mv<dag slot_ins>
 : AIE4_instr64_Composite<slot_ins>
{
 // Base Slots
 bits<19> ldb;
 bits<23> mv;
 // Intermediate fields
 bits<60> inst_ldb_mv;
 // Hierarchical definition
 let instr64 = {inst_ldb_mv};
 let inst_ldb_mv = {ldb, 0b00000, mv, 0b00000000, 0b00001};
}

class AIE4__instr64__st__mv<dag slot_ins>
 : AIE4_instr64_Composite<slot_ins>
{
 // Base Slots
 bits<22> st;
 bits<23> mv;
 // Intermediate fields
 bits<60> inst_st_mv;
 // Hierarchical definition
 let instr64 = {inst_st_mv};
 let inst_st_mv = {st, 0b00, mv, 0b00000, 0b000, 0b00100};
}

class AIE4__instr64__st__vec1<dag slot_ins>
 : AIE4_instr64_Composite<slot_ins>
{
 // Base Slots
 bits<22> st;
 bits<26> vec1;
 // Intermediate fields
 bits<60> inst_st_vec1;
 // Hierarchical definition
 let instr64 = {inst_st_vec1};
 let inst_st_vec1 = {st, 0b0000000, vec1, 0b00101};
}

class AIE4__instr64__st__vec2<dag slot_ins>
 : AIE4_instr64_Composite<slot_ins>
{
 // Base Slots
 bits<22> st;
 bits<23> vec2;
 // Intermediate fields
 bits<60> inst_st_vec2;
 // Hierarchical definition
 let instr64 = {inst_st_vec2};
 let inst_st_vec2 = {st, 0b0000000, vec2, 0b000, 0b00110};
}

class AIE4__instr64__alu__vec1<dag slot_ins>
 : AIE4_instr64_Composite<slot_ins>
{
 // Base Slots
 bits<21> alu;
 bits<26> vec1;
 // Intermediate fields
 bits<60> inst_alu_vec1;
 // Hierarchical definition
 let instr64 = {inst_alu_vec1};
 let inst_alu_vec1 = {alu, 0b00000000, vec1, 0b00111};
}

class AIE4__instr64__alu__vec2<dag slot_ins>
 : AIE4_instr64_Composite<slot_ins>
{
 // Base Slots
 bits<21> alu;
 bits<23> vec2;
 // Intermediate fields
 bits<60> inst_alu_vec2;
 // Hierarchical definition
 let instr64 = {inst_alu_vec2};
 let inst_alu_vec2 = {alu, 0b00000000, vec2, 0b000, 0b01000};
}

class AIE4__instr64__mv__vec1<dag slot_ins>
 : AIE4_instr64_Composite<slot_ins>
{
 // Base Slots
 bits<23> mv;
 bits<26> vec1;
 // Intermediate fields
 bits<60> inst_mv_vec1;
 // Hierarchical definition
 let instr64 = {inst_mv_vec1};
 let inst_mv_vec1 = {mv, 0b000000, vec1, 0b01001};
}

class AIE4__instr64__mv__vec2<dag slot_ins>
 : AIE4_instr64_Composite<slot_ins>
{
 // Base Slots
 bits<23> mv;
 bits<23> vec2;
 // Intermediate fields
 bits<60> inst_mv_vec2;
 // Hierarchical definition
 let instr64 = {inst_mv_vec2};
 let inst_mv_vec2 = {mv, 0b000000, vec2, 0b000, 0b01010};
}

class AIE4__instr64__vec2__vec1<dag slot_ins>
 : AIE4_instr64_Composite<slot_ins>
{
 // Base Slots
 bits<23> vec2;
 bits<26> vec1;
 // Intermediate fields
 bits<60> inst_vec1_vec2;
 // Hierarchical definition
 let instr64 = {inst_vec1_vec2};
 let inst_vec1_vec2 = {vec2, 0b000000, vec1, 0b01011};
}

class AIE4__instr64__lda__st<dag slot_ins>
 : AIE4_instr64_Composite<slot_ins>
{
 // Base Slots
 bits<23> lda;
 bits<22> st;
 // Intermediate fields
 bits<60> inst_lda_st;
 // Hierarchical definition
 let instr64 = {inst_lda_st};
 let inst_lda_st = {lda, 0b0, st, 0b000000000, 0b01100};
}

class AIE4__instr64__lda__alu<dag slot_ins>
 : AIE4_instr64_Composite<slot_ins>
{
 // Base Slots
 bits<23> lda;
 bits<21> alu;
 // Intermediate fields
 bits<60> inst_lda_alu;
 // Hierarchical definition
 let instr64 = {inst_lda_alu};
 let inst_lda_alu = {lda, 0b0, alu, 0b0000000000, 0b01101};
}

class AIE4__instr64__lda__mv<dag slot_ins>
 : AIE4_instr64_Composite<slot_ins>
{
 // Base Slots
 bits<23> lda;
 bits<23> mv;
 // Intermediate fields
 bits<60> inst_lda_mv;
 // Hierarchical definition
 let instr64 = {inst_lda_mv};
 let inst_lda_mv = {lda, 0b0, mv, 0b00000000, 0b01110};
}

class AIE4__instr64__lng<dag slot_ins>
 : AIE4_instr64_Composite<slot_ins>
{
 // Base Slots
 bits<42> lng;
 // Intermediate fields
 bits<60> inst_alu_mv;
 // Hierarchical definition
 let instr64 = {inst_alu_mv};
 let inst_alu_mv = {lng, 0b000, 0b0000000000, 0b01111};
}

class AIE4__instr64__alu__mv<dag slot_ins>
 : AIE4_instr64_Composite<slot_ins>
{
 // Base Slots
 bits<21> alu;
 bits<23> mv;
 // Intermediate fields
 bits<60> inst_alu_mv;
 // Hierarchical definition
 let instr64 = {inst_alu_mv};
 let inst_alu_mv = {alu, mv, 0b1, 0b0000000000, 0b01111};
}

class AIE4__instr80__lda__ldb__st<dag slot_ins>
 : AIE4_instr80_Composite<slot_ins>
{
 // Base Slots
 bits<23> lda;
 bits<19> ldb;
 bits<22> st;
 // Intermediate fields
 bits<76> inst_lda_ldb_st;
 // Hierarchical definition
 let instr80 = {inst_lda_ldb_st};
 let inst_lda_ldb_st = {lda, ldb, 0b0000, st, 0b00, 0b00000, 0b1};
}

class AIE4__instr80__lda__alu__ldb<dag slot_ins>
 : AIE4_instr80_Composite<slot_ins>
{
 // Base Slots
 bits<23> lda;
 bits<21> alu;
 bits<19> ldb;
 // Intermediate fields
 bits<76> inst_lda_ldb_alu;
 // Hierarchical definition
 let instr80 = {inst_lda_ldb_alu};
 let inst_lda_ldb_alu = {lda, 0b00, alu, ldb, 0b00000, 0b00001, 0b1};
}

class AIE4__instr80__lda__ldb__mv<dag slot_ins>
 : AIE4_instr80_Composite<slot_ins>
{
 // Base Slots
 bits<23> lda;
 bits<19> ldb;
 bits<23> mv;
 // Intermediate fields
 bits<76> inst_lda_ldb_mv;
 // Hierarchical definition
 let instr80 = {inst_lda_ldb_mv};
 let inst_lda_ldb_mv = {lda, ldb, 0b0000, mv, 0b000010, 0b1};
}

class AIE4__instr80__lda__ldb__vec1<dag slot_ins>
 : AIE4_instr80_Composite<slot_ins>
{
 // Base Slots
 bits<23> lda;
 bits<19> ldb;
 bits<26> vec1;
 // Intermediate fields
 bits<76> inst_lda_ldb_vec1;
 // Hierarchical definition
 let instr80 = {inst_lda_ldb_vec1};
 let inst_lda_ldb_vec1 = {lda, ldb, 0b00000, vec1, 0b00, 0b0};
}

class AIE4__instr80__lda__ldb__vec2<dag slot_ins>
 : AIE4_instr80_Composite<slot_ins>
{
 // Base Slots
 bits<23> lda;
 bits<19> ldb;
 bits<23> vec2;
 // Intermediate fields
 bits<76> inst_lda_ldb_vec2;
 // Hierarchical definition
 let instr80 = {inst_lda_ldb_vec2};
 let inst_lda_ldb_vec2 = {lda, ldb, 0b00000, vec2, 0b00011, 0b1};
}

class AIE4__instr80__lda__alu__st<dag slot_ins>
 : AIE4_instr80_Composite<slot_ins>
{
 // Base Slots
 bits<23> lda;
 bits<21> alu;
 bits<22> st;
 // Intermediate fields
 bits<76> inst_lda_st_alu;
 // Hierarchical definition
 let instr80 = {inst_lda_st_alu};
 let inst_lda_st_alu = {lda, 0b00, alu, st, 0b00, 0b00100, 0b1};
}

class AIE4__instr80__lda__st__mv<dag slot_ins>
 : AIE4_instr80_Composite<slot_ins>
{
 // Base Slots
 bits<23> lda;
 bits<22> st;
 bits<23> mv;
 // Intermediate fields
 bits<76> inst_lda_st_mv;
 // Hierarchical definition
 let instr80 = {inst_lda_st_mv};
 let inst_lda_st_mv = {lda, 0b0, st, mv, 0b000101, 0b1};
}

class AIE4__instr80__lda__st__vec2<dag slot_ins>
 : AIE4_instr80_Composite<slot_ins>
{
 // Base Slots
 bits<23> lda;
 bits<22> st;
 bits<23> vec2;
 // Intermediate fields
 bits<76> inst_lda_st_vec2;
 // Hierarchical definition
 let instr80 = {inst_lda_st_vec2};
 let inst_lda_st_vec2 = {lda, 0b0, st, 0b0, vec2, 0b00110, 0b1};
}

class AIE4__instr80__lda__lng<dag slot_ins>
 : AIE4_instr80_Composite<slot_ins>
{
 // Base Slots
 bits<23> lda;
 bits<42> lng;
 // Intermediate fields
 bits<76> inst_lda_alu_mv;
 // Hierarchical definition
 let instr80 = {inst_lda_alu_mv};
 let inst_lda_alu_mv = {lda, 0b00, lng, 0b000, 0b00111, 0b1};
}

class AIE4__instr80__lda__alu__mv<dag slot_ins>
 : AIE4_instr80_Composite<slot_ins>
{
 // Base Slots
 bits<23> lda;
 bits<21> alu;
 bits<23> mv;
 // Intermediate fields
 bits<76> inst_lda_alu_mv;
 // Hierarchical definition
 let instr80 = {inst_lda_alu_mv};
 let inst_lda_alu_mv = {lda, 0b00, alu, mv, 0b1, 0b00111, 0b1};
}

class AIE4__instr80__lda__alu__vec2<dag slot_ins>
 : AIE4_instr80_Composite<slot_ins>
{
 // Base Slots
 bits<23> lda;
 bits<21> alu;
 bits<23> vec2;
 // Intermediate fields
 bits<76> inst_lda_alu_vec2;
 // Hierarchical definition
 let instr80 = {inst_lda_alu_vec2};
 let inst_lda_alu_vec2 = {lda, 0b00, alu, 0b0, vec2, 0b01000, 0b1};
}

class AIE4__instr80__lda__mv__vec2<dag slot_ins>
 : AIE4_instr80_Composite<slot_ins>
{
 // Base Slots
 bits<23> lda;
 bits<23> mv;
 bits<23> vec2;
 // Intermediate fields
 bits<76> inst_lda_mv_vec2;
 // Hierarchical definition
 let instr80 = {inst_lda_mv_vec2};
 let inst_lda_mv_vec2 = {lda, 0b0, mv, vec2, 0b01001, 0b1};
}

class AIE4__instr80__ldb__st__mv<dag slot_ins>
 : AIE4_instr80_Composite<slot_ins>
{
 // Base Slots
 bits<19> ldb;
 bits<22> st;
 bits<23> mv;
 // Intermediate fields
 bits<76> inst_ldb_st_mv;
 // Hierarchical definition
 let instr80 = {inst_ldb_st_mv};
 let inst_ldb_st_mv = {ldb, 0b00000, st, mv, 0b001010, 0b1};
}

class AIE4__instr80__st__ldb__vec1<dag slot_ins>
 : AIE4_instr80_Composite<slot_ins>
{
 // Base Slots
 bits<22> st;
 bits<19> ldb;
 bits<26> vec1;
 // Intermediate fields
 bits<76> inst_ldb_st_vec1;
 // Hierarchical definition
 let instr80 = {inst_ldb_st_vec1};
 let inst_ldb_st_vec1 = {st, 0b0, ldb, 0b00000, vec1, 0b01, 0b0};
}

class AIE4__instr80__st__ldb__vec2<dag slot_ins>
 : AIE4_instr80_Composite<slot_ins>
{
 // Base Slots
 bits<22> st;
 bits<19> ldb;
 bits<23> vec2;
 // Intermediate fields
 bits<76> inst_ldb_st_vec2;
 // Hierarchical definition
 let instr80 = {inst_ldb_st_vec2};
 let inst_ldb_st_vec2 = {st, 0b0, ldb, 0b00000, vec2, 0b01011, 0b1};
}

class AIE4__instr80__ldb__lng<dag slot_ins>
 : AIE4_instr80_Composite<slot_ins>
{
 // Base Slots
 bits<19> ldb;
 bits<42> lng;
 // Intermediate fields
 bits<76> inst_ldb_alu_mv;
 // Hierarchical definition
 let instr80 = {inst_ldb_alu_mv};
 let inst_ldb_alu_mv = {ldb, 0b000000, lng, 0b000, 0b01100, 0b1};
}

class AIE4__instr80__ldb__alu__mv<dag slot_ins>
 : AIE4_instr80_Composite<slot_ins>
{
 // Base Slots
 bits<19> ldb;
 bits<21> alu;
 bits<23> mv;
 // Intermediate fields
 bits<76> inst_ldb_alu_mv;
 // Hierarchical definition
 let instr80 = {inst_ldb_alu_mv};
 let inst_ldb_alu_mv = {ldb, 0b000000, alu, mv, 0b1, 0b01100, 0b1};
}

class AIE4__instr80__ldb__alu__vec1<dag slot_ins>
 : AIE4_instr80_Composite<slot_ins>
{
 // Base Slots
 bits<19> ldb;
 bits<21> alu;
 bits<26> vec1;
 // Intermediate fields
 bits<76> inst_ldb_alu_vec1;
 // Hierarchical definition
 let instr80 = {inst_ldb_alu_vec1};
 let inst_ldb_alu_vec1 = {ldb, 0b000000, alu, 0b0, vec1, 0b10, 0b0};
}

class AIE4__instr80__ldb__alu__vec2<dag slot_ins>
 : AIE4_instr80_Composite<slot_ins>
{
 // Base Slots
 bits<19> ldb;
 bits<21> alu;
 bits<23> vec2;
 // Intermediate fields
 bits<76> inst_ldb_alu_vec2;
 // Hierarchical definition
 let instr80 = {inst_ldb_alu_vec2};
 let inst_ldb_alu_vec2 = {ldb, 0b000000, alu, 0b0, vec2, 0b01101, 0b1};
}

class AIE4__instr80__ldb__mv__vec1<dag slot_ins>
 : AIE4_instr80_Composite<slot_ins>
{
 // Base Slots
 bits<19> ldb;
 bits<23> mv;
 bits<26> vec1;
 // Intermediate fields
 bits<76> inst_ldb_mv_vec1;
 // Hierarchical definition
 let instr80 = {inst_ldb_mv_vec1};
 let inst_ldb_mv_vec1 = {ldb, 0b00000, mv, vec1, 0b11, 0b0};
}

class AIE4__instr80__ldb__mv__vec2<dag slot_ins>
 : AIE4_instr80_Composite<slot_ins>
{
 // Base Slots
 bits<19> ldb;
 bits<23> mv;
 bits<23> vec2;
 // Intermediate fields
 bits<76> inst_ldb_mv_vec2;
 // Hierarchical definition
 let instr80 = {inst_ldb_mv_vec2};
 let inst_ldb_mv_vec2 = {ldb, 0b00000, mv, vec2, 0b01110, 0b1};
}

class AIE4__instr80__st__lng<dag slot_ins>
 : AIE4_instr80_Composite<slot_ins>
{
 // Base Slots
 bits<22> st;
 bits<42> lng;
 // Intermediate fields
 bits<76> inst_st_alu_mv;
 // Hierarchical definition
 let instr80 = {inst_st_alu_mv};
 let inst_st_alu_mv = {st, 0b000, lng, 0b000, 0b01111, 0b1};
}

class AIE4__instr80__st__alu__mv<dag slot_ins>
 : AIE4_instr80_Composite<slot_ins>
{
 // Base Slots
 bits<22> st;
 bits<21> alu;
 bits<23> mv;
 // Intermediate fields
 bits<76> inst_st_alu_mv;
 // Hierarchical definition
 let instr80 = {inst_st_alu_mv};
 let inst_st_alu_mv = {st, 0b000, alu, mv, 0b1, 0b01111, 0b1};
}

class AIE4__instr80__st__alu__vec1<dag slot_ins>
 : AIE4_instr80_Composite<slot_ins>
{
 // Base Slots
 bits<22> st;
 bits<21> alu;
 bits<26> vec1;
 // Intermediate fields
 bits<76> inst_st_alu_vec1;
 // Hierarchical definition
 let instr80 = {inst_st_alu_vec1};
 let inst_st_alu_vec1 = {st, 0b000, alu, 0b1, vec1, 0b00, 0b0};
}

class AIE4__instr80__st__alu__vec2<dag slot_ins>
 : AIE4_instr80_Composite<slot_ins>
{
 // Base Slots
 bits<22> st;
 bits<21> alu;
 bits<23> vec2;
 // Intermediate fields
 bits<76> inst_st_alu_vec2;
 // Hierarchical definition
 let instr80 = {inst_st_alu_vec2};
 let inst_st_alu_vec2 = {st, 0b000, alu, 0b0, vec2, 0b10000, 0b1};
}

class AIE4__instr80__st__mv__vec2<dag slot_ins>
 : AIE4_instr80_Composite<slot_ins>
{
 // Base Slots
 bits<22> st;
 bits<23> mv;
 bits<23> vec2;
 // Intermediate fields
 bits<76> inst_st_mv_vec2;
 // Hierarchical definition
 let instr80 = {inst_st_mv_vec2};
 let inst_st_mv_vec2 = {st, 0b00, mv, vec2, 0b10001, 0b1};
}

class AIE4__instr80__vec2__lng<dag slot_ins>
 : AIE4_instr80_Composite<slot_ins>
{
 // Base Slots
 bits<23> vec2;
 bits<42> lng;
 // Intermediate fields
 bits<76> inst_alu_mv_vec2;
 // Hierarchical definition
 let instr80 = {inst_alu_mv_vec2};
 let inst_alu_mv_vec2 = {vec2, 0b00, lng, 0b000, 0b10010, 0b1};
}

class AIE4__instr80__vec2__alu__mv<dag slot_ins>
 : AIE4_instr80_Composite<slot_ins>
{
 // Base Slots
 bits<23> vec2;
 bits<21> alu;
 bits<23> mv;
 // Intermediate fields
 bits<76> inst_alu_mv_vec2;
 // Hierarchical definition
 let instr80 = {inst_alu_mv_vec2};
 let inst_alu_mv_vec2 = {vec2, 0b00, alu, mv, 0b1, 0b10010, 0b1};
}

class AIE4__instr80__st__ldb__alu<dag slot_ins>
 : AIE4_instr80_Composite<slot_ins>
{
 // Base Slots
 bits<22> st;
 bits<19> ldb;
 bits<21> alu;
 // Intermediate fields
 bits<76> inst_ldb_st_alu;
 // Hierarchical definition
 let instr80 = {inst_ldb_st_alu};
 let inst_ldb_st_alu = {st, 0b0, ldb, 0b00, alu, 0b00000, 0b10011, 0b1};
}

class AIE4__instr96__vec1__st__lda<dag slot_ins>
 : AIE4_instr96_Composite<slot_ins>
{
 // Base Slots
 bits<26> vec1;
 bits<22> st;
 bits<23> lda;
 // Intermediate fields
 bits<92> inst_lda_st_vec1;
 // Hierarchical definition
 let instr96 = {inst_lda_st_vec1};
 let inst_lda_st_vec1 = {vec1, 0b0000000000000000, st, 0b0, lda, 0b0000};
}

class AIE4__instr96__vec1__alu__lda<dag slot_ins>
 : AIE4_instr96_Composite<slot_ins>
{
 // Base Slots
 bits<26> vec1;
 bits<21> alu;
 bits<23> lda;
 // Intermediate fields
 bits<92> inst_lda_alu_vec1;
 // Hierarchical definition
 let instr96 = {inst_lda_alu_vec1};
 let inst_lda_alu_vec1 = {vec1, 0b00000000000000000, alu, 0b0, lda, 0b0001};
}

class AIE4__instr96__vec1__st__mv<dag slot_ins>
 : AIE4_instr96_Composite<slot_ins>
{
 // Base Slots
 bits<26> vec1;
 bits<22> st;
 bits<23> mv;
 // Intermediate fields
 bits<92> inst_st_mv_vec1;
 // Hierarchical definition
 let instr96 = {inst_st_mv_vec1};
 let inst_st_mv_vec1 = {vec1, 0b0000000000000000, st, mv, 0b00010};
}

class AIE4__instr96__vec1__lng<dag slot_ins>
 : AIE4_instr96_Composite<slot_ins>
{
 // Base Slots
 bits<26> vec1;
 bits<42> lng;
 // Intermediate fields
 bits<92> inst_alu_mv_vec1;
 // Hierarchical definition
 let instr96 = {inst_alu_mv_vec1};
 let inst_alu_mv_vec1 = {vec1, 0b00000000000000000, lng, 0b000, 0b0011};
}

class AIE4__instr96__vec1__alu__mv<dag slot_ins>
 : AIE4_instr96_Composite<slot_ins>
{
 // Base Slots
 bits<26> vec1;
 bits<21> alu;
 bits<23> mv;
 // Intermediate fields
 bits<92> inst_alu_mv_vec1;
 // Hierarchical definition
 let instr96 = {inst_alu_mv_vec1};
 let inst_alu_mv_vec1 = {vec1, 0b00000000000000000, alu, mv, 0b1, 0b0011};
}

class AIE4__instr96__lda__ldb__alu__st<dag slot_ins>
 : AIE4_instr96_Composite<slot_ins>
{
 // Base Slots
 bits<23> lda;
 bits<19> ldb;
 bits<21> alu;
 bits<22> st;
 // Intermediate fields
 bits<92> inst_lda_ldb_st_alu;
 // Hierarchical definition
 let instr96 = {inst_lda_ldb_st_alu};
 let inst_lda_ldb_st_alu = {lda, ldb, 0b0, alu, 0b0, st, 0b0, 0b0100};
}

class AIE4__instr96__lda__ldb__mv__st<dag slot_ins>
 : AIE4_instr96_Composite<slot_ins>
{
 // Base Slots
 bits<23> lda;
 bits<19> ldb;
 bits<23> mv;
 bits<22> st;
 // Intermediate fields
 bits<92> inst_lda_ldb_st_mv;
 // Hierarchical definition
 let instr96 = {inst_lda_ldb_st_mv};
 let inst_lda_ldb_st_mv = {lda, ldb, mv, st, 0b0, 0b0101};
}

class AIE4__instr96__lda__ldb__st__vec2<dag slot_ins>
 : AIE4_instr96_Composite<slot_ins>
{
 // Base Slots
 bits<23> lda;
 bits<19> ldb;
 bits<22> st;
 bits<23> vec2;
 // Intermediate fields
 bits<92> inst_lda_ldb_st_vec2;
 // Hierarchical definition
 let instr96 = {inst_lda_ldb_st_vec2};
 let inst_lda_ldb_st_vec2 = {lda, ldb, st, 0b0, vec2, 0b0110};
}

class AIE4__instr96__lda__ldb__lng<dag slot_ins>
 : AIE4_instr96_Composite<slot_ins>
{
 // Base Slots
 bits<23> lda;
 bits<19> ldb;
 bits<42> lng;
 // Intermediate fields
 bits<92> inst_lda_ldb_alu_mv;
 // Hierarchical definition
 let instr96 = {inst_lda_ldb_alu_mv};
 let inst_lda_ldb_alu_mv = {lda, ldb, 0b0, lng, 0b000, 0b0111};
}

class AIE4__instr96__lda__ldb__alu__mv<dag slot_ins>
 : AIE4_instr96_Composite<slot_ins>
{
 // Base Slots
 bits<23> lda;
 bits<19> ldb;
 bits<21> alu;
 bits<23> mv;
 // Intermediate fields
 bits<92> inst_lda_ldb_alu_mv;
 // Hierarchical definition
 let instr96 = {inst_lda_ldb_alu_mv};
 let inst_lda_ldb_alu_mv = {lda, ldb, 0b0, alu, mv, 0b1, 0b0111};
}

class AIE4__instr96__lda__ldb__alu__vec2<dag slot_ins>
 : AIE4_instr96_Composite<slot_ins>
{
 // Base Slots
 bits<23> lda;
 bits<19> ldb;
 bits<21> alu;
 bits<23> vec2;
 // Intermediate fields
 bits<92> inst_lda_ldb_alu_vec2;
 // Hierarchical definition
 let instr96 = {inst_lda_ldb_alu_vec2};
 let inst_lda_ldb_alu_vec2 = {lda, ldb, 0b0, alu, 0b0, vec2, 0b1000};
}

class AIE4__instr96__lda__ldb__mv__vec2<dag slot_ins>
 : AIE4_instr96_Composite<slot_ins>
{
 // Base Slots
 bits<23> lda;
 bits<19> ldb;
 bits<23> mv;
 bits<23> vec2;
 // Intermediate fields
 bits<92> inst_lda_ldb_mv_vec2;
 // Hierarchical definition
 let instr96 = {inst_lda_ldb_mv_vec2};
 let inst_lda_ldb_mv_vec2 = {lda, ldb, mv, vec2, 0b1001};
}

class AIE4__instr96__st__ldb__lng<dag slot_ins>
 : AIE4_instr96_Composite<slot_ins>
{
 // Base Slots
 bits<22> st;
 bits<19> ldb;
 bits<42> lng;
 // Intermediate fields
 bits<92> inst_ldb_st_alu_mv;
 // Hierarchical definition
 let instr96 = {inst_ldb_st_alu_mv};
 let inst_ldb_st_alu_mv = {st, 0b0, ldb, 0b0, lng, 0b000, 0b1010};
}

class AIE4__instr96__st__ldb__alu__mv<dag slot_ins>
 : AIE4_instr96_Composite<slot_ins>
{
 // Base Slots
 bits<22> st;
 bits<19> ldb;
 bits<21> alu;
 bits<23> mv;
 // Intermediate fields
 bits<92> inst_ldb_st_alu_mv;
 // Hierarchical definition
 let instr96 = {inst_ldb_st_alu_mv};
 let inst_ldb_st_alu_mv = {st, 0b0, ldb, 0b0, alu, mv, 0b1, 0b1010};
}

class AIE4__instr96__st__ldb__alu__vec2<dag slot_ins>
 : AIE4_instr96_Composite<slot_ins>
{
 // Base Slots
 bits<22> st;
 bits<19> ldb;
 bits<21> alu;
 bits<23> vec2;
 // Intermediate fields
 bits<92> inst_ldb_st_alu_vec2;
 // Hierarchical definition
 let instr96 = {inst_ldb_st_alu_vec2};
 let inst_ldb_st_alu_vec2 = {st, 0b0, ldb, 0b0, alu, 0b0, vec2, 0b1110};
}

class AIE4__instr96__st__ldb__mv__vec2<dag slot_ins>
 : AIE4_instr96_Composite<slot_ins>
{
 // Base Slots
 bits<22> st;
 bits<19> ldb;
 bits<23> mv;
 bits<23> vec2;
 // Intermediate fields
 bits<92> inst_ldb_st_mv_vec2;
 // Hierarchical definition
 let instr96 = {inst_ldb_st_mv_vec2};
 let inst_ldb_st_mv_vec2 = {st, 0b0, ldb, mv, vec2, 0b1100};
}

class AIE4__instr96__vec2__ldb__lng<dag slot_ins>
 : AIE4_instr96_Composite<slot_ins>
{
 // Base Slots
 bits<23> vec2;
 bits<19> ldb;
 bits<42> lng;
 // Intermediate fields
 bits<92> inst_ldb_alu_mv_vec2;
 // Hierarchical definition
 let instr96 = {inst_ldb_alu_mv_vec2};
 let inst_ldb_alu_mv_vec2 = {vec2, ldb, 0b0, lng, 0b000, 0b1101};
}

class AIE4__instr96__vec2__ldb__alu__mv<dag slot_ins>
 : AIE4_instr96_Composite<slot_ins>
{
 // Base Slots
 bits<23> vec2;
 bits<19> ldb;
 bits<21> alu;
 bits<23> mv;
 // Intermediate fields
 bits<92> inst_ldb_alu_mv_vec2;
 // Hierarchical definition
 let instr96 = {inst_ldb_alu_mv_vec2};
 let inst_ldb_alu_mv_vec2 = {vec2, ldb, 0b0, alu, mv, 0b1, 0b1101};
}

class AIE4__instr112__lda__ldb__st__vec1<dag slot_ins>
 : AIE4_instr112_Composite<slot_ins>
{
 // Base Slots
 bits<23> lda;
 bits<19> ldb;
 bits<22> st;
 bits<26> vec1;
 // Intermediate fields
 bits<108> inst_lda_ldb_st_vec1;
 // Hierarchical definition
 let instr112 = {inst_lda_ldb_st_vec1};
 let inst_lda_ldb_st_vec1 = {lda, ldb, 0b000, st, 0b00, vec1, 0b0000, 0b00000, 0b0101};
}

class AIE4__instr112__lda__ldb__alu__vec1<dag slot_ins>
 : AIE4_instr112_Composite<slot_ins>
{
 // Base Slots
 bits<23> lda;
 bits<19> ldb;
 bits<21> alu;
 bits<26> vec1;
 // Intermediate fields
 bits<108> inst_lda_ldb_alu_vec1;
 // Hierarchical definition
 let instr112 = {inst_lda_ldb_alu_vec1};
 let inst_lda_ldb_alu_vec1 = {lda, ldb, 0b000, alu, 0b000, vec1, 0b0000, 0b00001, 0b0101};
}

class AIE4__instr112__lda__ldb__mv__vec1<dag slot_ins>
 : AIE4_instr112_Composite<slot_ins>
{
 // Base Slots
 bits<23> lda;
 bits<19> ldb;
 bits<23> mv;
 bits<26> vec1;
 // Intermediate fields
 bits<108> inst_lda_ldb_mv_vec1;
 // Hierarchical definition
 let instr112 = {inst_lda_ldb_mv_vec1};
 let inst_lda_ldb_mv_vec1 = {lda, ldb, 0b000, mv, 0b0, vec1, 0b0000, 0b00010, 0b0101};
}

class AIE4__instr112__lda__lng__st<dag slot_ins>
 : AIE4_instr112_Composite<slot_ins>
{
 // Base Slots
 bits<23> lda;
 bits<42> lng;
 bits<22> st;
 // Intermediate fields
 bits<108> inst_lda_st_alu_mv;
 // Hierarchical definition
 let instr112 = {inst_lda_st_alu_mv};
 let inst_lda_st_alu_mv = {lda, 0b0, lng, 0b000, st, 0b0000, 0b0000, 0b00011, 0b0101};
}

class AIE4__instr112__lda__alu__mv__st<dag slot_ins>
 : AIE4_instr112_Composite<slot_ins>
{
 // Base Slots
 bits<23> lda;
 bits<21> alu;
 bits<23> mv;
 bits<22> st;
 // Intermediate fields
 bits<108> inst_lda_st_alu_mv;
 // Hierarchical definition
 let instr112 = {inst_lda_st_alu_mv};
 let inst_lda_st_alu_mv = {lda, 0b0, alu, mv, 0b1, st, 0b0000, 0b0000, 0b00011, 0b0101};
}

class AIE4__instr112__lda__alu__st__vec1<dag slot_ins>
 : AIE4_instr112_Composite<slot_ins>
{
 // Base Slots
 bits<23> lda;
 bits<21> alu;
 bits<22> st;
 bits<26> vec1;
 // Intermediate fields
 bits<108> inst_lda_st_alu_vec1;
 // Hierarchical definition
 let instr112 = {inst_lda_st_alu_vec1};
 let inst_lda_st_alu_vec1 = {lda, 0b0, alu, st, 0b00, vec1, 0b0000, 0b00100, 0b0101};
}

class AIE4__instr112__lda__alu__st__vec2<dag slot_ins>
 : AIE4_instr112_Composite<slot_ins>
{
 // Base Slots
 bits<23> lda;
 bits<21> alu;
 bits<22> st;
 bits<23> vec2;
 // Intermediate fields
 bits<108> inst_lda_st_alu_vec2;
 // Hierarchical definition
 let instr112 = {inst_lda_st_alu_vec2};
 let inst_lda_st_alu_vec2 = {lda, 0b0, alu, st, 0b00000, vec2, 0b0000, 0b00101, 0b0101};
}

class AIE4__instr112__lda__lng__vec1<dag slot_ins>
 : AIE4_instr112_Composite<slot_ins>
{
 // Base Slots
 bits<23> lda;
 bits<42> lng;
 bits<26> vec1;
 // Intermediate fields
 bits<108> inst_lda_alu_mv_vec1;
 // Hierarchical definition
 let instr112 = {inst_lda_alu_mv_vec1};
 let inst_lda_alu_mv_vec1 = {lda, 0b0, lng, 0b000, vec1, 0b0000, 0b00110, 0b0101};
}

class AIE4__instr112__lda__alu__mv__vec1<dag slot_ins>
 : AIE4_instr112_Composite<slot_ins>
{
 // Base Slots
 bits<23> lda;
 bits<21> alu;
 bits<23> mv;
 bits<26> vec1;
 // Intermediate fields
 bits<108> inst_lda_alu_mv_vec1;
 // Hierarchical definition
 let instr112 = {inst_lda_alu_mv_vec1};
 let inst_lda_alu_mv_vec1 = {lda, 0b0, alu, mv, 0b1, vec1, 0b0000, 0b00110, 0b0101};
}

class AIE4__instr112__lda__lng__vec2<dag slot_ins>
 : AIE4_instr112_Composite<slot_ins>
{
 // Base Slots
 bits<23> lda;
 bits<42> lng;
 bits<23> vec2;
 // Intermediate fields
 bits<108> inst_lda_alu_mv_vec2;
 // Hierarchical definition
 let instr112 = {inst_lda_alu_mv_vec2};
 let inst_lda_alu_mv_vec2 = {lda, 0b0, lng, 0b000, 0b000, vec2, 0b0000, 0b00111, 0b0101};
}

class AIE4__instr112__lda__alu__mv__vec2<dag slot_ins>
 : AIE4_instr112_Composite<slot_ins>
{
 // Base Slots
 bits<23> lda;
 bits<21> alu;
 bits<23> mv;
 bits<23> vec2;
 // Intermediate fields
 bits<108> inst_lda_alu_mv_vec2;
 // Hierarchical definition
 let instr112 = {inst_lda_alu_mv_vec2};
 let inst_lda_alu_mv_vec2 = {lda, 0b0, alu, mv, 0b1, 0b000, vec2, 0b0000, 0b00111, 0b0101};
}

class AIE4__instr112__ldb__alu__st__vec1<dag slot_ins>
 : AIE4_instr112_Composite<slot_ins>
{
 // Base Slots
 bits<19> ldb;
 bits<21> alu;
 bits<22> st;
 bits<26> vec1;
 // Intermediate fields
 bits<108> inst_ldb_st_alu_vec1;
 // Hierarchical definition
 let instr112 = {inst_ldb_st_alu_vec1};
 let inst_ldb_st_alu_vec1 = {ldb, 0b00000, alu, st, 0b00, vec1, 0b0000, 0b01000, 0b0101};
}

class AIE4__instr112__st__ldb__mv__vec1<dag slot_ins>
 : AIE4_instr112_Composite<slot_ins>
{
 // Base Slots
 bits<22> st;
 bits<19> ldb;
 bits<23> mv;
 bits<26> vec1;
 // Intermediate fields
 bits<108> inst_ldb_st_mv_vec1;
 // Hierarchical definition
 let instr112 = {inst_ldb_st_mv_vec1};
 let inst_ldb_st_mv_vec1 = {st, 0b0, ldb, 0b000, mv, 0b0, vec1, 0b0000, 0b01011, 0b0101};
}

class AIE4__instr112__ldb__lng__vec1<dag slot_ins>
 : AIE4_instr112_Composite<slot_ins>
{
 // Base Slots
 bits<19> ldb;
 bits<42> lng;
 bits<26> vec1;
 // Intermediate fields
 bits<108> inst_ldb_alu_mv_vec1;
 // Hierarchical definition
 let instr112 = {inst_ldb_alu_mv_vec1};
 let inst_ldb_alu_mv_vec1 = {ldb, 0b00000, lng, 0b000, vec1, 0b0000, 0b01100, 0b0101};
}

class AIE4__instr112__ldb__alu__mv__vec1<dag slot_ins>
 : AIE4_instr112_Composite<slot_ins>
{
 // Base Slots
 bits<19> ldb;
 bits<21> alu;
 bits<23> mv;
 bits<26> vec1;
 // Intermediate fields
 bits<108> inst_ldb_alu_mv_vec1;
 // Hierarchical definition
 let instr112 = {inst_ldb_alu_mv_vec1};
 let inst_ldb_alu_mv_vec1 = {ldb, 0b00000, alu, mv, 0b1, vec1, 0b0000, 0b01100, 0b0101};
}

class AIE4__instr112__vec2__ldb__mv__vec1<dag slot_ins>
 : AIE4_instr112_Composite<slot_ins>
{
 // Base Slots
 bits<23> vec2;
 bits<19> ldb;
 bits<23> mv;
 bits<26> vec1;
 // Intermediate fields
 bits<108> inst_ldb_mv_vec1_vec2;
 // Hierarchical definition
 let instr112 = {inst_ldb_mv_vec1_vec2};
 let inst_ldb_mv_vec1_vec2 = {vec2, ldb, 0b000, mv, 0b0, vec1, 0b0000, 0b01101, 0b0101};
}

class AIE4__instr112__st__lng__vec1<dag slot_ins>
 : AIE4_instr112_Composite<slot_ins>
{
 // Base Slots
 bits<22> st;
 bits<42> lng;
 bits<26> vec1;
 // Intermediate fields
 bits<108> inst_st_alu_mv_vec1;
 // Hierarchical definition
 let instr112 = {inst_st_alu_mv_vec1};
 let inst_st_alu_mv_vec1 = {st, 0b00, lng, 0b000, vec1, 0b0000, 0b01110, 0b0101};
}

class AIE4__instr112__st__alu__mv__vec1<dag slot_ins>
 : AIE4_instr112_Composite<slot_ins>
{
 // Base Slots
 bits<22> st;
 bits<21> alu;
 bits<23> mv;
 bits<26> vec1;
 // Intermediate fields
 bits<108> inst_st_alu_mv_vec1;
 // Hierarchical definition
 let instr112 = {inst_st_alu_mv_vec1};
 let inst_st_alu_mv_vec1 = {st, 0b00, alu, mv, 0b1, vec1, 0b0000, 0b01110, 0b0101};
}

class AIE4__instr112__st__lng__vec2<dag slot_ins>
 : AIE4_instr112_Composite<slot_ins>
{
 // Base Slots
 bits<22> st;
 bits<42> lng;
 bits<23> vec2;
 // Intermediate fields
 bits<108> inst_st_alu_mv_vec2;
 // Hierarchical definition
 let instr112 = {inst_st_alu_mv_vec2};
 let inst_st_alu_mv_vec2 = {st, 0b00, lng, 0b000, 0b000, vec2, 0b0000, 0b01111, 0b0101};
}

class AIE4__instr112__st__alu__mv__vec2<dag slot_ins>
 : AIE4_instr112_Composite<slot_ins>
{
 // Base Slots
 bits<22> st;
 bits<21> alu;
 bits<23> mv;
 bits<23> vec2;
 // Intermediate fields
 bits<108> inst_st_alu_mv_vec2;
 // Hierarchical definition
 let instr112 = {inst_st_alu_mv_vec2};
 let inst_st_alu_mv_vec2 = {st, 0b00, alu, mv, 0b1, 0b000, vec2, 0b0000, 0b01111, 0b0101};
}

class AIE4__instr112__st__alu__vec1__vec2<dag slot_ins>
 : AIE4_instr112_Composite<slot_ins>
{
 // Base Slots
 bits<22> st;
 bits<21> alu;
 bits<26> vec1;
 bits<23> vec2;
 // Intermediate fields
 bits<108> inst_st_alu_vec1_vec2;
 // Hierarchical definition
 let instr112 = {inst_st_alu_vec1_vec2};
 let inst_st_alu_vec1_vec2 = {st, 0b00, alu, vec1, 0b0, vec2, 0b0000, 0b10000, 0b0101};
}

class AIE4__instr112__st__vec2__mv__vec1<dag slot_ins>
 : AIE4_instr112_Composite<slot_ins>
{
 // Base Slots
 bits<22> st;
 bits<23> vec2;
 bits<23> mv;
 bits<26> vec1;
 // Intermediate fields
 bits<108> inst_st_mv_vec1_vec2;
 // Hierarchical definition
 let instr112 = {inst_st_mv_vec1_vec2};
 let inst_st_mv_vec1_vec2 = {st, vec2, mv, 0b0, vec1, 0b0000, 0b10001, 0b0101};
}

class AIE4__instr112__vec2__lng__vec1<dag slot_ins>
 : AIE4_instr112_Composite<slot_ins>
{
 // Base Slots
 bits<23> vec2;
 bits<42> lng;
 bits<26> vec1;
 // Intermediate fields
 bits<108> inst_alu_mv_vec1_vec2;
 // Hierarchical definition
 let instr112 = {inst_alu_mv_vec1_vec2};
 let inst_alu_mv_vec1_vec2 = {vec2, 0b0, lng, 0b000, vec1, 0b0000, 0b10010, 0b0101};
}

class AIE4__instr112__vec2__alu__mv__vec1<dag slot_ins>
 : AIE4_instr112_Composite<slot_ins>
{
 // Base Slots
 bits<23> vec2;
 bits<21> alu;
 bits<23> mv;
 bits<26> vec1;
 // Intermediate fields
 bits<108> inst_alu_mv_vec1_vec2;
 // Hierarchical definition
 let instr112 = {inst_alu_mv_vec1_vec2};
 let inst_alu_mv_vec1_vec2 = {vec2, 0b0, alu, mv, 0b1, vec1, 0b0000, 0b10010, 0b0101};
}

class AIE4__instr128__lda__lng__ldb__st<dag slot_ins>
 : AIE4_instr128_Composite<slot_ins>
{
 // Base Slots
 bits<23> lda;
 bits<42> lng;
 bits<19> ldb;
 bits<22> st;
 // Intermediate fields
 bits<124> inst_lda_ldb_st_alu_mv;
 // Hierarchical definition
 let instr128 = {inst_lda_ldb_st_alu_mv};
 let inst_lda_ldb_st_alu_mv = {lda, 0b0, lng, 0b000, ldb, 0b0000000, st, 0b0, 0b0, 0b00000};
}

class AIE4__instr128__lda__alu__mv__ldb__st<dag slot_ins>
 : AIE4_instr128_Composite<slot_ins>
{
 // Base Slots
 bits<23> lda;
 bits<21> alu;
 bits<23> mv;
 bits<19> ldb;
 bits<22> st;
 // Intermediate fields
 bits<124> inst_lda_ldb_st_alu_mv;
 // Hierarchical definition
 let instr128 = {inst_lda_ldb_st_alu_mv};
 let inst_lda_ldb_st_alu_mv = {lda, 0b0, alu, mv, 0b1, ldb, 0b0000000, st, 0b0, 0b0, 0b00000};
}

class AIE4__instr128__lda__ldb__alu__vec1__st<dag slot_ins>
 : AIE4_instr128_Composite<slot_ins>
{
 // Base Slots
 bits<23> lda;
 bits<19> ldb;
 bits<21> alu;
 bits<26> vec1;
 bits<22> st;
 // Intermediate fields
 bits<124> inst_lda_ldb_st_alu_vec1;
 // Hierarchical definition
 let instr128 = {inst_lda_ldb_st_alu_vec1};
 let inst_lda_ldb_st_alu_vec1 = {lda, ldb, 0b000, alu, 0b000, vec1, st, 0b0, 0b0, 0b00001};
}

class AIE4__instr128__lda__ldb__alu__st__vec2<dag slot_ins>
 : AIE4_instr128_Composite<slot_ins>
{
 // Base Slots
 bits<23> lda;
 bits<19> ldb;
 bits<21> alu;
 bits<22> st;
 bits<23> vec2;
 // Intermediate fields
 bits<124> inst_lda_ldb_st_alu_vec2;
 // Hierarchical definition
 let instr128 = {inst_lda_ldb_st_alu_vec2};
 let inst_lda_ldb_st_alu_vec2 = {lda, ldb, 0b000, alu, 0b000, st, 0b0000, vec2, 0b0, 0b00010};
}

class AIE4__instr128__lda__ldb__mv__vec1__st<dag slot_ins>
 : AIE4_instr128_Composite<slot_ins>
{
 // Base Slots
 bits<23> lda;
 bits<19> ldb;
 bits<23> mv;
 bits<26> vec1;
 bits<22> st;
 // Intermediate fields
 bits<124> inst_lda_ldb_st_mv_vec1;
 // Hierarchical definition
 let instr128 = {inst_lda_ldb_st_mv_vec1};
 let inst_lda_ldb_st_mv_vec1 = {lda, ldb, 0b000, mv, 0b0, vec1, st, 0b0, 0b0, 0b00011};
}

class AIE4__instr128__lda__ldb__mv__st__vec2<dag slot_ins>
 : AIE4_instr128_Composite<slot_ins>
{
 // Base Slots
 bits<23> lda;
 bits<19> ldb;
 bits<23> mv;
 bits<22> st;
 bits<23> vec2;
 // Intermediate fields
 bits<124> inst_lda_ldb_st_mv_vec2;
 // Hierarchical definition
 let instr128 = {inst_lda_ldb_st_mv_vec2};
 let inst_lda_ldb_st_mv_vec2 = {lda, ldb, 0b000, mv, 0b0, st, 0b0000, vec2, 0b0, 0b00100};
}

class AIE4__instr128__lda__ldb__st__vec1__vec2<dag slot_ins>
 : AIE4_instr128_Composite<slot_ins>
{
 // Base Slots
 bits<23> lda;
 bits<19> ldb;
 bits<22> st;
 bits<26> vec1;
 bits<23> vec2;
 // Intermediate fields
 bits<124> inst_lda_ldb_st_vec1_vec2;
 // Hierarchical definition
 let instr128 = {inst_lda_ldb_st_vec1_vec2};
 let inst_lda_ldb_st_vec1_vec2 = {lda, ldb, 0b000, st, 0b00, vec1, vec2, 0b0, 0b00101};
}

class AIE4__instr128__lda__lng__ldb__vec1<dag slot_ins>
 : AIE4_instr128_Composite<slot_ins>
{
 // Base Slots
 bits<23> lda;
 bits<42> lng;
 bits<19> ldb;
 bits<26> vec1;
 // Intermediate fields
 bits<124> inst_lda_ldb_alu_mv_vec1;
 // Hierarchical definition
 let instr128 = {inst_lda_ldb_alu_mv_vec1};
 let inst_lda_ldb_alu_mv_vec1 = {lda, 0b0, lng, 0b000, ldb, 0b000, vec1, 0b0, 0b0, 0b00110};
}

class AIE4__instr128__lda__alu__mv__ldb__vec1<dag slot_ins>
 : AIE4_instr128_Composite<slot_ins>
{
 // Base Slots
 bits<23> lda;
 bits<21> alu;
 bits<23> mv;
 bits<19> ldb;
 bits<26> vec1;
 // Intermediate fields
 bits<124> inst_lda_ldb_alu_mv_vec1;
 // Hierarchical definition
 let instr128 = {inst_lda_ldb_alu_mv_vec1};
 let inst_lda_ldb_alu_mv_vec1 = {lda, 0b0, alu, mv, 0b1, ldb, 0b000, vec1, 0b0, 0b0, 0b00110};
}

class AIE4__instr128__lda__lng__ldb__vec2<dag slot_ins>
 : AIE4_instr128_Composite<slot_ins>
{
 // Base Slots
 bits<23> lda;
 bits<42> lng;
 bits<19> ldb;
 bits<23> vec2;
 // Intermediate fields
 bits<124> inst_lda_ldb_alu_mv_vec2;
 // Hierarchical definition
 let instr128 = {inst_lda_ldb_alu_mv_vec2};
 let inst_lda_ldb_alu_mv_vec2 = {lda, 0b0, lng, 0b000, ldb, 0b0000000, vec2, 0b0, 0b00111};
}

class AIE4__instr128__lda__alu__mv__ldb__vec2<dag slot_ins>
 : AIE4_instr128_Composite<slot_ins>
{
 // Base Slots
 bits<23> lda;
 bits<21> alu;
 bits<23> mv;
 bits<19> ldb;
 bits<23> vec2;
 // Intermediate fields
 bits<124> inst_lda_ldb_alu_mv_vec2;
 // Hierarchical definition
 let instr128 = {inst_lda_ldb_alu_mv_vec2};
 let inst_lda_ldb_alu_mv_vec2 = {lda, 0b0, alu, mv, 0b1, ldb, 0b0000000, vec2, 0b0, 0b00111};
}

class AIE4__instr128__lda__ldb__mv__vec1__vec2<dag slot_ins>
 : AIE4_instr128_Composite<slot_ins>
{
 // Base Slots
 bits<23> lda;
 bits<19> ldb;
 bits<23> mv;
 bits<26> vec1;
 bits<23> vec2;
 // Intermediate fields
 bits<124> inst_lda_ldb_mv_vec1_vec2;
 // Hierarchical definition
 let instr128 = {inst_lda_ldb_mv_vec1_vec2};
 let inst_lda_ldb_mv_vec1_vec2 = {lda, ldb, 0b00, mv, 0b00, vec1, vec2, 0b0, 0b01000};
}

class AIE4__instr128__lda__lng__vec1__st<dag slot_ins>
 : AIE4_instr128_Composite<slot_ins>
{
 // Base Slots
 bits<23> lda;
 bits<42> lng;
 bits<26> vec1;
 bits<22> st;
 // Intermediate fields
 bits<124> inst_lda_st_alu_mv_vec1;
 // Hierarchical definition
 let instr128 = {inst_lda_st_alu_mv_vec1};
 let inst_lda_st_alu_mv_vec1 = {lda, 0b0, lng, 0b000, vec1, st, 0b0, 0b0, 0b01001};
}

class AIE4__instr128__lda__alu__mv__vec1__st<dag slot_ins>
 : AIE4_instr128_Composite<slot_ins>
{
 // Base Slots
 bits<23> lda;
 bits<21> alu;
 bits<23> mv;
 bits<26> vec1;
 bits<22> st;
 // Intermediate fields
 bits<124> inst_lda_st_alu_mv_vec1;
 // Hierarchical definition
 let instr128 = {inst_lda_st_alu_mv_vec1};
 let inst_lda_st_alu_mv_vec1 = {lda, 0b0, alu, mv, 0b1, vec1, st, 0b0, 0b0, 0b01001};
}

class AIE4__instr128__lda__lng__st__vec2<dag slot_ins>
 : AIE4_instr128_Composite<slot_ins>
{
 // Base Slots
 bits<23> lda;
 bits<42> lng;
 bits<22> st;
 bits<23> vec2;
 // Intermediate fields
 bits<124> inst_lda_st_alu_mv_vec2;
 // Hierarchical definition
 let instr128 = {inst_lda_st_alu_mv_vec2};
 let inst_lda_st_alu_mv_vec2 = {lda, 0b0, lng, 0b000, st, 0b0000, vec2, 0b0, 0b01010};
}

class AIE4__instr128__lda__alu__mv__st__vec2<dag slot_ins>
 : AIE4_instr128_Composite<slot_ins>
{
 // Base Slots
 bits<23> lda;
 bits<21> alu;
 bits<23> mv;
 bits<22> st;
 bits<23> vec2;
 // Intermediate fields
 bits<124> inst_lda_st_alu_mv_vec2;
 // Hierarchical definition
 let instr128 = {inst_lda_st_alu_mv_vec2};
 let inst_lda_st_alu_mv_vec2 = {lda, 0b0, alu, mv, 0b1, st, 0b0000, vec2, 0b0, 0b01010};
}

class AIE4__instr128__lda__lng__vec1__vec2<dag slot_ins>
 : AIE4_instr128_Composite<slot_ins>
{
 // Base Slots
 bits<23> lda;
 bits<42> lng;
 bits<26> vec1;
 bits<23> vec2;
 // Intermediate fields
 bits<124> inst_lda_alu_mv_vec1_vec2;
 // Hierarchical definition
 let instr128 = {inst_lda_alu_mv_vec1_vec2};
 let inst_lda_alu_mv_vec1_vec2 = {lda, 0b0, lng, 0b000, vec1, vec2, 0b0, 0b01011};
}

class AIE4__instr128__lda__alu__mv__vec1__vec2<dag slot_ins>
 : AIE4_instr128_Composite<slot_ins>
{
 // Base Slots
 bits<23> lda;
 bits<21> alu;
 bits<23> mv;
 bits<26> vec1;
 bits<23> vec2;
 // Intermediate fields
 bits<124> inst_lda_alu_mv_vec1_vec2;
 // Hierarchical definition
 let instr128 = {inst_lda_alu_mv_vec1_vec2};
 let inst_lda_alu_mv_vec1_vec2 = {lda, 0b0, alu, mv, 0b1, vec1, vec2, 0b0, 0b01011};
}

class AIE4__instr128__st__lng__ldb__vec1<dag slot_ins>
 : AIE4_instr128_Composite<slot_ins>
{
 // Base Slots
 bits<22> st;
 bits<42> lng;
 bits<19> ldb;
 bits<26> vec1;
 // Intermediate fields
 bits<124> inst_ldb_st_alu_mv_vec1;
 // Hierarchical definition
 let instr128 = {inst_ldb_st_alu_mv_vec1};
 let inst_ldb_st_alu_mv_vec1 = {st, 0b00, lng, 0b000, ldb, 0b000, vec1, 0b0, 0b0, 0b01100};
}

class AIE4__instr128__st__alu__mv__ldb__vec1<dag slot_ins>
 : AIE4_instr128_Composite<slot_ins>
{
 // Base Slots
 bits<22> st;
 bits<21> alu;
 bits<23> mv;
 bits<19> ldb;
 bits<26> vec1;
 // Intermediate fields
 bits<124> inst_ldb_st_alu_mv_vec1;
 // Hierarchical definition
 let instr128 = {inst_ldb_st_alu_mv_vec1};
 let inst_ldb_st_alu_mv_vec1 = {st, 0b00, alu, mv, 0b1, ldb, 0b000, vec1, 0b0, 0b0, 0b01100};
}

class AIE4__instr128__st__lng__ldb__vec2<dag slot_ins>
 : AIE4_instr128_Composite<slot_ins>
{
 // Base Slots
 bits<22> st;
 bits<42> lng;
 bits<19> ldb;
 bits<23> vec2;
 // Intermediate fields
 bits<124> inst_ldb_st_alu_mv_vec2;
 // Hierarchical definition
 let instr128 = {inst_ldb_st_alu_mv_vec2};
 let inst_ldb_st_alu_mv_vec2 = {st, 0b00, lng, 0b000, ldb, 0b0000000, vec2, 0b0, 0b01101};
}

class AIE4__instr128__st__alu__mv__ldb__vec2<dag slot_ins>
 : AIE4_instr128_Composite<slot_ins>
{
 // Base Slots
 bits<22> st;
 bits<21> alu;
 bits<23> mv;
 bits<19> ldb;
 bits<23> vec2;
 // Intermediate fields
 bits<124> inst_ldb_st_alu_mv_vec2;
 // Hierarchical definition
 let instr128 = {inst_ldb_st_alu_mv_vec2};
 let inst_ldb_st_alu_mv_vec2 = {st, 0b00, alu, mv, 0b1, ldb, 0b0000000, vec2, 0b0, 0b01101};
}

class AIE4__instr128__st__ldb__alu__vec1__vec2<dag slot_ins>
 : AIE4_instr128_Composite<slot_ins>
{
 // Base Slots
 bits<22> st;
 bits<19> ldb;
 bits<21> alu;
 bits<26> vec1;
 bits<23> vec2;
 // Intermediate fields
 bits<124> inst_ldb_st_alu_vec1_vec2;
 // Hierarchical definition
 let instr128 = {inst_ldb_st_alu_vec1_vec2};
 let inst_ldb_st_alu_vec1_vec2 = {st, 0b0, ldb, 0b000, alu, 0b000, vec1, vec2, 0b0, 0b01110};
}

class AIE4__instr128__st__ldb__mv__vec1__vec2<dag slot_ins>
 : AIE4_instr128_Composite<slot_ins>
{
 // Base Slots
 bits<22> st;
 bits<19> ldb;
 bits<23> mv;
 bits<26> vec1;
 bits<23> vec2;
 // Intermediate fields
 bits<124> inst_ldb_st_mv_vec1_vec2;
 // Hierarchical definition
 let instr128 = {inst_ldb_st_mv_vec1_vec2};
 let inst_ldb_st_mv_vec1_vec2 = {st, 0b0, ldb, 0b000, mv, 0b0, vec1, vec2, 0b0, 0b01111};
}

class AIE4__instr128__ldb__lng__vec1__vec2<dag slot_ins>
 : AIE4_instr128_Composite<slot_ins>
{
 // Base Slots
 bits<19> ldb;
 bits<42> lng;
 bits<26> vec1;
 bits<23> vec2;
 // Intermediate fields
 bits<124> inst_ldb_alu_mv_vec1_vec2;
 // Hierarchical definition
 let instr128 = {inst_ldb_alu_mv_vec1_vec2};
 let inst_ldb_alu_mv_vec1_vec2 = {ldb, 0b0000, 0b0, lng, 0b000, vec1, vec2, 0b0, 0b10000};
}

class AIE4__instr128__ldb__alu__mv__vec1__vec2<dag slot_ins>
 : AIE4_instr128_Composite<slot_ins>
{
 // Base Slots
 bits<19> ldb;
 bits<21> alu;
 bits<23> mv;
 bits<26> vec1;
 bits<23> vec2;
 // Intermediate fields
 bits<124> inst_ldb_alu_mv_vec1_vec2;
 // Hierarchical definition
 let instr128 = {inst_ldb_alu_mv_vec1_vec2};
 let inst_ldb_alu_mv_vec1_vec2 = {ldb, 0b0000, 0b0, alu, mv, 0b1, vec1, vec2, 0b0, 0b10000};
}

class AIE4__instr128__st__lng__vec1__vec2<dag slot_ins>
 : AIE4_instr128_Composite<slot_ins>
{
 // Base Slots
 bits<22> st;
 bits<42> lng;
 bits<26> vec1;
 bits<23> vec2;
 // Intermediate fields
 bits<124> inst_st_alu_mv_vec1_vec2;
 // Hierarchical definition
 let instr128 = {inst_st_alu_mv_vec1_vec2};
 let inst_st_alu_mv_vec1_vec2 = {st, 0b00, lng, 0b000, vec1, vec2, 0b0, 0b10001};
}

class AIE4__instr128__st__alu__mv__vec1__vec2<dag slot_ins>
 : AIE4_instr128_Composite<slot_ins>
{
 // Base Slots
 bits<22> st;
 bits<21> alu;
 bits<23> mv;
 bits<26> vec1;
 bits<23> vec2;
 // Intermediate fields
 bits<124> inst_st_alu_mv_vec1_vec2;
 // Hierarchical definition
 let instr128 = {inst_st_alu_mv_vec1_vec2};
 let inst_st_alu_mv_vec1_vec2 = {st, 0b00, alu, mv, 0b1, vec1, vec2, 0b0, 0b10001};
}

class AIE4__instr144__lda__lng__st__ldb__vec1<dag slot_ins>
 : AIE4_instr144_Composite<slot_ins>
{
 // Base Slots
 bits<23> lda;
 bits<42> lng;
 bits<22> st;
 bits<19> ldb;
 bits<26> vec1;
 // Intermediate fields
 bits<140> inst_lda_ldb_st_alu_mv_vec1;
 // Hierarchical definition
 let instr144 = {inst_lda_ldb_st_alu_mv_vec1};
 let inst_lda_ldb_st_alu_mv_vec1 = {lda, 0b0, lng, 0b000, st, 0b0, ldb, vec1, 0b000};
}

class AIE4__instr144__lda__alu__mv__st__ldb__vec1<dag slot_ins>
 : AIE4_instr144_Composite<slot_ins>
{
 // Base Slots
 bits<23> lda;
 bits<21> alu;
 bits<23> mv;
 bits<22> st;
 bits<19> ldb;
 bits<26> vec1;
 // Intermediate fields
 bits<140> inst_lda_ldb_st_alu_mv_vec1;
 // Hierarchical definition
 let instr144 = {inst_lda_ldb_st_alu_mv_vec1};
 let inst_lda_ldb_st_alu_mv_vec1 = {lda, 0b0, alu, mv, 0b1, st, 0b0, ldb, vec1, 0b000};
}

class AIE4__instr144__lda__lng__vec2__ldb__st<dag slot_ins>
 : AIE4_instr144_Composite<slot_ins>
{
 // Base Slots
 bits<23> lda;
 bits<42> lng;
 bits<23> vec2;
 bits<19> ldb;
 bits<22> st;
 // Intermediate fields
 bits<140> inst_lda_ldb_st_alu_mv_vec2;
 // Hierarchical definition
 let instr144 = {inst_lda_ldb_st_alu_mv_vec2};
 let inst_lda_ldb_st_alu_mv_vec2 = {lda, 0b0, lng, 0b000, vec2, ldb, st, 0b0000001};
}

class AIE4__instr144__lda__alu__mv__vec2__ldb__st<dag slot_ins>
 : AIE4_instr144_Composite<slot_ins>
{
 // Base Slots
 bits<23> lda;
 bits<21> alu;
 bits<23> mv;
 bits<23> vec2;
 bits<19> ldb;
 bits<22> st;
 // Intermediate fields
 bits<140> inst_lda_ldb_st_alu_mv_vec2;
 // Hierarchical definition
 let instr144 = {inst_lda_ldb_st_alu_mv_vec2};
 let inst_lda_ldb_st_alu_mv_vec2 = {lda, 0b0, alu, mv, 0b1, vec2, ldb, st, 0b0000001};
}

class AIE4__instr144__lda__alu__st__vec2__ldb__vec1<dag slot_ins>
 : AIE4_instr144_Composite<slot_ins>
{
 // Base Slots
 bits<23> lda;
 bits<21> alu;
 bits<22> st;
 bits<23> vec2;
 bits<19> ldb;
 bits<26> vec1;
 // Intermediate fields
 bits<140> inst_lda_ldb_st_alu_vec1_vec2;
 // Hierarchical definition
 let instr144 = {inst_lda_ldb_st_alu_vec1_vec2};
 let inst_lda_ldb_st_alu_vec1_vec2 = {lda, 0b0, alu, st, 0b00, vec2, ldb, vec1, 0b010};
}

class AIE4__instr144__lda__st__mv__vec2__ldb__vec1<dag slot_ins>
 : AIE4_instr144_Composite<slot_ins>
{
 // Base Slots
 bits<23> lda;
 bits<22> st;
 bits<23> mv;
 bits<23> vec2;
 bits<19> ldb;
 bits<26> vec1;
 // Intermediate fields
 bits<140> inst_lda_ldb_st_mv_vec1_vec2;
 // Hierarchical definition
 let instr144 = {inst_lda_ldb_st_mv_vec1_vec2};
 let inst_lda_ldb_st_mv_vec1_vec2 = {lda, st, mv, 0b0, vec2, ldb, vec1, 0b011};
}

class AIE4__instr144__lda__lng__vec2__ldb__vec1<dag slot_ins>
 : AIE4_instr144_Composite<slot_ins>
{
 // Base Slots
 bits<23> lda;
 bits<42> lng;
 bits<23> vec2;
 bits<19> ldb;
 bits<26> vec1;
 // Intermediate fields
 bits<140> inst_lda_ldb_alu_mv_vec1_vec2;
 // Hierarchical definition
 let instr144 = {inst_lda_ldb_alu_mv_vec1_vec2};
 let inst_lda_ldb_alu_mv_vec1_vec2 = {lda, 0b0, lng, 0b000, vec2, ldb, vec1, 0b100};
}

class AIE4__instr144__lda__alu__mv__vec2__ldb__vec1<dag slot_ins>
 : AIE4_instr144_Composite<slot_ins>
{
 // Base Slots
 bits<23> lda;
 bits<21> alu;
 bits<23> mv;
 bits<23> vec2;
 bits<19> ldb;
 bits<26> vec1;
 // Intermediate fields
 bits<140> inst_lda_ldb_alu_mv_vec1_vec2;
 // Hierarchical definition
 let instr144 = {inst_lda_ldb_alu_mv_vec1_vec2};
 let inst_lda_ldb_alu_mv_vec1_vec2 = {lda, 0b0, alu, mv, 0b1, vec2, ldb, vec1, 0b100};
}

class AIE4__instr144__st__lng__vec2__ldb__vec1<dag slot_ins>
 : AIE4_instr144_Composite<slot_ins>
{
 // Base Slots
 bits<22> st;
 bits<42> lng;
 bits<23> vec2;
 bits<19> ldb;
 bits<26> vec1;
 // Intermediate fields
 bits<140> inst_ldb_st_alu_mv_vec1_vec2;
 // Hierarchical definition
 let instr144 = {inst_ldb_st_alu_mv_vec1_vec2};
 let inst_ldb_st_alu_mv_vec1_vec2 = {st, 0b00, lng, 0b000, vec2, ldb, vec1, 0b101};
}

class AIE4__instr144__st__alu__mv__vec2__ldb__vec1<dag slot_ins>
 : AIE4_instr144_Composite<slot_ins>
{
 // Base Slots
 bits<22> st;
 bits<21> alu;
 bits<23> mv;
 bits<23> vec2;
 bits<19> ldb;
 bits<26> vec1;
 // Intermediate fields
 bits<140> inst_ldb_st_alu_mv_vec1_vec2;
 // Hierarchical definition
 let instr144 = {inst_ldb_st_alu_mv_vec1_vec2};
 let inst_ldb_st_alu_mv_vec1_vec2 = {st, 0b00, alu, mv, 0b1, vec2, ldb, vec1, 0b101};
}

class AIE4__instr160__lda__ldb__st__lng__vec1__vec2<dag slot_ins>
 : AIE4_instr160_Composite<slot_ins>
{
 // Base Slots
 bits<23> lda;
 bits<19> ldb;
 bits<22> st;
 bits<42> lng;
 bits<26> vec1;
 bits<23> vec2;
 // Intermediate fields
 // Hierarchical definition
 let instr160 = {lda, ldb, st, lng, 0b000, vec1, vec2};
}

class AIE4__instr160__lda__ldb__st__alu__mv__vec1__vec2<dag slot_ins>
 : AIE4_instr160_Composite<slot_ins>
{
 // Base Slots
 bits<23> lda;
 bits<19> ldb;
 bits<22> st;
 bits<21> alu;
 bits<23> mv;
 bits<26> vec1;
 bits<23> vec2;
 // Intermediate fields
 // Hierarchical definition
 let instr160 = {lda, ldb, st, alu, mv, 0b1, vec1, vec2};
}

def I32_LDA : AIE4__instr32__lda<(ins lda_slot:$lda)>;
def I32_LDB : AIE4__instr32__ldb<(ins ldb_slot:$ldb)>;
def I32_ALU : AIE4__instr32__alu<(ins alu_slot:$alu)>;
def I32_MV : AIE4__instr32__mv<(ins mv_slot:$mv)>;
def I32_ST : AIE4__instr32__st<(ins st_slot:$st)>;
def I32_VEC1 : AIE4__instr32__vec1<(ins vec1_slot:$vec1)>;
def I32_VEC2 : AIE4__instr32__vec2<(ins vec2_slot:$vec2)>;
def I48_LDB_LDA : AIE4__instr48__ldb__lda<(ins ldb_slot:$ldb, lda_slot:$lda)>;
def I48_LDB_ALU : AIE4__instr48__ldb__alu<(ins ldb_slot:$ldb, alu_slot:$alu)>;
def I48_ST_ALU : AIE4__instr48__st__alu<(ins st_slot:$st, alu_slot:$alu)>;
def I64_LDA_VEC1 : AIE4__instr64__lda__vec1<(ins lda_slot:$lda, vec1_slot:$vec1)>;
def I64_LDB_VEC1 : AIE4__instr64__ldb__vec1<(ins ldb_slot:$ldb, vec1_slot:$vec1)>;
def I64_LDA_VEC2 : AIE4__instr64__lda__vec2<(ins lda_slot:$lda, vec2_slot:$vec2)>;
def I64_LDB_VEC2 : AIE4__instr64__ldb__vec2<(ins ldb_slot:$ldb, vec2_slot:$vec2)>;
def I64_LDB_ST : AIE4__instr64__ldb__st<(ins ldb_slot:$ldb, st_slot:$st)>;
def I64_LDB_MV : AIE4__instr64__ldb__mv<(ins ldb_slot:$ldb, mv_slot:$mv)>;
def I64_ST_MV : AIE4__instr64__st__mv<(ins st_slot:$st, mv_slot:$mv)>;
def I64_ST_VEC1 : AIE4__instr64__st__vec1<(ins st_slot:$st, vec1_slot:$vec1)>;
def I64_ST_VEC2 : AIE4__instr64__st__vec2<(ins st_slot:$st, vec2_slot:$vec2)>;
def I64_ALU_VEC1 : AIE4__instr64__alu__vec1<(ins alu_slot:$alu, vec1_slot:$vec1)>;
def I64_ALU_VEC2 : AIE4__instr64__alu__vec2<(ins alu_slot:$alu, vec2_slot:$vec2)>;
def I64_MV_VEC1 : AIE4__instr64__mv__vec1<(ins mv_slot:$mv, vec1_slot:$vec1)>;
def I64_MV_VEC2 : AIE4__instr64__mv__vec2<(ins mv_slot:$mv, vec2_slot:$vec2)>;
def I64_VEC2_VEC1 : AIE4__instr64__vec2__vec1<(ins vec2_slot:$vec2, vec1_slot:$vec1)>;
def I64_LDA_ST : AIE4__instr64__lda__st<(ins lda_slot:$lda, st_slot:$st)>;
def I64_LDA_ALU : AIE4__instr64__lda__alu<(ins lda_slot:$lda, alu_slot:$alu)>;
def I64_LDA_MV : AIE4__instr64__lda__mv<(ins lda_slot:$lda, mv_slot:$mv)>;
def I64_LNG : AIE4__instr64__lng<(ins lng_slot:$lng)>;
def I64_ALU_MV : AIE4__instr64__alu__mv<(ins alu_slot:$alu, mv_slot:$mv)>;
def I80_LDA_LDB_ST : AIE4__instr80__lda__ldb__st<(ins lda_slot:$lda, ldb_slot:$ldb, st_slot:$st)>;
def I80_LDA_ALU_LDB : AIE4__instr80__lda__alu__ldb<(ins lda_slot:$lda, alu_slot:$alu, ldb_slot:$ldb)>;
def I80_LDA_LDB_MV : AIE4__instr80__lda__ldb__mv<(ins lda_slot:$lda, ldb_slot:$ldb, mv_slot:$mv)>;
def I80_LDA_LDB_VEC1 : AIE4__instr80__lda__ldb__vec1<(ins lda_slot:$lda, ldb_slot:$ldb, vec1_slot:$vec1)>;
def I80_LDA_LDB_VEC2 : AIE4__instr80__lda__ldb__vec2<(ins lda_slot:$lda, ldb_slot:$ldb, vec2_slot:$vec2)>;
def I80_LDA_ALU_ST : AIE4__instr80__lda__alu__st<(ins lda_slot:$lda, alu_slot:$alu, st_slot:$st)>;
def I80_LDA_ST_MV : AIE4__instr80__lda__st__mv<(ins lda_slot:$lda, st_slot:$st, mv_slot:$mv)>;
def I80_LDA_ST_VEC2 : AIE4__instr80__lda__st__vec2<(ins lda_slot:$lda, st_slot:$st, vec2_slot:$vec2)>;
def I80_LDA_LNG : AIE4__instr80__lda__lng<(ins lda_slot:$lda, lng_slot:$lng)>;
def I80_LDA_ALU_MV : AIE4__instr80__lda__alu__mv<(ins lda_slot:$lda, alu_slot:$alu, mv_slot:$mv)>;
def I80_LDA_ALU_VEC2 : AIE4__instr80__lda__alu__vec2<(ins lda_slot:$lda, alu_slot:$alu, vec2_slot:$vec2)>;
def I80_LDA_MV_VEC2 : AIE4__instr80__lda__mv__vec2<(ins lda_slot:$lda, mv_slot:$mv, vec2_slot:$vec2)>;
def I80_LDB_ST_MV : AIE4__instr80__ldb__st__mv<(ins ldb_slot:$ldb, st_slot:$st, mv_slot:$mv)>;
def I80_ST_LDB_VEC1 : AIE4__instr80__st__ldb__vec1<(ins st_slot:$st, ldb_slot:$ldb, vec1_slot:$vec1)>;
def I80_ST_LDB_VEC2 : AIE4__instr80__st__ldb__vec2<(ins st_slot:$st, ldb_slot:$ldb, vec2_slot:$vec2)>;
def I80_LDB_LNG : AIE4__instr80__ldb__lng<(ins ldb_slot:$ldb, lng_slot:$lng)>;
def I80_LDB_ALU_MV : AIE4__instr80__ldb__alu__mv<(ins ldb_slot:$ldb, alu_slot:$alu, mv_slot:$mv)>;
def I80_LDB_ALU_VEC1 : AIE4__instr80__ldb__alu__vec1<(ins ldb_slot:$ldb, alu_slot:$alu, vec1_slot:$vec1)>;
def I80_LDB_ALU_VEC2 : AIE4__instr80__ldb__alu__vec2<(ins ldb_slot:$ldb, alu_slot:$alu, vec2_slot:$vec2)>;
def I80_LDB_MV_VEC1 : AIE4__instr80__ldb__mv__vec1<(ins ldb_slot:$ldb, mv_slot:$mv, vec1_slot:$vec1)>;
def I80_LDB_MV_VEC2 : AIE4__instr80__ldb__mv__vec2<(ins ldb_slot:$ldb, mv_slot:$mv, vec2_slot:$vec2)>;
def I80_ST_LNG : AIE4__instr80__st__lng<(ins st_slot:$st, lng_slot:$lng)>;
def I80_ST_ALU_MV : AIE4__instr80__st__alu__mv<(ins st_slot:$st, alu_slot:$alu, mv_slot:$mv)>;
def I80_ST_ALU_VEC1 : AIE4__instr80__st__alu__vec1<(ins st_slot:$st, alu_slot:$alu, vec1_slot:$vec1)>;
def I80_ST_ALU_VEC2 : AIE4__instr80__st__alu__vec2<(ins st_slot:$st, alu_slot:$alu, vec2_slot:$vec2)>;
def I80_ST_MV_VEC2 : AIE4__instr80__st__mv__vec2<(ins st_slot:$st, mv_slot:$mv, vec2_slot:$vec2)>;
def I80_VEC2_LNG : AIE4__instr80__vec2__lng<(ins vec2_slot:$vec2, lng_slot:$lng)>;
def I80_VEC2_ALU_MV : AIE4__instr80__vec2__alu__mv<(ins vec2_slot:$vec2, alu_slot:$alu, mv_slot:$mv)>;
def I80_ST_LDB_ALU : AIE4__instr80__st__ldb__alu<(ins st_slot:$st, ldb_slot:$ldb, alu_slot:$alu)>;
def I96_VEC1_ST_LDA : AIE4__instr96__vec1__st__lda<(ins vec1_slot:$vec1, st_slot:$st, lda_slot:$lda)>;
def I96_VEC1_ALU_LDA : AIE4__instr96__vec1__alu__lda<(ins vec1_slot:$vec1, alu_slot:$alu, lda_slot:$lda)>;
def I96_VEC1_ST_MV : AIE4__instr96__vec1__st__mv<(ins vec1_slot:$vec1, st_slot:$st, mv_slot:$mv)>;
def I96_VEC1_LNG : AIE4__instr96__vec1__lng<(ins vec1_slot:$vec1, lng_slot:$lng)>;
def I96_VEC1_ALU_MV : AIE4__instr96__vec1__alu__mv<(ins vec1_slot:$vec1, alu_slot:$alu, mv_slot:$mv)>;
def I96_LDA_LDB_ALU_ST : AIE4__instr96__lda__ldb__alu__st<(ins lda_slot:$lda, ldb_slot:$ldb, alu_slot:$alu, st_slot:$st)>;
def I96_LDA_LDB_MV_ST : AIE4__instr96__lda__ldb__mv__st<(ins lda_slot:$lda, ldb_slot:$ldb, mv_slot:$mv, st_slot:$st)>;
def I96_LDA_LDB_ST_VEC2 : AIE4__instr96__lda__ldb__st__vec2<(ins lda_slot:$lda, ldb_slot:$ldb, st_slot:$st, vec2_slot:$vec2)>;
def I96_LDA_LDB_LNG : AIE4__instr96__lda__ldb__lng<(ins lda_slot:$lda, ldb_slot:$ldb, lng_slot:$lng)>;
def I96_LDA_LDB_ALU_MV : AIE4__instr96__lda__ldb__alu__mv<(ins lda_slot:$lda, ldb_slot:$ldb, alu_slot:$alu, mv_slot:$mv)>;
def I96_LDA_LDB_ALU_VEC2 : AIE4__instr96__lda__ldb__alu__vec2<(ins lda_slot:$lda, ldb_slot:$ldb, alu_slot:$alu, vec2_slot:$vec2)>;
def I96_LDA_LDB_MV_VEC2 : AIE4__instr96__lda__ldb__mv__vec2<(ins lda_slot:$lda, ldb_slot:$ldb, mv_slot:$mv, vec2_slot:$vec2)>;
def I96_ST_LDB_LNG : AIE4__instr96__st__ldb__lng<(ins st_slot:$st, ldb_slot:$ldb, lng_slot:$lng)>;
def I96_ST_LDB_ALU_MV : AIE4__instr96__st__ldb__alu__mv<(ins st_slot:$st, ldb_slot:$ldb, alu_slot:$alu, mv_slot:$mv)>;
def I96_ST_LDB_ALU_VEC2 : AIE4__instr96__st__ldb__alu__vec2<(ins st_slot:$st, ldb_slot:$ldb, alu_slot:$alu, vec2_slot:$vec2)>;
def I96_ST_LDB_MV_VEC2 : AIE4__instr96__st__ldb__mv__vec2<(ins st_slot:$st, ldb_slot:$ldb, mv_slot:$mv, vec2_slot:$vec2)>;
def I96_VEC2_LDB_LNG : AIE4__instr96__vec2__ldb__lng<(ins vec2_slot:$vec2, ldb_slot:$ldb, lng_slot:$lng)>;
def I96_VEC2_LDB_ALU_MV : AIE4__instr96__vec2__ldb__alu__mv<(ins vec2_slot:$vec2, ldb_slot:$ldb, alu_slot:$alu, mv_slot:$mv)>;
def I112_LDA_LDB_ST_VEC1 : AIE4__instr112__lda__ldb__st__vec1<(ins lda_slot:$lda, ldb_slot:$ldb, st_slot:$st, vec1_slot:$vec1)>;
def I112_LDA_LDB_ALU_VEC1 : AIE4__instr112__lda__ldb__alu__vec1<(ins lda_slot:$lda, ldb_slot:$ldb, alu_slot:$alu, vec1_slot:$vec1)>;
def I112_LDA_LDB_MV_VEC1 : AIE4__instr112__lda__ldb__mv__vec1<(ins lda_slot:$lda, ldb_slot:$ldb, mv_slot:$mv, vec1_slot:$vec1)>;
def I112_LDA_LNG_ST : AIE4__instr112__lda__lng__st<(ins lda_slot:$lda, lng_slot:$lng, st_slot:$st)>;
def I112_LDA_ALU_MV_ST : AIE4__instr112__lda__alu__mv__st<(ins lda_slot:$lda, alu_slot:$alu, mv_slot:$mv, st_slot:$st)>;
def I112_LDA_ALU_ST_VEC1 : AIE4__instr112__lda__alu__st__vec1<(ins lda_slot:$lda, alu_slot:$alu, st_slot:$st, vec1_slot:$vec1)>;
def I112_LDA_ALU_ST_VEC2 : AIE4__instr112__lda__alu__st__vec2<(ins lda_slot:$lda, alu_slot:$alu, st_slot:$st, vec2_slot:$vec2)>;
def I112_LDA_LNG_VEC1 : AIE4__instr112__lda__lng__vec1<(ins lda_slot:$lda, lng_slot:$lng, vec1_slot:$vec1)>;
def I112_LDA_ALU_MV_VEC1 : AIE4__instr112__lda__alu__mv__vec1<(ins lda_slot:$lda, alu_slot:$alu, mv_slot:$mv, vec1_slot:$vec1)>;
def I112_LDA_LNG_VEC2 : AIE4__instr112__lda__lng__vec2<(ins lda_slot:$lda, lng_slot:$lng, vec2_slot:$vec2)>;
def I112_LDA_ALU_MV_VEC2 : AIE4__instr112__lda__alu__mv__vec2<(ins lda_slot:$lda, alu_slot:$alu, mv_slot:$mv, vec2_slot:$vec2)>;
def I112_LDB_ALU_ST_VEC1 : AIE4__instr112__ldb__alu__st__vec1<(ins ldb_slot:$ldb, alu_slot:$alu, st_slot:$st, vec1_slot:$vec1)>;
def I112_ST_LDB_MV_VEC1 : AIE4__instr112__st__ldb__mv__vec1<(ins st_slot:$st, ldb_slot:$ldb, mv_slot:$mv, vec1_slot:$vec1)>;
def I112_LDB_LNG_VEC1 : AIE4__instr112__ldb__lng__vec1<(ins ldb_slot:$ldb, lng_slot:$lng, vec1_slot:$vec1)>;
def I112_LDB_ALU_MV_VEC1 : AIE4__instr112__ldb__alu__mv__vec1<(ins ldb_slot:$ldb, alu_slot:$alu, mv_slot:$mv, vec1_slot:$vec1)>;
def I112_VEC2_LDB_MV_VEC1 : AIE4__instr112__vec2__ldb__mv__vec1<(ins vec2_slot:$vec2, ldb_slot:$ldb, mv_slot:$mv, vec1_slot:$vec1)>;
def I112_ST_LNG_VEC1 : AIE4__instr112__st__lng__vec1<(ins st_slot:$st, lng_slot:$lng, vec1_slot:$vec1)>;
def I112_ST_ALU_MV_VEC1 : AIE4__instr112__st__alu__mv__vec1<(ins st_slot:$st, alu_slot:$alu, mv_slot:$mv, vec1_slot:$vec1)>;
def I112_ST_LNG_VEC2 : AIE4__instr112__st__lng__vec2<(ins st_slot:$st, lng_slot:$lng, vec2_slot:$vec2)>;
def I112_ST_ALU_MV_VEC2 : AIE4__instr112__st__alu__mv__vec2<(ins st_slot:$st, alu_slot:$alu, mv_slot:$mv, vec2_slot:$vec2)>;
def I112_ST_ALU_VEC1_VEC2 : AIE4__instr112__st__alu__vec1__vec2<(ins st_slot:$st, alu_slot:$alu, vec1_slot:$vec1, vec2_slot:$vec2)>;
def I112_ST_VEC2_MV_VEC1 : AIE4__instr112__st__vec2__mv__vec1<(ins st_slot:$st, vec2_slot:$vec2, mv_slot:$mv, vec1_slot:$vec1)>;
def I112_VEC2_LNG_VEC1 : AIE4__instr112__vec2__lng__vec1<(ins vec2_slot:$vec2, lng_slot:$lng, vec1_slot:$vec1)>;
def I112_VEC2_ALU_MV_VEC1 : AIE4__instr112__vec2__alu__mv__vec1<(ins vec2_slot:$vec2, alu_slot:$alu, mv_slot:$mv, vec1_slot:$vec1)>;
def I128_LDA_LNG_LDB_ST : AIE4__instr128__lda__lng__ldb__st<(ins lda_slot:$lda, lng_slot:$lng, ldb_slot:$ldb, st_slot:$st)>;
def I128_LDA_ALU_MV_LDB_ST : AIE4__instr128__lda__alu__mv__ldb__st<(ins lda_slot:$lda, alu_slot:$alu, mv_slot:$mv, ldb_slot:$ldb, st_slot:$st)>;
def I128_LDA_LDB_ALU_VEC1_ST : AIE4__instr128__lda__ldb__alu__vec1__st<(ins lda_slot:$lda, ldb_slot:$ldb, alu_slot:$alu, vec1_slot:$vec1, st_slot:$st)>;
def I128_LDA_LDB_ALU_ST_VEC2 : AIE4__instr128__lda__ldb__alu__st__vec2<(ins lda_slot:$lda, ldb_slot:$ldb, alu_slot:$alu, st_slot:$st, vec2_slot:$vec2)>;
def I128_LDA_LDB_MV_VEC1_ST : AIE4__instr128__lda__ldb__mv__vec1__st<(ins lda_slot:$lda, ldb_slot:$ldb, mv_slot:$mv, vec1_slot:$vec1, st_slot:$st)>;
def I128_LDA_LDB_MV_ST_VEC2 : AIE4__instr128__lda__ldb__mv__st__vec2<(ins lda_slot:$lda, ldb_slot:$ldb, mv_slot:$mv, st_slot:$st, vec2_slot:$vec2)>;
def I128_LDA_LDB_ST_VEC1_VEC2 : AIE4__instr128__lda__ldb__st__vec1__vec2<(ins lda_slot:$lda, ldb_slot:$ldb, st_slot:$st, vec1_slot:$vec1, vec2_slot:$vec2)>;
def I128_LDA_LNG_LDB_VEC1 : AIE4__instr128__lda__lng__ldb__vec1<(ins lda_slot:$lda, lng_slot:$lng, ldb_slot:$ldb, vec1_slot:$vec1)>;
def I128_LDA_ALU_MV_LDB_VEC1 : AIE4__instr128__lda__alu__mv__ldb__vec1<(ins lda_slot:$lda, alu_slot:$alu, mv_slot:$mv, ldb_slot:$ldb, vec1_slot:$vec1)>;
def I128_LDA_LNG_LDB_VEC2 : AIE4__instr128__lda__lng__ldb__vec2<(ins lda_slot:$lda, lng_slot:$lng, ldb_slot:$ldb, vec2_slot:$vec2)>;
def I128_LDA_ALU_MV_LDB_VEC2 : AIE4__instr128__lda__alu__mv__ldb__vec2<(ins lda_slot:$lda, alu_slot:$alu, mv_slot:$mv, ldb_slot:$ldb, vec2_slot:$vec2)>;
def I128_LDA_LDB_MV_VEC1_VEC2 : AIE4__instr128__lda__ldb__mv__vec1__vec2<(ins lda_slot:$lda, ldb_slot:$ldb, mv_slot:$mv, vec1_slot:$vec1, vec2_slot:$vec2)>;
def I128_LDA_LNG_VEC1_ST : AIE4__instr128__lda__lng__vec1__st<(ins lda_slot:$lda, lng_slot:$lng, vec1_slot:$vec1, st_slot:$st)>;
def I128_LDA_ALU_MV_VEC1_ST : AIE4__instr128__lda__alu__mv__vec1__st<(ins lda_slot:$lda, alu_slot:$alu, mv_slot:$mv, vec1_slot:$vec1, st_slot:$st)>;
def I128_LDA_LNG_ST_VEC2 : AIE4__instr128__lda__lng__st__vec2<(ins lda_slot:$lda, lng_slot:$lng, st_slot:$st, vec2_slot:$vec2)>;
def I128_LDA_ALU_MV_ST_VEC2 : AIE4__instr128__lda__alu__mv__st__vec2<(ins lda_slot:$lda, alu_slot:$alu, mv_slot:$mv, st_slot:$st, vec2_slot:$vec2)>;
def I128_LDA_LNG_VEC1_VEC2 : AIE4__instr128__lda__lng__vec1__vec2<(ins lda_slot:$lda, lng_slot:$lng, vec1_slot:$vec1, vec2_slot:$vec2)>;
def I128_LDA_ALU_MV_VEC1_VEC2 : AIE4__instr128__lda__alu__mv__vec1__vec2<(ins lda_slot:$lda, alu_slot:$alu, mv_slot:$mv, vec1_slot:$vec1, vec2_slot:$vec2)>;
def I128_ST_LNG_LDB_VEC1 : AIE4__instr128__st__lng__ldb__vec1<(ins st_slot:$st, lng_slot:$lng, ldb_slot:$ldb, vec1_slot:$vec1)>;
def I128_ST_ALU_MV_LDB_VEC1 : AIE4__instr128__st__alu__mv__ldb__vec1<(ins st_slot:$st, alu_slot:$alu, mv_slot:$mv, ldb_slot:$ldb, vec1_slot:$vec1)>;
def I128_ST_LNG_LDB_VEC2 : AIE4__instr128__st__lng__ldb__vec2<(ins st_slot:$st, lng_slot:$lng, ldb_slot:$ldb, vec2_slot:$vec2)>;
def I128_ST_ALU_MV_LDB_VEC2 : AIE4__instr128__st__alu__mv__ldb__vec2<(ins st_slot:$st, alu_slot:$alu, mv_slot:$mv, ldb_slot:$ldb, vec2_slot:$vec2)>;
def I128_ST_LDB_ALU_VEC1_VEC2 : AIE4__instr128__st__ldb__alu__vec1__vec2<(ins st_slot:$st, ldb_slot:$ldb, alu_slot:$alu, vec1_slot:$vec1, vec2_slot:$vec2)>;
def I128_ST_LDB_MV_VEC1_VEC2 : AIE4__instr128__st__ldb__mv__vec1__vec2<(ins st_slot:$st, ldb_slot:$ldb, mv_slot:$mv, vec1_slot:$vec1, vec2_slot:$vec2)>;
def I128_LDB_LNG_VEC1_VEC2 : AIE4__instr128__ldb__lng__vec1__vec2<(ins ldb_slot:$ldb, lng_slot:$lng, vec1_slot:$vec1, vec2_slot:$vec2)>;
def I128_LDB_ALU_MV_VEC1_VEC2 : AIE4__instr128__ldb__alu__mv__vec1__vec2<(ins ldb_slot:$ldb, alu_slot:$alu, mv_slot:$mv, vec1_slot:$vec1, vec2_slot:$vec2)>;
def I128_ST_LNG_VEC1_VEC2 : AIE4__instr128__st__lng__vec1__vec2<(ins st_slot:$st, lng_slot:$lng, vec1_slot:$vec1, vec2_slot:$vec2)>;
def I128_ST_ALU_MV_VEC1_VEC2 : AIE4__instr128__st__alu__mv__vec1__vec2<(ins st_slot:$st, alu_slot:$alu, mv_slot:$mv, vec1_slot:$vec1, vec2_slot:$vec2)>;
def I144_LDA_LNG_ST_LDB_VEC1 : AIE4__instr144__lda__lng__st__ldb__vec1<(ins lda_slot:$lda, lng_slot:$lng, st_slot:$st, ldb_slot:$ldb, vec1_slot:$vec1)>;
def I144_LDA_ALU_MV_ST_LDB_VEC1 : AIE4__instr144__lda__alu__mv__st__ldb__vec1<(ins lda_slot:$lda, alu_slot:$alu, mv_slot:$mv, st_slot:$st, ldb_slot:$ldb, vec1_slot:$vec1)>;
def I144_LDA_LNG_VEC2_LDB_ST : AIE4__instr144__lda__lng__vec2__ldb__st<(ins lda_slot:$lda, lng_slot:$lng, vec2_slot:$vec2, ldb_slot:$ldb, st_slot:$st)>;
def I144_LDA_ALU_MV_VEC2_LDB_ST : AIE4__instr144__lda__alu__mv__vec2__ldb__st<(ins lda_slot:$lda, alu_slot:$alu, mv_slot:$mv, vec2_slot:$vec2, ldb_slot:$ldb, st_slot:$st)>;
def I144_LDA_ALU_ST_VEC2_LDB_VEC1 : AIE4__instr144__lda__alu__st__vec2__ldb__vec1<(ins lda_slot:$lda, alu_slot:$alu, st_slot:$st, vec2_slot:$vec2, ldb_slot:$ldb, vec1_slot:$vec1)>;
def I144_LDA_ST_MV_VEC2_LDB_VEC1 : AIE4__instr144__lda__st__mv__vec2__ldb__vec1<(ins lda_slot:$lda, st_slot:$st, mv_slot:$mv, vec2_slot:$vec2, ldb_slot:$ldb, vec1_slot:$vec1)>;
def I144_LDA_LNG_VEC2_LDB_VEC1 : AIE4__instr144__lda__lng__vec2__ldb__vec1<(ins lda_slot:$lda, lng_slot:$lng, vec2_slot:$vec2, ldb_slot:$ldb, vec1_slot:$vec1)>;
def I144_LDA_ALU_MV_VEC2_LDB_VEC1 : AIE4__instr144__lda__alu__mv__vec2__ldb__vec1<(ins lda_slot:$lda, alu_slot:$alu, mv_slot:$mv, vec2_slot:$vec2, ldb_slot:$ldb, vec1_slot:$vec1)>;
def I144_ST_LNG_VEC2_LDB_VEC1 : AIE4__instr144__st__lng__vec2__ldb__vec1<(ins st_slot:$st, lng_slot:$lng, vec2_slot:$vec2, ldb_slot:$ldb, vec1_slot:$vec1)>;
def I144_ST_ALU_MV_VEC2_LDB_VEC1 : AIE4__instr144__st__alu__mv__vec2__ldb__vec1<(ins st_slot:$st, alu_slot:$alu, mv_slot:$mv, vec2_slot:$vec2, ldb_slot:$ldb, vec1_slot:$vec1)>;
def I160_LDA_LDB_ST_LNG_VEC1_VEC2 : AIE4__instr160__lda__ldb__st__lng__vec1__vec2<(ins lda_slot:$lda, ldb_slot:$ldb, st_slot:$st, lng_slot:$lng, vec1_slot:$vec1, vec2_slot:$vec2)>;
def I160_LDA_LDB_ST_ALU_MV_VEC1_VEC2 : AIE4__instr160__lda__ldb__st__alu__mv__vec1__vec2<(ins lda_slot:$lda, ldb_slot:$ldb, st_slot:$st, alu_slot:$alu, mv_slot:$mv, vec1_slot:$vec1, vec2_slot:$vec2)>;
