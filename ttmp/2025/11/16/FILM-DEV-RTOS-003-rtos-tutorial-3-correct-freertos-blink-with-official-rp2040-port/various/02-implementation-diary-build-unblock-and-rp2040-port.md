---
Title: Implementation Diary — Build Unblock and RP2040 Port Fixes
Ticket: FILM-DEV-RTOS-003
Status: active
Topics:
    - rtos
    - build-system
DocType: various
Intent: long-term
Owners: []
RelatedFiles:
    - /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/rtos/led-tutorial-3/CMakeLists.txt
    - /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/rtos/led-tutorial-3/blink/FreeRTOSConfig.h
    - /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/pico-sdk/tools/CMakeLists.txt
    - /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/FreeRTOS-Kernel/portable/ThirdParty/GCC/RP2040/FreeRTOS_Kernel_import.cmake
ExternalSources:
    - pico-examples/freertos/hello_freertos/
Summary: "Full diary of unblocking CMake configure, fixing RP2040 port selection, and enabling required FreeRTOS features to complete the build"
LastUpdated: 2025-11-17
---

# Implementation Diary — Build Unblock and RP2040 Port Fixes

## Context

- Ticket: FILM-DEV-RTOS-003 — led-tutorial-3 uses the official RP2040 FreeRTOS port.
- Blocker: CMake error from Pico SDK (`pioasm find_package called with invalid argument ".."`), plus subsequent port/feature issues.

## Step 1 — Reproduce and Localize the SDK pioasm Error

Commands:
```bash
cd /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/rtos/led-tutorial-3 &&
PICO_SDK_PATH=/home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/pico-sdk \
FREERTOS_KERNEL_PATH=/home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/FreeRTOS-Kernel \
cmake -S . -B build -DPICO_BOARD=pico_w
```

Observation:
- Fails during `pico_generate_pio_header()` → `pico_init_pioasm()` → `find_package(pioasm ...)` with malformed version string (`".."`).

Root cause:
- `pico-sdk/tools/CMakeLists.txt` assembles `pioasm_VERSION_REQUIRED` from `PICO_SDK_VERSION_{MAJOR,MINOR,REVISION}`.
- Those variables were undefined in our configure context, resulting in `".."`.

Quick unblock:
```bash
cd rtos/led-tutorial-3 &&
PICO_SDK_PATH=/…/pico-sdk FREERTOS_KERNEL_PATH=/…/FreeRTOS-Kernel \
cmake -S . -B build -DPICO_BOARD=pico_w \
      -DPICO_SDK_VERSION_MAJOR=2 -DPICO_SDK_VERSION_MINOR=2 -DPICO_SDK_VERSION_REVISION=0
```
→ Configure succeeded, confirming diagnosis.

## Step 2 — Solidify Configure (No CLI -D Flags)

Adjust CMake to avoid scope pitfalls and ensure SDK platform is established before FreeRTOS import:

- Include Pico SDK import first (so `PICO_PLATFORM=rp2040` is set).
- Include FreeRTOS RP2040 import from the kernel path (avoid stale copies).
- Do not manually include `generate_config_header.cmake` (the SDK already handles it; doing so caused a duplicate generator error).

File: `rtos/led-tutorial-3/CMakeLists.txt` (key points)
```cmake
include(pico_sdk_import.cmake)
set(FREERTOS_KERNEL_PATH "/home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/FreeRTOS-Kernel")
include("${FREERTOS_KERNEL_PATH}/portable/ThirdParty/GCC/RP2040/FreeRTOS_Kernel_import.cmake")
project(led_tutorial_3 C CXX ASM)
include("${PICO_SDK_PATH}/pico_sdk_version.cmake")
pico_sdk_init()
```

Result:
- Configure works reliably without the `-D PICO_SDK_VERSION_*` overrides.

## Step 3 — Fix Port Mismatch and Missing Symbols

Symptom:
- Build initially pulled RP2350 community headers (when platform wasn’t set early), then after ordering fix, linker errors:
  - `undefined reference to xEventGroupSetBitsFromISR`

Resolution:
- Enable required FreeRTOS features used by the RP2040 port:
  - `configUSE_EVENT_GROUPS 1`
  - `configUSE_TIMERS 1`
  - `INCLUDE_xTimerPendFunctionCall 1`

File: `rtos/led-tutorial-3/blink/FreeRTOSConfig.h` (key deltas)
```c
#define configUSE_EVENT_GROUPS                  1
#define configUSE_TIMERS                        1
#undef  INCLUDE_xTimerPendFunctionCall
#define INCLUDE_xTimerPendFunctionCall          1
```

Result:
- Link succeeds. Target `freertos_blink_3.elf` builds.

## Step 4 — Cross-check with pico-examples

- `pico-examples/freertos/hello_freertos` links `FreeRTOS-Kernel-Heap4` and `pico_async_context_freertos`.
- Our minimal blink deliberately omits async context to reduce moving parts; can be added later.

## Step 5 — Final Build

```bash
cd /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/rtos/led-tutorial-3 &&
PICO_SDK_PATH=/home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/pico-sdk \
FREERTOS_KERNEL_PATH=/home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/FreeRTOS-Kernel \
cmake -S . -B build -DPICO_BOARD=pico_w -Wno-dev && cmake --build build -j
```

Outcome:
- ✅ `blink/freertos_blink_3.elf` produced successfully using the official RP2040 port.

## Lessons Learned

- Establish `PICO_PLATFORM` early by including the SDK import first.
- Prefer including the RP2040 import from the kernel path rather than copying it into the project.
- The RP2040 port uses event groups from ISR via timer pend-calls — enabling timers and `INCLUDE_xTimerPendFunctionCall` is necessary.
- If `pioasm` version resolution ever fails in other environments, forcing `PICO_SDK_VERSION_*` on the CLI is a safe fallback.

## Next

- Optionally enable `pico_async_context_freertos` and the SDK interop defines for richer examples.
- Add UART diagnostics in addition to the LED patterns.


