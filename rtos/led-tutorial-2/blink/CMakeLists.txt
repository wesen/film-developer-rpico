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


