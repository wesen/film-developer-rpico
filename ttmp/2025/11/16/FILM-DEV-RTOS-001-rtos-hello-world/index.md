---
Title: RTOS Hello World
Ticket: FILM-DEV-RTOS-001
Status: active
Topics:
    - rtos
    - embedded
    - pico
DocType: index
Intent: long-term
Owners:
    - manuel
RelatedFiles:
    - Path: .gitmodules
      Note: Git submodule configuration for pico-sdk and FreeRTOS-Kernel
    - Path: /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/rtos/led-tutorial/CMakeLists.txt
      Note: Default pico_w
    - Path: /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/rtos/led-tutorial/FreeRTOSConfig.h
      Note: Tick/idle hooks on
    - Path: /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/rtos/led-tutorial/build/pico_freertos_led_tutorial.uf2
      Note: Latest Pico W UF2 artifact (UART stdio
    - Path: /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/rtos/led-tutorial/src/main.c
      Note: Added debug pins (GP3/GP4/GP5)
    - Path: /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/ttmp/2025/11/16/FILM-DEV-RTOS-001-rtos-hello-world/analysis/01-rtos-led-not-blinking-bug-report.md
      Note: Bug report and analysis for RTOS LED failure on Pico W (with scope plan)
    - Path: /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/ttmp/2025/11/16/FILM-DEV-RTOS-001-rtos-hello-world/design-doc/01-hello-world-scope-structure.md
      Note: Scope
    - Path: /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/ttmp/2025/11/16/FILM-DEV-RTOS-001-rtos-hello-world/playbook/01-freertos-hello-world-on-raspberry-pi-pico.md
      Note: 'Step-by-step bring-up: tools'
    - Path: /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/ttmp/2025/11/16/FILM-DEV-RTOS-001-rtos-hello-world/playbook/02-debug-no-blink-on-pico-or-pico-w.md
      Note: Debug playbook (scope + UART)
    - Path: /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/ttmp/2025/11/16/FILM-DEV-RTOS-001-rtos-hello-world/playbook/03-external-led-wiring-pico-w.md
      Note: External LED wiring instructions and pin map
    - Path: /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/ttmp/2025/11/16/FILM-DEV-RTOS-001-rtos-hello-world/playbook/work-on-film-dev-rtos-001.md
      Note: Handover prompt and workflow for next agent
    - Path: /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/ttmp/2025/11/16/FILM-DEV-RTOS-001-rtos-hello-world/reference/01-freertos-rp2040-resources.md
      Note: Curated links and CMake snippets for FreeRTOS on RP2040
    - Path: /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/ttmp/2025/11/16/FILM-DEV-RTOS-001-rtos-hello-world/various/01-implementation-diary-led-tutorial.md
      Note: Diary updated with full RTOS bring-up and debug notes
    - Path: /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/ttmp/2025/11/16/FILM-DEV-RTOS-001-rtos-hello-world/various/gpt-5-pro-free-rtos-design.md
      Note: Deep-dive notes mapping MicroPython project to C++/FreeRTOS
    - Path: FreeRTOS-Kernel
      Note: Git submodule for FreeRTOS Kernel (V10.4.0)
    - Path: build/pico_freertos_led_tutorial.uf2
      Note: Built firmware ready for flashing
    - Path: pico-sdk
      Note: Git submodule for Raspberry Pi Pico SDK (version 2.2.0)
    - Path: rtos/led-tutorial/CMakeLists.txt
      Note: CMake build configuration for FreeRTOS LED tutorial example
    - Path: rtos/led-tutorial/FreeRTOSConfig.h
      Note: FreeRTOS configuration file for RP2040 with minimal settings
    - Path: rtos/led-tutorial/README.md
      Note: Documentation and build instructions for the LED tutorial
    - Path: rtos/led-tutorial/src/main.c
      Note: Main source file implementing FreeRTOS task that blinks LED and prints over USB serial
    - Path: ttmp/2025/11/16/FILM-DEV-RTOS-001-rtos-hello-world/playbook/02-debug-no-blink-on-pico-or-pico-w.md
      Note: Step-by-step debug playbook using scope and UART serial
    - Path: ttmp/2025/11/16/FILM-DEV-RTOS-001-rtos-hello-world/various/01-implementation-diary-led-tutorial.md
      Note: Implementation diary documenting LED tutorial creation
ExternalSources: []
Summary: Bring up FreeRTOS on Raspberry Pi Pico and run a blinking LED task with USB serial logs.
LastUpdated: 2025-11-16T15:08:53.540919539-05:00
---
















# RTOS Hello World

## Overview

This ticket brings up FreeRTOS on Raspberry Pi Pico (RP2040) using the Pico C/C++ SDK. The deliverable is a minimal, reproducible firmware that:

- blinks the onboard LED from a FreeRTOS task
- prints logs over USB CDC
- is built via CMake/Ninja and flashed as UF2

This is the base for the later UI/timer/temperature modules outlined in the background design notes.

## Key Links

- Read first (in order):
  1) `playbook/01-freertos-hello-world-on-raspberry-pi-pico.md` — step‑by‑step bring‑up (tools → CMake → build → flash)
  2) `design-doc/01-hello-world-scope-structure.md` — scope, decisions, and implementation plan
  3) `reference/01-freertos-rp2040-resources.md` — canonical links + CMake snippets
  4) `various/gpt-5-pro-free-rtos-design.md` — deeper context mapping the MicroPython app to C++/FreeRTOS

- Related files: see the frontmatter `RelatedFiles` field for notes‑backed links
- External sources: see the frontmatter `ExternalSources` field

## Status

Current status: **active**

## Topics

- rtos
- embedded
- pico

## Getting Started (quick)

1. Follow the playbook to install toolchain and fetch `pico-sdk` and `FreeRTOS-Kernel`.
2. Build the minimal example with CMake/Ninja.
3. Flash the generated UF2; verify LED blink and USB serial logs.

## Tasks

See [tasks.md](./tasks.md) for the current task list.

## Changelog

See [changelog.md](./changelog.md) for recent changes and decisions.

## Structure

- design/ - Architecture and design documents
- reference/ - Prompt packs, API contracts, context summaries
- playbooks/ - Command sequences and test procedures
- scripts/ - Temporary code and tooling
- various/ - Working notes and research
- archive/ - Deprecated or reference-only artifacts
