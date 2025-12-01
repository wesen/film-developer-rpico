"""
Top-level entry point for the MicroPython bundle.

Initializes UART0 (115200 baud) and presents a simple menu so you can choose which
project firmware to run without reflashing. Type the menu number or slug, or press
Enter to accept the default selection.
"""

try:
    import os
    import sys

    if "__file__" in globals():
        _ROOT = os.path.abspath(os.path.dirname(__file__))
        if _ROOT not in sys.path:
            sys.path.insert(0, _ROOT)
        _REPO = os.path.abspath(os.path.join(_ROOT, ".."))
        if _REPO not in sys.path:
            sys.path.insert(0, _REPO)
except Exception:
    pass

try:
    import utime as time  # type: ignore[import-not-found]
except ImportError:  # pragma: no cover - host fallback
    import time as _time

    if not hasattr(_time, "sleep_ms"):
        def _sleep_ms(ms: int) -> None:
            _time.sleep(ms / 1000.0)
        _time.sleep_ms = _sleep_ms  # type: ignore[attr-defined]
    time = _time  # type: ignore[assignment]

try:
    from machine import UART  # type: ignore[import-not-found]
except Exception:  # pragma: no cover - host fallback
    UART = None  # type: ignore[assignment]


from projects.button_test.main import main as run_button_test  # type: ignore[import]
from projects.button_test_standalone.main import main as run_button_test_standalone  # type: ignore[import]
from projects.input_methods_demo.main import main as run_input_methods_demo  # type: ignore[import]
from projects.lcd_test.main import main as run_lcd_test  # type: ignore[import]
from projects.tds_probe.main import main as run_tds_probe  # type: ignore[import]
from projects.tds_temp_probe.main import main as run_tds_temp_probe  # type: ignore[import]
from projects.ui_mvp.main import main as run_ui_mvp  # type: ignore[import]
from projects.usart_test.main import main as run_usart_test  # type: ignore[import]


PROJECTS = (
    {"slug": "inputs", "label": "Input methods demo (input_methods_demo)", "runner": run_input_methods_demo},
    {"slug": "lcd", "label": "LCD diagnostics (lcd_test)", "runner": run_lcd_test},
    {"slug": "ui", "label": "UI MVP full stack (ui_mvp)", "runner": run_ui_mvp},
    {"slug": "bt", "label": "3-button test harness (button_test)", "runner": run_button_test},
    {"slug": "bts", "label": "Standalone button test (button_test_standalone)", "runner": run_button_test_standalone},
    {"slug": "tds", "label": "TDS probe demo (tds_probe)", "runner": run_tds_probe},
    {"slug": "tdst", "label": "TDS + temp combined demo (tds_temp_probe)", "runner": run_tds_temp_probe},
    {"slug": "uart", "label": "USART test utility (usart_test)", "runner": run_usart_test},
)

# Set to the index used when the menu is shown.
DEFAULT_INDEX = 0
# When set to a project slug (e.g., "ui"), skip the menu and launch immediately.
AUTOBOOT_PROJECT_SLUG = "ui"

USE_UART_FOR_MENU = False  # Set True if you want to drive the launcher via HW UART0 instead of the USB REPL.

_uart = None
if UART is not None:
    try:
        _uart = UART(0, baudrate=115200)
    except Exception as exc:
        print("micropython.main: UART init failed:", exc)
        _uart = None

_menu_uart = _uart if USE_UART_FOR_MENU else None


def _safe_input(prompt: str) -> str:
    """Read a line from UART0 if available, else fall back to built-in input()."""
    def _flush_stdout() -> None:
        flush = getattr(sys.stdout, "flush", None)
        if callable(flush):
            flush()

    if _menu_uart is None:
        try:
            return input(prompt)
        except EOFError:
            return ""

    sys.stdout.write(prompt)
    _flush_stdout()
    buf = bytearray()
    while True:
        data = _menu_uart.read(1)
        if not data:
            time.sleep_ms(10)
            continue
        ch = data[0]
        if ch in (10, 13):  # newline or carriage return
            sys.stdout.write("\r\n")
            _flush_stdout()
            break
        buf.append(ch)
        sys.stdout.write(chr(ch))
        _flush_stdout()
    try:
        return buf.decode()
    except UnicodeError:
        return ""


def _select_project():
    print("\n=== Firmware Launcher ===")
    print("Select which project to run (Enter for default):")
    for idx, proj in enumerate(PROJECTS, 1):
        default_flag = " (default)" if idx - 1 == DEFAULT_INDEX else ""
        print("  [{}] {}{} (slug: {})".format(idx, proj["label"], default_flag, proj["slug"]))
    choice = _safe_input("> ").strip().lower()
    if not choice:
        return PROJECTS[DEFAULT_INDEX]
    if choice.isdigit():
        idx = int(choice) - 1
        if 0 <= idx < len(PROJECTS):
            return PROJECTS[idx]
    for proj in PROJECTS:
        if choice == proj["slug"]:
            return proj
    print("Unknown selection '{}'; defaulting to {}.".format(choice, PROJECTS[DEFAULT_INDEX]["slug"]))
    return PROJECTS[DEFAULT_INDEX]


def _get_project_by_slug(slug: str):
    for proj in PROJECTS:
        if proj["slug"] == slug:
            return proj
    return None


def main() -> None:
    proj = None
    if AUTOBOOT_PROJECT_SLUG:
        proj = _get_project_by_slug(AUTOBOOT_PROJECT_SLUG)
        if proj is None:
            print("micropython.main: autoboot slug '{}' not found; falling back to menu.".format(AUTOBOOT_PROJECT_SLUG))
    if proj is None:
        proj = _select_project()
    else:
        print("micropython.main: autobooting {}.".format(proj["label"]))
    print("micropython.main: launching {} ...".format(proj["label"]))
    proj["runner"]()


if __name__ == "__main__":
    try:
        main()
    except KeyboardInterrupt:
        pass

