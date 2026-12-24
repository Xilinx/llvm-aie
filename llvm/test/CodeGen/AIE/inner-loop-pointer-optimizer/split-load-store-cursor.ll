; This file is licensed under the Apache License v2.0 with LLVM Exceptions.
; See https://llvm.org/LICENSE.txt for license information.
; SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
;
; (c) Copyright 2026 Advanced Micro Devices, Inc. or its affiliates
;
; RUN: llc -mtriple=aie2p -O2 \
; RUN:     -stop-after=aie-inner-loop-pointer-optimizer \
; RUN:     -o - %s 2>&1 | FileCheck %s
; RUN: llc -mtriple=aie2ps -O2 \
; RUN:     -stop-after=aie-inner-loop-pointer-optimizer \
; RUN:     -o - %s 2>&1 | FileCheck %s
; RUN: llc -mtriple=aie2ps -O2 \
; RUN:     -aie-enable-load-store-cursor-split=false \
; RUN:     -stop-after=aie-inner-loop-pointer-optimizer \
; RUN:     -o - %s 2>&1 | FileCheck %s --check-prefix=OFF
; RUN: llc -mtriple=aie2ps -O2 \
; RUN:     -aie-ilpo-max-cursor-splits=1 \
; RUN:     -stop-after=aie-inner-loop-pointer-optimizer \
; RUN:     -o - %s 2>&1 | FileCheck %s --check-prefix=CAP
;
; In-place loops where one pointer PHI is the address of a load and of a store
; whose value depends on that load. With a single cursor, the load
; post-increments the pointer while the store still needs the old value, so
; a pointer copy is needed every iteration. That copy and the load-to-store
; data latency form a loop-carried recurrence that blocks pipelining.
; The stores get their own pointer PHI (.st) advancing by the same stride.

; Same address for the load and the store.
; OFF-LABEL: define void @inplace_same_address
; OFF-NOT:     %p.st
; OFF:         store <16 x i32> %r, ptr %p, align 64
; CHECK-LABEL: define void @inplace_same_address
; CHECK:       loop:
; CHECK-NEXT:    %p = phi ptr [ %buf, %entry ], [ %p.next, %loop ]
; CHECK-NEXT:    %p.st = phi ptr [ %buf, %entry ], [ %p.next.st, %loop ]
; CHECK-NEXT:    %i = phi i32 [ 0, %entry ], [ %i.next, %loop ]
; CHECK-NEXT:    %v = load <16 x i32>, ptr %p, align 64
; CHECK-NEXT:    %p.next = getelementptr inbounds i8, ptr %p, i20 64
; CHECK-NEXT:    %r = add <16 x i32> %v, %c
; CHECK-NEXT:    store <16 x i32> %r, ptr %p.st, align 64
; CHECK-NEXT:    %i.next = add nuw i32 %i, 1
; CHECK-NEXT:    %cond = icmp ult i32 %i.next, %n
; CHECK-NEXT:    %p.next.st = getelementptr inbounds i8, ptr %p.st, i20 64
; CHECK-NEXT:    br i1 %cond, label %loop, label %exit
define void @inplace_same_address(ptr %buf, i32 %n, <16 x i32> %c) {
entry:
  br label %loop

loop:
  %p = phi ptr [ %buf, %entry ], [ %p.next, %loop ]
  %i = phi i32 [ 0, %entry ], [ %i.next, %loop ]
  %v = load <16 x i32>, ptr %p, align 64
  %p.next = getelementptr inbounds i8, ptr %p, i20 64
  %r = add <16 x i32> %v, %c
  store <16 x i32> %r, ptr %p, align 64
  %i.next = add nuw i32 %i, 1
  %cond = icmp ult i32 %i.next, %n
  br i1 %cond, label %loop, label %exit

exit:
  ret void
}

