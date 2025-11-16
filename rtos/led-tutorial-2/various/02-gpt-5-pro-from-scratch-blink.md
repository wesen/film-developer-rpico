Alright, let’s nuke the old stuff from orbit and build a **minimal, known‑good FreeRTOS blink demo for Pico W** from scratch.

We’ll:

* Use **FreeRTOS non‑SMP** (`FreeRTOS-Kernel` repo, default branch)
* Use an **external LED on GP2** (because the Pico W onboard LED is on the Wi‑Fi chip and needs `cyw43_arch`, which complicates things for no benefit right now )
* Use the **standard ARM_CM0 FreeRTOS port** wired correctly to the Pico SDK’s interrupt handlers (the bit that usually trips people)

---

## 1. Folder layout

Create a new project folder, e.g.:

```text
pico-freertos-blink/
  CMakeLists.txt
  pico_sdk_import.cmake       # copied from pico-sdk
  FreeRTOS/
    CMakeLists.txt
    FreeRTOSConfig.h
    FreeRTOS-Kernel/          # git clone of FreeRTOS-Kernel
  blink/
    CMakeLists.txt
    main.c
```

### 1.1. Clone required repos

From inside `pico-freertos-blink`:

```bash
# 1) Pico SDK (if you don’t already have it somewhere)
git clone https://github.com/raspberrypi/pico-sdk --recurse-submodules

# 2) FreeRTOS kernel into FreeRTOS/FreeRTOS-Kernel
mkdir FreeRTOS
cd FreeRTOS
git clone https://github.com/FreeRTOS/FreeRTOS-Kernel
cd ..
```

> **Important:** Don’t use the SMP demos repo or an `-b smp` branch. We want the plain kernel repo with the `GCC/ARM_CM0` port.

Now copy the Pico SDK import file into the root:

```bash
cp pico-sdk/external/pico_sdk_import.cmake .
```

---

## 2. Root `CMakeLists.txt`

File: `CMakeLists.txt` (in `pico-freertos-blink/`):

```cmake
cmake_minimum_required(VERSION 3.13)

# Use the Pico SDK (PICO_SDK_PATH must be set or passed to CMake)
include(pico_sdk_import.cmake)

project(pico_freertos_blink C CXX ASM)

# Build for a Pico W board by default.
# If you’re on a plain Pico, change this to "pico".
if (NOT PICO_BOARD)
    set(PICO_BOARD pico_w)
endif()

pico_sdk_init()

add_subdirectory(FreeRTOS)
add_subdirectory(blink)
```

This matches the structure suggested in the Raspberry Pi forum example (root CMake that pulls in a FreeRTOS subdir and a blink subdir).

---

## 3. FreeRTOS CMake (library only)

File: `FreeRTOS/CMakeLists.txt`:

```cmake
# Path to the FreeRTOS-Kernel sources relative to this directory
set(FREERTOS_KERNEL_PATH ${CMAKE_CURRENT_LIST_DIR}/FreeRTOS-Kernel)

add_library(freertos_kernel
    ${FREERTOS_KERNEL_PATH}/list.c
    ${FREERTOS_KERNEL_PATH}/queue.c
    ${FREERTOS_KERNEL_PATH}/tasks.c
    ${FREERTOS_KERNEL_PATH}/portable/MemMang/heap_4.c
    ${FREERTOS_KERNEL_PATH}/portable/GCC/ARM_CM0/port.c
    ${FREERTOS_KERNEL_PATH}/portable/GCC/ARM_CM0/portasm.c
)

target_include_directories(freertos_kernel PUBLIC
    ${CMAKE_CURRENT_LIST_DIR}                       # for FreeRTOSConfig.h
    ${FREERTOS_KERNEL_PATH}/include
    ${FREERTOS_KERNEL_PATH}/portable/GCC/ARM_CM0
)
```

Notes:

* This is the **non‑SMP ARM_CM0 GCC port** + `heap_4` memory manager. That’s the minimal set you need for tasks + `vTaskDelay`.
* We expose this as a normal CMake library `freertos_kernel` that you link your app against.

---

## 4. FreeRTOS configuration for RP2040

This is the piece that tends to be “the thing that’s secretly wrong”.

File: `FreeRTOS/FreeRTOSConfig.h`:

