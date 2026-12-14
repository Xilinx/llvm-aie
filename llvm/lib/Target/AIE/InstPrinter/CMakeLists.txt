#
# This file is licensed under the Apache License v2.0 with LLVM Exceptions.
# See https://llvm.org/LICENSE.txt for license information.
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
#
# (c) Copyright 2023-2025 Advanced Micro Devices, Inc. or its affiliates
add_llvm_component_library(LLVMAIEAsmPrinter
  AIECommonInstPrinter.cpp
  AIEInstPrinter.cpp
  AIE2InstPrinter.cpp
  AIE2PInstPrinter.cpp
  AIE2PSInstPrinter.cpp
  AIE4InstPrinter.cpp

  LINK_COMPONENTS
  MC
  AIEUtils
  Support

  ADD_TO_COMPONENT
  AIE
  )
