## LCD Test Project

Quick OLED bring-up helper that only depends on `lib/display.py`.

- Copy `micropython/projects/lcd_test/main.py` to your Pico as `main.py`.
- Copy `micropython/lib/` alongside it.
- Reset the board: the screen should cycle through a few short messages and increment a counter every ~1.5 seconds. If nothing appears, double-check SPI pins (GP18–GP21) plus CS/DC wiring.

