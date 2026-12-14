<!--
This file is licensed under the Apache License v2.0 with LLVM Exceptions.
See https://llvm.org/LICENSE.txt for license information.
SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

(c) Copyright 2026 Advanced Micro Devices, Inc. or its affiliates
-->

# Pointer Mask Absorption

## Overview

AIE memory accesses ignore the low address bits below their access granule.
A vector load of 32 bytes, for example, reads the same data through `P` and
through `P & ~15`. Frontends and legalization nevertheless emit a pointer mask
`Q = G_PTRMASK P, ~(M - 1)` (or its legalized form
`G_INTTOPTR (G_AND (G_PTRTOINT P), C)`) in front of such accesses.

Keeping the mask in the address chain has a cost:

* the mask is an extra instruction in every iteration of a loop,
* it hides the pointer chain from the offset and post-increment combines,
* post-increment results are tied to their incoming pointer, so any use of the
  incoming pointer that lingers after the increment requires an extra move.

Masks are therefore absorbed early, in the post-legalizer generic combiner of
every target (AIE2, AIE2P, AIE2PS and AIE4), which runs before
`AIEClusterBaseAddress`. The clustering and the normal `PTR_ADD` +
`LOAD`/`STORE` combines then see an unmasked pointer chain. The same rules are
also part of the post-legalizer custom combiner, for masks that only appear
later. Masks that survive to instruction selection are still absorbed there,
per access.

## Pipeline

1. **Legalization** turns `G_PTRMASK` into an integer idiom
   (see "Legalization of `G_PTRMASK`").
2. **Post-legalizer generic combiner** (all targets) runs
   `combine_ptrmask_absorption`: reroot, absorb, and `PTR_ADD`-of-absorbed-mask.
3. **Post-legalizer custom combiner** runs the same group. Its post-increment
   combine (`PostIncCombiner`) also looks through a mask that its access
   ignores.
4. **`AIEClusterBaseAddress`** sees the unmasked chains.
5. **Instruction selection** replaces a remaining mask in front of a selected
   load or store by the unmasked pointer (`getAccessPointer`), under
   `-aie-isel-absorb-addr-truncating-mask` (default on).

## Legalization of `G_PTRMASK`

Pointers live in 20-bit registers (AIE2, AIE2P, AIE2PS, AIE4), but the only
legal bitwise operation is 32 bits wide. `G_PTRMASK` is therefore marked
`custom` in the legalizer of every target, and
`AIELegalizerHelper::legalizeG_PTRMASK` expands it to

```
%i:_(s20) = G_PTRTOINT %p
%m:_(s20) = G_AND %i, %mask
%q:_(p0)  = G_INTTOPTR %m
```

and lets the legalizer widen the `G_AND`. After legalization, a mask can thus
appear as `G_PTRMASK` (frontend-independent MIR) or as this idiom, possibly with
copies, extensions and truncations between the steps. All matchers below accept
both forms. Test: `llvm/test/CodeGen/AIE/GlobalISel/legalize-ptrmask.ll`.

## Access granule

Whether an access ignores the low address bits is a property of the selected
instruction, given by the virtual
`AIEBaseInstrInfo::getSelectedMemAccessAddrTruncation(Opcode, NumAccessBytes)`.
It returns the alignment `A` such that the access ignores the low `log2(A)`
address bits, or `std::nullopt` if it ignores none.

The default implementation models the natural width of the memory interface:

* an access of a power-of-two number of bytes, at least 16, ignores the bits
  below its own width. Smaller or non-power-of-two accesses (e.g. scalar loads)
  ignore nothing.
* a *generic* access (`isGenericMemOpcode`) wider than
  `getMaxLoadStoreSizeBytes()` is selected as several accesses of that size.
  Its granule is clamped to that size.

`getMaxLoadStoreSize()` (in bits) is defined by each target: 256 on AIE2, 512 on
AIE2P and AIE2PS, 1024 on AIE4. `AIEBaseInstrInfo::getMaxLoadStoreSizeBytes()`
converts it to bytes. `addSplitMemOperands` asserts that no piece of a split
access exceeds `getMaxLoadStoreSize()`.

