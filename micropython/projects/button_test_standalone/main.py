"""
Fully self-contained button test.

Does not import anything from `lib/` so you can verify whether path/import
issues are interfering with button handling. It simply prints a line whenever
BTN1/BTN2/BTN3 transition low (active-low wiring with the built-in pull-ups).
"""

from machine import Pin
import time

BTN_PINS = (14, 15, 16)


def main():
    buttons = [Pin(p, Pin.IN, Pin.PULL_UP) for p in BTN_PINS]
    last = [1, 1, 1]
    print("button_test_standalone: monitoring BTN1/BTN2/BTN3 on GP14/15/16")

    while True:
        now = time.ticks_ms()
        for idx, btn in enumerate(buttons):
            value = btn.value()
            if value != last[idx]:
                last[idx] = value
                if value == 0:
                    print("[{:>8} ms] BTN{} pressed (GPIO {})".format(now, idx + 1, BTN_PINS[idx]))
                else:
                    print("[{:>8} ms] BTN{} released (GPIO {})".format(now, idx + 1, BTN_PINS[idx]))
        time.sleep_ms(10)


if __name__ == "__main__":
    main()

