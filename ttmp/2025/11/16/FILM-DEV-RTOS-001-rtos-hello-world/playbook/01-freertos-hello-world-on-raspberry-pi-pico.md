---
Title: FreeRTOS Hello World on Raspberry Pi Pico
Ticket: FILM-DEV-RTOS-001
Status: active
Topics:
    - rtos
    - embedded
    - pico
DocType: playbook
Intent: long-term
Owners:
    - manuel
RelatedFiles: []
ExternalSources: []
Summary: ""
LastUpdated: 2025-11-16T15:08:53.721985135-05:00
---


# FreeRTOS Hello World on Raspberry Pi Pico

## Purpose

Bring up FreeRTOS on RP2040 (Pico) and run a minimal task that blinks the onboard LED and prints over USB serial. End state: repeatable build + flash + verify.

## Environment Assumptions

- Linux workstation with bash
- Packages: `cmake`, `ninja-build` (or `make`), `gcc-arm-none-eabi`, `gdb-multiarch`, `picotool`, `git`
- Raspberry Pi Pico (or Pico W / Pico 2), USB cable

## Commands

End‑to‑end bring‑up (fresh workspace). Adjust paths as needed.

```bash
# 1) Install tools (Ubuntu/Debian)
sudo apt update && sudo apt install -y cmake ninja-build gcc-arm-none-eabi gdb-multiarch picotool git && \

# 2) Fetch Pico SDK and FreeRTOS Kernel side-by-side with your project root
git clone https://github.com/raspberrypi/pico-sdk.git && \
cd pico-sdk && git submodule update --init && cd .. && \
git clone https://github.com/FreeRTOS/FreeRTOS-Kernel.git && \

# 3) Export Pico SDK path for this shell
export PICO_SDK_PATH="$PWD/pico-sdk" && \

# 4) Create a minimal project (CMakeLists.txt + main.c)
cat > CMakeLists.txt <<'EOF'
cmake_minimum_required(VERSION 3.13)
include($ENV{PICO_SDK_PATH}/pico_sdk_init.cmake)
project(pico_freertos_hello C CXX ASM)
pico_sdk_init()

set(FREERTOS_KERNEL_PATH ${CMAKE_SOURCE_DIR}/FreeRTOS-Kernel)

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

add_executable(pico_freertos_hello
    src/main.c
)
target_link_libraries(pico_freertos_hello
    pico_stdlib
    hardware_gpio
    freertos_kernel
)
pico_enable_stdio_usb(pico_freertos_hello 1)
pico_enable_stdio_uart(pico_freertos_hello 0)
pico_add_extra_outputs(pico_freertos_hello)
EOF

cat > src/main.c <<'EOF'
#include "pico/stdlib.h"
#include "hardware/gpio.h"
#include "FreeRTOS.h"
#include "task.h"
#include <stdio.h>

#ifndef PICO_DEFAULT_LED_PIN
#define PICO_DEFAULT_LED_PIN 25
#endif

static void hello_task(void *arg) {
    (void)arg;
    const uint led = PICO_DEFAULT_LED_PIN;
    gpio_init(led);
    gpio_set_dir(led, true);
    while (1) {
        gpio_put(led, 1);
        printf("Hello from FreeRTOS!\\n");
        vTaskDelay(pdMS_TO_TICKS(500));
        gpio_put(led, 0);
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

int main(void) {
    stdio_init_all();
    xTaskCreate(hello_task, "hello", 512, NULL, tskIDLE_PRIORITY + 1, NULL);
    vTaskStartScheduler();
    while (1) { tight_loop_contents(); }
    return 0;
}
EOF

# 5) Configure and build (Ninja)
cmake -S . -B build -G Ninja && cmake --build build && \

# 6) Flash: hold BOOTSEL, plug Pico, then copy UF2 or use picotool
# Option A: drag-and-drop build/pico_freertos_hello.uf2 to RPI-RP2 mass storage
# Option B: use picotool if USB mode supports it
picotool load -f build/pico_freertos_hello.uf2
```

## Exit Criteria

- LED blinks at ~1 Hz
- USB CDC serial prints “Hello from FreeRTOS!” repeatedly
- Build is reproducible via `cmake --build build`

## Notes

- RP2040 is Cortex‑M0+, so use `portable/GCC/ARM_CM0` and include `heap_4.c`.
- If serial output is not visible, wait a few seconds after power‑up and connect to the USB CDC device (e.g., `/dev/ttyACM*`) at any baud; or enable UART instead.
- If you prefer submodules, replace step 2 with:
  - `git submodule add https://github.com/raspberrypi/pico-sdk.git`
  - `git submodule update --init --recursive`
  - `git submodule add https://github.com/FreeRTOS/FreeRTOS-Kernel.git`
