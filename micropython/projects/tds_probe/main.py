"""
TDS sampling firmware.

Reads the analog TDS probe on ADC0 (GPIO26), converts to ppm, and streams the
readings out over the USB REPL *and* UART0 so an external logger can capture
them. Core math and filtering live in lib/tds.py so other projects can reuse it.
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

import time
from machine import UART

from lib.tds import TDSProbe

# --------------------
# User configuration
# --------------------

TDS_ADC_PIN = 26      # GPIO26 = ADC0 on Pico
VREF = 3.3            # Pico ADC reference voltage
ADC_MAX = 65535       # read_u16() returns 0..65535
SCOUNT = 30           # number of samples for median filter
SAMPLE_INTERVAL_MS = 40
REPORT_INTERVAL_MS = 800
TEMPERATURE_C = 25.0  # water temperature in °C; adjust as needed

# Scale factor: TDS ≈ 0.5 * EC (uS/cm)
# After calibration with a known solution, tweak this slightly if needed.
TDS_SCALING = 0.5

# UART configuration (outputs every reading here in addition to print())
UART_ID = 0
UART_BAUD = 115_200
UART_TX_PIN = 0  # GP0


uart = UART(UART_ID, baudrate=UART_BAUD, tx=UART_TX_PIN)
probe = TDSProbe(
    adc_pin=TDS_ADC_PIN,
    buffer_size=SCOUNT,
    sample_interval_ms=SAMPLE_INTERVAL_MS,
    report_interval_ms=REPORT_INTERVAL_MS,
    vref=VREF,
    adc_max=ADC_MAX,
    scaling=TDS_SCALING,
    fallback_temp_c=TEMPERATURE_C,
)


def _emit(line):
    """Mirror output to both UART and the REPL."""
    print(line)
    try:
        uart.write(line + "\r\n")
    except Exception:
        # UART disabled or unplugged; ignore so sampling keeps running.
        pass


def main():
    _emit("Pico TDS reader started. Sampling...")
    while True:
        if probe.poll(TEMPERATURE_C):
            reading = probe.get_reading()
            if reading:
                line = "raw={:5d}  V={:0.3f} V  TDS={:0.0f} ppm".format(
                    reading["raw"],
                    reading["voltage"],
                    reading["tds"],
                )
                _emit(line)
        time.sleep_ms(10)


if __name__ == "__main__":
    main()

