## Button Test (self-contained)

Minimal script that only uses `machine.Pin` and `time`, so you can isolate import/path issues. It prints a timestamp on every press/release of BTN1/BTN2/BTN3 (GP14/15/16).

Steps:

1. Copy `micropython/projects/button_test_standalone/main.py` to the board as `main.py`. No other files are required.
2. Open the REPL and press each button; you should see both press and release lines.

