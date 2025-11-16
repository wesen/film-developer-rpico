cmake_minimum_required(VERSION 3.13)

# Use the Pico SDK (PICO_SDK_PATH must be set or passed to CMake)
include($ENV{PICO_SDK_PATH}/pico_sdk_init.cmake)

project(pico_freertos_blink_2 C CXX ASM)

# Build for a Pico W board by default.
# If you’re on a plain Pico, change this to "pico".
if (NOT DEFINED PICO_BOARD)
    set(PICO_BOARD pico_w)
endif()

pico_sdk_init()

add_subdirectory(FreeRTOS)
add_subdirectory(blink)