## Rule

A mask `Q = PTRMASK(P, M)` is absorbed (all uses of `Q` are replaced by `P`
and the mask is erased) only if **every transitive user of `Q` ignores the low
`log2(M)` bits**.

Replacing `Q` by `P` does not extend any live range: `P` takes the place of
`Q`, and no stray use of the incoming pointer is introduced. A tied
post-increment result therefore never needs an additional copy.

## Users that ignore the low bits

`allUsersIgnoreLowBits` walks the users of the root register with a worklist
and a visited set. Per user:

| User                                        | Behaviour                      |
|---------------------------------------------|--------------------------------|
| `G_LOAD`, `G_SEXTLOAD`, `G_ZEXTLOAD`        | Leaf. Pointer operand only,    |
| `G_STORE`                                   | access granule >= `M`.         |
| Plain `G_AIE_OFFSET_*` access               | Leaf. Constant offset multiple |
|                                             | of `M`, granule >= `M`.        |
| Plain `G_AIE_POSTINC_*` access              | As above; the incremented      |
|                                             | pointer is followed further.   |
| AIE4 indexed and staging loads/stores       | As above, through              |
| (`G_AIE_[AUTOINC_]INDEXED_*`)               | `getIndexedMemAddrOperands`.   |
|                                             | The pointer must be used once. |
| `G_PHI`, `COPY` (virtual), `G_PTRTOINT`,    | Follow the result.             |
| `G_INTTOPTR`, `G_ANYEXT`, `G_TRUNC`         |                                |
| `G_PTR_ADD` with base = value, constant     | Follow the result.             |
| offset multiple of `M`                      |                                |
| `G_SELECT` (value operands only)            | Follow the result.             |
| `G_PTRMASK` / `G_AND` clearing the low bits | Ends the dependency.           |
| Anything else (including copies to physical | Not absorbable.                |
| registers, pointer used as store data)      |                                |

The post-increment opcodes are identified through
`AIEBaseInstrInfo::isGenericPostIncMemOpcode`, implemented by each target.
The indexed opcodes are described by
`AIEBaseInstrInfo::getIndexedMemAddrOperands`, which returns the operand
indices of the pointer, the optional offset and the optional incremented
pointer (`IndexedMemAddrOperands`). Only AIE4 implements it. The access size of
the staging loads comes from their memory operand.

## Interfaces

* `matchMaskedPointer(MI | Register, MRI)` - recognize `Q = P & ~(M - 1)` as
  `G_PTRMASK` or as the legalized integer idiom, and return the base `P` and
  the alignment `M` (`MaskedPointer`).
* `matchAbsorbableMaskedPointer(PtrReg, MRI, TII, Opcode, NumAccessBytes)` -
  as above, and additionally require that an access by `Opcode` of
  `NumAccessBytes` bytes ignores the bits that the mask clears. Used for a
  single access, by the selector and the post-increment combine.
* `getMemAccessBytes(MI)` - the size of the single memory operand of `MI`.
* `allUsersIgnoreLowBits(Root, MaskAlign, MRI, TII)` - the shared predicate.
* `matchAbsorbPtrMask(MI, MRI, TII, MatchInfo)` - mask-rooted matcher, used by
  `combine_absorb_ptrmask`. It returns the unmasked base in `MatchInfo`.
* `matchPtrAddOfAbsorbedMask` - the `G_PTR_ADD`-rooted variant, which also uses
  the shared predicate. It rebuilds `G_PTR_ADD Base, C` without the mask. It
  does not reuse an existing dominating `G_PTR_ADD`, since that would give
  later accesses a different addressing form than the unmasked code has.
* `matchRerootAbsorbedPtrMask` - see "Reroot onto the pre-increment pointer".

## Implementation files

* `llvm/lib/Target/AIE/AIECombinerHelper.{h,cpp}` - mask recognition, walker
  and matchers.
