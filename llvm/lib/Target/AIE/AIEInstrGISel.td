//===--AIEInstrGISel.td - gMIR instructions for AIE2 -------*- tablegen -*-===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2023-2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//
//
// This file adds gMIR instructions for the AIEngine target
//
//===----------------------------------------------------------------------===//

let InOperandList = (ins type0:$base, type1:$offset), hasSideEffects = 0  in {
  let OutOperandList = (outs type2:$val, type0:$ptr), mayLoad = 1 in {
    def G_AIE_POSTINC_LOAD : AIEGenericInstruction;
    def G_AIE_POSTINC_ZEXTLOAD : AIEGenericInstruction;
    def G_AIE_POSTINC_SEXTLOAD : AIEGenericInstruction;
  }
  let OutOperandList = (outs type2:$val), mayLoad = 1 in {
    def G_AIE_OFFSET_LOAD : AIEGenericInstruction;
    def G_AIE_OFFSET_ZEXTLOAD : AIEGenericInstruction;
    def G_AIE_OFFSET_SEXTLOAD : AIEGenericInstruction;
  }
}
let InOperandList = (ins type0:$base, type1:$modifier, type1:$size, type1: $stride, type1:$counter), hasSideEffects = 0  in {
  let OutOperandList = (outs type2:$val, type0:$ptr, type1:$counter_new), mayLoad = 1 in {
    def G_AIE_POSTINC_2D_LOAD : AIEGenericInstruction;
    def G_AIE_POSTINC_2D_ZEXTLOAD : AIEGenericInstruction;
    def G_AIE_POSTINC_2D_SEXTLOAD : AIEGenericInstruction;
  }
}
let InOperandList = (ins type0:$base, type1:$modifier, type1:$size1, type1:$size2, type1: $stride1, type1:$stride2, type1:$counter1, type1:$counter2), hasSideEffects = 0  in {
  let OutOperandList = (outs type2:$val, type0:$ptr, type1:$counter1_new, type1:$counter2_new), mayLoad = 1 in {
    def G_AIE_POSTINC_3D_LOAD : AIEGenericInstruction;
    def G_AIE_POSTINC_3D_ZEXTLOAD : AIEGenericInstruction;
    def G_AIE_POSTINC_3D_SEXTLOAD : AIEGenericInstruction;
  }
}
let InOperandList = (ins type2:$val, type0:$base, type1:$offset), hasSideEffects = 0, mayStore = 1  in {
  def G_AIE_POSTINC_STORE : AIEGenericInstruction {
    let OutOperandList = (outs type0:$ptr);
  }
  def G_AIE_OFFSET_STORE : AIEGenericInstruction {
    let OutOperandList = (outs);
  }
}
let InOperandList = (ins type2:$val, type0:$base, type1:$modifier, type1:$size, type1: $stride, type1:$counter), hasSideEffects = 0, mayStore = 1 in {
  def G_AIE_POSTINC_2D_STORE : AIEGenericInstruction {
    let OutOperandList = (outs type0:$ptr, type1:$counter_new);
  }
}
let InOperandList = (ins type2:$val, type0:$base, type1:$modifier, type1:$size1, type1:$size2, type1: $stride1, type1:$stride2, type1:$counter1, type1:$counter2), hasSideEffects = 0, mayStore = 1  in {
  def G_AIE_POSTINC_3D_STORE : AIEGenericInstruction {
    let OutOperandList = (outs type0:$ptr, type1:$counter1_new, type1:$counter2_new);
  }
}


let InOperandList = (ins type0:$base, type1:$idxSrc, type2:$accMatSrc), hasSideEffects = 0, mayLoad = 1  in {
  def G_AIE_INDEXED_LOAD : AIEGenericInstruction{
    let OutOperandList = (outs type2:$val);
  }
  def G_AIE_AUTOINC_INDEXED_LOAD : AIEGenericInstruction{
    let OutOperandList = (outs type2:$val, type1:$idxDst);
  }
}

