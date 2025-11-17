---
Title: Research Findings — Official RP2040 Port vs Custom Port
Ticket: FILM-DEV-RTOS-002
Status: active
Topics:
    - rtos
DocType: analysis
Intent: long-term
Owners: []
RelatedFiles: []
ExternalSources: []
Summary: "Critical findings: FreeRTOS V11.2.0 has official RP2040 port with divider save/restore; pico-freertos-sample is 4 years old and obsolete"
LastUpdated: 2025-11-16
---

# Research Findings — Official RP2040 Port vs Custom Port

## Executive Summary

**CRITICAL DISCOVERY:** Our debate conclusion in Round 3 to use the pico-freertos-sample custom port is **INCORRECT**. The current FreeRTOS-Kernel (V11.2.0, released March 2025) includes an **official RP2040-specific port** at `portable/ThirdParty/GCC/RP2040/` that:

1. **Has divider save/restore built-in** (controlled by `portUSE_DIVIDER_SAVE_RESTORE`)
2. **Is actively maintained** by Raspberry Pi and FreeRTOS
3. **Integrates with Pico SDK** via `pico_async_context_freertos` and sync interop
4. **Supports both single-core and SMP** (dual-core) configurations
5. **Is used by official pico-examples**

The pico-freertos-sample project (4 years old, FreeRTOS 10.4.3) is **obsolete** and should NOT be used.

## Research Findings

### 1. FreeRTOS Kernel Version

**Our repo:**
- FreeRTOS-Kernel: V11.2.0 (released March 04, 2025)
- Latest features: ARMv8-M PAC/BTI support, POSIX port improvements, Xtensa updates
- Copyright: 2025 Arm Limited (recent updates)

**pico-freertos-sample:**
- FreeRTOS: V10.4.3 (4 years old)
- Last updated: ~2021
- Status: Community project, not officially maintained

### 2. Official RP2040 Port Location

```
FreeRTOS-Kernel/portable/ThirdParty/GCC/RP2040/
├── CMakeLists.txt
├── FreeRTOS_Kernel_import.cmake
├── include/
│   ├── freertos_sdk_config.h
│   ├── portmacro.h
│   └── rp2040_config.h
├── library.cmake
├── port.c                    # 1061 lines, full RP2040 support
├── pico_sdk_import.cmake
└── README.md
```

**Key features:**
- **Divider save/restore:** Controlled by `portUSE_DIVIDER_SAVE_RESTORE` (line 538-562, 580-596 in port.c)
- **SMP support:** Dual-core FreeRTOS with spin locks and FIFO interrupts
- **SDK integration:** `configSUPPORT_PICO_SYNC_INTEROP` and `configSUPPORT_PICO_TIME_INTEROP`
- **Dynamic exception handlers:** Supports per-core vector table offsets

### 3. Divider Save/Restore Implementation

**Official port (port.c lines 538-562):**
```c
#if portUSE_DIVIDER_SAVE_RESTORE
    "   movs r2, #0xd                   \n" /* Store the divider state. */
    "   lsls r2, #28                    \n"
    /* Save DIV_UDIVIDEND, DIV_UDIVISOR, DIV_REMAINDER, DIV_QUOTIENT */
    "   ldr r4, [r2, #0x60]             \n" /* SIO_DIV_UDIVIDEND_OFFSET */
    "   ldr r5, [r2, #0x64]             \n" /* SIO_DIV_UDIVISOR_OFFSET */
    "   ldr r6, [r2, #0x74]             \n" /* SIO_DIV_REMAINDER_OFFSET */
    "   ldr r7, [r2, #0x70]             \n" /* SIO_DIV_QUOTIENT_OFFSET */
    /* Save below stack pointer (portEXTRA_STACK_SIZE) */
    "   subs r0, r0, #48                \n"
    "   stmia r0!, {r4-r7}              \n"
#endif
```

**Control mechanism (portmacro.h line 88):**
```c
#define portUSE_DIVIDER_SAVE_RESTORE    !PICO_DIVIDER_DISABLE_INTERRUPTS
```

**Default behavior:**
- `PICO_DIVIDER_DISABLE_INTERRUPTS` defaults to 0 (not defined in SDK)
- Therefore `portUSE_DIVIDER_SAVE_RESTORE` defaults to 1 (ENABLED)
- Divider context is saved/restored automatically unless explicitly disabled

### 4. How pico-examples Uses the Official Port

