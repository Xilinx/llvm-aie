<!--
This file is licensed under the Apache License v2.0 with LLVM Exceptions.
See https://llvm.org/LICENSE.txt for license information.
SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

(c) Copyright 2026 Advanced Micro Devices, Inc. or its affiliates
-->

# Inter-Block Edge Regions

Status: design proposal. The generic queries by side and part, the region
boundaries and the `RegionBuilder` are implemented; the shared side
descriptions and the distance queries are not.

## Overview

`InterBlockEdges` is the dependence graph between the end of a predecessor
block and the start of a successor block. Its nodes form scheduling regions
on both sides of the CFG boundary. Each region is either Fixed, with cycles
that are set, or Free, still to be scheduled. Fixed regions hold the SWP
prologue at the bottom of a preheader, the SWP epilogue at the top of an exit
block, or the kernel of a pipelined loop.

The region structure is implicit today. Over time this has led to a set of
special-purpose queries, a free range per side, and region lists that are
rebuilt locally when needed. This document proposes an explicit region
description, queried with a few enumerations, and region data that is shared
between the edges that contain the same block.

## Current State

An `InterBlockEdges` object holds:

- `Regions`: a descriptor for each of the six regions, in program order. A
  `NodeRegion` holds its NodeNum range `[Begin, End)`, possibly empty, its
  `Side` and its `Part`. The begin of (Post, TopFixed) is the CFG boundary.
- `Sealed`: set when the regions are complete. The queries assert it, and no
  nodes can be added afterwards.
- `PredMap` and `SuccMap`: MachineInstr to NodeNum, per side, because the
  same instruction may appear on both sides of a self-edge.
- `PreDepths` and `PostDepths`: signed cycle distances to the boundary,
  indexed by NodeNum relative to the start of the side.

The nodes are added by an `InterBlockEdges::RegionBuilder` on the stack of the
building code. It holds the build state, the region that nodes are appended
to. `beginRegion(Side, Part)` must follow program order, and regions that are
skipped stay empty. `finish()` closes the remaining regions, seals them and
sizes the depth tables. `clear()` resets the object, so that a new builder
can rebuild it in place.

The queries take the `Side` and `Part` enumerations of `InterBlockEdges` and
are computed from this state:

| Query                                     | Meaning                       |
|-------------------------------------------|-------------------------------|
| `getSide(SU)`                             | side of a node                |
| `getPart(SU)`                             | part of a node in its side    |
| `is(SU, Side, std::optional<Part>)`       | side and, optionally, part    |
| `isFixedNode(SU)`                         | not free, for the edge walk   |
| `getNode(Side, MI)`                       | instruction to node           |
| `getBoundaryDistance(SU)`                 | signed distance, see below    |
| `getDepths(Side)`                         | distance table of a side      |
| `RegionBuilder::beginRegion`, `addNode`   | construction                  |

DAG boundary nodes such as ExitSU are on the post side once the boundary is
marked, and have no part.

Both sides share one cycle axis, and a node's value is its signed distance to
the CFG boundary in cycles, positive in program order: 0 for the first cycle
after the boundary, -1 for the last cycle before it. `getBoundaryDistance()`
reads the table of the node's own side. `getDepths()` remains for recording
and clearing a whole side.

Clients are `InterBlockScheduling::buildGraph()`, the post-pipeliner refresh,
`RegionStartEdges`, `MaxLatencyFinder` and `OLPWARSolver`.

## Sides and Parts

Each side is a sequence of three parts, any of which may be empty:
TopFixed, Free, BotFixed. The block that contributes a side determines what
the parts hold:

| Side | Contributing block  | TopFixed        | Free          | BotFixed    |
|------|---------------------|-----------------|---------------|-------------|
| Pre  | multi-region block  | -               | bottom region | prologue    |
| Pre  | single-region block | epilogue        | the region    | prologue    |
| Pre  | pipelined loop      | -               | -             | kernel tail |
| Post | multi-region block  | epilogue        | top region    | -           |
| Post | single-region block | epilogue        | the region    | prologue    |
| Post | pipelined loop      | kernel head     | -             | -           |

