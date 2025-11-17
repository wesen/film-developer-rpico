---
Title: Debate Round 5
Ticket: FILM-DEV-RTOS-002
Status: active
Topics:
    - rtos
DocType: reference
Intent: long-term
Owners: []
RelatedFiles: []
ExternalSources: []
Summary: "Stack sizing: configMINIMAL_STACK_SIZE and verification"
LastUpdated: 2025-11-16
---

# Debate Round 5: Stack Sizing

**Question:** What should configMINIMAL_STACK_SIZE be initially? How do we verify it's sufficient?

**Participants:** Memory & Diagnostics Specialist, FreeRTOSConfig.h, The New Hire

## Pre-Debate Research

### Official Examples
- pico-examples: `configMINIMAL_STACK_SIZE=512` (words, not bytes)
- pico-freertos-sample: `configMINIMAL_STACK_SIZE=128`
- Our config: `configMINIMAL_STACK_SIZE=128`

### Idle Task Usage
- Idle task uses `configMINIMAL_STACK_SIZE`
- Idle task does minimal work: checks for deleted tasks, runs idle hook (if enabled)
- 128 words (512 bytes) is typically sufficient

### Blink Task Usage
- Our blink task: 512 words (2048 bytes)
- Calls: `gpio_put`, `vTaskDelay`
- No deep call stacks, no large local variables
- 512 words is generous

## Opening Statements

### Memory & Diagnostics Specialist
`configMINIMAL_STACK_SIZE` defines the idle task's stack, NOT user tasks. User tasks specify their own stack size in `xTaskCreate` (4th parameter). Our blink task uses 512 words, which is fine. The question is: what should the idle task use? Official pico-examples use 512 words, which seems excessive for an idle task. pico-freertos-sample uses 128 words, which matches our config. I recommend 128 words for idle, and we verify it with `configCHECK_FOR_STACK_OVERFLOW=2` + `vApplicationStackOverflowHook`. If the idle task overflows, we'll see an LED pattern immediately.

### FreeRTOSConfig.h
I agree: 128 words for idle is standard. The confusion is that `configMINIMAL_STACK_SIZE` is often used as a baseline for user tasks too (e.g., `xTaskCreate(..., configMINIMAL_STACK_SIZE, ...)` ), but that's a convention, not a requirement. Our blink task explicitly uses 512 words, which is independent of `configMINIMAL_STACK_SIZE`. The official pico-examples use 512 for idle because they have complex idle hooks or SMP considerations. For single-core blink, 128 is fine.

### The New Hire
I'm confused: if `configMINIMAL_STACK_SIZE=128` is for the idle task, why does the blink task use 512? Is 512 overkill? How do I know what stack size to use for my own tasks? I need a rule of thumb: "Start with X words, enable overflow detection, and tune down if needed." What's X?

## Rebuttals

### Memory & Diagnostics Specialist
Good question, New Hire. Rule of thumb: start with 256-512 words for simple tasks (LED blink, sensor read), 1024+ for tasks with deep call stacks (TCP/IP, file I/O). Enable `configCHECK_FOR_STACK_OVERFLOW=2`, which checks the stack high-water mark on every context switch. If you overflow, `vApplicationStackOverflowHook` fires, and you can blink an LED pattern. Then, use `uxTaskGetStackHighWaterMark()` to see how much stack you actually used, and tune down. For our blink task, 512 words is generous—we probably only use 100-200 words—but generous is safe during bring-up.

### FreeRTOSConfig.h
I'll add: the stack size in `xTaskCreate` is in WORDS (4 bytes each on ARM), not bytes. So 512 words = 2048 bytes. This trips up newcomers. Also, the stack includes space for the task's context (registers saved during context switch), which is ~64 bytes on CM0+. So even a task that does nothing needs ~20-30 words for the context. 128 words (512 bytes) is the practical minimum for any task.

### The New Hire
Okay, so: idle task = 128 words (minimal), blink task = 512 words (generous but safe), and I enable overflow detection to catch mistakes. Got it. One more question: if I overflow, does the system crash immediately, or does it corrupt memory silently?

### Memory & Diagnostics Specialist
With `configCHECK_FOR_STACK_OVERFLOW=2`, FreeRTOS checks the stack on every context switch. If it detects overflow, it calls `vApplicationStackOverflowHook` immediately, before corruption spreads. You implement that hook to blink an LED or halt. Without overflow detection, stack overflow corrupts adjacent memory (other tasks' stacks, heap, globals), leading to Heisenbugs. Always enable it during bring-up.

## Moderator Summary

**Consensus:**
- `configMINIMAL_STACK_SIZE=128` words (512 bytes) for idle task is standard and sufficient.
- User tasks specify their own stack size in `xTaskCreate`; 256-512 words is a safe starting point for simple tasks.
- Enable `configCHECK_FOR_STACK_OVERFLOW=2` + `vApplicationStackOverflowHook` to catch overflows early.

**Rule of thumb (for New Hire):**
- Idle task: 128 words
- Simple task (blink, sensor): 256-512 words
- Complex task (TCP/IP, file I/O): 1024+ words
- Always enable overflow detection during bring-up.

**Decision:**
- **Keep `configMINIMAL_STACK_SIZE=128` for idle task.**
- **Blink task: 512 words (generous but safe).**
- **Enable `configCHECK_FOR_STACK_OVERFLOW=2` and implement `vApplicationStackOverflowHook` with LED pattern.**

**Open questions:**
- Should we use `uxTaskGetStackHighWaterMark()` to measure actual usage and tune down? (Yes, but defer to optimization phase.)
