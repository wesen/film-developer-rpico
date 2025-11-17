---
Title: Debate Questions
Ticket: FILM-DEV-RTOS-002
Status: active
Topics:
    - rtos
DocType: reference
Intent: long-term
Owners: []
RelatedFiles: []
ExternalSources: []
Summary: "12 debate questions for FreeRTOS bring-up on RP2040 with candidate mappings"
LastUpdated: 2025-11-16T19:36:48.182307983-05:00
---

# Debate Questions

## Goal

Define the 12 debate questions for FILM-DEV-RTOS-002 with primary candidate mappings per round.

## Question Progression

### Foundation (Rounds 1-3)
1. **Pre-scheduler hang diagnosis** - Did we correctly identify "sleep_ms with masked IRQs"?
2. **Minimal stable baseline** - What's the simplest scheduler-start config?
3. **Port choice** - Upstream CM0 vs RP2040 custom port?

### Architecture (Rounds 4-6)
4. **Allocator choice** - heap_3 vs heap_4 for bring-up?
5. **Stack sizing** - What should configMINIMAL_STACK_SIZE be?
6. **ISR mapping convention** - isr_* vs CMSIS handlers?

### Mechanics (Rounds 7-9)
7. **Pre-scheduler policy** - Interrupt enable + delays?
8. **Diagnostics** - Which hooks and LED traces?
9. **CMake toggles** - What to keep for bisection?

### Integration (Rounds 10-12)
10. **async_context_freertos** - Now or later?
11. **Acceptance criteria** - What defines "stable testbed"?
12. **Risk register** - What could still fail?

## Questions with Candidate Mappings

### Round 1: Pre-scheduler hang diagnosis
**Question:** Did we correctly diagnose the pre-scheduler hang as "sleep_ms with masked IRQs"? What's the evidence?

**Primary candidates:**
- RTOS Pragmatist
- Pico SDK Integrator
- blink/main.c
- SysTick/NVIC

**Key data needed:**
- Bisection results (which toggles fixed it)
- Interrupt state before/after xTaskCreate
- sleep_ms vs busy_wait_ms behavior

---

### Round 2: Minimal stable baseline
**Question:** What's the minimal stable baseline config for scheduler start on RP2040?

**Primary candidates:**
- RTOS Pragmatist
- Porting Architect
- FreeRTOSConfig.h

**Key data needed:**
- Official pico-examples config
- pico-freertos-sample config
- Our working config comparison

---

### Round 3: Port choice
**Question:** Should we use upstream CM0 port or RP2040 custom port.c? What's the trade-off?

**Primary candidates:**
- Porting Architect
- Upstream CM0 Port
- RP2040 Custom Port

**Key data needed:**
- Divider context save/restore necessity
- HardFault after vTaskStartScheduler with each port
- Maintenance burden of custom port

---

### Round 4: Allocator choice
**Question:** heap_3 (malloc wrapper) vs heap_4 (internal) for bring-up? Which minimizes confounders?

**Primary candidates:**
- RTOS Pragmatist
- Memory & Diagnostics Specialist
- FreeRTOS/CMakeLists.txt

**Key data needed:**
- Heap sizing requirements for heap_4
- Official examples' allocator choices
- Build/link differences

---

### Round 5: Stack sizing
**Question:** What should configMINIMAL_STACK_SIZE be initially? How do we verify it's sufficient?

**Primary candidates:**
- Memory & Diagnostics Specialist
- FreeRTOSConfig.h
- The New Hire

**Key data needed:**
- Official examples' stack sizes
- Idle task requirements
- Stack overflow hook behavior

---

### Round 6: ISR mapping convention
**Question:** Which ISR mapping is canonical on Pico W: isr_* or CMSIS names? Why does it matter?

**Primary candidates:**
- Pico SDK Integrator
- Porting Architect
- FreeRTOSConfig.h

**Key data needed:**
- Pico SDK vector table definitions
- Official examples' mappings
- Link-time behavior with wrong mappings

---

### Round 7: Pre-scheduler policy
**Question:** Pre-scheduler code policy: enable interrupts after xTaskCreate, or only use busy waits, or both?

**Primary candidates:**
- Pico SDK Integrator
- RTOS Pragmatist
- blink/main.c

**Key data needed:**
- Bisection results
- SDK sleep_ms implementation
- Interrupt state expectations

---

### Round 8: Diagnostics
**Question:** Which hooks (overflow, malloc-failed) and LED traces (GP2/3/4) must be enabled for early fault detection?

**Primary candidates:**
- Memory & Diagnostics Specialist
- blink/main.c
- SysTick/NVIC

**Key data needed:**
- Hook overhead
- LED pattern effectiveness
- HardFault handler instrumentation

---

### Round 9: CMake toggles
**Question:** What CMake toggles should we keep for fast bisection (stack size, busy-wait, port enable, allocator)?

**Primary candidates:**
- RTOS Pragmatist
- FreeRTOS/CMakeLists.txt
- Porting Architect

**Key data needed:**
- Current toggles in blink/CMakeLists.txt
- Rebuild time impact
- Maintenance burden

---

### Round 10: async_context_freertos
**Question:** Should we integrate async_context_freertos now or delay until baseline stability?

**Primary candidates:**
- Porting Architect
- Pico SDK Integrator
- The New Hire

**Key data needed:**
- Official examples' usage
- Complexity added
- Benefits for SDK interop

---

### Round 11: Acceptance criteria
**Question:** What are the acceptance criteria for a stable "RTOS blink testbed"? How do we automate verification?

**Primary candidates:**
- RTOS Pragmatist
- The New Hire
- Memory & Diagnostics Specialist

**Key data needed:**
- Current test procedure
- Reproducibility requirements
- CI/automation feasibility

---

### Round 12: Risk register
**Question:** What could still cause HardFault or regression? What are the mitigations?

**Primary candidates:**
- Porting Architect
- Git History
- SysTick/NVIC

**Key data needed:**
- Known failure modes
- Untested edge cases
- Monitoring/detection strategies

## Related

- [Debate Format and Candidates](./01-debate-format-and-candidates.md)
- [Implementation Diary](../various/01-implementation-diary-rtos-tutorial-2-freertos-blink-investigation.md)
- [Root Cause Analysis](../analysis/01-root-cause-analysis-blink-bring-up-vs-examples.md)
