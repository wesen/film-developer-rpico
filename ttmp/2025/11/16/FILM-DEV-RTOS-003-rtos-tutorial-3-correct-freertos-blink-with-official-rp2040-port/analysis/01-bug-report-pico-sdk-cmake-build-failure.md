---
Title: Bug Report — Pico SDK CMake Build Failure
Ticket: FILM-DEV-RTOS-003
Status: active
Topics:
    - rtos
    - build-system
DocType: analysis
Intent: long-term
Owners: []
RelatedFiles: []
ExternalSources: []
Summary: "Pico SDK CMake error at tools/CMakeLists.txt:116 blocks FreeRTOS project builds; full context for investigation"
LastUpdated: 2025-11-16
---

# Bug Report — Pico SDK CMake Build Failure

## Executive Summary

**Problem:** CMake configuration fails when building FreeRTOS projects with the Raspberry Pi Pico SDK, blocking compilation of led-tutorial-3 (and potentially other projects).

**Error:** `CMake Error at pico-sdk/tools/CMakeLists.txt:116 (find_package): find_package called with invalid argument ".."`

**Impact:** Cannot build new FreeRTOS projects; existing projects (led-tutorial-2) may also be affected.

**Status:** Blocking; requires SDK investigation or workaround.

## Background Context (For New Interns)

### What is the Raspberry Pi Pico?

The Raspberry Pi Pico is a microcontroller board based on the RP2040 chip (dual-core ARM Cortex-M0+ at 125 MHz). The Pico W variant adds Wi-Fi via a CYW43 chip.

### What is the Pico SDK?

The Pico SDK is the official software development kit from Raspberry Pi that provides:
- Hardware abstraction (GPIO, SPI, I2C, USB, etc.)
- Build system (CMake integration)
- Boot loaders and runtime support
- Libraries for Wi-Fi, Bluetooth, USB

**Location in our repo:** `/home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/pico-sdk/`

### What is FreeRTOS?

FreeRTOS is a real-time operating system (RTOS) for embedded systems. It provides:
- Task scheduling (preemptive multitasking)
- Synchronization primitives (mutexes, semaphores, queues)
- Memory management
- Timers

**Location in our repo:** `/home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/FreeRTOS-Kernel/` (V11.2.0)

### What is a Port?

