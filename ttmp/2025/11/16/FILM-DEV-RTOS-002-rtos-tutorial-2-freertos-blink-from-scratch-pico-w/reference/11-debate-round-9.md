---
Title: Debate Round 9
Ticket: FILM-DEV-RTOS-002
Status: active
Topics:
    - rtos
DocType: reference
Intent: long-term
Owners: []
RelatedFiles: []
ExternalSources: []
Summary: "CMake toggles for bisection"
LastUpdated: 2025-11-16
---

# Debate Round 9: CMake Toggles

**Question:** What CMake toggles should we keep for fast bisection (stack size, busy-wait, port enable, allocator)?

**Participants:** RTOS Pragmatist, FreeRTOS/CMakeLists.txt, Porting Architect

## Pre-Debate Research

### Current Toggles (in blink/CMakeLists.txt)
```cmake
# Optional build-time toggles
option(BLINK_STACK_WORDS "Task stack size in words" 512)
option(USE_PORT_ENABLE_AFTER_CREATE "Enable interrupts after xTaskCreate" ON)
option(USE_BUSY_WAIT "Use busy_wait_ms instead of sleep_ms" ON)
```

### Bisection Usage
- During debugging, we toggled these to isolate the pre-scheduler hang
- Rebuild time: ~10 seconds per variant
- Useful for reproducing issues or testing fixes

## Opening Statements

### RTOS Pragmatist
The toggles were invaluable during bisection, but now that we've identified the root cause, do we still need them? My answer: **remove them**. Here's why: the toggles add complexity (CMake options, preprocessor conditionals in main.c), and they create multiple build variants that we have to test. The winning config is clear: `busy_wait_ms` pre-scheduler, 512-word stack, no need for `portENABLE_INTERRUPTS()` (though it doesn't hurt). Let's bake those values into the code and simplify. If we need to bisect again in the future, we can add toggles back temporarily.

### FreeRTOS/CMakeLists.txt
I disagree. The toggles are cheap to maintain (3 lines in CMakeLists.txt, a few `#ifdef` blocks in main.c), and they provide flexibility for future debugging. For example, if we add a second task and it hangs, we can quickly test different stack sizes without editing code. Also, the toggles serve as documentation: they show what we tested and what worked. I say keep them, but mark the working values as defaults (which we already do: `USE_BUSY_WAIT=ON`, etc.).

### Porting Architect
I'm in the middle. Keep the stack size toggle (`BLINK_STACK_WORDS`) because stack sizing is task-specific and we might want to tune it. Remove the `USE_PORT_ENABLE_AFTER_CREATE` and `USE_BUSY_WAIT` toggles because the policy is now clear (Round 7): always use `busy_wait_ms` pre-scheduler. Those toggles were for bisection only, not for production. Keeping them implies there's still a choice, which is confusing.

## Rebuttals

### RTOS Pragmatist
Porting Architect's compromise is reasonable. Stack size is a legitimate tunable (different tasks need different stacks), so `BLINK_STACK_WORDS` stays. But `USE_BUSY_WAIT` and `USE_PORT_ENABLE_AFTER_CREATE` are bisection artifacts—they encode the bug we just fixed. Remove them and hard-code `busy_wait_ms`. If we need to bisect again, we can add a toggle in 30 seconds.

### FreeRTOS/CMakeLists.txt
I'll concede on `USE_BUSY_WAIT` and `USE_PORT_ENABLE_AFTER_CREATE`—they're not needed now that the policy is established. But I want to keep `BLINK_STACK_WORDS` and add one more toggle: `FREERTOS_HEAP_TYPE` (3 or 4), so we can easily switch allocators for testing. That's a legitimate build-time choice, not a bisection artifact.

### Porting Architect
Agreed on `FREERTOS_HEAP_TYPE`. It's useful for comparing heap_3 vs heap_4 performance or debugging heap issues. So final list: keep `BLINK_STACK_WORDS` and `FREERTOS_HEAP_TYPE`, remove the others.

## Moderator Summary

**Consensus:**
- Remove bisection-specific toggles (`USE_BUSY_WAIT`, `USE_PORT_ENABLE_AFTER_CREATE`) now that the policy is clear.
- Keep legitimate tunables (`BLINK_STACK_WORDS`, `FREERTOS_HEAP_TYPE`).

**Toggles to keep:**
1. `BLINK_STACK_WORDS` (default: 512) — task-specific tunable
2. `FREERTOS_HEAP_TYPE` (default: 4) — allocator choice (heap_3 or heap_4)

**Toggles to remove:**
1. `USE_PORT_ENABLE_AFTER_CREATE` — policy is now "always use busy_wait, no need to enable interrupts"
2. `USE_BUSY_WAIT` — policy is now "always use busy_wait pre-scheduler"

**Decision:**
- **Keep `BLINK_STACK_WORDS` and add `FREERTOS_HEAP_TYPE`.**
- **Remove `USE_BUSY_WAIT` and `USE_PORT_ENABLE_AFTER_CREATE`; hard-code `busy_wait_ms` pre-scheduler.**
- Document the removed toggles in the changelog as "bisection artifacts, no longer needed."

**Open questions:**
- Should we add a `FREERTOS_PORT_TYPE` toggle (upstream CM0 vs RP2040 custom)? (No; Round 3 decided on RP2040 custom port as the standard.)
