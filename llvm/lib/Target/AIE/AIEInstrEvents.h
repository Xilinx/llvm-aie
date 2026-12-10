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
#include "llvm/CodeGen/ScheduleDAGInstrs.h"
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

/// A store, or a load from memory that is not invariant. Accesses are ordered
/// when at least one of them is a store and they may touch a common
/// underlying object.
class MemEvent {
public:
  bool IsStore = false;
  /// The underlying objects of the access are known, see
  /// InstrEvents::getUnderlyingObjects(). Otherwise, the access may touch any
  /// object.
  bool ObjectsKnown = false;

  MemEvent(bool IsStore, bool ObjectsKnown)
      : IsStore(IsStore), ObjectsKnown(ObjectsKnown) {}
};

/// A global memory object: an instruction that is ordered with all memory
/// accesses and other global memory objects.
class BarrierEvent {};

/// A dependence-relevant event of an instruction. Event kinds are added as
/// alternatives.
using Event = std::variant<RegEvent, MemEvent, BarrierEvent>;

/// The events of one instruction that dependence edges are derived from,
/// computed once and held by the caller. Events that are bound to the SUnit of
/// the instruction summarize that node, and edges can be added from them
/// directly. The binding is a pointer into the SUnits of a DAG, so it is only
/// valid while that DAG gets no new nodes. Unbound events serve latency
/// queries.
class InstrEvents {
  const MachineInstr *MI = nullptr;
  /// The node of the instruction, null if unbound.
  SUnit *SU = nullptr;
  /// Schedule class resolved from the register classes of the operands.
  unsigned SchedClass = 0;
  /// Grouped by kind. Register events are in operand order.
  SmallVector<Event, 4> Events;
  /// The underlying objects of the memory event, if any.
  UnderlyingObjectsVector Objects;

public:
  InstrEvents(const MachineInstr &MI, SUnit *SU, unsigned SchedClass,
              SmallVector<Event, 4> Events, UnderlyingObjectsVector Objects)
      : MI(&MI), SU(SU), SchedClass(SchedClass), Events(std::move(Events)),
        Objects(std::move(Objects)) {}

  const MachineInstr &getInstr() const { return *MI; }
  SUnit *getNode() const { return SU; }
  unsigned getSchedClass() const { return SchedClass; }
  ArrayRef<Event> getEvents() const { return Events; }
  ArrayRef<UnderlyingObject> getUnderlyingObjects() const { return Objects; }

  /// The register event of operand \p OpIdx, which must be a register
  /// operand with a valid register.
  const RegEvent &getRegEvent(unsigned OpIdx) const;

  /// The memory event of the instruction, null if it has none. An
  /// instruction has at most one.
  const MemEvent *getMemEvent() const;
};

} // namespace AIE
} // namespace llvm

#endif // LLVM_LIB_TARGET_AIE_AIEINSTREVENTS_H
