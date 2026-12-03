//===- AIE4_rela.inc --------------------------------------------*- C++ -*-===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2025-2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//

// 1 : (symbol_addr_AR  + addend )  :  u5 [4..0]@29 in iword[8]
// with default addend 0
case 1:
checkUInt(ctx, Loc, Val, 5, rel);
patch8bytes(Loc, Val, 4, 0, 29);
return;

// 2 : (symbol_addr_AR  + addend )  :  w7 [6..0]@11 in iword[4]
// with default addend 0
case 2:
checkUInt(ctx, Loc, Val, 7, rel);
patch4bytes(Loc, Val, 6, 0, 11);
return;

// 3 : (symbol_addr_AR  + addend )  :  w11 [10..6]@0 [5..0]@11 in iword[4]
// with default addend 0
case 3:
checkUInt(ctx, Loc, Val, 11, rel);
patch4bytes(Loc, Val, 10, 6, 0);
patch4bytes(Loc, Val, 5, 0, 11);
return;

// 4 : (symbol_addr_AR  + addend )  :  u5 [4..0]@21 in iword[8]
// with default addend 0
case 4:
checkUInt(ctx, Loc, Val, 5, rel);
patch8bytes(Loc, Val, 4, 0, 21);
return;

// 5 : (symbol_addr_AR  + addend )  :  w11 [10..6]@0 [5..0]@11 in iword[8]
// with default addend 0
case 5:
checkUInt(ctx, Loc, Val, 11, rel);
patch8bytes(Loc, Val, 10, 6, 0);
patch8bytes(Loc, Val, 5, 0, 11);
return;

// 6 : (symbol_addr_AR  + addend )  :  w7 [6..0]@11 in iword[8]
// with default addend 0
case 6:
checkUInt(ctx, Loc, Val, 7, rel);
patch8bytes(Loc, Val, 6, 0, 11);
return;

// 7 : (symbol_addr_AR  + addend )  :  w11 [10..7]@35 [6..0]@28 in iword[8]
// with default addend 0
case 7:
checkUInt(ctx, Loc, Val, 11, rel);
patch8bytes(Loc, Val, 10, 7, 35);
patch8bytes(Loc, Val, 6, 0, 28);
return;

// 8 : (symbol_addr_AR  + addend )  :  u5 [4..0]@24 in iword[8]
// with default addend 0
case 8:
checkUInt(ctx, Loc, Val, 5, rel);
patch8bytes(Loc, Val, 4, 0, 24);
return;

// 9 : (symbol_addr_AR  + addend )  :  u5 [4..0]@3 in iword[4]
// with default addend 0
case 9:
checkUInt(ctx, Loc, Val, 5, rel);
patch4bytes(Loc, Val, 4, 0, 3);
return;

// 10: (symbol_addr_AR  + addend )  :  u5 [4..0]@8 in iword[4]
// with default addend 0
case 10:
checkUInt(ctx, Loc, Val, 5, rel);
patch4bytes(Loc, Val, 4, 0, 8);
return;

// 11: (symbol_addr_AR  + addend )  :  u5 [4..0]@0 in iword[4]
// with default addend 0
case 11:
checkUInt(ctx, Loc, Val, 5, rel);
patch4bytes(Loc, Val, 4, 0, 0);
return;

// 12: (symbol_addr_AR  + addend )  :  w11 [10..7]@14 [6..0]@7 in iword[4]
// with default addend 0
case 12:
checkUInt(ctx, Loc, Val, 11, rel);
patch4bytes(Loc, Val, 10, 7, 14);
patch4bytes(Loc, Val, 6, 0, 7);
return;

// 13: (symbol_addr_AR  + addend )  :  u5 [4..0]@4 in iword[4]
// with default addend 0
case 13:
checkUInt(ctx, Loc, Val, 5, rel);
patch4bytes(Loc, Val, 4, 0, 4);
return;

// 14: (symbol_addr_AR  + addend )  :  w11 [10..2]@0 [1..0]@16 in iword[8]
// with default addend 0
case 14:
checkUInt(ctx, Loc, Val, 11, rel);
patch8bytes(Loc, Val, 10, 2, 0);
patch8bytes(Loc, Val, 1, 0, 16);
return;

// 15: (symbol_addr_AR  + addend )  :  w11 [10..2]@0 [1..0]@16 in iword[20]
// with default addend 0
case 15:
checkUInt(ctx, Loc, Val, 11, rel);
patch20bytes(Loc, Val, 10, 2, 0);
patch20bytes(Loc, Val, 1, 0, 16);
return;