let InOperandList = (ins type0:$base, type1:$offset, type2:$idxSrc, type3:$accMatSrc), hasSideEffects = 0, mayLoad = 1  in {
  def G_AIE_INDEXED_OFFSET_LOAD : AIEGenericInstruction{
    let OutOperandList = (outs type3:$val);
  }
  def G_AIE_INDEXED_POSTINC_LOAD : AIEGenericInstruction{
    let OutOperandList = (outs type3:$val, type0:$ptr);
  }
  def G_AIE_AUTOINC_INDEXED_OFFSET_LOAD : AIEGenericInstruction{
    let OutOperandList = (outs type3:$val, type2:$idxDst);
  }
  def G_AIE_AUTOINC_INDEXED_POSTINC_LOAD : AIEGenericInstruction{
    let OutOperandList = (outs type3:$val, type0:$ptr, type2:$idxDst);
  }
}

let InOperandList = (ins type0:$base, type1:$modifier, type1:$size, type1: $stride, type1:$counter, type2:$idxSrc, type3:$accMatSrc), hasSideEffects = 0, mayLoad = 1  in {
  def G_AIE_INDEXED_POSTINC_2D_LOAD : AIEGenericInstruction{
    let OutOperandList = (outs type3:$val, type0:$ptr, type1:$counter_new);
  }
  def G_AIE_AUTOINC_INDEXED_POSTINC_2D_LOAD : AIEGenericInstruction{
    let OutOperandList = (outs type3:$val, type0:$ptr, type1:$counter_new, type2:$idxDst);
  }
}

let InOperandList = (ins type0:$base, type1:$modifier, type1:$size1, type1:$size2, type1: $stride1, type1:$stride2, type1:$counter1, type1:$counter2, type2:$idxSrc, type3:$accMatSrc), hasSideEffects = 0, mayLoad = 1  in {
  def G_AIE_INDEXED_POSTINC_3D_LOAD : AIEGenericInstruction{
    let OutOperandList = (outs type3:$val, type0:$ptr, type1:$counter1_new, type1:$counter2_new);
  }
  def G_AIE_AUTOINC_INDEXED_POSTINC_3D_LOAD : AIEGenericInstruction{
    let OutOperandList = (outs type3:$val, type0:$ptr, type1:$counter1_new, type1:$counter2_new, type2:$idxDst);
  }
}

let InOperandList = (ins type2:$val, type0:$base, type1:$idxSrc), hasSideEffects = 0, mayStore = 1  in {
  def G_AIE_INDEXED_STORE : AIEGenericInstruction {
    let OutOperandList = (outs);
  }
  def G_AIE_AUTOINC_INDEXED_STORE : AIEGenericInstruction {
    let OutOperandList = (outs type1:$idxDst);
  }
}

let InOperandList = (ins type2:$val, type0:$base, type1:$offset, type3:$idxSrc), hasSideEffects = 0, mayStore = 1  in {
  def G_AIE_INDEXED_POSTINC_STORE : AIEGenericInstruction {
    let OutOperandList = (outs type0:$ptr);
  }
  def G_AIE_INDEXED_OFFSET_STORE : AIEGenericInstruction {
    let OutOperandList = (outs);
  }
  def G_AIE_AUTOINC_INDEXED_POSTINC_STORE : AIEGenericInstruction {
    let OutOperandList = (outs type0:$ptr, type3:$idxDst);
  }
  def G_AIE_AUTOINC_INDEXED_OFFSET_STORE : AIEGenericInstruction {
    let OutOperandList = (outs type3:$idxDst);
  }
}

let InOperandList = (ins type2:$val, type0:$base, type1:$modifier, type1:$size, type1: $stride, type1:$counter, type3:$idxSrc), hasSideEffects = 0, mayStore = 1 in {
  def G_AIE_INDEXED_POSTINC_2D_STORE : AIEGenericInstruction {
    let OutOperandList = (outs type0:$ptr, type1:$counter_new);
  }
  def G_AIE_AUTOINC_INDEXED_POSTINC_2D_STORE : AIEGenericInstruction {
    let OutOperandList = (outs type0:$ptr, type1:$counter_new, type3:$idxDst);
  }
}
let InOperandList = (ins type2:$val, type0:$base, type1:$modifier, type1:$size1, type1:$size2, type1: $stride1, type1:$stride2, type1:$counter1, type1:$counter2, type3:$idxSrc), hasSideEffects = 0, mayStore = 1  in {
  def G_AIE_INDEXED_POSTINC_3D_STORE : AIEGenericInstruction {
    let OutOperandList = (outs type0:$ptr, type1:$counter1_new, type1:$counter2_new);
  }
  def G_AIE_AUTOINC_INDEXED_POSTINC_3D_STORE : AIEGenericInstruction {
    let OutOperandList = (outs type0:$ptr, type1:$counter1_new, type1:$counter2_new, type3:$idxDst);
  }
}

