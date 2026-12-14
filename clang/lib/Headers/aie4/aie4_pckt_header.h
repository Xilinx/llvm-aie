//===- aie4_pckt_header.h ---------------------------------------*- C++ -*-===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2025 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//

#ifndef __AIE4_PCKT_HEADER_H__
#define __AIE4_PCKT_HEADER_H__

// FIXME: Re-enable once the ADF header `adf/stream/aie4/accessors.h`
// properly checks for `pcktType` constantness.
#define CONST(c)                                                               \
  /* __attribute__((__diagnose_if__(!__builtin_constant_p(c),                  \
                                    #c " must be constant", "error"))) */

INTRINSIC(void)
put_ms_packet_header(int tlast, unsigned dstID, unsigned pcktType)
    CONST(pcktType) {
  __builtin_aie4_packet_header(tlast, dstID, pcktType);
}

INTRINSIC(void)
put_ms_packet_header(unsigned dstID, unsigned pcktType) CONST(pcktType) {
  __builtin_aie4_packet_header(0, dstID, pcktType);
}

INTRINSIC(void)
put_ms_ctrl_packet_header(int tlast, unsigned Addr, unsigned n_words,
                          unsigned op_type, unsigned rspID) CONST(n_words)
    CONST(op_type) {
  __builtin_aie4_ctrl_packet_header(tlast, Addr, n_words, op_type, rspID);
}

INTRINSIC(void)
put_ms_ctrl_packet_header(unsigned Addr, unsigned n_words, unsigned op_type,
                          unsigned rspID) CONST(n_words) CONST(op_type) {
  __builtin_aie4_ctrl_packet_header(0, Addr, n_words, op_type, rspID);
}

[[deprecated("Function 'unsigned int packet_header (unsigned, unsigned)' is "
             "deprecated. Please use one variant of 'put_ms_packet_header' "
             "instead.")]] INTRINSIC(unsigned int)
    packet_header(unsigned dstID, unsigned pcktType) CONST(pcktType) {
  return __builtin_aie4_packet_header(0, dstID, pcktType);
}

[[deprecated("Function 'ctrl_packet_header (unsigned, unsigned, unsigned, "
             "unsigned)' is deprecated. Please use one variant of "
             "'put_ms_ctrl_packet_header' instead.")]] INTRINSIC(unsigned int)
    ctrl_packet_header(unsigned Addr, unsigned n_words, unsigned op_type,
                       unsigned rspID) CONST(n_words) CONST(op_type) {
  return __builtin_aie4_ctrl_packet_header(0, Addr, n_words, op_type, rspID);
}

#endif // __AIE4_PCKT_HEADER_H__