// 16: (symbol_addr_AR  + addend )  :  w11 [10..2]@0 [1..0]@16 in iword[10]
// with default addend 0
case 16:
checkUInt(ctx, Loc, Val, 11, rel);
patch10bytes(Loc, Val, 10, 2, 0);
patch10bytes(Loc, Val, 1, 0, 16);
return;

// 17 : (symbol_addr_AR  + addend )  :  addr [19..0]@165 in iword[32] nostrict
// // with default addend 0
case 17:
checkUInt(ctx, Loc, Val, 20, rel);
patch32bytes(Loc, Val, 19, 0, 165);
return;

// 18 : (symbol_addr_AR  + addend )  :  addr [19..0]@5 in iword[8] nostrict //
// with default addend 0
case 18:
checkUInt(ctx, Loc, Val, 20, rel);
patch8bytes(Loc, Val, 19, 0, 5);
return;

// 19 : (symbol_addr_AR  + addend )  :  addr [19..0]@30 in iword[10] nostrict //
// with default addend 0
case 19:
checkUInt(ctx, Loc, Val, 20, rel);
patch10bytes(Loc, Val, 19, 0, 30);
return;

// 20 : (symbol_addr_AR  + addend )  :  addr [19..0]@48 in iword[12] nostrict //
// with default addend 0
case 20:
checkUInt(ctx, Loc, Val, 20, rel);
patch12bytes(Loc, Val, 19, 0, 48);
return;

// 21 : (symbol_addr_AR  + addend )  :  addr [19..0]@29 in iword[14] nostrict //
// with default addend 0
case 21:
checkUInt(ctx, Loc, Val, 20, rel);
patch14bytes(Loc, Val, 19, 0, 29);
return;

// 22 : (symbol_addr_AR  + addend )  :  addr [19..0]@29 in iword[16] nostrict //
// with default addend 0
case 22:
checkUInt(ctx, Loc, Val, 20, rel);
patch16bytes(Loc, Val, 19, 0, 29);
return;

// 23 : (symbol_addr_AR  + addend )  :  addr [19..0]@29 in iword[18] nostrict //
// with default addend 0
case 23:
checkUInt(ctx, Loc, Val, 20, rel);
patch18bytes(Loc, Val, 19, 0, 29);
return;

// 24 : (symbol_addr_AR  + addend )  :  addr [19..0]@69 in iword[20] nostrict //
// with default addend 0
case 24:
checkUInt(ctx, Loc, Val, 20, rel);
patch20bytes(Loc, Val, 19, 0, 69);
return;

// 25 : ((symbol_addr_AR  + addend )  - item_addr_AR )  :  adre [19..0]@165 in
// iword[32] nostrict      // with default addend 0
case 25:
checkInt(ctx, Loc, Val, 20, rel);
patch32bytes(Loc, Val, 19, 0, 165);
return;

// 26 : ((symbol_addr_AR  + addend )  - item_addr_AR )  :  adre [19..0]@5 in
// iword[8] nostrict      // with default addend 0
case 26:
checkInt(ctx, Loc, Val, 20, rel);
patch8bytes(Loc, Val, 19, 0, 5);
return;

// 27 : ((symbol_addr_AR  + addend )  - item_addr_AR )  :  adre [19..0]@30 in
// iword[10] nostrict      // with default addend 0
case 27:
checkInt(ctx, Loc, Val, 20, rel);
patch10bytes(Loc, Val, 19, 0, 30);
return;

// 28 : ((symbol_addr_AR  + addend )  - item_addr_AR )  :  adre [19..0]@48 in
// iword[12] nostrict      // with default addend 0
case 28:
checkInt(ctx, Loc, Val, 20, rel);
patch12bytes(Loc, Val, 19, 0, 48);
return;

// 29 : ((symbol_addr_AR  + addend )  - item_addr_AR )  :  adre [19..0]@29 in
// iword[14] nostrict      // with default addend 0
case 29:
checkInt(ctx, Loc, Val, 20, rel);
patch14bytes(Loc, Val, 19, 0, 29);
return;

// 30 : ((symbol_addr_AR  + addend )  - item_addr_AR )  :  adre [19..0]@29 in
// iword[16] nostrict      // with default addend 0
case 30:
checkInt(ctx, Loc, Val, 20, rel);
patch16bytes(Loc, Val, 19, 0, 29);
return;