// Indexed staging load instructions. These load from memory directly into
// the staging register (za) at a given index. hasSideEffects = 1 because they
// write to implicit physical registers (za, zsa, etc.). The intrinsic ID is
// stored as the first operand to distinguish formats (bf16/int/fp8). Mode is
// only present for formats that need crIntMMode.
//
// Operand contracts:
// - G_AIE_INDEXED_STAGING_LOAD
//     Defs: ()
//     Uses: (intrin, base, idxSrc [, mode])
// - G_AIE_AUTOINC_INDEXED_STAGING_LOAD
//     Defs: (idxDst)
//     Uses: (intrin, base, idxSrc [, mode])
// - G_AIE_INDEXED_STAGING_OFFSET_LOAD
//     Defs: ()
//     Uses: (intrin, base, offset, idxSrc [, mode])
// - G_AIE_AUTOINC_INDEXED_STAGING_OFFSET_LOAD
//     Defs: (idxDst)
//     Uses: (intrin, base, offset, idxSrc [, mode])
// - G_AIE_INDEXED_STAGING_POSTINC_LOAD
//     Defs: (ptrDst)
//     Uses: (intrin, base, modifier, idxSrc [, mode])
// - G_AIE_AUTOINC_INDEXED_STAGING_POSTINC_LOAD
//     Defs: (idxDst, ptrDst)
//     Uses: (intrin, base, modifier, idxSrc [, mode])
// - G_AIE_INDEXED_STAGING_POSTINC_2D_LOAD
//     Defs: (ptrDst, counterDst)
//     Uses: (intrin, base, modifier, size, stride, counter, idxSrc [, mode])
// - G_AIE_AUTOINC_INDEXED_STAGING_POSTINC_2D_LOAD
//     Defs: (idxDst, ptrDst, counterDst)
//     Uses: (intrin, base, modifier, size, stride, counter, idxSrc [, mode])
// - G_AIE_INDEXED_STAGING_POSTINC_3D_LOAD
//     Defs: (ptrDst, counter1Dst, counter2Dst)
//     Uses: (intrin, base, modifier, size1, size2, stride1, stride2,
//            counter1, counter2, idxSrc [, mode])
// - G_AIE_AUTOINC_INDEXED_STAGING_POSTINC_3D_LOAD
//     Defs: (idxDst, ptrDst, counter1Dst, counter2Dst)
//     Uses: (intrin, base, modifier, size1, size2, stride1, stride2,
//            counter1, counter2, idxSrc [, mode])
//
// Note:
// - AUTOINC = staging register index auto-increments (za[idx++])
// - POSTINC = memory pointer post-increment (ptr += modifier)
// - For AUTOINC staging loads, the explicit defs always start with idxDst,
//   followed by any memory-update defs.
let OutOperandList = (outs), InOperandList = (ins unknown:$intrin, variable_ops), hasSideEffects = 1, mayLoad = 1 in {
  def G_AIE_INDEXED_STAGING_LOAD : AIEGenericInstruction;
  def G_AIE_AUTOINC_INDEXED_STAGING_LOAD : AIEGenericInstruction;
  def G_AIE_INDEXED_STAGING_OFFSET_LOAD : AIEGenericInstruction;
  def G_AIE_INDEXED_STAGING_POSTINC_LOAD : AIEGenericInstruction;
  def G_AIE_AUTOINC_INDEXED_STAGING_OFFSET_LOAD : AIEGenericInstruction;
  def G_AIE_AUTOINC_INDEXED_STAGING_POSTINC_LOAD : AIEGenericInstruction;
  def G_AIE_INDEXED_STAGING_POSTINC_2D_LOAD : AIEGenericInstruction;
  def G_AIE_AUTOINC_INDEXED_STAGING_POSTINC_2D_LOAD : AIEGenericInstruction;
  def G_AIE_INDEXED_STAGING_POSTINC_3D_LOAD : AIEGenericInstruction;
  def G_AIE_AUTOINC_INDEXED_STAGING_POSTINC_3D_LOAD : AIEGenericInstruction;
}

