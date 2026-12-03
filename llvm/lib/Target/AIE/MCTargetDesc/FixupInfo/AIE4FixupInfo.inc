//===- AIE4FixupInfo.inc
//---------------------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2025 Advanced Micro Devices, Inc. or its affiliates
//
//===-----------------------------------------------------------------------===//

// This file contains the tables which describe our target specific fixups.
// Automatically generated file, do not edit!

#ifdef GET_FIXUPS_DECL
#undef GET_FIXUPS_DECL

// The current support is only addressing the relocations of instruction
// word(s). It means that relocations of data memory word(s) need to be
// manually handled. For them, LLVM is usually emitting its own fixups
// (FK_DATA_XX). The auto-generated ones can be use if necessary as an
// intermediate during the lowering of the fixups into relocs.
// NOTE: - iword means instruction word(s)
//       - dmword means data memory word(s)
enum Fixups {
  // main fixups
  fixup_aie4_1 = FirstTargetFixupKind, /* => R_AIE4_1 (iword) */
  fixup_aie4_2,                        /* => R_AIE4_2 (iword) */
  fixup_aie4_3,                        /* => R_AIE4_3 (iword) */
  fixup_aie4_4,                        /* => R_AIE4_4 (iword) */
  fixup_aie4_5,                        /* => R_AIE4_5 (iword) */
  fixup_aie4_6,                        /* => R_AIE4_6 (iword) */
  fixup_aie4_7,                        /* => R_AIE4_7 (iword) */
  fixup_aie4_8,                        /* => R_AIE4_8 (iword) */
  fixup_aie4_9,                        /* => R_AIE4_9 (iword) */
  fixup_aie4_10,                       /* => R_AIE4_10 (iword) */
  fixup_aie4_11,                       /* => R_AIE4_11 (iword) */
  fixup_aie4_12,                       /* => R_AIE4_12 (iword) */
  fixup_aie4_13,                       /* => R_AIE4_13 (iword) */
  fixup_aie4_14,                       /* => R_AIE4_14 (iword) */
  fixup_aie4_15,                       /* => R_AIE4_15 (iword) */
  fixup_aie4_16,                       /* => R_AIE4_16 (iword) */
  fixup_aie4_17,                       /* => R_AIE4_17 (iword) */
  fixup_aie4_18,                       /* => R_AIE4_18 (iword) */
  fixup_aie4_19,                       /* => R_AIE4_19 (iword) */
  fixup_aie4_20,                       /* => R_AIE4_20 (iword) */
  fixup_aie4_21,                       /* => R_AIE4_21 (iword) */
  fixup_aie4_22,                       /* => R_AIE4_22 (iword) */
  fixup_aie4_23,                       /* => R_AIE4_23 (iword) */
  fixup_aie4_24,                       /* => R_AIE4_24 (iword) */
  fixup_aie4_25,                       /* => R_AIE4_25 (iword) */
  fixup_aie4_26,                       /* => R_AIE4_26 (iword) */
  fixup_aie4_27,                       /* => R_AIE4_27 (iword) */
  fixup_aie4_28,                       /* => R_AIE4_28 (iword) */
  fixup_aie4_29,                       /* => R_AIE4_29 (iword) */
  fixup_aie4_30,                       /* => R_AIE4_30 (iword) */
  fixup_aie4_31,                       /* => R_AIE4_31 (iword) */
  fixup_aie4_32,                       /* => R_AIE4_32 (iword) */
  fixup_aie4_33,                       /* => R_AIE4_33 (iword) */
  fixup_aie4_34,                       /* => R_AIE4_34 (iword) */
  fixup_aie4_35,                       /* => R_AIE4_35 (iword) */
  fixup_aie4_36,                       /* => R_AIE4_36 (iword) */
  fixup_aie4_37,                       /* => R_AIE4_37 (iword) */
  fixup_aie4_38,                       /* => R_AIE4_38 (iword) */
  fixup_aie4_39,                       /* => R_AIE4_39 (iword) */
  fixup_aie4_40,                       /* => R_AIE4_40 (iword) */
  fixup_aie4_41,                       /* => R_AIE4_41 (iword) */
  fixup_aie4_42,                       /* => R_AIE4_42 (iword) */
  fixup_aie4_43,                       /* => R_AIE4_43 (iword) */
  fixup_aie4_44,                       /* => R_AIE4_44 (iword) */
  fixup_aie4_45,                       /* => R_AIE4_45 (iword) */
  fixup_aie4_46,                       /* => R_AIE4_46 (iword) */
  fixup_aie4_47,                       /* => R_AIE4_47 (iword) */
  fixup_aie4_48,                       /* => R_AIE4_48 (iword) */
  fixup_aie4_49,                       /* => R_AIE4_49 (iword) */
  fixup_aie4_50,                       /* => R_AIE4_50 (iword) */
  fixup_aie4_51,                       /* => R_AIE4_51 (iword) */
  fixup_aie4_52,                       /* => R_AIE4_52 (iword) */
  fixup_aie4_53,                       /* => R_AIE4_53 (iword) */
  fixup_aie4_54,                       /* => R_AIE4_54 (iword) */
  fixup_aie4_55,                       /* => R_AIE4_55 (iword) */
  fixup_aie4_56,                       /* => R_AIE4_56 (iword) */
  fixup_aie4_57,                       /* => R_AIE4_57 (dmword) */
  fixup_aie4_58,                       /* => R_AIE4_58 (dmword) */
  fixup_aie4_59,                       /* => R_AIE4_59 (dmword) */
  fixup_aie4_60,                       /* => R_AIE4_60 (dmword) */
  fixup_aie4_61,                       /* => R_AIE4_61 (dmword) */
  fixup_aie4_62,                       /* => R_AIE4_62 (dmword) */
  fixup_aie4_63,                       /* => R_AIE4_63 (dmword) */
  fixup_aie4_64,                       /* => R_AIE4_64 (dmword) */
  fixup_aie4_65,                       /* => R_AIE4_65 (dmword) */
  fixup_aie4_66,                       /* => R_AIE4_66 (dmword) */
  fixup_aie4_67,                       /* => R_AIE4_67 (dmword) */
  fixup_aie4_68,                       /* => R_AIE4_68 (dmword) */

