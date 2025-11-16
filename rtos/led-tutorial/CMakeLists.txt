cmake_minimum_required(VERSION 3.13)
include($ENV{PICO_SDK_PATH}/pico_sdk_init.cmake)
project(pico_freertos_led_tutorial C CXX ASM)
# Default to Pico W unless overridden by the user
if (NOT DEFINED PICO_BOARD)
    set(PICO_BOARD pico_w)
endif()
pico_sdk_init()

set(FREERTOS_KERNEL_PATH ${CMAKE_SOURCE_DIR}/../../FreeRTOS-Kernel)

# Options
option(LED_TUTORIAL_USE_CYW43 "Use CYW43 LED on Pico W (disable to use external GPIO)" OFF)
set(LED_TUTORIAL_EXT_LED_PIN 2 CACHE STRING "External LED GPIO pin (default GP2)")

add_library(freertos_kernel STATIC
    ${FREERTOS_KERNEL_PATH}/list.c
    ${FREERTOS_KERNEL_PATH}/queue.c
    ${FREERTOS_KERNEL_PATH}/tasks.c
    ${FREERTOS_KERNEL_PATH}/timers.c
    ${FREERTOS_KERNEL_PATH}/portable/GCC/ARM_CM0/port.c
    ${FREERTOS_KERNEL_PATH}/portable/GCC/ARM_CM0/portasm.c
    ${FREERTOS_KERNEL_PATH}/portable/MemMang/heap_4.c
)
target_include_directories(freertos_kernel PUBLIC
    ${FREERTOS_KERNEL_PATH}/include
    ${FREERTOS_KERNEL_PATH}/portable/GCC/ARM_CM0
    ${CMAKE_CURRENT_SOURCE_DIR}  # For FreeRTOSConfig.h
)

add_executable(pico_freertos_led_tutorial
    src/main.c
)
target_link_libraries(pico_freertos_led_tutorial
    pico_stdlib
    hardware_gpio
    freertos_kernel
)
if (LED_TUTORIAL_USE_CYW43 AND PICO_CYW43_SUPPORTED)
    target_link_libraries(pico_freertos_led_tutorial pico_cyw43_arch_none)
    target_compile_definitions(pico_freertos_led_tutorial PRIVATE LED_TUTORIAL_USE_CYW43=1)
endif()
target_compile_definitions(pico_freertos_led_tutorial PRIVATE LED_TUTORIAL_EXT_LED_PIN=${LED_TUTORIAL_EXT_LED_PIN})

pico_enable_stdio_usb(pico_freertos_led_tutorial 0)
pico_enable_stdio_uart(pico_freertos_led_tutorial 0)
pico_add_extra_outputs(pico_freertos_led_tutorial)

# Minimal bare-metal GPIO blink (no RTOS, no USB) for sanity testing
add_executable(pico_gpio_blink
    src/simple_blink.c
)
target_link_libraries(pico_gpio_blink
    pico_stdlib
    hardware_gpio
)
target_compile_definitions(pico_gpio_blink PRIVATE LED_TUTORIAL_EXT_LED_PIN=${LED_TUTORIAL_EXT_LED_PIN})
pico_enable_stdio_usb(pico_gpio_blink 0)
pico_enable_stdio_uart(pico_gpio_blink 0)
pico_add_extra_outputs(pico_gpio_blink)

