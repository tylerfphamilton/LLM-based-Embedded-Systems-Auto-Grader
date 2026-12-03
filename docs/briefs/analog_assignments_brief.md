# Task: two analog assignments (dimmer and thermostat), and a clean DAC between submissions

Read this brief, `CLAUDE.md`, `docs/protocol.md` (DAC and ADC), `docs/decisions.md` (D60,
D62, D68 and the analog entry D70) and `handouts/button_toggle.md` before starting.

## Context

The ADC/DAC firmware is merged. Nano A0 is wired to PA4 (Nucleo A2, DAC1_OUT1) through
1 kΩ, and D5 (PA0) can also be read by the ADC. Already done on `main`, uncommitted (D70):

- The validator accepts `analog_read` running concurrently with a stimulus, and limits
  `dac_set` to 200–3100 mV.
- `plan_system.md` has an "Analog inputs" section, measured on the rig. Use it as the
  source of truth for the plans below:
  - wait at least 50 ms after each `dac_set` before a steady-state check;
  - test thresholds at least 100 mV either side;
  - check the band between hysteresis thresholds from both directions;
  - give values computed from an analog reading at least 3 points of tolerance.

These two assignments complete the five reported in the final presentation: PWM, button
toggle, UART ID, analog dimmer and thermostat.

## Ground rules

- **No new branch:** work on `main`.
- **Do not commit, stage or push.** List every changed or new file at the end.
- **Leave unrelated changes alone,** including the uncommitted validator, prompt and test
  changes above, and the untracked `scratch/` folder.
- **Don't write the benchmark sketches;** the user writes them (section D).
- **Don't touch:** the firmware, the protocol, or existing plans and scenarios (apart from
  what section A needs).
- Keep each file's line endings (`core.autocrlf=true` repo). Don't reformat whole files.
- `pytest`, `ruff check`, `ruff format --check` and `python scripts/gen_pins_h.py --check`
  must pass on Windows. No network calls in tests. No hardware is attached.

---

## A. Reset the DAC before each submission (runner)

The DAC holds its voltage across `RESET` (docs/protocol.md), as a driven pin did before
D60. A sketch would boot at whatever voltage the previous submission's plan left, so a
thermostat could start with the fan already on.

- In the runner's setup, next to releasing the drive pins (`wired_drive_pins`, D60), send
  `DAC <pin> 200` for every wired pin with the `dac` capability, **before** `RESET`.
  200 mV is the lowest voltage the DAC can output.
- Plans that care about the boot state must not rely on any other starting voltage.
  Document this in `docs/decisions.md`.
- Update the tests that list the exact setup commands. Today they expect
  `PING, DRIVE D2 RELEASE, RESET`, and with A0 wired they become
  `PING, DRIVE D2 RELEASE, DAC A0 200, RESET`.
- Add a test that a pin map with the DAC pin `TBD` sends no `DAC`.

## B. Handouts (mock, like the others; give numbers, don't leave limits vague)

### `handouts/analog_dimmer.md`

- A potentiometer-style voltage on **A0** (0–3.3 V) sets the brightness of an LED on
  **D5**, using `analogWrite` (8-bit) on D5.
- The duty cycle is proportional to the voltage: 0 V → 0 %, 3.3 V → 100 %, linear in
  between, within ±3 percentage points.
- The output follows a changed input within 50 ms. No serial output.

### `handouts/thermostat.md`

- A temperature sensor's voltage on **A0** stands for the temperature.
- A fan, shown by the on-board LED on **D13**, turns **on** when the voltage rises above
  **2.0 V** and **off** when it falls below **1.5 V**. In between it keeps its current state
  (hysteresis).
- The fan is off after reset.
- On every change, print `FAN ON` or `FAN OFF` on its own line on **Serial1 at 9600 baud**,
  exactly once per change, and nothing otherwise.
- The fan and the message follow within 100 ms.
- Requirements that can't be graded electrically go in the handout as usual (comments, and
  "use `analogRead`, not a library").

## C. Hand-written plans

Both use `setup.boot_wait_ms: 1000`, follow the prompt's analog rules, and validate.
Generate their wiring guides with `grader wiring` into `plans/wiring_guides/`, where the
existing guides are.

### `plans/analog_dimmer.json`

For 500, 1650 and 2800 mV (ideal 15.2 %, 50 %, 84.8 %), then back down to 1000 mV
(30.3 %):

- `dac_set`;
- `wait` 100;
- `freq_duty` on D5 with a window of 100 ms, checking `duty_pct` `approx` with
  `tol_abs: 3`, and `frequency_hz` `not_null` (a PWM signal is present).

Don't check the frequency value: the handout doesn't give one, and the core chooses it.
Record that in `assumptions`.

### `plans/thermostat.json`