; The load and the store reach the cursor through addrspacecasts to different
; address spaces.
; CHECK-LABEL: define void @inplace_addrspacecast
; CHECK:       loop:
; CHECK-NEXT:    %p = phi ptr [ %buf, %entry ], [ %p.next, %loop ]
; CHECK-NEXT:    %p.st = phi ptr [ %buf, %entry ], [ %p.next.st, %loop ]
; CHECK-NEXT:    %i = phi i32 [ 0, %entry ], [ %i.next, %loop ]
; CHECK-NEXT:    %out.st = addrspacecast ptr %p.st to ptr addrspace(6)
; CHECK-NEXT:    %in = addrspacecast ptr %p to ptr addrspace(5)
; CHECK-NEXT:    %v = load <16 x i32>, ptr addrspace(5) %in, align 64
; CHECK-NEXT:    %p.next = getelementptr i8, ptr %p, i20 64
; CHECK-NEXT:    %r = add <16 x i32> %v, %c
; CHECK-NEXT:    store <16 x i32> %r, ptr addrspace(6) %out.st, align 64
; CHECK-NEXT:    %i.next = add nuw i32 %i, 1
; CHECK-NEXT:    %cond = icmp ult i32 %i.next, %n
; CHECK-NEXT:    %p.next.st = getelementptr i8, ptr %p.st, i20 64
; CHECK-NEXT:    br i1 %cond, label %loop, label %exit
define void @inplace_addrspacecast(ptr %buf, i32 %n, <16 x i32> %c) {
entry:
  br label %loop

loop:
  %p = phi ptr [ %buf, %entry ], [ %p.next, %loop ]
  %i = phi i32 [ 0, %entry ], [ %i.next, %loop ]
  %out = addrspacecast ptr %p to ptr addrspace(6)
  %in = addrspacecast ptr %p to ptr addrspace(5)
  %v = load <16 x i32>, ptr addrspace(5) %in, align 64
  %p.next = getelementptr i8, ptr %p, i20 64
  %r = add <16 x i32> %v, %c
  store <16 x i32> %r, ptr addrspace(6) %out, align 64
  %i.next = add nuw i32 %i, 1
  %cond = icmp ult i32 %i.next, %n
  br i1 %cond, label %loop, label %exit

exit:
  ret void
}

; Two vectors per iteration: the cursor has a constant-offset GEP chain that
; both the loads and the stores go through.
; CHECK-LABEL: define void @inplace_offset_chain
; CHECK:       loop:
; CHECK-NEXT:    %p = phi ptr [ %buf, %entry ], [ %p.next, %loop ]
; CHECK-NEXT:    %p.st = phi ptr [ %buf, %entry ], [ %p.next.st, %loop ]
; CHECK-NEXT:    %i = phi i32 [ 0, %entry ], [ %i.next, %loop ]
; CHECK-NEXT:    %v0 = load <16 x i32>, ptr %p, align 64
; CHECK-NEXT:    %p.hi = getelementptr inbounds i8, ptr %p, i20 64
; CHECK-NEXT:    %v1 = load <16 x i32>, ptr %p.hi, align 64
; CHECK-NEXT:    %p.next = getelementptr inbounds i8, ptr %p, i20 128
; CHECK-NEXT:    %r0 = add <16 x i32> %v0, %c
; CHECK-NEXT:    %r1 = add <16 x i32> %v1, %c
; CHECK-NEXT:    store <16 x i32> %r0, ptr %p.st, align 64
; CHECK-NEXT:    %p.hi.st = getelementptr inbounds i8, ptr %p.st, i20 64
; CHECK-NEXT:    store <16 x i32> %r1, ptr %p.hi.st, align 64
; CHECK-NEXT:    %i.next = add nuw i32 %i, 1
; CHECK-NEXT:    %cond = icmp ult i32 %i.next, %n
; CHECK-NEXT:    %p.next.st = getelementptr inbounds i8, ptr %p.st, i20 128
; CHECK-NEXT:    br i1 %cond, label %loop, label %exit
define void @inplace_offset_chain(ptr %buf, i32 %n, <16 x i32> %c) {
entry:
  br label %loop

loop:
  %p = phi ptr [ %buf, %entry ], [ %p.next, %loop ]
  %i = phi i32 [ 0, %entry ], [ %i.next, %loop ]
  %p.hi = getelementptr inbounds i8, ptr %p, i20 64
  %v0 = load <16 x i32>, ptr %p, align 64
  %v1 = load <16 x i32>, ptr %p.hi, align 64
  %p.next = getelementptr inbounds i8, ptr %p, i20 128
  %r0 = add <16 x i32> %v0, %c
  %r1 = add <16 x i32> %v1, %c
  store <16 x i32> %r0, ptr %p, align 64
  store <16 x i32> %r1, ptr %p.hi, align 64
  %i.next = add nuw i32 %i, 1
  %cond = icmp ult i32 %i.next, %n
  br i1 %cond, label %loop, label %exit

exit:
  ret void
}