  // fixup_invalid - used as a sentinel and a marker, must be last fixup
  fixup_invalid,
  NumTargetFixupKinds = fixup_invalid - FirstTargetFixupKind
};

#endif // GET_FIXUPS_DECL

#ifdef GET_FIXUPKINDS_DECL
#undef GET_FIXUPKINDS_DECL

std::unique_ptr<AIEMCFixupKinds> createAIE4MCFixupKinds();

#endif // GET_FIXUPKINDS_DECL

#ifdef GET_MCFIXUPKINDS_IMPLEM
#undef GET_MCFIXUPKINDS_IMPLEM

/// Map between each supported Fixup and its corresponding set of fields that
/// it patches up.
/// The offsets are expressed in Big endian.
const std::map<unsigned, SmallVector<FixupField>> AIE4FixupFieldsInfos = {
    {AIE4::fixup_aie4_1, {{/*Offset=*/29, /*Size=*/5}}},
    {AIE4::fixup_aie4_2, {{/*Offset=*/11, /*Size=*/7}}},
    {AIE4::fixup_aie4_3,
     {{/*Offset=*/0, /*Size=*/5}, {/*Offset=*/11, /*Size=*/6}}},
    {AIE4::fixup_aie4_4, {{/*Offset=*/21, /*Size=*/5}}},
    {AIE4::fixup_aie4_5,
     {{/*Offset=*/0, /*Size=*/5}, {/*Offset=*/11, /*Size=*/6}}},
    {AIE4::fixup_aie4_6, {{/*Offset=*/11, /*Size=*/7}}},
    {AIE4::fixup_aie4_7,
     {{/*Offset=*/35, /*Size=*/4}, {/*Offset=*/28, /*Size=*/7}}},
    {AIE4::fixup_aie4_8, {{/*Offset=*/24, /*Size=*/5}}},
    {AIE4::fixup_aie4_9, {{/*Offset=*/3, /*Size=*/5}}},
    {AIE4::fixup_aie4_10, {{/*Offset=*/8, /*Size=*/5}}},
    {AIE4::fixup_aie4_11, {{/*Offset=*/0, /*Size=*/5}}},
    {AIE4::fixup_aie4_12,
     {{/*Offset=*/14, /*Size=*/4}, {/*Offset=*/7, /*Size=*/7}}},
    {AIE4::fixup_aie4_13, {{/*Offset=*/4, /*Size=*/5}}},
    {AIE4::fixup_aie4_14,
     {{/*Offset=*/0, /*Size=*/9}, {/*Offset=*/16, /*Size=*/2}}},
    {AIE4::fixup_aie4_15,
     {{/*Offset=*/0, /*Size=*/9}, {/*Offset=*/16, /*Size=*/2}}},
    {AIE4::fixup_aie4_16,
     {{/*Offset=*/0, /*Size=*/9}, {/*Offset=*/16, /*Size=*/2}}},
    {AIE4::fixup_aie4_17, {{/*Offset=*/165, /*Size=*/20}}},
    {AIE4::fixup_aie4_18, {{/*Offset=*/5, /*Size=*/20}}},
    {AIE4::fixup_aie4_19, {{/*Offset=*/30, /*Size=*/20}}},
    {AIE4::fixup_aie4_20, {{/*Offset=*/48, /*Size=*/20}}},
    {AIE4::fixup_aie4_21, {{/*Offset=*/29, /*Size=*/20}}},
    {AIE4::fixup_aie4_22, {{/*Offset=*/29, /*Size=*/20}}},
    {AIE4::fixup_aie4_23, {{/*Offset=*/29, /*Size=*/20}}},
    {AIE4::fixup_aie4_24, {{/*Offset=*/69, /*Size=*/20}}},
    {AIE4::fixup_aie4_25, {{/*Offset=*/165, /*Size=*/20}}},
    {AIE4::fixup_aie4_26, {{/*Offset=*/5, /*Size=*/20}}},
    {AIE4::fixup_aie4_27, {{/*Offset=*/30, /*Size=*/20}}},
    {AIE4::fixup_aie4_28, {{/*Offset=*/48, /*Size=*/20}}},
    {AIE4::fixup_aie4_29, {{/*Offset=*/29, /*Size=*/20}}},
    {AIE4::fixup_aie4_30, {{/*Offset=*/29, /*Size=*/20}}},
    {AIE4::fixup_aie4_31, {{/*Offset=*/29, /*Size=*/20}}},
    {AIE4::fixup_aie4_32, {{/*Offset=*/69, /*Size=*/20}}},
    {AIE4::fixup_aie4_33, {{/*Offset=*/170, /*Size=*/20}}},
    {AIE4::fixup_aie4_34, {{/*Offset=*/10, /*Size=*/20}}},
    {AIE4::fixup_aie4_35, {{/*Offset=*/35, /*Size=*/20}}},
    {AIE4::fixup_aie4_36, {{/*Offset=*/53, /*Size=*/20}}},
    {AIE4::fixup_aie4_37, {{/*Offset=*/34, /*Size=*/20}}},
    {AIE4::fixup_aie4_38, {{/*Offset=*/34, /*Size=*/20}}},
    {AIE4::fixup_aie4_39, {{/*Offset=*/34, /*Size=*/20}}},
    {AIE4::fixup_aie4_40, {{/*Offset=*/74, /*Size=*/20}}},
    {AIE4::fixup_aie4_41,
     {{/*Offset=*/160, /*Size=*/21}, {/*Offset=*/188, /*Size=*/11}}},
    {AIE4::fixup_aie4_42,
     {{/*Offset=*/0, /*Size=*/21}, {/*Offset=*/28, /*Size=*/11}}},
    {AIE4::fixup_aie4_43,
     {{/*Offset=*/25, /*Size=*/21}, {/*Offset=*/53, /*Size=*/11}}},
    {AIE4::fixup_aie4_44,
     {{/*Offset=*/43, /*Size=*/21}, {/*Offset=*/71, /*Size=*/11}}},
    {AIE4::fixup_aie4_45,
     {{/*Offset=*/24, /*Size=*/21}, {/*Offset=*/52, /*Size=*/11}}},
    {AIE4::fixup_aie4_46,
     {{/*Offset=*/24, /*Size=*/21}, {/*Offset=*/52, /*Size=*/11}}},
    {AIE4::fixup_aie4_47,
     {{/*Offset=*/24, /*Size=*/21}, {/*Offset=*/52, /*Size=*/11}}},
    {AIE4::fixup_aie4_48,
     {{/*Offset=*/64, /*Size=*/21}, {/*Offset=*/92, /*Size=*/11}}},
    {AIE4::fixup_aie4_49, {{/*Offset=*/165, /*Size=*/20}}},
    {AIE4::fixup_aie4_50, {{/*Offset=*/5, /*Size=*/20}}},
    {AIE4::fixup_aie4_51, {{/*Offset=*/30, /*Size=*/20}}},
    {AIE4::fixup_aie4_52, {{/*Offset=*/48, /*Size=*/20}}},
    {AIE4::fixup_aie4_53, {{/*Offset=*/29, /*Size=*/20}}},
    {AIE4::fixup_aie4_54, {{/*Offset=*/29, /*Size=*/20}}},
    {AIE4::fixup_aie4_55, {{/*Offset=*/29, /*Size=*/20}}},
    {AIE4::fixup_aie4_56, {{/*Offset=*/69, /*Size=*/20}}}};

