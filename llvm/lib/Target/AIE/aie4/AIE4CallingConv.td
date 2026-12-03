//==-AIE4CallingConv.td -Calling Conventions AIE4 *- -------tablegen -*-==//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2025-2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//
//
// This describes the calling conventions for the AIE4 architecture.
//
//===----------------------------------------------------------------------===//

/*
  // ABI

    // number of hardware loop levels exposed to compiler
    zloop_levels                  : 1;
    zloop_count_reserved_register : LC;
    zloop_start_reserved_register : LS;
    zloop_end_reserved_register   : LE;

    zloop_relative;

    counting_loop_levels          : unlimited;
    counting_loop_prelude         : -1;


    callee_saved                      : r8, r9, r10, r11, r12, r13, r14, r15, p6, p7;
    argument_registers                : r0, r1, r2, r3, r4, r5, r6, r7;
    argument_registers void*          : p0, p1, p2, p3, p4, p5;
    argument_registers uint6_t        : S;
    argument_registers_return         : r0,r1;
    argument_registers_return void*   : p0,p1;
    argument_registers v8w32          : W;
    argument_registers v4w32          : W;
    argument_registers v16w32         : X;
    argument_registers v32w32         : y2, y3, y4, y5;
    argument_registers v64w32         : DM;
    argument_registers w64            : L;
    argument_registers w128           : W;
#ifdef ME_HAS_MX_OCP
    argument_registers MXF_W_t        : MXF_Ws;
    argument_registers MXF_X_t        : MXF_Xs;
    argument_registers MXF_Y_t        : MXF_Ys;
    argument_registers MXI_W_t        : MXI_Ws;
    argument_registers MXI_X_t        : MXI_Xs;
    argument_registers MXI_Y_t        : MXI_Ys;
#endif
#ifdef ME_HAS_MX6
    argument_registers MX6_W_t        : MX6_Ws;
    argument_registers MX6_X_t        : MX6_Xs;
    argument_registers MX6_Y_t        : MX6_Ys;
#endif
    argument_registers v32w2048       : EM0, EM1;

*/


// Scalar regs
def AssignToPTR     : CCAssignToReg<[p0, p1, p2, p3, p4, p5]>;
def AssignToGPR     : CCAssignToReg<[r0, r1, r2, r3, r4, r5, r6, r7]>;
def AssignToLReg    : CCAssignToReg<[l0, l1, l2, l3, l4, l5, l6, l7,
                                     l8, l9, l10, l11, l12, l13, l15]>;

// "General Purpose" vregs
def AssignToVecW : CCAssignToReg<[
  wl0,wl2,wl4,wl6,wl8,wl10,wl12,wl14,
  wl1,wl3,wl5,wl7,wl9,wl11,wl13,wl15,
  wh0,wh2,wh4,wh6,wh8,wh10,wh12,wh14,
  wh1,wh3,wh5,wh7,wh9,wh11,wh13,wh15]>;
def AssignToVecX : CCAssignToReg<[
  x0,x2,x4,x6,x8,x10,x12,x14,
  x1,x3,x5,x7,x9,x11,x13,x15]>;
def AssignToVecY : CCAssignToReg<[y2,y3,y4,y5]>;

def AssignToVecDM : CCAssignToReg<[
  dma0,dma1,dma2,dma3,dma4,dma5,dma6,dma7,
  dma8,dma9,dma10,dma11,dma12,dma13,dma14,dma15,
  dma16,dma17,dma18,dma19,dma20,dma21,dma22,dma23,
  dma24,dma25,dma26,dma27,dma28,dma29,dma30,dma31,
  
  dmb0,dmb1,dmb2,dmb3,dmb4,dmb5,dmb6,dmb7,
  dmb8,dmb9,dmb10,dmb11,dmb12,dmb13,dmb14,dmb15,
  dmb16,dmb17,dmb18,dmb19,dmb20,dmb21,dmb22,dmb23,
  dmb24,dmb25,dmb26,dmb27,dmb28,dmb29,dmb30,dmb31]>;

def AssignToMXF_Y : CCAssignToReg<[mxf_y0, mxf_y1]>;
def AssignToMXF_X : CCAssignToReg<[mxf_x0, mxf_x1, mxf_x2, mxf_x3]>;
def AssignToMXF_W : CCAssignToReg<[mxf_wl0, mxf_wl1, mxf_wl2, mxf_wl3, mxf_wh0,
                                   mxf_wh1, mxf_wh2, mxf_wh3]>;
