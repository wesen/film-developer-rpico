---
Title: External LED Wiring for Pico W (LED Tutorial)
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
Summary: Wire an external LED to Raspberry Pi Pico W for the FreeRTOS LED tutorial (GPIO-based blinking), including pin locations and configuration.
---


# External LED Wiring for Pico W

Pico W’s onboard LED is on the CYW43 wireless chip, not on a GPIO. For simple GPIO-based blinking and scope tests, wire an external LED.

## Materials

- 1× LED (any color)
- 1× 220–330 Ω resistor
- Jumper wires
- Breadboard (optional)

## Wiring (default GP2)

- LED anode (long leg) → resistor → Pico W `GP2`
- LED cathode (short leg, flat side) → Pico W `GND`

Physical pins (USB port up):

```
Left column (top→bottom):  1, 2, 3, 4, ... 20
Right column (top→bottom): 40, 39, 38, 37, ... 21

Examples:
Left  1  GP0 (UART0 TX)
Left  2  GP1 (UART0 RX)
Left  3  GND
Left  4  GP2  <-- connect resistor here
...
Right 40 VBUS
Right 39 VSYS
Right 38 GND
```

Minimal schematic:

```
      3.3V domain

GP2 o----/\/\/\/----|>|----o GND
        220-330Ω     LED
```

## Firmware settings

The LED tutorial defaults to Pico W and uses USB stdio. It supports two LED paths:

- CYW43 LED (onboard) — define at build time:
  - `-DLED_TUTORIAL_USE_CYW43=ON`
- External GPIO LED (default) — uses `LED_TUTORIAL_EXT_LED_PIN` (default 2)
  - Override pin if needed:
    ```bash
    cmake -S rtos/led-tutorial -B rtos/led-tutorial/build -G Ninja \
      -DLED_TUTORIAL_EXT_LED_PIN=2
    ```

## Build & flash (Pico W)

```bash
cmake -S rtos/led-tutorial -B rtos/led-tutorial/build -G Ninja
cmake --build rtos/led-tutorial/build
# Flash the UF2 via BOOTSEL drag-and-drop
```

## Verify with scope (optional)

- Add a 10 Hz heartbeat on the same pin in the task and probe `GP2` vs `GND`.
- Expect a clean square wave if the scheduler is running.


