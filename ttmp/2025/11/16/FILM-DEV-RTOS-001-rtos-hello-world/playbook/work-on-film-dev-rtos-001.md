---
Title: Work on FILM-DEV-RTOS-001 (Handover Prompt)
Ticket: FILM-DEV-RTOS-001
Status: active
Topics:
    - rtos
    - embedded
    - pico
DocType: playbook
Intent: long-term
Owners:
    - manuel
RelatedFiles: []
ExternalSources: []
Summary: Short handover prompt for the next agent to continue work on FILM-DEV-RTOS-001 using docmgr-driven workflow.
---


# Short handover prompt for new LLM

You’re taking over ticket `FILM-DEV-RTOS-001` in repo `~/code/wesen/corporate-headquarters/film-developer-rpico`.

- **Read docmgr basics first**
  - Run:
    ```bash
    docmgr help how-to-use
    docmgr list tickets --ticket FILM-DEV-RTOS-001
    docmgr list docs --ticket FILM-DEV-RTOS-001
    docmgr tasks list --ticket FILM-DEV-RTOS-001
    ```

- **Read up on this ticket (in order)**
  1) `ttmp/2025/11/16/FILM-DEV-RTOS-001-rtos-hello-world/playbook/01-freertos-hello-world-on-raspberry-pi-pico.md`
  2) `ttmp/2025/11/16/FILM-DEV-RTOS-001-rtos-hello-world/design-doc/01-hello-world-scope-structure.md`
  3) `ttmp/2025/11/16/FILM-DEV-RTOS-001-rtos-hello-world/reference/01-freertos-rp2040-resources.md`
  4) `ttmp/2025/11/16/FILM-DEV-RTOS-001-rtos-hello-world/index.md`
  5) Background: `ttmp/2025/11/16/FILM-DEV-RTOS-001-rtos-hello-world/various/gpt-5-pro-free-rtos-design.md`

- **Current state (important)**
  - USB CDC is disabled; UART stdio is enabled to avoid host USB issues.
  - Pico W LED uses CYW43, not GPIO 25; code has conditional paths.
  - FreeRTOS config adjusted (time-slicing on, 32-bit ticks via `configUSE_16_BIT_TICKS=0`, larger stacks).
  - Latest Pico W UF2: `rtos/led-tutorial/build/pico_freertos_led_tutorial.uf2`
  - Debug playbook: `ttmp/2025/11/16/FILM-DEV-RTOS-001-rtos-hello-world/playbook/02-debug-no-blink-on-pico-or-pico-w.md`

- **Build commands (run from repo root)**
  - Pico (regular):
    ```bash
    cmake -S rtos/led-tutorial -B rtos/led-tutorial/build -G Ninja
    cmake --build rtos/led-tutorial/build
    ```
  - Pico W (LED via CYW43):
    ```bash
    cmake -S rtos/led-tutorial -B rtos/led-tutorial/build -G Ninja -DPICO_BOARD=pico_w
    cmake --build rtos/led-tutorial/build
    ```

- **Flash**
  - BOOTSEL → mount RPI-RP2 → copy `rtos/led-tutorial/build/pico_freertos_led_tutorial.uf2`

- **Debug next steps (use the debug playbook for details)**
  - Add GP2 heartbeat (10 Hz) and verify on scope.
  - Wire UART: GP0 (TX) → USB-serial RX, GND → GND. Open at 115200.
  - Log `cyw43_arch_init()` return and task loop ticks.
  - If stalled, raise `hello_task` stack to 1024; keep overflow hook enabled.
  - Only re-enable USB CDC after LED confirmed blinking.
  - Optionally build SDK blink for `pico_w` to sanity-check hardware.

- **Start tasks**
  - List and begin with the first unchecked task:
    ```bash
    docmgr tasks list --ticket FILM-DEV-RTOS-001
    ```
  - As you complete a task:
    ```bash
    docmgr tasks check --ticket FILM-DEV-RTOS-001 --id <ID>
    ```

- **At EVERY step: relate files and keep a changelog**
  - After creating/updating files:
    ```bash
    docmgr relate --ticket FILM-DEV-RTOS-001 \
      --file-note "ABSOLUTE_OR_REPO_PATH:Short note on why this file matters"
    docmgr changelog update --ticket FILM-DEV-RTOS-001 \
      --entry "What changed and why" \
      --file-note "ABSOLUTE_OR_REPO_PATH:Reason"
    ```
  - Prefer absolute paths; always include clear notes.

- **Keep a running implementation diary**
  - After each meaningful step, append to a diary (under `various/`). Use this prompt:
    ```text
    Write up an implementation diary for what you just did, documenting every step, what you had to do, what worked, what didn't work, what you learned, what you should do in the future,
    ```

- **Useful docmgr helpers**
  ```bash
  docmgr status --summary-only
  docmgr list tickets
  docmgr meta update --ticket FILM-DEV-RTOS-001 --field Status --value active
  ```

- **Notes**
  - UART pinout: TX=GP0, RX=GP1 (3.3V TTL).
  - Prefer absolute paths in docmgr file notes.
  - Avoid using exclamation marks in shell strings.


