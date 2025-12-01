"""
UART input diagnostics for the film developer projects.

Keeps UART0 alive, sends periodic heartbeat strings, and prints any received
bytes to the USB REPL so wiring can be validated quickly.
"""

try:
    import utime as time  # type: ignore[import-not-found]
except ImportError:  # pragma: no cover - host fallback
    import time as _time

    if not hasattr(_time, "sleep_ms"):
        def _sleep_ms(ms: int) -> None:
            _time.sleep(ms / 1000.0)
        _time.sleep_ms = _sleep_ms  # type: ignore[attr-defined]

    def _ticks_ms() -> int:
        return int(_time.time() * 1000)

    def _ticks_diff(current: int, start: int) -> int:
        return current - start

    _time.ticks_ms = _ticks_ms  # type: ignore[attr-defined]
    _time.ticks_diff = _ticks_diff  # type: ignore[attr-defined]

    time = _time  # type: ignore[assignment]

try:
    from machine import UART  # type: ignore[import-not-found]
except Exception:  # pragma: no cover - host fallback
    UART = None  # type: ignore[assignment]


def _init_uart(baudrate: int):
    if UART is None:
        print("input_methods_demo: machine.UART unavailable on this port")
        return None
    try:
        return UART(0, baudrate=baudrate)
    except Exception as exc:
        print("input_methods_demo: failed to init UART0:", exc)
        return None


def _format_bytes(data: bytes) -> tuple[str, str]:
    hex_part = " ".join("{:02X}".format(b) for b in data)
    ascii_part = "".join(chr(b) if 32 <= b <= 126 else "." for b in data)
    return hex_part, ascii_part


def main(baudrate: int = 115200, heartbeat_ms: int = 1000) -> None:
    """
    Run the UART diagnostics loop.

    Hook GP0 (TX) and GP1 (RX) to a USB-serial adapter at 115200 8N1.
    """
    uart = _init_uart(baudrate)
    if uart is None:
        print("input_methods_demo: aborting — UART not available.")
        return

    print("input_methods_demo: UART0 ready at {} baud (GP0=TX, GP1=RX)".format(baudrate))
    print("input_methods_demo: send data from your serial adapter to see it echoed here.")
    print("input_methods_demo: heartbeat frames are sent every {} ms.".format(heartbeat_ms))
    print("Press Ctrl+C to stop.\n")

    last_tx = time.ticks_ms()
    heartbeat = 0
    while True:
        try:
            if uart.any():
                chunk = uart.read()
                if chunk:
                    hex_part, ascii_part = _format_bytes(chunk)
                    print("RX [{} bytes]: {}".format(len(chunk), hex_part))
                    print("    ASCII    : {}".format(ascii_part))
            now = time.ticks_ms()
            if time.ticks_diff(now, last_tx) >= heartbeat_ms:
                payload = "uart-demo heartbeat {}\r\n".format(heartbeat)
                uart.write(payload)
                print("TX heartbeat {} ({})".format(heartbeat, payload.strip()))
                last_tx = now
                heartbeat = (heartbeat + 1) % 100000
            time.sleep_ms(10)
        except KeyboardInterrupt:
            print("\ninput_methods_demo: stopping on user request.")
            break
        except Exception as exc:
            print("input_methods_demo: UART error:", exc)
            time.sleep_ms(200)


if __name__ == "__main__":  # pragma: no cover - direct invocation
    main()


