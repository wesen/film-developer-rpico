cmake_minimum_required(VERSION 3.13)
include($ENV{PICO_SDK_PATH}/pico_sdk_init.cmake)
project(pico_freertos_led_tutorial C CXX ASM)
pico_sdk_init()

set(FREERTOS_KERNEL_PATH ${CMAKE_SOURCE_DIR}/../../FreeRTOS-Kernel)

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
pico_enable_stdio_usb(pico_freertos_led_tutorial 1)
pico_enable_stdio_uart(pico_freertos_led_tutorial 0)
pico_add_extra_outputs(pico_freertos_led_tutorial)

