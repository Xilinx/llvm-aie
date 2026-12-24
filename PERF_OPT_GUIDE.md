---
name: aie-kernel-perf-optimization
description: "Performance optimization guide for custom AIE kernel development with Peano. Covers restrict pointers, DM bank annotations, #pragma clang loop options, loop hints, software pipelining (pre-RA vs post-RA), loop versioning, outer loop pipelining, function structure, pointer increments, sub-32-bit limitations, vector alignment, type conversion chains, and reading backend optimization hints from the compiler (remarks via -Rpass=pipeliner/-fsave-optimization-record and warnings such as -Wpass-failed and the aie-multi-slot-pseudo missing-memory-bank hint). Consult when writing or reviewing AIE kernel C++ code for throughput, when diagnosing pipelining failures or high II, or when interpreting build-log warnings and missed-opportunity remarks from the AIE backend."
---

<!--
This file is licensed under the Apache License v2.0 with LLVM Exceptions.
See https://llvm.org/LICENSE.txt for license information.
SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

(c) Copyright 2026 Advanced Micro Devices, Inc. or its affiliates
-->

# Performance Optimization Guide for Custom AIE Kernel Development

This guide documents actionable techniques for writing high-performance
AIE kernels, with compiler context explaining why each technique works.
It draws from real optimization work across AIE kernels (Conv2D, GEMM,
MaxPool, Slice, Transpose, etc.) and applies to the Peano compiler.



## 1. Architecture Context

AIE cores are VLIW (Very Long Instruction Word) processors with an
exposed pipeline. Key properties that affect kernel performance:

- **VLIW slots**: Each cycle can issue multiple operations in parallel
  (load, store, scalar, vector, etc.) if they fit into different slots.
  Filling more slots per cycle = higher throughput.
- **In-order execution**: There is no out-of-order engine. The compiler
  must statically schedule instructions to hide latencies.
- **Zero-overhead loops (ZOL)**: Hardware loop support that eliminates
  branch overhead. The compiler converts eligible loops automatically.
- **Multiple memory banks**: Data memory is banked (A, B, C, D). Two
  loads or a load and a store can execute simultaneously if they access
  different banks.
- **Software pipelining**: The most important optimization for inner
  loops. It overlaps consecutive iterations so that instructions from
  iteration N execute while iterations N-(NS-1), ..., N-1 are still
  in-flight (where NS is the number of pipeline stages).

The compiler needs developer hints (restrict, bank annotations, trip
counts, pipelining directives) to produce optimal schedules. Without
them, it must be conservative.



## 2. Restrict Pointers

### What
The `__restrict` qualifier tells the compiler that a pointer does not
alias any other pointer in scope. This is the single most impactful
optimization annotation for AIE kernels.

### Why it matters
Without `__restrict`, the compiler must assume any store could modify
the memory a subsequent load reads from. This forces it to:
- Insert memory barriers between stores and loads
- Prevent reordering across store/load pairs
- Limit or disable software pipelining

With `__restrict`, the compiler knows loads and stores to different
pointers are independent, enabling aggressive instruction reordering
and pipelining.

### Common pitfalls

**Casting away restrict.**
A frequent mistake is declaring function parameters with `__restrict`,
then immediately casting them to unqualified pointers inside the
function body. The cast discards the restrict information.

```cpp
// BAD: restrict is lost after the cast
void foo(dtype *__restrict ifm_ptr, dtype *__restrict ofm_ptr, ...) {
    dtype __aie_dm_resource_a *input_ptr =
        (dtype __aie_dm_resource_a *)ifm_ptr;       // restrict is gone
    dtype __aie_dm_resource_b *output_ptr =
        (dtype __aie_dm_resource_b *)ofm_ptr;        // restrict is gone
    ...
}
```

```cpp
// GOOD: restrict-qualified pointers as parameters, no stripping casts
void foo(
    dtype __aie_dm_resource_a *__restrict input_ptr,
    dtype __aie_dm_resource_b *__restrict ofm_load_ptr,
    dtype __aie_dm_resource_b *__restrict ofm_write_ptr,
    ...) {
    // Use input_ptr, ofm_load_ptr, ofm_write_ptr directly
}
```

**Restrict on buffer references vs raw pointers.**
ADF kernel entry points receive `adf::input_buffer_conf` and
`adf::output_buffer_conf` references. Marking these references as
`__restrict` is **not sufficient** -- the restrict qualifier on a
reference to a buffer object does not propagate to the underlying data
pointer returned by `.data()`.

The function that contains the hot loop must receive raw
`dtype *__restrict` pointers, not buffer references. Call `.data()`
at the boundary (in the entry-point wrapper) and pass the resulting
restrict-qualified pointer into the core function:

```cpp
// BAD: restrict on buffer ref does not help the loop
void my_kernel(
    adf::input_buffer_conf<int8_t, ...> &__restrict ifm,
    adf::output_buffer_conf<int8_t, ...> &__restrict ofm) {

    // .data() returns a plain pointer -- restrict from the ref is gone
    auto *in = ifm.data();
    auto *out = ofm.data();
    for (int i = 0; i < N; i++) {
        out[i] = in[i] + 1;   // compiler assumes in/out may alias
    }
}
```

```cpp
// GOOD: .data() called in wrapper, restrict on raw pointers
void my_kernel(
    adf::input_buffer_conf<int8_t, ...> &__restrict ifm,
    adf::output_buffer_conf<int8_t, ...> &__restrict ofm) {

    my_kernel_core(
        (int8_t *__restrict)ifm.data(),
        (int8_t *__restrict)ofm.data());
}

__attribute__((noinline)) void my_kernel_core(
    int8_t *__restrict in,
    int8_t *__restrict out) {

    for (int i = 0; i < N; i++) {
        out[i] = in[i] + 1;   // compiler knows in/out don't alias
    }
}
```

The key rule: **the function containing the loop must receive
`__restrict` pointers as parameters, not buffer references**. The
`.data()` extraction and restrict cast belong in the wrapper that
calls it.

### Pattern: inline wrapper + noinline core

LLVM does not support scoped restrict: `__restrict` on function
parameters creates a no-alias guarantee that only holds at the
function boundary. When the function is inlined, this scope is
lost and the inlined code inherits the caller's alias information.

This matters when the same pointer is passed for both reading and
writing (e.g., `foo_core(ifm_ptr, ofm_ptr, ofm_ptr)` where
`ofm_ptr` serves as both load and store pointer). Without
`noinline`, the compiler sees both pointers originate from the
same value and must assume they alias. This forces the pipeliner
to stall each iteration's load until the previous iteration's
store completes, preventing it from overlapping iterations and
inflating II.

```cpp
// BAD: only 2 pointers -- ofm used for both load and store.
//      If inlined, compiler sees one ofm pointer and assumes
//      the load and store alias, preventing iteration overlap.
template <typename dtype>
void foo(
    dtype IFM_DM_BANK *__restrict ifm_ptr,
    dtype OFM_DM_BANK *__restrict ofm_ptr,
    params_t &__restrict params) {
    #pragma clang loop min_iteration_count(4)
    for (int i = 0; i < params.count; i++) {
        auto in_vec = aie::load_v<32>(ifm_ptr);
        auto ofm_vec = aie::load_v<32>(ofm_ptr);
        auto result = aie::max(in_vec, ofm_vec);
        aie::store_v(ofm_ptr, result);
        ifm_ptr = add_2d_byte(ifm_ptr, params.ifm_iter);
        ofm_ptr = add_2d_byte(ofm_ptr, params.ofm_iter);
    }
}
```

```cpp
// GOOD: noinline core preserves restrict scope at function boundary
template <typename dtype>
__attribute__((noinline)) void foo_core(
    dtype IFM_DM_BANK *__restrict ifm_ptr,
    dtype OFM_DM_BANK *__restrict ofm_load_ptr,
    dtype OFM_DM_BANK *__restrict ofm_write_ptr,
    params_t &__restrict params) {
    #pragma clang loop min_iteration_count(4)
    for (int i = 0; i < params.count; i++) {
        auto in_vec = aie::load_v<32>(ifm_ptr);
        auto ofm_vec = aie::load_v<32>(ofm_load_ptr);
        auto result = aie::max(in_vec, ofm_vec);
        aie::store_v(ofm_write_ptr, result);
        ifm_ptr = add_2d_byte(ifm_ptr, params.ifm_iter);
        ofm_load_ptr = add_2d_byte(ofm_load_ptr, params.ofm_iter);
        ofm_write_ptr = add_2d_byte(ofm_write_ptr, params.ofm_iter);
    }
}

// Inline wrapper: casts pointers and forwards
template <uint8_t batch_size, typename dtype>
INLINE void foo(
    adf::input_buffer_conf<dtype, ...> &__restrict ifm,
    adf::output_buffer_conf<dtype, ...> &__restrict ofm,
    params_t &params) {
    foo_core<dtype>(
        (dtype IFM_DM_BANK *__restrict)ifm.data(),
        (dtype OFM_DM_BANK *__restrict)ofm.data(),
        (dtype OFM_DM_BANK *__restrict)ofm.data(),
        params);
}
```

### Where to apply restrict
- All function pointer parameters that don't alias each other
- Parameter struct references (`gemm_params_t &__restrict param`)
- Setup function arguments (`const uint32_t *__restrict lp`)


## 3. DM Bank Annotations

### What
AIE data memory is organized into banks. Each bank supports
only a single memory access per cycle. The VLIW bundle has
two memory slots (slot A and slot B), so to fill both slots
in the same cycle, the two accesses must target different
banks. Annotating pointers with their bank assignment tells
the compiler which bank each access uses, enabling it to
schedule both memory slots in parallel. Accessing the
same bank from both slots causes a hardware stall.

