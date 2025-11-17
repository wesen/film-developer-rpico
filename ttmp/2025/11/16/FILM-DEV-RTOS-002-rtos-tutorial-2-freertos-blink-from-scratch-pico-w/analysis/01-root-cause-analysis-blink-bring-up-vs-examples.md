---
Title: Root Cause Analysis — Blink bring-up vs examples
Ticket: FILM-DEV-RTOS-002
Status: active
Topics:
    - rtos
DocType: analysis
Intent: long-term
Owners: []
RelatedFiles: []
ExternalSources: []
Summary: ""
LastUpdated: 2025-11-16T19:33:22.173473381-05:00
---

# Root Cause Analysis — Blink bring-up vs examples

## Context and question
Why did our initial FreeRTOS blink bring-up on RP2040 (Pico W) hang at `xTaskCreate()` and later HardFault after `vTaskStartScheduler()`? We compare our setup to two known-good references to extract concrete causes and fixes:
- pico-freertos-sample (RP2040-tailored `port.c`, `heap_3`) — https://github.com/yunkya2/pico-freertos-sample
- official pico-examples/freertos (examples-common config, `async_context_freertos`) — https://github.com/raspberrypi/pico-examples/tree/master/freertos

## Our state (at time of issue)
- Handlers mapped to Pico SDK ISR aliases:
  - `vPortSVCHandler isr_svcall`, `xPortPendSVHandler isr_pendsv`, `xPortSysTickHandler isr_systick`
- `configENABLE_MPU=0` (CM0+)
- Tick: 1 kHz, `configCPU_CLOCK_HZ=125MHz`
- Allocator: `heap_4.c`, `configTOTAL_HEAP_SIZE=32KB`
- `configMINIMAL_STACK_SIZE=128` (words)
- Upstream ARM_CM0 port (`portable/GCC/ARM_CM0/port.c` and `portasm.c`)
- Pre-scheduler: LED “test pattern” used `sleep_ms(...)`

Observed:
- Hang that “looked like” at `xTaskCreate()` return — in reality caused by `sleep_ms` while interrupts were masked pre-scheduler.
- After enabling scheduler, we hit HardFault.

## External references — salient differences
- pico-freertos-sample
  - Replaces upstream CM0 port with RP2040-tailored single `freertos/port.c` which:
    - Implements `vPortStartFirstTask` and context switch paths with RP2040 considerations (saves/restores hardware divider state).
    - Sets PendSV/SysTick priorities and starts the first task in assembly tuned for CM0+.
  - Uses `heap_3.c` (libc malloc/free) to avoid early heap sizing mistakes.
  - Maps handlers to `isr_*` aliases (same as we do).
  - Typical tick = 100 Hz; CPU clock set accordingly.
- pico-examples/freertos
  - Centralized `FreeRTOSConfig_examples_common.h`:
    - 1 kHz tick, very large heap (128 KB), `configMINIMAL_STACK_SIZE=512` (aggressively safe).
    - SMP guards and `async_context_freertos` integration (not required for minimal blink).
  - Demonstrates both `busy_wait_ms` and `sleep_ms` usages appropriately post-scheduler.

## Findings (with evidence)
1) Pre-scheduler hang: masked IRQs + `sleep_ms`
   - Repro: Hangs only when BOTH are true: (a) did not re-enable interrupts after `xTaskCreate`, and (b) used `sleep_ms` in the pre-scheduler loop.
   - Fixes (either works):
     - Re-enable interrupts right after `xTaskCreate` (or before any SDK sleeps), or
     - Use `busy_wait_ms` before `vTaskStartScheduler()`.
   - This matches the guidance to avoid interrupt-dependent sleeps pre-scheduler.

2) Scheduler HardFault: likely idle stack/port-layer mismatch
   - Our `configMINIMAL_STACK_SIZE=128` is much smaller than the official examples’ 512. The idle task uses this stack; undersizing causes unpredictable crashes (often HardFault) at or shortly after scheduler start.
   - We had `configCHECK_FOR_STACK_OVERFLOW=0`, so we missed early diagnostics.
   - The RP2040-tuned `port.c` (pico-freertos-sample) removes a class of first-task start/context-switch fragility by handling RP2040 SIO divider context; while upstream CM0 port usually works, this custom port reduces bring-up risk on RP2040.