FreeRTOS is portable across many CPU architectures. A "port" is the chip-specific code that handles:
- Context switching (saving/restoring CPU registers)
- Interrupt handling (SVC, PendSV, SysTick)
- Chip-specific hardware state (e.g., RP2040's hardware divider)

**RP2040-specific port:** `FreeRTOS-Kernel/portable/ThirdParty/GCC/RP2040/`

### What is led-tutorial-3?

This is our third attempt at creating a minimal FreeRTOS blink tutorial. It uses:
- Official RP2040 port (correct)
- Official CMake integration (`FreeRTOS_Kernel_import.cmake`)
- Best practices from FILM-DEV-RTOS-002 research

**Location:** `/home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/rtos/led-tutorial-3/`

## The Bug

### Error Message (Full)

```
CMake Error at /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/pico-sdk/tools/CMakeLists.txt:116 (find_package):
  find_package called with invalid argument ".."
Call Stack (most recent call first):
  /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/pico-sdk/tools/CMakeLists.txt:224 (pico_init_pioasm)
  /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/pico-sdk/src/rp2_common/pico_cyw43_driver/CMakeLists.txt:51 (pico_generate_pio_header)
```

### When It Occurs

The error occurs during **CMake configuration** (not compilation), specifically when:
1. CMake initializes the Pico SDK (`pico_sdk_init()`)
2. SDK configures the CYW43 driver (Wi-Fi chip on Pico W)
3. CYW43 driver tries to generate PIO headers
4. PIO header generation calls `pico_init_pioasm()`
5. `pico_init_pioasm()` calls `find_package(pioasm ...)` with a malformed version string

### Reproduction Steps

```bash
# From repo root
cd /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/rtos/led-tutorial-3

# Set environment variables
export PICO_SDK_PATH=/home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/pico-sdk
export FREERTOS_KERNEL_PATH=/home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/FreeRTOS-Kernel

# Try to configure
cmake -S . -B build -DPICO_BOARD=pico_w

# Result: CMake error at tools/CMakeLists.txt:116
```

### What We've Tried

1. ❌ **Use base Pico (not Pico W):**
   ```bash
   cmake -S . -B build -DPICO_BOARD=pico
   ```
   Still fails (SDK still tries to configure CYW43).

2. ❌ **Skip USB stdio:**
   ```bash
   cmake -S . -B build -DSKIP_PICO_STDIO_USB=1
   ```
   Still fails.

3. ❌ **Remove SDK version check:**
   Modified CMakeLists.txt to remove version check.
   Still fails (different issue).

### Code Location

**Problematic file:** `pico-sdk/tools/CMakeLists.txt`

**Line 116:**
```cmake
find_package(pioasm ${pioasm_VERSION_REQUIRED} QUIET CONFIG NO_CMAKE_FIND_ROOT_PATH)
```

**Context (lines 108-121):**
```cmake
# potentially has a PRE_RELEASE_ID suffix, which will trip up the find_package call.
find_package(pioasm ${pioasm_VERSION_REQUIRED} QUIET CONFIG NO_CMAKE_FIND_ROOT_PATH)
if (pioasm_FOUND)
    message("Using pioasm from ${pioasm_DIR}")
else()
    find_package(pioasm MODULE REQUIRED)
endif()
```

**Hypothesis:** The variable `${pioasm_VERSION_REQUIRED}` is set to an invalid value (possibly `".."` or empty), causing `find_package` to fail.

## Investigation Tasks

### Task 1: Inspect pioasm_VERSION_REQUIRED

**Goal:** Find where `pioasm_VERSION_REQUIRED` is set and why it's invalid.

**Commands:**
```bash
cd /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico

# Search for where pioasm_VERSION_REQUIRED is set
grep -rn "pioasm_VERSION_REQUIRED" pico-sdk/

# Check if it's set before line 116
head -115 pico-sdk/tools/CMakeLists.txt | grep -i pioasm
```

**Expected:** Should find where the variable is set and what value it has.

### Task 2: Check SDK Version and Integrity

**Goal:** Verify the SDK is a valid, complete clone.

**Commands:**
```bash
cd pico-sdk

# Check SDK version
git log --oneline -1
git describe --tags

# Check if submodules are initialized
git submodule status

# Verify tools directory is complete
ls -la tools/
```

**Expected:** SDK should be on a tagged release (e.g., `1.5.1`) with all submodules initialized.

### Task 3: Compare with Working SDK

**Goal:** Find a known-good SDK configuration.

**Commands:**
```bash
# Check if led-tutorial-2 can still build
cd /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/rtos/led-tutorial-2
export PICO_SDK_PATH=/home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/pico-sdk
cmake --build build

# If it fails, the SDK broke recently
# If it works, something is different about led-tutorial-3's setup
```

**Expected:** If led-tutorial-2 builds, the SDK is OK and our tutorial-3 setup has an issue. If led-tutorial-2 also fails, the SDK is broken.

### Task 4: Minimal Reproduction

**Goal:** Create the simplest possible project to isolate the issue.

**Commands:**
```bash
cd /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico

# Create minimal test project
mkdir -p test-sdk-minimal
cd test-sdk-minimal

# Copy SDK import
cp ../pico-sdk/external/pico_sdk_import.cmake .

# Create minimal CMakeLists.txt
cat > CMakeLists.txt << 'EOF'
cmake_minimum_required(VERSION 3.13)
include(pico_sdk_import.cmake)
project(test_minimal C CXX ASM)
pico_sdk_init()
add_executable(test main.c)
target_link_libraries(test pico_stdlib)
pico_add_extra_outputs(test)
EOF

# Create minimal main.c
cat > main.c << 'EOF'
#include "pico/stdlib.h"
int main() { while(1) tight_loop_contents(); }
EOF

# Try to build
export PICO_SDK_PATH=/home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/pico-sdk
cmake -S . -B build -DPICO_BOARD=pico_w
```

**Expected:** If this minimal project also fails with the same error, it's a general SDK issue. If it succeeds, something specific to FreeRTOS integration is triggering the bug.

### Task 5: Check pioasm Installation

**Goal:** Verify pioasm tool is available.

**Commands:**
```bash
# Check if pioasm is in PATH
which pioasm

# Check if it's in SDK
ls -la pico-sdk/build/pioasm/

# Check SDK's expected pioasm location
grep -rn "pioasm" pico-sdk/cmake/ | head -20
```

**Expected:** pioasm should be built or available in the SDK.

## Workarounds

### Workaround 1: Disable CYW43 Driver

If the issue is specific to CYW43 (Pico W Wi-Fi), we can try to disable it:

**Add to root CMakeLists.txt before `pico_sdk_init()`:**
```cmake
set(PICO_CYW43_SUPPORTED 0)
```

**Or use base Pico board:**
```bash
cmake -S . -B build -DPICO_BOARD=pico  # Not pico_w
```

### Workaround 2: Use Older SDK

Clone a known-stable SDK version:
```bash
cd /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico
git clone -b 1.5.1 https://github.com/raspberrypi/pico-sdk.git pico-sdk-1.5.1
cd pico-sdk-1.5.1
git submodule update --init

# Then use this SDK for led-tutorial-3
export PICO_SDK_PATH=$PWD
```

### Workaround 3: Manually Build pioasm

If pioasm is missing:
```bash
cd pico-sdk
mkdir -p build
cd build
cmake ..
make pioasm
```

### Workaround 4: Force SDK Version Variables (CONFIRMED)

If the version variables are undefined due to scope issues, force them at configure time:

```bash
cd /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/rtos/led-tutorial-3
PICO_SDK_PATH=/home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/pico-sdk \
FREERTOS_KERNEL_PATH=/home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/FreeRTOS-Kernel \
cmake -S . -B build -DPICO_BOARD=pico_w \
      -DPICO_SDK_VERSION_MAJOR=2 -DPICO_SDK_VERSION_MINOR=2 -DPICO_SDK_VERSION_REVISION=0
```

This unblocks configuration without changing project or SDK sources.

## Environment Details

**System:**
- OS: Linux 6.8.0-86-generic
- Shell: /usr/bin/zsh
- CMake: (run `cmake --version`)
- GCC ARM: 13.2.1 (arm-none-eabi-gcc)
- Python: 3.11.3

**Paths:**
- Repo root: `/home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/`
- Pico SDK: `/home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/pico-sdk/`
- FreeRTOS: `/home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/FreeRTOS-Kernel/`
- Tutorial 3: `/home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/rtos/led-tutorial-3/`

**SDK State:**
```bash
cd /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/pico-sdk
git log --oneline -1
# (check output)

git submodule status
# (check if submodules are initialized)
```

## Expected Behavior

CMake configuration should complete successfully and produce:
```
-- Configuring done
-- Generating done
-- Build files written to: build/
```

Then we can build:
```bash
cmake --build build -j
```

And get: `build/blink/freertos_blink_3.uf2`

## Actual Behavior

CMake fails during SDK initialization with:
```
CMake Error at pico-sdk/tools/CMakeLists.txt:116 (find_package):
  find_package called with invalid argument ".."
```

Configuration never completes; no build files are generated.

## Related Issues

### led-tutorial-2 Status

**Question:** Does led-tutorial-2 still build?

**Test:**
```bash
cd /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/rtos/led-tutorial-2
export PICO_SDK_PATH=/home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/pico-sdk
cmake --build build
```

**If it builds:** SDK is OK; something specific to led-tutorial-3's setup triggers the bug.

**If it fails:** SDK broke recently (regression or corruption).

### Difference Between led-tutorial-2 and led-tutorial-3

| Aspect | led-tutorial-2 | led-tutorial-3 |
|--------|----------------|----------------|
| **FreeRTOS Port** | Generic ARM_CM0 | Official RP2040 |
| **CMake Integration** | Manual port files | FreeRTOS_Kernel_import.cmake |
| **SDK Import** | Custom pico_sdk_import.cmake | Official pico_sdk_import.cmake |
| **Build Status** | Was working | Blocked by SDK error |

**Hypothesis:** The official `FreeRTOS_Kernel_import.cmake` or `pico_sdk_import.cmake` might trigger a different SDK code path that exposes the bug.

## Debugging Steps (Detailed)

### Step 1: Verify SDK Integrity

```bash
cd /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/pico-sdk

# Check git status
git status
git log --oneline -5

# Check for uncommitted changes or corruption
git diff

# Verify submodules
git submodule status

# Expected submodules (should all show commit hashes, no '-' prefix):
# - lib/tinyusb
# - lib/cyw43-driver
# - lib/lwip
# - lib/mbedtls
# - lib/btstack
```

**If submodules show `-` prefix:** They're not initialized. Run:
```bash
git submodule update --init --recursive
```

### Step 2: Examine the Problematic Code

```bash
cd /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/pico-sdk

# Look at line 116 and surrounding context
sed -n '100,130p' tools/CMakeLists.txt

# Search for where pioasm_VERSION_REQUIRED is set
grep -n "pioasm_VERSION_REQUIRED" tools/CMakeLists.txt
```

**Look for:**
- How `pioasm_VERSION_REQUIRED` is set
- If it could be empty or contain `".."`
- Any conditional logic that might set it incorrectly

### Step 3: Check pioasm Availability

```bash
# Is pioasm built?
ls -la pico-sdk/build/pioasm/ 2>/dev/null

# Is pioasm in PATH?
which pioasm

# Check SDK's pioasm expectations
grep -rn "pioasm" pico-sdk/cmake/ | grep VERSION
```

**Expected:** pioasm should either be:
- Built in `pico-sdk/build/pioasm/pioasm`
- Or available system-wide in PATH

### Step 4: Minimal Reproduction

Create the simplest possible project to isolate the issue:

```bash
cd /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico

# Create minimal test
mkdir -p test-sdk-bug
cd test-sdk-bug

# Copy SDK import (use the one from SDK, not from FreeRTOS port)
cp ../pico-sdk/external/pico_sdk_import.cmake .

# Create minimal CMakeLists.txt (NO FreeRTOS)
cat > CMakeLists.txt << 'EOF'
cmake_minimum_required(VERSION 3.13)
include(pico_sdk_import.cmake)
project(test_sdk C CXX ASM)
pico_sdk_init()
add_executable(test main.c)
target_link_libraries(test pico_stdlib)
pico_add_extra_outputs(test)
EOF

# Create minimal main.c
cat > main.c << 'EOF'
#include "pico/stdlib.h"
int main() {
    gpio_init(25);
    gpio_set_dir(25, GPIO_OUT);
    while(1) {
        gpio_put(25, 1);
        sleep_ms(500);
        gpio_put(25, 0);
        sleep_ms(500);
    }
}
EOF

# Try to configure
export PICO_SDK_PATH=/home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/pico-sdk
cmake -S . -B build -DPICO_BOARD=pico_w
```

**Outcomes:**
- **If this fails:** SDK is broken for ALL projects (not FreeRTOS-specific).
- **If this succeeds:** Something about FreeRTOS integration triggers the bug.

### Step 5: Try Without Pico W

```bash
# Same minimal test, but use base Pico (no Wi-Fi)
cmake -S . -B build_pico -DPICO_BOARD=pico
```

**Outcomes:**
- **If this succeeds:** Bug is specific to Pico W / CYW43 driver.
- **If this fails:** Bug is more general.

### Step 6: Check for Recent SDK Changes

```bash
cd /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/pico-sdk

# Check recent commits
git log --oneline -20

# Check if we're on a branch or detached HEAD
git branch -a

# Check for local modifications
git diff tools/CMakeLists.txt
```

**Look for:**
- Recent commits that touched `tools/CMakeLists.txt`
- Uncommitted local changes
- Detached HEAD state (might be on unstable commit)

## Potential Root Causes

### Hypothesis 1: pioasm Version String Malformed

**Theory:** The SDK tries to extract pioasm's version, but the version string is malformed (e.g., `".."` or empty).

**Check:**
```bash
# Look for version extraction logic
grep -A10 -B10 "pioasm_VERSION_REQUIRED" pico-sdk/tools/CMakeLists.txt
```

**Fix (if confirmed):** Set `pioasm_VERSION_REQUIRED` to a valid version or empty string.

## Findings — 2025-11-17

- SDK is healthy:
  - Version/tag: 2.2.0 (release)
  - Submodules initialized (btstack 1.6.2, cyw43-driver 1.1.0, lwip 2.2.1, mbedtls 3.6.2, tinyusb 0.18.0)
- Minimal SDK-only project configures successfully (even with `-DPICO_BOARD=pico_w`), so the SDK itself is not the culprit.
- `led-tutorial-3` fails during configuration when `pico_generate_pio_header()` triggers `pico_init_pioasm()`, because `pioasm_VERSION_REQUIRED` becomes `".."` (malformed).
- Forcing the SDK version variables on the CMake command line makes configuration succeed:
  ```bash
  cd /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/rtos/led-tutorial-3
  PICO_SDK_PATH=/home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/pico-sdk \
  FREERTOS_KERNEL_PATH=/home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/FreeRTOS-Kernel \
  cmake -S . -B build -DPICO_BOARD=pico_w \
        -DPICO_SDK_VERSION_MAJOR=2 -DPICO_SDK_VERSION_MINOR=2 -DPICO_SDK_VERSION_REVISION=0
  ```
- This confirms the root cause is that `PICO_SDK_VERSION_MAJOR/MINOR/REVISION` are undefined in the scope where `pico_init_pioasm()` assembles the version string.

### Root Cause (Scope interaction between FreeRTOS import and SDK)

`pico_init_pioasm()` builds `pioasm_VERSION_REQUIRED` from the SDK version components:

```100:130:/home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/pico-sdk/tools/CMakeLists.txt
# Check pioasm is installed, or build it if not installed
function(pico_init_pioasm)
    # Assemble the version string from components instead of using PICO_SDK_VERSION_STRING, because the version string
    # potentially has a PRE_RELEASE_ID suffix, which will trip up the find_package call.
    set(pioasm_VERSION_REQUIRED "${PICO_SDK_VERSION_MAJOR}.${PICO_SDK_VERSION_MINOR}.${PICO_SDK_VERSION_REVISION}")
    if (NOT TARGET pioasm AND NOT DEFINED pioasm_FOUND)
        set(pioasm_INSTALL_DIR ${CMAKE_BINARY_DIR}/pioasm-install)
        if (NOT pioasm_DIR AND EXISTS ${pioasm_INSTALL_DIR}/pioasm)
            set(pioasm_DIR ${pioasm_INSTALL_DIR}/pioasm)
        endif()
        # Find package - will find installed pioasm, either at pioasm_DIR or system
        find_package(pioasm ${pioasm_VERSION_REQUIRED} QUIET CONFIG NO_CMAKE_FIND_ROOT_PATH)
```

In the FreeRTOS import for RP2040, variables are mirrored to the parent scope; if they are not defined in the current scope yet, this can set them to empty in the parent:

```24:51:/home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/FreeRTOS-Kernel/portable/ThirdParty/GCC/RP2040/CMakeLists.txt
# if the SDK has already been initialized, then just add our libraries now ...
if (TARGET _pico_sdk_inclusion_marker)
    ...
else()
    # The real work gets done in library.cmake which is called at the end of pico_sdk_init
    list(APPEND PICO_SDK_POST_LIST_FILES ${CMAKE_CURRENT_LIST_DIR}/library.cmake)
    ...
    if (FREERTOS_KERNEL_TOP_LEVEL_PROJECT)
        message("FreeRTOS: initialize SDK since we're the top-level")
        pico_sdk_init()
    else()
        set(FREERTOS_KERNEL_PATH ${FREERTOS_KERNEL_PATH} PARENT_SCOPE)
        set(PICO_CONFIG_HEADER_FILES ${PICO_CONFIG_HEADER_FILES} PARENT_SCOPE)
        set(PICO_SDK_POST_LIST_FILES ${PICO_SDK_POST_LIST_FILES} PARENT_SCOPE)
        set(PICO_SDK_VERSION_MAJOR ${PICO_SDK_VERSION_MAJOR} PARENT_SCOPE)
        set(PICO_SDK_VERSION_MINOR ${PICO_SDK_VERSION_MINOR} PARENT_SCOPE)
        set(PICO_SDK_VERSION_REVISION ${PICO_SDK_VERSION_REVISION} PARENT_SCOPE)
    endif()
endif()
```

Observed behavior indicates these version components end up undefined in the top-level scope by the time `pico_init_pioasm()` runs, yielding `pioasm_VERSION_REQUIRED == ".."` and causing:
```
CMake Error ... find_package called with invalid argument ".."
```

## Resolution / Workaround

### Immediate (non-invasive) workaround

- Pin the SDK version components on the CMake command line when configuring `led-tutorial-3`:
  ```bash
  cd /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/rtos/led-tutorial-3
  PICO_SDK_PATH=/home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/pico-sdk \
  FREERTOS_KERNEL_PATH=/home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/FreeRTOS-Kernel \
  cmake -S . -B build -DPICO_BOARD=pico_w \
        -DPICO_SDK_VERSION_MAJOR=2 -DPICO_SDK_VERSION_MINOR=2 -DPICO_SDK_VERSION_REVISION=0
  ```
  - Verified: configuration completes, build files are generated.

### Safer project-local workaround (optional)

- Ensure the version variables are defined before `pico_sdk_init()` by explicitly including the SDK version file in the top-level CMake:
  ```cmake
  include("${PICO_SDK_PATH}/pico_sdk_version.cmake")
  ```
  Place this before calling `pico_sdk_init()`. This avoids modifying SDK or FreeRTOS sources.

### Upstream fix proposal

- In `FreeRTOS-Kernel/portable/ThirdParty/GCC/RP2040/CMakeLists.txt`, guard the parent-scope mirroring with `if (DEFINED PICO_SDK_VERSION_MAJOR)` (and similarly for MINOR/REVISION) to avoid propagating empty values to the parent scope when not yet defined.

### Hypothesis 2: pioasm Not Built

**Theory:** The SDK expects pioasm to be pre-built, but it's not.

**Check:**
```bash
ls pico-sdk/build/pioasm/pioasm
which pioasm
```

**Fix (if confirmed):** Build pioasm manually:
```bash
cd pico-sdk
mkdir -p build
cd build
cmake ..
make pioasm
```

### Hypothesis 3: SDK Submodules Not Initialized

**Theory:** CYW43 driver submodule is incomplete.

**Check:**
```bash
cd pico-sdk
git submodule status | grep cyw43
```

**Fix (if confirmed):**
```bash
git submodule update --init --recursive
```

### Hypothesis 4: SDK Version Mismatch

**Theory:** We're on an unstable SDK commit or pre-release.

**Check:**
```bash
cd pico-sdk
git describe --tags
cat pico_sdk_version.cmake | grep VERSION
```

**Fix (if confirmed):** Checkout a stable release:
```bash
git checkout 1.5.1
git submodule update --init --recursive
```

## Workaround (If Investigation Takes Time)

### Option A: Use led-tutorial-2's Build System

led-tutorial-2 uses manual port file linking (wrong port, but it builds). We can:
1. Copy led-tutorial-2's CMake structure
2. Replace ARM_CM0 port files with RP2040 port files manually
3. Build successfully

**Trade-off:** Correct port, but manual CMake (not using official import scripts).

### Option B: Build Outside This Repo

Create a standalone test project in a different directory:
```bash
cd /tmp
git clone https://github.com/raspberrypi/pico-sdk.git pico-sdk-fresh
cd pico-sdk-fresh
git submodule update --init --recursive
git checkout 1.5.1

# Now try led-tutorial-3 with this SDK
```

### Option C: Disable CYW43 in SDK

Edit `pico-sdk/src/rp2_common/pico_cyw43_driver/CMakeLists.txt` and comment out the PIO header generation (line 51).

**Warning:** This is invasive and breaks Wi-Fi support.

## Success Criteria

**Bug is resolved when:**
1. `cmake -S . -B build -DPICO_BOARD=pico_w` completes without errors
2. Output shows: `-- Configuring done` and `-- Generating done`
3. `cmake --build build -j` compiles successfully
4. `build/blink/freertos_blink_3.uf2` is generated

## Files to Review

**Our project (correct, but can't build):**
- `/home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/rtos/led-tutorial-3/CMakeLists.txt`
- `/home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/rtos/led-tutorial-3/blink/CMakeLists.txt`
- `/home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/rtos/led-tutorial-3/blink/FreeRTOSConfig.h`
- `/home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/rtos/led-tutorial-3/blink/main.c`

**SDK problematic file:**
- `/home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/pico-sdk/tools/CMakeLists.txt` (line 116)

**Official examples (for reference):**
- `/home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/pico-examples/freertos/hello_freertos/`

## References

- Pico SDK GitHub: https://github.com/raspberrypi/pico-sdk
- FreeRTOS Kernel GitHub: https://github.com/FreeRTOS/FreeRTOS-Kernel
- Official RP2040 port README: `FreeRTOS-Kernel/portable/ThirdParty/GCC/RP2040/README.md`
- FILM-DEV-RTOS-002 research: `../FILM-DEV-RTOS-002-*/analysis/02-research-findings-official-rp2040-port-vs-custom-port.md`

## Notes for Intern

- **Don't modify our tutorial code** - it's correct.
- **Focus on the SDK** - that's where the bug is.
- **Start with Task 1** (inspect pioasm_VERSION_REQUIRED) - most likely root cause.
- **If stuck after 2 hours:** Use Workaround A (manual port file linking like led-tutorial-2, but with RP2040 port files).
- **Document findings:** Add to this bug report as you investigate.

## Appendix: Full CMake Output

<details>
<summary>Click to expand full CMake error output</summary>

```
Using FREERTOS_KERNEL_PATH from environment ('/home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/FreeRTOS-Kernel')
Using PICO_SDK_PATH from environment ('/home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/pico-sdk')
PICO_SDK_PATH is /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/pico-sdk
Target board (PICO_BOARD) is 'pico_w'.
Using board configuration from /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/pico-sdk/src/boards/include/boards/pico_w.h
Defaulting platform (PICO_PLATFORM) to 'rp2040' based on PICO_BOARD setting.
-- Defaulting build type to 'Release' since not specified.
Defaulting compiler (PICO_COMPILER) to 'pico_arm_cortex_m0plus_gcc' since not specified.
Configuring toolchain based on PICO_COMPILER 'pico_arm_cortex_m0plus_gcc'
Defaulting PICO_GCC_TRIPLE to 'arm-none-eabi'
-- The C compiler identification is GNU 13.2.1
-- The CXX compiler identification is GNU 13.2.1
-- Detecting C compiler ABI info
-- Detecting C compiler ABI info - done
-- Check for working C compiler: /usr/bin/arm-none-eabi-gcc - skipped
-- Detecting C compile features
-- Detecting C compile features - done
-- Detecting CXX compiler ABI info
-- Detecting CXX compiler ABI info - done
-- Check for working CXX compiler: /usr/bin/arm-none-eabi-g++ - skipped
-- Detecting CXX compile features
-- Detecting CXX compile features - done
-- The ASM compiler identification is GNU
-- Found assembler: /usr/bin/arm-none-eabi-gcc
System is unknown to cmake, create:
Platform/PICO to use this system, please post your config file on discourse.cmake.org so it can be added to cmake
Build type is Release
-- Found Python3: /home/manuel/.pyenv/versions/3.11.3/bin/python3.11 (found version "3.11.3") found components: Interpreter
TinyUSB available at /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/pico-sdk/lib/tinyusb/hw/bsp/rp2040; enabling build support for USB.
BTstack available at /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/pico-sdk/lib/btstack
cyw43-driver available at /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/pico-sdk/lib/cyw43-driver
CMake Error at /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/pico-sdk/tools/CMakeLists.txt:116 (find_package):
  find_package called with invalid argument ".."
Call Stack (most recent call first):
  /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/pico-sdk/tools/CMakeLists.txt:224 (pico_init_pioasm)
  /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/pico-sdk/src/rp2_common/pico_cyw43_driver/CMakeLists.txt:51 (pico_generate_pio_header)


mbedtls available at /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/pico-sdk/lib/mbedtls
lwIP available at /home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/pico-sdk/lib/lwip
Using picotool from /home/manuel/.local/bin/picotool
-- Configuring incomplete, errors occurred!
```

</details>

## Contact

If you need help:
- Check FILM-DEV-RTOS-002 documentation for FreeRTOS context
- Review pico-examples/freertos/ for working examples
- Ask in #embedded or #rtos channels