### Syntax
```cpp
// Direct annotation
dtype __aie_dm_resource_a *ptr;    // Bank A
dtype __aie_dm_resource_b *ptr;    // Bank B
dtype __aie_dm_resource_c *ptr;    // Bank C
dtype __aie_dm_resource_d *ptr;    // Bank D
dtype __aie_dm_resource_bd *ptr;   // Bank B or D (flexible)

// Macro shorthand
#define DM_BANK(x) __aie_dm_resource_##x
dtype DM_BANK(a) *ptr;

// Conventional aliases (defined per kernel in *_params.h)
#define IFM_DM_BANK __aie_dm_resource_a
#define WT_DM_BANK  __aie_dm_resource_a
#define OFM_DM_BANK __aie_dm_resource_b
```

### Typical bank assignments

| Data         | Bank | Rationale                                        |
|-------------|------|--------------------------------------------------|
| Input (IFM) | A    | Dedicated input bank for parallel access with outputs |
| Weights     | B    | Separate bank from IFM enables parallel loads    |
| Output (OFM)| B    | Separate bank from inputs enables parallel store + load|
| Bias / TDM  | C/D  | Secondary data, flexible placement               |
| Accumulators| C/D  | Partial sums loaded/stored independently          |


### Common pitfall: same-bank conflict

If two memory operations in the same VLIW bundle target the
same bank, the hardware inserts a stall cycle to serialize
the accesses. In a pipelined loop this stall inflates II.

```cpp
// BAD: both input pointers on bank A -- loads are serialized
static void compute(
    bfloat16 __aie_dm_resource_a *__restrict input_ptr,
    bfloat16 __aie_dm_resource_a *__restrict input2_ptr,
    bfloat16 *__restrict output_ptr,
    int size
)
```

```cpp
// GOOD: input pointers on different banks -- parallel loads
static void compute(
    bfloat16 __aie_dm_resource_a *__restrict input_ptr,
    bfloat16 __aie_dm_resource_b *__restrict input2_ptr,
    bfloat16 *__restrict output_ptr,
    int size
)
```



### Common pitfall: casting away bank annotations

Similar to the restrict pitfall in Section 2, pointer casts can
silently strip DM bank qualifiers. When an intermediate pointer is
created via cast without preserving the bank annotation, the compiler
loses bank information for that pointer and cannot schedule parallel
memory operations.

```cpp
// BAD: cast drops the bank annotation -- compiler loses bank info
bfloat16 IFM_DM_BANK *__restrict p_in = ...;
v32bfloat16 *p_in_vec = (v32bfloat16 *)p_in;  // IFM_DM_BANK is gone
```

```cpp
// GOOD: cast preserves the bank annotation
bfloat16 IFM_DM_BANK *__restrict p_in = ...;
v32bfloat16 IFM_DM_BANK *p_in_vec = (v32bfloat16 IFM_DM_BANK *)p_in;
```

This is easy to miss when changing pointer element types (e.g.,
scalar to vector) for FIFO or vector load operations. Always carry
the bank qualifier through every cast in the chain.

When a load reaches the multi-slot pseudo materializer without a DM
bank qualifier, the compiler still picks a slot for that load, but
it has to fall back to a bank-blind heuristic. The chosen slot is 
often suboptimal and can prevent the pipeliner from finding the best II.
The compiler reports this as a missed-opportunity hint -- a stderr 
warning plus an `-Rpass-missed=aie-multi-slot-pseudo` remark. See 
Section 15 for how to read these hints.


## 4. Store Width and Layout

How a hot loop writes its results out can have a large effect on
throughput. The following sections cover three independent techniques for
making stores cheaper.

### Sub-32-bit stores

Stores narrower than 32 bits (e.g., `int8`, `int16`, `bfloat16`
scalars) are very expensive on AIE. Part-word loads are no worse than
full-width loads, but sub-word stores force the memory hardware to
perform a full-width read-modify-write internally.

- **Performance**: Sub-word stores are significantly more expensive
  than 32-bit or vector-width stores because the hardware must read
  the surrounding word, merge the sub-word value, and write it back.
  The read-modify-write sequence occupies multiple processor pipeline
  stages, inflating II and reducing throughput in pipelined loops. A
  single sub-word store in a loop body can prevent the pipeliner from
  achieving the resource-limited MII.
- **Alias analysis**: The read-modify-write destroys alias information
  because the hardware touches the entire containing word, not just
  the addressed byte(s). The compiler must treat sub-word stores
  conservatively, limiting reordering and pipelining opportunities.

**Rule**: Stores must be at least 32 bits (4 bytes) wide to
avoid the read-modify-write penalty. Use vector-width stores
(`store_v`) in performance-critical loops. Pack data into
vectors before storing. Avoid scalar sub-word stores inside
hot loops.

```cpp
// BAD: scalar int8 stores -- each st.s8 instruction incurs a
//      6-cycle pipeline drain (read-modify-write penalty)
int8_t *ofm = ...;
for (int i = 0; i < 32; i++) {
    ofm[i] = result;  // st.s8: 7 cycles per iteration
}
```

```cpp
// GOOD (bulk data): vector store -- single store, no penalty
aie::vector<int8_t, 32> result_vec = aie::broadcast<int8_t, 32>(result);
aie::store_v(ofm_ptr, result_vec);
ofm_ptr = byte_incr(ofm_ptr, 32);
```

```cpp
// GOOD (few values): pack int8 results into a vector, store once
//      Avoids per-element st.s8; one vector store at the end
aie::vector<int8_t, 4> packed;
packed[0] = a;
packed[1] = b;
packed[2] = c;
packed[3] = d;
aie::store_v(ofm_ptr, packed);  // single 32-bit store
```

### Consider storing to the destination layout directly instead of shuffling

When results are computed in one register layout but memory needs another,
the natural code shuffles/interleaves into the target layout and stores
contiguously. If the shuffle exists *only* to feed a contiguous store, it
may be redundant: the store's addressing can often encode the layout for
free, letting you drop the shuffle and store each sub-vector directly to
its destination offset.

This is a **tradeoff, not a rule** -- it swaps shuffle work for store work.
Dropping the shuffle wins when the write-out path is shuffle-bound; keeping
it wins when stores are the bottleneck, since direct storing issues *more,
narrower* stores in place of *fewer, wider* ones. There is no layout-
independent answer -- measure both versions' `BundleCount` (Section 15) and
achieved II on the actual target and memory layout.

Two constraints gate whether the direct-store form is worth measuring:

- **Each sub-vector store must stay >=32 bits wide** (the rule above). If a
  sub-vector would be narrower than 32 bits, the read-modify-write penalty
  almost always outweighs the saved shuffles -- keep the shuffle.
- **Extract indices must be compile-time constants.** A runtime `extract<>`
  index may generate a branchy dynamic extract. Hand-unroll the stores over
  the statically known count and guard with a `static_assert` so a layout
  change fails loudly instead of silently regressing.

### Fold a power-of-two divide into the conversion shift

When results are divided by a power of two on the way out, apply the
divide as the shift of the accumulator->vector conversion (SRS) rather
than as a separate operation. `to_vector<T_out>(shift)` already performs
a shift-round-saturate that shifts right: passing `SCALE_SHIFT` there
divides by `1 << SCALE_SHIFT` (with rounding and saturation), folding the
power-of-two divide into the conversion.

```cpp
// C is aie::accum<acc64, N>: see the narrowing constraint below
// BAD: convert, then apply the power-of-two down-scale separately
auto v = C.to_vector<int32_t>();
v = aie::downshift(v, SCALE_SHIFT);

// GOOD: fold the power-of-two down-scale into the SRS shift, no separate shift
auto v = C.to_vector<int32_t>(SCALE_SHIFT);
```

**Constraint:** valid only when the scale is a power-of-two divide
(`scale == 1 / (1 << SCALE_SHIFT)`); an arbitrary runtime scale still
needs the multiply. A power-of-two multiply cannot be folded into this
shift: it must be applied before the conversion (for example to the
accumulator) or through a pre-scaled constant.
The shift only applies when the conversion narrows (acc32->int8/int16,
acc64->int32); acc32->int32 is a bit-cast that ignores the shift.

Both techniques compose in the same write-out path. Folding the
down-scale into the SRS removes a separate shift step, which can lower
II when the conversion is on the loop's critical path; the benefit of
dropping a shuffle depends on whether the path is shuffle- or
store-bound. Measure both on the target kernel.

## 5. Loop Pragmas Reference

Peano accepts `#pragma clang loop` directives placed immediately before
a `for` statement. Several options may share one pragma line or sit on
stacked lines; both forms are equivalent.

### Options

