---
Title: Debate Round 1
Ticket: FILM-DEV-RTOS-002
Status: active
Topics:
    - rtos
DocType: reference
Intent: long-term
Owners: []
RelatedFiles: []
ExternalSources: []
Summary: "Pre-scheduler hang diagnosis: sleep_ms with masked IRQs?"
LastUpdated: 2025-11-16
---

# Debate Round 1: Pre-scheduler Hang Diagnosis

**Question:** Did we correctly diagnose the pre-scheduler hang as "sleep_ms with masked IRQs"? What's the evidence?

**Participants:** RTOS Pragmatist, Pico SDK Integrator, blink/main.c, SysTick/NVIC

## Pre-Debate Research

### Bisection Results
```bash
# Tested variants:
# 1. Baseline (hang): USE_PORT_ENABLE_AFTER_CREATE=OFF + USE_BUSY_WAIT=OFF
# 2. Enable IRQs (works): USE_PORT_ENABLE_AFTER_CREATE=ON + USE_BUSY_WAIT=OFF  
# 3. Busy wait (works): USE_PORT_ENABLE_AFTER_CREATE=OFF + USE_BUSY_WAIT=ON
# 4. Both (works): USE_PORT_ENABLE_AFTER_CREATE=ON + USE_BUSY_WAIT=ON

# Result: EITHER fix alone resolves the hang
```

### SDK sleep_ms Implementation
From pico-sdk/src/common/pico_time/time.c:
- `sleep_ms()` uses `best_effort_wfe_or_timeout()` which calls `__wfe()` (wait-for-event)
- WFE requires interrupts enabled to wake on timer expiry
- If PRIMASK=1 (interrupts masked), WFE never wakes → infinite hang

### Interrupt State After xTaskCreate
- FreeRTOS xTaskCreate does NOT modify interrupt state
- Pre-scheduler code runs with whatever PRIMASK state was set during init
- Pico SDK init leaves interrupts enabled by default, BUT...
- If any critical section was entered and not exited, PRIMASK could be masked

## Opening Statements

### RTOS Pragmatist
The bisection is crystal clear. We tested four variants and the hang only occurs when BOTH conditions are true: (1) interrupts not explicitly re-enabled after `xTaskCreate`, AND (2) using `sleep_ms` instead of `busy_wait_ms`. Either fix alone works. This proves the root cause: `sleep_ms` depends on interrupts being enabled, and something left them masked. The fix is simple: call `portENABLE_INTERRUPTS()` after `xTaskCreate` or use `busy_wait_ms` pre-scheduler. I prefer the latter—it's explicit about not depending on interrupt state before the scheduler runs.

### Pico SDK Integrator
I traced `sleep_ms` in the SDK—it uses `__wfe()` which absolutely requires interrupts enabled to wake on SysTick. The SDK assumes interrupts are enabled because that's the default after `stdio_init_all()`. But here's the subtlety: FreeRTOS's `xTaskCreate` doesn't touch PRIMASK, so if any prior code (even SDK init) entered a critical section and didn't exit cleanly, PRIMASK stays masked. The official pico-examples avoid this by never calling `sleep_ms` before `vTaskStartScheduler()`. They use `busy_wait_ms` or nothing. Our hang confirms: pre-scheduler `sleep_ms` is unsafe unless you explicitly verify interrupt state.

### blink/main.c
I'm the evidence. My pre-blink loop (lines 62-67) uses `sleep_ms(100)` ten times BEFORE `xTaskCreate`. That worked fine. But after `xTaskCreate` (line 70-77), if I use `sleep_ms` in the error-pattern loop (lines 86-95) without re-enabling interrupts, I hang. The LED stays high after the initial pre-blink. With `portENABLE_INTERRUPTS()` at line 81, or switching to `busy_wait_ms`, I blink correctly. The hang happens AFTER `xTaskCreate` returns successfully (no pdPASS error), so it's not a task-creation failure—it's the post-create code path hitting masked interrupts + `sleep_ms`.