A single-region block can be the exit of one loop and the preheader of
another, so a side may hold an epilogue and a prologue at the same time.

Since loops are scheduled first, some edges that connect to a loop may not be
used by the scheduler. They should still be representable, so that every
client sees the same structure.

The origin of a fixed part follows from its side, its position and the kind
of block that contributes it. It does not need to be stored. The kind of a
side can also be read from which of its parts are non-empty.

The side and part queries find the region that contains a node and read its
descriptor.

## Edges Between Regions

The walk of `buildEdges()` connects the free nodes, and omits the edges that
are implied through other free nodes by their program order.
`addFixedNodeEdges()` connects every pair of regions of which at least one is
fixed, from every node of the earlier region to every node of the later one:

- A fixed region and every free region.
- Every pair of fixed regions, on the same side or across the boundary.

The nodes of a fixed region follow no program order, so no edge is implied
through the other nodes of the same fixed region. A register edge is omitted
only if a free node in between redefines the register:

- a node of a free source region after the source, or of a free destination
  region before the destination, or
- a node of a free region strictly between the two regions.

As in the walk, a value is hidden by any def, and another access by a def
that is not dead. Memory and barrier edges are not pruned.

Defs of fixed nodes in between do not hide anything. Pruning through them
would rely on the edges between two fixed regions, which no scheduler
enforces. Their cycles need not follow the order of the regions either: a
kernel load in (Pre, BotFixed) can land after an epilogue clone in
(Post, TopFixed) that writes the same register, so a reader in (Post, Free)
needs its edge from the load, see
`aie2ps/schedule/postpipeliner/loop-bundle-epilogue-order.mir`.

## Shared Side Descriptions

The same side data appears in several edges:

- A block with several successors contributes the same pre side to each of
  its `PerSuccEdges`.
- A block with several predecessors contributes the same post side to each
  incoming edge. `recordPostDepths()` writes its scheduled cycles once per
  incoming edge.
- A single-region block contributes its region as the post side of its
  incoming edges and as the pre side of its outgoing edges.

A side depends only on its own block. The last dependence on the other side,
skipping kernel instructions that have a clone on the other side, was removed
when all kernel instructions near the boundary became fixed nodes.

This suggests a `BlockState` interface that owns a description of each end
of the block:

- The instructions of each part, in program order.
- The cycles of the instructions, indexed by their position in the side.
  Pre-depths and post-depths are views of the same data: a pre-depth is the
  cycle minus the length of the block.
- Variant cycles, either estimated or scheduled, refreshed once per block
  instead of once per edge.

An `InterBlockEdges` object keeps its SUnits, its dependences and its NodeNum
numbering. The position of a node in its side is its NodeNum minus the first
NodeNum of the side. Instruction-to-node lookup and depth queries can
therefore read the shared description directly, which replaces `PredMap`,
`SuccMap` and the per-edge depth tables.

## Cycle Information

Cycle information is a property of each region, not implied by Fixed:

- Fixed regions usually have static cycles: the prologue from the end of its
  block, the epilogue from the start, and the kernel head or tail from the
  loop schedule.
- Some fixed regions have no cycles yet: the epilogue on the pre side, and
  the prologue on the post side until the successor is scheduled.
- Free post-boundary regions have variant cycles: an estimate derived from
  the dependences while the successor is unscheduled, then its scheduled
  cycles. The loop self-edge refreshes them on every fixpoint iteration.

Each region should therefore record whether it has cycles and whether they
are static, so that depth queries can assert on use.

## Distances Between Boundaries

Every boundary is the start of a part. An additional `Exit` part marks the end
of a side, so the CFG boundary is both the start of (Post, TopFixed) and
(Pre, Exit). The start of a region is the time stamp of its first
instruction.

The distance of a node to the CFG boundary is one instance of a generic
query: the signed distance in cycles of a node to the start of a part,
positive in program order.

