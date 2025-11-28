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

from machine import ADC, Pin, UART
import time

from lib.temp import TempNonBlocking

# --------------------
# User configuration
# --------------------

TDS_ADC_PIN = 26        # GPIO26 = ADC0 on Pico
TEMP_PIN = 22           # DS18B20 data pin (must have a 4.7kΩ pull-up to 3V3)
VREF = 3.3              # Pico ADC reference voltage
ADC_MAX = 65535         # read_u16() returns 0..65535
SCOUNT = 30             # number of samples for median filter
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

adc = ADC(Pin(TDS_ADC_PIN))
uart = UART(UART_ID, baudrate=UART_BAUD, tx=UART_TX_PIN)
temp_sensor = TempNonBlocking(pin=TEMP_PIN, interval_ms=TEMP_INTERVAL_MS)


# --------------------
# Helpers
# --------------------

def read_adc_raw():
    """Read a single ADC sample (0..ADC_MAX)."""
    return adc.read_u16()


def median_filter(samples):
    """Return median of a list of integers."""
    s = sorted(samples)
    n = len(s)
    mid = n // 2
    if n % 2 == 1:
        return s[mid]
    return (s[mid - 1] + s[mid]) // 2


def voltage_from_adc(adc_raw):
    """Convert ADC raw reading to voltage."""
    return adc_raw * VREF / ADC_MAX


def tds_from_voltage(voltage, temperature_c, scaling=TDS_SCALING):
    """
    Convert sensor voltage to TDS (ppm).
    Uses a polynomial V->EC plus temperature compensation to 25°C.
    """
    # Temperature compensation to 25°C
    compensation_coefficient = 1.0 + 0.02 * (temperature_c - 25.0)
    compensated_voltage = voltage / compensation_coefficient

    # Polynomial: voltage -> EC (uS/cm), derived from DFRobot reference
    ec = (
        133.42 * compensated_voltage**3
        - 255.86 * compensated_voltage**2
        + 857.39 * compensated_voltage
    )

    # TDS in ppm
    return ec * scaling


def _emit(line):
    """Mirror output to both UART and the REPL."""
    print(line)
    try:
        uart.write(line + "\r\n")
    except Exception:
        pass


def _current_temperature():
    """
    Return tuple (temp_c, is_live).
    is_live is False if we are falling back to the default constant.
    """
    c = temp_sensor.get_c()
    if c is None:
        return FALLBACK_TEMP_C, False
    return c, True


def main():
    buffer = [0] * SCOUNT
    idx = 0
    last_emit = time.ticks_ms()

    _emit("TDS+Temp probe started. Sampling...")

    while True:
        temp_sensor.poll()

        # Sample every ~40 ms
        buffer[idx] = read_adc_raw()
        idx = (idx + 1) % SCOUNT
        time.sleep_ms(40)

        # Every ~800 ms, compute filtered TDS value and send it out
        now = time.ticks_ms()
        if time.ticks_diff(now, last_emit) >= 800:
            last_emit = now

            median_raw = median_filter(buffer)
            voltage = voltage_from_adc(median_raw)
            temp_c, temp_live = _current_temperature()
            tds_ppm = tds_from_voltage(voltage, temp_c)

            line = (
                "raw={:5d}  V={:0.3f} V  T={:0.1f}°C{}  TDS={:0.0f} ppm"
                .format(
                    median_raw,
                    voltage,
                    temp_c,
                    "" if temp_live else " (fallback)",
                    tds_ppm,
                )
            )
            _emit(line)


if __name__ == "__main__":
    main()