```c
#ifndef FREERTOS_CONFIG_H
#define FREERTOS_CONFIG_H

/* Use Pico SDK ISR names for the FreeRTOS port.
   These are critical for the scheduler to run. */
#define vPortSVCHandler    isr_svcall
#define xPortPendSVHandler isr_pendsv
#define xPortSysTickHandler isr_systick

#include <stdint.h>
#include <stddef.h>

/* Tick type width: required by newer FreeRTOS versions. */
#define configTICK_TYPE_WIDTH_IN_BITS      TICK_TYPE_WIDTH_32_BITS

/* Core kernel settings */
#define configUSE_PREEMPTION               1
#define configUSE_PORT_OPTIMISED_TASK_SELECTION 0
#define configUSE_TICKLESS_IDLE            0

/* RP2040 default system clock is 125 MHz with the SDK. */
#define configCPU_CLOCK_HZ                 (125000000UL)  /* 125 MHz */ 
#define configTICK_RATE_HZ                 1000           /* 1 ms tick */
#define configMAX_PRIORITIES               5
#define configMINIMAL_STACK_SIZE           128
#define configMAX_TASK_NAME_LEN            16
#define configUSE_16_BIT_TICKS             0
#define configIDLE_SHOULD_YIELD            1

#define configUSE_TASK_NOTIFICATIONS       1
#define configTASK_NOTIFICATION_ARRAY_ENTRIES 3

#define configUSE_MUTEXES                  0
#define configUSE_RECURSIVE_MUTEXES        0
#define configUSE_COUNTING_SEMAPHORES      0
#define configQUEUE_REGISTRY_SIZE          0
#define configUSE_QUEUE_SETS               0
#define configUSE_TIME_SLICING             1
#define configUSE_NEWLIB_REENTRANT         0
#define configENABLE_BACKWARD_COMPATIBILITY 0
#define configNUM_THREAD_LOCAL_STORAGE_POINTERS 0

#define configSTACK_DEPTH_TYPE             uint16_t
#define configMESSAGE_BUFFER_LENGTH_TYPE   size_t

/* Memory allocation: heap_4.c inside the kernel */
#define configSUPPORT_STATIC_ALLOCATION    0
#define configSUPPORT_DYNAMIC_ALLOCATION   1
#define configTOTAL_HEAP_SIZE              (16 * 1024)

/* Hooks (all off for now) */
#define configUSE_IDLE_HOOK                0
#define configUSE_TICK_HOOK                0
#define configCHECK_FOR_STACK_OVERFLOW     0
#define configUSE_MALLOC_FAILED_HOOK       0
#define configUSE_DAEMON_TASK_STARTUP_HOOK 0

/* Run-time stats / trace (off) */
#define configGENERATE_RUN_TIME_STATS      0
#define configUSE_TRACE_FACILITY           0
#define configUSE_STATS_FORMATTING_FUNCTIONS 0

/* Co-routines (unused) */
#define configUSE_CO_ROUTINES              0
#define configMAX_CO_ROUTINE_PRIORITIES    1

/* Software timers (we’re not using them in this demo) */
#define configUSE_TIMERS                   0
#define configTIMER_TASK_PRIORITY          3
#define configTIMER_QUEUE_LENGTH           10
#define configTIMER_TASK_STACK_DEPTH       configMINIMAL_STACK_SIZE

/* Assertions – you can wire this up properly later if you want. */
#define configASSERT(x)

/* Which API functions get built */
#define INCLUDE_vTaskPrioritySet           1
#define INCLUDE_uxTaskPriorityGet          1
#define INCLUDE_vTaskDelete                1
#define INCLUDE_vTaskSuspend               1
#define INCLUDE_xResumeFromISR             1
#define INCLUDE_vTaskDelayUntil            1
#define INCLUDE_vTaskDelay                 1
#define INCLUDE_xTaskGetSchedulerState     1
#define INCLUDE_xTaskGetCurrentTaskHandle  1
#define INCLUDE_uxTaskGetStackHighWaterMark 0
#define INCLUDE_xTaskGetIdleTaskHandle     0
#define INCLUDE_eTaskGetState              0
#define INCLUDE_xEventGroupSetBitFromISR   0
#define INCLUDE_xTimerPendFunctionCall     0
#define INCLUDE_xTaskAbortDelay            0
#define INCLUDE_xTaskGetHandle             0
#define INCLUDE_xTaskResumeFromISR         1

#endif /* FREERTOS_CONFIG_H */
```

Key bits that tend to be “the secret sauce”:

* The **ISR mappings** at the top:

  ```c
  #define vPortSVCHandler    isr_svcall
  #define xPortPendSVHandler isr_pendsv
  #define xPortSysTickHandler isr_systick
  ```

  That wires the FreeRTOS port’s handlers into the **RP2040’s vector table entries that the Pico SDK uses**. If you miss this, the scheduler never runs.