; Loop-invariant (non-constant) stride.
; CHECK-LABEL: define void @inplace_invariant_stride
; CHECK:       loop:
; CHECK-NEXT:    %p = phi ptr [ %buf, %entry ], [ %p.next, %loop ]
; CHECK-NEXT:    %p.st = phi ptr [ %buf, %entry ], [ %p.next.st, %loop ]
; CHECK-NEXT:    %i = phi i32 [ 0, %entry ], [ %i.next, %loop ]
; CHECK-NEXT:    %v = load <16 x i32>, ptr %p, align 64
; CHECK-NEXT:    %p.next = getelementptr inbounds i8, ptr %p, i20 %stride
; CHECK-NEXT:    %r = add <16 x i32> %v, %c
; CHECK-NEXT:    store <16 x i32> %r, ptr %p.st, align 64
; CHECK-NEXT:    %i.next = add nuw i32 %i, 1
; CHECK-NEXT:    %cond = icmp ult i32 %i.next, %n
; CHECK-NEXT:    %p.next.st = getelementptr inbounds i8, ptr %p.st, i20 %stride
; CHECK-NEXT:    br i1 %cond, label %loop, label %exit
define void @inplace_invariant_stride(ptr %buf, i32 %n, i20 %stride,
                                      <16 x i32> %c) {
entry:
  br label %loop

loop:
  %p = phi ptr [ %buf, %entry ], [ %p.next, %loop ]
  %i = phi i32 [ 0, %entry ], [ %i.next, %loop ]
  %v = load <16 x i32>, ptr %p, align 64
  %p.next = getelementptr inbounds i8, ptr %p, i20 %stride
  %r = add <16 x i32> %v, %c
  store <16 x i32> %r, ptr %p, align 64
  %i.next = add nuw i32 %i, 1
  %cond = icmp ult i32 %i.next, %n
  br i1 %cond, label %loop, label %exit

exit:
  ret void
}

; Negative: the cursor only feeds loads.
; CHECK-LABEL: define void @loads_only
; CHECK:       loop:
; CHECK-NEXT:    %p = phi ptr [ %buf, %entry ], [ %p.next, %loop ]
; CHECK-NEXT:    %acc = phi <16 x i32> [ zeroinitializer, %entry ], [ %acc.next, %loop ]
; CHECK-NEXT:    %i = phi i32 [ 0, %entry ], [ %i.next, %loop ]
; CHECK-NEXT:    %v = load <16 x i32>, ptr %p, align 64
; CHECK-NEXT:    %p.next = getelementptr inbounds i8, ptr %p, i20 64
; CHECK-NEXT:    %acc.next = add <16 x i32> %acc, %v
; CHECK-NEXT:    %i.next = add nuw i32 %i, 1
; CHECK-NEXT:    %cond = icmp ult i32 %i.next, %n
; CHECK-NEXT:    br i1 %cond, label %loop, label %exit
define void @loads_only(ptr %buf, ptr %res, i32 %n) {
entry:
  br label %loop

loop:
  %p = phi ptr [ %buf, %entry ], [ %p.next, %loop ]
  %acc = phi <16 x i32> [ zeroinitializer, %entry ], [ %acc.next, %loop ]
  %i = phi i32 [ 0, %entry ], [ %i.next, %loop ]
  %v = load <16 x i32>, ptr %p, align 64
  %p.next = getelementptr inbounds i8, ptr %p, i20 64
  %acc.next = add <16 x i32> %acc, %v
  %i.next = add nuw i32 %i, 1
  %cond = icmp ult i32 %i.next, %n
  br i1 %cond, label %loop, label %exit

exit:
  store <16 x i32> %acc.next, ptr %res, align 64
  ret void
}

