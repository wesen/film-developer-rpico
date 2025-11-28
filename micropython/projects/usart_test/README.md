## UART Test Project

Verifies UART0 wiring by blasting a heartbeat once per second and echoing anything it receives on GP1 back to the sender.

1. Copy `micropython/projects/usart_test/main.py` to the Pico as `main.py`. No other files required.
2. Connect a USB‑UART dongle (or another microcontroller) to GP0 (TX from Pico) and GP1 (RX), plus a shared GND. Configure it for 115200 baud, 8N1.
3. You should see `UART heartbeat N` once per second. Type characters into the remote console; the Pico will echo them back prefixed with `ECHO:`.

