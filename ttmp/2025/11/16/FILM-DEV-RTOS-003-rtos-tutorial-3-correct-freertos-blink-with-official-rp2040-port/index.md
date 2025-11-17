---
Title: 'RTOS Tutorial 3: Correct FreeRTOS Blink with Official RP2040 Port'
Ticket: FILM-DEV-RTOS-003
Status: active
Topics:
    - rtos
DocType: index
Intent: long-term
Owners: []
RelatedFiles:
    - Path: /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/FreeRTOS-Kernel/portable/ThirdParty/GCC/RP2040/CMakeLists.txt
      Note: Scope propagation of SDK version vars (suspected cause)
    - Path: /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/FreeRTOS-Kernel/portable/ThirdParty/GCC/RP2040/port.c
      Note: Official RP2040 port with divider save/restore
    - Path: /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/pico-sdk/tools/CMakeLists.txt
      Note: pioasm find_package call location
    - Path: /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/rtos/led-tutorial-3/CMakeLists.txt
      Note: Finalized import order (SDK first
    - Path: /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/rtos/led-tutorial-3/blink/CMakeLists.txt
      Note: Blink executable linking FreeRTOS-Kernel-Heap4
    - Path: /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/rtos/led-tutorial-3/blink/FreeRTOSConfig.h
      Note: Enabled event groups and timers for RP2040 ISR path
    - Path: /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/rtos/led-tutorial-3/blink/main.c
      Note: 3-LED diagnostics
    - Path: /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/ttmp/2025/11/16/FILM-DEV-RTOS-003-rtos-tutorial-3-correct-freertos-blink-with-official-rp2040-port/analysis/01-bug-report-pico-sdk-cmake-build-failure.md
      Note: Updated with root cause analysis and Workaround 4
    - Path: /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/ttmp/2025/11/16/FILM-DEV-RTOS-003-rtos-tutorial-3-correct-freertos-blink-with-official-rp2040-port/playbook/01-rp2040-freertos-from-scratch.md
      Note: Playbook to create RP2040 FreeRTOS firmware end-to-end
    - Path: /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/ttmp/2025/11/16/FILM-DEV-RTOS-003-rtos-tutorial-3-correct-freertos-blink-with-official-rp2040-port/various/02-implementation-diary-build-unblock-and-rp2040-port.md
      Note: Full diary of build unblock and RP2040 port fixes
ExternalSources: []
Summary: ""
LastUpdated: 2025-11-16T20:32:46.010858116-05:00
---





# RTOS Tutorial 3: Correct FreeRTOS Blink with Official RP2040 Port

## Overview

<!-- Provide a brief overview of the ticket, its goals, and current status -->

## Key Links

- **Related Files**: See frontmatter RelatedFiles field
- **External Sources**: See frontmatter ExternalSources field

## Status

Current status: **active**

## Topics

- rtos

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
