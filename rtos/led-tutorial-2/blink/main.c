#include "pico/stdlib.h"
#include "FreeRTOS.h"
#include "task.h"

/* External LED on GPIO 2.
   Wire: GP2 -> resistor -> LED -> GND. */
#define LED_PIN 2

// Simple HardFault indicator: 4 quick blinks then pause, repeats
void isr_hardfault(void) {
    while (1) {
        for (int i = 0; i < 4; ++i) {
            gpio_put(LED_PIN, 1);
            sleep_ms(100);
            gpio_put(LED_PIN, 0);
            sleep_ms(100);
        }
        sleep_ms(800);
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
        512,                   // Stack depth (words, not bytes) - larger to rule out undersize issues
        NULL,                  // Parameter
        tskIDLE_PRIORITY + 1,  // Priority
        NULL                   // Task handle
    );

    // Make sure interrupts are enabled before any SDK sleep, in case a prior critical section was left masked.
    portENABLE_INTERRUPTS();

    // If task creation failed, show a distinct error pattern and halt here.
    if (create_result != pdPASS) {
        while (1) {
            // 2 quick blinks, pause
            for (int k = 0; k < 2; ++k) {
                gpio_put(LED_PIN, 1);
                busy_wait_ms(120);
                gpio_put(LED_PIN, 0);
                busy_wait_ms(120);
            }
            busy_wait_ms(800);
        }
    }

    // Start the FreeRTOS scheduler (never returns on success).
    // vTaskStartScheduler();

    // If we get here, the scheduler failed to start (e.g. not enough heap).
    // As a crude indicator, fast-blink using bare-metal delay.
    while (1) {
        gpio_put(LED_PIN, 1);
        busy_wait_ms(400);
        gpio_put(LED_PIN, 0);
        busy_wait_ms(400);
    }
}