### SysTick/NVIC
From a hardware perspective: `__wfe()` (wait-for-event) puts the core into a low-power state until an event or interrupt wakes it. If PRIMASK=1, interrupts are globally masked at the core level—they still pend in the NVIC, but the core never services them, so no event fires, and WFE never exits. This is ARM Cortex-M0+ behavior, not FreeRTOS-specific. The SysTick timer keeps ticking and setting the pending bit, but with PRIMASK=1, the core ignores it. The only way out is an NMI or reset. Your bisection proves this: enabling interrupts (PRIMASK=0) or avoiding WFE (busy_wait) both work.

## Rebuttals

### RTOS Pragmatist
SysTick/NVIC's hardware explanation confirms it. The question is: what masked interrupts in the first place? We never explicitly called `portDISABLE_INTERRUPTS()` before `xTaskCreate`. My guess: `xTaskCreate` internally uses critical sections (taskENTER_CRITICAL/taskEXIT_CRITICAL), and if there's a mismatch or if we're unlucky with timing, PRIMASK could be left masked. Regardless, the fix is defensive: always use `busy_wait_ms` pre-scheduler. It's self-documenting and doesn't rely on hidden state.

### Pico SDK Integrator
I agree with Pragmatist's fix, but I want to clarify: `xTaskCreate` does use critical sections internally (to protect the task list), but it should always exit them cleanly. The real culprit might be that we're calling `xTaskCreate` before the scheduler starts, and FreeRTOS's critical-section nesting counter (`uxCriticalNesting`) might not be initialized yet. Looking at the port code, `uxCriticalNesting` is set to 0 in `xPortStartScheduler()` (line 229 of the custom port.c), NOT before. So if `xTaskCreate` increments/decrements it pre-scheduler, we could have undefined behavior. This is why official examples avoid complex SDK calls between `xTaskCreate` and `vTaskStartScheduler()`.

### blink/main.c
Pico SDK Integrator just identified something critical: if `uxCriticalNesting` isn't initialized until `xPortStartScheduler()`, then any critical section used by `xTaskCreate` is operating on uninitialized state (0xaaaaaaaa per line 100 of port.c). That could leave PRIMASK in an inconsistent state. The fix: either initialize `uxCriticalNesting` earlier, or avoid any code that depends on interrupt state between `xTaskCreate` and `vTaskStartScheduler()`. The latter is simpler and matches official examples.

### SysTick/NVIC
The `uxCriticalNesting` theory is plausible, but I want hard evidence. Check the disassembly: does `xTaskCreate` call `taskENTER_CRITICAL`? If yes, and if `uxCriticalNesting` is uninitialized, then `taskEXIT_CRITICAL` might not re-enable interrupts correctly. But even if that's not the issue, the conclusion stands: pre-scheduler code should not depend on interrupt state. Use `busy_wait_ms`.

## Moderator Summary

**Consensus:**
- Root cause confirmed: `sleep_ms` with masked interrupts causes infinite hang via `__wfe()` never waking.
- Bisection proves EITHER fix works: re-enable interrupts after `xTaskCreate` OR use `busy_wait_ms`.

**Key insight:**
- `uxCriticalNesting` is initialized to 0xaaaaaaaa and only set to 0 in `xPortStartScheduler()`, so critical sections used by `xTaskCreate` may operate on uninitialized state, potentially leaving PRIMASK masked.

**Winning argument:**
- Pico SDK Integrator + blink/main.c: official examples avoid `sleep_ms` pre-scheduler entirely; this is the safest pattern.

**Decision:**
- **Policy: Use `busy_wait_ms` for all delays before `vTaskStartScheduler()`.**
- Optionally add `portENABLE_INTERRUPTS()` after `xTaskCreate` as defense-in-depth, but don't rely on it.

**Open questions:**
- Does `xTaskCreate` actually call `taskENTER_CRITICAL` pre-scheduler? (Check FreeRTOS source.)
- Should we initialize `uxCriticalNesting` earlier in `main()`? (Risky; could break port assumptions.)
