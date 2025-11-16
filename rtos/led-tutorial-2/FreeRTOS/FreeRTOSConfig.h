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
#define configIDLE_SHOULD_YIELD            1
/* Cortex-M0+ has no MPU; explicitly disable to satisfy port requirements */
#define configENABLE_MPU                   0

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
#define configTOTAL_HEAP_SIZE              (32 * 1024)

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