; Negative: the stored value does not depend on a load through the cursor, so
; the store does not wait for the load and no recurrence is formed.
; CHECK-LABEL: define void @store_independent_of_load
; CHECK:       loop:
; CHECK-NEXT:    %p = phi ptr [ %buf, %entry ], [ %p.next, %loop ]
; CHECK-NEXT:    %acc = phi <16 x i32> [ zeroinitializer, %entry ], [ %acc.next, %loop ]
; CHECK-NEXT:    %i = phi i32 [ 0, %entry ], [ %i.next, %loop ]
; CHECK-NEXT:    %v = load <16 x i32>, ptr %p, align 64
; CHECK-NEXT:    %acc.next = add <16 x i32> %acc, %v
; CHECK-NEXT:    store <16 x i32> %c, ptr %p, align 64
; CHECK-NEXT:    %p.next = getelementptr inbounds i8, ptr %p, i20 64
; CHECK-NEXT:    %i.next = add nuw i32 %i, 1
; CHECK-NEXT:    %cond = icmp ult i32 %i.next, %n
; CHECK-NEXT:    br i1 %cond, label %loop, label %exit
define void @store_independent_of_load(ptr %buf, ptr %res, i32 %n,
                                       <16 x i32> %c) {
entry:
  br label %loop

loop:
  %p = phi ptr [ %buf, %entry ], [ %p.next, %loop ]
  %acc = phi <16 x i32> [ zeroinitializer, %entry ], [ %acc.next, %loop ]
  %i = phi i32 [ 0, %entry ], [ %i.next, %loop ]
  %v = load <16 x i32>, ptr %p, align 64
  %p.next = getelementptr inbounds i8, ptr %p, i20 64
  %acc.next = add <16 x i32> %acc, %v
  store <16 x i32> %c, ptr %p, align 64
  %i.next = add nuw i32 %i, 1
  %cond = icmp ult i32 %i.next, %n
  br i1 %cond, label %loop, label %exit

exit:
  store <16 x i32> %acc.next, ptr %res, align 64
  ret void
}

; Negative: the stored value depends on the previous iteration's load only
; (through a PHI), so it is available at the start of the iteration.
; CHECK-LABEL: define void @store_depends_on_previous_load
; CHECK:       loop:
; CHECK-NEXT:    %p = phi ptr [ %buf, %entry ], [ %p.next, %loop ]
; CHECK-NEXT:    %prev = phi <16 x i32> [ zeroinitializer, %entry ], [ %v, %loop ]
; CHECK-NEXT:    %i = phi i32 [ 0, %entry ], [ %i.next, %loop ]
; CHECK-NEXT:    %v = load <16 x i32>, ptr %p, align 64
; CHECK-NEXT:    store <16 x i32> %prev, ptr %p, align 64
; CHECK-NEXT:    %p.next = getelementptr inbounds i8, ptr %p, i20 64
; CHECK-NEXT:    %i.next = add nuw i32 %i, 1
; CHECK-NEXT:    %cond = icmp ult i32 %i.next, %n
; CHECK-NEXT:    br i1 %cond, label %loop, label %exit
define void @store_depends_on_previous_load(ptr %buf, i32 %n) {
entry:
  br label %loop

loop:
  %p = phi ptr [ %buf, %entry ], [ %p.next, %loop ]
  %prev = phi <16 x i32> [ zeroinitializer, %entry ], [ %v, %loop ]
  %i = phi i32 [ 0, %entry ], [ %i.next, %loop ]
  %v = load <16 x i32>, ptr %p, align 64
  %p.next = getelementptr inbounds i8, ptr %p, i20 64
  store <16 x i32> %prev, ptr %p, align 64
  %i.next = add nuw i32 %i, 1
  %cond = icmp ult i32 %i.next, %n
  br i1 %cond, label %loop, label %exit

exit:
  ret void
}

