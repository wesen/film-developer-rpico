---
Title: Implementation Diary - LED Tutorial Creation
Ticket: FILM-DEV-RTOS-001
Status: active
Topics:
    - rtos
    - embedded
    - pico
DocType: various
Intent: temporary
Owners:
    - manuel
RelatedFiles:
    - path: rtos/led-tutorial/CMakeLists.txt
      note: CMake build configuration
    - path: rtos/led-tutorial/src/main.c
      note: FreeRTOS task implementation
    - path: rtos/led-tutorial/README.md
      note: Documentation
ExternalSources: []
Summary: Diary entry documenting creation of FreeRTOS LED tutorial example
LastUpdated: 2025-11-16T15:30:00-05:00
---

# Implementation Diary - LED Tutorial Creation

## Date: 2025-11-16

## What I Did

Created a FreeRTOS LED tutorial example in `rtos/led-tutorial/` subdirectory:

1. **Created directory structure**: `rtos/led-tutorial/src/`
2. **Created CMakeLists.txt**: 
   - Configured to use Pico SDK from `PICO_SDK_PATH` environment variable
   - Set up FreeRTOS-Kernel library with ARM_CM0 port
   - Linked pico_stdlib, hardware_gpio, and freertos_kernel
   - Enabled USB CDC for stdio output
   - Note: Assumes FreeRTOS-Kernel is cloned in parent directory (relative path: `../FreeRTOS-Kernel`)

3. **Created src/main.c**:
   - Implemented a single FreeRTOS task (`hello_task`) that:
     - Initializes GPIO for onboard LED (pin 25)
     - Blinks LED at 1 Hz (500ms on, 500ms off)
     - Prints "Hello from FreeRTOS!" over USB serial
     - Uses `vTaskDelay()` for timing
   - Main function creates the task and starts the scheduler

4. **Created README.md**:
   - Documented prerequisites
   - Provided build and flash instructions
   - Explained expected behavior
   - Referenced ticket documentation

5. **Documentation updates**:
   - Related files to ticket using `docmgr relate`
   - Updated changelog with entry
   - Checked off tasks 5 and 6 (CMakeLists creation and main.c implementation)

## What Worked

- Successfully created the tutorial structure based on the playbook
- CMakeLists.txt follows the pattern from the playbook documentation
- Main.c implementation matches the playbook example exactly
- Documentation workflow with docmgr worked smoothly

## What Didn't Work / Issues

- **FreeRTOS-Kernel path assumption**: The CMakeLists.txt assumes FreeRTOS-Kernel is cloned in the parent directory (`../FreeRTOS-Kernel`). This might not match all project layouts. Should consider:
  - Making it configurable via CMake variable
  - Or documenting the expected directory structure more clearly
  - Or using an absolute path or environment variable

- **Not yet tested**: The code hasn't been built or flashed yet. Need to:
  - Verify toolchain is installed
  - Clone pico-sdk and FreeRTOS-Kernel
  - Build and test on actual hardware

## What I Learned

- The playbook provides a complete, copy-paste ready example
- FreeRTOS on RP2040 uses the ARM_CM0 port (Cortex-M0+)
- `heap_4.c` is the recommended memory allocator for general-purpose use
- USB CDC is easier than UART for serial output on Pico
- docmgr workflow: relate files → update changelog → check tasks

## What I Should Do in the Future

1. **Test the build**:
   - Install toolchain (task 2)
   - Clone pico-sdk and FreeRTOS-Kernel (tasks 3-4)
   - Build the tutorial (task 7)
   - Flash and verify (task 8)

2. **Improve CMakeLists.txt**:
   - Make FreeRTOS-Kernel path configurable
   - Add better error messages if paths are missing
   - Consider using `find_path` or environment variable

3. **Add build verification**:
   - Create a simple test script that checks prerequisites
   - Add CI/CD validation if appropriate

