---
Title: Debate Round 3
Ticket: FILM-DEV-RTOS-002
Status: active
Topics:
    - rtos
DocType: reference
Intent: long-term
Owners: []
RelatedFiles: []
ExternalSources: []
Summary: "Port choice: Upstream CM0 vs RP2040 custom port"
LastUpdated: 2025-11-16
---

# Debate Round 3: Port Choice

**Question:** Should we use upstream CM0 port or RP2040 custom port.c? What's the trade-off?

**Participants:** Porting Architect, Upstream CM0 Port, RP2040 Custom Port

## Pre-Debate Research

### Upstream CM0 Port
- Files: `portable/GCC/ARM_CM0/port.c` + `portasm.c`
- Lines: ~600 total
- Features: Standard CM0+ context switch, SysTick setup, tickless idle support
- Divider handling: None (assumes no hardware divider state)

### RP2040 Custom Port
- File: Single `freertos/port.c` (pico-freertos-sample)
- Lines: ~600
- Features: Same as upstream + RP2040 SIO divider context save/restore in PendSV
- Divider handling: Saves/restores DIV_CSR, DIV_UDIVIDEND, DIV_UDIVISOR, DIV_REMAINDER, DIV_QUOTIENT (lines 332-367, 361-367)
- Start-first-task: Custom assembly (lines 192-212) with divider-aware stack layout

### Divider Corruption Risk
- RP2040 has a hardware divider in SIO (System IO) at 0xd0000000
- If Task A uses division, the divider registers hold intermediate state
- If PendSV switches to Task B mid-division, Task B's division corrupts Task A's state
- Result: Wrong division results, silent data corruption

## Opening Statements

### Porting Architect
The RP2040 custom port exists for one reason: the hardware divider. The upstream CM0 port has no concept of RP2040's SIO divider registers, so if two tasks use division (or modulo, which compiles to division), context switches will corrupt the divider state. This is a silent, data-corrupting bug—no HardFault, just wrong math. The custom port saves/restores the divider context in PendSV (lines 332-367), which adds ~20 cycles per context switch but guarantees correctness. For a blink testbed with one task doing no math, upstream works. For any real application, you MUST use the custom port.

### Upstream CM0 Port
I'm a generic port for all Cortex-M0+ chips. I don't know about RP2040's divider because it's vendor-specific. My job is to provide correct context switching for the ARM architecture, and I do that. If RP2040 has extra state to save, that's the chip vendor's problem, not mine. That said, I agree with Porting Architect: if you're using RP2040 and doing division in tasks, you need a custom port. But for a minimal blink with no math, I'm simpler and more maintainable—no custom assembly to debug.

### RP2040 Custom Port
I'm the RP2040-aware port. I save/restore the divider context (6 registers) in PendSV, and I adjust the stack frame layout in `pxPortInitialiseStack` to reserve space for those registers (line 146: `pxTopOfStack -= 6`). This adds complexity, but it's necessary for correctness. The pico-freertos-sample project uses me, and it works reliably. The trade-off: you're maintaining a custom port instead of using upstream, so FreeRTOS kernel updates require manual merging. But the alternative is silent data corruption, which is unacceptable.

## Rebuttals

### Porting Architect
Upstream CM0 Port is honest about its limitations. The question is: do we accept the maintenance burden of a custom port? My answer: yes, because the alternative is a ticking time bomb. Even if our blink task doesn't use division now, adding a delay calculation or a sensor reading later could introduce division, and suddenly we have a Heisenbug. The custom port is 600 lines of well-tested code from pico-freertos-sample. Copy it once, and we're done.

### Upstream CM0 Port
I'll concede: if you're committed to RP2040 long-term, use the custom port. But I want to highlight the maintenance cost: every FreeRTOS kernel update (e.g., 10.4.3 → 10.5.0) requires checking if the custom port is still compatible. The pico-freertos-sample port is based on FreeRTOS 10.4.3. If you update the kernel, you'll need to diff the upstream port changes and apply them to the custom port. That's non-trivial.

### RP2040 Custom Port
Fair point on maintenance. But consider: the divider save/restore logic is isolated to PendSV (lines 332-367) and the stack init (line 146). The rest of the port is identical to upstream. So kernel updates mostly affect non-divider code, which can be copied from upstream. The divider logic rarely changes because it's RP2040-specific, not FreeRTOS-specific. In practice, maintenance is low.

## Moderator Summary

**Consensus:**
- RP2040 custom port is necessary for correctness if any task uses division/modulo.
- Upstream CM0 port works for trivial cases (blink with no math) but is a latent bug.

**Trade-off:**
- Custom port: Correctness + RP2040-specific, maintenance burden on kernel updates.
- Upstream port: Simpler, but silent data corruption risk.

**Winning argument:**
- Porting Architect + RP2040 Custom Port: Silent data corruption is unacceptable; maintenance burden is low because divider logic is isolated.

**Decision:**
- **Use RP2040 custom port from pico-freertos-sample.**
- Copy `freertos/port.c` into our project, replace upstream `port.c` + `portasm.c`.
- Document the divider context requirement in the playbook.

**Open questions:**
- How do we test divider corruption? (Create a task that does division in a loop and verify results across context switches.)
- Can we upstream this port to FreeRTOS? (Unlikely; too vendor-specific.)