; Negative: the cursor is stored to itself, so it is both the address and the
; value of the same store. The user-tree validation rejects the value use.
; CHECK-LABEL: define void @cursor_stored_to_itself
; CHECK:       loop:
; CHECK-NEXT:    %p = phi ptr [ %buf, %entry ], [ %p.next, %loop ]
; CHECK-NEXT:    %i = phi i32 [ 0, %entry ], [ %i.next, %loop ]
; CHECK-NEXT:    %v = load <16 x i32>, ptr %p, align 64
; CHECK-NEXT:    %p.next = getelementptr inbounds i8, ptr %p, i20 128
; CHECK-NEXT:    %r = add <16 x i32> %v, %c
; CHECK-NEXT:    %p.hi = getelementptr inbounds i8, ptr %p, i20 64
; CHECK-NEXT:    store <16 x i32> %r, ptr %p.hi, align 64
; CHECK-NEXT:    store ptr %p, ptr %p, align 4
; CHECK-NEXT:    %i.next = add nuw i32 %i, 1
; CHECK-NEXT:    %cond = icmp ult i32 %i.next, %n
; CHECK-NEXT:    br i1 %cond, label %loop, label %exit
define void @cursor_stored_to_itself(ptr %buf, i32 %n, <16 x i32> %c) {
entry:
  br label %loop

loop:
  %p = phi ptr [ %buf, %entry ], [ %p.next, %loop ]
  %i = phi i32 [ 0, %entry ], [ %i.next, %loop ]
  %v = load <16 x i32>, ptr %p, align 64
  %p.next = getelementptr inbounds i8, ptr %p, i20 128
  %r = add <16 x i32> %v, %c
  %p.hi = getelementptr inbounds i8, ptr %p, i20 64
  store <16 x i32> %r, ptr %p.hi, align 64
  store ptr %p, ptr %p, align 4
  %i.next = add nuw i32 %i, 1
  %cond = icmp ult i32 %i.next, %n
  br i1 %cond, label %loop, label %exit

exit:
  ret void
}

; Negative: the cursor itself is stored as a value, which the user-tree
; validation rejects.
; CHECK-LABEL: define void @cursor_stored_as_value
; CHECK:       loop:
; CHECK-NEXT:    %p = phi ptr [ %buf, %entry ], [ %p.next, %loop ]
; CHECK-NEXT:    %i = phi i32 [ 0, %entry ], [ %i.next, %loop ]
; CHECK-NEXT:    %v = load <16 x i32>, ptr %p, align 64
; CHECK-NEXT:    %r = add <16 x i32> %v, %c
; CHECK-NEXT:    store <16 x i32> %r, ptr %p, align 64
; CHECK-NEXT:    %p.next = getelementptr inbounds i8, ptr %p, i20 64
; CHECK-NEXT:    store ptr %p, ptr %slot, align 4
; CHECK-NEXT:    %i.next = add nuw i32 %i, 1
; CHECK-NEXT:    %cond = icmp ult i32 %i.next, %n
; CHECK-NEXT:    br i1 %cond, label %loop, label %exit
define void @cursor_stored_as_value(ptr %buf, ptr %slot, i32 %n,
                                    <16 x i32> %c) {
entry:
  br label %loop

loop:
  %p = phi ptr [ %buf, %entry ], [ %p.next, %loop ]
  %i = phi i32 [ 0, %entry ], [ %i.next, %loop ]
  %v = load <16 x i32>, ptr %p, align 64
  %p.next = getelementptr inbounds i8, ptr %p, i20 64
  %r = add <16 x i32> %v, %c
  store <16 x i32> %r, ptr %p, align 64
  store ptr %p, ptr %slot, align 4
  %i.next = add nuw i32 %i, 1
  %cond = icmp ult i32 %i.next, %n
  br i1 %cond, label %loop, label %exit

exit:
  ret void
}