4. **Expand tutorial**:
   - Add comments explaining FreeRTOS concepts
   - Maybe add a second task example
   - Add troubleshooting section based on actual testing

5. **Follow remaining tasks**:
   - Complete toolchain installation
   - Test on hardware
   - Document any issues or deviations from playbook

## Next Steps

- Continue with task 2: Install toolchain
- Or test the current tutorial if toolchain is already available
- Update this diary as work progresses

---

## Date: 2025-11-16 (Continued) - Build Process

### What I Did

Continued with toolchain setup and build process:

1. **Checked toolchain installation**:
   - Verified `cmake`, `ninja-build`, `gcc-arm-none-eabi`, `gdb-multiarch`, `picotool`, `git` availability
   - Found `ninja-build` missing, `gcc-arm-none-eabi` already installed
   - Installed `ninja-build` via `apt install`

2. **Cloned SDKs**:
   - Cloned `pico-sdk` from GitHub and initialized submodules (btstack, cyw43-driver, lwip, mbedtls, tinyusb)
   - Cloned `FreeRTOS-Kernel` from GitHub
   - Set `PICO_SDK_PATH` environment variable
   - Both SDKs cloned at project root level

3. **Fixed FreeRTOS-Kernel path**:
   - Updated CMakeLists.txt to use `../../FreeRTOS-Kernel` (project root level)
   - Previously had `../FreeRTOS-Kernel` which was incorrect

