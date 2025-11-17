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


## 2025-11-16

Wrote full investigation diary; root cause of pre-scheduler hang is sleep_ms with masked interrupts; ENABLE_MPU=0 required for CM0+; scheduler now HardFaults—next: add GP3/GP4 traces and overflow/malloc hooks.


## 2025-11-16

Added playbook: FreeRTOS Bring-up on RP2040 (Pico W) — Intern Guide; covered port options (RP2040 port.c), handler mappings, pre-scheduler pitfalls, allocator choices, hooks, and a clean test bed; cross-related our files and official/sample references.


## 2025-11-16

Completed 12-round debate on FreeRTOS bring-up decisions: pre-scheduler policy, port choice (RP2040 custom), allocator (heap_4), stack sizing, ISR mappings, diagnostics (hooks + LED traces), CMake toggles, async_context timing, acceptance criteria, and risk register.


## 2025-11-16

Key decisions: use busy_wait_ms pre-scheduler, RP2040 custom port for divider context, heap_4 with 32KB, enable overflow/malloc hooks, GP2/3/4 LED diagnostics, remove bisection toggles, defer async_context_freertos.


## 2025-11-16

CRITICAL FINDING: FreeRTOS V11.2.0 has official RP2040 port at portable/ThirdParty/GCC/RP2040/ with built-in divider save/restore; pico-freertos-sample is 4 years old and obsolete.


## 2025-11-16

Our current led-tutorial-2 uses WRONG port (generic ARM_CM0); should use official RP2040 port; debate Round 3 conclusion was incorrect; created research findings doc with corrected recommendations.

