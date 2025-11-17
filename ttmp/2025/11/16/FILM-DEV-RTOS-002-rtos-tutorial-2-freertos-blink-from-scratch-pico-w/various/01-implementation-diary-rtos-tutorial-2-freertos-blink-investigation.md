---
Title: 'Implementation Diary — RTOS Tutorial 2: FreeRTOS Blink Investigation'
Ticket: FILM-DEV-RTOS-002
Status: active
Topics:
    - rtos
DocType: various
Intent: long-term
Owners: []
RelatedFiles: []
ExternalSources: []
Summary: ""
LastUpdated: 2025-11-16T19:16:09.303934946-05:00
---

# Implementation Diary — RTOS Tutorial 2: FreeRTOS Blink Investigation

## Context and goal

Build a minimal, known-good FreeRTOS blink on Pico W (external LED on GP2), then investigate why our first attempt hung at `xTaskCreate` and make the minimal changes to get a stable baseline.

## What we did (chronological)

1) Workspace and ticket
- Read docmgr how-to and created ticket `FILM-DEV-RTOS-002`.
- Created tutorial doc at `rtos/led-tutorial-2/various/02-gpt-5-pro-from-scratch-blink.md`.

2) Minimal project scaffold
- Added `rtos/led-tutorial-2` with subdirs `FreeRTOS/` and `blink/`.
- `FreeRTOS/CMakeLists.txt`: linked FreeRTOS-Kernel ARM_CM0 port + `heap_4.c`.
- `FreeRTOS/FreeRTOSConfig.h`: initial config with ISR mapping to Pico SDK ISR names (`isr_svcall`, `isr_pendsv`, `isr_systick`), 32‑bit ticks, 1 kHz tick, small feature surface.
- `blink/main.c`: bare task that toggles GP2 using `vTaskDelay(pdMS_TO_TICKS(500))`.

3) First build and compilation fixes
- Initial build failed due to tick macro clash; fixed by using only `configTICK_TYPE_WIDTH_IN_BITS = TICK_TYPE_WIDTH_32_BITS` (removed legacy `configUSE_16_BIT_TICKS`).
- Build then failed due to missing MPU settings; fixed by setting `configENABLE_MPU = 0` (Cortex‑M0+ has no MPU). Note: setting it to 1 requires `configSYSTEM_CALL_STACK_SIZE` and MPU wrappers; not needed here.
- Increased heap temporarily to 32KB to rule out heap exhaustion; not strictly required (16KB also built/runs for our case).

4) Instrumentation around `xTaskCreate`
- Captured `xTaskCreate` return and added an LED error pattern on failure (2 short blinks).
- Added a HardFault LED pattern ISR (4 short blinks) for quick fault identification.
- Temporarily commented out `vTaskStartScheduler()` to isolate pre‑scheduler behavior.
- Added pre‑blink pattern (10×100ms) to confirm code is running before RTOS start.

5) Observed the pre‑fix hang
- Reproduced hang when BOTH conditions were true:
  - interrupts not explicitly re‑enabled after `xTaskCreate`
  - using `sleep_ms(...)` in pre‑scheduler loops
- Either of these changes avoided the hang:
  - calling `portENABLE_INTERRUPTS()` after `xTaskCreate`
  - replacing `sleep_ms(...)` with `busy_wait_ms(...)` pre‑scheduler

6) Bisection of other suspects
- ENABLE_MPU=1: confirmed build failure with `configSYSTEM_CALL_STACK_SIZE` errors → not the runtime hang cause, but proves `configENABLE_MPU=0` is required on CM0+ for our setup.
- Tick macro style: switching to `configUSE_16_BIT_TICKS=0` worked identically to 32‑bit tick macro → not the cause.
- ISR macro style: mapping to CMSIS names (`SVC_Handler`, `PendSV_Handler`, `SysTick_Handler`) also worked pre‑scheduler → not the cause of the original `xTaskCreate` hang.

7) Scheduler enable and current status
- Re‑enabled `vTaskStartScheduler()`; task uses `vTaskDelay(500ms)` for RTOS blink.
- On test, we hit HardFault (4‑blink pattern) when running under the scheduler → indicates a new issue post‑scheduler start (separate from the pre‑scheduler hang).

## Findings

- Pre‑scheduler hang root cause: the combination of masked interrupts and `sleep_ms(...)`. Avoid sleeping APIs that rely on interrupts pre‑scheduler unless you ensure interrupts are enabled. Minimal fixes:
  - Re‑enable interrupts after `xTaskCreate`, or
  - Use `busy_wait_ms(...)` for any pre‑scheduler delay.
- `configENABLE_MPU` must be 0 on Cortex‑M0+ in our setup; enabling it leads to missing MPU wrapper config and build failure.
- Tick macro style and ISR name mapping style did not affect the `xTaskCreate` hang.

## Current issue (post‑scheduler)

- With `vTaskStartScheduler()` enabled, we hit HardFault. This suggests a runtime fault inside/after RTOS start (e.g., stack, vector mapping, or an unexpected SDK/IRQ interaction).

## Next steps (concrete)

- Use extra debug pins (wired on GP3, GP4) to trace control flow:
  - Toggle GP3 before and after `vTaskStartScheduler()`.
  - Toggle GP4 at start of `blink_task` to confirm the task runs.
- Enable stronger diagnostics in `FreeRTOSConfig.h`:
  - `#define configCHECK_FOR_STACK_OVERFLOW 2` and implement `vApplicationStackOverflowHook`.
  - `#define configUSE_MALLOC_FAILED_HOOK 1` and implement `vApplicationMallocFailedHook`.
- Verify ISR mappings remain correct for the Pico SDK defaults:
  - Keep `vPortSVCHandler=isr_svcall`, `xPortPendSVHandler=isr_pendsv`, `xPortSysTickHandler=isr_systick` (preferred with Pico SDK vector table).
- Reduce variables to a minimum:
  - Keep 32‑bit ticks, 1 kHz tick, no timers/event groups, minimal heap (16KB) unless we observe allocation failures.
- If task still faults:
  - Try a larger task stack (e.g., 1024 words) to rule out stack exhaustion quickly.
  - Inspect map file for stack/heap layout.
  - Temporarily disable other SDK features; ensure no stray IRQs call into missing handlers.

## Commands used routinely

Build (baseline):
```bash
cd rtos/led-tutorial-2
export PICO_SDK_PATH=/home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/pico-sdk
cmake -S . -B build -DPICO_BOARD=pico_w
cmake --build build -j
```

Flash:
```bash
sudo cp ./build/blink/freertos_blink_2.uf2 /mnt/pico && sudo umount /mnt/pico
```

## Related files

- `rtos/led-tutorial-2/blink/main.c` — task, diagnostics, ISR LED patterns
- `rtos/led-tutorial-2/FreeRTOS/FreeRTOSConfig.h` — configENABLE_MPU=0, 32‑bit ticks, 1 kHz tick
- `rtos/led-tutorial-2/various/02-gpt-5-pro-from-scratch-blink.md` — tutorial text

## Lessons learned

- On Pico SDK, `sleep_ms` before the scheduler can depend on interrupts; if masked, it may appear as a hang. Use `busy_wait_ms` or ensure interrupts are enabled.
- CM0+ FreeRTOS port expects `configENABLE_MPU=0` unless fully configuring MPU wrappers v2.
- Keep pre‑scheduler paths ultra‑simple; add visible LED patterns and return checks to quickly isolate where control stops.