* `llvm/lib/Target/AIE/AIECombine.td` - `combine_ptrmask_absorption`, a group
  of `combine_reroot_absorbed_ptrmask`, `combine_absorb_ptrmask` and
  `combine_ptradd_of_absorbed_mask`, in the post-legalizer generic combiners
  of AIE2, AIE2P, AIE2PS and AIE4, and in
  `aie_postlegalizer_custom_shared_combines`.
* `llvm/lib/Target/AIE/AIEBaseInstrInfo.{h,cpp}` and the per-target
  `*InstrInfo` files - `getSelectedMemAccessAddrTruncation`,
  `getMaxLoadStoreSize[Bytes]`, `isGenericPostIncMemOpcode` and
  `getIndexedMemAddrOperands` (AIE4 only).
* `llvm/lib/Target/AIE/AIELegalizerHelper.cpp` and the per-target
  `*LegalizerInfo.cpp` - `legalizeG_PTRMASK`.
* `llvm/lib/Target/AIE/AIEGlobalCombinerPtrMods.cpp` - post-increment combine
  through a mask.
* `llvm/lib/Target/AIE/AIEBaseInstructionSelector.{h,cpp}` and the per-target
  `*InstructionSelector.cpp` - selector-side absorption.
* `llvm/lib/Target/AIE/AIEClusterBaseAddress.cpp` - consumer of the unmasked
  chains.

## Reroot onto the pre-increment pointer

A frontend mask applied after a loop to the loop's incremented pointer
`P1 = P + C` blocks CodeGenPrepare from sinking `P + C` next to the access.
Plain absorption would then leave the exit block using `P1`, which keeps both
`P` and `P1` live out of the loop, instead of recomputing `P + C` from `P`.

`matchRerootAbsorbedPtrMask` handles this case. It fires when all users of the
mask ignore the low bits, the masked pointer is a `G_PTR_ADD P, C` computed in
another block, `C` is a multiple of `M`, and `P` is already used in the block
of the mask. The mask is then replaced by `G_PTR_ADD P, C` in that block. The
rule is tried before `combine_absorb_ptrmask` (see
`combine_ptrmask_absorption`). It replaces the behaviour of the removed glue
combine for this pattern.

## Removal of the glue combine

The former pre-legalizer combine `combine_ptrmask_of_ptradd`, which rewrote
`PTRMASK(PTR_ADD P, C)` into `PTR_ADD(PTRMASK P, C)`, only existed to expose
the constant to the load/store combines. Once the mask is absorbed, the
resulting `PTR_ADD P, C` feeds those combines directly, so the glue combine
and its liveness heuristics were removed.

## Post-increment combine through a mask

`PostIncCombiner::getPtrInstrs` collects the increments of a pointer that can
be fused into an access as a post-increment. If the access goes through a mask
that it ignores (`getAbsorbedMask`, built on `matchAbsorbableMaskedPointer`),
the increments of the unmasked pointer `P` are candidates as well. Such an
increment must be a `G_PTR_ADD` by a constant multiple of `M`, and every
transitive user of its result must ignore the low bits (`isSafeMaskedPostInc`,
built on `allUsersIgnoreLowBits`).

## Selector-side absorption

Masks that survive the combiners, for example because they only appear during
legalization of later combines, are absorbed while selecting an access.
`AIEBaseInstructionSelector::getAccessPointer` is the single point through
which a selected load or store obtains its pointer. Under
`-aie-isel-absorb-addr-truncating-mask` (default on) it returns:

* `P` for a pointer `Q = P & ~(M - 1)`, if the selected instruction ignores the
  low `log2(M)` bits (`getSelectedMemAccessAddrTruncation`), the access offset
  is a multiple of `M`, and `P` and `Q` map to the same register bank
  (`getUnmaskedBase`).
* a rebuilt `P + C` for a pointer `Q + C` with constant `C`, where `C` plus the
  access offset is a multiple of `M` (`getUnmaskedPtrAdd`).
