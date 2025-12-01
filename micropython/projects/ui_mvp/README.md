# UI MVP Project

Minimal on-device UI for film development timers with SH1107 OLED, three buttons, DS18B20 temperature monitoring, and live TDS readings on the main screen.

## Pinout Summary

| Peripheral        | Pico Pin | Notes                                   |
|-------------------|----------|-----------------------------------------|
| OLED SCK          | GP18     | SPI0 SCK                                |
| OLED MOSI (DIN)   | GP19     | SPI0 MOSI                               |
| OLED CS           | GP17     | Active-low                              |
| OLED DC           | GP20     | Data/command select                     |
| OLED RST          | GP21     | Hardware reset                           |
| OLED VCC          | 3V3      | Power (≤20 mA)                          |
| OLED GND          | GND      | Common ground                           |
| Buttons 1 / 2 / 3 | GP14/15/16 | Each button shorts pin to GND; pull-ups enabled |
| DS18B20 DATA      | GP22     | Requires 4.7 kΩ pull-up to 3V3          |
| DS18B20 VCC       | 3V3      | Power                                   |
| DS18B20 GND       | GND      | Common ground                           |
| Optional LEDs     | GP10/11/12 | Used by `main2` demo                   |
| TDS analog out    | GP26       | Connect probe signal (ADC0)            |
| TDS VCC           | 3V3        | Probe/excitation supply (per vendor)   |
| TDS GND           | GND        | Common ground                          |

## ASCII Pin Diagram

```
USB ────────────────────────────────────────────────────────────┐
                                                                │
GP18 (SCK)  ──> OLED SCK      GP21 ──> OLED RST                  │
GP19 (MOSI) ──> OLED DIN      GP20 ──> OLED DC                   │
GP17        ──> OLED CS       GP22 ──> DS18B20 DATA + 4.7k→3V3   │
GP14        ──> BTN1 → GND    GP15 ──> BTN2 → GND                │
GP16        ──> BTN3 → GND    3V3  ──> OLED VCC / DS18B20 VCC    │
GP26        ──> TDS analog out                                   │
3V3         ──> TDS VCC / OLED VCC / DS18B20 VCC                 │
GND         ──> All returns                                      │
Optional: GP10/11/12 → LEDs (through resistors)                  │
                                                                │
Bottom edge = USB connector facing up                           │
```

## Deployment

1. Copy `micropython/projects/ui_mvp/main.py` to the Pico as `main.py`.
2. Copy the shared `micropython/lib/` directory alongside it.
3. Reset or soft-reset (`Ctrl+D`) to start the UI loop.

For host testing, run `python3 -m micropython.projects.ui_mvp.main` (requires `machine` stubs or mocks).

## Manual CS Pin Probe

If you need to observe the OLED chip-select (GP17) without the SPI driver fighting you, call
`main_cs_probe()` from `micropython/projects/ui_mvp/main.py`. It parks SCK/MOSI/DC low, keeps RST high,
and repeatedly drives CS low/high for long, configurable dwell times so you can watch the line with a DMM or scope.

Example REPL session (after copying the project to the Pico):

```
>>> import main as app  # or projects.ui_mvp.main when running on host
>>> app.main_cs_probe(low_ms=3000, high_ms=1000)
```

Press `Ctrl+C` to stop; the helper will release CS high before returning.

