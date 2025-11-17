---
Title: FreeRTOS Bring-up on RP2040 (Pico W) — Intern Guide
Ticket: FILM-DEV-RTOS-002
Status: active
Topics:
    - rtos
DocType: playbook
Intent: long-term
Owners: []
RelatedFiles: []
ExternalSources: []
Summary: "Step-by-step guide to bring up FreeRTOS on RP2040 (Pico W), understand porting details, avoid common traps, and assemble a clean test bed."
LastUpdated: 2025-11-16T19:24:42.441463433-05:00
---


# FreeRTOS Bring-up on RP2040 (Pico W) — Intern Guide

## 1) Purpose and Scope

This playbook teaches you how to bring up FreeRTOS on the Raspberry Pi Pico W (RP2040), why certain configurations matter, how the porting layer works, and how to debug the common pitfalls (pre-scheduler hangs, HardFaults after `vTaskStartScheduler`). It ends with a clean, reproducible test bed and a hands-on checklist.

References worth browsing as you go:
- pico-freertos-sample (custom CM0+ port for RP2040, uses heap_3) — https://github.com/yunkya2/pico-freertos-sample
- official pico-examples/freertos (examples-common config, async_context integration) — https://github.com/raspberrypi/pico-examples/tree/master/freertos

## 2) Background: How this works on RP2040

- RP2040 is dual-core Cortex-M0+. We use the non-SMP FreeRTOS port (single core).
- FreeRTOS relies on three exceptions:
  - SVC (vPortSVCHandler) — start first task, some syscalls
  - PendSV (xPortPendSVHandler) — context switching
  - SysTick (xPortSysTickHandler) — periodic tick
- The Pico SDK provides ISR aliases `isr_svcall`, `isr_pendsv`, `isr_systick`. Your `FreeRTOSConfig.h` must map FreeRTOS handlers to these names so the right vector entries are used.
- Pre-scheduler code paths can run with interrupts masked; Pico SDK’s `sleep_ms` may rely on interrupts, so prefer `busy_wait_ms` before the scheduler, or explicitly re-enable interrupts.
- Two viable CM0+ port options:
  - Upstream ARM_CM0 port (`portable/GCC/ARM_CM0/port.c` + `portasm.c`)
  - RP2040-tailored single `port.c` (as in pico-freertos-sample), which saves/restores the RP2040 divider context and simplifies bring-up.
- Allocator choices:
  - `heap_3.c` wraps libc `malloc/free` (fast for bring-up, no heap size to tune).
  - `heap_4.c` internal heap; you must size `configTOTAL_HEAP_SIZE` correctly.

## 3) Known Traps and How to Avoid Them

- Pre-scheduler hang:
  - Root cause: `sleep_ms` with interrupts masked. Fixes:
    - Call `portENABLE_INTERRUPTS()` before any SDK sleeps, or
    - Use `busy_wait_ms` until after `vTaskStartScheduler()`.
- Build failures enabling MPU (`configENABLE_MPU=1`) on CM0+:
  - Don’t enable MPU unless you fully adopt MPU wrappers; use `configENABLE_MPU=0`.
- Handler mappings wrong or missing:
  - Ensure `vPortSVCHandler`, `xPortPendSVHandler`, `xPortSysTickHandler` map to the Pico SDK ISR names.
- HardFault right after `vTaskStartScheduler()`:
  - Suspect port-layer mismatch; try the RP2040-specific `port.c` (see pico-freertos-sample).
  - Add stack overflow and malloc-failed hooks to surface issues early.

## 4) Clean Test Bed Layout (Minimal and Reproducible)

Directory layout:
```
your-project/
  CMakeLists.txt
  pico_sdk_import.cmake
  FreeRTOS/
    CMakeLists.txt
    FreeRTOSConfig.h
    FreeRTOS-Kernel/           # kernel submodule/clone
    port.c                     # RP2040-specific (optional; see below)
  app/
    CMakeLists.txt
    main.c
```

FreeRTOS/CMakeLists.txt (choose ONE of the two options):
- Option A (Upstream CM0 port + heap_3):
  - Sources: `list.c queue.c tasks.c timers.c stream_buffer.c portable/MemMang/heap_3.c portable/GCC/ARM_CM0/port.c portable/GCC/ARM_CM0/portasm.c`
- Option B (RP2040 port.c + heap_3):
  - Sources: `list.c queue.c tasks.c timers.c stream_buffer.c portable/MemMang/heap_3.c FreeRTOS/port.c`
  - Copy `port.c` from pico-freertos-sample’s `freertos/port.c`.

`FreeRTOSConfig.h` (essentials):
- Map handlers to Pico SDK ISR names:
  - `#define vPortSVCHandler    isr_svcall`
  - `#define xPortPendSVHandler isr_pendsv`
  - `#define xPortSysTickHandler isr_systick`
- Tick/time:
  - Start with 1 kHz (`configTICK_RATE_HZ 1000`) or 100 Hz if you prefer less ISR load.
- CM0+ / MPU:
  - `#define configENABLE_MPU 0`
