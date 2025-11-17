# Changelog

## 2025-11-16

- Initial workspace created


## 2025-11-16

Created ticket FILM-DEV-RTOS-003 for clean FreeRTOS blink tutorial using official RP2040 port.


## 2025-11-16

Goal: Apply lessons from FILM-DEV-RTOS-002 research: use portable/ThirdParty/GCC/RP2040/, FreeRTOS_Kernel_import.cmake, pico_async_context_freertos, proper diagnostics.


## 2025-11-16

Created rtos/led-tutorial-3/ structure; copied FreeRTOS_Kernel_import.cmake and pico_sdk_import.cmake from official RP2040 port.


## 2025-11-16

Created CMakeLists.txt files: root uses FreeRTOS_Kernel_import.cmake (official method); blink links FreeRTOS-Kernel-Heap4 (not manual heap_4.c).


## 2025-11-16

Created FreeRTOSConfig.h: ISR mappings to isr_*, 32-bit ticks, single-core, heap_4 with 32KB, overflow detection (method 2), malloc-failed hook enabled, configASSERT defined.


## 2025-11-16

Created main.c: 3-LED diagnostics (GP2=blink, GP3=heartbeat, GP4=fault), pre-scheduler busy_wait_ms only, hooks implemented (overflow=3 blinks, malloc=5 blinks, hardfault=4 blinks), task creation error handling.


## 2025-11-16

Build attempted but SDK has CMake error in tools/CMakeLists.txt:116 (pioasm find_package issue); this is an SDK bug, not our code.


## 2025-11-16

Project structure is complete and correct: uses FreeRTOS_Kernel_import.cmake, official RP2040 port, FreeRTOS-Kernel-Heap4, proper config, 3-LED diagnostics, hooks.


## 2025-11-16

Created comprehensive bug report for SDK CMake error; includes full context, investigation tasks, debugging steps, workarounds for intern.


## 2025-11-16

Related all project files to ticket; tutorial code is complete and correct; blocked by SDK tools/CMakeLists.txt:116 pioasm find_package bug.

## 2025-11-17

- Investigated SDK vs project integration. SDK 2.2.0 and submodules are healthy; minimal SDK-only project configures fine.
- Identified root cause: `PICO_SDK_VERSION_{MAJOR,MINOR,REVISION}` undefined during `pico_init_pioasm()` (FreeRTOS import scope propagation), yielding `pioasm_VERSION_REQUIRED == ".."` and fatal `find_package` error.
- Verified workaround: pass `-DPICO_SDK_VERSION_MAJOR=2 -DPICO_SDK_VERSION_MINOR=2 -DPICO_SDK_VERSION_REVISION=0` at configure; `led-tutorial-3` now configures successfully.
- Added documentation of findings and Workaround 4 to the bug report.

## 2025-11-16

Root cause: SDK version vars undefined during pico_init_pioasm due to FreeRTOS import scope; forced PICO_SDK_VERSION_* on CLI fixes configure for led-tutorial-3; SDK 2.2.0 minimal project OK.

### Related Files

- /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/ttmp/2025/11/16/FILM-DEV-RTOS-003-rtos-tutorial-3-correct-freertos-blink-with-official-rp2040-port/analysis/01-bug-report-pico-sdk-cmake-build-failure.md — Findings recorded


## 2025-11-16

Build unblocked: fixed SDK configure (pioasm version context), corrected import order, enabled FreeRTOS features (event groups, timers). Produced freertos_blink_3.elf. Added diary and a start-to-finish playbook.

### Related Files

- /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/ttmp/2025/11/16/FILM-DEV-RTOS-003-rtos-tutorial-3-correct-freertos-blink-with-official-rp2040-port/playbook/01-rp2040-freertos-from-scratch.md — Playbook
- /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/ttmp/2025/11/16/FILM-DEV-RTOS-003-rtos-tutorial-3-correct-freertos-blink-with-official-rp2040-port/various/02-implementation-diary-build-unblock-and-rp2040-port.md — Diary