// MX Staging FIFO loads - fused fifo_ld_pop + insert_staging for MX types.
// These load from FIFO directly into the indexed MX staging area (mxi_za).
// The intrinsic ID is the fifo load intrinsic, which specifies the MX data
// format (MXINT8, MXINT8 EBS8, MXFP8, MXFP6 or MXFP4).
//
// Operand contracts:
// - G_AIE_MX_INDEXED_STAGING_FIFO_LOAD (normal POP)
//     Defs: (ptrDst, fifoDst, posDst)
//     Uses: (intrin, ptrSrc, fifoSrc, posSrc, idxSrc)
// - G_AIE_MX_AUTOINC_INDEXED_STAGING_FIFO_LOAD (normal POP with idx++)
//     Defs: (idxDst, ptrDst, fifoDst, posDst)
//     Uses: (intrin, ptrSrc, fifoSrc, posSrc, idxSrc)
// - G_AIE_MX_INDEXED_STAGING_FIFO_POSTINC_LOAD (1D POP with modifier)
//     Defs: (ptrDst, fifoDst, posDst)
//     Uses: (intrin, ptrSrc, fifoSrc, posSrc, modifier, idxSrc)
// - G_AIE_MX_AUTOINC_INDEXED_STAGING_FIFO_POSTINC_LOAD (1D POP with idx++)
//     Defs: (idxDst, ptrDst, fifoDst, posDst)
//     Uses: (intrin, ptrSrc, fifoSrc, posSrc, modifier, idxSrc)
// - G_AIE_MX_INDEXED_STAGING_FIFO_POSTINC_2D_LOAD (2D POP)
//     Defs: (ptrDst, fifoDst, posDst, count1Dst)
//     Uses: (intrin, ptrSrc, fifoSrc, posSrc, offset, size1, count1, incr1,
//            idxSrc)
// - G_AIE_MX_AUTOINC_INDEXED_STAGING_FIFO_POSTINC_2D_LOAD (2D POP with idx++)
//     Defs: (idxDst, ptrDst, fifoDst, posDst, count1Dst)
//     Uses: as above
// - G_AIE_MX_INDEXED_STAGING_FIFO_POSTINC_3D_LOAD (3D POP)
//     Defs: (ptrDst, fifoDst, posDst, count1Dst, count2Dst)
//     Uses: (intrin, ptrSrc, fifoSrc, posSrc, offset, size1, count1, incr1,
//            size2, count2, incr2, idxSrc)
// - G_AIE_MX_AUTOINC_INDEXED_STAGING_FIFO_POSTINC_3D_LOAD (3D POP with idx++)
//     Defs: (idxDst, ptrDst, fifoDst, posDst, count1Dst, count2Dst)
//     Uses: as above
// - G_AIE_MX_INDEXED_STAGING_FIFO_SS_LOAD (stream POP)
//     Defs: (fifoDst, posDst, srWdDst)
//     Uses: (intrin, streamSrc, fifoSrc, posSrc, idxSrc)
// - G_AIE_MX_AUTOINC_INDEXED_STAGING_FIFO_SS_LOAD (stream POP with idx++)
//     Defs: (idxDst, fifoDst, posDst, srWdDst)
//     Uses: (intrin, streamSrc, fifoSrc, posSrc, idxSrc)
let OutOperandList = (outs), InOperandList = (ins unknown:$intrin, variable_ops), hasSideEffects = 1, mayLoad = 1 in {
  def G_AIE_MX_INDEXED_STAGING_FIFO_LOAD : AIEGenericInstruction;
  def G_AIE_MX_AUTOINC_INDEXED_STAGING_FIFO_LOAD : AIEGenericInstruction;
  def G_AIE_MX_INDEXED_STAGING_FIFO_POSTINC_LOAD : AIEGenericInstruction;
  def G_AIE_MX_AUTOINC_INDEXED_STAGING_FIFO_POSTINC_LOAD : AIEGenericInstruction;
  def G_AIE_MX_INDEXED_STAGING_FIFO_POSTINC_2D_LOAD : AIEGenericInstruction;
  def G_AIE_MX_AUTOINC_INDEXED_STAGING_FIFO_POSTINC_2D_LOAD : AIEGenericInstruction;
  def G_AIE_MX_INDEXED_STAGING_FIFO_POSTINC_3D_LOAD : AIEGenericInstruction;
  def G_AIE_MX_AUTOINC_INDEXED_STAGING_FIFO_POSTINC_3D_LOAD : AIEGenericInstruction;
}