A distance is exact only if no Free region lies in between. A Free region has
no time stamps until it is scheduled, and once scheduled it is a Fixed
region. Its span can only be bounded from below, by the depth of its
dependences. This gives two queries:

```cpp
enum class Part { TopFixed, Free, BotFixed, Exit };

// Exact signed distance of SU to the start of part P of side S. Asserts that
// no Free region lies in between.
int getDistance(const SUnit &SU, Side S, Part P) const;

// Lower bound on that distance. A Free region in between contributes the
// depth of its dependences.
int getDistanceLowerBound(const SUnit &SU, Side S, Part P) const;
```

Naming the lower bound explicitly lets the exact query assert when it is
asked to span a Free region. Today, the distances of the free nodes of an
unscheduled successor are such lower bounds, stored and read like exact
ones.

ExitSU stands for the (Post, Exit) boundary, which removes the special cases
for it in the clients.

Distances that do not follow from the regions stay with their clients:

- `MaxLatencyFinder` raises the exit distance of a pipelined successor to its
  guaranteed iterations times its body length. That is a minimum distance,
  with no static upper bound, so it is policy of the client.
- At low optimization levels, regions can be strictly serialized, separated
  by the worst-case latency. That needs no distance queries at all.

The Fixed/Free classification currently also decides how edges are built:
the walk of `buildEdges()` prunes edges between free nodes by their program
order, and fixed nodes get their edges pairwise. When a scheduled Free region
becomes Fixed for distance queries, its edges remain valid, as they follow
the dependences, not the schedule. The classification for edge construction
and the one for time stamps may therefore need to be kept apart.

## Updates

The post-pipeliner does not change the role of a block. When it finds a
schedule, it moves instructions from a Free region into Fixed regions:

- In the loop, the instructions of the free region become the fixed kernel.
- The preheader gains a fixed prologue at its bottom and the exit block a
  fixed epilogue at its top. Their free regions keep their instructions.

With shared side descriptions, there are three kinds of update:

1. Region membership changes, as above. Each affected side description is
   updated once, and the edges that use it are rebuilt. The trigger points
   stay those of the `PipeliningDone` refresh in `InterBlockScheduling`.
2. Operands change in place, when `OLPWARSolver` renames a register in the
   epilogue. Cached instruction events of that side must be refreshed and its
   edges rebuilt.
3. The CFG changes, when a dedicated loop exit is split off. The new block
   gets its own side descriptions, as `buildPerSuccEdges()` does today.

## Open Questions

- The loop self-edge caps its post-depths at the conflict horizon, while
  `recordPostDepths()` does not. A shared description needs one rule.
- The estimate for an unscheduled successor is derived from the dependences
  among its own nodes. These should be the same in every incoming edge,
  because the walk visits successor nodes before any predecessor node. This
  needs to be verified before the estimate is computed once per block.
- Ownership and lifetime: edges must not outlive the side descriptions they
  read, and rebuilding an edge must not invalidate the descriptions that
  other edges share.

## Migration

Each step should pass `check-llvm-codegen-aie` on its own:

1. Introduce the per-block side descriptions and build `InterBlockEdges` from
   two of them. Done in part: the regions are stored as concrete boundaries,
   and `FreeRange`, `Boundary` and `appendSideRanges()` are removed.
2. Done: `buildGraph()`, the loop-aware superblock and the unit tests build
   their regions with a `RegionBuilder`.
3. Done: the clients use `getSide()`, `is()`, `getNode()` and `getDepths()`,
   and the special-purpose queries are removed.
4. Record cycle availability per region and assert it in the depth queries.

## Implementation Files

- `AIEDataDependenceHelper.h/.cpp`: `InterBlockEdges`.
- `AIEInterBlockScheduling.h/.cpp`: `BlockState`, `buildGraph()`,
  `recordPostDepths()` and the post-pipeliner refresh.
- `AIEBaseSubtarget.cpp`, `AIEMaxLatencyFinder.cpp`, `AIEOLPWARSolver.cpp`:
  clients of the queries.
- `llvm/unittests/Target/AIE/InterBlockEdgesTest.cpp`: unit tests.
