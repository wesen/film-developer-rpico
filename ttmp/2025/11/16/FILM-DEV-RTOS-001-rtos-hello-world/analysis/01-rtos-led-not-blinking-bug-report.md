---
Title: RTOS LED not blinking on Pico W — Bug Report and Analysis
Ticket: FILM-DEV-RTOS-001
Status: active
Topics:
    - rtos
    - embedded
    - pico
DocType: analysis
Intent: long-term
Owners:
    - manuel
RelatedFiles:
    - path: /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/rtos/led-tutorial/src/main.c
      note: Current RTOS demo with pre‑blink and debug pins (GP2/GP3/GP4/GP5)
    - path: /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/rtos/led-tutorial/CMakeLists.txt
      note: Default pico_w; LED options; stdio config; targets
    - path: /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/rtos/led-tutorial/FreeRTOSConfig.h
      note: 32-bit ticks; single core; stack sizes; idle/tick hooks
    - path: /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/rtos/led-tutorial/src/simple_blink.c
      note: Minimal no‑RTOS sanity blink (works on hardware)
Summary: RTOS LED demo on Pico W shows pre‑scheduler blinks but task LED does not blink; need to determine whether scheduler/tick/task are running and fix the root cause.
---

# RTOS LED not blinking on Pico W — Bug Report and Analysis

## 0) Summary (for intern)
- The FreeRTOS LED demo (external LED on GP2) boots and shows the 3 short pre‑scheduler blinks but does not blink at ~1 Hz afterwards.
- The minimal, no‑RTOS blink (simple_blink) DOES work on the same wiring.
- We added scope‑friendly debug pins and hooks to tell whether the FreeRTOS scheduler and tick are alive:
  - GP2: main LED (task) expected ~1 Hz
  - GP3: “task on” window indicator (high during LED ON half‑cycle)
  - GP4: Idle hook slow toggle (scheduler alive)
  - GP5: Tick hook 1 kHz toggle (SysTick alive)
- Goal: Determine which of GP3/GP4/GP5 are toggling and fix root cause accordingly.

## 1) Environment
- Board: Raspberry Pi Pico W (RP2040)
- LED wiring: External LED on GP2 (LED anode → 220–330 Ω → GP2; LED cathode → GND)
- Toolchain: CMake + Ninja + arm‑none‑eabi‑gcc (from Ubuntu packages)
- SDKs: pico-sdk and FreeRTOS‑Kernel as git submodules
- Stdio: Disabled (USB, UART off) for RTOS run to avoid host enumeration issues

## 2) Reproduction steps
1. Build RTOS UF2 (external LED forced, no USB):
   ```bash
   cd rtos/led-tutorial
   cmake -S . -B build -G Ninja -DPICO_BOARD=pico_w -DLED_TUTORIAL_USE_CYW43=OFF -DLED_TUTORIAL_EXT_LED_PIN=2
   cmake --build build
   ```
2. Flash UF2 via BOOTSEL:
   - `build/pico_freertos_led_tutorial.uf2`
3. Observe:
   - 3 quick blinks at boot (pre‑scheduler) — observed OK
   - Expected: 1 Hz blink from FreeRTOS `hello_task` — NOT observed

Control test (sanity):
```bash
cmake --build build --target pico_gpio_blink
# flash build/pico_gpio_blink.uf2 → LED blinks at 1 Hz (works)
```

## 3) Expected vs Actual
- Expected: After pre‑scheduler triple‑blink, `hello_task` toggles LED at ~1 Hz.
- Actual: No further blinking after pre‑blink.

## 4) Current instrumentation
Pins:
- GP2 — main LED output (task)
- GP3 — high during “LED ON” 500 ms intervals in task
- GP4 — idle hook slow toggle
- GP5 — tick hook 1 kHz toggle

Hooks enabled:
- configUSE_IDLE_HOOK=1 → `vApplicationIdleHook` toggles GP4 slowly
- configUSE_TICK_HOOK=1 → `vApplicationTickHook` toggles GP5 at 1 kHz

Vector wrappers (in main.c):
- `isr_svcall → SVC_Handler`, `isr_pendsv → PendSV_Handler`, `isr_systick → SysTick_Handler`
  - Ensures the FreeRTOS ARM_CM0 port handlers are reachable from the SDK vector naming.