// 31 : ((symbol_addr_AR  + addend )  - item_addr_AR )  :  adre [19..0]@29 in
// iword[18] nostrict      // with default addend 0
case 31:
checkInt(ctx, Loc, Val, 20, rel);
patch18bytes(Loc, Val, 19, 0, 29);
return;

// 32 : ((symbol_addr_AR  + addend )  - item_addr_AR )  :  adre [19..0]@69 in
// iword[20] nostrict      // with default addend 0
case 32:
checkInt(ctx, Loc, Val, 20, rel);
patch20bytes(Loc, Val, 19, 0, 69);
return;

// 33 : ((symbol_addr_AR  + addend )  - item_addr_AR )  :  adre [19..0]@170 in
// iword[32] nostrict      // with default addend 0
case 33:
checkInt(ctx, Loc, Val, 20, rel);
patch32bytes(Loc, Val, 19, 0, 170);
return;

// 34 : ((symbol_addr_AR  + addend )  - item_addr_AR )  :  adre [19..0]@10 in
// iword[8] nostrict      // with default addend 0
case 34:
checkInt(ctx, Loc, Val, 20, rel);
patch8bytes(Loc, Val, 19, 0, 10);
return;

// 35 : ((symbol_addr_AR  + addend )  - item_addr_AR )  :  adre [19..0]@35 in
// iword[10] nostrict      // with default addend 0
case 35:
checkInt(ctx, Loc, Val, 20, rel);
patch10bytes(Loc, Val, 19, 0, 35);
return;

// 36 : ((symbol_addr_AR  + addend )  - item_addr_AR )  :  adre [19..0]@53 in
// iword[12] nostrict      // with default addend 0
case 36:
checkInt(ctx, Loc, Val, 20, rel);
patch12bytes(Loc, Val, 19, 0, 53);
return;

// 37 : ((symbol_addr_AR  + addend )  - item_addr_AR )  :  adre [19..0]@34 in
// iword[14] nostrict      // with default addend 0
case 37:
checkInt(ctx, Loc, Val, 20, rel);
patch14bytes(Loc, Val, 19, 0, 34);
return;

// 38 : ((symbol_addr_AR  + addend )  - item_addr_AR )  :  adre [19..0]@34 in
// iword[16] nostrict      // with default addend 0
case 38:
checkInt(ctx, Loc, Val, 20, rel);
patch16bytes(Loc, Val, 19, 0, 34);
return;

// 39 : ((symbol_addr_AR  + addend )  - item_addr_AR )  :  adre [19..0]@34 in
// iword[18] nostrict      // with default addend 0
case 39:
checkInt(ctx, Loc, Val, 20, rel);
patch18bytes(Loc, Val, 19, 0, 34);
return;

// 40 : ((symbol_addr_AR  + addend )  - item_addr_AR )  :  adre [19..0]@74 in
// iword[20] nostrict      // with default addend 0
case 40:
checkInt(ctx, Loc, Val, 20, rel);
patch20bytes(Loc, Val, 19, 0, 74);
return;

// 41 : (symbol_addr_AR  + addend )  :  w32 [31..11]@160 [10..0]@188 in
// iword[32]      // with default addend 0
case 41:
checkUInt(ctx, Loc, Val, 20, rel);
patch32bytes(Loc, Val, 31, 11, 160);
patch32bytes(Loc, Val, 10, 0, 188);
return;

// 42 : (symbol_addr_AR  + addend )  :  w32 [31..11]@0 [10..0]@28 in iword[8] //
// with default addend 0
case 42:
checkUInt(ctx, Loc, Val, 20, rel);
patch8bytes(Loc, Val, 31, 11, 0);
patch8bytes(Loc, Val, 10, 0, 28);
return;

// 43 : (symbol_addr_AR  + addend )  :  w32 [31..11]@25 [10..0]@53 in iword[10]
// // with default addend 0
case 43:
checkUInt(ctx, Loc, Val, 20, rel);
patch10bytes(Loc, Val, 31, 11, 25);
patch10bytes(Loc, Val, 10, 0, 53);
return;

// 44 : (symbol_addr_AR  + addend )  :  w32 [31..11]@43 [10..0]@71 in iword[12]
// // with default addend 0
case 44:
checkUInt(ctx, Loc, Val, 20, rel);
patch12bytes(Loc, Val, 31, 11, 43);
patch12bytes(Loc, Val, 10, 0, 71);
return;

