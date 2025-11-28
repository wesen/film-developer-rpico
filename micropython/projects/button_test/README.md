## Button Test (with lib.input)

Confirms BTN1/BTN2/BTN3 wiring using the shared `lib/input.py` debounce helper.

1. Copy `micropython/projects/button_test/main.py` to the board as `main.py`.
2. Copy `micropython/lib/` alongside it.
3. Open the REPL: every time you press a button you should see `button_test: BTN# pressed`, and the helper prints additional debug lines whenever it detects bounce.