def AssignToMXI_Y : CCAssignToReg<[mxi_y0, mxi_y1]>;
def AssignToMXI_X : CCAssignToReg<[mxi_x0, mxi_x1, mxi_x2, mxi_x3]>;
def AssignToMXI_W : CCAssignToReg<[mxi_wl0, mxi_wl1, mxi_wl2, mxi_wl3, mxi_wh0,
                                   mxi_wh1, mxi_wh2, mxi_wh3]>;

// Let's define the list of vector types in a single place.
// TODO: MX types are not yet supported.
class VectorTypes {
  list<ValueType> V32Bits   = [v4i8, v2i16, v2bf16, v2f16];
  list<ValueType> V64Bits   = [v8i8, v4i16, v4bf16, v4f16, v2i32, v2f32];
  list<ValueType> V128Bits  = [v16i8, v8i16, v4i32, v8bf16, v8f16, v4f32];
  list<ValueType> V256Bits  = [v32i8, v16i16, v8i32, v16bf16, v16f16, v8f32, v4i64];
  list<ValueType> V512Bits  = [v64i8, v32i16, v32bf16, v32f16, v16i32, v8i64, v16f32];
  list<ValueType> V1024Bits = [v128i8, v64i16, v64bf16, v64f16, v32i32, v16i64, v32f32];
  list<ValueType> Acc2048Bits = [v256i8, v128i16, v128f16, v64i32, v32i64, v64f32];
}
def AIE4VTypes : VectorTypes<>;

def RetCC_AIE4
    : CallingConv<[

          CCIfType<[i528], AssignToMXF_X>, CCIfType<[i264], AssignToMXF_W>,
          CCIfType<[i1056], AssignToMXF_Y>,

          CCIfType<[i576], AssignToMXI_X>, CCIfType<[i288], AssignToMXI_W>,
          CCIfType<[i1152], AssignToMXI_Y>,

          // pointers are passed in registers
          CCIfType<[ptr0], AssignToPTR>,

          // Promote i1/i8/i16 arguments to i32.
          CCIfType<[i1, i8, i16, bf16, f16], CCPromoteToType<i32>>,

          // Remaining scalars are returned in GPRs
          CCIfType<[i32, f32, v2bf16, v2f16, i64], AssignToGPR>,

          // 32-bits vectors go in GPRs
          CCIfType<AIE4VTypes.V32Bits, AssignToGPR>,
          // 64-bits vectors go in L regs
          CCIfType<AIE4VTypes.V64Bits, AssignToLReg>,
          // 128-bits vectors go in W regs
          CCIfType<AIE4VTypes.V128Bits, AssignToVecW>,
          // 256-bits vectors go in W regs
          CCIfType<AIE4VTypes.V256Bits, AssignToVecW>,
          // 512-bits vectors go in X regs
          CCIfType<AIE4VTypes.V512Bits, AssignToVecX>,
          // 1024-bits vectors go in Y regs
          CCIfType<AIE4VTypes.V1024Bits, AssignToVecY>,

          // 2048-bits accumulators go in DM regs
          CCIfType<AIE4VTypes.Acc2048Bits, AssignToVecDM>,
]>;

//===----------------------------------------------------------------------===//
// AIE4 Argument Calling Conventions
//===----------------------------------------------------------------------===//
def CC_AIE4_Stack
    : CallingConv<[

          CCIfType<[i264, i288, i528, i576, i1152, i1056],
                   CCCustom<"CC_AIE4_Handle_MX_Stack">>,

          // Promote i8/i16 arguments to i32.
          CCIfType<[i1, i8, i16], CCPromoteToType<i32>>,

          // Ensure split arguments are stored in natural order on the stack.
          CCIf<"ArgFlags.isSplit() || !State.getPendingLocs().empty()",
               CCCustom<"CC_AIEX_Handle_Split_Arg_Stack">>,

          // Integer values get stored in stack slots that are 4 bytes in
          // size and 4-byte aligned. Same for pointers
          CCIfType<[i32, f32, ptr0, bf16, f16, v2bf16, v2f16],
                   CCAssignToStack<4, 4>>,

          // 32-bits vectors are 4-bytes aligned
          CCIfType<AIE4VTypes.V32Bits, CCAssignToStack<4, 4>>,
          // 64-bits vectors are 4-bytes aligned
          CCIfType<AIE4VTypes.V64Bits, CCAssignToStack<8, 4>>,
          // 128-bits vectors are 16-bytes aligned
          CCIfType<AIE4VTypes.V128Bits, CCAssignToStack<16, 16>>,
          // 256, 512 and 1024 bits vectors are 32-bytes aligned
          CCIfType<AIE4VTypes.V256Bits, CCAssignToStack<32, 32>>,
          CCIfType<AIE4VTypes.V512Bits, CCAssignToStack<64, 32>>,
          CCIfType<AIE4VTypes.V1024Bits, CCAssignToStack<128, 32>>,

          // 512, 1024, 2048 bits accumulator are 32-bytes aligned
          CCIfType<AIE4VTypes.V512Bits, CCAssignToStack<64, 32>>,
          CCIfType<AIE4VTypes.V1024Bits, CCAssignToStack<128, 32>>,
          CCIfType<AIE4VTypes.Acc2048Bits, CCAssignToStack<256, 32>>]>;