// The stream pops also have a store flag, matching the selected VLDA/VLDB_POP
// ss instructions: their memory operand is on the Stream pseudo source value,
// which is both read and written.
let OutOperandList = (outs), InOperandList = (ins unknown:$intrin, variable_ops), hasSideEffects = 1, mayLoad = 1, mayStore = 1 in {
  def G_AIE_MX_INDEXED_STAGING_FIFO_SS_LOAD : AIEGenericInstruction;
  def G_AIE_MX_AUTOINC_INDEXED_STAGING_FIFO_SS_LOAD : AIEGenericInstruction;
}

// AIE Generic vector extractelement. Zero-extend the element
// after extracting the element from a vector. This gMIR is added
// to avoid zero extending smaller size elements (S8, S16) to S32
def G_AIE_ZEXT_EXTRACT_VECTOR_ELT : AIEGenericInstruction {
  let OutOperandList = (outs type0:$dst);
  let InOperandList = (ins type1:$src, type2:$idx);
  let hasSideEffects = false;
}
// AIE Generic vector extractelement. Sign-extend the element
// after extracting the element from a vector. This gMIR is added
// to avoid sign extending smaller size elements (S8, S16) to S32
def G_AIE_SEXT_EXTRACT_VECTOR_ELT : AIEGenericInstruction {
  let OutOperandList = (outs type0:$dst);
  let InOperandList = (ins type1:$src, type2:$idx);
  let hasSideEffects = false;
}

// AIE generic insert vector element. This is used to legalize
// S32 (large) type values being inserted to a vector with
// S8 or S16 (small) element type. This is OK because internally
// we select it to a VINSERT that will truncate the bits to the
// required element type.
def G_AIE_INSERT_VECTOR_ELT : AIEGenericInstruction {
  let OutOperandList = (outs type0:$dst);
  let InOperandList = (ins type0:$src, type1:$elt, type2:$idx);
  let hasSideEffects = false;
}

def G_AIE_ADD_VECTOR_ELT_HI : AIEGenericInstruction {
  let OutOperandList = (outs type0:$dst);
  let InOperandList = (ins type0:$src, type1:$elt);
  let hasSideEffects = false;
}

def G_AIE_BROADCAST_VECTOR : AIEGenericInstruction {
  let OutOperandList = (outs type0:$dst);
  let InOperandList = (ins type1:$src);
  let hasSideEffects = false;
}

// Create a larger vector by padding undefined values in the high bits
def G_AIE_PAD_VECTOR_UNDEF : AIEGenericInstruction {
  let OutOperandList = (outs type0:$dst);
  let InOperandList = (ins type1:$src);
  let hasSideEffects = false;
}

// Extract a smaller vector by ignoring the high bits
def G_AIE_UNPAD_VECTOR : AIEGenericInstruction {
  let OutOperandList = (outs type0:$dst);
  let InOperandList = (ins type1:$src);
  let hasSideEffects = false;
}

// Select between the words of two vectors. The selection is performed between 
// each word in the position corresponding to the bit position in 
// the sel parameter.
def G_AIE_VSEL : AIEGenericInstruction {
  let OutOperandList = (outs type0:$dst);
  let InOperandList = (ins type0:$src1, type0:$src2, type1:$sel);
  let hasSideEffects = false;
}

