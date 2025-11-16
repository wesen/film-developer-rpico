/*
 * FreeRTOS Kernel Configuration for RP2040
 * Minimal configuration for Raspberry Pi Pico
 */

#ifndef FREERTOS_CONFIG_H
#define FREERTOS_CONFIG_H

/* Map FreeRTOS port interrupt handlers to RP2040/CMSIS names used by the SDK */
#define vPortSVCHandler     SVC_Handler
#define xPortPendSVHandler  PendSV_Handler
#define xPortSysTickHandler SysTick_Handler

/* Hardware description */
/* RP2040 runs at 125MHz by default */
#define configCPU_CLOCK_HZ                          (125000000UL)

/* Scheduling behavior */
#define configTICK_RATE_HZ                          (1000)  /* 1ms tick */
#define configUSE_PREEMPTION                        1
#define configUSE_TIME_SLICING                     1
#define configMAX_PRIORITIES                       5
#define configMINIMAL_STACK_SIZE                   (256)
#define configMAX_TASK_NAME_LEN                    16
/* Use 32-bit ticks on RP2040 (older kernel branch compatibility) */
#define configUSE_16_BIT_TICKS                     0
#define configIDLE_SHOULD_YIELD                    1
#define configTASK_NOTIFICATION_ARRAY_ENTRIES      1

/* Memory allocation */
#define configSUPPORT_STATIC_ALLOCATION             1
#define configSUPPORT_DYNAMIC_ALLOCATION            1
#define configTOTAL_HEAP_SIZE                       (16 * 1024)  /* 16KB heap */
#define configAPPLICATION_ALLOCATED_HEAP            0

/* Software timers */
#define configUSE_TIMERS                           1
#define configTIMER_TASK_PRIORITY                  (configMAX_PRIORITIES - 1)
#define configTIMER_TASK_STACK_DEPTH               (256)
#define configTIMER_QUEUE_LENGTH                   10

/* Event groups and stream buffers */
#define configUSE_EVENT_GROUPS                     1
#define configUSE_STREAM_BUFFERS                   1

/* Interrupt configuration */
/* Cortex-M0+ doesn't have configurable interrupt priorities */
#define configKERNEL_INTERRUPT_PRIORITY            0
#define configMAX_SYSCALL_INTERRUPT_PRIORITY      0
#define configMAX_API_CALL_INTERRUPT_PRIORITY      0

/* MPU configuration - RP2040 doesn't have MPU */
#define configENABLE_MPU                           0
/* RP2040 dual-core; run FreeRTOS on a single core */
#define configNUMBER_OF_CORES                      1

/* Hooks */
#define configUSE_IDLE_HOOK                        1
#define configUSE_TICK_HOOK                        1
#define configUSE_MALLOC_FAILED_HOOK               0
#define configCHECK_FOR_STACK_OVERFLOW             2

/* Debugging */
#define configASSERT( x )                          if( ( x ) == 0 ) { taskDISABLE_INTERRUPTS(); for( ;; ); }

/* API includes */
#define INCLUDE_vTaskPrioritySet                    1
#define INCLUDE_uxTaskPriorityGet                  1
#define INCLUDE_vTaskDelete                         1
#define INCLUDE_vTaskSuspend                        1
#define INCLUDE_xTaskDelayUntil                     1
#define INCLUDE_vTaskDelay                          1
#define INCLUDE_xTaskGetSchedulerState              1
#define INCLUDE_xTaskGetCurrentTaskHandle          1
#define INCLUDE_xTaskResumeFromISR                  1

/* Features */
#define configUSE_TASK_NOTIFICATIONS                1
#define configUSE_MUTEXES                          1
#define configUSE_RECURSIVE_MUTEXES                1
#define configUSE_COUNTING_SEMAPHORES              1

#endif /* FREERTOS_CONFIG_H */