def CC_AIE4
    : CallingConv<[

          CCIfType<[i528], AssignToMXF_X>, CCIfType<[i264], AssignToMXF_W>,
          CCIfType<[i1056], AssignToMXF_Y>,

          CCIfType<[i576], AssignToMXI_X>, CCIfType<[i288], AssignToMXI_W>,
          CCIfType<[i1152], AssignToMXI_Y>,

          // pointers are passed in registers
          CCIfType<[ptr0], AssignToPTR>,

          // Promote i8/i16 arguments to i32.
          CCIfType<[i1, i8, i16, bf16, f16], CCPromoteToType<i32>>,

          // Do not split arguments half on the stack, and half in registers
          // And ensure split arguments are stored in natural order on the
          // stack.
          CCIf<"ArgFlags.isSplit() || !State.getPendingLocs().empty()",
               CCCustom<"CC_AIE4_Handle_Split_Arg">>,

          // Integer arguments are passed in integer registers if available.
          CCIfType<[i32, f32, v2bf16, v2f16], AssignToGPR>,

          // 32-bits vectors go in GPRs
          CCIfType<AIE4VTypes.V32Bits, AssignToGPR>,
          // 64-bits vectors go in L regs
          CCIfType<AIE4VTypes.V64Bits, AssignToLReg>,
          // 128-bits vectors go in W regs
          CCIfType<AIE4VTypes.V128Bits, AssignToVecW>,
          // 256-bits vectors go in W regs
          CCIfType<AIE4VTypes.V256Bits, AssignToVecW>,
          // 512-bits vectors go X regs
          CCIfType<AIE4VTypes.V512Bits, AssignToVecX>,
          // 1024-bits vectors go in Y regs
          CCIfType<AIE4VTypes.V1024Bits, AssignToVecY>,

          // 2048-bits accumulators go in DM regs
          CCIfType<AIE4VTypes.Acc2048Bits, AssignToVecDM>,

          // Couldn't pass in registers, must be on the stack
          CCDelegateTo<CC_AIE4_Stack>]>;

def CSR_AIE4
    : CalleeSavedRegs<(add lr, l4, l5, l6, l7, r8, r9, r10, r11, r12, r13, r14, r15, p6, p7)>;

def CSR_AIE4_Vec
    : CalleeSavedRegs<(add lr, r8, r9, r10, r11, r12, r13, r14, r15, p6, p7,
          (sequence "wl%u", 0, 15), (sequence "wh%u", 0, 15),
          (sequence "bmall%u", 0, 31), (sequence "bmalh%u", 0, 31),
          (sequence "bmahl%u", 0, 31), (sequence "bmahh%u", 0, 31),
          (sequence "bmbll%u", 0, 31), (sequence "bmblh%u", 0, 31),
          (sequence "bmbhl%u", 0, 31), (sequence "bmbhh%u", 0, 31),
          (sequence "cmal%u", 0, 31), (sequence "cmah%u", 0, 31),
          (sequence "cmbl%u", 0, 31), (sequence "cmbh%u", 0, 31),
          (sequence "dma%u", 0, 31), (sequence "dmb%u", 0, 31),
          bmall, bmalh, bmahl, bmahh, bmbll, bmblh, bmbhl, bmbhh,
          cmal, cmah, cmbl, cmbh,
          dma, dmb)>;

// Needed for implementation of AIERegisterInfo::getNoPreservedMask()
def CSR_NoRegs : CalleeSavedRegs<(add)>;
