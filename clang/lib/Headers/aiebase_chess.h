//===- aiebase_chess.h ------------------------------------------*- C++ -*-===//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2023-2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//

#ifndef __AIEBASE_CHESS_H
#define __AIEBASE_CHESS_H

#define __aie_copy(x) x
#define __aie_register(x)
#define __aie_register_keep()

#define chess_allocate(x)
#define chess_allow_redundant_reserved_register_writes
#define chess_assert(x) (void)x
#define chess_behave_as_fundamental_type
#define chess_clobbers(...)
#define chess_clobbers_add(...)
#define chess_clobbers_not(...)
#define chess_closed_jump_table
#define chess_const(x) __builtin_constant_p(x)
#define chess_copy(x) x
#define chess_cycle_count() ((unsigned long long)0)
#define chess_data_segment(...)
#define chess_direct
#define chess_dont_care(x)                                                     \
  __extension__({                                                              \
    x __dont_care;                                                             \
    __dont_care;                                                               \
  })
#define chess_dont_chain(x) (x)
#define chess_dont_warn_dead(x) (void)(x)
#define chess_duplicate(...) __VA_ARGS__
#define chess_error(x)
#define chess_exit(x)
#define chess_extra_options(x)
#define chess_flatten_loop
#define chess_frequent_else
#define chess_frequent_then
#define chess_gp_excluded
#define chess_guard(...)
#define chess_guard_else
#define chess_if_opt(...)
#define chess_inline_before_optimization __attribute__((always_inline))
#define chess_instrumentation
#define chess_keep_dead(x) (void)(x)
#define chess_keep_free_for_pipelining(x)
#define chess_keep_if
#define chess_keep_sw_loop
#define chess_keep_sw_loop2
#define chess_loop_count(x)
#define chess_loop_count_storage(...)
#define chess_loop_range(...)
#define chess_manifest(x) (__builtin_constant_p(x) && (!!(x)))
#define chess_manifest_or_native(x) chess_manifest(x)
#define chess_may_alias __attribute__((may_alias))
#define chess_memory_fence() ((void)0)
#define chess_message(x)
#define chess_modulo_scheduling_budget_ratio(x)
#define chess_native(x) (0)
#define chess_no_hw_loop
#define chess_no_jump_table
#define chess_no_loop_transforms
#define chess_no_prepare_for_pipelining
#define chess_no_unroll
#define chess_no_warn_pipelining
#define chess_no_warn_unroll
#define chess_no_zloop
#define chess_open_jump_table
#define chess_opt_out(x) x
#define chess_output
#define chess_peel_pipelined_loop(x)
#define chess_pipeline_adjust_preamble(x)
#define chess_pipeline_initiation_interval(x)
#define chess_pipeline_max_stage_count(x)
#define chess_pipeline_non_leaf_loop_solution(x)
#define chess_prepare_for_pipelining
#define chess_profile_begin()
#define chess_profile_end()
#define chess_property(x)
#define chess_protect(x) (x)
#define chess_protect_access
#define chess_redirect
#define chess_register
#define chess_report(x)
#define chess_require_pipelining(x)
#define chess_require_postamble
#define chess_restrict_no_overwrite __restrict
#define chess_restrict_no_read_back __restrict
#define chess_segment(...)
#define chess_separator()
#define chess_separator_scheduler(...)
#define chess_separator_scheduler_local()
#define chess_single_instruction_repeat
#define chess_stack
#define chess_stop()
#define chess_storage(...)
#define chess_string_segment(...)
#define chess_symbol(x) (0)
#define chess_tcl_break(x)
#define chess_text_segment(...)
#define chess_undefined(x) (0)
#define chess_unroll_loop(...)
#define chess_unroll_loop_assuming_multiple(x)
#define chess_unroll_loop_preamble
#define chess_used __attribute__((used))
#define chess_value_across_call(...)
#define chess_value_across_call_not(...)
#define chess_volatile volatile
#define chess_warning(x)
#define chess_weak __attribute__((weak))
#define clobbers(...)
#define clobbers_add(...)
#define clobbers_not(...)
#define property(x)
#define value_across_call(...)
#define value_across_call_not(...)

#endif // __AIEBASE_CHESS_H
