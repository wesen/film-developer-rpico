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