; Two in-place cursors in one loop. With -aie-ilpo-max-cursor-splits=1, only
; the first one is split.
; CAP-LABEL: define void @two_inplace_cursors
; CAP:         %pa.st = phi ptr
; CAP-NOT:     %pb.st
; CAP:         store <16 x i32> %s, ptr %pa.st, align 64
; CAP-NEXT:    store <16 x i32> %d, ptr %pb, align 64
; CHECK-LABEL: define void @two_inplace_cursors
; CHECK:       loop:
; CHECK-NEXT:    %pa = phi ptr [ %a, %entry ], [ %pa.next, %loop ]
; CHECK-NEXT:    %pa.st = phi ptr [ %a, %entry ], [ %pa.next.st, %loop ]
; CHECK-NEXT:    %pb = phi ptr [ %b, %entry ], [ %pb.next, %loop ]
; CHECK-NEXT:    %pb.st = phi ptr [ %b, %entry ], [ %pb.next.st, %loop ]
; CHECK-NEXT:    %i = phi i32 [ 0, %entry ], [ %i.next, %loop ]
; CHECK-NEXT:    %va = load <16 x i32>, ptr %pa, align 64
; CHECK-NEXT:    %vb = load <16 x i32>, ptr %pb, align 64
; CHECK-NEXT:    %pa.next = getelementptr inbounds i8, ptr %pa, i20 64
; CHECK-NEXT:    %pb.next = getelementptr inbounds i8, ptr %pb, i20 64
; CHECK-NEXT:    %s = add <16 x i32> %va, %vb
; CHECK-NEXT:    %d = sub <16 x i32> %va, %vb
; CHECK-NEXT:    store <16 x i32> %s, ptr %pa.st, align 64
; CHECK-NEXT:    store <16 x i32> %d, ptr %pb.st, align 64
; CHECK-NEXT:    %i.next = add nuw i32 %i, 1
; CHECK-NEXT:    %cond = icmp ult i32 %i.next, %n
; CHECK-NEXT:    %pa.next.st = getelementptr inbounds i8, ptr %pa.st, i20 64
; CHECK-NEXT:    %pb.next.st = getelementptr inbounds i8, ptr %pb.st, i20 64
; CHECK-NEXT:    br i1 %cond, label %loop, label %exit
define void @two_inplace_cursors(ptr %a, ptr %b, i32 %n) {
entry:
  br label %loop

loop:
  %pa = phi ptr [ %a, %entry ], [ %pa.next, %loop ]
  %pb = phi ptr [ %b, %entry ], [ %pb.next, %loop ]
  %i = phi i32 [ 0, %entry ], [ %i.next, %loop ]
  %va = load <16 x i32>, ptr %pa, align 64
  %vb = load <16 x i32>, ptr %pb, align 64
  %pa.next = getelementptr inbounds i8, ptr %pa, i20 64
  %pb.next = getelementptr inbounds i8, ptr %pb, i20 64
  %s = add <16 x i32> %va, %vb
  %d = sub <16 x i32> %va, %vb
  store <16 x i32> %s, ptr %pa, align 64
  store <16 x i32> %d, ptr %pb, align 64
  %i.next = add nuw i32 %i, 1
  %cond = icmp ult i32 %i.next, %n
  br i1 %cond, label %loop, label %exit

exit:
  ret void
}
