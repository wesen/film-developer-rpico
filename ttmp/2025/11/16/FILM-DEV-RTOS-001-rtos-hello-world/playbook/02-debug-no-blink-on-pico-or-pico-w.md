---
Title: Debug Playbook — No Blink on Pico / Pico W
Ticket: FILM-DEV-RTOS-001
Status: active
Topics:
    - rtos
    - embedded
    - pico
DocType: playbook
Intent: long-term
Owners:
    - manuel
RelatedFiles: []
ExternalSources: []
Summary: Step-by-step triage when LED doesn’t blink after flashing the UF2 on Raspberry Pi Pico / Pico W, using scope and USB-serial adapter.
---


# Debug Playbook — No Blink on Pico / Pico W

Use this when the onboard LED does not blink after flashing the UF2.

## 0) Quick checks

- Power: Use a known-good USB cable and port (avoid unpowered hubs).
- Board: Confirm whether you have Pico or Pico W. The LED path differs.
- Firmware build: Ensure you flashed the intended UF2 artifact.
  - For Pico W builds, confirm the UF2 was built with `-DPICO_BOARD=pico_w`.

## 1) Rebuild correctly (Pico vs Pico W)

From repo root:

```bash
# Pico (regular)
cmake -S rtos/led-tutorial -B rtos/led-tutorial/build -G Ninja
cmake --build rtos/led-tutorial/build

# Pico W (CYW43 LED path)
cmake -S rtos/led-tutorial -B rtos/led-tutorial/build -G Ninja -DPICO_BOARD=pico_w
cmake --build rtos/led-tutorial/build
```

Flash via BOOTSEL (drag-and-drop the UF2).

## 2) If still no LED: probe with scope and force a GPIO heartbeat

Goal: verify whether code is running and the scheduler is ticking.

- Add a temporary heartbeat on a spare GPIO (e.g., `GP2`) toggled every 100 ms in the FreeRTOS task.
- Wire scope probe to GP2 and GND:
  - Expect a 10 Hz square wave if the task is executing.
- If GP2 toggles but LED doesn’t, the LED control path is the issue.
  - Pico: check `PICO_DEFAULT_LED_PIN` is 25 and the pin is initialized as output.
  - Pico W: CYW43 LED must be controlled via `cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, ...)` and `cyw43_arch_init()` must succeed.

## 3) Enable UART logging with a USB-serial adapter

UART is enabled in this build (USB CDC disabled). Default pins:
- TX: GP0, RX: GP1, GND: GND (3.3V TTL only)

Steps:
1. Connect USB-serial adapter: Pico W GP0 (TX) → adapter RX, and Pico GND → adapter GND.
2. Open a serial monitor:
   ```bash
   screen /dev/ttyUSB0 115200
   # or
   minicom -D /dev/ttyUSB0 -b 115200
   ```
3. Add debug prints before and after `cyw43_arch_init()` and inside the task:
   - Print return code of `cyw43_arch_init()` (0 means success).
   - Print a counter in the loop to confirm scheduling.

Expected:
- “init ok” style message, then periodic “tick N…” logs.

If no logs:
- Firmware may not be starting (bad flash or boot), or UART pins differ from wiring.

## 4) Confirm FreeRTOS is running

- If heartbeat on GP2 is flat-lined, increase stack sizes:
  - In `FreeRTOSConfig.h`:
    - `configMINIMAL_STACK_SIZE` → 256
  - In `xTaskCreate(...)` for the blink task:
    - stack words → 1024
- Keep `configCHECK_FOR_STACK_OVERFLOW=2` enabled; observe if the hook trips (add a UART print in the hook).

## 5) Pico W specifics (CYW43 LED)

- On Pico W the onboard LED is controlled by the CYW43 chip, not GPIO 25.
- Ensure:
  - Linked against an appropriate `pico_cyw43_arch_*` variant. For simple LED, `pico_cyw43_arch_none` is OK.
  - Call `cyw43_arch_init()` once before using the LED.
  - Use `cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, value)` to toggle.
- If `cyw43_arch_init()` fails (non-zero), LED won’t work:
  - Log the return code over UART.

## 6) Known host USB issues

- If you previously saw USB device descriptor error logs on the host, keep USB CDC disabled while debugging to isolate issues.
- Use UART for logs; re-enable USB CDC only after LED/RTOS are stable.

## 7) Validate board is alive with a known SDK example (optional)

- Build and flash the Raspberry Pi Pico SDK’s `blink` example for your board (Pico or Pico W).
- If the known example also fails to blink, suspect hardware, power, or flashing path.

## 8) Checklist (order of operations)

- [ ] Build with the correct `PICO_BOARD` (pico or pico_w)
- [ ] Add UART prints; verify logs over USB-serial (GP0 TX, GND)
- [ ] Add heartbeat on GP2; verify 10 Hz square wave with scope
- [ ] For Pico W, ensure `cyw43_arch_init()` succeeds and use `cyw43_arch_gpio_put`
- [ ] Increase stacks if task not running; keep overflow hook enabled
- [ ] Only re-enable USB CDC after LED confirmed working

## 9) If still failing

- Capture:
  - UART logs (boot to first seconds)
  - Scope screenshot on GP2 heartbeat
  - Any host `dmesg` lines when flashing or running
- With these, iterate on:
  - Board config
  - LED path (Pico vs Pico W)
  - Stack sizing
  - Scheduler timing (`vTaskDelay` cadence)


