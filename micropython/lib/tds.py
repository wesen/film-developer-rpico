"""
TDS probe helpers shared across projects.

Provides a non-blocking sampler that keeps a rolling buffer of ADC readings,
applies a median filter, converts to voltage, performs temperature
compensation, and exposes the latest ppm value on demand.
"""

import time
from machine import ADC, Pin


def _median(values):
    """Return the median value from a list of integers."""
    if not values:
        return 0
    s = sorted(values)
    n = len(s)
    mid = n // 2
    if n % 2 == 1:
        return s[mid]
    return (s[mid - 1] + s[mid]) // 2


def voltage_from_adc(adc_raw, vref=3.3, adc_max=65535):
    """Convert an ADC reading (0..adc_max) into volts."""
    return (adc_raw * vref) / adc_max


def tds_from_voltage(voltage, temperature_c, scaling=0.5):
    """
    Convert sensor voltage to TDS ppm using the DFRobot polynomial
    and temperature compensation to 25 °C.
    """
    if temperature_c is None:
        temperature_c = 25.0
    compensation_coefficient = 1.0 + 0.02 * (temperature_c - 25.0)
    compensated_voltage = voltage / compensation_coefficient
    ec = (
        133.42 * compensated_voltage**3
        - 255.86 * compensated_voltage**2
        + 857.39 * compensated_voltage
    )
    return ec * scaling


class TDSProbe:
    """
    Periodic sampler for the analog TDS probe.

    Call poll() frequently; every report_interval_ms it updates the cached
    reading which you can fetch via get_reading().
    """

    def __init__(
        self,
        adc_pin=26,
        *,
        buffer_size=30,
        sample_interval_ms=40,
        report_interval_ms=800,
        vref=3.3,
        adc_max=65535,
        scaling=0.5,
        fallback_temp_c=25.0,
    ):
        self.adc = ADC(Pin(adc_pin))
        self.buffer = [0] * buffer_size
        self._buffer_size = buffer_size
        self._sample_interval_ms = sample_interval_ms
        self._report_interval_ms = report_interval_ms
        self._vref = vref
        self._adc_max = adc_max
        self._scaling = scaling
        self._fallback_temp_c = fallback_temp_c
        self._idx = 0
        self._count = 0
        self._last_sample_ms = 0
        self._last_report_ms = 0
        self._last_reading = None

    def poll(self, temperature_c=None):
        """
        Collect samples and update the reading if the report interval elapsed.
        Returns True if a new reading is available.
        """
        now = time.ticks_ms()
        if time.ticks_diff(now, self._last_sample_ms) >= self._sample_interval_ms:
            self.buffer[self._idx] = self.adc.read_u16()
            self._idx = (self._idx + 1) % self._buffer_size
            if self._count < self._buffer_size:
                self._count += 1
            self._last_sample_ms = now

        if self._count == 0:
            return False

        if time.ticks_diff(now, self._last_report_ms) < self._report_interval_ms:
            return False

        window = self.buffer[: self._count] if self._count < self._buffer_size else self.buffer[:]
        median_raw = _median(window)
        voltage = voltage_from_adc(median_raw, self._vref, self._adc_max)
        temp_c = temperature_c if temperature_c is not None else self._fallback_temp_c
        tds_ppm = tds_from_voltage(voltage, temp_c, self._scaling)
        self._last_reading = {
            "raw": median_raw,
            "voltage": voltage,
            "tds": tds_ppm,
            "temp_c": temp_c,
            "temp_live": temperature_c is not None,
            "timestamp_ms": now,
            "samples": self._count,
        }
        self._last_report_ms = now
        return True

    def get_reading(self):
        """Return the most recent reading dict or None if nothing yet."""
        return self._last_reading

    def reset(self):
        """Clear buffered samples and last reading."""
        self._idx = 0
        self._count = 0
        self._last_reading = None
        self._last_report_ms = 0

