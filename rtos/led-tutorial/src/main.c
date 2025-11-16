#include "pico/stdlib.h"
#include "hardware/gpio.h"
#include "FreeRTOS.h"
#include "task.h"
#include "timers.h"
#include <stdio.h>

#if defined(PICO_CYW43_SUPPORTED) && defined(LED_TUTORIAL_USE_CYW43)
#include "pico/cyw43_arch.h"
#endif

#ifndef LED_TUTORIAL_EXT_LED_PIN
#define LED_TUTORIAL_EXT_LED_PIN 2
#endif

#define DEBUG_PIN_TASK 3
#define DEBUG_PIN_IDLE 4
#define DEBUG_PIN_TICK 5

/* Map RP2040 SDK vector names to FreeRTOS port handlers (ensures scheduler hooks) */
extern void SVC_Handler(void);
extern void PendSV_Handler(void);
extern void SysTick_Handler(void);
void isr_svcall(void)    { SVC_Handler(); }
void isr_pendsv(void)    { PendSV_Handler(); }
void isr_systick(void)   { SysTick_Handler(); }

static void hello_task(void *arg) {
    (void)arg;
    while (1) {
#if defined(PICO_CYW43_SUPPORTED) && defined(LED_TUTORIAL_USE_CYW43)
        cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, 1);
        vTaskDelay(pdMS_TO_TICKS(500));
        cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, 0);
        vTaskDelay(pdMS_TO_TICKS(500));
#else
        gpio_put(DEBUG_PIN_TASK, 1);
        gpio_put(LED_TUTORIAL_EXT_LED_PIN, 1);
        vTaskDelay(pdMS_TO_TICKS(500));
        gpio_put(DEBUG_PIN_TASK, 0);
        gpio_put(LED_TUTORIAL_EXT_LED_PIN, 0);
        vTaskDelay(pdMS_TO_TICKS(500));
#endif
    }
}

/* Required by FreeRTOS when configKERNEL_PROVIDED_STATIC_MEMORY is 1 */
void vApplicationGetIdleTaskMemory(StaticTask_t **ppxIdleTaskTCBBuffer,
                                   StackType_t **ppxIdleTaskStackBuffer,
                                   uint32_t *pulIdleTaskStackSize) {
    static StaticTask_t xIdleTaskTCB;
    static StackType_t uxIdleTaskStack[configMINIMAL_STACK_SIZE];
    *ppxIdleTaskTCBBuffer = &xIdleTaskTCB;
    *ppxIdleTaskStackBuffer = uxIdleTaskStack;
    *pulIdleTaskStackSize = configMINIMAL_STACK_SIZE;
}

/* Required by FreeRTOS when configUSE_TIMERS is 1 */
void vApplicationGetTimerTaskMemory(StaticTask_t **ppxTimerTaskTCBBuffer,
                                    StackType_t **ppxTimerTaskStackBuffer,
                                    uint32_t *pulTimerTaskStackSize) {
    static StaticTask_t xTimerTaskTCB;
    static StackType_t uxTimerTaskStack[configTIMER_TASK_STACK_DEPTH];
    *ppxTimerTaskTCBBuffer = &xTimerTaskTCB;
    *ppxTimerTaskStackBuffer = uxTimerTaskStack;
    *pulTimerTaskStackSize = configTIMER_TASK_STACK_DEPTH;
}

/* Required by FreeRTOS when configCHECK_FOR_STACK_OVERFLOW is 2 */
void vApplicationStackOverflowHook(TaskHandle_t xTask, char *pcTaskName) {
    (void)xTask;
    (void)pcTaskName;
    /* Stack overflow detected - halt */
    taskDISABLE_INTERRUPTS();
    for (;;) {
        tight_loop_contents();
    }
}

/* Idle hook: visible slow toggle on DEBUG_PIN_IDLE */
void vApplicationIdleHook(void) {
    static uint32_t ctr = 0;
    if (++ctr % 200000 == 0) {
        gpio_put(DEBUG_PIN_IDLE, 1);
    } else if (ctr % 200000 == 100000) {
        gpio_put(DEBUG_PIN_IDLE, 0);
    }
}

/* Tick hook: 1 kHz toggle on DEBUG_PIN_TICK (narrow pulses) */
void vApplicationTickHook(void) {
    static bool t = false;
    t = !t;
    gpio_put(DEBUG_PIN_TICK, t);
}

int main(void) {
#if defined(PICO_CYW43_SUPPORTED) && defined(LED_TUTORIAL_USE_CYW43)
    if (cyw43_arch_init() != 0) while (1) { tight_loop_contents(); }
#else
    gpio_init(LED_TUTORIAL_EXT_LED_PIN);
    gpio_set_dir(LED_TUTORIAL_EXT_LED_PIN, true);
    gpio_init(DEBUG_PIN_TASK);
    gpio_set_dir(DEBUG_PIN_TASK, true);
    gpio_put(DEBUG_PIN_TASK, 0);
    gpio_init(DEBUG_PIN_IDLE);
    gpio_set_dir(DEBUG_PIN_IDLE, true);
    gpio_put(DEBUG_PIN_IDLE, 0);
    gpio_init(DEBUG_PIN_TICK);
    gpio_set_dir(DEBUG_PIN_TICK, true);
    gpio_put(DEBUG_PIN_TICK, 0);
    // Pre-scheduler blink (3 cycles) to confirm code is running
    for (int i = 0; i < 3; ++i) {
        gpio_put(LED_TUTORIAL_EXT_LED_PIN, 1);
        sleep_ms(150);
        gpio_put(LED_TUTORIAL_EXT_LED_PIN, 0);
        sleep_ms(150);
    }
#endif
    xTaskCreate(hello_task, "hello", 1024, NULL, tskIDLE_PRIORITY + 1, NULL);
    vTaskStartScheduler();
    // If scheduler failed to start, fast blink forever
    while (1) {
        gpio_put(LED_TUTORIAL_EXT_LED_PIN, 1);
        sleep_ms(100);
        gpio_put(LED_TUTORIAL_EXT_LED_PIN, 0);
        sleep_ms(100);
    }
    return 0;
}