Each change below is one concurrent group, armed before the `dac_set`:

- a `uart_read` (9600 baud, window 150 ms);
- a `logic_trace` on D13 (window 120 ms, which enforces the 100 ms reaction time).

| Step | DAC | Expected LED (`final_level`, `edge_count`) | Expected text |
|---|---|---|---|
| start (below both) | 1000 | 0, 0 | nothing (`byte_count` 0) |
| between, coming from below | 1800 | 0, 0 | nothing |
| above the on threshold | 2100 | 1, 1 | `^FAN ON\r?\n$` |
| between, coming from above | 1700 | 1, 0 | nothing |
| below the off threshold | 1400 | 0, 1 | `^FAN OFF\r?\n$` |
| on again | 2600 | 1, 1 | `^FAN ON\r?\n$` |
| off again | 1000 | 0, 1 | `^FAN OFF\r?\n$` |

The 1800 and 1700 steps sit between the thresholds, 200 mV from each, so they test
hysteresis from both directions. Record the 100 mV margin rule in `assumptions`.

## D. Benchmark folders (no sketches)

Create `benchmark/analog_dimmer/` and `benchmark/thermostat/`, each with a `labels.yaml`
and a `README.md` listing the planned submissions and the bug each one should contain, so
the user can write the sketches to match.

**Dimmer:**

| Submission | Faulty | Bug |
|---|---|---|
| `correct` | no | uses `map()` |
| `correct_alt_style` | no | float math, a different structure |
| `int_division` | yes | `val / 1023 * 255` in integers: 0 except at full scale |
| `assumes_12bit` | yes | divides by 4095, so the duty is about a quarter of the right value |
| `inverted` | yes | `255 - x` |
| `wrong_input_pin` | yes | reads A1 |
| `reads_once` | yes | reads A0 only in `setup()` |
| `on_off_only` | yes | `digitalWrite` HIGH/LOW at a threshold instead of PWM |
| `wrong_output_pin` | yes | `analogWrite` on D6 |

**Thermostat:**

| Submission | Faulty | Bug |
|---|---|---|
| `correct` | no | — |
| `correct_alt_style` | no | state machine, a different structure |
| `no_hysteresis` | yes | one threshold at 1.75 V |
| `swapped_thresholds` | yes | on above 1.5 V, off below 2.0 V |
| `assumes_5v` | yes | converts with 5000 mV full scale, so it switches too early |
| `prints_every_loop` | yes | prints the state on every loop |
| `led_inverted` | yes | LED LOW means on |
| `too_slow` | yes | `delay(500)` in the loop |
| `raw_vs_volts` | yes | compares the raw count with 2.0 |
| `wrong_text` | yes | prints `Fan on` |

## E. Fake-rig scenarios

- Add `scenarios/analog_dimmer/` (`correct`, `int_division`, `inverted`) and
  `scenarios/thermostat/` (`correct`, `no_hysteresis`, `prints_every_loop`), with replies
  and `expected_verdicts`.
- Give them `sketch:` links only once the sketches exist; for now, no links. Say so in the
  READMEs.
- `grader batch --rig fake` with each plan must give the expected verdicts.

## F. Tests

- **Runner:** the DAC is set to 200 mV before `RESET` (section A); a TBD DAC pin sends nothing.
- **Plans:**
  - both plans validate (the existing every-example-plan test covers this);
  - their wiring guides match a fresh render (the existing guide test, extended);
  - the dimmer guide lists A0 and D5, and the thermostat guide lists A0, D13 and D1, plus GND
    and RST.
- **Fake batches:** both give the expected verdicts.
- **Unchanged behavior:** the pwm, button, uart_id and blink fake batch metrics are unchanged
  apart from the extra `DAC A0 200` setup command.

## Definition of done

- `pytest`, `ruff check`, `ruff format --check` and `python scripts/gen_pins_h.py --check`
  pass.
- `grader validate-plan` passes for both plans; both fake batches give the expected
  verdicts.
- `docs/decisions.md` has an entry for the DAC reset and for the two assignments, with any
  choice this brief left open.
- `README.md` lists the five assignments the project reports.
- The final message lists:
  - every changed or new file;
  - anything that couldn't be verified;
  - the hardware commands to run once the sketches exist:
    ```powershell
    grader batch --plan plans/analog_dimmer.json --submissions benchmark/analog_dimmer --rig serial --out out/dimmer_hw --feedback none
    grader batch --plan plans/thermostat.json --submissions benchmark/thermostat --rig serial --out out/thermo_hw --feedback none
    grader make-plan --handout handouts/thermostat.md --name thermostat_opus
    grader code-grade --handout handouts/thermostat.md --submissions benchmark/thermostat --out out/code_thermo
    ```
- Nothing is committed.
