"""
Button smoke test using the shared lib.input helper.

Prints a line every time BTN1/BTN2/BTN3 are pressed so you can confirm wiring
and debounce settings.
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

from lib.input import Input


def main():
    btn = Input(debounce_ms=30, debug=True)
    print("button_test: waiting for presses on GP14/15/16 (BTN1/2/3)")

    while True:
        events = btn.read()
        if events:
            for evt in events:
                print("button_test: BTN{} pressed".format(evt))
        time.sleep_ms(20)


if __name__ == "__main__":
    main()

