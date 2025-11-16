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

