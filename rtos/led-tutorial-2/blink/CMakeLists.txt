add_executable(freertos_blink_2
    main.c
)

target_link_libraries(freertos_blink_2
    pico_stdlib
    freertos_kernel
)

# No stdio – we just want an LED blink with nothing else in the way.
pico_enable_stdio_usb(freertos_blink_2 0)
pico_enable_stdio_uart(freertos_blink_2 0)

pico_add_extra_outputs(freertos_blink_2)

# Build-time toggles for diagnostics/bisection
# - DBLINK_STACK_WORDS: Task stack in words (default 512)
# - DUSE_PORT_ENABLE_AFTER_CREATE: 1=call portENABLE_INTERRUPTS after xTaskCreate (default 1)
# - DUSE_BUSY_WAIT: 1=use busy_wait_ms for diagnostic loops (default 1)
set(BLINK_STACK_WORDS 512 CACHE STRING "Task stack size (words)")
option(USE_PORT_ENABLE_AFTER_CREATE "Enable interrupts after xTaskCreate" ON)
option(USE_BUSY_WAIT "Use busy_wait_ms for diagnostic loops" ON)

target_compile_definitions(freertos_blink_2 PRIVATE
    BLINK_STACK_WORDS=${BLINK_STACK_WORDS}
)
if (USE_PORT_ENABLE_AFTER_CREATE)
    target_compile_definitions(freertos_blink_2 PRIVATE USE_PORT_ENABLE_AFTER_CREATE=1)
else()
    target_compile_definitions(freertos_blink_2 PRIVATE USE_PORT_ENABLE_AFTER_CREATE=0)
endif()
if (USE_BUSY_WAIT)
    target_compile_definitions(freertos_blink_2 PRIVATE USE_BUSY_WAIT=1)
else()
    target_compile_definitions(freertos_blink_2 PRIVATE USE_BUSY_WAIT=0)
endif()


