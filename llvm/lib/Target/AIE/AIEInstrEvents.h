//===- AIEInstrEvents.h - Dependence events of an instruction ---*- C++ -*-===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//
//
// The events of an instruction that dependence edges are derived from. They
// are computed once per instruction, so that the edges between two
// instructions can be derived from their events without querying the
// instructions again.
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIB_TARGET_AIE_AIEINSTREVENTS_H
#define LLVM_LIB_TARGET_AIE_AIEINSTREVENTS_H

#include "llvm/ADT/ArrayRef.h"
#include "llvm/ADT/SmallVector.h"
#include "llvm/CodeGen/Register.h"
#include <variant>

namespace llvm {

class MachineInstr;

namespace AIE {

/// One register read or write, taken from a single register operand.
class RegEvent {
public:
  Register Reg;
  unsigned OpIdx = 0;
  bool IsDef = false;
  bool IsDead = false;
  bool ReadsReg = false;
  /// The operand index lies within the operands that the MCInstrDesc
  /// describes, so the itineraries may hold a cycle for it.
  bool IsStatic = false;
  /// A physical register operand that was added dynamically and has no
  /// latency of its own.
  bool IsImplicitPseudo = false;

  RegEvent(Register Reg, unsigned OpIdx, bool IsDef, bool IsDead, bool ReadsReg,
           bool IsStatic, bool IsImplicitPseudo)
      : Reg(Reg), OpIdx(OpIdx), IsDef(IsDef), IsDead(IsDead),
        ReadsReg(ReadsReg), IsStatic(IsStatic),
        IsImplicitPseudo(IsImplicitPseudo) {}
};

/// A dependence-relevant event of an instruction. Event kinds are added as
/// alternatives.
using Event = std::variant<RegEvent>;

/// The events of one instruction that dependence edges are derived from,
/// computed once and held by the caller.
class InstrEvents {
  const MachineInstr *MI = nullptr;
  /// Schedule class resolved from the register classes of the operands.
  unsigned SchedClass = 0;
  /// Grouped by kind. Register events are in operand order.
  SmallVector<Event, 4> Events;

public:
  InstrEvents(const MachineInstr &MI, unsigned SchedClass,
              SmallVector<Event, 4> Events)
      : MI(&MI), SchedClass(SchedClass), Events(std::move(Events)) {}

  const MachineInstr &getInstr() const { return *MI; }
  unsigned getSchedClass() const { return SchedClass; }
  ArrayRef<Event> getEvents() const { return Events; }

  /// The register event of operand \p OpIdx, which must be a register
  /// operand with a valid register.
  const RegEvent &getRegEvent(unsigned OpIdx) const;
};

} // namespace AIE
} // namespace llvm

#endif // LLVM_LIB_TARGET_AIE_AIEINSTREVENTS_H
