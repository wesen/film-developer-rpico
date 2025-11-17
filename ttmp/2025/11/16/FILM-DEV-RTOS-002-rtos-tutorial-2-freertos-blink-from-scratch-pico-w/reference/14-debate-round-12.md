---
Title: Debate Round 12
Ticket: FILM-DEV-RTOS-002
Status: active
Topics:
    - rtos
DocType: reference
Intent: long-term
Owners: []
RelatedFiles: []
ExternalSources: []
Summary: "Risk register: remaining failure modes and mitigations"
LastUpdated: 2025-11-16
---

# Debate Round 12: Risk Register

**Question:** What could still cause HardFault or regression? What are the mitigations?

**Participants:** Porting Architect, Git History, SysTick/NVIC

## Pre-Debate Research

### Known Resolved Issues
- Pre-scheduler hang (sleep_ms + masked IRQs) → Fixed by busy_wait_ms policy
- configENABLE_MPU=1 build failure → Fixed by MPU=0
- Divider corruption (theoretical) → Mitigated by RP2040 custom port

### Untested Scenarios
- Multiple tasks (task switching, priority preemption)
- Interrupt-driven I/O (UART, SPI, I2C)
- Timer callbacks
- Queue/semaphore usage
- Dynamic task creation/deletion
- Tickless idle mode

## Opening Statements

### Porting Architect
Here are the remaining risks I see:
1. **Divider corruption in multi-task scenarios:** We're using the RP2040 custom port, but we haven't tested it with multiple tasks doing division simultaneously. Risk: silent data corruption.
2. **Stack overflow in complex tasks:** Our blink task uses 512 words, which is generous. But if we add a task with deep call stacks (e.g., TCP/IP), we might underestimate stack size. Mitigation: keep overflow detection enabled.
3. **Interrupt priority conflicts:** If we add ISRs (UART, SPI), we need to ensure their priorities are lower than FreeRTOS's (configMAX_SYSCALL_INTERRUPT_PRIORITY). Risk: ISRs calling FreeRTOS APIs from too-high priority → HardFault.
4. **FreeRTOS kernel updates:** If we update from 10.4.3 to 10.5.x, the RP2040 custom port might be incompatible. Mitigation: test thoroughly after updates.

### Git History
I remember past attempts at FreeRTOS bring-up (FILM-DEV-RTOS-001). We had similar issues: pre-scheduler hangs, HardFaults, unclear root causes. The difference now: we have LED diagnostics and a clear policy (busy_wait pre-scheduler, RP2040 port, hooks enabled). But here's the risk: if we change ANY of those decisions (e.g., switch back to upstream port, disable hooks), we could regress. Mitigation: document the decisions in the playbook and link to the debate rounds. Future developers can see WHY we made each choice.

### SysTick/NVIC
From a hardware perspective, the remaining risks are:
1. **Incorrect CPU clock config:** If `configCPU_CLOCK_HZ` doesn't match the actual clock (e.g., someone overclocks to 250 MHz but forgets to update FreeRTOSConfig.h), SysTick timing will be wrong. Tasks will delay for the wrong duration, and timeouts will fire early/late. Mitigation: add a runtime check that measures actual SysTick period and asserts if it's off by >5%.
2. **Interrupt priority inversion:** If an ISR at priority 0 (highest) calls a FreeRTOS API, the kernel will HardFault because FreeRTOS APIs use critical sections that assume the ISR is at a lower priority. Mitigation: document that all ISRs must be at priority ≥ configMAX_SYSCALL_INTERRUPT_PRIORITY (which we haven't defined yet; CM0+ doesn't have configMAX_SYSCALL_INTERRUPT_PRIORITY, so this is less of a risk).

## Rebuttals

### Porting Architect
SysTick/NVIC's clock config risk is real. I've seen that bug before: someone changes the PLL settings to overclock, and suddenly FreeRTOS timing is wrong. The mitigation: add a compile-time assert that checks `configCPU_CLOCK_HZ == PICO_DEFAULT_SYSTEM_CLOCK` (or whatever the SDK defines). If they mismatch, the build fails with a clear error.

### Git History
Agreed. And I want to emphasize: the biggest risk is FORGETTING why we made these decisions. Six months from now, a developer might think "the upstream port is simpler, let's switch back" without realizing it causes divider corruption. The mitigation: every decision in the debate rounds should be summarized in the playbook with a "Why this matters" section. Make it easy to understand the consequences of changing a decision.

### SysTick/NVIC
One more risk: **tickless idle mode**. If we enable `configUSE_TICKLESS_IDLE=1` to save power, the SysTick timer stops during idle, and FreeRTOS uses WFI (wait-for-interrupt) to sleep. But if interrupts are masked or if an ISR doesn't wake the core correctly, we could hang. Mitigation: don't enable tickless idle until we've tested it thoroughly with a power analyzer.

## Moderator Summary

**Remaining Risks:**
1. **Divider corruption in multi-task scenarios** → Test with multiple tasks doing division
2. **Stack overflow in complex tasks** → Keep overflow detection enabled
3. **Interrupt priority conflicts** → Document ISR priority requirements
4. **FreeRTOS kernel updates** → Test custom port after updates
5. **Incorrect CPU clock config** → Add compile-time assert (configCPU_CLOCK_HZ == SDK clock)
6. **Decision regression** → Document WHY in playbook, link to debate rounds
7. **Tickless idle mode** → Don't enable until tested

**Mitigations:**
- **Test multi-task scenarios** with division to verify RP2040 port
- **Keep hooks enabled** (overflow, malloc-failed) permanently
- **Document ISR priority rules** in playbook
- **Add compile-time clock check** to catch mismatches
- **Link playbook to debate rounds** for decision rationale
- **Defer tickless idle** to Phase 3 (power optimization)

**Decision:**
- **Create a risk register in the playbook with these 7 risks and mitigations.**
- Add compile-time assert for CPU clock config.
- Document ISR priority rules (even though CM0+ doesn't have configMAX_SYSCALL_INTERRUPT_PRIORITY, we should still avoid calling FreeRTOS APIs from ISRs).

**Open questions:**
- Should we add a "canary task" that does division in a loop to test the RP2040 port? (Yes, good stress test.)
- Should we add a "regression test suite" that checks all acceptance criteria automatically? (Defer to Phase 2: Automation.)
