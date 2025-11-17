---
Title: Debate Round 11
Ticket: FILM-DEV-RTOS-002
Status: active
Topics:
    - rtos
DocType: reference
Intent: long-term
Owners: []
RelatedFiles: []
ExternalSources: []
Summary: "Acceptance criteria for stable testbed"
LastUpdated: 2025-11-16
---

# Debate Round 11: Acceptance Criteria

**Question:** What are the acceptance criteria for a stable "RTOS blink testbed"? How do we automate verification?

**Participants:** RTOS Pragmatist, The New Hire, Memory & Diagnostics Specialist

## Pre-Debate Research

### Current Test Procedure (manual)
1. Build: `cmake -S . -B build && cmake --build build -j`
2. Flash: Copy UF2 to BOOTSEL drive
3. Observe: LED blinks 500 ms on/off on GP2
4. Verify: No HardFault (GP4 stays LOW), heartbeat on GP3

### Failure Modes
- Pre-scheduler hang (LED stuck high after initial pattern)
- HardFault after scheduler start (GP4 goes HIGH, 4 fast blinks)
- Stack overflow (GP4 HIGH, 3 fast blinks)
- Malloc failed (GP4 HIGH, 5 fast blinks)
- Scheduler doesn't start (LED stuck in fallback 400 ms blink)

## Opening Statements

### RTOS Pragmatist
Acceptance criteria must be observable and reproducible. Here's my list:
1. **Build succeeds** with no warnings.
2. **Flash succeeds** (UF2 copied, Pico reboots).
3. **Initial pattern** (10 fast blinks on GP2) completes.
4. **Main blink** (500 ms on/off on GP2) runs continuously for 60 seconds.
5. **Heartbeat** (GP3 toggles every 500 ms) runs continuously.
6. **No faults** (GP4 stays LOW).

If all 6 pass, the testbed is stable. For automation, we can use a logic analyzer or oscilloscope to capture GP2/GP3/GP4 and verify the patterns programmatically. Alternatively, a test fixture with photodiodes could detect LED patterns.

### The New Hire
I like the list, but how do I verify it without a logic analyzer? I just have a Pico W and a breadboard. Can I use UART output instead of LED patterns? For example, print "Scheduler started" and "Task running" to UART, and check the output with a script?

### Memory & Diagnostics Specialist
UART is a good idea for automation, but it adds complexity (stdio_init_all, USB CDC or UART pins). For a minimal testbed, LED patterns are simpler and don't depend on USB enumeration. But I agree: for CI or automated testing, UART is better. I propose: keep LED patterns as the primary diagnostic (no dependencies), and optionally add UART output for automated verification. The acceptance criteria stay the same, but the verification method is flexible (visual LED check OR UART log parsing).

## Rebuttals

### RTOS Pragmatist
Memory Specialist is right: LED patterns are the minimal diagnostic, UART is optional for automation. Let's define two verification modes:
- **Manual (LED):** Visual check of GP2/GP3/GP4 patterns (sufficient for bring-up).
- **Automated (UART):** Parse UART output for "Scheduler started" and "Task running" messages (for CI).

Both modes verify the same criteria (build, flash, initial pattern, main blink, heartbeat, no faults).

### The New Hire
Perfect. For manual testing, I just watch the LEDs. For automated testing (e.g., in a test rig), I connect UART and parse the output. The testbed supports both. One question: how long should the automated test run? 60 seconds seems long for CI.

### Memory & Diagnostics Specialist
Good point. For CI, 10 seconds is enough to verify the scheduler is running and no faults occur. For soak testing (checking for memory leaks or rare race conditions), run for hours. The acceptance criteria are the same; only the duration changes.

## Moderator Summary

**Consensus:**
- Acceptance criteria: build succeeds, flash succeeds, initial pattern, main blink, heartbeat, no faults.
- Verification: manual (LED patterns) or automated (UART + script).

**Acceptance Criteria (6 items):**
1. Build succeeds with no warnings
2. Flash succeeds (UF2 copied, Pico reboots)
3. Initial pattern (10 fast blinks on GP2) completes
4. Main blink (500 ms on/off on GP2) runs continuously
5. Heartbeat (GP3 toggles every 500 ms) runs continuously
6. No faults (GP4 stays LOW)

**Verification Modes:**
- **Manual:** Visual check of LED patterns (10 seconds minimum)
- **Automated:** UART log parsing (10 seconds for CI, hours for soak test)

**Decision:**
- **Adopt the 6-item acceptance criteria.**
- **Support both manual (LED) and automated (UART) verification.**
- Document the criteria in the playbook and README.

**Open questions:**
- Should we add a "boot OK" UART message after scheduler starts? (Yes, useful for automated verification.)
- Should we add a test script (Python) that parses UART output? (Defer to Phase 2: Automation.)
