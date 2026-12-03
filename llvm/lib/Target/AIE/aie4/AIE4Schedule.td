//=- AIE4Schedule.td - AIE4 Scheduling Definitions -----------*- tablegen -*-=//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2025-2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//

include "AIEBaseSchedule.td"
include "aie4/AIE4GenSchedule.td"

def AIE4SchedModel : AIEBaseSchedModel<AIE4Itineraries>;
