//===- AIE4SlotsInclude.td ---------------------------------*- tablegen -*-===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2025 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//

let Namespace = "AIE4" in
{
    // Cooked up Slot for 16-bit InstrFormat.
    // In AIE4 this has a single instruction nop. We keep the size small, so
    // that we can reuse it as artificial nop slot in other formats. This is
    // a trick used to disambiguate equivalent formats with different size. 
    // As prime example, a complete VLIW instruction fits in 160 bits and in 256
    // bits. Where we want to use the bigger one for alignmment purposes we tell
    // the encoder which one to use by adding a nop instruction in the bundle.
    // The encoder will find the smallest format covering these two slots, and
    // end up at the 256-bit one. 
    def nop_slot     : InstSlot<"Nop", 1> {
        let FieldToFind = "nop";
        let Artificial = true;
    }
}
