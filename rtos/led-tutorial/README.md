# FreeRTOS LED Tutorial

A minimal FreeRTOS example for Raspberry Pi Pico that blinks the onboard LED and prints messages over USB serial.

## Prerequisites

- Linux workstation with bash
- Installed packages: `cmake`, `ninja-build`, `gcc-arm-none-eabi`, `gdb-multiarch`, `picotool`, `git`
- Raspberry Pi Pico (or Pico W / Pico 2), USB cable
- Pico SDK cloned and `PICO_SDK_PATH` environment variable set
- FreeRTOS-Kernel cloned alongside this project (in parent directory)

## Setup

1. Ensure `PICO_SDK_PATH` is set:
   ```bash
   export PICO_SDK_PATH=/path/to/pico-sdk
   ```

2. Ensure FreeRTOS-Kernel is cloned in the parent directory:
   ```bash
   # From project root
   git clone https://github.com/FreeRTOS/FreeRTOS-Kernel.git
   ```

## Build

```bash
cd rtos/led-tutorial
cmake -S . -B build -G Ninja
cmake --build build
```

## Flash

Option A: Drag and drop
- Hold BOOTSEL button on Pico
- Plug USB cable
- Copy `build/pico_freertos_led_tutorial.uf2` to the RPI-RP2 mass storage device

Option B: Use picotool
```bash
picotool load -f build/pico_freertos_led_tutorial.uf2
```

## Expected Behavior

- LED blinks at ~1 Hz (500ms on, 500ms off)
- USB CDC serial prints "Hello from FreeRTOS!" repeatedly
- Connect to `/dev/ttyACM*` at any baud rate to see serial output

## Architecture

- Uses FreeRTOS Kernel with GCC ARM_CM0 port (for Cortex-M0+)
- Single task (`hello_task`) that toggles LED and prints
- Uses `heap_4.c` memory allocator
- USB CDC for stdio output

## References

See the ticket documentation:
- `ttmp/2025/11/16/FILM-DEV-RTOS-001-rtos-hello-world/playbook/01-freertos-hello-world-on-raspberry-pi-pico.md`
- `ttmp/2025/11/16/FILM-DEV-RTOS-001-rtos-hello-world/reference/01-freertos-rp2040-resources.md`

