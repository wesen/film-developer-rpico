"""
Simple SH1107 display test.

Cycles through a few lines of text and a counter so you can quickly verify the
OLED wiring without pulling in the full UI stack.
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

from lib.display import Display


MESSAGES = (
    ("LCD TEST", "All pixels on", "then off ->", "look for ghosts"),
    ("Line demo", "Row 2", "Row 3", "Row 4"),
    ("Tip:", "Check contrast", "adjust VCC", "if needed"),
)


def main():
    display = Display(spi_baudrate=1_000_000)
    idx = 0
    counter = 0
    print("lcd_test: starting display demo")

    while True:
        display.clear()
        block = MESSAGES[idx]
        for row, text in enumerate(block):
            display.text_at(row, 0, text[:16])
        display.text_at(5, 0, "Count: {:>5}".format(counter % 100000))
        display.show()
        counter += 1
        idx = (idx + 1) % len(MESSAGES)
        time.sleep(1.5)


if __name__ == "__main__":
    main()