## 5) Hypotheses and how to test them

| Hypothesis | What to measure | Outcome & Next action |
|---|---|---|
| SysTick not firing | Probe GP5 (tick). Expect 1 kHz pulses. | If flat: check vector table mapping, SysTick clock config, and port.c. |
| Scheduler not running | Probe GP4 (idle). Expect slow toggle. | If flat: check for `vTaskStartScheduler()` failure (error loop does fast blink), heap, stacks, portasm. |
| Task not running | Probe GP3 (task ON). Expect 500 ms high every 1 s. | If flat but GP4/GP5 OK: increase task priority/stack; verify task creation return; verify preemption/time slicing. |
| Wrong pin/wiring | Confirm GP2 scope vs LED wiring. | If GP2 toggles but LED dark: wiring issue. If GP2 flat, software issue. |
| Handler name mismatch | Wrong ISR linkage to FreeRTOS handlers. | Vector wrappers added; if still broken, inspect final `.dis` (symbols) for SVC/PendSV/SysTick. |

## 6) Key code paths
- `rtos/led-tutorial/src/main.c`:
  - Pre‑scheduler 3 blinks
  - Task toggling GP2 + GP3
  - Idle hook toggling GP4
  - Tick hook toggling GP5
  - ISR wrapper shims for SVC/PendSV/SysTick
- FreeRTOS port: `portable/GCC/ARM_CM0` (included in CMake)

## 7) Findings so far
- Minimal no‑RTOS blinking works (hardware verified).
- RTOS app runs up to main (pre‑blink shows), but post‑scheduler behavior is absent.
- With debug pins, we can root‑cause by checking which of GP3/GP4/GP5 are alive.

## 8) Immediate action plan (intern)
1. Instrumentation:
   - Flash `pico_freertos_led_tutorial.uf2`.
   - Probe GP5, GP4, GP3, GP2 simultaneously (4‑channel scope).
   - Record whether each toggles as expected (tick=1kHz, idle=slow, task=500ms ON, main LED=1Hz).
2. If GP5 flat:
   - Inspect final `pico_freertos_led_tutorial.dis` for `SysTick_Handler` symbol.
   - Verify SysTick clock enable in SDK init (pico‑sdk normally handles).
   - Try switching to RP2040 community port (portable/ThirdParty/GCC/RP2040) after confirming files exist in our FreeRTOS‑Kernel version; adjust CMake includes accordingly.
3. If GP4 flat but GP5 OK:
   - Scheduler likely not switching to idle; check `vTaskStartScheduler()` path (we fast‑blink on failure).
   - Ensure heap OK (`heap_4.c` included), `configTOTAL_HEAP_SIZE` sufficient, and no asserts firing.
4. If GP3 flat but GP4/GP5 OK:
   - Raise task priority to `tskIDLE_PRIORITY + 2`.
   - Increase task stack to 1536.
   - Confirm `xTaskCreate` returns `pdPASS`; if not, fast‑blink error path and print code when USB re‑enabled.
5. If GP2 flat but GP3 toggles:
   - GPIO issue: verify `gpio_init`/`gpio_set_dir` for GP2; double‑check wiring and pull‑downs.

## 9) Longer‑term fixes (if needed)
- Re‑enable USB CDC once RTOS path is stable; add `printf` in task and idle hook to corroborate scope readings.
- Migrate to RP2040‑specific FreeRTOS port if beneficial; update include paths and symbols.
- Add a `configASSERT` handler to trap misconfigs with a distinct blink code.
- Add a watchdog‑based heartbeat independent of SysTick to confirm runtime health.

## 10) Artifacts & references
- UF2: `rtos/led-tutorial/build/pico_freertos_led_tutorial.uf2`
- No‑RTOS UF2: `rtos/led-tutorial/build/pico_gpio_blink.uf2`
- Wiring doc: `playbook/03-external-led-wiring-pico-w.md`
- Debug playbook: `playbook/02-debug-no-blink-on-pico-or-pico-w.md`

## 11) Owner notes
- Keep USB disabled until GP5/GP4/GP3 confirm healthy scheduling.
- After resolution, re‑enable USB and CYW43 LED path, then merge into the main tutorial flow.


