---
Title: FreeRTOS + RP2040 Resources
Ticket: FILM-DEV-RTOS-001
Status: active
Topics:
    - rtos
    - embedded
    - pico
DocType: reference
Intent: long-term
Owners:
    - manuel
RelatedFiles: []
ExternalSources: []
Summary: ""
LastUpdated: 2025-11-16T15:08:53.91308187-05:00
---


# FreeRTOS + RP2040 Resources

## Goal

Curated, copy/paste‑ready references for bringing up FreeRTOS on Raspberry Pi Pico (RP2040/Cortex‑M0+), integrating with the Pico C/C++ SDK via CMake.

## Context

RP2040 uses ARM Cortex‑M0+. Use the FreeRTOS Kernel GCC ARM_CM0 port. Typical integration pulls the kernel as a submodule or external dir, adds `heap_4.c`, and points includes to `portable/GCC/ARM_CM0`.

## Quick Reference

- FREERTOS kernel (GitHub): `https://github.com/FreeRTOS/FreeRTOS-Kernel`
- Pico SDK docs (PDF): `https://datasheets.raspberrypi.com/pico/raspberry-pi-pico-c-sdk.pdf`
- Getting started with Pico (PDF): `https://datasheets.raspberrypi.com/pico/getting-started-with-pico.pdf`
- FreeRTOS API reference: `https://www.freertos.org/a00106.html`
- Mastering FreeRTOS (free book): `https://www.freertos.org/media/2018/161204_Mastering_the_FreeRTOS_Real_Time_Kernel-A_Hands-On_Tutorial_Guide.pdf`

Minimal CMake (Option A: add as a simple library):

```cmake
set(FREERTOS_KERNEL_PATH ${CMAKE_CURRENT_LIST_DIR}/lib/FreeRTOS-Kernel)

add_library(freertos_kernel STATIC
    ${FREERTOS_KERNEL_PATH}/list.c
    ${FREERTOS_KERNEL_PATH}/queue.c
    ${FREERTOS_KERNEL_PATH}/tasks.c
    ${FREERTOS_KERNEL_PATH}/timers.c
    ${FREERTOS_KERNEL_PATH}/portable/GCC/ARM_CM0/port.c
    ${FREERTOS_KERNEL_PATH}/portable/MemMang/heap_4.c
)

target_include_directories(freertos_kernel PUBLIC
    ${FREERTOS_KERNEL_PATH}/include
    ${FREERTOS_KERNEL_PATH}/portable/GCC/ARM_CM0
)
```

Minimal CMake (Option B: if FreeRTOS‑Kernel provides CMakeLists in your version):

```cmake
set(FREERTOS_KERNEL_PATH ${CMAKE_CURRENT_LIST_DIR}/lib/FreeRTOS-Kernel)
add_subdirectory(${FREERTOS_KERNEL_PATH} freertos)
# The imported target name may vary; link to the kernel target
target_link_libraries(my_app PRIVATE FreeRTOS-Kernel)
```

## Usage Examples

- Configure toolchain and environment:

```bash
sudo apt install -y cmake ninja-build gcc-arm-none-eabi gdb-multiarch picotool
# Pico SDK
git clone https://github.com/raspberrypi/pico-sdk.git
cd pico-sdk && git submodule update --init && cd ..
export PICO_SDK_PATH=$PWD/pico-sdk
# FreeRTOS Kernel
git clone https://github.com/FreeRTOS/FreeRTOS-Kernel.git lib/FreeRTOS-Kernel
```

- Link FreeRTOS into your Pico app target:

```cmake
target_link_libraries(my_app
    pico_stdlib
    hardware_gpio
    freertos_kernel   # from Option A above
)
```

## Related

- Ticket playbook with detailed steps: see `playbook/01-freertos-hello-world-on-raspberry-pi-pico.md`
- RP2040 datasheet: `https://datasheets.raspberrypi.com/rp2040/rp2040-datasheet.pdf`
- FreeRTOS config reference: `https://www.freertos.org/FreeRTOS-Quick-Start-Guide.html`
