Here’s a “hand‑off spec” you can give to an intern: it explains what’s in your MicroPython project, how to map it to **C++ on the Pico C SDK + FreeRTOS**, what modules to create, what each module’s API should look like, and where to read up on the bits they’ll need.

---

## 0. Goal & Non‑Goals

**Goal:**
Re‑implement the existing **film developer UI** (timer + presets + temperature + buttons + OLED + LEDs) in **C++** on a **Raspberry Pi Pico / Pico W / Pico 2 W**, using:

* **Pico C/C++ SDK** for hardware
* **FreeRTOS** as the scheduler

The resulting firmware should be *architecturally* similar to the MicroPython version: non‑blocking, event‑driven, and easy to extend.

**Explicit non‑goals for this phase:**

* No Wi‑Fi, no BLE
* No persistent storage beyond presets compiled into the firmware
* No fancy graphics; same text‑mode, grid‑based UI

---

## 1. Hardware overview & mapping

From the MicroPython project:

* **MCU:** RP2040 / RP2350 (Pico / Pico 2 / Pico W / Pico 2 W)
* **Display:** 1.3" 64×128 SH1107 OLED, SPI
  (e.g. Waveshare Pico OLED – vendor provides C demos for SH1107)
* **Buttons:** 3× momentary buttons

  * Pins: **GP14/15/16** (active‑low, internal pull‑ups)
* **LEDs:** 3× status LEDs

  * Pins: **GP10/11/12**
* **Temperature sensor:** DS18B20 on 1‑Wire

  * Pin: **GP22** (1‑Wire bus)

The intern will be using:

* **Pico C/C++ SDK docs** for GPIO, SPI, etc.
* A **DS18B20 library for Pico** (either PIO‑based or a simple 1‑Wire helper)
* **FreeRTOS on RP2040** tutorials/blog posts

---

## 2. Software architecture (high‑level)

Mirror the MicroPython structure, but with C++ classes and FreeRTOS tasks:

### 2.1 Modules / classes

Create these C++ modules:

1. **`Display`**

   * Wraps the SH1107 driver and exposes a **text‑grid API** similar to `display.text_at(row, col, text)`.

2. **`Input`**

   * Debounced 3‑button reader, matches `Input.read() -> std::vector<uint8_t>` (button IDs 1..3).

3. **`TempSensor`**

   * DS18B20 single‑sensor helper:

     * `void poll(uint32_t now_ms);`
     * `float get_c() const;` (latest reading or NaN / sentinel if none)

4. **`TimerEngine`**

   * Multi‑stage timer, like your `TimerEngine` in Python:

     * Stages: name + planned seconds
     * States: READY, RUNNING, PAUSED, COMPLETE
     * Query functions for remaining seconds, overtime, progress ratio

5. **`LedSnake`**

   * Three‑LED snake pattern + overtime blink.

6. **`Presets`**

   * Film/dev presets; either:

     * Compile JSON into a string and parse at startup, or
     * Hard‑code into `constexpr` tables
   * Support these queries:

     * `list_developers()`
     * `list_films_for(developer)`
     * `list_isos_for(developer, film)`
     * `find_best_preset(developer, film, iso)`

7. **`Ui` (UI state machine)**

   * Holds references to `Display`, `Input`, `TempSensor`, `TimerEngine`, `LedSnake`, `Presets`.
   * Implements:

     * **States**: SPLASH, MAIN, MENU, PRESETS_DEV/FILM/ISO, SYSTEM, TIMER_RUNNING, TIMER_PAUSED, DONE
     * `void handle_button(uint8_t id);`
     * `void tick(uint32_t now_ms);`   // update timer, temp, marquee, LED mode
     * `void render();`                // redraw display if `dirty_`

### 2.2 FreeRTOS tasks

For this project, keep it simple:

* **One main “UI task”** that:

  * polls buttons (debounced)
  * polls DS18B20
  * updates `TimerEngine`
  * calls `Ui.handle_button(...)` and `Ui.render()`
  * sleeps ~20 ms each loop

**Optional** (if you want the intern to play with more RTOS features):

* Have a **Button IRQ or separate button task** pushing events into a FreeRTOS `QueueHandle_t` that `UiTask` reads.

But the minimal version can be a single task and still be non‑blocking.

---

## 3. Build & toolchain

The intern should:

