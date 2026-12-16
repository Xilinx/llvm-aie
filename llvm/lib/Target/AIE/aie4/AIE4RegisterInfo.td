//===- AIE4RegisterInfo.td -------------------------------*- tablegen -*-===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2025-2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//
//===----------------------------------------------------------------------===//
//  Declarations that describe the AIE4 Register files
//===----------------------------------------------------------------------===//

include "AIEBaseRegisterInfo.td"

let Namespace = "AIE4" in {

class AIE4_0BitReg<string n, list<Register> subregs = [], list<Register> aliases = []> : Register<n> {
  let SubRegs = subregs;
  let Aliases = aliases;
}
class AIE4_1BitReg<bits<1> Enc, string n, list<Register> subregs = [], list<Register> aliases = []> : Register<n> {
  let HWEncoding{0 - 0} = Enc;
  let SubRegs = subregs;
  let Aliases = aliases;
}
class AIE4_2BitReg<bits<2> Enc, string n, list<Register> subregs = [], list<Register> aliases = []> : Register<n> {
  let HWEncoding{1 - 0} = Enc;
  let SubRegs = subregs;
  let Aliases = aliases;
}
class AIE4_3BitReg<bits<3> Enc, string n, list<Register> subregs = [], list<Register> aliases = []> : Register<n> {
  let HWEncoding{2 - 0} = Enc;
  let SubRegs = subregs;
  let Aliases = aliases;
}

class AIE4_4BitReg<bits<4> Enc, string n, list<Register> subregs = []> : Register<n> {
  let HWEncoding{3 - 0} = Enc;
  let SubRegs = subregs;
}

class AIE4_5BitReg<bits<5> Enc, string n, list<Register> subregs = []> : Register<n> {
  let HWEncoding{4 - 0} = Enc;
  let SubRegs = subregs;
}

class AIE4_6BitReg<bits<6> Enc, string n, list<Register> subregs = []> : Register<n> {
  let HWEncoding{5 - 0} = Enc;
  let SubRegs = subregs;
}

class AIE4_7BitReg<bits<7> Enc, string n, list<Register> subregs = []> : Register<n> {
  let HWEncoding{6 - 0} = Enc;
  let SubRegs = subregs;
}

class AIE4_8BitReg<bits<8> Enc, string n, list<Register> subregs = []> : Register<n> {
  let HWEncoding{7 - 0} = Enc;
  let SubRegs = subregs;
}

// --- SCALAR REGISTERS (GPR) ---
foreach i = 0 - 15 in {
  def r #!mul(i,2): AIE4_4BitReg<i, "r" #!mul(i,2)>;
  def r #!add(!mul(i,2), 1): AIE4_4BitReg<i, "r" #!add(!mul(i,2), 1)>;
}

def sub_l_even : SubRegIndex<32,  0>;
def sub_l_odd  : SubRegIndex<32, 32>;

class AIE4LReg<bits<4> Enc, int first, int second> :
    AIE4_4BitReg<Enc, "r" # second # ":r" # first,
                  [!cast<Register>("r"#first),!cast<Register>("r"#second)]>;
foreach i = 0 - 15 in {
  let SubRegIndices = [sub_l_even, sub_l_odd], CoveredBySubRegs = 1 in
    def l # i : AIE4LReg<i, !mul(i,2), !add(!mul(i,2), 1)>;
}


// --- ADDRESSING REGISTERS ---
foreach i = 0 - 7 in {
  // Pointer registers
  def p #i : AIE4_3BitReg<i, "p" #i>;
  // Modifier registers
  def m #i : AIE4_3BitReg<i, "m" #i>;
  // Dimension count registers
  def dc #i : AIE4_3BitReg<i, "dc" #i>;
  // Dimension stride (jump) registers
  def dj #i : AIE4_3BitReg<i, "dj" #i>;
  // Dimension size registers
  def dn #i : AIE4_3BitReg<i, "dn" #i>;
}

def sub_mod        : SubRegIndex<20,  0>;
def sub_dim_size   : SubRegIndex<20, 20>;
def sub_dim_stride : SubRegIndex<20, 40>;
def sub_dim_count  : SubRegIndex<20, 60>;

foreach i = 0 - 7 in {
  let SubRegIndices = [sub_mod, sub_dim_size, sub_dim_stride, sub_dim_count], CoveredBySubRegs = 1 in
    def d #i : AIE4_3BitReg<i, "d" #i, [!cast<Register>("m" #i), 
                                        !cast<Register>("dn" #i),
                                        !cast<Register>("dj" #i),
                                        !cast<Register>("dc" #i)]>;
}

def sub_lo_dim : SubRegIndex<80,  0>;
def sub_hi_dim : SubRegIndex<80, 80>;

foreach i = 0 - 3 in {
  let SubRegIndices = [sub_lo_dim, sub_hi_dim], CoveredBySubRegs = 1 in
    def d #i #_3d: AIE4_3BitReg<i, "d" #i, [!cast<Register>("d" #i), 
                                            !cast<Register>("d" #!add(i, 4))]>;
}


// --- SHIFT REGISTERS ---
foreach i = 0 - 3 in {
  def s #i : AIE4_2BitReg<i, "s"#i>;
}


// --- INDEX REGISTERS ---
foreach i = 0 - 7 in {
  def idx #i : AIE4_3BitReg<i, "i"#i>;
}


// --- SPECIAL REGISTERS ---
foreach RegName = [
  "sp",
  "lr",
  "pc",
  "ls",
  "le",
  "lc",
  "CORE_ID",
] in {
  def RegName : AIE4_0BitReg<!tolower(RegName)>;
}

def lfh0 : AIE4_1BitReg<0, "lfh0">;
def lfh1 : AIE4_1BitReg<1, "lfh1">;
def lfl0 : AIE4_1BitReg<0,"lfl0">;
def lfl1 : AIE4_1BitReg<1,"lfl1">;
def sfl : AIE4_0BitReg<"sfl">;
def sfh : AIE4_0BitReg<"sfh">;

def sub_lo_fifo : SubRegIndex<1024,    0>;
def sub_hi_fifo : SubRegIndex<1024, 1024>;

let SubRegIndices = [sub_lo_fifo, sub_hi_fifo], CoveredBySubRegs = 1 in {
  def lf0 : AIE4_1BitReg<0, "lf0", [lfl0, lfh0]>;
  def lf1 : AIE4_1BitReg<1, "lf1", [lfl1, lfh1]>;
  def sf : AIE4_0BitReg<"sf", [sfl, sfh]>;
}

// Load-FIFO extra register. Holds the implicit "extra" state that POPX/FILLX
// carry between successive pops (see mFifoExtra below). It is deliberately NOT
// reserved in getReservedRegs so the allocator can keep the extra recurrence
// here instead of spilling it to Y/sfh.
def lfe : AIE4_0BitReg<"lfe">;

def lfsr_tile : AIE4_0BitReg<"lfsr_tile">;


// --- VECTOR REGISTERS ---
def sub_256_lo : SubRegIndex<256,   0>;
def sub_256_hi : SubRegIndex<256, 256>;
def sub_512_lo : SubRegIndex<512,   0>;
def sub_512_hi : SubRegIndex<512, 512>;

foreach i = 0 - 7 in {
  def wl #!mul(i,2) : AIE4_3BitReg<i, "wl" #!mul(i,2)>;
  def wl #!add(!mul(i,2), 1) : AIE4_3BitReg<i, "wl" #!add(!mul(i,2), 1)>;

  def wh #!mul(i,2) : AIE4_3BitReg<i, "wh" #!mul(i,2)>;
  def wh #!add(!mul(i,2), 1) : AIE4_3BitReg<i, "wh" #!add(!mul(i,2), 1)>;

  let SubRegIndices = [sub_256_lo, sub_256_hi], CoveredBySubRegs = 1 in {
    def x #!mul(i,2) : AIE4_3BitReg<i, "x" #!mul(i,2), [!cast<Register>("wl" #!mul(i,2)),
                                                        !cast<Register>("wh" #!mul(i,2))]>;
    def x #!add(!mul(i,2), 1) : AIE4_3BitReg<i, "x" #!add(!mul(i,2), 1), [!cast<Register>("wl" #!add(!mul(i,2), 1)),
                                                                          !cast<Register>("wh" #!add(!mul(i,2), 1))]>;
  }

  let SubRegIndices = [sub_512_lo, sub_512_hi], CoveredBySubRegs = 1 in
    def y #i : AIE4_3BitReg<i, "y" #i, [!cast<Register>("x" #!mul(i,2)),
                                        !cast<Register>("x" #!add(!mul(i,2), 1))]>;
}


// --- VECTOR BLOCK EXPONENT REGISTERS ---
def sub_8_lo   : SubRegIndex< 8,  0>;
def sub_8_hi   : SubRegIndex< 8,  8>;
def sub_16_lo  : SubRegIndex<16,  0>;
def sub_16_hi  : SubRegIndex<16, 16>;
def sub_24_lo  : SubRegIndex<24,  0>;
def sub_24_hi  : SubRegIndex<24, 24>;
def sub_48_lo  : SubRegIndex<48,  0>;
def sub_48_hi  : SubRegIndex<48, 48>;
def sub_weg_lo : SubRegIndex< 8,  0>;
def sub_weg_hi : SubRegIndex<24,  8>;
def sub_xeg_lo : SubRegIndex<16,  0>;
def sub_xeg_hi : SubRegIndex<48, 16>;
def sub_yeg_lo : SubRegIndex<32,  0>;
def sub_yeg_hi : SubRegIndex<96, 32>;

foreach i = 0 - 1 in {
  def wel #!mul(i,2) : AIE4_1BitReg<i, "wel" #!mul(i,2)>;
  def wel #!add(!mul(i,2), 1) : AIE4_1BitReg<i, "wel" #!add(!mul(i,2), 1)>;

  def weh #!mul(i,2) : AIE4_1BitReg<i, "weh" #!mul(i,2)>;
  def weh #!add(!mul(i,2), 1) : AIE4_1BitReg<i, "weh" #!add(!mul(i,2), 1)>;

  let SubRegIndices = [sub_8_lo, sub_8_hi], CoveredBySubRegs = 1 in {
    def xe #!mul(i,2) : AIE4_1BitReg<i, "xe" #!mul(i,2), [!cast<Register>("wel" #!mul(i,2)),
                                                          !cast<Register>("weh" #!mul(i,2))]>;
    def xe #!add(!mul(i,2), 1) : AIE4_1BitReg<i, "xe" #!add(!mul(i,2), 1), [!cast<Register>("wel" #!add(!mul(i,2), 1)),
                                                                            !cast<Register>("weh" #!add(!mul(i,2), 1))]>;
  }

  let SubRegIndices = [sub_16_lo, sub_16_hi], CoveredBySubRegs = 1 in
    def ye #i : AIE4_1BitReg<i, "ye" #i, [!cast<Register>("xe" #!mul(i,2)),
                                          !cast<Register>("xe" #!add(!mul(i,2), 1))]>;

  def wgl #!mul(i,2) : AIE4_1BitReg<i, "wgl" #!mul(i,2)>;
  def wgl #!add(!mul(i,2), 1) : AIE4_1BitReg<i, "wgl" #!add(!mul(i,2), 1)>;

  def wgh #!mul(i,2) : AIE4_1BitReg<i, "wgh" #!mul(i,2)>;
  def wgh #!add(!mul(i,2), 1) : AIE4_1BitReg<i, "wgh" #!add(!mul(i,2), 1)>;

  let SubRegIndices = [sub_24_lo, sub_24_hi], CoveredBySubRegs = 1 in {
    def xg #!mul(i,2) : AIE4_1BitReg<i, "xg" #!mul(i,2), [!cast<Register>("wgl" #!mul(i,2)),
                                                          !cast<Register>("wgh" #!mul(i,2))]>;
    def xg #!add(!mul(i,2), 1) : AIE4_1BitReg<i, "xg" #!add(!mul(i,2), 1), [!cast<Register>("wgl" #!add(!mul(i,2), 1)),
                                                                            !cast<Register>("wgh" #!add(!mul(i,2), 1))]>;
  }

  let SubRegIndices = [sub_48_lo, sub_48_hi], CoveredBySubRegs = 1 in
    def yg #i : AIE4_1BitReg<i, "yg" #i, [!cast<Register>("xg" #!mul(i,2)),
                                          !cast<Register>("xg" #!add(!mul(i,2), 1))]>;

  let SubRegIndices = [sub_weg_lo, sub_weg_hi], CoveredBySubRegs = 1 in {
    def wegl #!mul(i,2) : AIE4_1BitReg<i, "wegl" #!mul(i,2), [!cast<Register>("wel" #!mul(i,2)),
                                                              !cast<Register>("wgl" #!mul(i,2))]>;
    def wegl #!add(!mul(i,2), 1) : AIE4_1BitReg<i, "wegl" #!add(!mul(i,2), 1), [!cast<Register>("wel" #!add(!mul(i,2), 1)),
                                                                                !cast<Register>("wgl" #!add(!mul(i,2), 1))]>;
    def wegh #!mul(i,2) : AIE4_1BitReg<i, "wegh" #!mul(i,2), [!cast<Register>("weh" #!mul(i,2)),
                                                              !cast<Register>("wgh" #!mul(i,2))]>;
    def wegh #!add(!mul(i,2), 1) : AIE4_1BitReg<i, "wegh" #!add(!mul(i,2), 1), [!cast<Register>("weh" #!add(!mul(i,2), 1)),
                                                                                !cast<Register>("wgh" #!add(!mul(i,2), 1))]>;
  }

  let SubRegIndices = [sub_xeg_lo, sub_xeg_hi], CoveredBySubRegs = 1 in {
    def xeg #!mul(i,2) : AIE4_1BitReg<i, "xeg" #!mul(i,2), [!cast<Register>("xe" #!mul(i,2)),
                                                            !cast<Register>("xg" #!mul(i,2))]>;
    def xeg #!add(!mul(i,2), 1) : AIE4_1BitReg<i, "xeg" #!add(!mul(i,2), 1), [!cast<Register>("xe" #!add(!mul(i,2), 1)),
                                                                              !cast<Register>("xg" #!add(!mul(i,2), 1))]>;
  }

  let SubRegIndices = [sub_yeg_lo, sub_yeg_hi], CoveredBySubRegs = 1 in
    def yeg #i : AIE4_1BitReg<i, "yeg" #i, [!cast<Register>("ye" #i),
                                            !cast<Register>("yg" #i)]>;
}


// --- VECTOR MXINT8 DATA REGISTERS (AIE4B) ---
def sub_w   : SubRegIndex< 256,    0>;
def sub_weg : SubRegIndex<  32,  256>;
def sub_x   : SubRegIndex< 512,    0>;
def sub_xeg : SubRegIndex<  64,  512>;
def sub_mxi_y_lo : SubRegIndex<576,   0>;
def sub_mxi_y_hi : SubRegIndex<576, 576>;
def sub_mxi_x_lo : SubRegIndex<288,   0>;
def sub_mxi_x_hi : SubRegIndex<288, 288>;

foreach i = 0 - 1 in {
  let SubRegIndices = [sub_w, sub_weg], CoveredBySubRegs = 1 in {
    def mxi_wl #!mul(i,2) : AIE4_2BitReg<i, "mxi_wl" #!mul(i,2), [!cast<Register>("wl" #!mul(i,2)),
                                                                  !cast<Register>("wegl" #!mul(i,2))]>;
    def mxi_wl #!add(!mul(i,2), 1) : AIE4_2BitReg<i, "mxi_wl" #!add(!mul(i,2), 1), [!cast<Register>("wl" #!add(!mul(i,2), 1)),
                                                                                    !cast<Register>("wegl" #!add(!mul(i,2), 1))]>;

    def mxi_wh #!mul(i,2) : AIE4_2BitReg<i, "mxi_wh" #!mul(i,2), [!cast<Register>("wh" #!mul(i,2)),
                                                                  !cast<Register>("wegh" #!mul(i,2))]>;
    def mxi_wh #!add(!mul(i,2), 1) : AIE4_2BitReg<i, "mxi_wh" #!add(!mul(i,2), 1), [!cast<Register>("wh" #!add(!mul(i,2), 1)),
                                                                                    !cast<Register>("wegh" #!add(!mul(i,2), 1))]>;
  }

  let SubRegIndices = [sub_mxi_x_lo, sub_mxi_x_hi], CoveredBySubRegs = 1 in {
    def mxi_x #!mul(i,2) : AIE4_2BitReg<i, "mxi_x" #!mul(i,2), [!cast<Register>("mxi_wl" #!mul(i,2)),
                                                                !cast<Register>("mxi_wh" #!mul(i,2))]>;
    def mxi_x #!add(!mul(i,2), 1) : AIE4_2BitReg<i, "mxi_x" #!add(!mul(i,2), 1), [!cast<Register>("mxi_wl" #!add(!mul(i,2), 1)),
                                                                                  !cast<Register>("mxi_wh" #!add(!mul(i,2), 1))]>;
  }

  let SubRegIndices = [sub_mxi_y_lo, sub_mxi_y_hi], CoveredBySubRegs = 1 in
    def mxi_y #i : AIE4_1BitReg<i, "mxi_y" #i, [!cast<Register>("mxi_x" #!mul(i,2)),
                                                !cast<Register>("mxi_x" #!add(!mul(i,2), 1))]>;
}


// --- VECTOR MXFP8 DATA REGISTERS (AIE4B) ---
def sub_we : SubRegIndex< 8,  256>;
def sub_xe : SubRegIndex<16,  512>;
def sub_mxf_y_lo : SubRegIndex<528,   0>;
def sub_mxf_y_hi : SubRegIndex<528, 528>;
def sub_mxf_x_lo : SubRegIndex<264,   0>;
def sub_mxf_x_hi : SubRegIndex<264, 264>;

foreach i = 0 - 1 in {
  let SubRegIndices = [sub_w, sub_we], CoveredBySubRegs = 1 in {
    def mxf_wl #!mul(i,2) : AIE4_2BitReg<i, "mxf_wl" #!mul(i,2), [!cast<Register>("wl" #!mul(i,2)),
                                                                  !cast<Register>("wel" #!mul(i,2))]>;
    def mxf_wl #!add(!mul(i,2), 1) : AIE4_2BitReg<i, "mxf_wl" #!add(!mul(i,2), 1), [!cast<Register>("wl" #!add(!mul(i,2), 1)),
                                                                                    !cast<Register>("wel" #!add(!mul(i,2), 1))]>;

    def mxf_wh #!mul(i,2) : AIE4_2BitReg<i, "mxf_wh" #!mul(i,2), [!cast<Register>("wh" #!mul(i,2)),
                                                                  !cast<Register>("weh" #!mul(i,2))]>;
    def mxf_wh #!add(!mul(i,2), 1) : AIE4_2BitReg<i, "mxf_wh" #!add(!mul(i,2), 1), [!cast<Register>("wh" #!add(!mul(i,2), 1)),
                                                                                    !cast<Register>("weh" #!add(!mul(i,2), 1))]>;
  }

  let SubRegIndices = [sub_mxf_x_lo, sub_mxf_x_hi], CoveredBySubRegs = 1 in {
    def mxf_x #!mul(i,2) : AIE4_2BitReg<i, "mxf_x" #!mul(i,2), [!cast<Register>("mxf_wl" #!mul(i,2)),
                                                                !cast<Register>("mxf_wh" #!mul(i,2))]>;
    def mxf_x #!add(!mul(i,2), 1) : AIE4_2BitReg<i, "mxf_x" #!add(!mul(i,2), 1), [!cast<Register>("mxf_wl" #!add(!mul(i,2), 1)),
                                                                                  !cast<Register>("mxf_wh" #!add(!mul(i,2), 1))]>;
  }

  let SubRegIndices = [sub_mxf_y_lo, sub_mxf_y_hi], CoveredBySubRegs = 1 in
    def mxf_y #i : AIE4_1BitReg<i, "mxf_y" #i, [!cast<Register>("mxf_x" #!mul(i,2)),
                                                !cast<Register>("mxf_x" #!add(!mul(i,2), 1))]>;
}


// --- MATRIX INTEGER DATA ---
foreach i = 0 - 31 in {
  // def sub_za #i : SubRegIndex<1024, !mul(1024, i)>;

  def za #i : AIE4_5BitReg<i, "za"#i>;
}
// let SubRegIndices = !foreach(i, !range(32), !cast<SubRegIndex>("sub_za" #i)), CoveredBySubRegs = 1 in
def za : AIE4_0BitReg<"za", [], !foreach(i, !range(32), !cast<Register>("za" #i))>;
def zb : AIE4_0BitReg<"zb">;


// --- MATRIX SIGN DATA ---
foreach i = 0 - 31 in {
  // def sub_zsa #i : SubRegIndex<128, !mul(128, i)>;

  def zsa #i : AIE4_5BitReg<i, "zsa"#i>;
}
// let SubRegIndices = !foreach(i, !range(32), !cast<SubRegIndex>("sub_zsa" #i)), CoveredBySubRegs = 1 in
def zsa : AIE4_0BitReg<"zsa", [], !foreach(i, !range(32), !cast<Register>("zsa" #i))>;
def zsb : AIE4_0BitReg<"zsb">;

foreach i = 0 - 31 in {
  // def sub_zta #i : SubRegIndex<128, !mul(128, i)>;

  def zta #i : AIE4_5BitReg<i, "zta"#i>;
}
// let SubRegIndices = !foreach(i, !range(32), !cast<SubRegIndex>("sub_zta" #i)), CoveredBySubRegs = 1 in
def zta : AIE4_0BitReg<"zta", [], !foreach(i, !range(32), !cast<Register>("zta" #i))>;
def ztb : AIE4_0BitReg <"ztb">;


// --- MATRIX BLOCK EXPONENT REGISTER ---
foreach i = 0 - 31 in {
  // def sub_zea #i : SubRegIndex<32, !mul(32, i)>;

  def zea #i : AIE4_5BitReg<i, "zea"#i>;
}
// let SubRegIndices = !foreach(i, !range(32), !cast<SubRegIndex>("sub_zea" #i)), CoveredBySubRegs = 1 in
def zea : AIE4_0BitReg<"zea", [], !foreach(i, !range(32), !cast<Register>("zea" #i))>;
def zeb : AIE4_0BitReg<"zeb">;

foreach i = 0 - 31 in {
  // def sub_zga #i : SubRegIndex<96, !mul(96, i)>;

  def zga #i : AIE4_5BitReg<i, "zga"#i>;
}
// let SubRegIndices = !foreach(i, !range(32), !cast<SubRegIndex>("sub_zga" #i)), CoveredBySubRegs = 1 in
def zga : AIE4_0BitReg<"zga", [], !foreach(i, !range(32), !cast<Register>("zga" #i))>;
def zgb : AIE4_0BitReg<"zgb">;

foreach i = 0 - 31 in {
  // def sub_zega #i : SubRegIndex<128, !mul(128, i)>;

  def zega #i : AIE4_5BitReg<i, "zega"#i>;
}
// let SubRegIndices = !foreach(i, !range(32), !cast<SubRegIndex>("sub_zega" #i)), CoveredBySubRegs = 1 in
def zega : AIE4_0BitReg<"zega", [], !foreach(i, !range(32), !cast<Register>("zega" #i))>;
def zegb : AIE4_0BitReg<"zegb">;


// --- MATRIX NaN REGISTERS ---
def na : AIE4_0BitReg<"na">;
def nb : AIE4_0BitReg<"nb">;


// --- SPARSITY REGISTERS ---
foreach i = 0 - 5 in {
  // def sub_zqa_row #i : SubRegIndex<1024, !mul(1024, i)>;

  def zqa_r #i : AIE4_3BitReg<i, "zqa.r"#i>;
}
foreach i = 0 - 31 in {
  // def sub_zqa #i : SubRegIndex<192, !mul(192, i)>;

  def zqa #i : AIE4_5BitReg<i, "zqa"#i>;
}
// let SubRegIndices = !foreach(i, !range(32), !cast<SubRegIndex>("sub_zqa" #i)), CoveredBySubRegs = 1 in
def zqa : AIE4_0BitReg<"zqa", [],
            !listconcat(!foreach(i, !range(32), !cast<Register>("zqa" #i)),
                        !foreach(i, !range(6),  !cast<Register>("zqa_r" #i)))>;
def zqb : AIE4_0BitReg<"zqb">;

// --- MATRIX FP8 DATA ---
def sub_fza_z  : SubRegIndex<1024,    0>;
def sub_fza_zs : SubRegIndex< 128, 1024>;
foreach i = 0 - 31 in {
  // def sub_fza #i : SubRegIndex<1152, !mul(1152, i)>;

  let SubRegIndices = [sub_fza_z, sub_fza_zs], CoveredBySubRegs = 1 in
    def f_za #i : AIE4_5BitReg<i, "f_za"#i, [!cast<Register>("za" #i),
                                             !cast<Register>("zsa" #i)]>;
}
// let SubRegIndices = !foreach(i, !range(32), !cast<SubRegIndex>("sub_fza" #i)), CoveredBySubRegs = 1 in
def f_za : AIE4_0BitReg<"f_za", [], !foreach(i, !range(32), !cast<Register>("f_za" #i))>;
def f_zb : AIE4_0BitReg<"f_zb">;


// --- INTEGER DATA AND SPARSITY REGISTERS ---
// Model the sparsity composites (q_za/q_zb, qf_za/qf_zb) via register Aliases
// instead of SubRegIndices. The lanemask budget is exhausted by the mx matrix
// index registers (mxi_x/mxf_x), and these composites are never
// sub-register-accessed by selected instructions, so plain aliasing of the
// element registers is enough to keep element defs (za/zqa/f_za) live through a
// composite use (e.g. for dead-MI-elimination) without consuming lanemask bits.
def q_za : AIE4_0BitReg<"q_za", [],
    !listconcat([!cast<Register>("za"), !cast<Register>("zqa")],
                !foreach(i, !range(32), !cast<Register>("za" #i)),
                !foreach(i, !range(32), !cast<Register>("zqa" #i)))>;
def q_zb : AIE4_0BitReg<"q_zb", [], [!cast<Register>("zb"),
                                     !cast<Register>("zqb")]>;

// --- FP8 DATA AND SPARSITY REGISTERS ---
def qf_za : AIE4_0BitReg<"qf_za", [],
    !listconcat([!cast<Register>("f_za"), !cast<Register>("zqa")],
                !foreach(i, !range(32), !cast<Register>("f_za" #i)),
                !foreach(i, !range(32), !cast<Register>("zqa" #i)))>;
def qf_zb : AIE4_0BitReg<"qf_zb", [], [!cast<Register>("f_zb"),
                                       !cast<Register>("zqb")]>;


// --- MATRIX MXINT8 DATA ---
def sub_mxi_z_z : SubRegIndex<32768,     0>;
def sub_mxi_z_e : SubRegIndex< 4096, 32768>;

let SubRegIndices = [sub_mxi_z_z, sub_mxi_z_e], CoveredBySubRegs = 1 in {
  def mxi_za : AIE4_0BitReg<"mxi_za", [!cast<Register>("za"),
                                       !cast<Register>("zega")]>;
  def mxi_zb : AIE4_0BitReg<"mxi_zb", [!cast<Register>("zb"),
                                       !cast<Register>("zegb")]>;
}


// --- MATRIX MXFP8 DATA ---
def sub_mxf_z_z : SubRegIndex<36864,     0>;
def sub_mxf_z_e : SubRegIndex< 1024, 36864>;

let SubRegIndices = [sub_mxf_z_z, sub_mxf_z_e], CoveredBySubRegs = 1 in {
  def mxf_za : AIE4_0BitReg<"mxf_za", [!cast<Register>("f_za"),
                                       !cast<Register>("zea")]>;
  def mxf_zb : AIE4_0BitReg<"mxf_zb", [!cast<Register>("f_zb"),
                                       !cast<Register>("zeb")]>;
}


// --- ACCUMULATOR REGISTERS ---
def sub_512_acc_lo  : SubRegIndex< 512,    0>;
def sub_512_acc_hi  : SubRegIndex< 512,  512>;
def sub_1024_acc_lo : SubRegIndex<1024,    0>;
def sub_1024_acc_hi : SubRegIndex<1024, 1024>;

foreach i = 0 - 31 in {
  def bmall #i : AIE4_8BitReg<!add(!shl(i, 3), 0), "bmall" #i>;
  def bmalh #i : AIE4_8BitReg<!add(!shl(i, 3), 2), "bmalh" #i>;
  def bmahl #i : AIE4_8BitReg<!add(!shl(i, 3), 4), "bmahl" #i>;
  def bmahh #i : AIE4_8BitReg<!add(!shl(i, 3), 6), "bmahh" #i>;

  def bmbll #i : AIE4_8BitReg<!add(!shl(i, 3), 1), "bmbll" #i>;
  def bmblh #i : AIE4_8BitReg<!add(!shl(i, 3), 3), "bmblh" #i>;
  def bmbhl #i : AIE4_8BitReg<!add(!shl(i, 3), 5), "bmbhl" #i>;
  def bmbhh #i : AIE4_8BitReg<!add(!shl(i, 3), 7), "bmbhh" #i>;

  let SubRegIndices = [sub_512_acc_lo, sub_512_acc_hi], CoveredBySubRegs = 1 in {
    def cmal #i : AIE4_7BitReg<!add(!shl(i, 2), 0), "cmal" #i, [!cast<Register>("bmall" #i),
                                                                !cast<Register>("bmalh" #i)]>;
    def cmah #i : AIE4_7BitReg<!add(!shl(i, 2), 2), "cmah" #i, [!cast<Register>("bmahl" #i),
                                                                !cast<Register>("bmahh" #i)]>;

    def cmbl #i : AIE4_7BitReg<!add(!shl(i, 2), 1), "cmbl" #i, [!cast<Register>("bmbll" #i),
                                                                !cast<Register>("bmblh" #i)]>;
    def cmbh #i : AIE4_7BitReg<!add(!shl(i, 2), 3), "cmbh" #i, [!cast<Register>("bmbhl" #i),
                                                                !cast<Register>("bmbhh" #i)]>;
  }

  let SubRegIndices = [sub_1024_acc_lo, sub_1024_acc_hi], CoveredBySubRegs = 1 in {
    def dma #i : AIE4_6BitReg<!add(!shl(i, 1), 0), "dma" #i, [!cast<Register>("cmal" #i),
                                                              !cast<Register>("cmah" #i)]>;
    def dmb #i : AIE4_6BitReg<!add(!shl(i, 1), 1), "dmb" #i, [!cast<Register>("cmbl" #i),
                                                              !cast<Register>("cmbh" #i)]>;
  }
}

// TODO: Add the subregister dependencies between these registers that cover the
// entire register class and the 32 register in that register class
// Note: Maybe it is enough to use register aliases instead of subregisters.

def sub_bml : SubRegIndex<16384,     0>;
def sub_bmh : SubRegIndex<16384, 16384>;
def sub_cml : SubRegIndex<32768,     0>;
def sub_cmh : SubRegIndex<32768, 32768>;

def bmall : AIE4_3BitReg<0, "bmall",[], !foreach(i, !range(32), !cast<Register>("bmall" #i))>;
def bmalh : AIE4_3BitReg<2, "bmalh",[], !foreach(i, !range(32), !cast<Register>("bmalh" #i))>;
def bmahl : AIE4_3BitReg<4, "bmahl",[], !foreach(i, !range(32), !cast<Register>("bmahl" #i))>;
def bmahh : AIE4_3BitReg<6, "bmahh",[], !foreach(i, !range(32), !cast<Register>("bmahh" #i))>;
def bmbll : AIE4_3BitReg<1, "bmbll",[], !foreach(i, !range(32), !cast<Register>("bmbll" #i))>;
def bmblh : AIE4_3BitReg<3, "bmblh",[], !foreach(i, !range(32), !cast<Register>("bmblh" #i))>;
def bmbhl : AIE4_3BitReg<5, "bmbhl",[], !foreach(i, !range(32), !cast<Register>("bmbhl" #i))>;
def bmbhh : AIE4_3BitReg<7, "bmbhh",[], !foreach(i, !range(32), !cast<Register>("bmbhh" #i))>;

let SubRegIndices = [sub_bml, sub_bmh], CoveredBySubRegs = 1 in {
  def cmal : AIE4_2BitReg<0, "cmal", [!cast<Register>("bmall"),
                                      !cast<Register>("bmalh")], !foreach(i, !range(32), !cast<Register>("cmal" #i))>;
  def cmah : AIE4_2BitReg<2, "cmah", [!cast<Register>("bmahl"),
                                      !cast<Register>("bmahh")], !foreach(i, !range(32), !cast<Register>("cmah" #i))>;
  def cmbl : AIE4_2BitReg<1, "cmbl", [!cast<Register>("bmbll"),
                                      !cast<Register>("bmblh")], !foreach(i, !range(32), !cast<Register>("cmbl" #i))>;
  def cmbh : AIE4_2BitReg<3, "cmbh", [!cast<Register>("bmbhl"),
                                      !cast<Register>("bmbhh")], !foreach(i, !range(32), !cast<Register>("cmbh" #i))>;
}

let SubRegIndices = [sub_cml, sub_cmh], CoveredBySubRegs = 1 in {
  def dma : AIE4_1BitReg<0, "dma", [!cast<Register>("cmal"),
                                    !cast<Register>("cmah")], !foreach(i, !range(32), !cast<Register>("dma" #i))>;

  def dmb : AIE4_1BitReg<1, "dmb", [!cast<Register>("cmbl"),
                                    !cast<Register>("cmbh")], !foreach(i, !range(32), !cast<Register>("dmb" #i))>;
}

// --- CONTROL and STATUS registers ---
def upsSign0 : AIE4_1BitReg<0, "upssign0">;
def upsSign1 : AIE4_1BitReg<1, "upssign1">;
def srsSign0 : AIE4_1BitReg<0, "srssign0">;
def srsSign1 : AIE4_1BitReg<1, "srssign1">;
def vaddSign0 : AIE4_1BitReg<0, "vaddsign0">;
def vaddSign1 : AIE4_1BitReg<1, "vaddsign1">;
def packSign0 : AIE4_1BitReg<0, "packsign0">;
def packSign1 : AIE4_1BitReg<1, "packsign1">;
def unpackSign0 : AIE4_1BitReg<0, "unpacksign0">;
def unpackSign1 : AIE4_1BitReg<1, "unpacksign1">;

foreach RegName = [
  "crSat",
  "crRnd",
  "crVecSat",
  "crVecRnd",
  "crFPMMask",
  "crF2IMask",
  "crF2FMask",
  "crF2BMask",
  "crSRSMode",
  "crUPSMode",
  "crUnpackSize",
  "crPackSize",
  "crFPConvSat",
  "crF2BConvSat",
  "crF2BConvEBS",
  "crFPOrder",
  "crSCDEn",
  "crMCDEn",
  "crFPNlfMask",
  "crFPVMask",
  "crFPCnvFx2FlMask",
  "crFPCnvFl2FxMask",
  "crIntMMode",

  "srCarry",
  "srSRS_of",
  "srUPS_of",
  "srFifo_of",
  "srFifo_uf",
  "srSparse_of",
  "srFPMFlags",
  "srF2IFlags",
  "srF2FFlags",
  "srF2BFlags",
  "srMX6bError",
  "srFPVFlags",
  "srFPNlf",
  "srFPCnvFx2Fl",
  "srFPCnvFl2Fx",
  "srFifoa_wd",
  "srFifob_wd",
  "srSS0_tlast",
  "srSS0_cf",
  "srSS0_tkeep",
  "srSS1_tlast",
  "srSS1_cf",
  "srSS1_tkeep",
] in {
  def RegName : AIE4_0BitReg<!tolower(RegName)>;
}

def sub_srss_lo  : SubRegIndex<32,  0>;
def sub_srss_hi  : SubRegIndex<32, 32>;

let SubRegIndices = [sub_srss_lo, sub_srss_hi], CoveredBySubRegs = 1 in {
  def srSS_tlast : AIE4_0BitReg<"srss_tlast", [!cast<Register>("srSS0_tlast"),
                                               !cast<Register>("srSS1_tlast")]>;
  def srSS_cf : AIE4_0BitReg<"srss_cf", [!cast<Register>("srSS0_cf"),
                                         !cast<Register>("srSS1_cf")]>;
  def srSS_tkeep : AIE4_0BitReg<"srss_tkeep", [!cast<Register>("srSS0_tkeep"),
                                               !cast<Register>("srSS1_tkeep")]>;
}

def pe2_ads : AIE4_0BitReg<"pe2_ads">;


class AIE4RegisterClass<int size, int align, list<ValueType> regTypes, dag reglist, RegAltNameIndex idx = NoRegAltName> :
               AIEBaseRegisterClass<"AIE4", regTypes, /*alignment*/size, reglist, idx> {
  // Pressure sets are generated only for the classes that opt in.
  let GeneratePressureSet = false;
  dag Regs = reglist;
  let RegInfos = RegInfoByHwMode<
      [DefaultMode],
      [RegInfo</*size*/size, /*spill size*/size, /*spill alignment*/align>]>;
}

class AIE4RegisterClassSpillSize<int size, int spillSize, int align, list<ValueType> regTypes, dag reglist, RegAltNameIndex idx = NoRegAltName> :
                 AIEBaseRegisterClass<"AIE4", regTypes, /*alignment*/ align, reglist, idx> {
  // Pressure sets are generated only for the classes that opt in.
  let GeneratePressureSet = false;
  dag Regs = reglist;
  let RegInfos = RegInfoByHwMode<
      [DefaultMode],
      [RegInfo</*size*/size, /*spill size*/spillSize, /*spill alignment*/align>]>;
}


// --- 20-Bit SCALAR REGISTER CLASSES ---
class AIE4Scalar20RegisterClass <dag reglist, RegAltNameIndex idx = NoRegAltName>
      : AIE4RegisterClassSpillSize<20, 32, 32, [i20], reglist, idx>;

let GeneratePressureSet = true in
def eP : AIE4Scalar20RegisterClass<(add p0, p1, p2, p3, p4, p5, p6, p7)>;
let GeneratePressureSet = true in
def ePS : AIE4Scalar20RegisterClass<(add p0, p1)>;
let GeneratePressureSet = true in
def mPfs : AIE4Scalar20RegisterClass<(add p2)>;
def mPa : AIE4Scalar20RegisterClass<(add eP)>;
def mPb : AIE4Scalar20RegisterClass<(add eP)>;
def mPfa : AIE4Scalar20RegisterClass<(add ePS)>;
def mPfb : AIE4Scalar20RegisterClass<(add ePS)>;
def mPm : AIE4Scalar20RegisterClass<(add eP)>;
def mPs : AIE4Scalar20RegisterClass<(add eP)>;

let GeneratePressureSet = true in
def eM : AIE4Scalar20RegisterClass<(add m0, m1, m2, m3, m4, m5, m6, m7)>;
def mMa : AIE4Scalar20RegisterClass<(add eM)>;
def mMb : AIE4Scalar20RegisterClass<(add eM)>;
def mMm : AIE4Scalar20RegisterClass<(add eM)>;
def mMs : AIE4Scalar20RegisterClass<(add eM)>;

def eDN : AIE4Scalar20RegisterClass<(add dn0, dn1, dn2, dn3, dn4, dn5, dn6, dn7)>;
def eDNH : AIE4Scalar20RegisterClass<(add dn4, dn5, dn6, dn7)>;
def eDNL : AIE4Scalar20RegisterClass<(add dn0, dn1, dn2, dn3)>;
def mDNa : AIE4Scalar20RegisterClass<(add eDN)>;
def mDNb : AIE4Scalar20RegisterClass<(add eDN)>;
def mDNHa : AIE4Scalar20RegisterClass<(add eDNH)>;
def mDNHb : AIE4Scalar20RegisterClass<(add eDNH)>;
def mDNHs : AIE4Scalar20RegisterClass<(add eDNH)>;
def mDNLa : AIE4Scalar20RegisterClass<(add eDNL)>;
def mDNLb : AIE4Scalar20RegisterClass<(add eDNL)>;
def mDNLs : AIE4Scalar20RegisterClass<(add eDNL)>;
def mDNm : AIE4Scalar20RegisterClass<(add eDN)>;
def mDNs : AIE4Scalar20RegisterClass<(add eDN)>;

let GeneratePressureSet = true in
def eDJ : AIE4Scalar20RegisterClass<(add dj0, dj1, dj2, dj3, dj4, dj5, dj6, dj7)>;
def eDJH : AIE4Scalar20RegisterClass<(add dj4, dj5, dj6, dj7)>;
def eDJL : AIE4Scalar20RegisterClass<(add dj0, dj1, dj2, dj3)>;
def mDJa : AIE4Scalar20RegisterClass<(add eDJ)>;
def mDJb : AIE4Scalar20RegisterClass<(add eDJ)>;
def mDJHa : AIE4Scalar20RegisterClass<(add eDJH)>;
def mDJHb : AIE4Scalar20RegisterClass<(add eDJH)>;
def mDJHs : AIE4Scalar20RegisterClass<(add eDJH)>;
def mDJLa : AIE4Scalar20RegisterClass<(add eDJL)>;
def mDJLb : AIE4Scalar20RegisterClass<(add eDJL)>;
def mDJLs : AIE4Scalar20RegisterClass<(add eDJL)>;
def mDJm : AIE4Scalar20RegisterClass<(add eDJ)>;
def mDJs : AIE4Scalar20RegisterClass<(add eDJ)>;

let GeneratePressureSet = true in
def eDC : AIE4Scalar20RegisterClass<(add dc0, dc1, dc2, dc3, dc4, dc5, dc6, dc7)>;
def eDCH : AIE4Scalar20RegisterClass<(add dc4, dc5, dc6, dc7)>;
def eDCL : AIE4Scalar20RegisterClass<(add dc0, dc1, dc2, dc3)>;
def mDCa : AIE4Scalar20RegisterClass<(add eDC)>;
def mDCb : AIE4Scalar20RegisterClass<(add eDC)>;
def mDCHa : AIE4Scalar20RegisterClass<(add eDCH)>;
def mDCHb : AIE4Scalar20RegisterClass<(add eDCH)>;
def mDCHs : AIE4Scalar20RegisterClass<(add eDCH)>;
def mDCLa : AIE4Scalar20RegisterClass<(add eDCL)>;
def mDCLb : AIE4Scalar20RegisterClass<(add eDCL)>;
def mDCLs : AIE4Scalar20RegisterClass<(add eDCL)>;
def mDCm : AIE4Scalar20RegisterClass<(add eDC)>;
def mDCs : AIE4Scalar20RegisterClass<(add eDC)>;

def mAguDst : AIE4Scalar20RegisterClass<(add eP, eM, eDN, eDJ, eDC)>;
def mDm : AIE4Scalar20RegisterClass<(add eDN, eDJ, eDC, eM)>;

def mSPa : AIE4Scalar20RegisterClass<(add sp)>;
def mSPm : AIE4Scalar20RegisterClass<(add sp)>;
def mSPs : AIE4Scalar20RegisterClass<(add sp)>;

def mLRa : AIE4Scalar20RegisterClass<(add lr)>;
def mLRm : AIE4Scalar20RegisterClass<(add lr)>;
def mLRs : AIE4Scalar20RegisterClass<(add lr)>;
def mLRx : AIE4Scalar20RegisterClass<(add lr)>;

def mCoreID : AIE4Scalar20RegisterClass<(add CORE_ID)>;


// --- 80-Bit ADDRESSING REGISTER CLASSES ---
class AIE4Dim2DRegisterClass <dag reglist, RegAltNameIndex idx = NoRegAltName>
      : AIE4RegisterClassSpillSize<80, 128, 32, [i20], reglist, idx>;

let GeneratePressureSet = true in
def eD : AIE4Dim2DRegisterClass<(add d0, d1, d2, d3, d4, d5, d6, d7)>;
def mDa : AIE4Dim2DRegisterClass<(add eD)>;
def mDs : AIE4Dim2DRegisterClass<(add eD)>;
def mDb : AIE4Dim2DRegisterClass<(add eD)>;


// --- 160-Bit ADDRESSING REGISTER CLASSES ---
class AIE4Dim3DRegisterClass <dag reglist, RegAltNameIndex idx = NoRegAltName>
      : AIE4RegisterClassSpillSize<160, 256, 32, [i20], reglist, idx>;

def eDS : AIE4Dim3DRegisterClass<(add d0_3d, d1_3d, d2_3d, d3_3d)>;
def mDSa : AIE4Dim3DRegisterClass<(add eDS)>;
def mDSs : AIE4Dim3DRegisterClass<(add eDS)>;
def mDSb : AIE4Dim3DRegisterClass<(add eDS)>;


// --- 32-Bit SCALAR REGISTER CLASSES ---
class AIE4ScalarRegisterClass<dag reglist, RegAltNameIndex idx = NoRegAltName>
      : AIE4RegisterClass<32, 32, [v8i1, v16i1, v32i1, bf16, f16, i20, v2bf16, v2f16, i32, f32, v4i8, v2i16], reglist,
                          idx>;

def eRe : AIE4ScalarRegisterClass<(add r0, r2, r4, r6, r8, r10, r12, r14, r16, r18, r20, r22, r24, r26, r28, r30)>;
def eReS16 : AIE4ScalarRegisterClass<(add r16, r18, r20, r22, r24, r26, r28, r30)>;
def eReS8 : AIE4ScalarRegisterClass<(add r0, r2, r4, r6)>;
def eReV4 : AIE4ScalarRegisterClass<(add r8, r10)>;
def eReV8 : AIE4ScalarRegisterClass<(add r8, r10, r12, r14)>;
def eRo : AIE4ScalarRegisterClass<(add r1, r3, r5, r7, r9, r11, r13, r15, r17, r19, r21, r23, r25, r27, r29, r31)>;
def eRoS16 : AIE4ScalarRegisterClass<(add r17, r19, r21, r23, r25, r27, r29, r31)>;
def eRoS8 : AIE4ScalarRegisterClass<(add r1, r3, r5, r7)>;
def eRoV4 : AIE4ScalarRegisterClass<(add r9, r11)>;
def eRoV8 : AIE4ScalarRegisterClass<(add r9, r11, r13, r15)>;
def mR0_exp : AIE4ScalarRegisterClass<(add r0)>;
def mR2_exp : AIE4ScalarRegisterClass<(add r2)>;
def mR16m : AIE4ScalarRegisterClass<(add r16)>;
def mR20 : AIE4ScalarRegisterClass<(add r20)>;
def mR21 : AIE4ScalarRegisterClass<(add r21)>;
def mR22 : AIE4ScalarRegisterClass<(add r22)>;
def mR23 : AIE4ScalarRegisterClass<(add r23)>;
def mReF2a : AIE4ScalarRegisterClass<(add r24)>;
def mReF2b : AIE4ScalarRegisterClass<(add r24)>;
def mRoF2a : AIE4ScalarRegisterClass<(add r25)>;
def mRoF2b : AIE4ScalarRegisterClass<(add r25)>;
def mR26_fifo_st : AIE4ScalarRegisterClass<(add r26)>;
let GeneratePressureSet = true in
def mR27_select : AIE4ScalarRegisterClass<(add r27)>;
def mR28_tlast : AIE4ScalarRegisterClass<(add r28)>;
def mMStream_tlast_reg : AIE4ScalarRegisterClass<(add r28)>;
let GeneratePressureSet = true in
def mR29_insert : AIE4ScalarRegisterClass<(add r29)>;
let GeneratePressureSet = true in
def mR30_fifo_step_e1 : AIE4ScalarRegisterClass<(add r30)>;
def mR30_fifo_step_e7 : AIE4ScalarRegisterClass<(add r30)>;
def mR30_shiftx : AIE4ScalarRegisterClass<(add r30)>;
def mR31_divs : AIE4ScalarRegisterClass<(add r31)>;
def mR_acq : AIE4ScalarRegisterClass<(add mR20, mR21)>;
def mR_rel : AIE4ScalarRegisterClass<(add mR22, mR23)>;
def mRa : AIE4ScalarRegisterClass<(add eRe, eRo)>;
let GeneratePressureSet = true in
def mRc8 : AIE4ScalarRegisterClass<(add eReV8, eRoV8)>;
def mRea : AIE4ScalarRegisterClass<(add eRe)>;
def mReC8s : AIE4ScalarRegisterClass<(add eReV8)>;
def mRem : AIE4ScalarRegisterClass<(add eRe)>;
def mRes : AIE4ScalarRegisterClass<(add eRe)>;
def mReS16m : AIE4ScalarRegisterClass<(add eReS16)>;
def mReS8a : AIE4ScalarRegisterClass<(add eReS8)>;
def mReS8m : AIE4ScalarRegisterClass<(add eReS8)>;
def mReS8s : AIE4ScalarRegisterClass<(add eReS8)>;
def mReS8x : AIE4ScalarRegisterClass<(add eReS8)>;
def mReS8y : AIE4ScalarRegisterClass<(add eReS8)>;
def mReV4s : AIE4ScalarRegisterClass<(add eReV4)>;
def mReV8s : AIE4ScalarRegisterClass<(add eReV8)>;
def mRex : AIE4ScalarRegisterClass<(add eRe)>;
def mRey : AIE4ScalarRegisterClass<(add eRe)>;
def mRez : AIE4ScalarRegisterClass<(add eRe)>;
let GeneratePressureSet = true in
def mRF2a : AIE4ScalarRegisterClass<(add mReF2a, mRoF2a)>;
def mRF2b : AIE4ScalarRegisterClass<(add mReF2b, mRoF2b)>;
def mRm : AIE4ScalarRegisterClass<(add eRe, eRo)>;
def mRoa : AIE4ScalarRegisterClass<(add eRo)>;
def mRoC8s : AIE4ScalarRegisterClass<(add eRoV8)>;
def mRom : AIE4ScalarRegisterClass<(add eRo)>;
def mRos : AIE4ScalarRegisterClass<(add eRo)>;
def mRoS16m : AIE4ScalarRegisterClass<(add eRoS16)>;
def mRoS8a : AIE4ScalarRegisterClass<(add eRoS8)>;
def mRoS8m : AIE4ScalarRegisterClass<(add eRoS8)>;
def mRoS8s : AIE4ScalarRegisterClass<(add eRoS8)>;
def mRoS8x : AIE4ScalarRegisterClass<(add eRoS8)>;
def mRoS8y : AIE4ScalarRegisterClass<(add eRoS8)>;
def mRoV4s : AIE4ScalarRegisterClass<(add eRoV4)>;
def mRoV8s : AIE4ScalarRegisterClass<(add eRoV8)>;
def mRox : AIE4ScalarRegisterClass<(add eRo)>;
def mRoy : AIE4ScalarRegisterClass<(add eRo)>;
def mRoz : AIE4ScalarRegisterClass<(add eRo)>;
def mRs : AIE4ScalarRegisterClass<(add eRe, eRo)>;
def mRS16m : AIE4ScalarRegisterClass<(add eReS16, eRoS16)>;
let GeneratePressureSet = true in
def mRS8a : AIE4ScalarRegisterClass<(add eReS8, eRoS8)>;
def mRS8m : AIE4ScalarRegisterClass<(add eReS8, eRoS8)>;
def mRS8s : AIE4ScalarRegisterClass<(add eReS8, eRoS8)>;
def mRS8x : AIE4ScalarRegisterClass<(add eReS8, eRoS8)>;
def mRS8y : AIE4ScalarRegisterClass<(add eReS8, eRoS8)>;
def mRV4s : AIE4ScalarRegisterClass<(add eReV4, eRoV4)>;
def mRv8 : AIE4ScalarRegisterClass<(add eReV8, eRoV8)>;
def mRx : AIE4ScalarRegisterClass<(add eRe, eRo)>;
def mRy : AIE4ScalarRegisterClass<(add eRe, eRo)>;
def mRz : AIE4ScalarRegisterClass<(add eRe, eRo)>;

// Note: the register class with all GPRs is not used by any instructions but is
// needed in getMinClassForRegBank
let GeneratePressureSet = true in
def eR : AIE4ScalarRegisterClass<(add eRe, eRo)>;

def mCRF2BConvEBS : AIE4ScalarRegisterClass<(add crF2BConvEBS)>;
def mCRF2BConvSat : AIE4ScalarRegisterClass<(add crF2BConvSat)>;
def mCRF2BMask : AIE4ScalarRegisterClass<(add crF2BMask)>;
def mCRF2FMask : AIE4ScalarRegisterClass<(add crF2FMask)>;
def mCRF2IMask : AIE4ScalarRegisterClass<(add crF2IMask)>;
def mCRFPCnvFl2FxMask : AIE4ScalarRegisterClass<(add crFPCnvFl2FxMask)>;
def mCRFPCnvFx2FlMask : AIE4ScalarRegisterClass<(add crFPCnvFx2FlMask)>;
def mCRFPConvSat : AIE4ScalarRegisterClass<(add crFPConvSat)>;
def mCRFPMMask : AIE4ScalarRegisterClass<(add crFPMMask)>;
def mCRFPNlfMask : AIE4ScalarRegisterClass<(add crFPNlfMask)>;
def mCRFPOrder : AIE4ScalarRegisterClass<(add crFPOrder)>;
def mCRFPVMask : AIE4ScalarRegisterClass<(add crFPVMask)>;
def mCRIntMMode : AIE4ScalarRegisterClass<(add crIntMMode)>;
def mCRMCDEn : AIE4ScalarRegisterClass<(add crMCDEn)>;
def mCRPackSize : AIE4ScalarRegisterClass<(add crPackSize)>;
def mCRRnd : AIE4ScalarRegisterClass<(add crRnd)>;
def mCRSat : AIE4ScalarRegisterClass<(add crSat)>;
def mCRSCDEn : AIE4ScalarRegisterClass<(add crSCDEn)>;
def mCRSRSMode : AIE4ScalarRegisterClass<(add crSRSMode)>;
def mCRUnpackSize : AIE4ScalarRegisterClass<(add crUnpackSize)>;
def mCRUPSMode : AIE4ScalarRegisterClass<(add crUPSMode)>;
def mCRVecRnd : AIE4ScalarRegisterClass<(add crVecRnd)>;
def mCRVecSat : AIE4ScalarRegisterClass<(add crVecSat)>;
def mSCD_cr : AIE4ScalarRegisterClass<(add crSCDEn)>;

def mSRCarry : AIE4ScalarRegisterClass<(add srCarry)>;
def mSRF2BFlags : AIE4ScalarRegisterClass<(add srF2BFlags)>;
def mSRF2FFlags : AIE4ScalarRegisterClass<(add srF2FFlags)>;
def mSRF2IFlags : AIE4ScalarRegisterClass<(add srF2IFlags)>;
def mSRFifo_of : AIE4ScalarRegisterClass<(add srFifo_of)>;
def mSRFifo_uf : AIE4ScalarRegisterClass<(add srFifo_uf)>;
def mSRFifoa_wd : AIE4ScalarRegisterClass<(add srFifoa_wd)>;
def mSRFifoa_wd_a : AIE4ScalarRegisterClass<(add srFifoa_wd)>;
def mSRFifoa_wd_b : AIE4ScalarRegisterClass<(add srFifoa_wd)>;
def mSRFifob_wd : AIE4ScalarRegisterClass<(add srFifob_wd)>;
def mSRFifob_wd_a : AIE4ScalarRegisterClass<(add srFifob_wd)>;
def mSRFifob_wd_b : AIE4ScalarRegisterClass<(add srFifob_wd)>;
def mSRFPCnvFl2Fx : AIE4ScalarRegisterClass<(add srFPCnvFl2Fx)>;
def mSRFPCnvFx2Fl : AIE4ScalarRegisterClass<(add srFPCnvFx2Fl)>;
def mSRFPMFlags : AIE4ScalarRegisterClass<(add srFPMFlags)>;
def mSRFPNlf : AIE4ScalarRegisterClass<(add srFPNlf)>;
def mSRFPVFlags : AIE4ScalarRegisterClass<(add srFPVFlags)>;
def mSRMX6bError : AIE4ScalarRegisterClass<(add srMX6bError)>;
def mSRSparse_of : AIE4ScalarRegisterClass<(add srSparse_of)>;
def mSRSRS_of : AIE4ScalarRegisterClass<(add srSRS_of)>;
def msrSS0_cf : AIE4ScalarRegisterClass<(add srSS0_cf)>;
def msrSS0_tkeep : AIE4ScalarRegisterClass<(add srSS0_tkeep)>;
def msrSS0_tlast : AIE4ScalarRegisterClass<(add srSS0_tlast)>;
def msrSS1_cf : AIE4ScalarRegisterClass<(add srSS1_cf)>;
def msrSS1_tkeep : AIE4ScalarRegisterClass<(add srSS1_tkeep)>;
def msrSS1_tlast : AIE4ScalarRegisterClass<(add srSS1_tlast)>;
def mSRUPS_of : AIE4ScalarRegisterClass<(add srUPS_of)>;

def ePackSign : AIE4ScalarRegisterClass<(add packSign0, packSign1)>;
def eSRSSign : AIE4ScalarRegisterClass<(add srsSign0, srsSign1)>;
def eUnpackSign : AIE4ScalarRegisterClass<(add unpackSign0, unpackSign1)>;
def eUPSSign : AIE4ScalarRegisterClass<(add upsSign0, upsSign1)>;
def eVaddSign : AIE4ScalarRegisterClass<(add vaddSign0, vaddSign1)>;
def mCRPackSign_d : AIE4ScalarRegisterClass<(add ePackSign)>;
def mCRPackSign_m : AIE4ScalarRegisterClass<(add ePackSign)>;
def mCRSRSSign_d : AIE4ScalarRegisterClass<(add eSRSSign)>;
def mCRSRSSign_m : AIE4ScalarRegisterClass<(add eSRSSign)>;
def mCRSRSSign_s : AIE4ScalarRegisterClass<(add eSRSSign)>;
def mCRUnpackSign_d : AIE4ScalarRegisterClass<(add eUnpackSign)>;
def mCRUnpackSign_m : AIE4ScalarRegisterClass<(add eUnpackSign)>;
def mCRUPSSign_d : AIE4ScalarRegisterClass<(add eUPSSign)>;
def mCRUPSSign_m : AIE4ScalarRegisterClass<(add eUPSSign)>;
def mCRVaddSign_d : AIE4ScalarRegisterClass<(add eVaddSign)>;
def mCRVaddSign_m : AIE4ScalarRegisterClass<(add eVaddSign)>;

def mSRFifo_wd_a : AIE4ScalarRegisterClass<(add mSRFifoa_wd_a, mSRFifob_wd_a)>;
def mSRFifo_wd_b : AIE4ScalarRegisterClass<(add mSRFifoa_wd_b, mSRFifob_wd_b)>;
def mCR_single : AIE4ScalarRegisterClass<(add mCRSat, mCRRnd, mCRVecSat, mCRVecRnd, mCRFPMMask, mCRF2IMask, mCRF2FMask, mCRF2BMask, mCRSRSMode, mCRUPSMode, mCRUnpackSize, mCRPackSize, mCRFPConvSat, mCRF2BConvSat, mCRF2BConvEBS, mCRFPOrder, mCRSCDEn, mCRMCDEn, mCRFPNlfMask, mCRFPVMask, mCRFPCnvFx2FlMask, mCRFPCnvFl2FxMask, mCRIntMMode)>;
def mCRm_file : AIE4ScalarRegisterClass<(add eSRSSign, eUPSSign, ePackSign, eUnpackSign, eVaddSign)>;
def mCRx : AIE4ScalarRegisterClass<(add mCRSat, mCRRnd, mCRVecSat, mCRVecRnd, mCRFPMMask, mCRF2IMask, mCRF2FMask, mCRF2BMask, mCRSRSMode, mCRUPSMode, mCRUnpackSize, mCRPackSize, mCRFPConvSat, mCRF2BConvSat, mCRF2BConvEBS, mCRFPOrder, mCRSCDEn, mCRMCDEn, mCRFPNlfMask, mCRFPVMask, mCRFPCnvFx2FlMask, mCRFPCnvFl2FxMask, mCRIntMMode, eSRSSign, eUPSSign, ePackSign, eUnpackSign, eVaddSign)>;
def mCRx_file : AIE4ScalarRegisterClass<(add eSRSSign, eUPSSign, ePackSign, eUnpackSign, eVaddSign)>;
def mSCm : AIE4ScalarRegisterClass<(add mCRSat, mCRRnd, mCRVecSat, mCRVecRnd, mCRFPMMask, mCRF2IMask, mCRF2FMask, mCRF2BMask, mCRSRSMode, mCRUPSMode, mCRUnpackSize, mCRPackSize, mCRFPConvSat, mCRF2BConvSat, mCRF2BConvEBS, mCRFPOrder, mCRSCDEn, mCRMCDEn, mCRFPNlfMask, mCRFPVMask, mCRFPCnvFx2FlMask, mCRFPCnvFl2FxMask, mCRIntMMode, mSRCarry, mSRSRS_of, mSRUPS_of, mSRFifo_of, mSRFifo_uf, mSRSparse_of, mSRFPMFlags, mSRF2IFlags, mSRF2FFlags, mSRF2BFlags, mSRMX6bError, mSRFPVFlags, mSRFPNlf, mSRFPCnvFx2Fl, mSRFPCnvFl2Fx, mSRFifoa_wd, mSRFifob_wd, msrSS0_tlast, msrSS0_cf, msrSS0_tkeep, msrSS1_tlast, msrSS1_cf, msrSS1_tkeep)>;
def mSRm : AIE4ScalarRegisterClass<(add mSRCarry, mSRSRS_of, mSRUPS_of, mSRFifo_of, mSRFifo_uf, mSRSparse_of, mSRFPMFlags, mSRF2IFlags, mSRF2FFlags, mSRF2BFlags, mSRMX6bError, mSRFPVFlags, mSRFPNlf, mSRFPCnvFx2Fl, mSRFPCnvFl2Fx, mSRFifoa_wd, mSRFifob_wd, msrSS0_tlast, msrSS0_cf, msrSS0_tkeep, msrSS1_tlast, msrSS1_cf, msrSS1_tkeep)>;

def mSS_status : AIE4ScalarRegisterClass<(add srSS_tlast, srSS_cf, srSS_tkeep)>;

def mLSm : AIE4ScalarRegisterClass<(add ls)>;
def mLEm : AIE4ScalarRegisterClass<(add le)>;
def mLCaCg : AIE4ScalarRegisterClass<(add lc)>;
def mLCm : AIE4ScalarRegisterClass<(add lc)>;
def mLCmCg : AIE4ScalarRegisterClass<(add lc)>;
def mLCx : AIE4ScalarRegisterClass<(add lc)>;
def mLCxCg : AIE4ScalarRegisterClass<(add lc)>;

let GeneratePressureSet = true in
def eS : AIE4ScalarRegisterClass<(add s0, s1, s2, s3)>;
def mFx2flt : AIE4ScalarRegisterClass<(add s2)>;
def mNlfFx2flt : AIE4ScalarRegisterClass<(add s2)>;
def mS2 : AIE4ScalarRegisterClass<(add s2)>;
def mFlt2fx : AIE4ScalarRegisterClass<(add s3)>;
def mFlt2fx_delayed : AIE4ScalarRegisterClass<(add s3)>;
def mNlfFlt2fx : AIE4ScalarRegisterClass<(add s3)>;
let GeneratePressureSet = true in
def mS3 : AIE4ScalarRegisterClass<(add s3)>;
def mSa : AIE4ScalarRegisterClass<(add eS)>;
def mSm : AIE4ScalarRegisterClass<(add eS)>;
def mSs : AIE4ScalarRegisterClass<(add eS)>;

let GeneratePressureSet = true in
def eI : AIE4ScalarRegisterClass<(add idx0, idx1, idx2, idx3, idx4, idx5, idx6, idx7)>;
def idx_b_dst_E2 : AIE4ScalarRegisterClass<(add eI)>;
def idx_b_dst_E5 : AIE4ScalarRegisterClass<(add eI)>;
def idx_b_dst_E6 : AIE4ScalarRegisterClass<(add eI)>;
def mI_idx_E1 : AIE4ScalarRegisterClass<(add eI)>;
def mI_idx_E2 : AIE4ScalarRegisterClass<(add eI)>;
def mI_idx_E3 : AIE4ScalarRegisterClass<(add eI)>;
def mI_idx_E4 : AIE4ScalarRegisterClass<(add eI)>;
def mI_idx_E5 : AIE4ScalarRegisterClass<(add eI)>;
def mI_idx_E6 : AIE4ScalarRegisterClass<(add eI)>;
def mI_idx_E7 : AIE4ScalarRegisterClass<(add eI)>;
def mI_idx_ID : AIE4ScalarRegisterClass<(add eI)>;
def mI_idx_pm_core : AIE4ScalarRegisterClass<(add eI)>;
def mI_idx_pm_E1 : AIE4ScalarRegisterClass<(add eI)>;
def mI_idx_pm_E2 : AIE4ScalarRegisterClass<(add eI)>;
def mI_idx_pm_E3 : AIE4ScalarRegisterClass<(add eI)>;
def mI_idx_pm_E4 : AIE4ScalarRegisterClass<(add eI)>;
def mI_idx_pm_E5 : AIE4ScalarRegisterClass<(add eI)>;
def mI_idx_pm_E6 : AIE4ScalarRegisterClass<(add eI)>;
def mI_idx_pm_E7 : AIE4ScalarRegisterClass<(add eI)>;
def mI_idx_pm_ID : AIE4ScalarRegisterClass<(add eI)>;
def mI_idx_raw_core : AIE4ScalarRegisterClass<(add eI)>;
def mI_idx_raw_E1 : AIE4ScalarRegisterClass<(add eI)>;
def mI_idx_raw_E2 : AIE4ScalarRegisterClass<(add eI)>;
def mI_idx_raw_E3 : AIE4ScalarRegisterClass<(add eI)>;
def mI_idx_raw_E4 : AIE4ScalarRegisterClass<(add eI)>;
def mI_idx_raw_E5 : AIE4ScalarRegisterClass<(add eI)>;
def mI_idx_raw_E6 : AIE4ScalarRegisterClass<(add eI)>;
def mI_idx_raw_E7 : AIE4ScalarRegisterClass<(add eI)>;
def mI_idx_raw_ID : AIE4ScalarRegisterClass<(add eI)>;
def mIm : AIE4ScalarRegisterClass<(add eI)>;
def mIm_idx_dst_E2 : AIE4ScalarRegisterClass<(add eI)>;
def mIm_idx_dst_E3 : AIE4ScalarRegisterClass<(add eI)>;
def mIm_idx_dst_E5 : AIE4ScalarRegisterClass<(add eI)>;
def mIm_idx_dst_E7 : AIE4ScalarRegisterClass<(add eI)>;
def mIm_idx_src_ID : AIE4ScalarRegisterClass<(add eI)>;
def mIv_idx_dst_E3 : AIE4ScalarRegisterClass<(add eI)>;
def mIv_idx_dst_E4 : AIE4ScalarRegisterClass<(add eI)>;
def mIv_idx_src_E1 : AIE4ScalarRegisterClass<(add eI)>;
def mIv_idx_src_E2 : AIE4ScalarRegisterClass<(add eI)>;
def mIv_idx_src_E3 : AIE4ScalarRegisterClass<(add eI)>;

def eXEse : AIE4ScalarRegisterClass<(add xe0, xe2)>;
def eXEso : AIE4ScalarRegisterClass<(add xe1, xe3)>;
def mXEsea : AIE4ScalarRegisterClass<(add eXEse)>;
def mXEsoa : AIE4ScalarRegisterClass<(add eXEso)>;
def mXEsa : AIE4ScalarRegisterClass<(add eXEse, eXEso)>;
def mXEsa_e8 : AIE4ScalarRegisterClass<(add eXEse, eXEso)>;

def eYEs : AIE4ScalarRegisterClass<(add ye0, ye1)>;
def mYEsa : AIE4ScalarRegisterClass<(add eYEs)>;
def mYEsa_e16 : AIE4ScalarRegisterClass<(add eYEs)>;

def mAguSrc : AIE4ScalarRegisterClass<(add eP, eM, eDN, eDJ, eDC, eRe, eRo)>;
def mAluCg : AIE4ScalarRegisterClass<(add eRe, eRo, mLCxCg)>;
def mLdaCg : AIE4ScalarRegisterClass<(add eRe, eRo, eDN, eDJ, eDC, eM, eP, mLCaCg)>;

// This register class is only used to encode operands constraints.
// It will be constrained before register allocation.
// This is needed, becasue we cannot calculate register weights for this
// register class, because the xe registers are subregisters of the ye registers
let isAllocatable = false, GeneratePressureSet = false in
  def mLdaScl : AIE4ScalarRegisterClass<(add eRe, eRo, eDN, eDJ, eDC, eM, eP, mLRa, eXEse, eXEso, eYEs)>;

def mLockId_reg : AIE4ScalarRegisterClass<(add eRe, eRo)>;
def mMvSclDst : AIE4ScalarRegisterClass<(add eRe, eRo, eDN, eDJ, eDC, eM, eP, eS, mLRm, mSPm, eSRSSign, eUPSSign, ePackSign, eUnpackSign, eVaddSign, mLCm)>;
def mMvSclDstCg : AIE4ScalarRegisterClass<(add eRe, eRo, eDN, eDJ, eDC, eM, eP, eS, mLRm, mSPm, eSRSSign, eUPSSign, ePackSign, eUnpackSign, eVaddSign, mLCmCg)>;
def mSclSt : AIE4ScalarRegisterClass<(add eRe, eRo, eDN, eDJ, eDC, eM, eP, mLRs)>;
def mMvSclSrc : AIE4ScalarRegisterClass<(add mRm, mDm, mPm, mSm, mLRm, mSPm, mCRm_file, mLCm, mLEm, mLSm, mCoreID)>;

def eZEa : AIE4ScalarRegisterClass<(add zea0, zea1, zea2, zea3, zea4, zea5, zea6, zea7, zea8, zea9, zea10, zea11, zea12, zea13, zea14, zea15, zea16, zea17, zea18, zea19, zea20, zea21, zea22, zea23, zea24, zea25, zea26, zea27, zea28, zea29, zea30, zea31)>;


// --- 64-Bit SCALAR REGISTER CLASSES ---
class AIE4Scalar64RegisterClass<dag reglist, RegAltNameIndex idx = NoRegAltName>
      : AIE4RegisterClass<64, 64, [i64, v8i8, v4i16, v4bf16, v4f16, v2i32, v2f32, v64i1], reglist,
                          idx>;

def eL : AIE4Scalar64RegisterClass<(add l0, l1, l2, l3, l4, l5, l6, l7, l8, l9, l10, l11, l12, l13, l14, l15)>;
def eLS8 : AIE4Scalar64RegisterClass<(add l0, l1, l2, l3, l4, l5, l6, l7)>;
def mLs : AIE4Scalar64RegisterClass<(add eL)>;
def mlSts : AIE4Scalar64RegisterClass<(add eL)>;
def mLa : AIE4Scalar64RegisterClass<(add eL)>;
def mLm : AIE4Scalar64RegisterClass<(add eL)>;
def mL0_exp : AIE4Scalar64RegisterClass<(add l0)>;
def mL1_exp : AIE4Scalar64RegisterClass<(add l1)>;
def mL8m : AIE4Scalar64RegisterClass<(add l8)>;
def mLS8a : AIE4Scalar64RegisterClass<(add eLS8)>;

def eXEGse : AIE4Scalar64RegisterClass<(add xeg0, xeg2)>;
def eXEGso : AIE4Scalar64RegisterClass<(add xeg1, xeg3)>;
def mXEGsea : AIE4Scalar64RegisterClass<(add eXEGse)>;
def mXEGsoa : AIE4Scalar64RegisterClass<(add eXEGso)>;
def mXEGsa : AIE4Scalar64RegisterClass<(add eXEGse, eXEGso)>;
def mXEGsa_w64 : AIE4Scalar64RegisterClass<(add eXEGse, eXEGso)>;

def eZSa : AIE4Scalar64RegisterClass<(add zsa0, zsa1, zsa2, zsa3, zsa4, zsa5, zsa6, zsa7, zsa8, zsa9, zsa10, zsa11, zsa12, zsa13, zsa14, zsa15, zsa16, zsa17, zsa18, zsa19, zsa20, zsa21, zsa22, zsa23, zsa24, zsa25, zsa26, zsa27, zsa28, zsa29, zsa30, zsa31)>;
def eZTa : AIE4Scalar64RegisterClass<(add zta0, zta1, zta2, zta3, zta4, zta5, zta6, zta7, zta8, zta9, zta10, zta11, zta12, zta13, zta14, zta15, zta16, zta17, zta18, zta19, zta20, zta21, zta22, zta23, zta24, zta25, zta26, zta27, zta28, zta29, zta30, zta31)>;
def mNw : AIE4Scalar64RegisterClass<(add nb)>;


// --- 128-Bit VECTOR REGISTER CLASS ---
class AIE4Vector128RegisterClass<dag reglist, RegAltNameIndex idx = NoRegAltName> :
    AIE4RegisterClass<128, 128, [v16i8], reglist, idx>;

def eZEGa : AIE4Vector128RegisterClass<(add zega0, zega1, zega2, zega3, zega4, zega5, zega6, zega7, zega8, zega9, zega10, zega11, zega12, zega13, zega14, zega15, zega16, zega17, zega18, zega19, zega20, zega21, zega22, zega23, zega24, zega25, zega26, zega27, zega28, zega29, zega30, zega31)>;

// --- 192-Bit VECTOR REGISTER CLASS ---
class AIE4Vector192RegisterClass<dag reglist, RegAltNameIndex idx = NoRegAltName> :
    AIE4RegisterClass<192, 128, [i32], reglist, idx>;

def eZQa : AIE4Vector192RegisterClass<(add zqa0, zqa1, zqa2, zqa3, zqa4, zqa5, zqa6, zqa7, zqa8, zqa9, zqa10, zqa11, zqa12, zqa13, zqa14, zqa15, zqa16, zqa17, zqa18, zqa19, zqa20, zqa21, zqa22, zqa23, zqa24, zqa25, zqa26, zqa27, zqa28, zqa29, zqa30, zqa31)>;


// --- 256-Bit VECTOR REGISTER CLASSES ---
class AIE4Vector256RegisterClass<dag reglist, RegAltNameIndex idx = NoRegAltName> :
    AIE4RegisterClass<256, 256, [v32i8, v16i16, v16bf16, v16f16, v8f32, v8i32], reglist, idx>;

def eWhe : AIE4Vector256RegisterClass<(add wh0, wh2, wh4, wh6, wh8, wh10, wh12, wh14)>;
def eWho : AIE4Vector256RegisterClass<(add wh1, wh3, wh5, wh7, wh9, wh11, wh13, wh15)>;
def eWle : AIE4Vector256RegisterClass<(add wl0, wl2, wl4, wl6, wl8, wl10, wl12, wl14)>;
def eWlo : AIE4Vector256RegisterClass<(add wl1, wl3, wl5, wl7, wl9, wl11, wl13, wl15)>;
def mWa : AIE4Vector256RegisterClass<(add eWle, eWlo, eWhe, eWho)>;
def mWb : AIE4Vector256RegisterClass<(add eWle, eWlo, eWhe, eWho)>;
def mWha : AIE4Vector256RegisterClass<(add eWhe, eWho)>;
def mWhb : AIE4Vector256RegisterClass<(add eWhe, eWho)>;
def mWhea : AIE4Vector256RegisterClass<(add eWhe)>;
def mWheb : AIE4Vector256RegisterClass<(add eWhe)>;
def mWhem : AIE4Vector256RegisterClass<(add eWhe)>;
def mWhes : AIE4Vector256RegisterClass<(add eWhe)>;
def mWhm : AIE4Vector256RegisterClass<(add eWhe, eWho)>;
def mWhoa : AIE4Vector256RegisterClass<(add eWho)>;
def mWhob : AIE4Vector256RegisterClass<(add eWho)>;
def mWhom : AIE4Vector256RegisterClass<(add eWho)>;
def mWhos : AIE4Vector256RegisterClass<(add eWho)>;
def mWhs : AIE4Vector256RegisterClass<(add eWhe, eWho)>;
def mWla : AIE4Vector256RegisterClass<(add eWle, eWlo)>;
def mWlb : AIE4Vector256RegisterClass<(add eWle, eWlo)>;
def mWlea : AIE4Vector256RegisterClass<(add eWle)>;
def mWleb : AIE4Vector256RegisterClass<(add eWle)>;
def mWlem : AIE4Vector256RegisterClass<(add eWle)>;
def mWles : AIE4Vector256RegisterClass<(add eWle)>;
def mWlm : AIE4Vector256RegisterClass<(add eWle, eWlo)>;
def mWloa : AIE4Vector256RegisterClass<(add eWlo)>;
def mWlob : AIE4Vector256RegisterClass<(add eWlo)>;
def mWlom : AIE4Vector256RegisterClass<(add eWlo)>;
def mWlos : AIE4Vector256RegisterClass<(add eWlo)>;
def mWls : AIE4Vector256RegisterClass<(add eWle, eWlo)>;
def mWm : AIE4Vector256RegisterClass<(add eWle, eWlo, eWhe, eWho)>;
def mWs : AIE4Vector256RegisterClass<(add eWle, eWlo, eWhe, eWho)>;
def mWs_128b : AIE4Vector256RegisterClass<(add eWle, eWlo, eWhe, eWho)>;


// --- 264-Bit MX REGISTER CLASSES ---
class AIE4Vector264RegisterClass<dag reglist, RegAltNameIndex idx = NoRegAltName>
      : AIE4RegisterClassSpillSize<264, 512, 512, [i264], reglist, idx>;

def eMXF_Wsle : AIE4Vector264RegisterClass<(add mxf_wl0, mxf_wl2)>;
def eMXF_Wslo : AIE4Vector264RegisterClass<(add mxf_wl1, mxf_wl3)>;
def eMXF_Wshe : AIE4Vector264RegisterClass<(add mxf_wh0, mxf_wh2)>;
def eMXF_Wsho : AIE4Vector264RegisterClass<(add mxf_wh1, mxf_wh3)>;

def mMXF_Wsles : AIE4Vector264RegisterClass<(add eMXF_Wsle)>;
def mMXF_Wshm : AIE4Vector264RegisterClass<(add eMXF_Wshe, eMXF_Wsho)>;
def mMXF_Wslem : AIE4Vector264RegisterClass<(add eMXF_Wsle)>;
def mMXF_Wshem : AIE4Vector264RegisterClass<(add eMXF_Wshe)>;
def mMXF_Wshes : AIE4Vector264RegisterClass<(add eMXF_Wshe)>;
def mMXF_Wshom : AIE4Vector264RegisterClass<(add eMXF_Wsho)>;
def mMXF_Wshos : AIE4Vector264RegisterClass<(add eMXF_Wsho)>;
def mMXF_Wshs : AIE4Vector264RegisterClass<(add eMXF_Wshe, eMXF_Wsho)>;
def mMXF_Wslm : AIE4Vector264RegisterClass<(add eMXF_Wsle, eMXF_Wslo)>;
def mMXF_Wsls : AIE4Vector264RegisterClass<(add eMXF_Wsle, eMXF_Wslo)>;
def mMXF_Wslos : AIE4Vector264RegisterClass<(add eMXF_Wslo)>;
def mMXF_Wsm : AIE4Vector264RegisterClass<(add eMXF_Wsle, eMXF_Wslo, eMXF_Wshe, eMXF_Wsho)>;
def mMXF_Wss : AIE4Vector264RegisterClass<(add eMXF_Wsle, eMXF_Wslo, eMXF_Wshe, eMXF_Wsho)>;
def mMXF_Wslom : AIE4Vector264RegisterClass<(add eMXF_Wslo)>;


// --- 288-Bit MX REGISTER CLASSES ---
class AIE4Vector288RegisterClass<dag reglist, RegAltNameIndex idx = NoRegAltName>
      : AIE4RegisterClassSpillSize<288, 512, 512, [i288], reglist, idx>;

def eMXI_Wsle : AIE4Vector288RegisterClass<(add mxi_wl0, mxi_wl2)>;
def eMXI_Wslo : AIE4Vector288RegisterClass<(add mxi_wl1, mxi_wl3)>;
def eMXI_Wshe : AIE4Vector288RegisterClass<(add mxi_wh0, mxi_wh2)>;
def eMXI_Wsho : AIE4Vector288RegisterClass<(add mxi_wh1, mxi_wh3)>;
def mMXI_Wsa : AIE4Vector288RegisterClass<(add eMXI_Wsle, eMXI_Wslo, eMXI_Wshe, eMXI_Wsho)>;
def mMXI_Wsha : AIE4Vector288RegisterClass<(add eMXI_Wshe, eMXI_Wsho)>;
def mMXI_Wshea : AIE4Vector288RegisterClass<(add eMXI_Wshe)>;
def mMXI_Wshem : AIE4Vector288RegisterClass<(add eMXI_Wshe)>;
def mMXI_Wshes : AIE4Vector288RegisterClass<(add eMXI_Wshe)>;
def mMXI_Wshm : AIE4Vector288RegisterClass<(add eMXI_Wshe, eMXI_Wsho)>;
def mMXI_Wshoa : AIE4Vector288RegisterClass<(add eMXI_Wsho)>;
def mMXI_Wshom : AIE4Vector288RegisterClass<(add eMXI_Wsho)>;
def mMXI_Wshos : AIE4Vector288RegisterClass<(add eMXI_Wsho)>;
def mMXI_Wshs : AIE4Vector288RegisterClass<(add eMXI_Wshe, eMXI_Wsho)>;
def mMXI_Wsla : AIE4Vector288RegisterClass<(add eMXI_Wsle, eMXI_Wslo)>;
def mMXI_Wslea : AIE4Vector288RegisterClass<(add eMXI_Wsle)>;
def mMXI_Wslem : AIE4Vector288RegisterClass<(add eMXI_Wsle)>;
def mMXI_Wsles : AIE4Vector288RegisterClass<(add eMXI_Wsle)>;
def mMXI_Wslm : AIE4Vector288RegisterClass<(add eMXI_Wsle, eMXI_Wslo)>;
def mMXI_Wsloa : AIE4Vector288RegisterClass<(add eMXI_Wslo)>;
def mMXI_Wslom : AIE4Vector288RegisterClass<(add eMXI_Wslo)>;
def mMXI_Wslos : AIE4Vector288RegisterClass<(add eMXI_Wslo)>;
def mMXI_Wsls : AIE4Vector288RegisterClass<(add eMXI_Wsle, eMXI_Wslo)>;
def mMXI_Wsm : AIE4Vector288RegisterClass<(add eMXI_Wsle, eMXI_Wslo, eMXI_Wshe, eMXI_Wsho)>;
def mMXI_Wss : AIE4Vector288RegisterClass<(add eMXI_Wsle, eMXI_Wslo, eMXI_Wshe, eMXI_Wsho)>;


// --- 512-Bit VECTOR REGISTER CLASSES ---
class AIE4Vector512RegisterClass<dag reglist, RegAltNameIndex idx = NoRegAltName> :
    AIE4RegisterClass<512, 512, [v64i8, v32i16, v32bf16, v32f16, v16i32, v8i64, v16f32], reglist, idx>;

def eXe : AIE4Vector512RegisterClass<(add x0, x2, x4, x6, x8, x10, x12, x14)>;
def eXo : AIE4Vector512RegisterClass<(add x1, x3, x5, x7, x9, x11, x13, x15)>;
def mX0 : AIE4Vector512RegisterClass<(add x0)>;
def mMcdXSrc : AIE4Vector512RegisterClass<(add eXe, eXo)>;
def mMv_X_dst : AIE4Vector512RegisterClass<(add eXe, eXo)>;
def mMv_X_src : AIE4Vector512RegisterClass<(add eXe, eXo)>;
def mShflXDst : AIE4Vector512RegisterClass<(add eXe, eXo)>;
def mXa : AIE4Vector512RegisterClass<(add eXe, eXo)>;
def mXb : AIE4Vector512RegisterClass<(add eXe, eXo)>;
def mXea : AIE4Vector512RegisterClass<(add eXe)>;
def mXeb : AIE4Vector512RegisterClass<(add eXe)>;
def mXem : AIE4Vector512RegisterClass<(add eXe)>;
def mXen : AIE4Vector512RegisterClass<(add eXe)>;
def mXes : AIE4Vector512RegisterClass<(add eXe)>;
def mXev : AIE4Vector512RegisterClass<(add eXe)>;
def mXm : AIE4Vector512RegisterClass<(add eXe, eXo)>;
def mXn : AIE4Vector512RegisterClass<(add eXe, eXo)>;
def mXoa : AIE4Vector512RegisterClass<(add eXo)>;
def mXob : AIE4Vector512RegisterClass<(add eXo)>;
def mXom : AIE4Vector512RegisterClass<(add eXo)>;
def mXon : AIE4Vector512RegisterClass<(add eXo)>;
def mXos : AIE4Vector512RegisterClass<(add eXo)>;
def mXov : AIE4Vector512RegisterClass<(add eXo)>;
def mXs : AIE4Vector512RegisterClass<(add eXe, eXo)>;
def mXs_split : AIE4Vector512RegisterClass<(add eXe, eXo)>;
def mXv : AIE4Vector512RegisterClass<(add eXe, eXo)>;

def eBM0LL : AIE4Vector512RegisterClass<(add bmall0, bmall1, bmall2, bmall3, bmall4, bmall5, bmall6, bmall7, bmall8, bmall9, bmall10, bmall11, bmall12, bmall13, bmall14, bmall15, bmall16, bmall17, bmall18, bmall19, bmall20, bmall21, bmall22, bmall23, bmall24, bmall25, bmall26, bmall27, bmall28, bmall29, bmall30, bmall31)>;
def eBM1LL : AIE4Vector512RegisterClass<(add bmbll0, bmbll1, bmbll2, bmbll3, bmbll4, bmbll5, bmbll6, bmbll7, bmbll8, bmbll9, bmbll10, bmbll11, bmbll12, bmbll13, bmbll14, bmbll15, bmbll16, bmbll17, bmbll18, bmbll19, bmbll20, bmbll21, bmbll22, bmbll23, bmbll24, bmbll25, bmbll26, bmbll27, bmbll28, bmbll29, bmbll30, bmbll31)>;
def eBM0LH : AIE4Vector512RegisterClass<(add bmalh0, bmalh1, bmalh2, bmalh3, bmalh4, bmalh5, bmalh6, bmalh7, bmalh8, bmalh9, bmalh10, bmalh11, bmalh12, bmalh13, bmalh14, bmalh15, bmalh16, bmalh17, bmalh18, bmalh19, bmalh20, bmalh21, bmalh22, bmalh23, bmalh24, bmalh25, bmalh26, bmalh27, bmalh28, bmalh29, bmalh30, bmalh31)>;
def eBM1LH : AIE4Vector512RegisterClass<(add bmblh0, bmblh1, bmblh2, bmblh3, bmblh4, bmblh5, bmblh6, bmblh7, bmblh8, bmblh9, bmblh10, bmblh11, bmblh12, bmblh13, bmblh14, bmblh15, bmblh16, bmblh17, bmblh18, bmblh19, bmblh20, bmblh21, bmblh22, bmblh23, bmblh24, bmblh25, bmblh26, bmblh27, bmblh28, bmblh29, bmblh30, bmblh31)>;
def eBM0HL : AIE4Vector512RegisterClass<(add bmahl0, bmahl1, bmahl2, bmahl3, bmahl4, bmahl5, bmahl6, bmahl7, bmahl8, bmahl9, bmahl10, bmahl11, bmahl12, bmahl13, bmahl14, bmahl15, bmahl16, bmahl17, bmahl18, bmahl19, bmahl20, bmahl21, bmahl22, bmahl23, bmahl24, bmahl25, bmahl26, bmahl27, bmahl28, bmahl29, bmahl30, bmahl31)>;
def eBM1HL : AIE4Vector512RegisterClass<(add bmbhl0, bmbhl1, bmbhl2, bmbhl3, bmbhl4, bmbhl5, bmbhl6, bmbhl7, bmbhl8, bmbhl9, bmbhl10, bmbhl11, bmbhl12, bmbhl13, bmbhl14, bmbhl15, bmbhl16, bmbhl17, bmbhl18, bmbhl19, bmbhl20, bmbhl21, bmbhl22, bmbhl23, bmbhl24, bmbhl25, bmbhl26, bmbhl27, bmbhl28, bmbhl29, bmbhl30, bmbhl31)>;
def eBM0HH : AIE4Vector512RegisterClass<(add bmahh0, bmahh1, bmahh2, bmahh3, bmahh4, bmahh5, bmahh6, bmahh7, bmahh8, bmahh9, bmahh10, bmahh11, bmahh12, bmahh13, bmahh14, bmahh15, bmahh16, bmahh17, bmahh18, bmahh19, bmahh20, bmahh21, bmahh22, bmahh23, bmahh24, bmahh25, bmahh26, bmahh27, bmahh28, bmahh29, bmahh30, bmahh31)>;
def eBM1HH : AIE4Vector512RegisterClass<(add bmbhh0, bmbhh1, bmbhh2, bmbhh3, bmbhh4, bmbhh5, bmbhh6, bmbhh7, bmbhh8, bmbhh9, bmbhh10, bmbhh11, bmbhh12, bmbhh13, bmbhh14, bmbhh15, bmbhh16, bmbhh17, bmbhh18, bmbhh19, bmbhh20, bmbhh21, bmbhh22, bmbhh23, bmbhh24, bmbhh25, bmbhh26, bmbhh27, bmbhh28, bmbhh29, bmbhh30, bmbhh31)>;
def eBM : AIE4Vector512RegisterClass<(add eBM0LL, eBM1LL, eBM0LH, eBM1LH, eBM0HL, eBM1HL, eBM0HH, eBM1HH)>;
def mBMm : AIE4Vector512RegisterClass<(add eBM0LL, eBM1LL, eBM0LH, eBM1LH, eBM0HL, eBM1HL, eBM0HH, eBM1HH)>;


// --- 528-Bit MX REGISTER CLASSES ---
class AIE4Vector528RegisterClass<dag reglist, RegAltNameIndex idx = NoRegAltName>
      : AIE4RegisterClassSpillSize<528, 1024, 512, [i32], reglist, idx>;

def eMXF_Xse : AIE4Vector528RegisterClass<(add mxf_x0, mxf_x2)>;
def eMXF_Xso : AIE4Vector528RegisterClass<(add mxf_x1, mxf_x3)>;

def mMXF_Xsem : AIE4Vector528RegisterClass<(add eMXF_Xse)>;
def mMXF_Xsen : AIE4Vector528RegisterClass<(add eMXF_Xse)>;
def mMXF_Xses : AIE4Vector528RegisterClass<(add eMXF_Xse)>;
def mMXF_Xsev : AIE4Vector528RegisterClass<(add eMXF_Xse)>;
def mMXF_Xsm : AIE4Vector528RegisterClass<(add eMXF_Xse, eMXF_Xso)>;
def mMXF_Xsn : AIE4Vector528RegisterClass<(add eMXF_Xse, eMXF_Xso)>;
def mMXF_Xsom : AIE4Vector528RegisterClass<(add eMXF_Xso)>;
def mMXF_Xson : AIE4Vector528RegisterClass<(add eMXF_Xso)>;
def mMXF_Xsos : AIE4Vector528RegisterClass<(add eMXF_Xso)>;
def mMXF_Xsov : AIE4Vector528RegisterClass<(add eMXF_Xso)>;
def mMXF_Xss : AIE4Vector528RegisterClass<(add eMXF_Xse, eMXF_Xso)>;
def mMXF_Xsv : AIE4Vector528RegisterClass<(add eMXF_Xse, eMXF_Xso)>;


// --- 576-Bit MX REGISTER CLASSES ---
class AIE4Vector576RegisterClass<dag reglist, RegAltNameIndex idx = NoRegAltName>
      : AIE4RegisterClassSpillSize<576, 1024, 512, [i32], reglist, idx>;

def eMXI_Xse : AIE4Vector576RegisterClass<(add mxi_x0, mxi_x2)>;
def eMXI_Xso : AIE4Vector576RegisterClass<(add mxi_x1, mxi_x3)>;
def mMXI_Xsem : AIE4Vector576RegisterClass<(add eMXI_Xse)>;
def mMXI_Xsen : AIE4Vector576RegisterClass<(add eMXI_Xse)>;
def mMXI_Xses : AIE4Vector576RegisterClass<(add eMXI_Xse)>;
def mMXI_Xsev : AIE4Vector576RegisterClass<(add eMXI_Xse)>;
def mMXI_Xsm : AIE4Vector576RegisterClass<(add eMXI_Xse, eMXI_Xso)>;
def mMXI_Xsn : AIE4Vector576RegisterClass<(add eMXI_Xse, eMXI_Xso)>;
def mMXI_Xsom : AIE4Vector576RegisterClass<(add eMXI_Xso)>;
def mMXI_Xson : AIE4Vector576RegisterClass<(add eMXI_Xso)>;
def mMXI_Xsos : AIE4Vector576RegisterClass<(add eMXI_Xso)>;
def mMXI_Xsov : AIE4Vector576RegisterClass<(add eMXI_Xso)>;
def mMXI_Xss : AIE4Vector576RegisterClass<(add eMXI_Xse, eMXI_Xso)>;
def mMXI_Xsv : AIE4Vector576RegisterClass<(add eMXI_Xse, eMXI_Xso)>;


// --- 1024-Bit VECTOR REGISTER CLASSES ---
class AIE4Vector1024RegisterClass<dag reglist, RegAltNameIndex idx = NoRegAltName> :
    AIE4RegisterClass<1024, 1024, [v128i8, v64i16, v64bf16, v64f16, v32i32, v16i64, v32f32], reglist, idx>;

let GeneratePressureSet = true in
def eY : AIE4Vector1024RegisterClass<(add y0, y1, y2, y3, y4, y5, y6, y7)>;
def mYc : AIE4Vector1024RegisterClass<(add eY)>;
def mYb : AIE4Vector1024RegisterClass<(add eY)>;
def mYn : AIE4Vector1024RegisterClass<(add eY)>;
def mYfp6 : AIE4Vector1024RegisterClass<(add eY)>;
def mYs : AIE4Vector1024RegisterClass<(add eY)>;
def mMv_Y_dst : AIE4Vector1024RegisterClass<(add eY)>;
def mYm : AIE4Vector1024RegisterClass<(add eY)>;
def mYa : AIE4Vector1024RegisterClass<(add eY)>;
def mYv : AIE4Vector1024RegisterClass<(add eY)>;

def eCM0L : AIE4Vector1024RegisterClass<(add cmal0, cmal1, cmal2, cmal3, cmal4, cmal5, cmal6, cmal7, cmal8, cmal9, cmal10, cmal11, cmal12, cmal13, cmal14, cmal15, cmal16, cmal17, cmal18, cmal19, cmal20, cmal21, cmal22, cmal23, cmal24, cmal25, cmal26, cmal27, cmal28, cmal29, cmal30, cmal31)>;
def eCM1L : AIE4Vector1024RegisterClass<(add cmbl0, cmbl1, cmbl2, cmbl3, cmbl4, cmbl5, cmbl6, cmbl7, cmbl8, cmbl9, cmbl10, cmbl11, cmbl12, cmbl13, cmbl14, cmbl15, cmbl16, cmbl17, cmbl18, cmbl19, cmbl20, cmbl21, cmbl22, cmbl23, cmbl24, cmbl25, cmbl26, cmbl27, cmbl28, cmbl29, cmbl30, cmbl31)>;
def eCM0H : AIE4Vector1024RegisterClass<(add cmah0, cmah1, cmah2, cmah3, cmah4, cmah5, cmah6, cmah7, cmah8, cmah9, cmah10, cmah11, cmah12, cmah13, cmah14, cmah15, cmah16, cmah17, cmah18, cmah19, cmah20, cmah21, cmah22, cmah23, cmah24, cmah25, cmah26, cmah27, cmah28, cmah29, cmah30, cmah31)>;
def eCM1H : AIE4Vector1024RegisterClass<(add cmbh0, cmbh1, cmbh2, cmbh3, cmbh4, cmbh5, cmbh6, cmbh7, cmbh8, cmbh9, cmbh10, cmbh11, cmbh12, cmbh13, cmbh14, cmbh15, cmbh16, cmbh17, cmbh18, cmbh19, cmbh20, cmbh21, cmbh22, cmbh23, cmbh24, cmbh25, cmbh26, cmbh27, cmbh28, cmbh29, cmbh30, cmbh31)>;
def eCM : AIE4Vector1024RegisterClass<(add eCM0L, eCM1L, eCM0H, eCM1H)>;
def mCMm : AIE4Vector1024RegisterClass<(add eCM0L, eCM1L, eCM0H, eCM1H)>;

def eLdFifoHReg : AIE4Vector1024RegisterClass<(add lfh0, lfh1)>;
def eLdFifoLReg : AIE4Vector1024RegisterClass<(add lfl0, lfl1)>;
def mStFifol : AIE4Vector1024RegisterClass<(add sfl)>;
def mStFifoh : AIE4Vector1024RegisterClass<(add sfh)>;
def mLdFifoH : AIE4Vector1024RegisterClass<(add eLdFifoHReg)>;
def mLdFifoL : AIE4Vector1024RegisterClass<(add eLdFifoLReg)>;
// Register class backing the POPX/FILLX extra state. lfe is its only member,
// so lfe must stay allocatable (unreserved) for RA to place fifo-extra values;
// matches the mFifoExtra/`n` class on AIE2P/AIE2PS.
let GeneratePressureSet = true in
def mFifoExtra : AIE4Vector1024RegisterClass<(add lfe)>;
def mFifoHLReg : AIE4Vector1024RegisterClass<(add mStFifoh, mStFifol, eLdFifoHReg, eLdFifoLReg, mFifoExtra)>;
def mFifoHLReg_src_1024 : AIE4Vector1024RegisterClass<(add mStFifoh, mStFifol, eLdFifoHReg, eLdFifoLReg, mFifoExtra)>;
def mMv_fifo_dst : AIE4Vector1024RegisterClass<(add mStFifoh, mStFifol, eLdFifoHReg, eLdFifoLReg, mFifoExtra)>;

def mMv_Y_fifo_src : AIE4Vector1024RegisterClass<(add eY, mStFifoh, mStFifol, eLdFifoHReg, eLdFifoLReg, mFifoExtra)>;

def mZEw : AIE4Vector1024RegisterClass<(add zeb)>;

def mZQ0b_1K : AIE4Vector1024RegisterClass<(add zqa_r0)>;
def mZQ1b_1K : AIE4Vector1024RegisterClass<(add zqa_r1)>;
def mZQ2b_1K : AIE4Vector1024RegisterClass<(add zqa_r2)>;
def mZQ3b_1K : AIE4Vector1024RegisterClass<(add zqa_r3)>;
def mZQ4b_1K : AIE4Vector1024RegisterClass<(add zqa_r4)>;
def mZQ5b_1K : AIE4Vector1024RegisterClass<(add zqa_r5)>;
def mQb_1K : AIE4Vector1024RegisterClass<(add mZQ0b_1K, mZQ1b_1K, mZQ2b_1K, mZQ3b_1K, mZQ4b_1K, mZQ5b_1K)>;
def mQb_1K_E2 : AIE4Vector1024RegisterClass<(add mZQ0b_1K, mZQ1b_1K, mZQ2b_1K, mZQ3b_1K, mZQ4b_1K, mZQ5b_1K)>;
def mQb_1K_MR : AIE4Vector1024RegisterClass<(add mZQ0b_1K, mZQ1b_1K, mZQ2b_1K, mZQ3b_1K, mZQ4b_1K, mZQ5b_1K)>;


// --- 1056-Bit MX REGISTER CLASSES ---
class AIE4Vector1056RegisterClass<dag reglist, RegAltNameIndex idx = NoRegAltName>
      : AIE4RegisterClassSpillSize<1056, 2048, 512, [i32], reglist, idx>;

let GeneratePressureSet = true in
def eMXF_Ys : AIE4Vector1056RegisterClass<(add mxf_y0, mxf_y1)>;
def mMXc : AIE4Vector1056RegisterClass<(add eMXF_Ys)>;
def mMXF_Ysa : AIE4Vector1056RegisterClass<(add eMXF_Ys)>;
def mMXF_Ysb : AIE4Vector1056RegisterClass<(add eMXF_Ys)>;
def mMXF_Ysm : AIE4Vector1056RegisterClass<(add eMXF_Ys)>;


// --- 1152-Bit MX REGISTER CLASSES ---
class AIE4Vector1152RegisterClass<dag reglist, RegAltNameIndex idx = NoRegAltName>
      : AIE4RegisterClassSpillSize<1152, 2048, 512, [i32], reglist, idx>;

let GeneratePressureSet = true in
def eMXI_Ys : AIE4Vector1152RegisterClass<(add mxi_y0, mxi_y1)>;
def mMXI_Ysa : AIE4Vector1152RegisterClass<(add eMXI_Ys)>;
def mMXI_Ysb : AIE4Vector1152RegisterClass<(add eMXI_Ys)>;
def mMXI_Ysm : AIE4Vector1152RegisterClass<(add eMXI_Ys)>;

def eF_Za : AIE4Vector1152RegisterClass<(add f_za0, f_za1, f_za2, f_za3, f_za4, f_za5, f_za6, f_za7, f_za8, f_za9, f_za10, f_za11, f_za12, f_za13, f_za14, f_za15, f_za16, f_za17, f_za18, f_za19, f_za20, f_za21, f_za22, f_za23, f_za24, f_za25, f_za26, f_za27, f_za28, f_za29, f_za30, f_za31)>;


// --- 2048-Bit VECTOR REGISTER CLASSES ---
class AIE4Vector2048RegisterClass<dag reglist, RegAltNameIndex idx = NoRegAltName> :
    AIE4RegisterClass<2048, 1024, [v64i32, v32i64, v64f32, v128f16], reglist, idx>;

def eDM0 : AIE4Vector2048RegisterClass<(add dma0, dma1, dma2, dma3, dma4, dma5, dma6, dma7, dma8, dma9, dma10, dma11, dma12, dma13, dma14, dma15, dma16, dma17, dma18, dma19, dma20, dma21, dma22, dma23, dma24, dma25, dma26, dma27, dma28, dma29, dma30, dma31)>;
def eDM1 : AIE4Vector2048RegisterClass<(add dmb0, dmb1, dmb2, dmb3, dmb4, dmb5, dmb6, dmb7, dmb8, dmb9, dmb10, dmb11, dmb12, dmb13, dmb14, dmb15, dmb16, dmb17, dmb18, dmb19, dmb20, dmb21, dmb22, dmb23, dmb24, dmb25, dmb26, dmb27, dmb28, dmb29, dmb30, dmb31)>;
let GeneratePressureSet = true in
def eDM : AIE4Vector2048RegisterClass<(add eDM0, eDM1)>;
def mDMv : AIE4Vector2048RegisterClass<(add eDM0, eDM1)>;
def mDMm : AIE4Vector2048RegisterClass<(add eDM0, eDM1)>;

def eLdFifoReg : AIE4Vector2048RegisterClass<(add lf0, lf1)>;
def mLdFifo_a : AIE4Vector2048RegisterClass<(add eLdFifoReg)>;
def mLdFifo_b : AIE4Vector2048RegisterClass<(add eLdFifoReg)>;
let GeneratePressureSet = true in
def mStFifo : AIE4Vector2048RegisterClass<(add sf)>;

// --- 16kbit-Bit VECTOR REGISTER CLASSES ---
class AIE4Vector16kbitRegisterClass<dag reglist, RegAltNameIndex idx = NoRegAltName> :
    AIE4RegisterClass<16384, 1024, [v512i32], reglist, idx>;

def eBMahhClass : AIE4Vector16kbitRegisterClass<(add bmahh)>;
def eBMahlClass : AIE4Vector16kbitRegisterClass<(add bmahl)>;
def eBMalhClass : AIE4Vector16kbitRegisterClass<(add bmalh)>;
def eBMallClass : AIE4Vector16kbitRegisterClass<(add bmall)>;
def eBMbhhClass : AIE4Vector16kbitRegisterClass<(add bmbhh)>;
def eBMbhlClass : AIE4Vector16kbitRegisterClass<(add bmbhl)>;
def eBMblhClass : AIE4Vector16kbitRegisterClass<(add bmblh)>;
def eBMbllClass : AIE4Vector16kbitRegisterClass<(add bmbll)>;

def eBMClass : AIE4Vector16kbitRegisterClass<(add bmahh, bmahl, bmalh, bmall, bmbhh, bmbhl, bmblh, bmbll)>;


// --- 32kbit-Bit VECTOR REGISTER CLASSES ---
class AIE4Vector32kbitRegisterClass<dag reglist, RegAltNameIndex idx = NoRegAltName> :
    AIE4RegisterClass<32768, 1024, [v1024i32], reglist, idx>;

def eCMahClass : AIE4Vector32kbitRegisterClass<(add cmah)>;
def eCMalClass : AIE4Vector32kbitRegisterClass<(add cmal)>;
def eCMbhClass : AIE4Vector32kbitRegisterClass<(add cmbh)>;
def eCMblClass : AIE4Vector32kbitRegisterClass<(add cmbl)>;

def eCMClass : AIE4Vector32kbitRegisterClass<(add cmah, cmal, cmbh, cmbl)>;


// --- 64kbit-Bit VECTOR REGISTER CLASSES ---
class AIE4Vector64kbitRegisterClass<dag reglist, RegAltNameIndex idx = NoRegAltName> :
    AIE4RegisterClass<65536, 1024, [v2048i32], reglist, idx>;

def eDMaClass : AIE4Vector64kbitRegisterClass<(add dma)>;
def eDMbClass : AIE4Vector64kbitRegisterClass<(add dmb)>;

def eDMClass : AIE4Vector64kbitRegisterClass<(add dma, dmb)>;

// convenient register classes
def VEC128 : AIE4Vector128RegisterClass<(add eZEGa)>;
def VEC256 : AIE4Vector256RegisterClass<(add eWhe, eWho, eWle, eWlo)>;
let GeneratePressureSet = true in
def VEC512 : AIE4Vector512RegisterClass<(add mXm)>;
def VEC1024 : AIE4Vector1024RegisterClass<(add eY)>;

def ACC512 : AIE4Vector512RegisterClass<(add mBMm)>;
def ACC1024 : AIE4Vector1024RegisterClass<(add mCMm)>;
def ACC2048 : AIE4Vector2048RegisterClass<(add mDMm)>;
def ACC16384 : AIE4Vector16kbitRegisterClass<(add eBMClass)>;
def ACC32768 : AIE4Vector32kbitRegisterClass<(add eCMClass)>;
let GeneratePressureSet = true in
def ACC65536 : AIE4Vector64kbitRegisterClass<(add eDMClass)>;

def FIFO1024 : AIE4Vector1024RegisterClass<(add mFifoHLReg, mFifoExtra)>;
def FIFO2048 : AIE4Vector2048RegisterClass<(add eLdFifoReg, sf)>;

def eSpecial20 : AIE4Scalar20RegisterClass<(add ls, lr, le, sp, pc, CORE_ID)>;

foreach RC = [eP, eM, eDN, eDJ, eDC, eSpecial20] in // TODO: add mSPa if needed
  def RC # _as_32Bit : AIE4ScalarRegisterClass<(add RC)>;

def sub_ptr : SubRegIndex<20, 0>;
def sub_fifo : SubRegIndex<2048, 20>;
def sub_avail : SubRegIndex<32, 2068>;

// The FIFO load-state composite is spilled/reloaded one sub-register at a time
// (sub_fifo as two 1024-bit halves through Y, sub_ptr and sub_avail as scalars
// that each round up to a 32-bit slot), so its real spill footprint is
// 2048 + 32 + 32 = 2112 bits (264 bytes), not the tightly packed covered
// extent of 20 + 2048 + 32 = 2100 bits.
class AIE4FifoCompoundRegisterClass<dag reglist>
    : AIE4RegisterClass<2112, 1024, [i32], reglist>;

let SubRegIndices = [sub_fifo, sub_ptr, sub_avail], CoveredBySubRegs = 1 in {
  def plfr0 : AIE4_1BitReg<0, "plfr0", [lf0, p0, r24]>;
  def plfr1 : AIE4_1BitReg<1, "plfr1", [lf1, p1, r25]>;
}
let GeneratePressureSet = true in
def ePSRFLdF : AIE4FifoCompoundRegisterClass<(add plfr0, plfr1)>;

def spill_eS_to_eR : AIE4ScalarRegisterClass<(add eS, eR)>;
def spill_eP_to_eR : AIE4ScalarRegisterClass<(add eP, eR)>;
def spill_eM_to_eR : AIE4ScalarRegisterClass<(add eM, eR, eDN)>;
def spill_eDN_to_eR : AIE4ScalarRegisterClass<(add eDN, eR)>;
def spill_eDJ_to_eR : AIE4ScalarRegisterClass<(add eDJ, eR, eDN)>;
def spill_eDC_to_eR : AIE4ScalarRegisterClass<(add eDC, eR)>;
def spill_eI_to_eR : AIE4ScalarRegisterClass<(add eI, eR)>;

def spill_vec1024_to_composite : AIE4Vector1024RegisterClass<(add mYm, mCMm)> {
  let ConsiderInPreRAScheduling = false;
}

} // End AIE4 Namespace
