---
Title: Playbook — Build RP2040 FreeRTOS Firmware from Scratch (Pico SDK + Official Port)
Ticket: FILM-DEV-RTOS-003
Status: active
Topics:
    - rtos
    - build-system
DocType: playbook
Intent: long-term
Owners: []
RelatedFiles:
    - /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/rtos/led-tutorial-3/CMakeLists.txt
    - /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/rtos/led-tutorial-3/blink/FreeRTOSConfig.h
    - /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/FreeRTOS-Kernel/portable/ThirdParty/GCC/RP2040/FreeRTOS_Kernel_import.cmake
ExternalSources:
    - pico-examples/freertos/hello_freertos/
Summary: "Step-by-step guide to create and build an RP2040 (Pico/Pico W) FreeRTOS firmware using the official RP2040 FreeRTOS port and the Pico SDK"
LastUpdated: 2025-11-17
---

# Playbook — Build RP2040 FreeRTOS Firmware from Scratch

This playbook walks you from an empty folder to a working FreeRTOS firmware for RP2040 (Pico/Pico W) using:
- Raspberry Pi Pico SDK (CMake-based)
- Official FreeRTOS RP2040 port (`FreeRTOS-Kernel/portable/ThirdParty/GCC/RP2040`)

It encodes lessons learned from FILM-DEV-RTOS-002 (debate + research) and FILM-DEV-RTOS-003 (this ticket).

## 1) Prerequisites

- Toolchain and tools:
  - `arm-none-eabi-gcc` (13.x verified)
  - `cmake` (3.13+)
  - `python3`
  - `picotool` (optional but recommended)
- Sources:
  - Pico SDK (with submodules)
  - FreeRTOS-Kernel (v11.2.0 recommended; official RP2040 port included)

Verify:
```bash
arm-none-eabi-gcc --version && cmake --version && python3 --version
```

## 2) Fetch SDK and Kernel

```bash
cd /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico &&
git -C pico-sdk describe --tags || true &&
git -C pico-sdk submodule update --init --recursive &&
git -C FreeRTOS-Kernel rev-parse --short HEAD || true
```

Notes:
- SDK 2.2.0 verified; ensure submodules (cyw43-driver, lwip, tinyusb, etc.) are initialized.

## 3) Project Layout (minimal)

Example tree:
```
your-project/
  CMakeLists.txt
  pico_sdk_import.cmake         # copied from <PICO_SDK_PATH>/external/
  blink/
    CMakeLists.txt
    main.c
    FreeRTOSConfig.h
```

Recommended imports:
- Include Pico SDK import first (establishes `PICO_PLATFORM` early).
- Include FreeRTOS RP2040 import from the kernel path (don’t rely on stale copies).

## 4) Root CMakeLists.txt

Minimal example:
```cmake
cmake_minimum_required(VERSION 3.13)

# Pull in SDK first (sets PICO_PLATFORM=rp2040 when PICO_BOARD is pico/pico_w)
include(pico_sdk_import.cmake)

# Pull in FreeRTOS RP2040 import directly from the kernel
set(FREERTOS_KERNEL_PATH "/home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/FreeRTOS-Kernel")
include("${FREERTOS_KERNEL_PATH}/portable/ThirdParty/GCC/RP2040/FreeRTOS_Kernel_import.cmake")

project(my_rp2040_freertos C CXX ASM)
set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

# Ensure SDK version variables exist (harmless; useful for some envs)
include("${PICO_SDK_PATH}/pico_sdk_version.cmake")
pico_sdk_init()

add_subdirectory(blink)
```

Common pitfalls avoided:
- Don’t manually include `generate_config_header.cmake` — the SDK orchestrates header generation.
- Include the SDK import before the FreeRTOS import so port selection is correct.

## 5) `blink/CMakeLists.txt`

Link the kernel and heap via official targets:
```cmake
add_executable(app
    main.c
)

target_link_libraries(app PRIVATE
    pico_stdlib
    FreeRTOS-Kernel-Heap4
)

pico_add_extra_outputs(app)
```

Optionally add:
```cmake
# For Pico W LED support when cyw43 is available
# target_link_libraries(app PRIVATE pico_cyw43_arch_none)
```

## 6) `blink/FreeRTOSConfig.h` (Essentials)

Critical mappings and kernel features (RP2040):
```c
#define vPortSVCHandler     isr_svcall
#define xPortPendSVHandler  isr_pendsv
#define xPortSysTickHandler isr_systick

#define configTICK_TYPE_WIDTH_IN_BITS  TICK_TYPE_WIDTH_32_BITS
#define configNUMBER_OF_CORES          1

#define configUSE_EVENT_GROUPS         1
#define configUSE_TIMERS               1
#undef  INCLUDE_xTimerPendFunctionCall
#define INCLUDE_xTimerPendFunctionCall 1
```

Recommended diagnostics (from our tutorials):
```c
#define configCHECK_FOR_STACK_OVERFLOW 2
#define configUSE_MALLOC_FAILED_HOOK   1
#define configASSERT(x)                if(!(x)) __builtin_trap()
```

## 7) Build

```bash
cd your-project &&
PICO_SDK_PATH=/home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/pico-sdk \
FREERTOS_KERNEL_PATH=/home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/FreeRTOS-Kernel \
cmake -S . -B build -DPICO_BOARD=pico_w -Wno-dev &&
cmake --build build -j
```

Artifacts:
- `build/blink/app.elf`, `.uf2`, etc.

## 8) Flash

Using picotool:
```bash
picotool info -a build/blink/app.elf
picotool load -x build/blink/app.elf
```

Or UF2:
1. Hold BOOTSEL, plug USB.
2. Copy `app.uf2` to the mass-storage device.

## 9) Troubleshooting

- SDK `pioasm` version error (".."):
  - Cause: undefined `PICO_SDK_VERSION_*` in some environments.
  - Fixes:
    - Add: `include("${PICO_SDK_PATH}/pico_sdk_version.cmake")` before `pico_sdk_init()`, or
    - Pass at configure: `-DPICO_SDK_VERSION_MAJOR=2 -DPICO_SDK_VERSION_MINOR=2 -DPICO_SDK_VERSION_REVISION=0`

- Wrong port selected (RP2350 headers seen):
  - Include Pico SDK import before FreeRTOS import so `PICO_PLATFORM=rp2040` is known.

- Missing `xEventGroupSetBitsFromISR` at link:
  - Enable: `configUSE_EVENT_GROUPS=1`, `configUSE_TIMERS=1`, `INCLUDE_xTimerPendFunctionCall=1`

- Pre-scheduler hangs:
  - Use `busy_wait_ms` before `vTaskStartScheduler()`; avoid `sleep_ms` before scheduler starts.

## 10) References

- `pico-examples/freertos/hello_freertos/` — reference for kernel targets (`FreeRTOS-Kernel-Heap4`) and linking patterns.
- Official RP2040 port: `FreeRTOS-Kernel/portable/ThirdParty/GCC/RP2040/`
- Pico SDK: `pico-sdk/`

## 11) Save Future Research

- Save new notes under: `ttmp/YYYY-MM-DD/0X-*.md`
- Relate them with `docmgr relate --file-note "...:Why this file matters"`


