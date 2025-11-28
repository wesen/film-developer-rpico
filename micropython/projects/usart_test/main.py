"""
UART test utility.

Continuously spits out a status line on UART0 (GP0 TX, GP1 RX) and echoes any
incoming characters back to the sender so you can validate wiring and baud.
"""

from machine import UART
import time

UART_ID = 0
UART_BAUD = 115_200
UART_TX_PIN = 0
UART_RX_PIN = 1

uart = UART(UART_ID, baudrate=UART_BAUD, tx=UART_TX_PIN, rx=UART_RX_PIN)


def main():
    n = 0
    print("usart_test: TX on GP0, RX on GP1 @ {} baud".format(UART_BAUD))
    print("usart_test: type into the serial console connected to UART0 to see echoes")

    while True:
        msg = "UART heartbeat {}".format(n)
        uart.write(msg + "\r\n")
        print("TX:", msg)

        if uart.any():
            data = uart.read()
            if data:
                uart.write(b"ECHO: " + data + b"\r\n")
                try:
                    print("RX:", data.decode())
                except Exception:
                    print("RX (raw bytes):", data)
        n += 1
        time.sleep(1)


if __name__ == "__main__":
    main()

