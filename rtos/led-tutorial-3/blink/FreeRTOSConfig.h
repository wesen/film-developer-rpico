/*
 * FreeRTOSConfig.h for RP2040 (Pico W) - Tutorial 3
 * Based on official pico-examples and FreeRTOS V11.2.0 best practices
 */

#ifndef FREERTOS_CONFIG_H
#define FREERTOS_CONFIG_H

/* Use Pico SDK ISR names for the FreeRTOS port.
   These are CRITICAL - without them, the scheduler won't start. */
#define vPortSVCHandler    isr_svcall
#define xPortPendSVHandler isr_pendsv
#define xPortSysTickHandler isr_systick

#include <stdint.h>
#include <stddef.h>

/* Core kernel settings */
#define configUSE_PREEMPTION                    1
#define configUSE_PORT_OPTIMISED_TASK_SELECTION 0
#define configUSE_TICKLESS_IDLE                 0
#define configCPU_CLOCK_HZ                      125000000  /* 125 MHz default for RP2040 */
#define configTICK_RATE_HZ                      1000       /* 1 ms tick */
#define configMAX_PRIORITIES                    5
#define configMINIMAL_STACK_SIZE                128        /* Words, not bytes */
#define configMAX_TASK_NAME_LEN                 16
#define configIDLE_SHOULD_YIELD                 1

/* Tick type: use 32-bit ticks (required for newer FreeRTOS) */
#define configTICK_TYPE_WIDTH_IN_BITS           TICK_TYPE_WIDTH_32_BITS

/* Single-core configuration (set to 2 for SMP) */
#define configNUMBER_OF_CORES                   1

/* Task notifications */
#define configUSE_TASK_NOTIFICATIONS            1
#define configTASK_NOTIFICATION_ARRAY_ENTRIES   3

/* Synchronization primitives (off for minimal blink) */
#define configUSE_MUTEXES                       0
#define configUSE_RECURSIVE_MUTEXES             0
#define configUSE_COUNTING_SEMAPHORES           0
#define configUSE_EVENT_GROUPS                  1
#define configQUEUE_REGISTRY_SIZE               0
#define configUSE_QUEUE_SETS                    0

/* Other settings */
#define configUSE_TIME_SLICING                  1
#define configUSE_NEWLIB_REENTRANT              0
#define configENABLE_BACKWARD_COMPATIBILITY     0
#define configNUM_THREAD_LOCAL_STORAGE_POINTERS 0
#define configSTACK_DEPTH_TYPE                  uint16_t
#define configMESSAGE_BUFFER_LENGTH_TYPE        size_t

/* Memory allocation: using heap_4 */
#define configSUPPORT_STATIC_ALLOCATION         0
#define configSUPPORT_DYNAMIC_ALLOCATION        1
#define configTOTAL_HEAP_SIZE                   (32 * 1024)  /* 32 KB */

/* Hook functions - ENABLED for diagnostics */
#define configUSE_IDLE_HOOK                     0
#define configUSE_TICK_HOOK                     0
#define configCHECK_FOR_STACK_OVERFLOW          2  /* Method 2: check high-water mark */
#define configUSE_MALLOC_FAILED_HOOK            1  /* Catch heap exhaustion */
#define configUSE_DAEMON_TASK_STARTUP_HOOK      0

/* Run-time stats / trace (off) */
#define configGENERATE_RUN_TIME_STATS           0
#define configUSE_TRACE_FACILITY                0
#define configUSE_STATS_FORMATTING_FUNCTIONS    0

/* Co-routines (unused) */
#define configUSE_CO_ROUTINES                   0
#define configMAX_CO_ROUTINE_PRIORITIES         1

/* Software timers (required by RP2040 port ISR path) */
#define configUSE_TIMERS                        1
#define configTIMER_TASK_PRIORITY               3
#define configTIMER_QUEUE_LENGTH                10
#define configTIMER_TASK_STACK_DEPTH            configMINIMAL_STACK_SIZE

/* Assertions - define for debugging */
#define configASSERT(x) if(!(x)) __builtin_trap()

/* API functions to include */
#define INCLUDE_vTaskPrioritySet                1
#define INCLUDE_uxTaskPriorityGet               1
#define INCLUDE_vTaskDelete                     1
#define INCLUDE_vTaskSuspend                    1
#define INCLUDE_xResumeFromISR                  1
#define INCLUDE_vTaskDelayUntil                 1
#define INCLUDE_vTaskDelay                      1
#define INCLUDE_xTaskGetSchedulerState          1
#define INCLUDE_xTaskGetCurrentTaskHandle       1
#define INCLUDE_uxTaskGetStackHighWaterMark     1  /* For stack usage analysis */
#define INCLUDE_xTaskGetIdleTaskHandle          0
#define INCLUDE_eTaskGetState                   0
#define INCLUDE_xEventGroupSetBitFromISR        0
#define INCLUDE_xTimerPendFunctionCall          0
#undef  INCLUDE_xTimerPendFunctionCall
#define INCLUDE_xTimerPendFunctionCall          1
#define INCLUDE_xTaskAbortDelay                 0
#define INCLUDE_xTaskGetHandle                  0
#define INCLUDE_xTaskResumeFromISR              1

/* RP2040-specific settings (from rp2040_config.h) */
/* These are optional overrides; defaults are usually fine */
// #define configSUPPORT_PICO_SYNC_INTEROP      1  /* Allow SDK sync primitives in tasks */
// #define configSUPPORT_PICO_TIME_INTEROP      1  /* Allow SDK sleep_ms in tasks */

#endif /* FREERTOS_CONFIG_H */