* `configCPU_CLOCK_HZ` matches the SDK’s default 125 MHz clock for RP2040.

* `configSUPPORT_DYNAMIC_ALLOCATION=1` + `heap_4.c` + `configTOTAL_HEAP_SIZE` gives you a simple internal heap; no extra helper file.

---

## 5. Blink app CMake

File: `blink/CMakeLists.txt`:

```cmake
add_executable(freertos_blink
    main.c
)

target_link_libraries(freertos_blink
    pico_stdlib
    freertos_kernel
)

# No stdio – we just want an LED blink with nothing else in the way.
pico_enable_stdio_usb(freertos_blink 0)
pico_enable_stdio_uart(freertos_blink 0)

pico_add_extra_outputs(freertos_blink)
```

This mirrors the pattern used in the RPi forum example (`target_link_libraries(blink pico_stdlib freertos)`), just with our library name.

---

## 6. The actual FreeRTOS blink task

File: `blink/main.c`:

```c
#include "pico/stdlib.h"
#include "FreeRTOS.h"
#include "task.h"

/* External LED on GPIO 2.
   Wire: GP2 -> resistor -> LED -> GND. */
#define LED_PIN 2

static void blink_task(void *pvParameters)
{
    (void) pvParameters;

    const TickType_t delay = pdMS_TO_TICKS(500);

    for (;;)
    {
        gpio_put(LED_PIN, 1);
        vTaskDelay(delay);
        gpio_put(LED_PIN, 0);
        vTaskDelay(delay);
    }
}

int main(void)
{
    // Basic GPIO init – just the LED pin.
    gpio_init(LED_PIN);
    gpio_set_dir(LED_PIN, GPIO_OUT);
    gpio_put(LED_PIN, 0);

    // Create a single blink task.
    xTaskCreate(
        blink_task,            // Task function
        "blink",               // Name (for debugging)
        256,                   // Stack depth (words, not bytes)
        NULL,                  // Parameter
        tskIDLE_PRIORITY + 1,  // Priority
        NULL                   // Task handle
    );

    // Start the FreeRTOS scheduler (never returns on success).
    vTaskStartScheduler();

    // If we get here, the scheduler failed to start (e.g. not enough heap).
    // As a crude indicator, fast-blink using bare-metal delay.
    while (1) {
        gpio_put(LED_PIN, 1);
        sleep_ms(100);
        gpio_put(LED_PIN, 0);
        sleep_ms(100);
    }
}
```

This is deliberately bare‑bones:

* No USB/UART.
* One task, one LED, `vTaskDelay` in a loop.
* If the scheduler somehow fails (e.g. mis‑sized heap), you get a different “fast blink” pattern so it’s visibly different from “nothing happens”.

---

## 7. Build & flash

From `pico-freertos-blink/`:

1. Make sure `PICO_SDK_PATH` is set (or pass it into CMake):

   ```bash
   export PICO_SDK_PATH=$PWD/pico-sdk
   ```

2. Configure and build:

   ```bash
   mkdir build
   cd build
   cmake ..
   make
   ```

   After this, you should have:

   ```text
   build/blink/freertos_blink.uf2
   ```

3. Flash to the Pico W:

   * Hold **BOOTSEL** while plugging in USB.
   * It appears as a mass‑storage drive.
   * Copy `freertos_blink.uf2` onto it.

When it reboots, the **external LED on GP2** should blink at 0.5 s on / 0.5 s off.

---

## 8. What was “the thing you don’t get”?

Boiling it down:

1. **You must use the right FreeRTOS port** for RP2040 and include all of its source files (including the new `portasm.c` in current kernels).

2. **You must map the FreeRTOS handlers** to the Pico SDK’s interrupt names:

   ```c
   #define vPortSVCHandler    isr_svcall
   #define xPortPendSVHandler isr_pendsv
   #define xPortSysTickHandler isr_systick
   ```

   Without this, the scheduler simply never runs.

3. The **Pico W onboard LED is *not* on a normal GPIO**, so all generic “blink the onboard LED” examples that use `PICO_DEFAULT_LED_PIN` do nothing on a Pico W unless they pull in the `cyw43` architecture layer.

The project above dodges all of those landmines and gives you a tiny, clean baseline. Once this runs on your hardware, we can layer C++ wrappers, multiple tasks, queues, and eventually Wi‑Fi/BLE onto it — but you’ll always have this “known good” FreeRTOS + Pico W skeleton to fall back on.


