"""
TDS sampling firmware.

Reads the analog TDS probe on ADC0 (GPIO26), runs a median filter, converts
to ppm, and streams the readings out over the USB REPL *and* UART0 so an
external logger can capture them.
"""

from machine import ADC, Pin, UART
import time

# --------------------
# User configuration
# --------------------

TDS_ADC_PIN = 26      # GPIO26 = ADC0 on Pico
VREF = 3.3            # Pico ADC reference voltage
ADC_MAX = 65535       # read_u16() returns 0..65535
SCOUNT = 30           # number of samples for median filter
TEMPERATURE_C = 25.0  # water temperature in °C; adjust as needed

# Scale factor: TDS ≈ 0.5 * EC (uS/cm)
# After calibration with a known solution, tweak this slightly if needed.
TDS_SCALING = 0.5

# UART configuration (outputs every reading here in addition to print())
UART_ID = 0
UART_BAUD = 115_200
UART_TX_PIN = 0  # GP0


# --------------------
# Setup hardware
# --------------------

adc = ADC(Pin(TDS_ADC_PIN))
uart = UART(UART_ID, baudrate=UART_BAUD, tx=UART_TX_PIN)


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
        # UART disabled or unplugged; ignore so sampling keeps running.
        pass


def main():
    buffer = [0] * SCOUNT
    idx = 0
    last_print = time.ticks_ms()

    _emit("Pico TDS reader started. Sampling...")

    while True:
        # Sample every ~40 ms
        buffer[idx] = read_adc_raw()
        idx = (idx + 1) % SCOUNT
        time.sleep_ms(40)

        # Every ~800 ms, compute filtered TDS value and send it out
        now = time.ticks_ms()
        if time.ticks_diff(now, last_print) >= 800:
            last_print = now

            median_raw = median_filter(buffer)
            voltage = voltage_from_adc(median_raw)
            tds_ppm = tds_from_voltage(voltage, TEMPERATURE_C)

            line = "raw={:5d}  V={:0.3f} V  TDS={:0.0f} ppm".format(
                median_raw,
                voltage,
                tds_ppm,
            )
            _emit(line)


if __name__ == "__main__":
    main()

