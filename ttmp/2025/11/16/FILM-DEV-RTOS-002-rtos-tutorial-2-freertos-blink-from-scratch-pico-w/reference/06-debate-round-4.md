---
Title: Debate Round 4
Ticket: FILM-DEV-RTOS-002
Status: active
Topics:
    - rtos
DocType: reference
Intent: long-term
Owners: []
RelatedFiles: []
ExternalSources: []
Summary: "Allocator choice: heap_3 vs heap_4"
LastUpdated: 2025-11-16
---

# Debate Round 4: Allocator Choice

**Question:** heap_3 (malloc wrapper) vs heap_4 (internal) for bring-up? Which minimizes confounders?

**Participants:** RTOS Pragmatist, Memory & Diagnostics Specialist, FreeRTOS/CMakeLists.txt

## Pre-Debate Research

### heap_3.c
- Wraps libc `malloc`/`free`
- No `configTOTAL_HEAP_SIZE` needed (uses system heap)
- Requires `configAPPLICATION_ALLOCATED_HEAP=1` or linker provides heap
- Used by: pico-freertos-sample

### heap_4.c
- Internal heap with best-fit algorithm
- Requires `configTOTAL_HEAP_SIZE` (e.g., 16-32KB)
- Static array `ucHeap[configTOTAL_HEAP_SIZE]` in .bss
- Used by: our current config, pico-examples (128KB)

### Sizing for One Blink Task
- Task TCB: ~100 bytes
- Task stack: 512 words = 2048 bytes
- Idle task TCB: ~100 bytes
- Idle task stack: 128 words = 512 bytes
- Total: ~2760 bytes minimum
- Our config: 32KB (plenty of headroom)

## Opening Statements

### RTOS Pragmatist
For bring-up, heap_3 is simpler: no heap sizing to tune, no risk of `configTOTAL_HEAP_SIZE` being too small. The pico-freertos-sample uses heap_3, and it works. The downside: heap_3 depends on libc malloc, which adds code size and has non-deterministic timing (fragmentation). For a blink testbed, that's fine. Once we're stable, we can switch to heap_4 with a tuned size. But for initial bring-up, heap_3 removes one variable.

### Memory & Diagnostics Specialist
I disagree. heap_4 with a generous size (32KB) is better for bring-up because it's deterministic and easier to instrument. With heap_4, we can call `xPortGetFreeHeapSize()` to check remaining heap at runtime and verify we're not close to exhaustion. With heap_3, we're at the mercy of libc malloc's internal state, which is opaque. Also, heap_4's `configUSE_MALLOC_FAILED_HOOK` works reliably; with heap_3, malloc failures might not trigger the hook if libc malloc has its own error handling. For diagnostics, heap_4 wins.

### FreeRTOS/CMakeLists.txt
From a build perspective, heap_3 is one line: `portable/MemMang/heap_3.c`. heap_4 is also one line: `portable/MemMang/heap_4.c`. The difference is in FreeRTOSConfig.h: heap_3 needs `configAPPLICATION_ALLOCATED_HEAP=1` (or 0 if linker provides heap), heap_4 needs `configTOTAL_HEAP_SIZE`. Both are trivial to configure. The real question: do we want deterministic internal heap (heap_4) or libc malloc (heap_3)? I lean toward heap_4 because it's self-contained—no dependency on libc malloc implementation.

## Rebuttals

### RTOS Pragmatist
Memory Specialist makes a good point about `xPortGetFreeHeapSize()`. That's valuable for debugging. But I'm concerned about sizing: if we set `configTOTAL_HEAP_SIZE` too small (e.g., 8KB), we'll hit malloc-failed hooks and waste time tuning. With heap_3, we just... don't worry about it. The system heap is large enough. That said, if we're confident 32KB is safe (and it is, given our calculation), then heap_4 is fine. I'll concede: use heap_4 with 32KB for bring-up, then tune down later if needed.

### Memory & Diagnostics Specialist
Exactly. 32KB is 10x our minimum requirement, so we have plenty of headroom. And if we enable `configUSE_MALLOC_FAILED_HOOK=1`, we'll catch any allocation failures immediately with an LED pattern. With heap_3, we might just crash silently if libc malloc returns NULL and we don't check it. heap_4 + malloc-failed hook is safer.

### FreeRTOS/CMakeLists.txt
Agreed. One more advantage of heap_4: it's portable across toolchains. Some embedded toolchains have minimal or broken libc malloc. heap_4 is pure FreeRTOS code, no libc dependency. For a Pico project, libc malloc is fine, but heap_4 is more robust long-term.

## Moderator Summary

**Consensus:**
- heap_4 with 32KB is better for bring-up: deterministic, instrumentable (`xPortGetFreeHeapSize`), and self-contained.
- heap_3 is simpler (no sizing) but less transparent and libc-dependent.

**Winning argument:**
- Memory Specialist: heap_4 + `xPortGetFreeHeapSize()` + malloc-failed hook provides better diagnostics.

**Decision:**
- **Use heap_4 with `configTOTAL_HEAP_SIZE=32*1024` for bring-up.**
- Enable `configUSE_MALLOC_FAILED_HOOK=1` and implement LED pattern.
- Later, tune down to 16KB or 8KB if memory is constrained.

**Open questions:**
- Should we add a "heap report" function that prints free heap via UART? (Defer to later; LED patterns sufficient for now.)
