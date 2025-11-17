/*
 * FreeRTOS Blink Tutorial 3 - Correct Implementation
 * 
 * Uses official RP2040 port with:
 * - Divider save/restore (automatic via portUSE_DIVIDER_SAVE_RESTORE)
 * - Proper pre-scheduler patterns (busy_wait_ms only)
 * - LED diagnostics on GP2/3/4
 * - Stack overflow and malloc-failed hooks
 */

#include "pico/stdlib.h"
#include "FreeRTOS.h"
#include "task.h"

/* LED pins for diagnostics */
#define LED_PIN         2  /* Main blink LED (external on GP2) */
#define HEARTBEAT_PIN   3  /* Heartbeat toggle (shows scheduler running) */
#define FAULT_PIN       4  /* Fault indicator (HIGH = fault occurred) */

/* Task stack size in WORDS (not bytes) */
#define BLINK_TASK_STACK_WORDS  512

/* Forward declarations */
void vApplicationStackOverflowHook(TaskHandle_t xTask, char *pcTaskName);
void vApplicationMallocFailedHook(void);

/*
 * HardFault handler - 4 fast blinks on LED_PIN, then set FAULT_PIN HIGH
 */
void isr_hardfault(void) {
    gpio_put(FAULT_PIN, 1);  /* Set fault indicator */
    while (1) {
        for (int i = 0; i < 4; ++i) {
            gpio_put(LED_PIN, 1);
            busy_wait_ms(100);
            gpio_put(LED_PIN, 0);
            busy_wait_ms(100);
        }
        busy_wait_ms(800);
    }
}

/*
 * Stack overflow hook - 3 fast blinks on LED_PIN, then set FAULT_PIN HIGH
 * Called by FreeRTOS when configCHECK_FOR_STACK_OVERFLOW detects overflow
 */
void vApplicationStackOverflowHook(TaskHandle_t xTask, char *pcTaskName) {
    (void)xTask;
    (void)pcTaskName;
    
    gpio_put(FAULT_PIN, 1);  /* Set fault indicator */
    while (1) {
        for (int i = 0; i < 3; ++i) {
            gpio_put(LED_PIN, 1);
            busy_wait_ms(100);
            gpio_put(LED_PIN, 0);
            busy_wait_ms(100);
        }
        busy_wait_ms(800);
    }
}

/*
 * Malloc failed hook - 5 fast blinks on LED_PIN, then set FAULT_PIN HIGH
 * Called by FreeRTOS when heap allocation fails
 */
void vApplicationMallocFailedHook(void) {
    gpio_put(FAULT_PIN, 1);  /* Set fault indicator */
    while (1) {
        for (int i = 0; i < 5; ++i) {
            gpio_put(LED_PIN, 1);
            busy_wait_ms(100);
            gpio_put(LED_PIN, 0);
            busy_wait_ms(100);
        }
        busy_wait_ms(800);
    }
}

/*
 * Blink task - toggles LED_PIN and HEARTBEAT_PIN every 500 ms
 */
static void blink_task(void *pvParameters) {
    (void)pvParameters;
    
    const TickType_t delay = pdMS_TO_TICKS(500);
    
    for (;;) {
        gpio_put(LED_PIN, 1);
        gpio_put(HEARTBEAT_PIN, 1);
        vTaskDelay(delay);
        
        gpio_put(LED_PIN, 0);
        gpio_put(HEARTBEAT_PIN, 0);
        vTaskDelay(delay);
    }
}

int main(void) {
    /* Initialize GPIO for all diagnostic LEDs */
    gpio_init(LED_PIN);
    gpio_set_dir(LED_PIN, GPIO_OUT);
    gpio_put(LED_PIN, 0);
    
    gpio_init(HEARTBEAT_PIN);
    gpio_set_dir(HEARTBEAT_PIN, GPIO_OUT);
    gpio_put(HEARTBEAT_PIN, 0);
    
    gpio_init(FAULT_PIN);
    gpio_set_dir(FAULT_PIN, GPIO_OUT);
    gpio_put(FAULT_PIN, 0);
    
    /* Pre-scheduler test pattern: 10 fast blinks to show we reached main() */
    for (int i = 0; i < 10; i++) {
        gpio_put(LED_PIN, 1);
        busy_wait_ms(100);  /* Use busy_wait_ms pre-scheduler (no interrupt dependency) */
        gpio_put(LED_PIN, 0);
        busy_wait_ms(100);
    }
    
    /* Create the blink task */
    BaseType_t create_result = xTaskCreate(
        blink_task,                 /* Task function */
        "blink",                    /* Name (for debugging) */
        BLINK_TASK_STACK_WORDS,     /* Stack depth in WORDS */
        NULL,                       /* Parameter */
        tskIDLE_PRIORITY + 1,       /* Priority */
        NULL                        /* Task handle */
    );
    
    /* Check if task creation succeeded */
    if (create_result != pdPASS) {
        /* Task creation failed - show error pattern and halt */
        gpio_put(FAULT_PIN, 1);
        while (1) {
            for (int k = 0; k < 2; ++k) {
                gpio_put(LED_PIN, 1);
                busy_wait_ms(120);
                gpio_put(LED_PIN, 0);
                busy_wait_ms(120);
            }
            busy_wait_ms(800);
        }
    }
    
    /* Start the FreeRTOS scheduler - never returns on success */
    vTaskStartScheduler();
    
    /* If we get here, scheduler failed to start (e.g., not enough heap) */
    /* Show fallback pattern: steady 400 ms blink */
    gpio_put(FAULT_PIN, 1);
    while (1) {
        gpio_put(LED_PIN, 1);
        busy_wait_ms(400);
        gpio_put(LED_PIN, 0);
        busy_wait_ms(400);
    }
}

