#include "pico/stdlib.h"
#include "FreeRTOS.h"
#include "task.h"

/* External LED on GPIO 2.
   Wire: GP2 -> resistor -> LED -> GND. */
#define LED_PIN 2

#ifndef BLINK_STACK_WORDS
#define BLINK_STACK_WORDS 512
#endif
#ifndef USE_PORT_ENABLE_AFTER_CREATE
#define USE_PORT_ENABLE_AFTER_CREATE 1
#endif
#ifndef USE_BUSY_WAIT
#define USE_BUSY_WAIT 1
#endif

static inline void diag_delay_ms(uint32_t ms) {
#if USE_BUSY_WAIT
    busy_wait_ms(ms);
#else
    sleep_ms(ms);
#endif
}

// Simple HardFault indicator: 4 quick blinks then pause, repeats
void isr_hardfault(void) {
    while (1) {
        for (int i = 0; i < 4; ++i) {
            gpio_put(LED_PIN, 1);
            diag_delay_ms(100);
            gpio_put(LED_PIN, 0);
            diag_delay_ms(100);
        }
        diag_delay_ms(800);
    }
}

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

    for (int i = 0 ; i < 10; i++) {
        gpio_put(LED_PIN, 1);
        sleep_ms(100);
        gpio_put(LED_PIN, 0);
        sleep_ms(100);
    }

    // Create a single blink task.
    BaseType_t create_result = xTaskCreate(
        blink_task,            // Task function
        "blink",               // Name (for debugging)
        BLINK_STACK_WORDS,     // Stack depth (words, not bytes)
        NULL,                  // Parameter
        tskIDLE_PRIORITY + 1,  // Priority
        NULL                   // Task handle
    );

    // Make sure interrupts are enabled before any SDK sleep, in case a prior critical section was left masked.
#if USE_PORT_ENABLE_AFTER_CREATE
    portENABLE_INTERRUPTS();
#endif

    // If task creation failed, show a distinct error pattern and halt here.
    if (create_result != pdPASS) {
        while (1) {
            // 2 quick blinks, pause
            for (int k = 0; k < 2; ++k) {
                gpio_put(LED_PIN, 1);
                diag_delay_ms(120);
                gpio_put(LED_PIN, 0);
                diag_delay_ms(120);
            }
            diag_delay_ms(800);
        }
    }

    // Start the FreeRTOS scheduler (never returns on success).
    // vTaskStartScheduler();

    // If we get here, the scheduler failed to start (e.g. not enough heap).
    // As a crude indicator, fast-blink using bare-metal delay.
    while (1) {
        gpio_put(LED_PIN, 1);
        diag_delay_ms(400);
        gpio_put(LED_PIN, 0);
        diag_delay_ms(400);
    }
}


