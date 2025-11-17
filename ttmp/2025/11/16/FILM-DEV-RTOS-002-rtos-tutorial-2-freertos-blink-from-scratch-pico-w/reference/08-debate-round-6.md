---
Title: Debate Round 6
Ticket: FILM-DEV-RTOS-002
Status: active
Topics:
    - rtos
DocType: reference
Intent: long-term
Owners: []
RelatedFiles: []
ExternalSources: []
Summary: "ISR mapping convention: isr_* vs CMSIS"
LastUpdated: 2025-11-16
---

# Debate Round 6: ISR Mapping Convention

**Question:** Which ISR mapping is canonical on Pico W: isr_* or CMSIS names? Why does it matter?

**Participants:** Pico SDK Integrator, Porting Architect, FreeRTOSConfig.h

## Pre-Debate Research

### Pico SDK Vector Table
From `pico-sdk/src/rp2_common/pico_runtime/runtime.c`:
```c
// Default handlers are weak symbols
void __attribute__((weak)) isr_svcall(void) { ... }
void __attribute__((weak)) isr_pendsv(void) { ... }
void __attribute__((weak)) isr_systick(void) { ... }
```

Vector table uses these names, NOT CMSIS names (SVC_Handler, etc.).

### FreeRTOS Upstream
Upstream FreeRTOS port defines:
```c
void vPortSVCHandler(void);
void xPortPendSVHandler(void);
void xPortSysTickHandler(void);
```

These are NOT the Pico SDK names.

### Mapping in FreeRTOSConfig.h
Both examples use:
```c
#define vPortSVCHandler    isr_svcall
#define xPortPendSVHandler isr_pendsv
#define xPortSysTickHandler isr_systick
```

This maps FreeRTOS names → Pico SDK names.

## Opening Statements

### Pico SDK Integrator
The Pico SDK's vector table uses `isr_svcall`, `isr_pendsv`, `isr_systick`. These are weak symbols, so you can override them by defining functions with those names. FreeRTOS defines `vPortSVCHandler`, `xPortPendSVHandler`, `xPortSysTickHandler`. Without the mapping in FreeRTOSConfig.h, the linker will use the weak default handlers (which do nothing or fault), and FreeRTOS's handlers will be dead code. The mapping via `#define` tells the preprocessor to rename FreeRTOS's handlers to match the Pico SDK's names. This is Pico-specific; other ARM chips use CMSIS names (SVC_Handler, etc.).

### Porting Architect
This is a classic portability vs platform-specific trade-off. CMSIS (ARM's standard) defines `SVC_Handler`, `PendSV_Handler`, `SysTick_Handler`. Most ARM toolchains and startup code use these names. But Raspberry Pi chose `isr_*` for the Pico SDK, probably to avoid conflicts with CMSIS or to allow custom naming. The FreeRTOS port is written for CMSIS names, so we need the mapping. Without it, you get a HardFault on the first SVC call (when `vTaskStartScheduler` tries to start the first task). The mapping is non-negotiable on Pico.

### FreeRTOSConfig.h
I'm the config file, and I hold the mappings. If you forget to define `vPortSVCHandler=isr_svcall`, the build succeeds (no error), but at runtime, the Pico SDK's weak `isr_svcall` (which does nothing) is called instead of FreeRTOS's `vPortSVCHandler`. Result: HardFault or infinite loop. This is a silent failure mode. The mappings are critical, and they must be in FreeRTOSConfig.h (not in the port code) because FreeRTOSConfig.h is included by the port before the handler functions are defined.

## Rebuttals

### Pico SDK Integrator
FreeRTOSConfig.h is right: this is a silent failure. The linker doesn't warn you because the weak symbols resolve successfully—they just resolve to the wrong (default) handlers. I've seen developers spend hours debugging "scheduler doesn't start" only to find they forgot the ISR mappings. The fix is simple: always copy the three `#define` lines from the official examples. They're boilerplate for Pico + FreeRTOS.

### Porting Architect
One more thing: the mapping is done via `#define`, not via linker flags or weak symbol overrides, because FreeRTOS's handler functions are declared in the port code (port.c), and the preprocessor renames them before compilation. This is cleaner than using `__attribute__((alias("isr_svcall")))` or linker scripts. It's a preprocessor trick, but it works reliably.

### FreeRTOSConfig.h
Agreed. And to be clear: the mappings must be at the TOP of FreeRTOSConfig.h, before any FreeRTOS headers are included. If you put them at the bottom, the port code will have already declared the handlers with the wrong names, and the build will fail with "multiple definition" errors. Order matters.

## Moderator Summary

**Consensus:**
- Pico SDK uses `isr_svcall`, `isr_pendsv`, `isr_systick` (not CMSIS names).
- FreeRTOS port uses `vPortSVCHandler`, `xPortPendSVHandler`, `xPortSysTickHandler`.
- Mapping via `#define` in FreeRTOSConfig.h is required; without it, scheduler fails silently.

**Critical requirement:**
- Mappings must be at the TOP of FreeRTOSConfig.h, before any includes.

**Decision:**
- **Always include the three ISR mappings in FreeRTOSConfig.h (lines 4-8 in our config).**
- Document this as "non-negotiable boilerplate for Pico + FreeRTOS."

**Open questions:**
- Could we patch the Pico SDK to use CMSIS names? (Possible, but breaks compatibility with existing Pico projects; not worth it.)