| `#pragma clang loop` option              | Purpose                                                                 |
|------------------------------------------|-------------------------------------------------------------------------|
| `min_iteration_count(N)`                 | Minimum trip count; used by the pipeliner and unroller                  |
| `max_iteration_count(N)`                 | Maximum trip count; enables bounded-count optimizations                 |
| `pipeline(disable)`                      | Disable the pre-RA pipeliner; the post-RA pipeliner takes over (see [Section 7](#7-software-pipelining)) |
| `pipeline_initiation_interval(N)`        | Ask the pre-RA pipeliner for a fixed II = N (see [Section 7](#7-software-pipelining)) |
| `unroll(disable)`                        | Prevent loop unrolling                                                  |
| `unroll(full)`                           | Fully unroll the loop                                                   |
| `unroll_count(N)`                        | Unroll by factor N                                                      |
| `hint(key, value)`                       | Pass arbitrary per-loop metadata to specific compiler passes (see [Section 6](#6-loop-hints)) |

`pipeline(disable)` turns off only the pre-RA pipeliner. There is no
per-loop pragma that disables both AIE software pipeliners. To keep a
loop out of hardware-loop conversion, use
`hint(enable-aie-hardware-loops, 0)` (see [Section 6](#6-loop-hints)).

`pipeline(disable)` and `pipeline_initiation_interval(N)` cannot be
applied to the same loop: Clang rejects the combination as incompatible
pipeline directives.

### Placement
Place the pragmas immediately before the `for` statement:

```cpp
#pragma clang loop min_iteration_count(4)
for (int i = 0; i < param.inner_count; i++) {
    // loop body
}
```

Min and max trip counts may share one line:

```cpp
#pragma clang loop min_iteration_count(4) max_iteration_count(16)
for (int i = 0; i < param.inner_count; i++) {
    // loop body
}
```




## 6. Loop Hints

### What
`#pragma clang loop hint(key, value)` passes arbitrary key-value
metadata to specific compiler passes on a per-loop basis.

### How it works
```
#pragma clang loop hint(key, value)
```
This attaches `!llvm.loop.hint.<key>` metadata to the loop's back-edge
branch in LLVM IR. The compiler's `LoopOptionOverrides` infrastructure
reads this metadata and overrides the corresponding `cl::opt` default
for that specific loop only.

### Precedence
1. Explicit command-line flag (e.g., `--aie-gpr-realloc=true`) --
   highest priority, always wins
2. Per-loop `hint(...)` metadata
3. `cl::opt` compiled-in default -- lowest priority

### Example: enabling register reallocation for a hot loop
```cpp
#pragma clang loop hint(aie-gpr-realloc, 1)
#pragma clang loop hint(aie-realloc-loopaware, 1)
#pragma clang loop min_iteration_count(6)
for (int i = 0; i < count; i++) {
    // This specific loop gets register reallocation even if the
    // global default is off
}
```

### Available keys
Any `cl::opt` ArgStr defined in the AIE backend can be used as a key.
The value is either an integer (for bool/int/enum options) or a string.

The most common use case is tuning the WAW (Write-After-Write)
register rewriter, which renames registers in pipelined loops to
eliminate WAW hazards. Available options:

| Key                          | Type    | Default | Effect                                                     |
|------------------------------|---------|---------|-------------------------------------------------------------|
| `aie-gpr-realloc`           | 0/1     | 0       | Enable GPR register reallocation in addition to vector regs |
| `aie-realloc-loopaware`     | 0/1     | 0       | Prime the LRU queue so allocations wrap around loop boundary|
| `aie-aggressive-realloc`    | 0/1     | 0       | Aggressively de-allocate live-through registers             |
| `aie-reg-rewrite-mode`      | string  | auto    | Rewriting mode: `basic`, `auto`, `latencyaware`, `swpaware`, `swpaware-auto` |
| `aie-waw-reg-rewrite-min-lat`| int    | 3       | Minimum operand latency considered for WAW rewriting        |
| `aie-realloc-ii-bias`       | int     | 0       | MinII bias for swpaware mode                                |

Example: enabling GPR reallocation with loop-aware priming on a
specific hot loop:
```cpp
#pragma clang loop hint(aie-gpr-realloc, 1)
#pragma clang loop hint(aie-realloc-loopaware, 1)
#pragma clang loop hint(aie-reg-rewrite-mode, swpaware)
```

### Turning hardware loops off or on for one loop
The compiler turns every loop whose trip count it can compute, and that
calls no function, into a hardware loop: a zero-overhead loop (ZOL) for
a single-block innermost loop, or a JNZD loop otherwise, where the
target supports it. A declared minimum trip count does not affect that
decision, so `min_iteration_count` cannot keep a loop out of hardware
loops.

To keep one loop a software branch loop, for example a loop that runs
only once or twice and whose branch delay slots are already filled with
useful work, turn hardware loops off for that loop alone:
```cpp
#pragma clang loop hint(enable-aie-hardware-loops, 0)
#pragma clang loop min_iteration_count(4)
for (int i = 0; i < count; i++) {
    // Stays a software loop. Its minimum of 4 is still used, for
    // example to remove the loop guard.
}
```

| Key                          | Type | Default | Effect                                                          |
|------------------------------|------|---------|-----------------------------------------------------------------|
| `enable-aie-hardware-loops`  | 0/1  | 1       | 0 keeps the loop out of hardware loops; 1 is the default         |
| `aie-multiblock-jnzd-loops`  | 0/1  | 1       | 0 keeps a loop that spans several blocks out of JNZD loops       |

A loop that is not a hardware loop is not taken by the post-RA
pipeliner, which only schedules zero-overhead loops; the pre-RA pipeliner
can still pipeline it (see [Section 7](#7-software-pipelining)).

A value of 1 only states the default: as with any key, an explicit
`--enable-aie-hardware-loops=false` on the command line wins over the
hint. The command-line equivalents act on every loop of the compilation:
- `--enable-aie-hardware-loops=false` turns hardware loops off.
- `--aie-hardware-loops-minitercount=N` rejects hardware loops for the
  loops that declare a minimum below N (default 1).

Check the result with the `aie-hardware-loops` remarks (see
[Hardware loop remarks](#hardware-loop-remarks)).

### Reducing register pressure in the pre-RA scheduler
A loop body that runs several independent computations, for example a
set of reduction chains that each go through a 2048-bit accumulator,
can need more registers than the target has when the pre-RA scheduler
interleaves those computations. The register allocator then spills
inside the loop, which costs cycles and stack: spilling one 2048-bit
accumulator takes 256 bytes of stack, enough to overflow the stack of
a core.

The symptom is spill code in the loop body of the assembly (`-S`),
typically on accumulator registers:
```
vst   bmll0, [sp, #-448]   // 64-byte Folded Spill
vlda  bmll3, [sp, #-448]   // 64-byte Folded Reload
```

For such a loop, ask the pre-RA scheduler to finish one independent
computation before it starts the next one:
```cpp
#pragma clang loop hint(aie-premisched-subtree-pressure, 1)
for (int i = 0; i < count; i++) {
    // Independent accumulator computations are no longer interleaved
    // when that would exceed the accumulator registers.
}
```

| Key                                | Type | Default | Effect                                                                      |
|------------------------------------|------|---------|-----------------------------------------------------------------------------|
| `aie-premisched-subtree-pressure`  | 0/1  | 0       | 1 schedules independent computations one at a time when registers run out  |

The hint applies to the loop's latch block, which is the whole body of
a single-block loop, and only when that block needs more registers
than available in its original order, before scheduling. Other blocks
are left unchanged. Apply it to loops that spill, and check that the
spills are gone and that the loop did not get longer (`BundleCount` of
the loop body, see
[Assembly-level remarks](#assembly-level-remarks)). On a loop that
does not spill, the scheduler can lose instruction-level parallelism
for no gain, which is why the option is off by default.

To find the loops that would benefit, pass
`--aie-premisched-subtree-pressure` to `llc` (`-mllvm
--aie-premisched-subtree-pressure` with clang): it enables the same
behavior on every loop of the compilation.

### Disabling per-loop overrides
For debugging, pass `--aie-ignore-loop-hints` to `llc`
to ignore all `hint(...)` metadata globally.


## 7. Software Pipelining

### What the pipeliner does
Software pipelining overlaps consecutive iterations of a loop body.
Instead of completing iteration N before starting N+1, the pipeliner
interleaves them so that, e.g., loads for iteration N+2 happen while
iteration N is computing and iteration N-1 is storing.

This fills more VLIW slots per cycle and hides long latencies (memory,
multiply-accumulate).

### Pre-RA vs post-RA pipeliner
Peano has two software pipeliners:
- **Pre-RA pipeliner** (MachinePipeliner): Runs before register
  allocation. It has more scheduling freedom but may produce
  schedules that cause high register pressure and spilling.
  It can also create a guarded prologue (see
  `hint(enable-aie-hardware-loops, 0)`).
- **Post-RA pipeliner**: Runs after register allocation. Register
  assignments are fixed, so it avoids spill-related issues.

The compiler automatically selects which pipeliner to use for each
loop. There is no guarantee that a particular pipeliner was used.

`#pragma clang loop pipeline(disable)` disables the pre-RA pipeliner
for that loop, so the post-RA pipeliner is the one that attempts
pipelining. This is the only per-loop way to ensure the post-RA
pipeliner runs on a given loop. The global flag
`-aie-force-postpipeliner` has the same effect for every loop of the
compilation.

When to use `pipeline(disable)`:
- The pipelined loop has spill code in the loop body
- The pipelined loop contains sequences of register moves
  ("register-fifos")

### Key concepts

Software pipelining splits the loop body into stages of equal length
that are then executed in parallel in pipeline fashion. Each stage
takes II cycles, and NS stages overlap in flight.

**II (Initiation Interval)**: The number of cycles between starting
two consecutive iterations. Lower II = higher throughput. An II of 1
means a new iteration starts every cycle.

**MII (Minimum Initiation Interval)**: The theoretical lower bound,
determined by:
- **Resource MII**: Determined by the most-used VLIW slot.
  Each slot can execute one operation per cycle; the slot
  with the highest demand sets the Resource MII. For example,
  if one iteration uses 2 slot-A ops, 1 slot-B op, 1 ALU op,
  and 1 store, the bottleneck is slot A (2 uses), so
  Resource MII = 2.
- **Recurrence MII**: Determined by data dependence cycles within the
  loop (e.g., accumulator feedback chains)

MII = max(Resource MII, Recurrence MII). The pipeliner tries to find a
schedule at MII; if it fails it increments II and retries. The post-RA
pipeliner gives up after trying 20 IIs (`aie-postpipeliner-maxtry-ii`) or
above II 60 (`aie-postpipeliner-maxii`), so a loop whose resource MII is
above 60 stays unpipelined. Each II tried costs compile time; to search
further for one loop, use the hints of these options, e.g.
`#pragma clang loop hint(aie-postpipeliner-maxii, 80)`.

**NS (Number of Stages)**: How many overlapping iterations are in
flight. More stages = more overlap but also more prologue/epilogue
code and higher register pressure.

**Minimum trip count requirement**: The loop must execute at least NS
times for the pipelined schedule to be valid. This is why
`min_iteration_count` is important -- it tells the pipeliner the loop
will iterate enough times.

### Trip count and min_iteration_count

```cpp
// Tell the compiler this loop executes at least 4 times
#pragma clang loop min_iteration_count(4)
for (int i = 0; i < param.count; i++) { ... }

// Tell the compiler this loop executes between 4 and 16 times
#pragma clang loop min_iteration_count(4) max_iteration_count(16)
for (int i = 0; i < param.count; i++) { ... }
```

If you set the minimum too low, the pipeliner may produce suboptimal code. If you set it too high
(higher than the actual runtime count), the program will be incorrect.

The minimum bounds how many stages a schedule may use, since the loop
has to run at least NS times. A low minimum therefore rules out high
stage counts, and the pipeliner responds by trying a higher II with
fewer stages rather than refusing the loop. That is not purely a loss:
fewer stages mean a smaller prologue and epilogue, so a modest minimum
limits code bloat. Raising it trades program memory for a lower II.

When the trip count is a runtime value you cannot bound, you can still
establish a minimum for part of the iteration space: a runtime guard
splits the loop so that one copy has a known minimum and the other
takes the short counts. See [Section 8](#8-loop-versioning).

### Suggesting a target II
`#pragma clang loop pipeline_initiation_interval(N)` asks the pre-RA
pipeliner to use II = N as a fixed initiation interval. It does not
try other II values.

```cpp
#pragma clang loop pipeline_initiation_interval(4) min_iteration_count(8)
for (int i = 0; i < count; i++) { ... }
```

`pipeline_initiation_interval(N)` cannot be combined with
`pipeline(disable)`: Clang rejects the pair as incompatible pipeline
directives. Because `pipeline(disable)` turns off the pre-RA
pipeliner, the II pragma is only useful when that pipeliner is left
enabled.

The requested II is not a guarantee that a schedule exists at N. Use
optimization remarks to verify the achieved II.


## 8. Loop Versioning

### The problem
Software pipelining needs a minimum trip count (typically 4-8,
depending on NS). If the loop count is a runtime parameter that might
be small, the pipeliner must either:
- Refuse to pipeline (safe but slow for large counts)
- Generate guarded prologue/epilogue (code size overhead)

### Prefer min_iteration_count over loop versioning
Loop versioning duplicates the entire loop body, which **doubles
program memory (PM) usage** for that loop. Before versioning, consider
whether you can simply declare a sufficient
`min_iteration_count(N)`.

If the kernel's calling convention or tiling guarantees the loop
always executes at least N times, set
`#pragma clang loop min_iteration_count(N)` and avoid versioning
entirely. Loop versioning should only be used when the trip count
genuinely varies below the pipelining threshold at runtime.

### Automatic versioning: the aie-loop-versioning hint

Prefer the automatic hint over a hand-written split. `#pragma clang
loop hint(aie-loop-versioning, N)` asks the compiler to version the
loop for you, leaving it written as an ordinary `for`:

```cpp
#pragma clang loop hint(aie-loop-versioning, 1)
for (int i = 0; i < param.inner_loop_count; i++) {
    // loop body
}
```

The compiler rewrites that into two copies of the loop behind a runtime
guard on the trip count:

```cpp
if (param.inner_loop_count < threshold) {
    for (int i = 0; i < param.inner_loop_count; i++) {
        // loop body, left exactly as written
    }
} else {
    // min_iteration_count(threshold) established by the guard, not by you
    for (int i = 0; i < param.inner_loop_count; i++) {
        // loop body
    }
}
```

The second copy is the point of the exercise: it carries a minimum
iteration count, so it can be optimized as if the loop were known to be
long. The first keeps short trip counts correct.

With a fixed threshold that `min_iteration_count` is literally what you
would write by hand when versioning a loop yourself. The difference is
that here the guard is what establishes it, so you get it on one copy of
the loop without having to guarantee it for every call.

`threshold` is the only thing the hint's value decides:

| value | effect |
| ----- | ------ |
| `0` | no versioning |
| `1` | version, and leave `threshold` to be filled in later |
| `2` to `100` | version, with `threshold` fixed at that value |

A value above `100` is refused and treated as `1`, with a remark under
`-Rpass-missed=aie-inner-loop-versioning`. It is a precondition of the
hint, not a clamp: the loop is still versioned, but the threshold you
asked for is not the one you get.

If the compiler cannot version the loop at all it likewise reports why
under `-Rpass-missed=aie-inner-loop-versioning`, and the loop is left
untouched. Use the manual versioning pattern below in that case.

#### Deferring the threshold, or fixing it

Leaving the threshold to be filled in (`1`) lets whichever optimization
consumes the fast copy choose where the split falls, once it knows what
that copy actually needs. Nothing is committed up front, so the split
lands where the optimization starts paying off. The cost is that the
fast copy has no minimum iteration count until then, which rules out
any transformation that needs one decided earlier.

Fixing the threshold (`2` to `100`) is authoritative: the guard holds
your value, and the fast copy declares it as a minimum iteration count
from the start. Any later transformation, whether pipelining, unrolling
or peeling, can build on it.

Tune a fixed value to the distribution of iteration counts you expect
at runtime, not to the loop body. The value decides how much of that
distribution reaches the fast copy, and how much falls back to code
left as written. Setting it higher than most of your traffic wastes the
fast copy; setting it near the bottom of the distribution sends short
trip counts into code optimized for long ones, where the setup can cost
more than it saves.

The minimum a fixed threshold establishes behaves exactly like one
declared with `min_iteration_count`; see [Trip count and
min_iteration_count](#trip-count-and-min_iteration_count) for what a
minimum buys and what it costs.

### Limitations of the aie-loop-versioning hint

The guard compares trip counts in a 32-bit register, which is also what a
zero-overhead loop counts with. Three consequences are worth knowing
before reaching for the hint.

**64-bit loop counters are never versioned**, even when the trip count is
obviously small:

```cpp
#pragma clang loop hint(aie-loop-versioning, 1)
for (int64_t i = 0; i < n; i++) { ... }   // n is known to be tiny
```

```
remark: loop not versioned because its trip count does not fit 32 bits
```

The check is on the counter's type, not its value range, because a
64-bit counter cannot drive a zero-overhead loop anyway. Use `int` or
`int32_t` for the loop counter to make the loop eligible.

**A loop that runs exactly 2^32 times is versioned but never pipelined.**
An unsigned `i != n` loop with `n == 0` has a trip count of 2^32, which
wraps to 0 in the 32-bit guard, lands below every threshold, and so
selects the unpipelined fallback copy. The result is correct, just slow,
and there is no diagnostic: the loop was versioned. Only the one input
`n == 0` is affected; every other value takes the pipelined copy as
expected.

**A loop whose trip count is always 2^32 is refused outright**, since the
pipelined copy could never be selected:

```cpp
#pragma clang loop hint(aie-loop-versioning, 1)
do { ... } while (++i != 0);   // i is a uint32_t
```

```
remark: loop not versioned because its trip count of 2^32 wraps to zero in the 32-bit guard
```

### Manual versioning
When the automatic hint cannot version the loop, split it into two
runtime paths by hand:
- **High-count path**: The trip count is >= MinIters, so pipelining is
  enabled with `min_iteration_count(MinIters)`.
- **Low-count path**: The trip count is < MinIters, so the loop runs as
  simple scalar code with unrolling disabled.

```cpp
const int MinIters = 6;   // minimum for pipelining to be profitable
if (param.inner_loop_count >= MinIters) {
    #pragma clang loop min_iteration_count(6)
    for (int i = 0; i < param.inner_loop_count; i++) {
        auto target_vec = aie::load_v<VEC_LEN>(ofm_load_ptr);
        auto ifm_vec = aie::load_v<VEC_LEN>(ifm_load_ptr);
        store_v(ofm_write_ptr, aie::max(target_vec, ifm_vec));
        ofm_load_ptr = byte_incr(ofm_load_ptr, byte_incr_val);
        ofm_write_ptr = byte_incr(ofm_write_ptr, byte_incr_val);
    }
} else {
    #pragma clang loop min_iteration_count(1) unroll(disable)
    for (int i = 0; i < param.inner_loop_count; i++) {
        auto target_vec = aie::load_v<VEC_LEN>(ofm_load_ptr);
        auto ifm_vec = aie::load_v<VEC_LEN>(ifm_load_ptr);
        store_v(ofm_write_ptr, aie::max(target_vec, ifm_vec));
        ofm_load_ptr = byte_incr(ofm_load_ptr, byte_incr_val);
        ofm_write_ptr = byte_incr(ofm_write_ptr, byte_incr_val);
    }
}
```

### Choosing MinIters
MinIters must be >= the number of pipeline stages (NS) the compiler
will find. This depends on the loop body complexity:
- Simple load-compute-store: NS ~ 3-4, use MinIters = 4
- Complex MAC with multiple loads: NS ~ 5-7, use MinIters = 6-8
- Check optimization remarks for the actual NS


## 9. Outer Loop Pipelining

### The problem
In a loop nest, each outer iteration runs a top block (loads and address
setup that feed the inner loop), the software-pipelined inner loop, and a
bottom block (typically the stores of the inner loop's results). The
inner loop cannot start until the top block's loads arrive, so their
latency is paid once per outer iteration. When the inner loop is short,
that latency is a large share of the run time, and the inner pipeliner
cannot hide it: it only overlaps iterations of the inner loop.

### What the compiler does
The outer loop pipeliner prefetches the next outer iteration's loads,
called stage 0, in the bottom block of the current one, so they are in
flight while the current iteration finishes. The rest of the top block
(stage 1) stays where it was:

```cpp
// As written                  // After outer loop pipelining
for (o = 0; o < N; o++) {      stage0(0);                       // before the loop
    top(o);                    for (o = 0; o < N - 1; o++) {
    inner_loop(o);                 stage1(o);
    bottom(o);                     inner_loop(o);
}                                  bottom(o); stage0(o + 1);    // prefetch
                               }
                               stage1(N - 1); inner_loop(N - 1); bottom(N - 1);
```

The last iteration has no next iteration to prefetch, so it is peeled
off after the loop. The peeled copy duplicates the inner loop, with its
prologue and epilogue, in program memory.

### Enabling it
Outer loop pipelining is off by default. Enable it on the outer loop, and
declare that the outer loop runs at least twice:

```cpp
#pragma clang loop hint(aie-enable-outer-loop-pipelining, 1)
#pragma clang loop min_iteration_count(2)
for (int o = 0; o < param.outer_count; o++) {
    // top: loads and address setup that feed the inner loop
    #pragma clang loop min_iteration_count(4)
    for (int i = 0; i < param.inner_count; i++) {
        // inner loop
    }
    // bottom: stores of the inner loop's results
}
```

`--aie-enable-outer-loop-pipelining` turns it on for every eligible loop
of the compilation, which is useful to find candidates but not as a
kernel setting.

The compiler declines a loop without a diagnostic unless all of the
following hold:
- The outer loop contains exactly one inner loop, and nothing else but
  one top block that falls straight into it and one bottom block after
  it: no `if` in the outer body and no second inner loop.
- The inner loop is a zero-overhead loop. A loop that opted out with
  `hint(enable-aie-hardware-loops, 0)` is not taken.
- The outer loop is known to run at least twice:
  `min_iteration_count(2)` on the outer loop, or a constant trip count.
- The outer loop counts with a counter compared against a fixed bound.
- No `volatile` or atomic access in the top or bottom block.
- With the default partitioning (below), either the top block contains a
  2048-bit accumulator-producing call, or nothing in it has side effects:
  a stream write in the top block, for example, makes the compiler
  decline the loop.

### What you promise when enabling it
Enabling outer loop pipelining tells the compiler that **no outer
iteration loads data that another outer iteration stores**. The compiler
does not check this. It relies on it to overlap consecutive outer
iterations: the next iteration's loads are moved above the current
iteration's stores (in the peel-first mode, the current iteration's
stores are moved below the next iteration's loads), and the scheduler
then interleaves them freely. A load that depends on a store from
another outer iteration would make the two iterations run in order and
defeat the optimization, so the compiler ignores such dependences
instead of honoring them. If your loop breaks the premise, it computes
wrong results, and no diagnostic is emitted.

In-place kernels are fine as long as each outer iteration works on its
own part of the buffer:

```cpp
// OK: each outer iteration reads and writes its own tile of buf
#pragma clang loop hint(aie-enable-outer-loop-pipelining, 1)
#pragma clang loop min_iteration_count(2)
for (int o = 0; o < param.outer_count; o++) {
    v16int32 x = *buf;              // load tile o
    // ... inner loop computes y from x ...
    *buf = y;                       // store tile o
    buf += TILE;
}

// WRONG: every outer iteration reads and writes the same tile
#pragma clang loop hint(aie-enable-outer-loop-pipelining, 1)
#pragma clang loop min_iteration_count(2)
for (int o = 0; o < param.outer_count; o++) {
    v16int32 acc = *out;            // reads what iteration o-1 stored
    // ... inner loop accumulates into acc ...
    *out = acc;
}
```

Within one outer iteration, the store of a value computed from a load
always stays after that load, since it needs the loaded value. A load
and a store to the same address that are not connected that way are not
protected: next to the outer loop's back edge, the compiler may reorder
any load with any store. Keep such accesses out of the outer loop body,
or do not enable outer loop pipelining on that loop.

Stores are different: two stores that may write the same address keep
their order, so the value that remains in memory is always the one
stored last. That also holds for stores that never actually overlap but
that the compiler cannot prove disjoint, which limits how much of the
two iterations can overlap; use `__restrict` and separate DM banks on
the output pointers (see [Section 2](#2-restrict-pointers) and
[Section 3](#3-dm-bank-annotations)) so the compiler can tell them
apart.

### Options
Each key is set per loop with `#pragma clang loop hint(key, value)` on
the outer loop, or for the whole compilation with `--key=value` (see
[Section 6](#6-loop-hints) for the precedence):

| Key                                         | Type                  | Default | Effect                                                    |
|---------------------------------------------|-----------------------|---------|-----------------------------------------------------------|
| `aie-enable-outer-loop-pipelining`          | 0/1                   | 0       | Pipeline this outer loop                                  |
| `aie-outer-loop-pipelining-lean-stage0`     | 0/1                   | 0       | Prefetch only loads and their address computations       |
| `aie-outer-loop-pipelining-speculative`     | 0/1                   | 0       | Keep the last iteration in the loop instead of peeling it |
| `aie-outer-loop-pipelining-split-prologue`  | 0/1                   | 1       | Keep 2048-bit accumulator calls and their users in stage 1 |
| `aie-outer-loop-pipelining-min-trip-count`  | int                   | 2       | Minimum outer trip count                                  |
| `aie-outer-loop-type`                       | `auto`, `hw`, `soft`  | `auto`  | Whether the outer loop becomes a JNZD hardware loop       |
| `aie-outer-loop-pipelining-mode`            | `last`, `first`       | `last`  | Peel the last iteration (prefetch loads) or the first one (defer stores) |

The subsections below cover the three choices these keys make, each set
on its own: what is prefetched, how the last iteration is handled, and
the outer loop type. The last subsection covers the peel-first mode,
which pipelines the loop the other way around.

### Choosing what is prefetched
Every prefetched value stays in a register through the whole inner loop
of the current iteration, so stage 0 trades registers for latency.

- **Default partitioning**: if the top block contains a call that
  produces a 2048-bit vector, typically an accumulator initialized by a
  multiply, that call and everything computed from it stay in stage 1,
  and the rest of the top block is prefetched. Without such a call,
  everything in the top block that the inner loop reads is prefetched.
- **Lean stage 0** (`#pragma clang loop
  hint(aie-outer-loop-pipelining-lean-stage0, 1)`): only the top block's
  loads (FIFO loads included), their address computations and a few
  target-selected intrinsics are prefetched. Any other computation on
  the loaded data, such as a shuffle, stays in stage 1.

Try lean stage 0 when enabling outer loop pipelining raises the inner
loop's II or adds spill code: it holds fewer registers across the inner
loop.

### Speculating the last iteration
`#pragma clang loop hint(aie-outer-loop-pipelining-speculative, 1)`
keeps the last iteration in the loop instead of peeling it. The loop
runs all N iterations, and the last one prefetches data for an
iteration that does not exist, which is then dropped. That saves the
program memory of the peeled copy.

Only use it when reading one outer iteration past the end of every input
is safe. With the default partitioning, the compiler peels the last
iteration anyway if the prefetched code has side effects; with lean
stage 0 it speculates regardless, so that check is yours to make.

Lean stage 0 does not imply speculation: without the speculative hint,
the last iteration is peeled.

### Outer loop type
With `auto`, the pipelined outer loop becomes a JNZD hardware loop when
it advances fewer than 6 pointers; `--aie-outer-loop-pointer-threshold=N`
moves that limit for the whole compilation. On AIE2PS a JNZD holds its
branch target in a pointer register for the whole loop, which is what
the limit protects. `hw` asks for a JNZD regardless and also stops the
backend from turning an expensive JNZD back into a plain branch; `soft`
keeps a software loop. A JNZD also needs a counter the compiler can turn
into a down-count, so check the assembly for the `jnzd` at the end of the
outer loop.

### Checking the result
The pass emits no remark of its own. It renames the blocks of the loop
it pipelines, and the postpipeliner remarks (see
[Section 15](#15-reading-optimization-hints-remarks-and-warnings)) show
those names: `steady.*` for the pipelined loop and `lastiter.*` for the
peeled last iteration, which is absent when speculating.

```yaml
  - Loop:            bb.3.steady.stage1.inner.inner.header
  - Prologue:        bb.2.steady.stage1.top
  - Epilogue:        bb.4.steady.stage1.bottom.and.stage0.top
...
  - Loop:            bb.6.lastiter.stage1.inner.inner.header
  - Prologue:        bb.5.lastiter.stage1.top
  - Epilogue:        bb.7.lastiter.stage1.bottom
```

If these names do not appear, the loop was not pipelined; check the
requirements above. Remove the hint from such a loop: on AIE2PS, a loop
the pipeliner is enabled for is not turned into a JNZD hardware loop
beforehand, so a loop it declines ends up a software loop.

When it is pipelined, compare the cost both ways. The saving shows in
the `PrologueBundles` of `steady.stage1.top` against those of the
original loop's prologue, since the loads it waited for now arrive from
the previous iteration. The cost is the program memory of the peeled
copy, visible in the `aie-asm-printer` remarks.

### Peeling the first iteration instead
The default mode, `last`, moves the top block's loads back into the
previous iteration. The `first` mode moves the other end of the
iteration forward: the bottom block's stores of the inner loop's
results, with their address computations, run at the start of the next
iteration, overlapping its loads and its inner loop's prologue. The
first iteration is peeled off before the loop, and the stores of the
last iteration run after it:

```cpp
// As written                  // After peel-first pipelining
for (o = 0; o < N; o++) {      top(0); inner_loop(0); bottom_rest(0); // peeled
    top(o);                    for (o = 1; o < N; o++) {
    inner_loop(o);                 stores(o - 1); top(o);          // deferred
    bottom(o);                     inner_loop(o); bottom_rest(o);
}                              }
                               stores(N - 1);
```

`bottom_rest` is what the bottom block computes for the next iteration,
such as pointer updates, which stays in place. Select the mode on the
outer loop, next to the enabling hint:

```cpp
AIE_LOOP_HINT(aie-enable-outer-loop-pipelining, 1)
AIE_LOOP_HINT(aie-outer-loop-pipelining-mode, first)
AIE_LOOP_RANGE(2,)
for (int o = 0; o < param.outer_count; o++) {
```

The requirements of the default mode apply. In addition, peel-first
moves the deferred stores past the rest of the bottom block without
alias information, so it only applies when either the deferred part or
the part of the bottom block that stays in place neither accesses memory
nor has other side effects; the usual pointer increments do not count.
Moving the deferred stores below the next iteration's loads relies on
the premise in [What you promise when enabling
it](#what-you-promise-when-enabling-it).
When peel-first does not apply, the compiler uses the default mode for
that loop instead:
- The bottom block has no stores or other users of the inner loop's
  results to defer.
- Both parts of the bottom block access memory or have side effects, for
  example a load, store or call in the bottom block that does not depend
  on the inner loop's results.
- The outer loop is already a JNZD hardware loop whose counter is read
  by anything other than the loop control.

The speculative, lean stage 0 and split-prologue options shape the
default mode only and are ignored by peel-first.

The remarks show `firstiter.*` blocks for the peeled first iteration and
`steady.*` blocks for the pipelined loop:

```yaml
  - Loop:            bb.1.firstiter.stage0.inner.for.body
  - Epilogue:        bb.2.firstiter.stage0.bottom
...
  - Loop:            bb.4.steady.stage0.inner.for.body
  - Prologue:        bb.3.steady.stage1.bottom.and.stage0.top
  - Epilogue:        bb.5.steady.stage0.bottom
```

A `lastiter.*` inner loop instead means the compiler used the default
mode. Like the default mode, peel-first duplicates the inner loop in
program memory, here for the first iteration.


## 10. Function Structure for Pipelining

### NOINLINE core, INLINE wrapper

See [Section 2, Pattern: inline wrapper + noinline core](#pattern-inline-wrapper--noinline-core)
for the full explanation of why `noinline` is required. In short:
LLVM does not support scoped restrict, so inlining a function
loses the `__restrict` guarantees on its parameters. When the same
buffer is passed for both load and store, this forces the pipeliner
to assume aliasing and prevents it from overlapping iterations.

The core function containing the hot loop must be `NOINLINE`. The
public API function should be a thin `INLINE` wrapper that casts
pointers and forwards them to the core.

## 11. Pointer Increment Patterns

### Post-increment vs indexed access
Post-increment addressing maps directly to AIE hardware addressing
modes, saving an instruction in the loop body:

```cpp
// BAD: indexed access -- requires separate address computation
aie::vector<bfloat16, 64> in_vec = aie::vector<bfloat16, 64>(ptrA[i]);
ptrB[i] = out_vec.to_native();
```

```cpp
// GOOD: post-increment -- maps to hardware postinc mode
aie::vector<bfloat16, 64> in_vec = aie::vector<bfloat16, 64>(*ptrA++);
*ptrB++ = out_vec.to_native();
```

### 2D/3D hardware iterators
AIE provides hardware address generators with 2D and 3D striding.
Use the iterator macros to leverage them:

```cpp
SETUP_ITR3D_COUNTERS(iterator)

// Inside the loop:
input_ptr = INCR_ITR3D_PARAM(input_ptr, iterator, params)
```

These macros use `add_3d_byte` / `add_2d_byte` intrinsics that map to
the hardware's multi-dimensional address generation unit. The hardware
handles wrap and stride in zero cycles.

### FIFO reads
For unaligned streaming access, use FIFO intrinsics:
```cpp
fifo_state_t fA;
fA.pos = 0;
aie::vector<bfloat16, 32> v0 = fifo_ld_pop(pInput, fA);
```
FIFO operations manage alignment internally and map to efficient
hardware primitives.


## 12. Vector Load/Store Alignment

Vector loads and stores require the address to be aligned to the
vector width. Misaligned accesses cause undefined behavior or
hardware exceptions.

### Alignment requirements
- 256-bit (32-byte) vectors: address must be 32-byte aligned
- 512-bit (64-byte) vectors: address must be 64-byte aligned
- 1024-bit (128-byte) vectors: address must be 128-byte aligned

### Ensuring alignment
- **Buffer allocation**: ADF buffers allocated via `adf::location`
  are naturally aligned. Stack-allocated vectors should use
  `alignas`:
  ```cpp
  alignas(64) int8_t local_buf[256];
  ```
- **Pointer arithmetic**: When using `byte_incr` or manual pointer
  offsets, ensure the increment preserves alignment. Incrementing by
  the vector width in bytes always preserves alignment if the base
  was aligned.
- **Parameter-driven offsets**: If a runtime parameter controls a
  pointer offset, verify the parameter is a multiple of the vector
  alignment. Misaligned offsets from parameters are a common source
  of hard-to-debug crashes.
- **FIFO reads**: FIFO intrinsics (`fifo_ld_pop`) handle unaligned
  access internally and are safe for arbitrary alignment.

### Diagnosing alignment issues
Misaligned vector accesses typically manifest as simulation hangs or
incorrect data (silent corruption). If a kernel produces wrong results
only for certain parameter combinations, check whether the failing
cases produce misaligned pointers.

## 13. Advanced Loop Optimization Techniques

### Prefer compiler pipelining over manual unrolling
Manual loop unrolling (duplicating the loop body N times, reducing the
trip count by N) increases code size and prevents the post-RA
pipeliner from working effectively. The pipeliner needs a single-body
loop to overlap iterations.

Instead of manual unrolling, use `min_iteration_count` with a minimum
equal to the former unroll factor, and let the compiler pipeline:

```cpp
// BAD: manual 8x unroll -- pipeliner cannot overlap iterations
for (int i = 0; i < count; i++) {
    vec1 = load_v<16>(in_ptr); INCR_ITR2D_PARAM(in_ptr, ...)
    vec2 = load_v<16>(in_ptr); INCR_ITR2D_PARAM(in_ptr, ...)
    // ... 6 more copies ...
    store_v(out_ptr, vec1); INCR_ITR2D_PARAM(out_ptr, ...)
    store_v(out_ptr, vec2); INCR_ITR2D_PARAM(out_ptr, ...)
    // ... 6 more copies ...
}

// GOOD: single body, pipelined -- compiler overlaps iterations
#pragma clang loop min_iteration_count(8)
for (int i = 0; i < count * 8; i++) {
    vec = load_v<16>(in_ptr); INCR_ITR2D_PARAM(in_ptr, ...)
    store_v(out_ptr, vec);    INCR_ITR2D_PARAM(out_ptr, ...)
}
```

Multiply the trip count by the former unroll factor and set
`min_iteration_count` to guarantee the compiler the new minimum.

### Avoid manually peeling the first iteration

A related anti-pattern is **hand-peeling the first loop iteration** --
pre-loading inputs and issuing the first computation *before* the loop, then
starting the loop at the second iteration. This steals iterations from the
pipeliner, which is the toolchain's expert at loop peeling: it already
constructs an optimal prologue and decides how many iterations to peel.
Hand-peeling cannot lower the achieved II and only takes that decision away
from the component best equipped to make it.

Prefer a single loop from `i = 0` with pre-zeroed accumulators. Seeding an
accumulator with `zero + first_product` is numerically identical to the
peeled version, so no correctness is lost:

```cpp
// BAD: first iteration peeled before the loop, which starts at i = 1.
acc = first_product(...);                       // duplicated body
for (unsigned i = 1; i < n; ++i) acc = mac(acc, ...);

// GOOD: single body from i = 0, accumulator pre-zeroed.
acc = aie::zeros<...>();
for (unsigned i = 0; i < n; ++i) acc = mac(acc, ...);
```

**Exception -- deliberate peeling in nested loops.** When an inner
software-pipelined loop's prologue/epilogue is too short to hide a
long-latency instruction in the *outer* loop, peeling a few inner iterations
up into the outer loop lets them run in parallel with that outer-loop latency.
This is a deliberate scheduling trade, not accidental duplication -- justify it
with a measured II/latency improvement (Section 15), since the default guidance
above still holds for the common single-loop case. When the outer-loop latency
comes from the loads that feed the inner loop, try outer loop pipelining first
(see [Section 9](#9-outer-loop-pipelining)): it overlaps those loads with the
end of the previous outer iteration without changing the source.

### unroll_count for controlled unrolling
When the loop body is too small for the pipeliner to fill all VLIW
slots, controlled unrolling can help by giving the pipeliner a larger
loop body to schedule. Use `unroll_count(N)` together with a minimum
trip count:

```cpp
#pragma clang loop unroll_count(2) min_iteration_count(4)
for (int w = 0; w < w_loop_cnt; w++) {
    // The compiler unrolls 2x, then pipelines the unrolled body
}
```

This is different from manual unrolling: the compiler still sees a
loop and can pipeline the unrolled body. The trip count does not
change (the compiler adjusts internally).

### Minimize type conversion chains
Type conversion chains that bounce through intermediate types add
instructions to the loop body, increasing II. Use the most direct
conversion available:

```cpp
// BAD: int8 -> acc32 -> int32 -> float -> accfloat -> bfloat16
//   5 conversion steps, each adding instructions to the loop body
aie::vector<int8, 16> in_int8 = *it_input++;
aie::accum<acc32, 16> in_acc32;
in_acc32.template from_vector(in_int8);
aie::vector<int32, 16> in_int32 = in_acc32.to_vector<int32>();
aie::vector<float, 16> in_float = aie::to_float(in_int32, shift);
aie::accum<accfloat, 16> in_accfloat;
in_accfloat.template from_vector(in_float);
auto result = in_accfloat.to_vector<bfloat16>();

// GOOD: int8 -> float -> bfloat16
//   2 conversion steps using direct API
aie::vector<int8, 16> in_int8 = *it_input++;
aie::vector<float, 16> in_float = aie::to_float(in_int8, shift);
auto result = aie::accum<accfloat, 16>(in_float).to_vector<bfloat16>();
```

Check the AIE API documentation for direct conversion functions
(`aie::to_float`, `aie::exp2`, etc.) before writing multi-step
conversion chains.

### Stay in the native data type
When processing data that will be converted later, delay the
conversion and operate in the native type as long as possible. This
reduces the number of instructions in the loop body:

```cpp
// BAD: convert int8 -> float for max reduction
//   float max is more expensive, and conversion adds instructions
for (int i = 0; i < elem_iters; i++) {
    aie::vector<int8, 16> in_int8 = *input_max++;
    // ... 5-step conversion to bfloat16 ...
    max_vec = aie::max(max_vec, converted_vec);
}

// GOOD: find max directly in int8 domain
aie::vector<int8, 16> max_vec_int8 = aie::broadcast<int8, 16>((int8)-128);
#pragma clang loop min_iteration_count(4)
for (int i = 0; i < elem_iters; i++) {
    aie::vector<int8, 16> in_int8 = *input_max++;
    max_vec_int8 = aie::max(max_vec_int8, in_int8);
}
int8 max_value = aie::reduce_max(max_vec_int8);
// Convert only the final scalar result
```

### Early exit for zero-trip-count loops
Always guard loops that may have zero iterations:

```cpp
// GOOD: skip all setup when nothing to do
if (param.trim_loops == 0)
    return;
// ... iterator setup ...
#pragma clang loop min_iteration_count(8)
for (int i = 0; i < param.trim_loops * 8; i++) { ... }
```

This avoids unnecessary prologue/epilogue execution and simplifies
the compiler's analysis.


## 14. Coding for Peano

### Template argument deduction
`aie::concat` accepts a tuple of vectors, but when
`std::make_tuple` deduces its template arguments from
expressions like `shuffle(...)`, Clang may infer a
different type than `aie::concat` expects (e.g., a native
vector type instead of `aie::vector`), causing overload
resolution to fail. Specifying the tuple element types
explicitly avoids this:

```cpp
// BAD: implicit template args -- may fail to compile on Peano
auto result = aie::concat(std::make_tuple(
    shuffle(v0, v1, T16_4x16_lo),
    shuffle(v0, v1, T16_4x16_hi)));

```

```cpp
// GOOD: explicit template types -- compiles cleanly on Peano
auto result = aie::concat(
    std::make_tuple<aie::vector<bfloat16, 32>,
                    aie::vector<bfloat16, 32>>(
        shuffle(v0, v1, T16_4x16_lo),
        shuffle(v0, v1, T16_4x16_hi)));
```

### DM bank syntax
Always use `__aie_dm_resource_*` qualifiers for memory bank
annotations:

```cpp
v128mx6_unaligned __aie_dm_resource_bd *pW = ...;
v16accfloat __aie_dm_resource_b *pB = ...;
```


## 15. Reading Optimization Hints (Remarks and Warnings)

Optimization remarks and warnings are the primary tool for evaluating
how well the compiler pipelined a loop and for diagnosing performance
issues. They report the achieved II, stage count, prologue/epilogue
cost, and whether a loop became a zero-overhead loop, and they flag
missed opportunities the compiler could not act on (e.g. a load
without a memory-bank annotation).

The AIE backend exposes this information through two channels:

- **Remarks channel**: structured records emitted by AIE backend
  passes (`pipeliner`, `postpipeliner`, `aie-hardware-loops`,
  `aie-asm-printer`, `aie-multi-slot-pseudo`). Each remark has a kind:
  applied (`Passed`), missed opportunity (`Missed`), or informational
  (`Analysis`). Remarks are off by default -- they only appear when
  a corresponding `-Rpass*` / `-pass-remarks*` flag is given, or via
  the YAML optimization record.
- **Warnings channel**: diagnostics that always reach the build log
  without any remark flag. Two sources matter for kernel authors:
  the default-on `-Wpass-failed` warnings for dropped IR-level
  pragmas, and the AIE backend's own `WithColor::warning` calls
  (currently the multi-slot materializer's missing-memory-bank
  warning).

The remaining subsections cover the existing llc / YAML workflow
first, then the clang-driven view, then the warnings channel, and
finally the new `aie-multi-slot-pseudo` missing-memory-bank hint.

### Enabling remarks
Pass these flags to `llc` (or via the build system's compiler flags):

```bash
# Write all remarks to stdout (common for piping into FileCheck)
llc -pass-remarks-output=- \
    -pass-remarks-filter='pipeliner|aie-hardware-loops|aie-asm-printer' \
    -mtriple=aie2p input.ll -o output.s

# Write to a YAML file for offline analysis
llc -pass-remarks-output=remarks.yaml \
    -pass-remarks-filter='pipeliner|aie-hardware-loops|aie-asm-printer' \
    -mtriple=aie2p input.ll -o output.s
```

### Pipeliner remarks
Every single-block loop gets a `!Passed` remark under the `pipeliner`
pass name, whether or not it was software-pipelined. The `Pipeliner`
field says which scheduler handled it: `postpipeliner`,
`prepipeliner`, or `loop-aware` (not pipelined; `NS` is 1 and `II` is
the unpipelined body length). Enable with `-Rpass=pipeliner` (clang)
or `-pass-remarks=pipeliner` (llc).

```yaml
--- !Passed
Pass:            pipeliner
Name:            schedule
Function:        foo
Args:
  - String:          Schedule found
  - Pipeliner:       postpipeliner     # which scheduler handled the loop
  - II:              '18'              # Initiation interval
  - NS:              '2'               # Number of pipeline stages
  - Loop:            for.body          # The loop basic block
  - Prologue:        entry             # Block where prologue was inserted
  - PrologueBundles: '18'             # VLIW bundles in the prologue
  - Epilogue:        ''                # Block where epilogue was inserted
  - EpilogueBundles: '9'              # VLIW bundles in the epilogue
...
```

**Fields explained:**
- **Pipeliner**: Which scheduler produced the schedule
  (`postpipeliner`, `prepipeliner`, or `loop-aware`).
- **II**: Cycles between starting consecutive iterations. Lower = better.
  This is the most important number for throughput. For a
  `loop-aware` remark, II is the unpipelined body length.
- **NS**: Number of overlapping iterations in flight. More stages =
  more overlap, but also more prologue/epilogue overhead and higher
  register pressure. `NS: 1` with `Pipeliner: loop-aware` means the
  loop was not pipelined.
- **Loop**: The basic block that contains the pipelined kernel.
- **Prologue / PrologueBundles**: Where the prologue (pipeline ramp-up)
  was placed and how many VLIW bundles it costs. This is one-time
  setup overhead before the loop enters steady state.
- **Epilogue / EpilogueBundles**: Where the epilogue (pipeline drain)
  was placed and how many VLIW bundles it costs.

**If pipelining fails**, the loop still gets a `!Passed` remark with
`Pipeliner: loop-aware` and `NS: 1`. Common causes of that outcome:
- Minimum trip count too low for the stage count (add
  `min_iteration_count`)
- Resource MII above the largest II the post-RA pipeliner tries (reported
  under `-Rpass-missed=postpipeliner`), or no schedule within its II
  search (see [Key concepts](#key-concepts))
- Resource conflicts that prevent any valid II
- Register pressure too high (loop body too complex)

### Evaluating pipeline quality
Use the remark fields to compute the total cycle cost of the loop:

```
total_cycles = PrologueBundles + (trip_count * II) + EpilogueBundles
```

For high trip counts, the prologue and epilogue are amortized and II
dominates. For small trip counts, the overhead matters more.

**Is my II good?** Compare the achieved II against the Minimum
Initiation Interval (MII):
- **Resource MII**: Count the bottleneck resource. For example, if the
  loop body needs 8 loads and the architecture has 2 load ports,
  Resource MII >= 4.
- **Recurrence MII**: Determined by feedback chains (e.g., accumulator
  dependency loops).
- **MII** = max(Resource MII, Recurrence MII).
- An achieved II equal to MII is optimal. II = MII + 1 or +2 is
  typical. II >> MII suggests a scheduling bottleneck worth
  investigating.

**Is the prologue/epilogue cost acceptable?** Large prologue/epilogue
bundles indicate many pipeline stages. If the trip count is small, the
overhead may negate the pipelining benefit. Consider:
- Using loop versioning to avoid pipelining for low trip counts
- Reducing loop body complexity (fewer instructions per iteration)
- Checking if `min_iteration_count` accurately reflects the minimum
  trip count

### Hardware loop remarks
The `aie-hardware-loops` pass reports whether each loop was converted
to a zero-overhead loop (ZOL):

```yaml
--- !Analysis
Pass:            aie-hardware-loops
Name:            analysis
Function:        foo
Args:
  - LoopID:          '0'
  - BasicBlock:      for.body
  - Zero-Overhead-Loop: 'true'
```

ZOL conversion eliminates the branch instruction at the end of the
loop body, freeing a VLIW slot and removing the branch latency. This
is both a PM and a performance improvement.

The compiler generates a hardware loop whenever it can compute the trip
count, whether or not a minimum is declared. A loop opts out with
`#pragma clang loop hint(enable-aie-hardware-loops, 0)` (see [Turning
hardware loops off or on for one
loop](#turning-hardware-loops-off-or-on-for-one-loop)). When a minimum
of 1 or more is declared with `min_iteration_count`, the compiler also
removes the loop guard (the branch that skips the loop when the trip
count is zero), saving additional PM and cycles.

If `Zero-Overhead-Loop` is `false` or the remark is absent, the loop
uses a software branch. Common reasons ZOL conversion fails: the loop
has multiple exits, the trip count cannot be determined, the loop calls
a function, or the loop opted out with the hint.

### Assembly-level remarks
The `aie-asm-printer` pass reports the code size of each basic block:

```yaml
--- !Analysis
Pass:            aie-asm-printer
Name:            analysis
Function:        foo
Args:
  - BasicBlock:      for.body
  - BundleCount:     '4'
  - ByteCount:       '64'
```

- **BundleCount**: Number of VLIW bundles (one bundle = one cycle).
  For a pipelined loop, the BundleCount of the loop body equals II.
- **ByteCount**: Total instruction bytes. Useful for tracking program
  memory (PM) usage.

### Combining remarks for full picture
For a complete performance picture, enable all three remark passes and
read them together:

1. **aie-hardware-loops**: Is it a ZOL? (eliminates branch overhead)
2. **pipeliner**: What II / NS was achieved? Which scheduler
   (`Pipeliner` field) handled it? What is the prologue/epilogue cost?
3. **aie-asm-printer**: What is the BundleCount of each block?
   (confirms II and shows non-loop overhead)

Example workflow:
```bash
llc -pass-remarks-output=- \
    -pass-remarks-filter='pipeliner|aie-hardware-loops|aie-asm-printer' \
    -mtriple=aie2p my_kernel.ll -o my_kernel.s
```
Then grep for `!Passed` and check each loop's `Pipeliner` field and II.

### aiesim cycle-accurate verification
After optimizing, verify with cycle-accurate simulation:
```bash
make run XPART=<device> TARGET=aiesim
```
Check the cycle count report and compare with the theoretical optimum:
```
optimal_cycles = PrologueBundles + (trip_count * II) + EpilogueBundles
```
If the measured cycle count significantly exceeds this, look for
stalls caused by memory bank conflicts, lock contention, or DMA
latency that the remarks don't capture.


### Backend remark passes and how to view them

The AIE backend currently emits remarks from four passes. Each remark
has a kind -- `Passed` (transformation applied), `Missed` (missed
opportunity), or `Analysis` (informational) -- and is surfaced by a
matching flag: `-Rpass=`, `-Rpass-missed=`, or `-Rpass-analysis=` for
a clang kernel build, with the equivalent `-pass-remarks=`,
`-pass-remarks-missed=`, `-pass-remarks-analysis=` for `llc`. The
earlier subsections show the llc / YAML workflow; the same remarks
are reachable directly from a clang-driven kernel build using the
flags in the last column below.

| Pass                    | Name                     | Kind     | Reports                                                                | Flag to enable                            |
|-------------------------|--------------------------|----------|------------------------------------------------------------------------|-------------------------------------------|
| `pipeliner`             | `schedule`               | Passed   | II, NS, prologue/epilogue bundles; `Pipeliner` field names the scheduler | `-Rpass=pipeliner`                      |
| `postpipeliner`         | `VersionGuardUnpatched`  | Missed   | Versioned loop was pipelined but its runtime guard could not be patched | `-Rpass-missed=postpipeliner`            |
| `postpipeliner`         | `MaxIIExceeded`          | Missed   | Loop was not tried because its II search starts above `aie-postpipeliner-maxii` | `-Rpass-missed=postpipeliner`    |
| `aie-hardware-loops`    | `analysis`               | Analysis | Per-loop ZOL conversion result (`Zero-Overhead-Loop: true/false`)      | `-Rpass-analysis=aie-hardware-loops`      |
| `aie-asm-printer`       | `analysis`               | Analysis | Per-block `BundleCount` and `ByteCount`                                | `-Rpass-analysis=aie-asm-printer`         |
| `aie-multi-slot-pseudo` | `missing-memory-bank`    | Missed   | Load reached the multi-slot materializer without a DM bank annotation  | `-Rpass-missed=aie-multi-slot-pseudo`     |

A loop that was not software-pipelined still appears under
`-Rpass=pipeliner` with `Pipeliner: loop-aware` and `NS: 1`. The
`VersionGuardUnpatched` remark fires only when a versioned loop's
runtime guard could not be patched after pipelining.

For the YAML record (recommended for CI / postmortem analysis),
clang exposes `-fsave-optimization-record`,
`-foptimization-record-file=<path>`, and
`-foptimization-record-passes=<regex>`; these write the same YAML
format as `llc -pass-remarks-output=` documented earlier, and the
`-passes=` flag corresponds to `llc -pass-remarks-filter=`.

Recommended kernel-dev defaults:

```bash
clang ... \
  -Rpass=pipeliner \
  -Rpass-missed='postpipeliner|aie-multi-slot-pseudo' \
  -Rpass-analysis='aie-hardware-loops|aie-asm-printer'
```

### Warnings channel

Warnings reach the build log without any remark flag.

- **`-Wpass-failed`** (on by default): emitted by the IR-level
  optimizer when an explicitly requested transformation cannot be
  applied. This is what fires when a `#pragma clang loop` directive
  is dropped, e.g. `loop not vectorized: the optimizer was unable to
  perform the requested transformation; the transformation might be
  disabled or specified as part of an unsupported transformation
  ordering`. Treat any `-Wpass-failed` warning as evidence that a
  pragma was silently ignored.
- **AIE backend warnings via `WithColor::warning`**: the AIE backend
  also writes warnings directly to stderr, independent of `-Rpass*`
  and of `-Wpass-failed`. The first such warning in tree is the
  multi-slot materializer's missing-memory-bank warning, covered in
  the next subsection.

Note: the `postpipeliner` `VersionGuardUnpatched` Missed remark is
**only** on the remarks channel -- it does not warn by default. Use
`-Rpass-missed=postpipeliner` (or the YAML record) to see it.

### Missing memory bank annotations (`aie-multi-slot-pseudo`)

**What slot materialization does.** A multi-slot pseudo is a load
opcode that has not yet been bound to a specific issue slot. The
`aie-multi-slot-pseudo` pass picks a concrete slot-bound opcode for
each such load before the post-RA pipeliner runs. Picking the right
slot matters because two loads in the same VLIW bundle must use
different load slots, and each load slot has affinity to specific
memory banks. The materializer uses the load's DM bank annotation
to map it to a slot whose ports match that bank, so that consecutive
loads on different banks can issue in parallel.

**What this hint means.** It fires when the materializer encounters
a load whose pointer carries no DM bank annotation (see Section 3
for the qualifier list). It is a **missed-opportunity** hint, not a
functional failure: the materializer still picks a slot-bound opcode
for the load, but it has to fall back to a bank-blind heuristic. 
The chosen slot is often suboptimal
-- the load lands in the wrong slot and blocks the load ordering
the pipeliner would otherwise use, raising the achieved II.

What the kernel author sees:

- Always, on stderr (no flag required):
  ```
  warning: No memory bank assigned to load in function '<fn>',
  block '<bb>' at <file>:<line>:<col>: <MI dump>
  ```
- With `-Rpass-missed=aie-multi-slot-pseudo` (or in the YAML record),
  a `!Missed` remark anchored to the same debug location:
  ```yaml
  --- !Missed
  Pass:            aie-multi-slot-pseudo
  Name:            missing-memory-bank
  Function:        <fn>
  Args:
    - String: "No memory bank assigned to load in function '<fn>', block '<bb>' at <loc>"
  ```

How to fix: annotate the offending pointer with a DM bank qualifier
(`__aie_dm_resource_a` / `_b` / `_c` / `_d`) -- see Section 3 for
the qualifier list and parallel-access rules. If the load comes from
a helper or cast, check that the bank qualifier is preserved through
every intermediate pointer and is not stripped by a cast (the same
pitfall as Section 2 "Casting away restrict" applies to bank
qualifiers).

Ignoring the hint will not break the kernel, but the suboptimal slot
choice typically shows up later as a higher achieved II in the
`pipeliner` remark, or as a `BundleCount` that exceeds the resource
MII reported by `aie-asm-printer`.


## 16. Optimization Checklist

Use this checklist when writing or reviewing kernel code:

1. All pointer parameters use `__restrict` where they don't alias
2. No pointer casts strip `__restrict` or DM bank qualifiers
3. Core loop function is `NOINLINE`; public wrapper is `INLINE`
4. Innermost loop has `#pragma clang loop min_iteration_count(N)`
   with an accurate minimum trip count
5. `#pragma clang loop pipeline(disable)` is present on inner loops
   that should use the post-RA pipeliner
6. DM bank annotations match the data flow (inputs and outputs on
   different banks for parallel access)
7. Variable trip count loops use the `aie-loop-versioning` hint or
   manual if/else versioning
8. Post-increment addressing (`*ptr++`) preferred over indexed
   access (`ptr[i]`) in hot loops
9. Accumulator structs use and proper `alignas`
10. Optimization hints checked: achieved II compared with target and
    ZOL conversion confirmed for each pipelined inner loop; scan
    the build log for `-Wpass-failed` warnings and any
    `aie-multi-slot-pseudo` missing-memory-bank warnings, and review
    `-Rpass=pipeliner` output for each loop's `Pipeliner` field
11. Parameter structs passed by `__restrict` reference
12. `#pragma clang loop` directives used for trip counts, pipelining,
    unrolling, and per-loop hints
13. `std::make_tuple` uses explicit template types where type
    deduction is ambiguous
14. `#pragma clang loop hint(key, value)` used for per-loop compiler
    tuning when global defaults are suboptimal
15. Loop nests whose short inner loop waits on the outer loop's loads
    tried with `#pragma clang loop
    hint(aie-enable-outer-loop-pipelining, 1)` and
    `min_iteration_count(2)` on the outer loop, with `steady.*`
    blocks confirmed in the remarks
16. Outer loop pipelining enabled only where no outer iteration loads
    data that another outer iteration stores (in-place kernels work on
    a separate tile per outer iteration)
17. Loops with spill code in their body tried with `#pragma clang loop
    hint(aie-premisched-subtree-pressure, 1)`, with the spills gone and
    the loop's `BundleCount` not increased

## 17. Changes

- A declared minimum trip count of 0 or 1
  (`min_iteration_count(0)`, `min_iteration_count(1)`) no longer
  keeps a loop out of hardware loops. Use `#pragma clang loop
  hint(enable-aie-hardware-loops, 0)` for that instead; see
  [Turning hardware loops off or on for one
  loop](#turning-hardware-loops-off-or-on-for-one-loop).
- `#pragma clang loop
  hint(aie-outer-loop-pipelining-lean-stage0, 1)` no longer turns on
  speculation of the last outer iteration: the last iteration is now
  peeled, which costs program memory. Add `#pragma clang loop
  hint(aie-outer-loop-pipelining-speculative, 1)` to keep the
  previous code; see [Speculating the last
  iteration](#speculating-the-last-iteration).
- `AIE_LOOP_HINT(aie-outer-loop-pipelining-mode, first)` selects a new
  outer loop pipelining mode that defers the bottom block's stores to the
  next iteration and peels the first iteration; see [Peeling the first
  iteration instead](#peeling-the-first-iteration-instead).
- With outer loop pipelining, two stores that may write the same address
  are no longer reordered. Kernels without alias information on their
  output pointers may see less overlap between outer iterations; see
  [What you promise when enabling
  it](#what-you-promise-when-enabling-it).