**pico-examples/freertos/FreeRTOS_Kernel_import.cmake (lines 24-32):**
```cmake
if(PICO_PLATFORM STREQUAL "rp2040")
    set(FREERTOS_KERNEL_RP2040_RELATIVE_PATH "${FREERTOS_KERNEL_RP2040_RELATIVE_PATH}/RP2040")
else()
    if (PICO_PLATFORM STREQUAL "rp2350-riscv")
        set(FREERTOS_KERNEL_RP2040_RELATIVE_PATH "${FREERTOS_KERNEL_RP2040_RELATIVE_PATH}/RP2350_RISC-V")
    else()
        set(FREERTOS_KERNEL_RP2040_RELATIVE_PATH "${FREERTOS_KERNEL_RP2040_RELATIVE_PATH}/RP2350_ARM_NTZ")
    endif()
endif()
```

**Result:** pico-examples automatically uses `portable/ThirdParty/GCC/RP2040/` for RP2040 builds.

**pico-examples/freertos/hello_freertos/CMakeLists.txt (lines 9-13):**
```cmake
target_link_libraries(hello_freertos_one_core PRIVATE
    pico_async_context_freertos
    FreeRTOS-Kernel-Heap4
    pico_stdlib
    )
```

**Key points:**
- Links `FreeRTOS-Kernel-Heap4` (not heap_3)
- Uses `pico_async_context_freertos` for SDK interop
- Supports both single-core and dual-core configs

### 5. Comparison: Official Port vs pico-freertos-sample

| Feature | Official RP2040 Port | pico-freertos-sample |
|---------|---------------------|----------------------|
| **Location** | `FreeRTOS-Kernel/portable/ThirdParty/GCC/RP2040/` | External repo |
| **FreeRTOS Version** | V11.2.0 (March 2025) | V10.4.3 (~2021) |
| **Divider Save/Restore** | ✅ Built-in (`portUSE_DIVIDER_SAVE_RESTORE`) | ✅ Built-in (always on) |
| **SMP Support** | ✅ Dual-core | ❌ Single-core only |
| **SDK Integration** | ✅ `pico_async_context_freertos`, sync interop | ❌ None |
| **Maintenance** | ✅ Active (Raspberry Pi + FreeRTOS) | ❌ Stale (4 years old) |
| **Used by** | pico-examples (official) | Community projects |
| **CMake Integration** | ✅ `FreeRTOS_Kernel_import.cmake` | ❌ Manual |
| **Heap Support** | ✅ heap_1/2/3/4/5 + static | ✅ heap_3 only |
| **Configurable** | ✅ `rp2040_config.h` | ❌ Hard-coded |

**Verdict:** The official port is **superior in every way**. The pico-freertos-sample port is obsolete.

### 6. Why Our Debate Was Wrong

**Round 3 conclusion:**
> "Use RP2040 custom port from pico-freertos-sample."

**Why this was wrong:**
1. **We didn't know the official port existed.** We only looked at `portable/GCC/ARM_CM0/` (generic CM0 port) and missed `portable/ThirdParty/GCC/RP2040/`.
2. **pico-freertos-sample appeared to be the only RP2040-specific port.** It was 4 years old but seemed like the community standard.
3. **We didn't examine pico-examples' CMake setup.** If we had, we would have seen it uses `portable/ThirdParty/GCC/RP2040/`.

**Correct conclusion:**
> "Use the official RP2040 port at `portable/ThirdParty/GCC/RP2040/` which is actively maintained, has divider save/restore, and is used by pico-examples."

### 7. Impact on Other Debate Conclusions

**Round 1 (Pre-scheduler hang):** ✅ Still valid
- Root cause: `sleep_ms` with masked interrupts
- Fix: Use `busy_wait_ms` pre-scheduler
- **No change needed.**

**Round 2 (Minimal baseline):** ✅ Still valid
- ISR mappings to `isr_*` still required
- `configENABLE_MPU=0` still required
- **No change needed.**

**Round 3 (Port choice):** ❌ **WRONG**
- Should use official `portable/ThirdParty/GCC/RP2040/` port
- Divider save/restore is built-in and enabled by default
- **MUST CHANGE.**

**Round 4 (Allocator):** ⚠️ **Partially wrong**
- Official examples use heap_4, not heap_3
- Our choice of heap_4 was correct, but for wrong reasons
- **Conclusion still valid, but reasoning was off.**

**Round 5 (Stack sizing):** ✅ Still valid
- `configMINIMAL_STACK_SIZE=128` for idle is standard
- Official examples use 512 (more generous)
- **No change needed.**

**Round 6 (ISR mappings):** ✅ Still valid
- `isr_*` mappings are still required
- **No change needed.**

**Round 7 (Pre-scheduler policy):** ✅ Still valid
- `busy_wait_ms` pre-scheduler is still correct
- **No change needed.**

