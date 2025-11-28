# Film Developer Workspace

This repository now nests all Pico/MicroPython firmware under `micropython/` so it can coexist with the various C/FreeRTOS experiments in the same tree.

- `micropython/` – UI MVP firmware, shared `lib/`, data files, and probe test projects (see `micropython/README.md` for full docs).
- `rtos/`, `FreeRTOS-Kernel/`, `pico-sdk/`, etc. – bare-metal and FreeRTOS reference work.

If you are looking for the film developer timer firmware, start with:

```bash
cd /home/manuel/workspaces/2025-11-28/add-tds-probe/film-developer-rpico/micropython
python3 -m micropython.projects.ui_mvp.main
```

When deploying to a Pico, copy the contents of `micropython/lib/` and whichever `micropython/projects/<name>/main.py` you need (renamed to `main.py`) to the board’s root. The shared `lib/tds.py` keeps calibration identical whether you run the UI or standalone probe demos.