/// This structure maps a set of fields to the corresponding set of Fixups,
/// which are dispatched according to the Format size they target.
/// NOTE: std::map garantees logarithmic complexity search into the data
/// structure.
const std::map<SmallVector<FixupField>, std::set<unsigned>>
    AIE4FixupFieldsMapper = {
        {{{/*Offset=*/29, /*Size=*/5}},
         {AIE4::fixup_aie4_1 /*(FormatSize=8, Flag=Unrestricted)*/}},
        {{{/*Offset=*/11, /*Size=*/7}},
         {AIE4::fixup_aie4_2 /*(FormatSize=4, Flag=Unrestricted)*/,
          AIE4::fixup_aie4_6 /*(FormatSize=8, Flag=Unrestricted)*/}},
        {{{/*Offset=*/0, /*Size=*/5}, {/*Offset=*/11, /*Size=*/6}},
         {AIE4::fixup_aie4_3 /*(FormatSize=4, Flag=Unrestricted)*/,
          AIE4::fixup_aie4_5 /*(FormatSize=8, Flag=Unrestricted)*/}},
        {{{/*Offset=*/21, /*Size=*/5}},
         {AIE4::fixup_aie4_4 /*(FormatSize=8, Flag=Unrestricted)*/}},
        {{{/*Offset=*/35, /*Size=*/4}, {/*Offset=*/28, /*Size=*/7}},
         {AIE4::fixup_aie4_7 /*(FormatSize=8, Flag=Unrestricted)*/}},
        {{{/*Offset=*/24, /*Size=*/5}},
         {AIE4::fixup_aie4_8 /*(FormatSize=8, Flag=Unrestricted)*/}},
        {{{/*Offset=*/3, /*Size=*/5}},
         {AIE4::fixup_aie4_9 /*(FormatSize=4, Flag=Unrestricted)*/}},
        {{{/*Offset=*/8, /*Size=*/5}},
         {AIE4::fixup_aie4_10 /*(FormatSize=4, Flag=Unrestricted)*/}},
        {{{/*Offset=*/0, /*Size=*/5}},
         {AIE4::fixup_aie4_11 /*(FormatSize=4, Flag=Unrestricted)*/}},
        {{{/*Offset=*/14, /*Size=*/4}, {/*Offset=*/7, /*Size=*/7}},
         {AIE4::fixup_aie4_12 /*(FormatSize=4, Flag=Unrestricted)*/}},
        {{{/*Offset=*/4, /*Size=*/5}},
         {AIE4::fixup_aie4_13 /*(FormatSize=4, Flag=Unrestricted)*/}},
        {{{/*Offset=*/0, /*Size=*/9}, {/*Offset=*/16, /*Size=*/2}},
         {AIE4::fixup_aie4_14 /*(FormatSize=8, Flag=Unrestricted)*/,
          AIE4::fixup_aie4_15 /*(FormatSize=20, Flag=Unrestricted)*/,
          AIE4::fixup_aie4_16 /*(FormatSize=10, Flag=Unrestricted)*/}},
        {{{/*Offset=*/165, /*Size=*/20}},
         {AIE4::fixup_aie4_17 /*(FormatSize=32, Flag=Unrestricted)*/,
          AIE4::fixup_aie4_25 /*(FormatSize=32, Flag=Unrestricted)*/,
          AIE4::fixup_aie4_49 /*(FormatSize=32, Flag=Unrestricted)*/}},
        {{{/*Offset=*/5, /*Size=*/20}},
         {AIE4::fixup_aie4_18 /*(FormatSize=8, Flag=Unrestricted)*/,
          AIE4::fixup_aie4_26 /*(FormatSize=8, Flag=Unrestricted)*/,
          AIE4::fixup_aie4_50 /*(FormatSize=8, Flag=Unrestricted)*/}},
        {{{/*Offset=*/30, /*Size=*/20}},
         {AIE4::fixup_aie4_19 /*(FormatSize=10, Flag=Unrestricted)*/,
          AIE4::fixup_aie4_27 /*(FormatSize=10, Flag=Unrestricted)*/,
          AIE4::fixup_aie4_51 /*(FormatSize=10, Flag=Unrestricted)*/}},
        {{{/*Offset=*/48, /*Size=*/20}},
         {AIE4::fixup_aie4_20 /*(FormatSize=12, Flag=Unrestricted)*/,
          AIE4::fixup_aie4_28 /*(FormatSize=12, Flag=Unrestricted)*/,
          AIE4::fixup_aie4_52 /*(FormatSize=12, Flag=Unrestricted)*/}},
        {{{/*Offset=*/29, /*Size=*/20}},
         {AIE4::fixup_aie4_21 /*(FormatSize=14, Flag=Unrestricted)*/,
          AIE4::fixup_aie4_22 /*(FormatSize=16, Flag=Unrestricted)*/,
          AIE4::fixup_aie4_23 /*(FormatSize=18, Flag=Unrestricted)*/,
          AIE4::fixup_aie4_29 /*(FormatSize=14, Flag=Unrestricted)*/,
          AIE4::fixup_aie4_30 /*(FormatSize=16, Flag=Unrestricted)*/,
          AIE4::fixup_aie4_31 /*(FormatSize=18, Flag=Unrestricted)*/,
          AIE4::fixup_aie4_53 /*(FormatSize=14, Flag=Unrestricted)*/,
          AIE4::fixup_aie4_54 /*(FormatSize=16, Flag=Unrestricted)*/,
          AIE4::fixup_aie4_55 /*(FormatSize=18, Flag=Unrestricted)*/}},
        {{{/*Offset=*/69, /*Size=*/20}},
         {AIE4::fixup_aie4_24 /*(FormatSize=20, Flag=Unrestricted)*/,
          AIE4::fixup_aie4_32 /*(FormatSize=20, Flag=Unrestricted)*/,
          AIE4::fixup_aie4_56 /*(FormatSize=20, Flag=Unrestricted)*/}},
        {{{/*Offset=*/170, /*Size=*/20}},
         {AIE4::fixup_aie4_33 /*(FormatSize=32, Flag=Unrestricted)*/}},
        {{{/*Offset=*/10, /*Size=*/20}},
         {AIE4::fixup_aie4_34 /*(FormatSize=8, Flag=Unrestricted)*/}},
        {{{/*Offset=*/35, /*Size=*/20}},
         {AIE4::fixup_aie4_35 /*(FormatSize=10, Flag=Unrestricted)*/}},
        {{{/*Offset=*/53, /*Size=*/20}},
         {AIE4::fixup_aie4_36 /*(FormatSize=12, Flag=Unrestricted)*/}},
        {{{/*Offset=*/34, /*Size=*/20}},
         {AIE4::fixup_aie4_37 /*(FormatSize=14, Flag=Unrestricted)*/,
          AIE4::fixup_aie4_38 /*(FormatSize=16, Flag=Unrestricted)*/,
          AIE4::fixup_aie4_39 /*(FormatSize=18, Flag=Unrestricted)*/}},
        {{{/*Offset=*/74, /*Size=*/20}},
         {AIE4::fixup_aie4_40 /*(FormatSize=20, Flag=Unrestricted)*/}},
        {{{/*Offset=*/160, /*Size=*/21}, {/*Offset=*/188, /*Size=*/11}},
         {AIE4::fixup_aie4_41 /*(FormatSize=32, Flag=Unrestricted)*/}},
        {{{/*Offset=*/0, /*Size=*/21}, {/*Offset=*/28, /*Size=*/11}},
         {AIE4::fixup_aie4_42 /*(FormatSize=8, Flag=Unrestricted)*/}},
        {{{/*Offset=*/25, /*Size=*/21}, {/*Offset=*/53, /*Size=*/11}},
         {AIE4::fixup_aie4_43 /*(FormatSize=10, Flag=Unrestricted)*/}},
        {{{/*Offset=*/43, /*Size=*/21}, {/*Offset=*/71, /*Size=*/11}},
         {AIE4::fixup_aie4_44 /*(FormatSize=12, Flag=Unrestricted)*/}},
        {{{/*Offset=*/24, /*Size=*/21}, {/*Offset=*/52, /*Size=*/11}},
         {AIE4::fixup_aie4_45 /*(FormatSize=14, Flag=Unrestricted)*/,
          AIE4::fixup_aie4_46 /*(FormatSize=16, Flag=Unrestricted)*/,
          AIE4::fixup_aie4_47 /*(FormatSize=18, Flag=Unrestricted)*/}},
        {{{/*Offset=*/64, /*Size=*/21}, {/*Offset=*/92, /*Size=*/11}},
         {AIE4::fixup_aie4_48 /*(FormatSize=20, Flag=Unrestricted)*/}}};

