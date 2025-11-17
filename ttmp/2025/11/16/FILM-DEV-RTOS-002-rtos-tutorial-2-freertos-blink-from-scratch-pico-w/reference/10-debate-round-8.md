---
Title: Debate Round 8
Ticket: FILM-DEV-RTOS-002
Status: active
Topics:
    - rtos
DocType: reference
Intent: long-term
Owners: []
RelatedFiles: []
ExternalSources: []
Summary: "Diagnostics: hooks and LED traces"
LastUpdated: 2025-11-16
---

# Debate Round 8: Diagnostics

**Question:** Which hooks (overflow, malloc-failed) and LED traces (GP2/3/4) must be enabled for early fault detection?

**Participants:** Memory & Diagnostics Specialist, blink/main.c, SysTick/NVIC

## Pre-Debate Research

### Current Hooks (disabled)
```c
#define configCHECK_FOR_STACK_OVERFLOW     0
#define configUSE_MALLOC_FAILED_HOOK       0
```

### Available LED Pins
- GP2: Main blink LED (already used)
- GP3: Available (wired to debugger)
- GP4: Available (wired to debugger)

### Hook Overhead
- Stack overflow check (method 2): ~10-20 cycles per context switch
- Malloc-failed hook: Called only on allocation failure (zero overhead in success case)

## Opening Statements

### Memory & Diagnostics Specialist
We MUST enable both hooks during bring-up: `configCHECK_FOR_STACK_OVERFLOW=2` and `configUSE_MALLOC_FAILED_HOOK=1`. Stack overflow is the #1 cause of Heisenbugs in FreeRTOS—silent memory corruption that manifests as random crashes. Method 2 checks the stack high-water mark on every context switch; if it detects overflow, it calls `vApplicationStackOverflowHook` immediately. Malloc-failed hook catches heap exhaustion before it causes NULL pointer dereferences. Both hooks should blink a distinct LED pattern (e.g., 3 fast blinks for overflow, 5 fast blinks for malloc-failed) so we can diagnose failures without a debugger.

### blink/main.c
I already have a HardFault handler (lines 28-38) that blinks 4 fast blinks. I can add overflow and malloc-failed hooks with their own patterns. For LED traces, I propose:
- GP2: Main blink (500 ms on/off)
- GP3: Toggle before/after critical operations (e.g., before `xTaskCreate`, after `vTaskStartScheduler`)
- GP4: Toggle in HardFault/hooks to show we entered the handler

This gives us 3 independent trace channels. With a logic analyzer or oscilloscope, we can see exactly where the code is executing.

### SysTick/NVIC
From a hardware perspective, LED traces are invaluable. A HardFault can occur mid-instruction, and the debugger might not catch it (especially if the fault is in an ISR or during a context switch). LED patterns are the most reliable diagnostic because they're visible even if the debugger disconnects. I recommend: GP2 for main blink, GP3 for "heartbeat" (toggle every N ms to show the scheduler is running), GP4 for fault handlers. This way, if GP3 stops toggling, you know the scheduler hung.

## Rebuttals

### Memory & Diagnostics Specialist
SysTick/NVIC's heartbeat idea is excellent. I propose: in the blink task, toggle GP3 every 500 ms (same as the main blink). If GP3 stops toggling but GP2 keeps blinking, you know the blink task is still running but something else is wrong. If both stop, the scheduler hung. For GP4, use it exclusively in fault handlers (HardFault, overflow, malloc-failed). That way, if GP4 lights up, you know a fault occurred.

### blink/main.c
I like that. I'll add:
- GP3 toggle in the blink task (every 500 ms)
- GP4 set HIGH in HardFault, overflow, malloc-failed hooks (stays high to indicate fault)

This gives us clear diagnostics: GP2 blinks normally, GP3 heartbeats, GP4 indicates faults.

### SysTick/NVIC
One more thing: the overhead of toggling GPIOs is negligible (~5 cycles per toggle), so don't worry about performance. The diagnostic value far outweighs the cost. Enable the hooks and LED traces now, and leave them enabled even after bring-up. They're cheap insurance against regressions.

## Moderator Summary

**Consensus:**
- Enable `configCHECK_FOR_STACK_OVERFLOW=2` and `configUSE_MALLOC_FAILED_HOOK=1`.
- Implement hooks with distinct LED patterns.
- Use GP2/3/4 for main blink, heartbeat, and fault indication.

**LED Trace Plan:**
- **GP2:** Main blink (500 ms on/off, indicates blink task is running)
- **GP3:** Heartbeat (toggle every 500 ms in blink task, confirms scheduler is running)
- **GP4:** Fault indicator (set HIGH in HardFault/overflow/malloc-failed, stays high)

**Hook LED Patterns (using GP2 before GP4 is set):**
- **HardFault:** 4 fast blinks, then set GP4 HIGH
- **Stack overflow:** 3 fast blinks, then set GP4 HIGH
- **Malloc-failed:** 5 fast blinks, then set GP4 HIGH

**Decision:**
- **Enable both hooks in FreeRTOSConfig.h.**
- **Implement hooks in main.c with LED patterns.**
- **Add GP3 heartbeat toggle in blink task.**
- **Add GP4 fault indicator in all fault handlers.**

**Open questions:**
- Should we add a "boot OK" pattern (e.g., 10 fast blinks on GP2) after scheduler starts successfully? (Yes, useful to confirm scheduler started.)
