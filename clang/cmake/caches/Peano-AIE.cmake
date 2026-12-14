#
# This file is licensed under the Apache License v2.0 with LLVM Exceptions.
# See https://llvm.org/LICENSE.txt for license information.
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
#
# (c) Copyright 2023-2026 Advanced Micro Devices, Inc. or its affiliates

# This file sets up a CMakeCache for the Peano AIE toolchain build.

set(CMAKE_BUILD_TYPE Release CACHE STRING "")
set(LLVM_ENABLE_ASSERTIONS ON CACHE BOOL "")
set(LLVM_ENABLE_TERMINFO OFF CACHE BOOL "")
set(BUILD_SHARED_LIBS OFF BOOL)

set(LLVM_TARGETS_TO_BUILD
      host
    CACHE STRING "")

set(LLVM_EXPERIMENTAL_TARGETS_TO_BUILD
      AIE
    CACHE STRING "")

# Enable the LLVM projects and runtimes.
set(LLVM_ENABLE_PROJECTS
      clang
      clang-tools-extra
      lld
    CACHE STRING "")

include(${CMAKE_CURRENT_LIST_DIR}/Peano-AIE-runtime-libraries.cmake)

set(LLVM_CCACHE_BUILD ON BOOL)
# Configure the tools and libraries to be installed
set(LLVM_INSTALL_TOOLCHAIN_ONLY ON CACHE BOOL "")
set(LLVM_TOOLCHAIN_TOOLS
  llc
  llvm-ar
  llvm-cxxfilt
  llvm-dwarfdump
  llvm-nm
  llvm-objdump
  llvm-readelf
  llvm-readobj
  llvm-size
  llvm-symbolizer
  opt
  CACHE STRING "")

set(_llvm_distribution_components
  clang
  lld
  core-resource-headers
  aiev2-resource-headers
  aie2p-resource-headers
  aie2ps-resource-headers
  aie4-resource-headers
  x86-resource-headers
  builtins-aie2-none-unknown-elf
  runtimes-aie2-none-unknown-elf
  builtins-aie2p-none-unknown-elf
  runtimes-aie2p-none-unknown-elf
  builtins-aie2ps-none-unknown-elf
  runtimes-aie2ps-none-unknown-elf
  builtins-aie4-none-unknown-elf
  runtimes-aie4-none-unknown-elf
  ${LLVM_TOOLCHAIN_TOOLS})

option(LLVM_BUILD_LLVM_DYLIB "" OFF)
if(LLVM_BUILD_LLVM_DYLIB)
  list(APPEND _llvm_distribution_components LLVM clang-cpp)
endif()

# Switch it on if you have Z3 installed and want to use the solver mode 
# of the postpipeliner
# option(LLVM_ENABLE_Z3_SOLVER "" ON)

# there's some bug here where if you list(APPEND ...) to a CACHE variable
# it doesn't work (neither libLLVM nor clang-cpp were being successfully installed)
set(LLVM_DISTRIBUTION_COMPONENTS ${_llvm_distribution_components} CACHE STRING "")

message(STATUS "LLVM_DISTRIBUTION_COMPONENTS: ${LLVM_DISTRIBUTION_COMPONENTS}")