3) Not root causes for our hang/crash
   - Handler mapping style (CMSIS vs `isr_*`): our mapping to `isr_*` is correct; toggling CMSIS names did not change behavior.
   - Tick width macro: `configUSE_16_BIT_TICKS` vs `configTICK_TYPE_WIDTH_IN_BITS`: both compiled/ran; not causal for the observed hang.
   - `configENABLE_MPU`: must be 0 on CM0+; attempting 1 fails to build (expected), but not related to the pre-scheduler hang.

## Actionable fixes (minimal to robust)
Baseline minimal changes (keep upstream port):
- Avoid pre-scheduler `sleep_ms` while interrupts are masked:
  - Re-enable interrupts after `xTaskCreate` OR use `busy_wait_ms` until the scheduler starts.
- Increase safety margins:
  - Set `configMINIMAL_STACK_SIZE` to 256–512 words.
  - Enable diagnostics:
    - `#define configCHECK_FOR_STACK_OVERFLOW 2`
    - `#define configUSE_MALLOC_FAILED_HOOK 1`
    - Implement both hooks to blink a distinct LED pattern and optionally pulse GP3/GP4.

More robust bring-up (align with sample/official):
- Port: swap to RP2040-tailored `port.c` (from pico-freertos-sample) to simplify first-task start and context switching on RP2040.
- Allocator: switch to `heap_3.c` for bring-up (removes heap sizing as a confounder). Move to `heap_4.c` later with a tuned `configTOTAL_HEAP_SIZE`.
- Stack sizing: keep `configMINIMAL_STACK_SIZE=512` initially; tune downward only after enabling overflow checks and observing high-water marks.

## Concrete deltas between our code and references
- Port layer:
  - Ours: upstream CM0 `port.c` + `portasm.c`
  - Sample: RP2040 `port.c` (single file), saves/restores divider context, custom start-first-task path.
- Memory allocator:
  - Ours: `heap_4.c` (32 KB)
  - Sample: `heap_3.c` (libc), Official: internal heap (128 KB)
- Config:
  - `configMINIMAL_STACK_SIZE`: ours 128 vs official 512
  - Hooks: ours disabled vs official often enable trace/stats (and we recommend enabling overflow/malloc hooks)
  - Handlers: all map to `isr_*` — consistent with both references

## Recommended next experiments (ordered)
1) Turn on hooks and increase minimal stack:
   - `configMINIMAL_STACK_SIZE=512`
   - `configCHECK_FOR_STACK_OVERFLOW=2`
   - `configUSE_MALLOC_FAILED_HOOK=1`
   - Add simple hook implementations that fast-blink LED and toggle GP3/GP4.
2) Keep upstream port; verify clean scheduler start and 500 ms `vTaskDelay` blink.
3) If any residual instability:
   - Temporarily switch to `heap_3.c`.
   - Try RP2040 `port.c` instead of upstream CM0 port.
4) After stable:
   - Reduce `configMINIMAL_STACK_SIZE` (e.g., 256), monitor `uxTaskGetStackHighWaterMark`.

## Cross-references (files to read)
- Ours:
  - `/home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/rtos/led-tutorial-2/FreeRTOS/FreeRTOSConfig.h`
  - `/home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/rtos/led-tutorial-2/FreeRTOS/CMakeLists.txt`
  - `/home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/rtos/led-tutorial-2/blink/main.c`
- Sample:
  - `/home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/pico-freertos-sample/freertos/port.c`
  - `/home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/pico-freertos-sample/freertos/FreeRTOSConfig.h`
  - `/home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/pico-freertos-sample/freertos/CMakeLists.txt`
- Official:
  - `/home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/pico-examples/freertos/FreeRTOSConfig_examples_common.h`
  - `/home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/pico-examples/freertos/FreeRTOSConfig.h`
  - `/home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/pico-examples/freertos/hello_freertos/hello_freertos.c`

## Summary
- Pre-scheduler hang = `sleep_ms` with IRQs masked; fixed by re-enabling IRQs or using `busy_wait_ms`.
- Scheduler HardFault is most consistent with an undersized `configMINIMAL_STACK_SIZE` (128), exacerbated by disabled overflow hooks; adopting 256–512 and enabling hooks is the quickest stabilizer. RP2040 `port.c` (sample) is a strong option to reduce bring-up risk on this MCU.
