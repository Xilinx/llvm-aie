#
# This file is licensed under the Apache License v2.0 with LLVM Exceptions.
# See https://llvm.org/LICENSE.txt for license information.
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
#
# (c) Copyright 2023-2026 Advanced Micro Devices, Inc. or its affiliates
add_llvm_component_library(LLVMAIEDisassembler
  AIEDisassembler.cpp
  AIE2Disassembler.cpp
  AIE2PDisassembler.cpp
  AIE2PSDisassembler.cpp
  AIE4Disassembler.cpp
  InitializeDisassemblers.cpp

  LINK_COMPONENTS
  MCDisassembler
  AIECodeGen
  AIEInfo
  MC
  Support

  ADD_TO_COMPONENT
  AIE
  )