/// Size of the (instruction) Format targeted by each AIE4 fixups
const std::map<unsigned, unsigned> AIE4FixupFormatSize = {
    {AIE4::fixup_aie4_1, 8},   {AIE4::fixup_aie4_2, 4},
    {AIE4::fixup_aie4_3, 4},   {AIE4::fixup_aie4_4, 8},
    {AIE4::fixup_aie4_5, 8},   {AIE4::fixup_aie4_6, 8},
    {AIE4::fixup_aie4_7, 8},   {AIE4::fixup_aie4_8, 8},
    {AIE4::fixup_aie4_9, 4},   {AIE4::fixup_aie4_10, 4},
    {AIE4::fixup_aie4_11, 4},  {AIE4::fixup_aie4_12, 4},
    {AIE4::fixup_aie4_13, 4},  {AIE4::fixup_aie4_14, 8},
    {AIE4::fixup_aie4_15, 20}, {AIE4::fixup_aie4_16, 10},
    {AIE4::fixup_aie4_17, 32}, {AIE4::fixup_aie4_18, 8},
    {AIE4::fixup_aie4_19, 10}, {AIE4::fixup_aie4_20, 12},
    {AIE4::fixup_aie4_21, 14}, {AIE4::fixup_aie4_22, 16},
    {AIE4::fixup_aie4_23, 18}, {AIE4::fixup_aie4_24, 20},
    {AIE4::fixup_aie4_25, 32}, {AIE4::fixup_aie4_26, 8},
    {AIE4::fixup_aie4_27, 10}, {AIE4::fixup_aie4_28, 12},
    {AIE4::fixup_aie4_29, 14}, {AIE4::fixup_aie4_30, 16},
    {AIE4::fixup_aie4_31, 18}, {AIE4::fixup_aie4_32, 20},
    {AIE4::fixup_aie4_33, 32}, {AIE4::fixup_aie4_34, 8},
    {AIE4::fixup_aie4_35, 10}, {AIE4::fixup_aie4_36, 12},
    {AIE4::fixup_aie4_37, 14}, {AIE4::fixup_aie4_38, 16},
    {AIE4::fixup_aie4_39, 18}, {AIE4::fixup_aie4_40, 20},
    {AIE4::fixup_aie4_41, 32}, {AIE4::fixup_aie4_42, 8},
    {AIE4::fixup_aie4_43, 10}, {AIE4::fixup_aie4_44, 12},
    {AIE4::fixup_aie4_45, 14}, {AIE4::fixup_aie4_46, 16},
    {AIE4::fixup_aie4_47, 18}, {AIE4::fixup_aie4_48, 20},
    {AIE4::fixup_aie4_49, 32}, {AIE4::fixup_aie4_50, 8},
    {AIE4::fixup_aie4_51, 10}, {AIE4::fixup_aie4_52, 12},
    {AIE4::fixup_aie4_53, 14}, {AIE4::fixup_aie4_54, 16},
    {AIE4::fixup_aie4_55, 18}, {AIE4::fixup_aie4_56, 20}};