// Combined VSEL + max/min.
class G_AIE_VSelMinMaxReduce : AIEGenericInstruction {
  let OutOperandList = (outs type0:$vecDst, type1:$scalarDst);
  let InOperandList = (ins type0:$src0, type0:$src1, type1:$scalarIn, type1:$sel);
  let hasSideEffects = false;
}
def G_AIE_VSELMAXR : G_AIE_VSelMinMaxReduce;
def G_AIE_VSELMAXR_f : G_AIE_VSelMinMaxReduce;
def G_AIE_VSELMINR : G_AIE_VSelMinMaxReduce;
def G_AIE_VSELMINR_f : G_AIE_VSelMinMaxReduce;

// Concatenate the src1 and src2 vectors, shift right
// and extract the resulting lower 512-bit vector
def G_AIE_VSHIFT_RIGHT : AIEGenericInstruction {
  let OutOperandList = (outs type0:$dst);
  let InOperandList = (ins type0:$src1, type0:$src2, type1:$shift_amt);
  let hasSideEffects = false;
}

// Extract 32-bit or 64-bit subvector. The native source type1 is 512 bits. 
def G_AIE_EXTRACT_SUBVECTOR : AIEGenericInstruction {
  let OutOperandList = (outs type0:$dst);
  let InOperandList = (ins type1:$src, type2:$idx);
  let hasSideEffects = false;
}

// Corresponds to AIE shuffle vector. 
def G_AIE_SHUFFLE_VECTOR : AIEGenericInstruction {
  let OutOperandList = (outs type0:$dst);
  let InOperandList = (ins type0:$src0, type0:$src1, type1:$mode);
  let hasSideEffects = false;
}

// AIE vector with integer element type comparison.
def G_AIE_VECTOR_ICMP : AIEGenericInstruction {
  let OutOperandList = (outs type0:$dst);
  let InOperandList = (ins unknown:$tst, type1:$src1, type1:$src2);
  let hasSideEffects = false;
}

// Matrix insert and extract instructions with index mode.
def G_AIE_INSERT_MATRIX_INDEXED : AIEGenericInstruction {
  let OutOperandList = (outs type0:$MatDst);
  let InOperandList = (ins type0:$MatSrc, type2:$InsertVal, type1:$IdxSrc);
  let hasSideEffects = false;
}

def G_AIE_EXTRACT_MATRIX_INDEXED : AIEGenericInstruction {
  let OutOperandList = (outs type0:$ExtractVal);
  let InOperandList = (ins type2:$MatSrc, type1:$IdxSrc);
  let hasSideEffects = false;
}

// Staging insert instructions with index mode.
// These write a vector value into the staging register (za) at a given index.
// The intrinsic ID is stored as the first operand to distinguish formats
// (bf16/int/fp8). Mode is only present for formats that need crIntMMode.
//
// Operand contracts:
// - G_AIE_INSERT_STAGING_INDEXED
//     Defs: ()
//     Uses: (intrin, val, idxSrc [, mode])
// - G_AIE_INSERT_STAGING_AUTOINC
//     Defs: (idxDst)
//     Uses: (intrin, val, idxSrc [, mode])
let OutOperandList = (outs), InOperandList = (ins unknown:$intrin, variable_ops), hasSideEffects = 1 in {
  def G_AIE_INSERT_STAGING_INDEXED : AIEGenericInstruction;
  def G_AIE_INSERT_STAGING_AUTOINC : AIEGenericInstruction;
}

// Stream staging loads - a stream read written directly into the staging
// register (za) at a given index, i.e. get_ss fused with insert_staging. The
// intrinsic ID is the staging insert intrinsic, which specifies the staging
// format (bf16/int/fp8). Mode is only present for formats that need crIntMMode.
// A stream read pops the stream FIFO, hence mayLoad and mayStore.
//
// Operand contracts:
// - G_AIE_INDEXED_STAGING_SS_LOAD
//     Defs: ()
//     Uses: (intrin, streamSrc, idxSrc [, mode])
// - G_AIE_AUTOINC_INDEXED_STAGING_SS_LOAD
//     Defs: (idxDst)
//     Uses: (intrin, streamSrc, idxSrc [, mode])
let OutOperandList = (outs), InOperandList = (ins unknown:$intrin, variable_ops), hasSideEffects = 1, mayLoad = 1, mayStore = 1 in {
  def G_AIE_INDEXED_STAGING_SS_LOAD : AIEGenericInstruction;
  def G_AIE_AUTOINC_INDEXED_STAGING_SS_LOAD : AIEGenericInstruction;
}

