#include "pico/stdlib.h"

#ifndef LED_TUTORIAL_EXT_LED_PIN
#define LED_TUTORIAL_EXT_LED_PIN 2
#endif

int main(void) {
    gpio_init(LED_TUTORIAL_EXT_LED_PIN);
    gpio_set_dir(LED_TUTORIAL_EXT_LED_PIN, true);
    while (true) {
        gpio_put(LED_TUTORIAL_EXT_LED_PIN, 1);
        sleep_ms(500);
        gpio_put(LED_TUTORIAL_EXT_LED_PIN, 0);
        sleep_ms(500);
    }
}


