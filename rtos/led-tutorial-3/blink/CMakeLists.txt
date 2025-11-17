add_executable(freertos_blink_3
    main.c
)

target_include_directories(freertos_blink_3 PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}
)

# Link FreeRTOS with heap_4 allocator
# This uses the official RP2040 port automatically via FreeRTOS_Kernel_import.cmake
target_link_libraries(freertos_blink_3 PRIVATE
    pico_stdlib
    FreeRTOS-Kernel-Heap4
)

# Set board to pico_w
pico_set_program_name(freertos_blink_3 "FreeRTOS Blink Tutorial 3")
pico_set_program_version(freertos_blink_3 "1.0")

# Enable USB output, disable UART output (optional, for debugging)
# pico_enable_stdio_usb(freertos_blink_3 1)
# pico_enable_stdio_uart(freertos_blink_3 0)

# Create map/bin/hex/uf2 files
pico_add_extra_outputs(freertos_blink_3)

