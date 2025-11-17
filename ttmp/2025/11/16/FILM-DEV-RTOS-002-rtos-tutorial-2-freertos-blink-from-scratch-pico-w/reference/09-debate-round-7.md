---
Title: Debate Round 7
Ticket: FILM-DEV-RTOS-002
Status: active
Topics:
    - rtos
DocType: reference
Intent: long-term
Owners: []
RelatedFiles: []
ExternalSources: []
Summary: "Pre-scheduler policy: interrupts and delays"
LastUpdated: 2025-11-16
---

# Debate Round 7: Pre-scheduler Policy

**Question:** Pre-scheduler code policy: enable interrupts after xTaskCreate, or only use busy waits, or both?

**Participants:** Pico SDK Integrator, RTOS Pragmatist, blink/main.c

## Pre-Debate Research

### Round 1 Conclusion
- Root cause of hang: `sleep_ms` with masked interrupts
- Either fix works: `portENABLE_INTERRUPTS()` after `xTaskCreate` OR use `busy_wait_ms`

### Official Examples
- pico-examples: No delays between `xTaskCreate` and `vTaskStartScheduler` (0 lines)
- pico-freertos-sample: No delays between `xTaskCreate` and `vTaskStartScheduler`

### Our Current Code
- Pre-blink (lines 62-67): uses `sleep_ms` BEFORE `xTaskCreate` (works fine)
- Post-create error pattern (lines 86-95): uses `diag_delay_ms` (toggleable busy_wait vs sleep_ms)
- Post-create success fallback (lines 104-108): uses `diag_delay_ms`

## Opening Statements

### Pico SDK Integrator
The official examples are clear: don't do ANYTHING between `xTaskCreate` and `vTaskStartScheduler`. No delays, no SDK calls, nothing. Just create tasks and start the scheduler. This avoids all pre-scheduler pitfalls: interrupt state, uninitialized FreeRTOS state, SDK assumptions. Our hang happened because we added diagnostic LED patterns between `xTaskCreate` and `vTaskStartScheduler`. The fix: move diagnostics into the task itself, or use `busy_wait_ms` exclusively pre-scheduler. I prefer the former—no pre-scheduler code at all.

### RTOS Pragmatist
I agree with the principle, but I want defensive diagnostics. If `xTaskCreate` fails (returns != pdPASS), I want to blink an error pattern immediately, before the scheduler starts. That requires a delay. Using `busy_wait_ms` is safe because it doesn't depend on interrupts. Adding `portENABLE_INTERRUPTS()` after `xTaskCreate` is also safe, but it's an extra line and assumes we know the interrupt state. I prefer: use `busy_wait_ms` for any pre-scheduler delays, and document it as policy. Simple, explicit, no hidden dependencies.

### blink/main.c
I'm the evidence. My pre-blink loop (lines 62-67) uses `sleep_ms` BEFORE `xTaskCreate`, and it works fine because interrupts are enabled by default after SDK init. But after `xTaskCreate`, if I use `sleep_ms` without re-enabling interrupts, I hang. The bisection proved it. The policy should be: "Before `vTaskStartScheduler`, use `busy_wait_ms` for delays, OR call `portENABLE_INTERRUPTS()` after `xTaskCreate` if you need `sleep_ms`." I currently use `busy_wait_ms` (via `USE_BUSY_WAIT=1`), and it works.

## Rebuttals

### Pico SDK Integrator
blink/main.c's pre-blink loop (BEFORE `xTaskCreate`) is fine because it's truly pre-FreeRTOS—no tasks exist yet, and `sleep_ms` works normally. The danger zone is AFTER `xTaskCreate` but BEFORE `vTaskStartScheduler`, because FreeRTOS state is partially initialized (tasks exist, but scheduler isn't running). In that zone, avoid SDK calls that depend on interrupts. `busy_wait_ms` is the safest choice.

### RTOS Pragmatist
Agreed. Let's codify the policy:
1. **Before `xTaskCreate`:** Use SDK normally (`sleep_ms` is fine).
2. **After `xTaskCreate`, before `vTaskStartScheduler`:** Use `busy_wait_ms` for delays. Avoid `sleep_ms` unless you explicitly call `portENABLE_INTERRUPTS()`.
3. **After `vTaskStartScheduler`:** Use `vTaskDelay` in tasks (never reached in main).

This is clear, defensive, and matches official examples.

### blink/main.c
I'll implement that policy. Currently, I use `diag_delay_ms` (toggleable) in the post-create error pattern. I'll change it to always use `busy_wait_ms` in that zone, and remove the toggle. Simplifies the code.

## Moderator Summary

**Consensus:**
- Pre-scheduler policy: use `busy_wait_ms` for any delays after `xTaskCreate` and before `vTaskStartScheduler`.
- Avoid `sleep_ms` in that zone unless you explicitly re-enable interrupts.
- Official examples avoid delays entirely in that zone (best practice).

**Policy (3 zones):**
1. **Before `xTaskCreate`:** SDK calls (including `sleep_ms`) work normally.
2. **After `xTaskCreate`, before `vTaskStartScheduler`:** Use `busy_wait_ms` only.
3. **After `vTaskStartScheduler`:** Use `vTaskDelay` in tasks.

**Decision:**
- **Adopt the 3-zone policy and document it in the playbook.**
- Remove `USE_BUSY_WAIT` toggle; always use `busy_wait_ms` in zone 2.
- Optionally add `portENABLE_INTERRUPTS()` after `xTaskCreate` as defense-in-depth (but don't rely on it).

**Open questions:**
- Should we move error diagnostics into a dedicated "error task" instead of pre-scheduler code? (Defer; current approach is simpler.)