// Post-increment matrix insert and extract instructions with index update.
def G_AIE_INSERT_MATRIX_AUTOINC : AIEGenericInstruction {
  let OutOperandList = (outs type0:$MatDst, type1:$IdxDst);
  let InOperandList = (ins type0:$MatSrc, type2:$InsertVal, type1:$IdxSrc);
  let hasSideEffects = false;
}

def G_AIE_EXTRACT_MATRIX_AUTOINC : AIEGenericInstruction {
  let OutOperandList = (outs type0:$ExtractVal, type1:$IdxDst);
  let InOperandList = (ins type2:$MatSrc, type1:$IdxSrc);
  let hasSideEffects = false;
}

// Intrinsic without side effects.
let OutOperandList = (outs), InOperandList = (ins unknown:$intrin, variable_ops), hasSideEffects = 0  in {
  def G_AIE_INTRINSIC_SRC_INDEXED : AIEGenericInstruction;
  def G_AIE_INTRINSIC_DST_INDEXED : AIEGenericInstruction;
  def G_AIE_INTRINSIC_DST_SRC_INDEXED : AIEGenericInstruction;
  def G_AIE_INTRINSIC_SRC_AUTOINC : AIEGenericInstruction;
  def G_AIE_INTRINSIC_DST_AUTOINC : AIEGenericInstruction;
  def G_AIE_INTRINSIC_DST_INDEXED_SRC_AUTOINC : AIEGenericInstruction;
  def G_AIE_INTRINSIC_DST_AUTOINC_SRC_INDEXED : AIEGenericInstruction;
  def G_AIE_INTRINSIC_DST_SRC_AUTOINC : AIEGenericInstruction;
}

// Intrinsic with side effects.
let OutOperandList = (outs), InOperandList = (ins unknown:$intrin, variable_ops), hasSideEffects = 1, mayLoad = 1, mayStore = 1 in {
  def G_AIE_INTRINSIC_W_SIDE_EFFECTS_SRC_INDEXED : AIEGenericInstruction;
  def G_AIE_INTRINSIC_W_SIDE_EFFECTS_DST_INDEXED : AIEGenericInstruction;
  def G_AIE_INTRINSIC_W_SIDE_EFFECTS_DST_SRC_INDEXED : AIEGenericInstruction;
  def G_AIE_INTRINSIC_W_SIDE_EFFECTS_SRC_AUTOINC : AIEGenericInstruction;
  def G_AIE_INTRINSIC_W_SIDE_EFFECTS_DST_AUTOINC : AIEGenericInstruction;
  def G_AIE_INTRINSIC_W_SIDE_EFFECTS_DST_SRC_AUTOINC : AIEGenericInstruction;
  def G_AIE_INTRINSIC_W_SIDE_EFFECTS_DST_INDEXED_SRC_AUTOINC : AIEGenericInstruction;
  def G_AIE_INTRINSIC_W_SIDE_EFFECTS_DST_AUTOINC_SRC_INDEXED : AIEGenericInstruction;
}
// Index register add: dst = src + imm. The unsigned immediate is in [0, 31]
// and the result wraps modulo 32, like the index registers.
// This is the only arithmetic that can be selected on the index bank, as a
// separate opcode so that G_ADD s5 does not need a context dependent
// legality rule.
def G_AIE_ADD_IDX : AIEGenericInstruction {
  let OutOperandList = (outs type0:$dst);
  let InOperandList = (ins type0:$src, untyped_imm_0:$imm);
  let hasSideEffects = false;
}

def G_AIE_EXTRACT_CC_ARG : AIEGenericInstruction {
  let OutOperandList = (outs type0:$dst);
  let InOperandList = (ins type0:$src, untyped_imm_0:$idx);
  let hasSideEffects = false;
}