* the pointer unchanged otherwise, or if the offset or access size is unknown.

The check is per access: it does not look at the other users of the mask.

A wide generic access that is split during selection asks for each piece
separately, with the byte offset and size of that piece, since a piece only
ignores the bits below its own size. This is done for the 512-bit UPS/SRS
accesses of AIE2, the split accesses of AIE2P and AIE2PS, and the wide
loads and stores of AIE4 (`selectWideG_AIE_LOAD_STORE`, 128-byte pieces). The
AIE4 staging loads that do not define an incremented pointer also go through
`getAccessPointer` (`selectStagingLoad`). When the offset of a split piece does
not fit the immediate, the pointer operand already includes it and is used as
is.

## AIE4

AIE4 splits generic memory accesses into pieces of at most 1024 bits
(`getMaxLoadStoreSize`), so the granule of a wider generic access is clamped to
128 bytes. AIE4 additionally has indexed and staging loads and stores
(`G_AIE_[AUTOINC_]INDEXED_*`). They are described by
`getIndexedMemAddrOperands`, so that `allUsersIgnoreLowBits` handles their
pointer, offset and incremented pointer like those of the plain accesses.
`AIE4PostLegalizerGenericCombiner` includes `combine_ptrmask_absorption`.

## Tests

* `llvm/test/CodeGen/AIE/GlobalISel/legalize-ptrmask.ll` - legalization of
  `llvm.ptrmask`.
* `llvm/test/CodeGen/AIE/GlobalISel/combine-absorb-ptrmask.mir` - positive and
  negative cases (scalar load, physical register copy, pointer as store data,
  unaligned increment, mixed users, loop PHI, escaping PHI) on all four
  targets.
* `llvm/test/CodeGen/AIE/aie4/GlobalIsel/combine-ptradd-of-absorbed-mask.mir`
  - offset and post-increment leaves.
* `llvm/test/CodeGen/AIE/aie4/GlobalIsel/combine-reroot-absorbed-ptrmask.mir`
  - reroot onto the pre-increment pointer, and the cases where it does not
  apply (pre-increment pointer unused in the block, unaligned increment).
* `llvm/test/CodeGen/AIE/GlobalISel/combine-ptradd-of-absorbed-mask.mir` -
  `combine_ptradd_of_absorbed_mask` on the targets that share the generic
  opcodes.
* `llvm/test/CodeGen/AIE/GlobalISel/cluster-base-address-cross-block-reroot.mir`
  - `AIEClusterBaseAddress` rerooting on the unmasked chains.
* `llvm/test/CodeGen/AIE/GlobalISel/fold-addr-truncating-mask.ll` - end-to-end
  selector-side absorption.
* `llvm/test/CodeGen/AIE/aie4/GlobalIsel/ptrmod-postinc-through-mask.mir` -
  post-increment combine through an ignored mask.
* `inst-select-absorb-addr-truncating-mask*.mir` under `aie2`, `aie2p`,
  `aie2ps` and `aie4/GlobalIsel` (plain, `-ups-srs`, `-indexed`, `-fused`) -
  selector-side absorption per access, including split pieces.
* `llvm/test/CodeGen/AIE/aie4/GlobalIsel/inst-select-absorb-addr-truncating-
  mask-e2e-indexed.mir` - a `G_PTRMASK` in front of indexed and staging
  accesses, from the legalizer through instruction selection. The mask must
  neither block the combines that create the indexed forms nor survive their
  selection.

## Future work

* Use `allUsersIgnoreLowBits` in the selector-side absorption
  (`AIEBaseInstructionSelector::getUnmaskedBase`), which currently checks a
  single access without looking at other users.
* Move the `getAbsorbedMask` and `isSafeMaskedPostInc` helpers of
  `AIEGlobalCombinerPtrMods.cpp` out of the anonymous namespace, and use them
  in the legacy `findPostIncMatch` as well.
* Add a target hook for future copy-like opcodes (register sequences,
  extracts) so that the walker can follow them.