1. Set up the **Pico C/C++ SDK** and toolchain (CMake + arm‑none‑eabi‑gcc).
2. Add **FreeRTOS** to the project:

   * Either vendor’s example FreeRTOS integration for Pico
   * Or follow a blog series on “Using FreeRTOS with the Raspberry Pi Pico” and adapt their CMakeLists to your project.

High‑level CMake idea (pseudocode):

```cmake
add_executable(film_dev
    src/main.cpp
    src/display.cpp
    src/input.cpp
    src/timer.cpp
    src/temp.cpp
    src/leds.cpp
    src/ui.cpp
    src/presets.cpp
)

target_link_libraries(film_dev
    pico_stdlib
    hardware_spi
    hardware_gpio
    FreeRTOS
    # any DS18B20/1-Wire library
)
pico_add_extra_outputs(film_dev)
```

---

## 4. Detailed module specs

### 4.1 Display (SH1107 wrapper)

**Responsibilities:**

* Initialize SPI and SH1107 controller
* Maintain a 128×64 framebuffer
* Provide a **16×8 character grid** API using 8×8 font (like MicroPython code)
* Efficiently update the display (“flush”)

**Public API sketch:**

```cpp
class Display {
public:
    void init();                           // setup SPI, SH1107, clear screen
    void clear();                          // clear frame buffer
    void text_at(uint8_t row, uint8_t col,
                 std::string_view text);   // draw ASCII at row,col
    void flush();                          // push buffer to panel
};
```

**Implementation hints:**

* Use Pico SDK **SPI** API (`hardware/spi.h`) to talk to SH1107.
* Borrow the SH1107 command init sequence from the Waveshare Pico OLED C demo.
* Keep the same rotation as your MicroPython project (128×64 logical rotated to fit 64×128 physical).

---

### 4.2 Input (buttons)

**Goal:** replicates your `Input.read()` / `AsyncInput.read()` semantics:

* Buttons wired active‑low with internal pull‑ups.
* On each call, return a list of button IDs pressed *since last call* (edges, not level).

**Simplest C++ version (polled, no IRQ):**

```cpp
class Input {
public:
    Input(uint32_t debounce_ms = 50);
    void init();                               // init GPIOs and pull-ups
    std::vector<uint8_t> read(uint32_t now);   // returns button IDs 1..3

private:
    uint32_t debounce_ms_;
    uint8_t last_value_[3];                    // 1 = not pressed, 0 = pressed
    uint32_t last_change_ms_[3];
};
```

**Logic:**

* On `read(now_ms)`:

  * For each button, compare current value vs `last_value`.
  * If changed and `now - last_change_ms > debounce_ms`, accept it:

    * update `last_change_ms`, `last_value`.
    * if new value is 0 → append button ID to result vector.

**RTOS integration:**

* `UiTask` calls `input.read(now_ms)` once per tick.
* If you want an **IRQ‑backed version**:

  * In ISR: enqueue button ID into a small ring buffer / FreeRTOS queue (`xQueueSendFromISR`).
  * In `UiTask`: drain the queue and call `ui.handle_button(ev)`.

---

### 4.3 TimerEngine

Port directly from your Python `TimerEngine` class.

**Data model:**

```cpp
struct Stage {
    const char* name;     // "developer", "stop_bath"...
    uint32_t planned_sec;
};

class TimerEngine {
public:
    enum class State { READY, RUNNING, PAUSED, COMPLETE };

    TimerEngine(const Stage* stages, size_t count);

    void reset();
    void start(uint32_t now_ms);
    void pause(uint32_t now_ms);
    void resume(uint32_t now_ms);
    bool next_stage(uint32_t now_ms);     // returns false when no more stages

    void update(uint32_t now_ms);

    State   state() const;
    size_t  stage_index() const;
    const char* current_name() const;

    uint32_t remaining_sec() const;
    uint32_t planned_sec() const;
    uint32_t overtime_sec() const;
    float    progress_ratio() const;

private:
    const Stage* stages_;
    size_t count_;

    State state_;
    size_t stage_index_;

    uint32_t planned_ms_;
    int32_t remaining_ms_;
    int32_t overtime_ms_;
    uint32_t last_ms_;
};
```

**Update logic:** basically exactly your MicroPython:

* `update(now)` checks state; if RUNNING:

  * `dt = now - last_ms`
  * if `remaining_ms > 0`: subtract; if crosses 0, accumulate negative into `overtime_ms`
  * else: increase `overtime_ms` by `dt`
* `progress_ratio = clamp(elapsed/planned, 0..1)`

---

### 4.4 TempSensor (DS18B20)

C++ equivalent of your `TempNonBlocking`:

```cpp
class TempSensor {
public:
    TempSensor(uint gpio_pin, uint32_t interval_ms = 1000);

    void init();
    void poll(uint32_t now_ms);  // schedule conversions & read results
    float get_c() const;         // last right now (NaN or sentinel if none)

private:
    enum class State { Idle, Converting };
    State state_;
    uint32_t t_ms_;
    uint32_t interval_ms_;
    float last_c_;
    // underlying 1-wire / DS18B20 handle
};
```

**Implementation approaches:**

* Use a Pico 1‑Wire / DS18B20 library:

  * `RP2040PIO-DS18B20` (PIO‑based DS18B20 library)
  * `pico-1wire-lib` for generic 1‑Wire and wrap DS18B20
* Implement the same state machine as Python:

  * **Idle**: if `interval_ms` since last cycle → kick `convert_temp()`, record `t_ms`, state → Converting
  * **Converting**: when `now - t_ms >= ~750ms` → read temperature, update `last_c_`, go back to Idle

`UiTask` calls `temp.poll(now_ms)` once per loop. UI reads `temp.get_c()` for display.

---

### 4.5 LedSnake

Straight port of your MicroPython `LedSnake.update`:

```cpp
class LedSnake {
public:
    LedSnake(std::array<uint, 3> pins);

    void init();
    void update(uint32_t remaining_sec, bool active, uint32_t overtime_sec);

private:
    void all_off();
    void step();
    void update_period(uint32_t remaining_sec);

    uint32_t period_ms_;
    uint32_t last_ms_;
    bool blink_on_;
    enum class Mode { Snake, Overtime } mode_;
    uint8_t seq_[4];  // {0,1,2,1}
    uint8_t pos_;
};
```

Logic is identical:

* **Normal run:** animate a snake; period shortens when remaining time < 60, 30, 10 s.
* **Overtime:** ignore snake and blink all LEDs at fixed period.

`Ui` calls `leds.update(remaining_sec, state == TIMER_RUNNING, overtime_sec)` each tick.

---

### 4.6 Presets

You already have JSON for presets. Two options:

1. **Compile‑time JSON parsing (simple):**

   * Paste the JSON as a long `const char preset_json[] = R"(...)"` and parse with a small JSON parser (e.g. jsmn or cJSON) at startup.
   * Build an in‑memory vector of:

     ```cpp
     struct Preset {
         const char* id;
         const char* film;
         const char* developer;
         const char* dilution;
         int iso;
         float temp_c;
         const char* developer_time; // "MM:SS"
         const char* stop_bath;
         const char* fixer;
         const char* wash;
         const char* label;
     };
     ```

2. **Hand‑encode presets as C++ data:**

   * Convert your JSON presets to a `constexpr Preset` array by hand or with a small script.

Either way, implement helpers:

```cpp
const Preset* find_preset_by_id(std::span<const Preset>, std::string_view id);
std::vector<std::string> list_developers(std::span<const Preset>);
std::vector<std::string> list_films_for(std::span<const Preset>, std::string_view developer);
std::vector<int> list_isos_for(std::span<const Preset>, std::string_view developer, std::string_view film);
const Preset* find_best_preset(std::span<const Preset>, std::string_view developer,
                               std::string_view film, int iso);
```

The logic can copy 1:1 from your Python `presets.py`.

---

### 4.7 UI state machine

**State enum:**

```cpp
enum class UiState {
    Splash,
    Main,
    Menu,
    PresetsDev,
    PresetsFilm,
    PresetsIso,
    SystemInfo,
    TimerRunning,
    TimerPaused,
    Done
};
```

**Class skeleton:**

```cpp
class Ui {
public:
    Ui(Display& d, Input& in, TempSensor& t,
       TimerEngine& timer, LedSnake* leds,
       const std::vector<Preset>& presets);

    void tick(uint32_t now_ms);          // update timer, temp, marquee, etc.
    void render();                       // draw current state if dirty
    void handle_button(uint8_t id);      // 1..3

private:
    // helpers: draw header, buttons row, marquee scrolling, etc.

    UiState state_;
    Display& display_;
    Input& input_;         // only if you keep input here; fine to separate
    TempSensor& temp_;
    TimerEngine& timer_;
    LedSnake* leds_;
    const std::vector<Preset>& presets_;

    bool dirty_;

    // menu & preset selection context
    size_t menu_index_;
    size_t dev_index_, film_index_, iso_index_;

    // marquee state
    uint32_t marquee_last_ms_;
    uint8_t  marquee_offset_;
};
```