**Round 8 (Diagnostics):** ✅ Still valid
- Hooks and LED traces are still useful
- **No change needed.**

**Round 9 (CMake toggles):** ⚠️ **Needs update**
- Should use `FreeRTOS_Kernel_import.cmake` from official port
- Simplifies build setup significantly
- **MUST CHANGE.**

**Round 10 (async_context_freertos):** ⚠️ **Partially wrong**
- Official examples ALWAYS use `pico_async_context_freertos`
- It's not optional; it's the standard integration layer
- Our "defer to Phase 2" was wrong
- **SHOULD CHANGE.**

**Round 11 (Acceptance criteria):** ✅ Still valid
- Criteria are port-independent
- **No change needed.**

**Round 12 (Risk register):** ⚠️ **Needs update**
- Divider corruption risk is mitigated by official port (enabled by default)
- Kernel update risk is reduced (official port is maintained)
- **MUST UPDATE.**

## Recommendations

### Immediate Actions

1. **Switch to official RP2040 port:**
   - Use `FreeRTOS-Kernel/portable/ThirdParty/GCC/RP2040/`
   - Follow pico-examples' CMake setup
   - Use `FreeRTOS_Kernel_import.cmake`

2. **Update CMakeLists.txt:**
   - Remove manual port file linking
   - Use `add_subdirectory(${FREERTOS_KERNEL_PATH}/portable/ThirdParty/GCC/RP2040 FREERTOS_KERNEL)`
   - Link `FreeRTOS-Kernel-Heap4` (not manual heap_4.c)

3. **Integrate `pico_async_context_freertos`:**
   - Link it in CMakeLists.txt
   - Enables SDK sync primitives to work with FreeRTOS tasks
   - Required for `sleep_ms` to work correctly in tasks

4. **Update FreeRTOSConfig.h:**
   - Add `configSUPPORT_PICO_SYNC_INTEROP=1`
   - Add `configSUPPORT_PICO_TIME_INTEROP=1`
   - These are defined in `rp2040_config.h` but can be overridden

5. **Verify divider save/restore:**
   - Check that `PICO_DIVIDER_DISABLE_INTERRUPTS` is NOT defined (default)
   - Confirm `portUSE_DIVIDER_SAVE_RESTORE=1` in build output
   - Test with multi-task division to verify no corruption

### Documentation Updates

1. **Update Round 3 debate:**
   - Add "CORRECTION" section at top
   - Explain official port discovery
   - Link to this research doc

2. **Update playbook:**
   - Replace pico-freertos-sample references with official port
   - Add section on `FreeRTOS_Kernel_import.cmake`
   - Document `pico_async_context_freertos` integration

3. **Update root cause analysis:**
   - Add findings about official port
   - Correct port choice recommendation

## Testing Plan

1. **Rebuild with official port:**
   - Update CMakeLists.txt to use official port
   - Verify build succeeds
   - Flash and test blink

2. **Test divider save/restore:**
   - Create second task that does division in a loop
   - Verify results are correct (no corruption)
   - Compare with/without `PICO_DIVIDER_DISABLE_INTERRUPTS=1`

3. **Test `pico_async_context_freertos`:**
   - Use `sleep_ms` in a task (should work with async_context)
   - Verify SDK sync primitives work (mutex, semaphore)

4. **Regression test:**
   - Verify all acceptance criteria still pass
   - Check LED patterns, heartbeat, no faults

## Conclusion

The official FreeRTOS RP2040 port is **mature, maintained, and feature-complete**. It supersedes the pico-freertos-sample custom port in every way. Our debate conclusions need to be updated to reflect this discovery.

**Key takeaway:** Always check `portable/ThirdParty/` for chip-specific ports before assuming the generic ARM_CM0 port is the only option.

## References

- FreeRTOS-Kernel V11.2.0 release notes: `FreeRTOS-Kernel/History.txt`
- Official RP2040 port: `FreeRTOS-Kernel/portable/ThirdParty/GCC/RP2040/`
- Official RP2040 port README: `FreeRTOS-Kernel/portable/ThirdParty/GCC/RP2040/README.md`
- pico-examples FreeRTOS integration: `pico-examples/freertos/FreeRTOS_Kernel_import.cmake`
- pico-examples hello_freertos: `pico-examples/freertos/hello_freertos/`
- pico-freertos-sample (obsolete): https://github.com/yunkya2/pico-freertos-sample

## Next Steps

1. Create corrected Round 3 debate with official port recommendation
2. Update playbook with official port instructions
3. Rebuild led-tutorial-2 with official port
4. Test and verify all acceptance criteria
5. Document lessons learned: "Always check ThirdParty ports first"
