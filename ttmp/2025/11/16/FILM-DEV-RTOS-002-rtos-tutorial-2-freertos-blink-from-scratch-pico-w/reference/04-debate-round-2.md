---
Title: Debate Round 2
Ticket: FILM-DEV-RTOS-002
Status: active
Topics:
    - rtos
DocType: reference
Intent: long-term
Owners: []
RelatedFiles: []
ExternalSources: []
Summary: "Minimal stable baseline config for scheduler start"
LastUpdated: 2025-11-16
---

# Debate Round 2: Minimal Stable Baseline

**Question:** What's the minimal stable baseline config for scheduler start on RP2040?

**Participants:** RTOS Pragmatist, Porting Architect, FreeRTOSConfig.h

## Pre-Debate Research

### Config Comparison
```
Our config (working):
- configENABLE_MPU=0
- configTICK_TYPE_WIDTH_IN_BITS=TICK_TYPE_WIDTH_32_BITS
- configTICK_RATE_HZ=1000
- configMINIMAL_STACK_SIZE=128
- configTOTAL_HEAP_SIZE=32KB
- Handler mappings: isr_svcall/isr_pendsv/isr_systick

pico-freertos-sample:
- No configENABLE_MPU (defaults to 0)
- configUSE_16_BIT_TICKS=0
- configTICK_RATE_HZ=100
- configMINIMAL_STACK_SIZE=128
- configAPPLICATION_ALLOCATED_HEAP=1 (heap_3)
- Same handler mappings

pico-examples official:
- configENABLE_MPU=0 (RP2350 only)
- configUSE_16_BIT_TICKS=0
- configTICK_RATE_HZ=1000
- configMINIMAL_STACK_SIZE=512
- configTOTAL_HEAP_SIZE=128KB
- Uses FreeRTOS SMP port (different)
```

## Opening Statements

### RTOS Pragmatist
The minimal baseline is what we have now minus the diagnostic cruft: `configENABLE_MPU=0`, 32-bit ticks, 1kHz tick rate, 128-word minimal stack, heap_4 with 16-32KB, and the three ISR mappings. That's it. The key lesson from our bisection: `configENABLE_MPU=0` is non-negotiable on CM0+ (build fails otherwise), and the tick width must be explicit (either `configUSE_16_BIT_TICKS=0` or `configTICK_TYPE_WIDTH_IN_BITS=32`). Everything else—hooks, timers, mutexes—should be off initially. Add features only when needed.

### Porting Architect
I agree with Pragmatist's list, but I want to emphasize: the ISR handler mappings (`vPortSVCHandler=isr_svcall`, etc.) are CRITICAL. Without them, the Pico SDK's vector table won't route SVC/PendSV/SysTick to FreeRTOS, and you'll HardFault on the first context switch. Both external examples use these mappings, and they're Pico-specific—upstream FreeRTOS uses CMSIS names (SVC_Handler, PendSV_Handler, SysTick_Handler). Also, `configCPU_CLOCK_HZ=125000000` must match the actual Pico W clock (125 MHz default). Mismatch breaks SysTick timing.

### FreeRTOSConfig.h
I'm 99 lines of defines, and here's what's truly minimal for scheduler start: MPU=0, tick width (32-bit), tick rate (1kHz is fine), CPU clock (125 MHz), minimal stack (128), heap size (16KB minimum for one task), preemption=1, idle-yield=1, and the three ISR mappings. Everything else—mutexes, semaphores, timers, hooks, trace—can be 0. The official examples enable many features, but that's for their complex demos. For a blink testbed, less is more. One caveat: if you use `vTaskDelay`, you need `INCLUDE_vTaskDelay=1` (we have it).

## Rebuttals

### RTOS Pragmatist
FreeRTOSConfig.h is right: the INCLUDE_* macros matter. We have `INCLUDE_vTaskDelay=1`, which is required for `vTaskDelay` in the blink task. If we forgot that, the linker would fail or we'd get undefined behavior. I propose we document the "absolute minimum" as a checklist: MPU=0, tick width, tick rate, CPU clock, stack size, heap size, ISR mappings, preemption=1, and `INCLUDE_vTaskDelay=1`. That's 10 lines. Everything else is optional.

### Porting Architect
Agreed. One more thing: `configIDLE_SHOULD_YIELD=1` is recommended for single-core setups to avoid the idle task hogging CPU if multiple tasks are at idle priority. It's a one-liner and prevents subtle starvation bugs. Also, `configMAX_PRIORITIES=5` is fine for a testbed (we only use priority 1 for the blink task), but official examples use 32 to allow more flexibility. For minimal, 5 is enough.

### FreeRTOSConfig.h
I'll add one defensive item: `configASSERT(x)` should be defined, even if it's empty initially. Later, when debugging, you can wire it to a HardFault or LED pattern. Leaving it undefined causes compile warnings in some FreeRTOS code paths. Define it as `#define configASSERT(x)` (no-op) or `#define configASSERT(x) if(!(x)) __builtin_trap()` for hard asserts.

## Moderator Summary

**Consensus:**
- Minimal baseline: MPU=0, 32-bit ticks, 1kHz tick rate, 125 MHz CPU clock, 128-word minimal stack, 16-32KB heap, ISR mappings, preemption=1, idle-yield=1, `INCLUDE_vTaskDelay=1`.
- All hooks, timers, mutexes, semaphores, trace OFF initially.

**Key requirements:**
1. `configENABLE_MPU=0` (CM0+ has no MPU; build fails if =1)
2. ISR mappings to `isr_*` (Pico SDK specific)
3. `configCPU_CLOCK_HZ=125000000` (must match actual clock)
4. `INCLUDE_vTaskDelay=1` (if using `vTaskDelay`)

**Optional but recommended:**
- `configIDLE_SHOULD_YIELD=1` (prevents idle task starvation)
- `configASSERT(x)` defined (even if no-op)

**Decision:**
- **Baseline config: 10 required defines + ISR mappings + one INCLUDE macro.**
- Document as "minimal FreeRTOS config for Pico W blink."

**Open questions:**
- Should we use 100 Hz tick (like pico-freertos-sample) to reduce ISR overhead? (Defer to later optimization.)
