# Tasks

## TODO

- [ ] Add tasks here

- [ ] Install toolchain: cmake, ninja-build, gcc-arm-none-eabi, gdb-multiarch, picotool, git
- [ ] Clone pico-sdk and initialize submodules; export PICO_SDK_PATH
- [ ] Clone FreeRTOS-Kernel alongside project; select GCC ARM_CM0 port
- [ ] Create minimal CMakeLists linking pico_stdlib and freertos_kernel (add heap_4.c)
- [ ] Implement main.c task: toggle LED and printf via USB CDC; use vTaskDelay
- [ ] Configure and build UF2 with CMake/Ninja
- [ ] Flash UF2 (drag-and-drop or picotool) and verify LED + serial output
- [ ] Record results and issues in changelog; link playbook and reference
