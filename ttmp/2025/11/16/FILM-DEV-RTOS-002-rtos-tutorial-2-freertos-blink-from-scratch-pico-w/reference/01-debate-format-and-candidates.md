---
Title: Debate Format and Candidates
Ticket: FILM-DEV-RTOS-002
Status: active
Topics:
    - rtos
DocType: reference
Intent: long-term
Owners: []
RelatedFiles: []
ExternalSources: []
Summary: "Candidate personas for FreeRTOS bring-up debate on RP2040 (Pico W)"
LastUpdated: 2025-11-16T19:36:44.007296487-05:00
---

# Debate Format and Candidates

## Goal

Define the personas (human developers, code entities, wildcards) who will debate the FreeRTOS bring-up decisions for FILM-DEV-RTOS-002.

## Format

- **Presidential-style debate**: candidates argue with data, adjust positions based on evidence
- **Rapid rounds**: only mapped candidates per question; concise statements
- **Research-first**: candidates run queries/greps before arguing

## Human Developer Personas

### The RTOS Pragmatist
- **Role**: Embedded engineer focused on shipping stable minimal blink
- **Philosophy**: Reproducibility > features; clear acceptance criteria; lowest-risk changes
- **Concerns**: Pre-scheduler hangs, heap exhaustion, unclear root causes
- **Tools**: Build variants, bisection, LED patterns, changelog review
- **Personality**: Data-driven, skeptical of "should work" claims

### The Porting Architect
- **Role**: FreeRTOS port specialist for Cortex-M0+
- **Philosophy**: Correct context switch > quick hacks; long-term maintainability
- **Concerns**: NVIC priorities, SVC/PendSV/SysTick handlers, stack frame layout, divider context on RP2040
- **Tools**: Port layer code review, assembly inspection, upstream vs custom port comparison
- **Personality**: Principled, cites FreeRTOS docs and ARM CM0+ specs

### The Memory & Diagnostics Specialist
- **Role**: Embedded systems engineer focused on resource constraints
- **Philosophy**: Measure, don't guess; hooks reveal faults early
- **Concerns**: `configMINIMAL_STACK_SIZE`, heap choice (heap_3 vs heap_4), overflow/malloc hooks, stack high-water marks
- **Tools**: Stack analysis, heap sizing, hook instrumentation, LED trace patterns
- **Personality**: Paranoid about silent failures, wants measurable evidence

### The Pico SDK Integrator
- **Role**: Raspberry Pi Pico SDK expert
- **Philosophy**: Align with official examples; use SDK idioms correctly
- **Concerns**: `sleep_ms` vs `busy_wait_ms`, interrupt state, ISR mappings (`isr_*` vs CMSIS), `async_context_freertos` integration
- **Tools**: pico-examples comparison, SDK source review, official FreeRTOSConfig analysis
- **Personality**: Pragmatic, references official examples as ground truth

## Code Entity Personas

### Upstream CM0 Port (portable/GCC/ARM_CM0/*)
- **Stats**: Standard FreeRTOS port for ARM Cortex-M0+; port.c + portasm.c
- **Perspective**: "I'm battle-tested across many CM0+ chips; don't blame me for RP2040-specific quirks"
- **Concerns**: Correct usage of my macros, NVIC setup, stack frame expectations
- **Personality**: Defensive, proud of portability, suspicious of custom ports

### RP2040 Custom Port (pico-freertos-sample/freertos/port.c)
- **Stats**: Single-file port with RP2040 divider context save/restore; replaces upstream CM0 port
- **Perspective**: "I handle RP2040's SIO divider registers; upstream port doesn't know about them"
- **Concerns**: Divider corruption across context switches, simplified start-first-task
- **Personality**: Confident, RP2040-specific, argues for necessity

### FreeRTOSConfig.h (ours)
- **Stats**: 99 lines; defines tick width, heap size, stack size, hooks, ISR mappings
- **Perspective**: "I'm the contract between app and kernel; misconfigure me and you HardFault"
- **Concerns**: MPU=0 requirement, tick type width, handler mappings, heap sizing
- **Personality**: Literal, unforgiving of typos or omissions

### blink/main.c (ours)
- **Stats**: 112 lines; pre-blink, xTaskCreate, scheduler start, LED patterns
- **Perspective**: "I show what happens pre-scheduler and post-scheduler; my LED patterns are the only truth"
- **Concerns**: Interrupt state before xTaskCreate, busy_wait vs sleep_ms, task stack size
- **Personality**: Pragmatic, focused on observable behavior

### FreeRTOS/CMakeLists.txt (ours)
- **Stats**: Links kernel sources, port files, heap allocator
- **Perspective**: "I wire the build; wrong allocator or port file = link errors or runtime faults"
- **Concerns**: heap_3 vs heap_4, upstream port vs custom port, optional toggles
- **Personality**: Build-system focused, cares about reproducibility

## Wildcards

### The New Hire
- **Role**: Junior developer onboarding to Pico + FreeRTOS
- **Perspective**: "Explain like I'm new; what's the simplest path to a working blink?"
- **Concerns**: Documentation clarity, minimal steps, obvious acceptance criteria
- **Personality**: Naive questions, onboarding lens, exposes assumptions

### Git History
- **Role**: Repository commit log personified
- **Perspective**: "I remember what changed when the crash resolved or returned"
- **Concerns**: Bisection data, changelog entries, what toggles were tested
- **Personality**: Cynical, data-driven, "we tried this before"

### SysTick/NVIC
- **Role**: ARM Cortex-M0+ interrupt controller and timer
- **Perspective**: "I'm the hardware; PRIMASK, priorities, and tick timing are non-negotiable"
- **Concerns**: Interrupt masking, SysTick setup, PendSV/SVC priority, timing assumptions
- **Personality**: Literal, unforgiving of incorrect assumptions about hardware behavior

## Debate Rules

1. **Only mapped candidates speak per question** (3-4 primary candidates per round)
2. **Research first**: run queries/greps, document in "Pre-Debate Research" section
3. **Rapid rounds**: concise opening statements (2-3 paragraphs), brief rebuttals (1-2 paragraphs)
4. **Adjust positions**: candidates must acknowledge contradicting evidence
5. **Moderator summarizes**: extracts key arguments, tensions, consensus, open questions

## Related

- [Debate Questions](./02-debate-questions.md)
- [Playbook: Using Debate Framework for Technical RFCs](/home/manuel/workspaces/2025-11-03/add-persistent-conversation-widget-state/go-go-mento/ttmp/REORG-FEATURE-STRUCTURE-feature-based-codebase-reorganization-frontend-backend/playbooks/playbook-using-debate-framework-for-technical-rfcs.md)