/// Map between each supported fixup and a flag indicating the signedness
const std::map<unsigned, FixupFlag> AIE4FixupFlagMap = {
    {AIE4::fixup_aie4_1, FixupFlag::Unrestricted},
    {AIE4::fixup_aie4_2, FixupFlag::Unrestricted},
    {AIE4::fixup_aie4_3, FixupFlag::Unrestricted},
    {AIE4::fixup_aie4_4, FixupFlag::Unrestricted},
    {AIE4::fixup_aie4_5, FixupFlag::Unrestricted},
    {AIE4::fixup_aie4_6, FixupFlag::Unrestricted},
    {AIE4::fixup_aie4_7, FixupFlag::Unrestricted},
    {AIE4::fixup_aie4_8, FixupFlag::Unrestricted},
    {AIE4::fixup_aie4_9, FixupFlag::Unrestricted},
    {AIE4::fixup_aie4_10, FixupFlag::Unrestricted},
    {AIE4::fixup_aie4_11, FixupFlag::Unrestricted},
    {AIE4::fixup_aie4_12, FixupFlag::Unrestricted},
    {AIE4::fixup_aie4_13, FixupFlag::Unrestricted},
    {AIE4::fixup_aie4_14, FixupFlag::Unrestricted},
    {AIE4::fixup_aie4_15, FixupFlag::Unrestricted},
    {AIE4::fixup_aie4_16, FixupFlag::Unrestricted},
    {AIE4::fixup_aie4_17, FixupFlag::Unrestricted},
    {AIE4::fixup_aie4_18, FixupFlag::Unrestricted},
    {AIE4::fixup_aie4_19, FixupFlag::Unrestricted},
    {AIE4::fixup_aie4_20, FixupFlag::Unrestricted},
    {AIE4::fixup_aie4_21, FixupFlag::Unrestricted},
    {AIE4::fixup_aie4_22, FixupFlag::Unrestricted},
    {AIE4::fixup_aie4_23, FixupFlag::Unrestricted},
    {AIE4::fixup_aie4_24, FixupFlag::Unrestricted},
    {AIE4::fixup_aie4_25, FixupFlag::Unrestricted},
    {AIE4::fixup_aie4_26, FixupFlag::Unrestricted},
    {AIE4::fixup_aie4_27, FixupFlag::Unrestricted},
    {AIE4::fixup_aie4_28, FixupFlag::Unrestricted},
    {AIE4::fixup_aie4_29, FixupFlag::Unrestricted},
    {AIE4::fixup_aie4_30, FixupFlag::Unrestricted},
    {AIE4::fixup_aie4_31, FixupFlag::Unrestricted},
    {AIE4::fixup_aie4_32, FixupFlag::Unrestricted},
    {AIE4::fixup_aie4_33, FixupFlag::Unrestricted},
    {AIE4::fixup_aie4_34, FixupFlag::Unrestricted},
    {AIE4::fixup_aie4_35, FixupFlag::Unrestricted},
    {AIE4::fixup_aie4_36, FixupFlag::Unrestricted},
    {AIE4::fixup_aie4_37, FixupFlag::Unrestricted},
    {AIE4::fixup_aie4_38, FixupFlag::Unrestricted},
    {AIE4::fixup_aie4_39, FixupFlag::Unrestricted},
    {AIE4::fixup_aie4_40, FixupFlag::Unrestricted},
    {AIE4::fixup_aie4_41, FixupFlag::Unrestricted},
    {AIE4::fixup_aie4_42, FixupFlag::Unrestricted},
    {AIE4::fixup_aie4_43, FixupFlag::Unrestricted},
    {AIE4::fixup_aie4_44, FixupFlag::Unrestricted},
    {AIE4::fixup_aie4_45, FixupFlag::Unrestricted},
    {AIE4::fixup_aie4_46, FixupFlag::Unrestricted},
    {AIE4::fixup_aie4_47, FixupFlag::Unrestricted},
    {AIE4::fixup_aie4_48, FixupFlag::Unrestricted},
    {AIE4::fixup_aie4_49, FixupFlag::Unrestricted},
    {AIE4::fixup_aie4_50, FixupFlag::Unrestricted},
    {AIE4::fixup_aie4_51, FixupFlag::Unrestricted},
    {AIE4::fixup_aie4_52, FixupFlag::Unrestricted},
    {AIE4::fixup_aie4_53, FixupFlag::Unrestricted},
    {AIE4::fixup_aie4_54, FixupFlag::Unrestricted},
    {AIE4::fixup_aie4_55, FixupFlag::Unrestricted},
    {AIE4::fixup_aie4_56, FixupFlag::Unrestricted}};