**Event handling logic:** map MicroPython’s `UI.handle()` to a big `switch` over `state_` + button ID:

* State `Main`:

  * BTN1: reset + start timer → `TimerRunning`
  * BTN2: go to `Menu`
* State `Menu`:

  * BTN2: move menu selection down
  * BTN1: select current menu item (Presets/System/Back)
  * BTN3: back to `Main`
* `PresetsDev/Film/Iso`: cycle options with BTN2, confirm with BTN1, back with BTN3
* `TimerRunning`: BTN1 pause, BTN3 next stage
* `TimerPaused`: BTN1 resume, BTN3 next stage
* `Done`: BTN2 → `Menu`

**Rendering:** follow MicroPython’s `UI.render()`:

* Always:

  * `display.clear()`
  * Draw header line (e.g. preset label or “Film Dev Timer”)
* For each state:

  * Display relevant lines (current developer, film, iso, timer info, temp)
* Use `_marquee_text()` equivalent for long labels.

---

## 5. FreeRTOS integration and main loop

### 5.1 System time

Pick one canonical system time source in milliseconds:

* Use `to_ms_since_boot(get_absolute_time())` from the Pico SDK.

This value is passed to:

* `Input.read(now_ms)`
* `TempSensor.poll(now_ms)`
* `TimerEngine.update(now_ms)`
* `Ui.tick(now_ms)`

### 5.2 UI task pseudocode

```cpp
void UiTask(void* /*args*/) {
    Display display;
    display.init();

    Input input(/*debounce_ms=*/40);
    TempSensor temp(/*pin=*/22);
    LedSnake leds({10, 11, 12});
    std::vector<Preset> presets = load_presets(); // or static table

    Stage stages[] = {
        {"developer", 8*60+45},
        {"stop_bath", 30},
        {"fixer", 10*60},
        {"wash", 15*60}
    };
    TimerEngine timer(stages, std::size(stages));

    Ui ui(display, input, temp, timer, &leds, presets);

    for (;;) {
        uint32_t now_ms = to_ms_since_boot(get_absolute_time());

        // Poll hardware
        auto events = input.read(now_ms);
        temp.poll(now_ms);

        for (auto e : events) {
            ui.handle_button(e);
        }

        ui.tick(now_ms);
        ui.render();

        vTaskDelay(pdMS_TO_TICKS(20));
    }
}
```

### 5.3 main()

```cpp
int main() {
    stdio_init_all();

    xTaskCreate(UiTask, "UiTask", 4096, nullptr,
                tskIDLE_PRIORITY + 1, nullptr);

    vTaskStartScheduler();

    while (true) { /* should not return */ }
}
```

That’s enough FreeRTOS to give you:

* cooperative-ish behaviour with a 20 ms loop
* clear structure where adding more tasks later is straightforward

---

## 6. Suggested “intern roadmap”

You can literally give them this checklist:

1. **Toolchain bring‑up**

   * Install Pico SDK + CMake toolchain.
   * Build and run the pico‑examples blinky and a simple SPI example.

2. **FreeRTOS integration**

   * Follow a FreeRTOS‑on‑Pico tutorial to:

     * Add FreeRTOS to the CMake project
     * Create one simple task toggling the onboard LED at 1 Hz.

3. **Display bring‑up**

   * Take Waveshare’s SH1107 Pico demo and get the OLED to show a test pattern.
   * Wrap it into the `Display` class with `text_at()` and `flush()`.

4. **Button & LED layer**

   * Implement `Input` class and a small test app that:

     * increments counters on BTN1/2/3 and shows them on the screen
     * toggles the three LEDs

5. **TimerEngine**

   * Port the Python `TimerEngine` into C++.
   * Write a tiny CLI or display test that:

     * shows `remaining_sec` and `progress_ratio` over time.

6. **TempSensor**

   * Add DS18B20 support using a Pico DS18B20 / 1‑Wire library.
   * Build a demo that displays temperature every 1 s.

7. **LedSnake**

   * Port the LED snake animation and link it to an artificial “remaining time.”

8. **Integrate into full UI**

   * Implement `Ui` states and transitions based on MicroPython `UI` class.
   * Wire everything into the `UiTask` main loop as above.

Once those steps are done, you’ll have a 1:1 C++/FreeRTOS version of your MicroPython film developer, with a clean architecture that’s easy to extend (and ready for Wi‑Fi/BLE later if you want).