4. **Created FreeRTOSConfig.h**:
   - Created minimal configuration file for RP2040
   - Set `configCPU_CLOCK_HZ` to 125MHz (RP2040 default)
   - Set `configTICK_RATE_HZ` to 1000 (1ms tick)
   - Configured heap size to 16KB
   - Added `configENABLE_MPU` set to 0 (RP2040 doesn't have MPU)
   - Added CMakeLists.txt include directory for config file

5. **Fixed build errors**:
   - **Missing portasm.c**: Added `portable/GCC/ARM_CM0/portasm.c` to CMakeLists.txt (contains assembly functions)
   - **Missing vApplicationGetTimerTaskMemory**: Added function to main.c (required when `configUSE_TIMERS=1`)
   - **Missing vApplicationGetIdleTaskMemory**: Added function to main.c (required when `configKERNEL_PROVIDED_STATIC_MEMORY=1`)
   - **Missing vApplicationStackOverflowHook**: Added function to main.c (required when `configCHECK_FOR_STACK_OVERFLOW=2`)
   - Added `#include "timers.h"` for timer-related types

6. **Picotool version issue**:
   - Encountered version mismatch (SDK requires 2.1.1, system has 2.1.0)
   - Resolved by setting `PICOTOOL_FORCE_FETCH_FROM_GIT=ON` in CMake
   - CMake automatically downloaded and built correct picotool version

7. **Successful build**:
   - Build completed successfully
   - Generated `pico_freertos_led_tutorial.uf2` (77KB)
   - All object files compiled and linked correctly

### What Worked

- Toolchain installation was straightforward (`apt install ninja-build`)
- SDK cloning worked perfectly, submodules initialized correctly
- CMake configuration successfully resolved picotool version issue
- FreeRTOSConfig.h creation based on template worked well
- Build system correctly identified and resolved missing dependencies
- All linker errors were resolved by adding required functions

### What Didn't Work / Issues Encountered

1. **Picotool version mismatch**:
   - SDK requires picotool 2.1.1, system had 2.1.0
   - **Resolution**: Used `PICOTOOL_FORCE_FETCH_FROM_GIT=ON` to let CMake build correct version
   - **Future**: Could update system picotool or document this requirement

2. **Missing FreeRTOSConfig.h**:
   - Initial build failed because config file was missing
   - **Resolution**: Created minimal config file based on template
   - **Learning**: FreeRTOS requires explicit configuration file, not auto-generated

3. **Missing portasm.c**:
   - Linker errors for undefined assembly functions (`vStartFirstTask`, `ulSetInterruptMask`, etc.)
   - **Resolution**: Added `portasm.c` to CMakeLists.txt build list
   - **Learning**: ARM_CM0 port requires both `port.c` (C) and `portasm.c` (assembly wrapper)

4. **Missing application-provided functions**:
   - Linker errors for `vApplicationGetTimerTaskMemory`, `vApplicationGetIdleTaskMemory`, `vApplicationStackOverflowHook`
   - **Resolution**: Implemented all three functions in main.c
   - **Learning**: FreeRTOS requires these callbacks when certain config options are enabled

5. **FreeRTOS-Kernel path**:
   - Initially used wrong relative path
   - **Resolution**: Changed from `../FreeRTOS-Kernel` to `../../FreeRTOS-Kernel`
   - **Learning**: Need to verify directory structure assumptions

### What I Learned

1. **FreeRTOS port structure**:
   - ARM_CM0 port requires both `port.c` and `portasm.c` files
   - `portasm.c` provides assembly wrappers for context switching and interrupt masking
   - These are separate from the main port.c implementation

2. **FreeRTOS configuration**:
   - Must create `FreeRTOSConfig.h` manually - no auto-generation
   - Config file must be in include path (added to CMakeLists.txt)
   - Many config options require corresponding application-provided functions

3. **Application-provided functions**:
   - `vApplicationGetIdleTaskMemory`: Required for static memory allocation of idle task
   - `vApplicationGetTimerTaskMemory`: Required when timers are enabled
   - `vApplicationStackOverflowHook`: Required when stack overflow checking is enabled
   - These are callbacks that FreeRTOS calls to get memory or report errors

4. **Picotool versioning**:
   - Pico SDK is strict about picotool version
   - CMake can automatically fetch and build correct version if needed
   - Better to have correct version installed system-wide for faster builds

5. **Build process**:
   - CMake + Ninja workflow is smooth once configured
   - Build output includes `.elf`, `.uf2`, `.hex`, `.bin` files
   - UF2 file is ready for drag-and-drop flashing

6. **RP2040 specifics**:
   - No MPU (Memory Protection Unit) - set `configENABLE_MPU=0`
   - Default CPU clock is 125MHz
   - Cortex-M0+ architecture (ARMv6-M)

### What I Should Do in the Future

1. **Flash and test**:
   - Flash UF2 to actual hardware (task 8)
   - Verify LED blinking and USB serial output
   - Document any runtime issues

2. **Improve documentation**:
   - Update README with actual build experience
   - Document all required application-provided functions
   - Add troubleshooting section for common build errors

3. **Consider improvements**:
   - Make FreeRTOS-Kernel path configurable via CMake variable
   - Add build script that sets up environment
   - Consider creating a FreeRTOSConfig.h template for RP2040

4. **Update playbook**:
   - Playbook doesn't mention FreeRTOSConfig.h creation
   - Playbook doesn't mention portasm.c requirement
   - Playbook doesn't mention application-provided functions
   - Should update playbook with these learnings

5. **Code quality**:
   - Add more comments explaining FreeRTOS concepts
   - Consider adding error handling
   - Add more detailed function documentation

### Files Created/Modified

- `rtos/led-tutorial/FreeRTOSConfig.h` - FreeRTOS configuration
- `rtos/led-tutorial/CMakeLists.txt` - Added portasm.c, fixed paths
- `rtos/led-tutorial/src/main.c` - Added required application functions
- `build/pico_freertos_led_tutorial.uf2` - Successfully built firmware

### Tasks Completed

- ✅ Task 2: Install toolchain (ninja-build installed)
- ✅ Task 3: Clone pico-sdk and initialize submodules
- ✅ Task 4: Clone FreeRTOS-Kernel
- ✅ Task 7: Configure and build UF2 with CMake/Ninja

### Next Steps

- Task 8: Flash UF2 and verify LED + serial output on hardware
- Task 9: Record results and issues in changelog
- Update playbook with missing steps discovered during build

---

## Date: 2025-11-16 (Continued) - Submodule Conversion

### What I Did

Converted pico-sdk and FreeRTOS-Kernel from manually cloned directories to git submodules:

1. **Removed existing directories**:
   - Deleted manually cloned `pico-sdk` and `FreeRTOS-Kernel` directories

2. **Added as git submodules**:
   - Added `pico-sdk` submodule: `git submodule add https://github.com/raspberrypi/pico-sdk.git pico-sdk`
   - Added `FreeRTOS-Kernel` submodule: `git submodule add https://github.com/FreeRTOS/FreeRTOS-Kernel.git FreeRTOS-Kernel`
   - Created `.gitmodules` file with submodule configuration

3. **Initialized recursively**:
   - Ran `git submodule update --init --recursive` to initialize all nested submodules
   - pico-sdk submodules: btstack, cyw43-driver, lwip, mbedtls, tinyusb (and mbedtls/framework)
   - FreeRTOS-Kernel submodules: Community-Supported-Ports, Partner-Supported-Ports

4. **Verified build still works**:
   - Rebuilt project with submodules
   - Build successful, UF2 file generated correctly
   - Paths in CMakeLists.txt still work (uses `../../FreeRTOS-Kernel`)

### What Worked

- Submodule addition was straightforward
- All nested submodules initialized correctly
- Build system works identically with submodules
- Version control now properly tracks SDK versions

### What I Learned

1. **Git submodules**:
   - Better practice than cloning manually - version controlled
   - `.gitmodules` file tracks submodule URLs and paths
   - `git submodule update --init --recursive` initializes all nested submodules
   - Submodules are tracked at specific commits, ensuring reproducible builds

2. **Submodule versions**:
   - pico-sdk: version 2.2.0 (commit a1438dff)
   - FreeRTOS-Kernel: V10.4.0-kernel-only-789 (commit fed39c5ea)

3. **Hardware compatibility**:
   - Tutorial targets regular Raspberry Pi Pico (RP2040)
   - Uses `PICO_DEFAULT_LED_PIN` (pin 25) which exists on both Pico and Pico W
   - Should work on Pico W as well since it uses same RP2040 chip
   - Pico W has WiFi capabilities not used in this tutorial

### Files Created/Modified

- `.gitmodules` - Git submodule configuration
- `pico-sdk/` - Now a git submodule
- `FreeRTOS-Kernel/` - Now a git submodule

### Benefits of Submodules

- **Version control**: SDK versions are tracked in git
- **Reproducibility**: Anyone cloning repo gets exact same SDK versions
- **Cleaner workflow**: No need to manually clone SDKs
- **Easier updates**: Can update submodules independently when needed

### Next Steps

- Task 8: Flash UF2 and verify LED + serial output on hardware
- Task 9: Record results and issues in changelog
- Consider documenting submodule update process in README

---

## Date: 2025-11-16 (Evening) — RTOS bring-up + debug instrumentation

### What I Did

1) Switched to Pico W by default and added LED options
- Set default board to `pico_w` in `rtos/led-tutorial/CMakeLists.txt`.
- Added options:
  - `LED_TUTORIAL_USE_CYW43` (OFF by default to force GPIO external LED)
  - `LED_TUTORIAL_EXT_LED_PIN` (default 2 / GP2)