// Allow overriding the factory function (e.g., for custom AIE4MCFixupKinds
// subclass)
#ifndef AIE4_CUSTOM_FIXUP_KINDS
std::unique_ptr<AIEMCFixupKinds> llvm::createAIE4MCFixupKinds() {
  return std::make_unique<AIEMCFixupKinds>(
      AIE4FixupFieldsInfos, AIE4FixupFieldsMapper, AIE4FixupFormatSize,
      AIE4FixupFlagMap, AIE4InstrFixupFlags);
}
#endif // AIE4_CUSTOM_FIXUP_KINDS

#endif // GET_MCFIXUPKINDS_IMPLEM

#ifdef RELOCS_DEFINITIONS
#undef RELOCS_DEFINITIONS

// The following declarations must be copied in a separate file at
// llvm/include/llvm/BinaryFormat/ELFRelocs/AIE4.def
#ifndef ELF_RELOC
#error "ELF_RELOC must be defined"
#endif

ELF_RELOC(R_AIE4_1, 1)
ELF_RELOC(R_AIE4_2, 2)
ELF_RELOC(R_AIE4_3, 3)
ELF_RELOC(R_AIE4_4, 4)
ELF_RELOC(R_AIE4_5, 5)
ELF_RELOC(R_AIE4_6, 6)
ELF_RELOC(R_AIE4_7, 7)
ELF_RELOC(R_AIE4_8, 8)
ELF_RELOC(R_AIE4_9, 9)
ELF_RELOC(R_AIE4_10, 10)
ELF_RELOC(R_AIE4_11, 11)
ELF_RELOC(R_AIE4_12, 12)
ELF_RELOC(R_AIE4_13, 13)
ELF_RELOC(R_AIE4_14, 14)
ELF_RELOC(R_AIE4_15, 15)
ELF_RELOC(R_AIE4_16, 16)
ELF_RELOC(R_AIE4_17, 17)
ELF_RELOC(R_AIE4_18, 18)
ELF_RELOC(R_AIE4_19, 19)
ELF_RELOC(R_AIE4_20, 20)
ELF_RELOC(R_AIE4_21, 21)
ELF_RELOC(R_AIE4_22, 22)
ELF_RELOC(R_AIE4_23, 23)
ELF_RELOC(R_AIE4_24, 24)
ELF_RELOC(R_AIE4_25, 25)
ELF_RELOC(R_AIE4_26, 26)
ELF_RELOC(R_AIE4_27, 27)
ELF_RELOC(R_AIE4_28, 28)
ELF_RELOC(R_AIE4_29, 29)
ELF_RELOC(R_AIE4_30, 30)
ELF_RELOC(R_AIE4_31, 31)
ELF_RELOC(R_AIE4_32, 32)
ELF_RELOC(R_AIE4_33, 33)
ELF_RELOC(R_AIE4_34, 34)
ELF_RELOC(R_AIE4_35, 35)
ELF_RELOC(R_AIE4_36, 36)
ELF_RELOC(R_AIE4_37, 37)
ELF_RELOC(R_AIE4_38, 38)
ELF_RELOC(R_AIE4_39, 39)
ELF_RELOC(R_AIE4_40, 40)
ELF_RELOC(R_AIE4_41, 41)
ELF_RELOC(R_AIE4_42, 42)
ELF_RELOC(R_AIE4_43, 43)
ELF_RELOC(R_AIE4_44, 44)
ELF_RELOC(R_AIE4_45, 45)
ELF_RELOC(R_AIE4_46, 46)
ELF_RELOC(R_AIE4_47, 47)
ELF_RELOC(R_AIE4_48, 48)
ELF_RELOC(R_AIE4_49, 49)
ELF_RELOC(R_AIE4_50, 50)
ELF_RELOC(R_AIE4_51, 51)
ELF_RELOC(R_AIE4_52, 52)
ELF_RELOC(R_AIE4_53, 53)
ELF_RELOC(R_AIE4_54, 54)
ELF_RELOC(R_AIE4_55, 55)
ELF_RELOC(R_AIE4_56, 56)
ELF_RELOC(R_AIE4_57, 57)
ELF_RELOC(R_AIE4_58, 58)
ELF_RELOC(R_AIE4_59, 59)
ELF_RELOC(R_AIE4_60, 60)
ELF_RELOC(R_AIE4_61, 61)
ELF_RELOC(R_AIE4_62, 62)
ELF_RELOC(R_AIE4_63, 63)
ELF_RELOC(R_AIE4_64, 64)
ELF_RELOC(R_AIE4_65, 65)
ELF_RELOC(R_AIE4_66, 66)
ELF_RELOC(R_AIE4_67, 67)
ELF_RELOC(R_AIE4_68, 68)

#endif // RELOCS_DEFINITIONS
