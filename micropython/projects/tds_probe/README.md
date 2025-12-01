# TDS Probe Project

Reads an analog TDS sensor on ADC0, filters/compensates the data, and streams results over UART0 plus the USB REPL so you can log water quality while calibrating chemistry mixes.

## Pinout Summary

| Signal / Peripheral | Pico Pin | Notes                                                 |
|---------------------|----------|-------------------------------------------------------|
| TDS analog output   | GP26     | Connect probe signal to ADC0 through vendor board     |
| TDS VCC             | 3V3      | Power (check your probe’s supply requirements)        |
| TDS GND             | GND      | Common ground with Pico                               |
| UART0 TX            | GP0      | 115200 baud, 3.3 V TTL level to external logger       |
| UART0 RX            | GP1      | Not used (tie to logger only if needed)               |
| USB                 | —        | Provides power and REPL mirroring                     |

## ASCII Pin Diagram

```
USB ────────────────────────────────────────────────────────────┐
                                                                │
GP0  ──> UART0 TX (log output)                                  │
GP1  ──> UART0 RX (unused)                                      │
GP26 ──> TDS sensor analog out                                  │
3V3  ──> TDS VCC                                                │
GND  ──> TDS GND / Logger GND                                   │
                                                                │
Keep USB connector at top when mapping pins.                    │
```

## Deployment

1. Copy `micropython/projects/tds_probe/main.py` to the Pico as `main.py`.
2. The shared `micropython/lib/` folder is not required for this project, but copying it is harmless.
3. Open the USB REPL or attach a USB‑UART adapter to `GP0` (115200 baud) to capture `raw/V/TDS` readings.
4. Adjust `TEMPERATURE_C`, `TDS_SCALING`, and UART pin settings in `main.py` as needed for your hardware.

