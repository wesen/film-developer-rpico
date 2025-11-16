# Tasks

## TODO

- [ ] Add tasks here

- [x] Install toolchain: cmake, ninja-build, gcc-arm-none-eabi, gdb-multiarch, picotool, git
- [x] Clone pico-sdk and initialize submodules; export PICO_SDK_PATH
- [x] Clone FreeRTOS-Kernel alongside project; select GCC ARM_CM0 port
- [x] Create minimal CMakeLists linking pico_stdlib and freertos_kernel (add heap_4.c)
- [x] Implement main.c task: toggle LED and printf via USB CDC; use vTaskDelay
- [x] Configure and build UF2 with CMake/Ninja
- [ ] Flash UF2 (drag-and-drop or picotool) and verify LED + serial output
- [ ] Record results and issues in changelog; link playbook and reference
- [ ] Add GP2 heartbeat toggle in task; verify 10 Hz on scope
- [ ] Wire UART (GP0 TX) to USB-serial; log cyw43 init and loop
- [ ] If no scheduling, raise hello_task stack to 1024 and retest
- [ ] Re-enable USB CDC after LED verified; confirm enumeration
- [ ] Build and flash SDK blink example for pico_w to validate hardware
- [ ] Consider pico_cyw43_arch_threadsafe_background if LED still fails
