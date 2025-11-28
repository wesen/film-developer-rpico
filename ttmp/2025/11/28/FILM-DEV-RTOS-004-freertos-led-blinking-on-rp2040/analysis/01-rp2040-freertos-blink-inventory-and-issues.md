---
Title: RP2040 FreeRTOS blink inventory and issues
Ticket: FILM-DEV-RTOS-004
Status: active
Topics:
    - rtos
    - pico
    - embedded
DocType: analysis
Intent: long-term
Owners: []
RelatedFiles:
    - path: /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/rtos/led-tutorial/CMakeLists.txt
      note: Tutorial 1 FreeRTOS blink (upstream ARM_CM0 port + debug pins)
    - path: /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/rtos/led-tutorial/src/main.c
      note: ISR shims + hook instrumentation for blink
    - path: /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/rtos/led-tutorial-2/FreeRTOS/CMakeLists.txt
      note: Tutorial 2 FreeRTOS library setup
    - path: /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/rtos/led-tutorial-2/blink/main.c
      note: Busy-wait pre-scheduler pattern + diagnostics
    - path: /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/rtos/led-tutorial-3/blink/main.c
      note: Official RP2040 port + cleaned FreeRTOSConfig.h
    - path: /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/pico-freertos-sample/freertos/port.c
      note: RP2040-specific FreeRTOS port reference
    - path: /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/pico-examples/freertos/hello_freertos/hello_freertos.c
      note: Official hello_freertos example for config comparison
ExternalSources: []
Summary: "Inventory of RP2040 FreeRTOS blink code (local + submodules) and the bring-up issues we've already hit for film-developer."
LastUpdated: 2025-11-28T15:15:28.359780239-05:00
---

# RP2040 FreeRTOS blink inventory and issues

## What we already have (code paths)
- `rtos/led-tutorial/`: First FreeRTOS LED demo using the upstream ARM_CM0 port, debug pins on GP2/3/4/5, and optional CYW43 LED. See `CMakeLists.txt` + `src/main.c` for handler shims and hook usage.
- `rtos/led-tutorial-2/`: “From scratch” rebuild with FreeRTOS as a subdir, busy-wait pre-scheduler pattern, and HardFault diagnostics in `blink/main.c`. Uses upstream ARM_CM0 port (`FreeRTOS/CMakeLists.txt`).
- `rtos/led-tutorial-3/`: Switches to the official RP2040 port via `FreeRTOS_Kernel_import.cmake` and cleaned-up `FreeRTOSConfig.h`, blink in `blink/main.c`. Current build is blocked by a Pico SDK CMake bug (see below).
- `pico-freertos-sample/` (submodule): Reference project with RP2040-specific `freertos/port.c`, `freertos/FreeRTOSConfig.h`, and multi-task LED/demo code (`blink/blink.c`, `divcheck/divcheck.c`).
- `pico-examples/freertos/` (submodule): Official examples including `hello_freertos` and shared configs (`freetos/FreeRTOSConfig_examples_common.h`, `FreeRTOSConfig.h`) that show expected heap/stack sizing and ISR mappings.
- SDK baseline: `pico-sdk/` (submodule) and `FreeRTOS-Kernel/` (submodule) already present; `pico-sdk/lib/tinyusb/examples/device/*freertos*` also contain FreeRTOS usage patterns.

## Prior investigations and issues (film-developer context)
- Scheduler wouldn’t start / no blink (Tutorial 1): `rtos/led-tutorial` showed pre-scheduler blinks but task never ran. Root causes explored in `ttmp/2025/11/16/FILM-DEV-RTOS-001-rtos-hello-world/analysis/01-rtos-led-not-blinking-bug-report.md`.
  - Added ISR shims (`isr_svcall`, `isr_pendsv`, `isr_systick`) and debug pins to scope tick/idle/task.
  - Minimal blink (`src/simple_blink.c`) confirmed wiring/hardware OK.
- Pre-scheduler hang + HardFault (Tutorial 2): Investigated in `ttmp/2025/11/16/FILM-DEV-RTOS-002-rtos-tutorial-2-freertos-blink-from-scratch-pico-w/analysis/01-root-cause-analysis-blink-bring-up-vs-examples.md`.
  - `sleep_ms` before enabling IRQs caused apparent hangs; fix = use `busy_wait_ms` before `vTaskStartScheduler()` or re-enable IRQs after `xTaskCreate`.
  - HardFault traced to tiny `configMINIMAL_STACK_SIZE` (128); recommendation is 256–512 with `configCHECK_FOR_STACK_OVERFLOW=2` and `configUSE_MALLOC_FAILED_HOOK=1`.
  - RP2040-specific `port.c` (from `pico-freertos-sample`) and `heap_3` suggested as safer bring-up defaults than upstream ARM_CM0 + `heap_4`.
- CMake/tooling blocker (Tutorial 3): `rtos/led-tutorial-3` uses the official RP2040 port but fails configuration with `find_package(pioasm ..)` from `pico-sdk/tools/CMakeLists.txt` (see `ttmp/2025/11/16/FILM-DEV-RTOS-003-rtos-tutorial-3-correct-freertos-blink-with-official-rp2040-port/analysis/01-bug-report-pico-sdk-cmake-build-failure.md`). Need an SDK fix/workaround before this path builds.
- Handler mapping lessons: All working references (our code, `pico-examples`, `pico-freertos-sample`) map FreeRTOS handlers to the Pico SDK ISR aliases (`isr_svcall`, `isr_pendsv`, `isr_systick`). Missing these prevents the scheduler from running.
- Environment expectations: Builds assume `PICO_SDK_PATH` → `pico-sdk`, `FREERTOS_KERNEL_PATH` → `FreeRTOS-Kernel`, and for Tutorial 3 the import script also looks relative to those paths.

## How to reuse for a clean blink baseline now
- Start from `rtos/led-tutorial-2` or `pico-freertos-sample` (both build today).
  - Use busy-wait pre-scheduler, enable overflow/malloc hooks, set `configMINIMAL_STACK_SIZE >= 256`, and prefer the RP2040 `port.c` (from `pico-freertos-sample`) if stability is still a risk.
- Keep `pico-examples/freertos/hello_freertos` nearby as a config sanity check (heap size, tick rate, handler mappings).
- Once the Pico SDK CMake bug is patched, re-try `rtos/led-tutorial-3` to converge on the official import-based setup.

## Open gaps / follow-ups for film-developer
- Fix or patch the Pico SDK `find_package(pioasm ..)` issue so Tutorial 3 and future Wi-Fi/BLE builds work cleanly.
- Decide on the baseline port/allocator for the film-developer firmware (official RP2040 port + `heap_4` vs RP2040 `port.c` + `heap_3` during bring-up).
- Add a minimal FreeRTOS blink CI check (build-only) to catch future SDK regressions.
- Document the known-good env vars and pinouts in this ticket’s `playbooks/` once the baseline is chosen.
