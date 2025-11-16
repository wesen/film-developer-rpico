---
Title: Hello World Scope & Structure
Ticket: FILM-DEV-RTOS-001
Status: active
Topics:
    - rtos
    - embedded
    - pico
DocType: design-doc
Intent: long-term
Owners:
    - manuel
RelatedFiles: []
ExternalSources: []
Summary: ""
LastUpdated: 2025-11-16T15:08:54.070386619-05:00
---


# Hello World Scope & Structure

## Executive Summary

Run FreeRTOS on Raspberry Pi Pico and prove the toolchain, kernel integration, and minimal task scheduling by blinking the onboard LED and printing over USB serial. This is the baseline for subsequent modules (display, input, sensors).

## Problem Statement

We need a reproducible base firmware skeleton (SDK + FreeRTOS) to validate environment, linker setup, and cooperative timing before porting higher‑level components.

## Proposed Solution

Integrate the FreeRTOS Kernel (GCC ARM_CM0 port) alongside the Pico SDK. Build a single FreeRTOS task that toggles the LED and logs via stdio USB, sleeping with `vTaskDelay()`. Provide canonical CMake and file layout.

## Design Decisions

- Use FreeRTOS Kernel upstream rather than vendor forks (portability, documentation).
- Cortex‑M0+ port at `portable/GCC/ARM_CM0` (matches RP2040 core).
- Memory allocator: `heap_4.c` (best general‑purpose FreeRTOS heap).
- Console: USB CDC (`pico_enable_stdio_usb=1`) for easy logging.
- Build: CMake + Ninja; avoid IDE lock‑in.

## Alternatives Considered

- Bare‑metal loop with sleep: insufficient to exercise RTOS primitives.
- Other allocators (`heap_1`, `heap_2`, `heap_3`, `heap_5`): not needed for this minimal demo.
- UART logging: usable, but USB CDC provides easier host access by default.

## Implementation Plan

1) Install toolchain and `picotool`  
2) Fetch Pico SDK and FreeRTOS‑Kernel  
3) Wire kernel sources + includes + `heap_4.c` in CMake  
4) Implement `main.c` with one task and `vTaskStartScheduler()`  
5) Build UF2 and flash  
6) Verify LED and USB serial output  
7) Capture references, commands, and tasks in docmgr docs

## Open Questions

- Do we need UART fallback for boards without reliable USB CDC?
- Should we enable SMP later (2 cores) or remain single‑core for now?
- Preferred debug probe (SWD) for step debugging in later phases?

## References

- Playbook: `playbook/01-freertos-hello-world-on-raspberry-pi-pico.md`
- Reference: `reference/01-freertos-rp2040-resources.md`
- Pico SDK docs, FreeRTOS API/docs (see Reference)
