"""
TDS + DS18B20 temperature-compensated logger.

Reads the analog TDS probe on ADC0, polls the DS18B20 temperature sensor used
by the UI MVP project, and uses the live water temperature to compensate the
TDS reading before streaming it over UART0 and the USB REPL.
"""

try:
    import os
    import sys
    if hasattr(os, "path") and "__file__" in globals():
        _ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
        if _ROOT not in sys.path:
            sys.path.insert(0, _ROOT)
except Exception:
    pass

from machine import UART
import time

from lib.temp import TempNonBlocking
from lib.tds import TDSProbe

# --------------------
# User configuration
# --------------------

TDS_ADC_PIN = 26        # GPIO26 = ADC0 on Pico
TEMP_PIN = 22           # DS18B20 data pin (must have a 4.7kΩ pull-up to 3V3)
VREF = 3.3              # Pico ADC reference voltage
ADC_MAX = 65535         # read_u16() returns 0..65535
SCOUNT = 30             # number of samples for median filter
SAMPLE_INTERVAL_MS = 40
REPORT_INTERVAL_MS = 800
FALLBACK_TEMP_C = 25.0  # used if DS18B20 is missing
TEMP_INTERVAL_MS = 1000 # DS18B20 polling interval

# Scale factor: TDS ≈ 0.5 * EC (uS/cm); tune after calibration.
TDS_SCALING = 0.5

# UART configuration
UART_ID = 0
UART_BAUD = 115_200
UART_TX_PIN = 0  # GP0


# --------------------
# Setup hardware
# --------------------

uart = UART(UART_ID, baudrate=UART_BAUD, tx=UART_TX_PIN)
temp_sensor = TempNonBlocking(pin=TEMP_PIN, interval_ms=TEMP_INTERVAL_MS)
probe = TDSProbe(
    adc_pin=TDS_ADC_PIN,
    buffer_size=SCOUNT,
    sample_interval_ms=SAMPLE_INTERVAL_MS,
    report_interval_ms=REPORT_INTERVAL_MS,
    vref=VREF,
    adc_max=ADC_MAX,
    scaling=TDS_SCALING,
    fallback_temp_c=FALLBACK_TEMP_C,
)


def _emit(line):
    """Mirror output to both UART and the REPL."""
    print(line)
    try:
        uart.write(line + "\r\n")
    except Exception:
        pass


def main():
    _emit("TDS+Temp probe started. Sampling...")

    while True:
        temp_sensor.poll()
        temp_c = temp_sensor.get_c()
        if probe.poll(temp_c):
            reading = probe.get_reading()
            if reading:
                suffix = "" if reading.get("temp_live") else " (fallback)"
                line = (
                    "raw={:5d}  V={:0.3f} V  T={:0.1f}°C{}  TDS={:0.0f} ppm"
                    .format(
                        reading["raw"],
                        reading["voltage"],
                        reading["temp_c"],
                        suffix,
                        reading["tds"],
                    )
                )
                _emit(line)
        time.sleep_ms(10)


if __name__ == "__main__":
    main()

