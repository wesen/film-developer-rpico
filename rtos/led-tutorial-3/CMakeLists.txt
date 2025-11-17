cmake_minimum_required(VERSION 3.13)

# Pull in SDK first (must be before project) so PICO_PLATFORM is set
include(pico_sdk_import.cmake)

# Pull in FreeRTOS (must be before project) - point to kernel RP2040 import
set(FREERTOS_KERNEL_PATH "/home/manuel/code/wesen/corporate-headquarters/film-developer-rpico/FreeRTOS-Kernel")
include("${FREERTOS_KERNEL_PATH}/portable/ThirdParty/GCC/RP2040/FreeRTOS_Kernel_import.cmake")

project(led_tutorial_3 C CXX ASM)
set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

# Initialize the SDK
include("${PICO_SDK_PATH}/pico_sdk_version.cmake")
pico_sdk_init()

# Add blink executable
add_subdirectory(blink)