- Enabled/disabled stdio as needed during tests.

2) Created a minimal, no-RTOS sanity blink
- Added `src/simple_blink.c` and a `pico_gpio_blink` target.
- Verified external LED on GP2 blinks at 1 Hz (anode → resistor → GP2, cathode → GND).
- Result: Works. Confirms wiring and board OK.

3) FreeRTOS app: force external LED only, no USB
- Disabled USB and UART stdio in the RTOS target to avoid host hangs.
- Forced LED path to external GPIO; Wi‑Fi/CYW43 disabled.
- Increased task stack to 1024; `configMINIMAL_STACK_SIZE` to 256; `configCHECK_FOR_STACK_OVERFLOW=2` already enabled.
- Added a pre‑scheduler triple‑blink for sign-of-life (runs before the scheduler).

4) FreeRTOS config refinements
- 32-bit ticks via `configUSE_16_BIT_TICKS=0` (removed `configTICK_TYPE_WIDTH_IN_BITS` to avoid conflict).
- Enabled time slicing.
- Set `configNUMBER_OF_CORES=1` (RP2040 dual-core but FreeRTOS single-core).
- Increased timer task stack depth to 256.
- Enabled `configUSE_IDLE_HOOK=1` and `configUSE_TICK_HOOK=1` to instrument scheduling.