// 45 : (symbol_addr_AR  + addend )  :  w32 [31..11]@24 [10..0]@52 in iword[14]
// // with default addend 0
case 45:
checkUInt(ctx, Loc, Val, 20, rel);
patch14bytes(Loc, Val, 31, 11, 24);
patch14bytes(Loc, Val, 10, 0, 52);
return;

// 46 : (symbol_addr_AR  + addend )  :  w32 [31..11]@24 [10..0]@52 in iword[16]
// // with default addend 0
case 46:
checkUInt(ctx, Loc, Val, 20, rel);
patch16bytes(Loc, Val, 31, 11, 24);
patch16bytes(Loc, Val, 10, 0, 52);
return;

// 47 : (symbol_addr_AR  + addend )  :  w32 [31..11]@24 [10..0]@52 in iword[18]
// // with default addend 0
case 47:
checkUInt(ctx, Loc, Val, 20, rel);
patch18bytes(Loc, Val, 31, 11, 24);
patch18bytes(Loc, Val, 10, 0, 52);
return;

// 48 : (symbol_addr_AR  + addend )  :  w32 [31..11]@64 [10..0]@92 in iword[20]
// // with default addend 0
case 48:
checkUInt(ctx, Loc, Val, 20, rel);
patch20bytes(Loc, Val, 31, 11, 64);
patch20bytes(Loc, Val, 10, 0, 92);
return;

// 49 : ((symbol_addr_AR  + addend )  - item_addr_AR )  :  addr [19..0]@165 in
// iword[32] nostrict      // with default addend 0
// PC-relative for zero-overhead loop (ls_wm, le_wm)
case 49:
checkInt(ctx, Loc, Val, 20, rel);
patch32bytes(Loc, Val, 19, 0, 165);
return;

// 50 : ((symbol_addr_AR  + addend )  - item_addr_AR )  :  addr [19..0]@5 in
// iword[8] nostrict      // with default addend 0
// PC-relative for zero-overhead loop (ls_wm, le_wm)
case 50:
checkInt(ctx, Loc, Val, 20, rel);
patch8bytes(Loc, Val, 19, 0, 5);
return;

// 51 : ((symbol_addr_AR  + addend )  - item_addr_AR )  :  addr [19..0]@30 in
// iword[10] nostrict      // with default addend 0
// PC-relative for zero-overhead loop (ls_wm, le_wm)
case 51:
checkInt(ctx, Loc, Val, 20, rel);
patch10bytes(Loc, Val, 19, 0, 30);
return;

// 52 : ((symbol_addr_AR  + addend )  - item_addr_AR )  :  addr [19..0]@48 in
// iword[12] nostrict      // with default addend 0
// PC-relative for zero-overhead loop (ls_wm, le_wm)
case 52:
checkInt(ctx, Loc, Val, 20, rel);
patch12bytes(Loc, Val, 19, 0, 48);
return;

// 53 : ((symbol_addr_AR  + addend )  - item_addr_AR )  :  addr [19..0]@29 in
// iword[14] nostrict      // with default addend 0
// PC-relative for zero-overhead loop (ls_wm, le_wm)
case 53:
checkInt(ctx, Loc, Val, 20, rel);
patch14bytes(Loc, Val, 19, 0, 29);
return;

// 54 : ((symbol_addr_AR  + addend )  - item_addr_AR )  :  addr [19..0]@29 in
// iword[16] nostrict      // with default addend 0
// PC-relative for zero-overhead loop (ls_wm, le_wm)
case 54:
checkInt(ctx, Loc, Val, 20, rel);
patch16bytes(Loc, Val, 19, 0, 29);
return;

// 55 : ((symbol_addr_AR  + addend )  - item_addr_AR )  :  addr [19..0]@29 in
// iword[18] nostrict      // with default addend 0
// PC-relative for zero-overhead loop (ls_wm, le_wm)
case 55:
checkInt(ctx, Loc, Val, 20, rel);
patch18bytes(Loc, Val, 19, 0, 29);
return;

// 56 : ((symbol_addr_AR  + addend )  - item_addr_AR )  :  addr [19..0]@69 in
// iword[20] nostrict      // with default addend 0
// PC-relative for zero-overhead loop (ls_wm, le_wm)
case 56:
checkInt(ctx, Loc, Val, 20, rel);
patch20bytes(Loc, Val, 19, 0, 69);
return;
