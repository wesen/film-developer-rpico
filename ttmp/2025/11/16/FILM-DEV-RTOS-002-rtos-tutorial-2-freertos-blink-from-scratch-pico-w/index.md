---
Title: 'RTOS Tutorial 2: FreeRTOS Blink from Scratch (Pico W)'
Ticket: FILM-DEV-RTOS-002
Status: active
Topics:
    - rtos
DocType: index
Intent: long-term
Owners: []
RelatedFiles:
    - Path: /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/pico-examples/freertos/FreeRTOSConfig.h
      Note: Wrapper to common config
    - Path: /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/pico-examples/freertos/FreeRTOSConfig_examples_common.h
      Note: Official config (1 kHz tick
    - Path: /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/pico-examples/freertos/hello_freertos/hello_freertos.c
      Note: Reference app using async_context_freertos
    - Path: /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/pico-freertos-sample/freertos/CMakeLists.txt
      Note: Links heap_3 and custom port.c
    - Path: /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/pico-freertos-sample/freertos/FreeRTOSConfig.h
      Note: Sample config (1/100 Hz tick
    - Path: /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/pico-freertos-sample/freertos/port.c
      Note: RP2040-tailored port (divider context + start-first-task)
    - Path: /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/rtos/led-tutorial-2/FreeRTOS/CMakeLists.txt
      Note: Upstream CM0 port vs optional RP2040 port wiring
    - Path: /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/rtos/led-tutorial-2/FreeRTOS/FreeRTOSConfig.h
      Note: Our FreeRTOS config during bring-up (handlers
    - Path: /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/rtos/led-tutorial-2/blink/main.c
      Note: Pre-scheduler patterns
    - Path: /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/ttmp/2025/11/16/FILM-DEV-RTOS-002-rtos-tutorial-2-freertos-blink-from-scratch-pico-w/analysis/01-root-cause-analysis-blink-bring-up-vs-examples.md
      Note: This analysis document
    - Path: /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/ttmp/2025/11/16/FILM-DEV-RTOS-002-rtos-tutorial-2-freertos-blink-from-scratch-pico-w/analysis/02-research-findings-official-rp2040-port-vs-custom-port.md
      Note: Research findings correcting debate conclusions
    - Path: /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/ttmp/2025/11/16/FILM-DEV-RTOS-002-rtos-tutorial-2-freertos-blink-from-scratch-pico-w/playbook/01-freertos-bring-up-on-rp2040-pico-w-intern-guide.md
      Note: Companion playbook used by this analysis
    - Path: /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/ttmp/2025/11/16/FILM-DEV-RTOS-002-rtos-tutorial-2-freertos-blink-from-scratch-pico-w/reference/01-debate-format-and-candidates.md
      Note: Debate personas (human
    - Path: /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/ttmp/2025/11/16/FILM-DEV-RTOS-002-rtos-tutorial-2-freertos-blink-from-scratch-pico-w/reference/02-debate-questions.md
      Note: 12 debate questions with candidate mappings
    - Path: /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/ttmp/2025/11/16/FILM-DEV-RTOS-002-rtos-tutorial-2-freertos-blink-from-scratch-pico-w/reference/03-debate-round-1.md
      Note: Round 1 - Pre-scheduler hang diagnosis
    - Path: /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/ttmp/2025/11/16/FILM-DEV-RTOS-002-rtos-tutorial-2-freertos-blink-from-scratch-pico-w/reference/04-debate-round-2.md
      Note: Round 2 - Minimal stable baseline
    - Path: /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/ttmp/2025/11/16/FILM-DEV-RTOS-002-rtos-tutorial-2-freertos-blink-from-scratch-pico-w/reference/05-debate-round-3.md
      Note: Round 3 - Port choice (RP2040 custom wins)
    - Path: /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/ttmp/2025/11/16/FILM-DEV-RTOS-002-rtos-tutorial-2-freertos-blink-from-scratch-pico-w/reference/06-debate-round-4.md
      Note: Round 4 - Allocator choice (heap_4 wins)
    - Path: /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/ttmp/2025/11/16/FILM-DEV-RTOS-002-rtos-tutorial-2-freertos-blink-from-scratch-pico-w/reference/07-debate-round-5.md
      Note: Round 5 - Stack sizing and verification
    - Path: /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/ttmp/2025/11/16/FILM-DEV-RTOS-002-rtos-tutorial-2-freertos-blink-from-scratch-pico-w/reference/08-debate-round-6.md
      Note: Round 6 - ISR mapping convention (isr_* required)
    - Path: /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/ttmp/2025/11/16/FILM-DEV-RTOS-002-rtos-tutorial-2-freertos-blink-from-scratch-pico-w/reference/09-debate-round-7.md
      Note: Round 7 - Pre-scheduler policy (busy_wait_ms)
    - Path: /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/ttmp/2025/11/16/FILM-DEV-RTOS-002-rtos-tutorial-2-freertos-blink-from-scratch-pico-w/reference/10-debate-round-8.md
      Note: Round 8 - Diagnostics (hooks + LED traces)
    - Path: /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/ttmp/2025/11/16/FILM-DEV-RTOS-002-rtos-tutorial-2-freertos-blink-from-scratch-pico-w/reference/11-debate-round-9.md
      Note: Round 9 - CMake toggles (keep stack/heap
    - Path: /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/ttmp/2025/11/16/FILM-DEV-RTOS-002-rtos-tutorial-2-freertos-blink-from-scratch-pico-w/reference/12-debate-round-10.md
      Note: Round 10 - async_context_freertos (defer to Phase 2)
    - Path: /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/ttmp/2025/11/16/FILM-DEV-RTOS-002-rtos-tutorial-2-freertos-blink-from-scratch-pico-w/reference/13-debate-round-11.md
      Note: Round 11 - Acceptance criteria (6 items)
    - Path: /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/ttmp/2025/11/16/FILM-DEV-RTOS-002-rtos-tutorial-2-freertos-blink-from-scratch-pico-w/reference/14-debate-round-12.md
      Note: Round 12 - Risk register (7 risks + mitigations)
    - Path: pico-examples/freertos/CMakeLists.txt
      Note: How official example wires FreeRTOS into Pico SDK
    - Path: pico-examples/freertos/FreeRTOSConfig_examples_common.h
      Note: Official example config (1kHz tick
    - Path: pico-examples/freertos/FreeRTOS_Kernel_import.cmake
      Note: Kernel import pattern used by official examples
    - Path: pico-examples/freertos/hello_freertos/hello_freertos.c
      Note: Reference app using async_context_freertos
    - Path: pico-freertos-sample/freertos/FreeRTOSConfig.h
      Note: Sample config (handlers
    - Path: pico-freertos-sample/freertos/port.c
      Note: RP2040-tuned FreeRTOS port (divider context & CM0+ start)
    - Path: rtos/led-tutorial-2/FreeRTOS/FreeRTOSConfig.h
      Note: Our core config used in the bring-up
    - Path: rtos/led-tutorial-2/blink/main.c
      Note: Minimal task
    - Path: rtos/led-tutorial-2/various/02-gpt-5-pro-from-scratch-blink.md
      Note: Tutorial write-up for minimal project
ExternalSources: []
Summary: ""
LastUpdated: 2025-11-16T18:10:36.534128604-05:00
---








# RTOS Tutorial 2: FreeRTOS Blink from Scratch (Pico W)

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
