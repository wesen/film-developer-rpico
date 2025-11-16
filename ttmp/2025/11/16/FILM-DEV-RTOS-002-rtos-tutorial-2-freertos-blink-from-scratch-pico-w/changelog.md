# Changelog

## 2025-11-16

- Initial workspace created


## 2025-11-16

Reviewed docmgr how-to-use; confirmed ticket, docs, relate, changelog flows.


## 2025-11-16

Created ticket FILM-DEV-RTOS-002 for RTOS tutorial 2 (topic: rtos).


## 2025-11-16

Seeded tutorial doc at rtos/led-tutorial-2/various/02-gpt-5-pro-from-scratch-blink.md from known-good baseline.


## 2025-11-16

Related the tutorial file to the ticket for discoverability and review context.


## 2025-11-16

Next: assemble minimal buildable project using Pico SDK + FreeRTOS-Kernel; verify LED on GP2 blinks; iterate docs.


## 2025-11-16

Implemented minimal FreeRTOS blink project under rtos/led-tutorial-2; configured CMake with Pico SDK; built successfully.


## 2025-11-16

Build artifact: rtos/led-tutorial-2/build/blink/freertos_blink_2.uf2 (copy to BOOTSEL mass storage to flash).


## 2025-11-16

Instrumented xTaskCreate status (error pattern: 2 short blinks) and added HardFault LED pattern (4 short blinks) to diagnose pre-scheduler crashes; increased task stack to 512 words.


## 2025-11-16

Switched post-create and error patterns to busy_wait_ms to avoid dependence on interrupts; forced portENABLE_INTERRUPTS() after xTaskCreate; increased FreeRTOS heap to 32KB.


## 2025-11-16

Bisection: all toggles stable (portENABLE_INTERRUPTS, busy_wait vs sleep, stack size, heap size). Root fix likely FreeRTOSConfig.h updates (configENABLE_MPU=0 and tick width). Enabled scheduler; blink task runs.

