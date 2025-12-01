# TDS + Temperature Compensation Project

Combines the analog TDS probe with the DS18B20 temperature sensor used in `ui_mvp`. Live temperature readings drive the compensation term in the TDS calculation, keeping ppm data accurate as water warms or cools.

## Pinout Summary

| Signal / Peripheral   | Pico Pin | Notes                                                        |
|-----------------------|----------|--------------------------------------------------------------|
| TDS analog output     | GP26     | Connect to ADC0; use vendor breakout with proper scaling     |
| TDS VCC               | 3V3      | Supply voltage (confirm your probe’s requirement)            |
| TDS GND               | GND      | Common ground with Pico                                      |
| DS18B20 DATA          | GP22     | Requires 4.7 kΩ pull-up to 3V3 (shared with UI MVP hardware) |
| DS18B20 VCC           | 3V3      | Sensor power                                                 |
| DS18B20 GND           | GND      | Common ground                                                |
| UART0 TX              | GP0      | 115200 baud output of combined readings                      |
| UART0 RX              | GP1      | Unused (tie to logger only if needed)                        |
| USB                   | —        | Powers the Pico and provides REPL mirroring                  |

## ASCII Pin Diagram

```
USB ────────────────────────────────────────────────────────────┐
                                                                │
GP0  ──> UART0 TX (log output)                                  │
GP1  ──> UART0 RX (unused)                                      │
GP22 ──> DS18B20 DATA + 4.7kΩ pull-up to 3V3                    │
GP26 ──> TDS sensor analog out                                  │
3V3  ──> DS18B20 VCC / TDS VCC                                  │
GND  ──> DS18B20 GND / TDS GND / Logger GND                     │
                                                                │
Keep USB connector at top when mapping pins.                    │
```

## Deployment

1. Copy `micropython/projects/tds_temp_probe/main.py` to the Pico as `main.py`.
2. Copy the shared `micropython/lib/` directory so the DS18B20 helper is available.
3. Open the USB REPL or attach a USB‑UART adapter to `GP0` (115200 baud) to capture the `raw/V/temp/TDS` lines.
4. Adjust `TDS_SCALING`, `TEMP_PIN`, or UART settings inside `main.py` for your hardware layout.

