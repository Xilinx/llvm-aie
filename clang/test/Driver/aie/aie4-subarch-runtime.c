//===- aie4-subarch-runtime.c ------------------------------------*- C++ -*-===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//

// Use same runtimes for aie4/4a.

//===----------------------------------------------------------------------===//
// C++ system includes (libc++ + externc) are taken from the aie4 directory.
//===----------------------------------------------------------------------===//
// RUN: %clangxx %s -### --target=aie4a-none-unknown-elf -ccc-install-dir %S/../Inputs/basic_aie_tree/bin \
// RUN:   -resource-dir %S/../Inputs/basic_aie_tree 2>&1 \
// RUN:   | FileCheck -check-prefix=CXX-INCLUDES %s
// RUN: %clangxx %s -### --target=aie4b-none-unknown-elf -ccc-install-dir %S/../Inputs/basic_aie_tree/bin \
// RUN:   -resource-dir %S/../Inputs/basic_aie_tree 2>&1 \
// RUN:   | FileCheck -check-prefix=CXX-INCLUDES %s
// CXX-INCLUDES: "-internal-isystem" "{{.*}}include{{/|\\\\}}aie4-none-unknown-elf{{/|\\\\}}c++{{/|\\\\}}v1"
// CXX-INCLUDES: "-internal-isystem" "{{.*}}include{{/|\\\\}}c++{{/|\\\\}}v1"
// CXX-INCLUDES: "-internal-externc-isystem" "{{.*}}include{{/|\\\\}}aie4-none-unknown-elf"
// CXX-INCLUDES-NOT: aie4a-none-unknown-elf
// CXX-INCLUDES-NOT: aie4b-none-unknown-elf

//===----------------------------------------------------------------------===//
// C system include is taken from the aie4 directory.
//===----------------------------------------------------------------------===//
// RUN: %clang %s -### --target=aie4a-none-unknown-elf -ccc-install-dir %S/../Inputs/basic_aie_tree/bin \
// RUN:   -resource-dir %S/../Inputs/basic_aie_tree 2>&1 \
// RUN:   | FileCheck -check-prefix=C-INCLUDES %s
// RUN: %clang %s -### --target=aie4b-none-unknown-elf -ccc-install-dir %S/../Inputs/basic_aie_tree/bin \
// RUN:   -resource-dir %S/../Inputs/basic_aie_tree 2>&1 \
// RUN:   | FileCheck -check-prefix=C-INCLUDES %s
// C-INCLUDES: "-internal-externc-isystem" "{{.*}}include{{/|\\\\}}aie4-none-unknown-elf"
// C-INCLUDES-NOT: aie4a-none-unknown-elf
// C-INCLUDES-NOT: aie4b-none-unknown-elf

//===----------------------------------------------------------------------===//
// Runtime libraries (search path, builtins, crt objects) come from aie4.
//===----------------------------------------------------------------------===//
// RUN: %clang %s -### --target=aie4a-none-unknown-elf -ccc-install-dir %S/../Inputs/basic_aie_tree/bin \
// RUN:   -resource-dir %S/../Inputs/basic_aie_tree 2>&1 \
// RUN:   | FileCheck -check-prefix=LIBS %s
// RUN: %clang %s -### --target=aie4b-none-unknown-elf -ccc-install-dir %S/../Inputs/basic_aie_tree/bin \
// RUN:   -resource-dir %S/../Inputs/basic_aie_tree 2>&1 \
// RUN:   | FileCheck -check-prefix=LIBS %s
// LIBS: "{{[^"]*}}ld.lld{{[^"]*}}"
// LIBS-SAME: "-L{{[^"]*}}lib{{.*}}aie4-none-unknown-elf"
// LIBS-SAME: "{{[^"]*}}lib{{/|\\\\}}aie4-none-unknown-elf{{/|\\\\}}libclang_rt.builtins.a"
// LIBS-SAME: "-lc"
// LIBS-SAME: "-lm"
// LIBS-SAME: "{{.*}}lib{{.*}}aie4-none-unknown-elf{{.*}}crt0.o"
// LIBS-SAME: "{{.*}}lib{{.*}}aie4-none-unknown-elf{{.*}}crt1.o"

//===----------------------------------------------------------------------===//
// A plain "aie4" target is unaffected and still resolves to aie4 directly.
//===----------------------------------------------------------------------===//
// RUN: %clangxx %s -### --target=aie4-none-unknown-elf -ccc-install-dir %S/../Inputs/basic_aie_tree/bin \
// RUN:   -resource-dir %S/../Inputs/basic_aie_tree 2>&1 \
// RUN:   | FileCheck -check-prefix=CXX-INCLUDES %s