5) Added scope-friendly debug pins
- Defined:
  - `DEBUG_PIN_TASK = GP3` (driven high during the “LED ON” half-cycle)
  - `DEBUG_PIN_IDLE = GP4` (slow toggle in Idle hook)
  - `DEBUG_PIN_TICK = GP5` (1 kHz pulse in Tick hook)
- Initialized these pins in `main()` and produced toggles from hooks and the task.

6) Vector wrapper adjustment for scheduler hooks
- Added ISR wrapper functions (`isr_svcall`, `isr_pendsv`, `isr_systick`) mapping to SDK handler names to ensure correct linkage paths with the M0 port.
- Fixed a duplicate Idle hook definition that caused a compile error.
- Rebuilt successfully after mapping to `SVC_Handler`, `PendSV_Handler`, and `SysTick_Handler`.

### What Worked
- Minimal no-RTOS blink proved the board/wiring are good.
- Pre‑scheduler triple‑blink shows the FreeRTOS binary runs to `main()`.
- Build succeeds with ARM_CM0 port, correct heap, and our config.
- Debug pins provide visibility for scheduler state on the scope.

### What Didn’t Work / Issues
- Initially, USB CDC caused host enumeration symptoms; disabling USB was necessary for clean testing.
- The FreeRTOS task did not appear to run initially after pre‑blink; added hooks and debug pins to disambiguate:
  - If `GP5` (tick) toggles at 1 kHz, then SysTick is firing.
  - If `GP4` (idle) toggles slowly, then the scheduler is active.
  - If `GP3` never toggles but `GP4/GP5` do, the task is not executing or not scheduled; investigate task stack/priority or vector handling.
- Fixed a duplicate Idle hook and then built; also added vector wrapper to prefer SDK names.

### What I Learned
- Pico W LED requires CYW43; for simplest RTOS bring-up it’s cleaner to use an external GPIO LED first.
- Keeping USB completely off removes a large source of noise while verifying scheduling.
- Scope-based debug pins (task/idle/tick) provide unambiguous insight into scheduler state.
- FreeRTOS kernel config on RP2040 is sensitive to tick width defines; use `configUSE_16_BIT_TICKS=0` with this kernel branch.

### What To Do Next
- On hardware, after flashing `pico_freertos_led_tutorial.uf2`, probe:
  - `GP5` (tick): expect 1 kHz pulse. If missing, SysTick isn’t configured; fix vector/tick source.
  - `GP4` (idle): expect slow toggling; if flat, scheduler isn’t switching to idle; check `vTaskStartScheduler` failure path (should fast-blink).
  - `GP3` (task): should toggle during the 500 ms “on” interval; if flat but `GP4/GP5` are fine, check task creation/priority/stack.
- If hooks show scheduler/tick are alive but task is not, try:
  - Raise task priority above idle by one (`tskIDLE_PRIORITY + 1` is already set; test `+2` briefly).
  - Increase task stack from 1024 to 1536.
- After RTOS LED verified, re-enable USB CDC and verify enumeration.
- Finally, switch to CYW43 LED path (`-DLED_TUTORIAL_USE_CYW43=ON`) to blink the Pico W onboard LED.

---

## Date: 2025-11-16 (Wrap-up) — Status and Next Steps

