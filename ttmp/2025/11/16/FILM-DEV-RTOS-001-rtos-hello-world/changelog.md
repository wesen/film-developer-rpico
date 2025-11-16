# Changelog

## 2025-11-16

- Initial workspace created


## 2025-11-16

Initialized RTOS Hello World docs; added playbook, reference, and design doc; created tasks; linked files for navigation.

### Related Files

- /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/ttmp/2025/11/16/FILM-DEV-RTOS-001-rtos-hello-world/design-doc/01-hello-world-scope-structure.md — Design scope and decisions
- /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/ttmp/2025/11/16/FILM-DEV-RTOS-001-rtos-hello-world/playbook/01-freertos-hello-world-on-raspberry-pi-pico.md — Primary runbook for bring-up
- /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/ttmp/2025/11/16/FILM-DEV-RTOS-001-rtos-hello-world/reference/01-freertos-rp2040-resources.md — Curated RP2040 FreeRTOS links and CMake snippets
- /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/ttmp/2025/11/16/FILM-DEV-RTOS-001-rtos-hello-world/various/gpt-5-pro-free-rtos-design.md — Background mapping document


## 2025-11-16

Created rtos/led-tutorial subdirectory with minimal FreeRTOS example: CMakeLists.txt, main.c with LED blink task, and README

### Related Files

- rtos/led-tutorial/CMakeLists.txt — CMake configuration linking pico_stdlib and freertos_kernel with heap_4.c
- rtos/led-tutorial/README.md — Build and flash instructions
- rtos/led-tutorial/src/main.c — FreeRTOS task implementation blinking LED and printing over USB CDC


## 2025-11-16

Fixed FreeRTOS-Kernel path in CMakeLists.txt to point to project root (../../FreeRTOS-Kernel)

### Related Files

- rtos/led-tutorial/CMakeLists.txt — Corrected path to FreeRTOS-Kernel


## 2025-11-16

Completed build process: installed toolchain, cloned SDKs, created FreeRTOSConfig.h, fixed linker errors (portasm.c, application functions), successfully built UF2 firmware

### Related Files

- rtos/led-tutorial/CMakeLists.txt — Added portasm.c to build
- rtos/led-tutorial/FreeRTOSConfig.h — Created minimal config for RP2040
- rtos/led-tutorial/src/main.c — Added required FreeRTOS application functions


## 2025-11-16

Converted pico-sdk and FreeRTOS-Kernel to git submodules for better version control and reproducibility

### Related Files

- .gitmodules — Submodule configuration
- FreeRTOS-Kernel — Now tracked as submodule (V10.4.0)
- pico-sdk — Now tracked as submodule (v2.2.0)


## 2025-11-16

Disabled USB CDC (enabled UART), added Pico W LED support using cyw43, rebuilt UF2. This addresses USB enumeration hangs and onboard LED differences on Pico W.

### Related Files

- rtos/led-tutorial/CMakeLists.txt — USB off
- rtos/led-tutorial/src/main.c — Conditional cyw43 LED control; init if supported


## 2025-11-16

Explained Pico W LED control via CYW43 (not GPIO 25), disabled USB CDC to isolate enumeration issues, noted FreeRTOS config review and suggested stack sizing adjustments.

### Related Files

- rtos/led-tutorial/CMakeLists.txt — UART stdio on; USB off; Pico W link conditional
- rtos/led-tutorial/src/main.c — Conditional LED path for Pico vs Pico W


## 2025-11-16

Built Pico W variant (PICO_BOARD=pico_w) with CYW43 LED path active and UART stdio; UF2 ready to flash

### Related Files

- rtos/led-tutorial/build/pico_freertos_led_tutorial.uf2 — Pico W build artifact


## 2025-11-16

Added debug playbook for no-blink triage (scope + UART), clarified Pico vs Pico W LED control and RTOS debugging steps

### Related Files

- ttmp/2025/11/16/FILM-DEV-RTOS-001-rtos-hello-world/playbook/02-debug-no-blink-on-pico-or-pico-w.md — New playbook


## 2025-11-16

Adjusted FreeRTOSConfig.h for RP2040: 32-bit ticks via configUSE_16_BIT_TICKS=0 (removed TICK_TYPE_WIDTH), increased configMINIMAL_STACK_SIZE and TIMER stack to 256, enabled time slicing. Rebuilt Pico W UF2.

### Related Files

- rtos/led-tutorial/FreeRTOSConfig.h — Config fixes and safer stack sizes


## 2025-11-16

Wrap-up: LED still not blinking; added tasks for heartbeat scope test, UART logging, stack tuning, CDC re-enable, SDK blink sanity-check, and cyw43 arch variant consideration

### Related Files

- /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/ttmp/2025/11/16/FILM-DEV-RTOS-001-rtos-hello-world/tasks.md — Next-step tasks added


## 2025-11-16

Added handover playbook (work-on-film-dev-rtos-001.md) to guide next agent through docmgr-driven workflow and current project state

### Related Files

- /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/ttmp/2025/11/16/FILM-DEV-RTOS-001-rtos-hello-world/playbook/work-on-film-dev-rtos-001.md — New handover playbook


## 2025-11-16

Set pico_w as default board in LED tutorial CMake; added wiring playbook for external LED on GP2 (with resistor)

### Related Files

- /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/rtos/led-tutorial/CMakeLists.txt — Default board change and options
- /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/ttmp/2025/11/16/FILM-DEV-RTOS-001-rtos-hello-world/playbook/03-external-led-wiring-pico-w.md — New wiring guide


## 2025-11-16

Corrected Pico W pin numbering in external LED wiring playbook (left increases 1→20; right decreases 40→21)

### Related Files

- /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/ttmp/2025/11/16/FILM-DEV-RTOS-001-rtos-hello-world/playbook/03-external-led-wiring-pico-w.md — Pin numbering fixed per board convention


## 2025-11-16

Set PICOTOOL_FORCE_FETCH_FROM_GIT=ON by default in LED tutorial CMake to prevent picotool version mismatches during configure

### Related Files

- /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/rtos/led-tutorial/CMakeLists.txt — Default picotool fetch flag added


## 2025-11-16

Configured PICOTOOL_FETCH_FROM_GIT_PATH to /home/manuel/.cache/picotool so picotool builds are shared across projects; keeps CMake output quiet and speeds rebuilds

### Related Files

- rtos/led-tutorial/CMakeLists.txt — Added default PICOTOOL_FETCH_FROM_GIT_PATH


## 2025-11-16

Added detailed bug report & analysis with scope-driven diagnostic plan; RTOS LED fails post pre-blink on Pico W

### Related Files

- /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/ttmp/2025/11/16/FILM-DEV-RTOS-001-rtos-hello-world/analysis/01-rtos-led-not-blinking-bug-report.md — New analysis doc for intern