- Memory:
  - For heap_3: `#define configSUPPORT_DYNAMIC_ALLOCATION 1` and `#define configAPPLICATION_ALLOCATED_HEAP 1` (or 0 if you simply link libc). For heap_4: set a sensible heap size (e.g., 16–32 KB).
- Minimal stack:
  - Start at 256–512 words for the blink task; adjust if you see overflows.

`app/main.c` (pre-scheduler patterns):
- Initialize LED GPIO (e.g., external LED on GP2).
- Pre-blink using `busy_wait_ms` or re-enable interrupts before `sleep_ms`.
- Create the blink task, check the return value; error pattern on failure.
- Start the scheduler; in the task use `vTaskDelay`.

## 5) Bring-up Steps (Hands-on)

1. Scaffold
   - Copy the layout above; import Pico SDK using `pico_sdk_import.cmake`.
2. Choose port
   - Start with Option B (RP2040 `port.c`) for the least surprises.
3. Choose allocator
   - Use `heap_3.c` for bring-up; switch to `heap_4.c` later if you need deterministic internal heap.
4. Map handlers and set `configENABLE_MPU=0`.
5. Keep pre-scheduler code simple
   - Avoid `sleep_ms` unless you confirm interrupts are enabled.
6. Build
   - `-DPICO_BOARD=pico_w`, disable stdio if you want a silent blink.
7. Flash
   - Copy UF2 to the BOOTSEL drive (or `/mnt/pico`).
8. If it HardFaults
   - Add LED HardFault pattern, stack overflow hook, malloc failed hook.
   - Increase task stack temporarily (e.g., 1024 words).
   - If using upstream port, try the RP2040 `port.c` instead.

## 6) Hooks (Recommended During Bring-up)

- Enable:
  - `#define configCHECK_FOR_STACK_OVERFLOW 2` (implement `vApplicationStackOverflowHook`)
  - `#define configUSE_MALLOC_FAILED_HOOK 1` (implement `vApplicationMallocFailedHook`)
- Minimal implementations can toggle a debug pin and fast-blink the LED.

## 7) Official Examples: What to Borrow

- `FreeRTOSConfig_examples_common.h` opts for:
  - 1 kHz tick, `configMINIMAL_STACK_SIZE=512`, very large heap (128 KB), many features enabled, and SMP guards.
  - It integrates `pico/async_context_freertos` — powerful but not needed for a minimal blink.
- Browse:
  - `pico-examples/freertos/FreeRTOSConfig_examples_common.h`
  - `pico-examples/freertos/hello_freertos/hello_freertos.c`
- Use their config as a reference for enabling additional features later.

## 8) Debugging Checklist

- Pre-scheduler:
  - `busy_wait_ms` or `portENABLE_INTERRUPTS()` before `sleep_ms`
  - Add visible LED patterns between each step.
- Post-scheduler:
  - If HardFault: verify handler mappings, switch to RP2040 `port.c`, increase stack, enable hooks, check allocator.
- Use extra pins (e.g., GP3/GP4) for trace toggles before/after critical calls.

## 9) Clean Test Bed: Task List (for you)

- [ ] Create layout and import Pico SDK
- [ ] Add FreeRTOS-Kernel and `FreeRTOSConfig.h`
- [ ] Map handlers to `isr_*` and set `configENABLE_MPU=0`
- [ ] Select `heap_3.c` (bring-up) and link
- [ ] Choose port (RP2040 `port.c`)
- [ ] Write `app/main.c` with pre-blink, `xTaskCreate` check, scheduler start
- [ ] Add HardFault/overflow/malloc hooks
- [ ] Build, flash, verify 500 ms blink
- [ ] If issues: follow Debugging Checklist

## 10) Commands (build/flash)

```bash
export PICO_SDK_PATH=$PWD/pico-sdk
cmake -S . -B build -DPICO_BOARD=pico_w
cmake --build build -j
sudo cp ./build/app/freertos_blink.uf2 /mnt/pico && sudo umount /mnt/pico
```

## 11) Key Resources (files to read next)

- Our project:
  - `rtos/led-tutorial-2/FreeRTOS/FreeRTOSConfig.h` — core config
  - `rtos/led-tutorial-2/blink/main.c` — task, diagnostics, LED patterns
- Sample (custom port and config):
  - `pico-freertos-sample/freertos/port.c`
  - `pico-freertos-sample/freertos/FreeRTOSConfig.h`
- Official:
  - `pico-examples/freertos/FreeRTOSConfig_examples_common.h`
  - `pico-examples/freertos/hello_freertos/hello_freertos.c`

## 12) What to Explore Next

- Migrate from `heap_3.c` to `heap_4.c` with tuned `configTOTAL_HEAP_SIZE`.
- Add semaphores/queues and a second task; test preemption vs busy waits.
- Integrate `async_context_freertos` for time/sync interop as in official examples.
- Move from external LED to CYW43 LED (Wi-Fi chip) once baseline is stable.


## Commands

<!-- List of commands to execute -->

```bash
# Command sequence
```

## Exit Criteria

<!-- What indicates success or completion? -->

## Notes

<!-- Additional context or warnings -->