### What Happened

- Built and flashed both Pico and Pico W variants; LED still not blinking on hardware.
- Disabled USB CDC and enabled UART to avoid host USB hang; no observable blink yet.
- Implemented Pico vs Pico W LED handling (GPIO 25 vs CYW43), with `pico_w` build confirmed.
- Reviewed and adjusted `FreeRTOSConfig.h`:
  - Enabled time slicing, increased stack sizes, set 32-bit ticks correctly for this kernel branch.
- Added a detailed debug playbook with scope and UART procedures.

### What Likely Next

- Verify code is running by adding a GP2 heartbeat and probing with the scope.
- Use USB-serial adapter on GP0 (TX) to print early boot logs and `cyw43_arch_init()` result.
- If scheduler appears stalled, increase task stack further and recheck overflow hooks.
- After LED verified, re-enable USB CDC and confirm enumeration on host.
- Sanity-check hardware path by flashing the SDK blink example for `pico_w`.

### Notes

- Pico W LED is not on GPIO 25; it must be driven via CYW43 after `cyw43_arch_init()`.
- Keep UART wiring 3.3V TTL only (GP0 TX → adapter RX; common GND).

---

## Date: 2025-11-16 (Continued) - Pico W LED and USB CDC changes

### Why cyw43 LED control

- On regular Pico, the onboard LED is wired to GPIO 25 and can be toggled via `gpio_put(PICO_DEFAULT_LED_PIN, ...)`.
- On Pico W, the onboard LED is driven by the CYW43 wireless chip, not a direct RP2040 GPIO. It must be controlled through the CYW43 driver using `cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, ...)`, and `cyw43_arch_init()` must be called first.
- Therefore, the code was updated to:
  - Use CYW43 LED control when `PICO_CYW43_SUPPORTED` is defined (i.e., when building for `pico_w`).
  - Fall back to GPIO 25 when building for regular `pico`.
- To exercise the Pico W LED path, reconfigure with:
  - `cmake -S . -B build -G Ninja -DPICO_BOARD=pico_w`

### USB CDC temporarily disabled

- The host showed USB enumeration errors and the LED did not blink. To isolate issues unrelated to USB, USB CDC was disabled and UART stdio enabled.
- This avoids any TinyUSB or host enumeration interactions while verifying basic RTOS scheduling and LED control.
- Once LED blink is confirmed, we can re-enable USB CDC.

### FreeRTOSConfig quick review

- Current settings are intentionally minimal; relevant notes:
  - `configTICK_RATE_HZ=1000` is fine for responsiveness; could be reduced to 100–500 for lower overhead.
  - `configMINIMAL_STACK_SIZE=128` works, but many RP2040 ports use 256 words for more headroom.
  - `configCHECK_FOR_STACK_OVERFLOW=2` is good; we provide the hook.
  - `configENABLE_MPU=0` is correct for RP2040 (no MPU).
  - We implemented `vApplicationGetIdleTaskMemory` and `vApplicationGetTimerTaskMemory` which matches typical recommendations.
- If instability appears, first try:
  - Increase `configMINIMAL_STACK_SIZE` to 256
  - Increase the task stack for `hello_task` from 512 to 1024

### What I Did

1. Added conditional Pico W LED support via `cyw43_arch_*` APIs and guarded with `PICO_CYW43_SUPPORTED`.
2. Disabled USB CDC and enabled UART stdio in CMake.
3. Rebuilt firmware; produced UF2 successfully.

### Next Steps

- Reconfigure and rebuild for Pico W if that is the target:
  - `cmake -S . -B build -G Ninja -DPICO_BOARD=pico_w`
  - `cmake --build build`
- Flash and verify:
  - LED blinks at ~1 Hz (now via CYW43 on Pico W)
  - If still no blink, raise task stack and `configMINIMAL_STACK_SIZE`
- After LED is verified, re-enable USB CDC and retest enumeration.

