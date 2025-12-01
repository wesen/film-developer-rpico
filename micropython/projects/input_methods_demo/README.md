# Input Methods Demo

Minimal utility that keeps UART0 (GP0 = TX, GP1 = RX) alive at 115200 baud so you
can verify wiring with a USB‑serial adapter or scope. Every second it transmits a
heartbeat string and mirrors any received bytes back to the USB REPL with a hex +
ASCII breakdown. Press `Ctrl+C` to exit and return to the launcher.

Deployment instructions:

1. Copy the entire `micropython/` tree onto the Pico (or just this project plus `lib/` if preferred).
2. Reset the board; the top-level launcher defaults to this demo.
3. Hook GP0/GP1 to your serial adapter (cross TX/RX) and watch the console.


