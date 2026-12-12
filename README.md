# AI Grader for Embedded Systems Assignments

UCLA M202A project (Sean Hashem, Tyler Hamilton).

Project Site: https://tylerfphamilton.github.io/LLM-based-Embedded-Systems-Auto-Grader/

An automatic grader for Arduino Nano 33 BLE Sense assignments. It flashes a student's
sketch, measures what the board actually does with a second microcontroller, decides
pass/fail for each check in a test plan, and writes a report. An LLM can optionally
draft the test plan from an assignment handout and explain failed checks.

## How it works

```
handout ──(LLM, once per assignment)──► test plan (JSON, validated, read before use)

student sketch ──► host: compile + upload (arduino-cli) ──► Nano 33 BLE Sense
host ──► text commands over USB ──► STM32 Nucleo-L476RG ──► wired to the Nano's pins
measurements ──► pass/fail per check (plain code) ──► report (+ LLM feedback on failures)
```

- **Plans are data.** A plan is a JSON list of stimulus, wait and measure steps with
  expected values and tolerances. New assignments need a new plan, not new code.
- **The LLM never decides a verdict.** Pass/fail always comes from comparing measured
  numbers against the plan. If an LLM call fails, the report just has no feedback.
- **Rig faults are not student faults.** Timeouts and firmware errors give `ERROR`,
  never `FAIL`.

## Hardware

| Board | Role | Connection |
|---|---|---|
| Arduino Nano 33 BLE Sense | Runs the student's sketch | USB to the laptop |
| STM32 Nucleo-L476RG | Measuring board (firmware in `firmware/`) | USB to the laptop (ST-Link serial port) |

Current wiring (the source of truth is `config/pinmap.yaml`):

| Nano | Nucleo | Purpose |
|---|---|---|
| D5 | A0 (PA0) | Frequency / duty-cycle capture |
| RST | A1 (PA1) | Reset line (open-drain) |
| GND | GND | Common ground |

Firmware build and flashing: [`firmware/README.md`](firmware/README.md). Setting up
Zephyr on Windows: [`docs/zephyr_setup.md`](docs/zephyr_setup.md). You only need Zephyr
to change the firmware; grading only needs the steps below.

## Install

```powershell
python -m venv .venv
.venv\Scripts\Activate.ps1          # macOS/Linux: source .venv/bin/activate
pip install -e ".[dev,serial,llm]"
pytest                              # no hardware or network needed
```

For real hardware you also need `arduino-cli` with the Nano core:

```powershell
arduino-cli core update-index
arduino-cli core install arduino:mbed_nano
```

For the LLM features, set `ANTHROPIC_API_KEY` in your environment (never put the key in
the repo). `config/llm.yaml` names the models: Opus for `make-plan`, Sonnet for feedback.

## Usage

**Check the rig.** `PING` reports the firmware version, protocol version and whether the
firmware's pin map matches `config/pinmap.yaml`:

```powershell
python scripts/rig_check.py
python scripts/rig_check.py RESET "WAIT 1000" "FREQ D5 100"
```

**Grade.**

```powershell
# one sketch
grader run --plan plans/pwm_1khz.json --rig serial --sketch benchmark/pwm_1khz/correct --out out/one

# a folder of sketches (add --feedback llm for LLM explanations of failures)
grader batch --plan plans/pwm_1khz.json --submissions benchmark/pwm_1khz --rig serial --out out/pwm_hw

# Nano only: compile and upload every sketch, no measuring
grader batch --plan plans/pwm_1khz.json --submissions benchmark/pwm_1khz --rig serial --flash-only --out out/flash

# no hardware: simulated measuring board
grader batch --plan plans/pwm_1khz.json --scenarios scenarios/pwm --rig fake --out out/pwm_fake
```

Ports are detected automatically; use `--port COM5 --board-port COM7` to choose them.
Each submission gets `out/<id>/report.md` (for the student), `report.json` (everything,
including the command log) and `flash.log`. A batch also writes `summary.csv`: verdict
counts, ground truth, time per submission and LLM tokens and cost.

**Plans.**

```powershell
grader make-plan --handout handouts/pwm_1khz.md --name pwm_1khz_llm   # --dry-run: no API call
grader validate-plan plans/pwm_1khz_llm.json                           # again, after any edit
```

`make-plan` checks the LLM's plan with the same validator as a hand-written one and sends
any errors back to the model (up to 3 attempts). The valid plan goes straight to
`plans/<name>.json`; read its assumptions before grading with it. It never replaces an
existing plan unless you pass `--force`. Provenance (model, prompt version, tokens) goes in
`plans/<name>.meta.yaml`, and the full conversation in `plans/logs/<name>.log.json`.

## Submissions

`--submissions DIR` treats each subfolder `X` containing `X/X.ino` as one submission
(Arduino requires the folder and sketch names to match; extra `.cpp`/`.h` files are fine).
An optional `DIR/labels.yaml` gives the ground truth, which adds bug-detection and
false-failure rates to the batch output:

```yaml
correct:         { faulty: false }
wrong_prescaler: { faulty: true, fault: wrong_prescaler }
```

**Per-student values.** A plan can expect different text from every student (for example
their own ID). It declares `"params": ["student_id", ...]` and writes `{{student_id}}`
inside text expectations, `uart_send` data or free text, never in numbers. The values come
from `DIR/params.yaml` (same keys as `labels.yaml`), from a scenario's `params:`, or from
`grader run --param student_id=000412387`. A submission missing a value stops the batch
before anything is graded. `config/llm.yaml` `redact_params` lists the values replaced by
`<name>` before any LLM call. To draft such a plan, name the values:
`grader make-plan ... --param-doc student_id="the student's 9-digit ID"`. See
`plans/uart_id.json` and `docs/decisions.md` D63–D65.

```yaml
correct: { student_id: "000412387", digit_sum: 25, id_hex: "64AE3" }
```

## Code-only baseline

For comparison only: an LLM grades the same sketch folders from the handout and the code
alone, with no rig and no plan (`docs/decisions.md` D66). It first turns the handout into
a requirement list (`OUT/requirements.json`; reuse it with `--requirements FILE`), then
gives each requirement PASS, FAIL or UNSURE per submission. Like the hardware grader, it
only lists what the board does, not how the code is written. The model is
`model.code_grade` in `config/llm.yaml` (default: the feedback model) or `--model ID`.

```powershell
grader code-grade --handout handouts/button_toggle.md --submissions benchmark/button_toggle --out out/code_btn
python scripts/compare_runs.py --hw out/btn17_final_button_toggle_opus_c --code out/code_btn
```

## Wiring

Each plan has a wiring guide in `plans/wiring_guides/<name>.wiring.md`: which Nano pin goes to
which Nucleo pin, through which resistor, plus a checklist. It is generated in plain code
from the plan and `config/pinmap.yaml` (the `header`, `series_ohms` and `note` fields),
never by the LLM. `make-plan` writes the guide too; a plan that uses a pin not wired yet
(`stm32: TBD`) is kept, but the command exits 2.

```powershell
grader wiring --plan plans/button_toggle.json            # writes plans/wiring_guides/button_toggle.wiring.md
grader wiring --plan plans/button_toggle.json --print    # or to stdout
```

## Assignments

The five assignments the project reports, each with a mock handout, a hand-written plan,
a wiring guide, simulated submissions and a benchmark:

| Assignment | Plan | What is graded | Pins |
|---|---|---|---|
| Hardware PWM | `plans/pwm_1khz.json` | 1 kHz, 25 % duty on D5 | D5 |
| Button toggle | `plans/button_toggle.json` | a bouncy button on D2 toggles the LED once per press and prints `ON`/`OFF` | D2, D13, Serial1 |
| UART student ID | `plans/uart_id.json` | replies to serial commands with per-student values (D63–D65) | Serial1 |
| Analog dimmer | `plans/analog_dimmer.json` | the voltage on A0 sets the PWM duty on D5, ±3 points (D72) | A0, D5 |
| Thermostat | `plans/thermostat.json` | fan (LED on D13) on above 2.0 V, off below 1.5 V, hysteresis in between, `FAN ON`/`FAN OFF` on Serial1 (D72) | A0, D13, Serial1 |

`plans/blink_2hz.json` is a small example used by the tests. The analog benchmarks
(`benchmark/analog_dimmer/`, `benchmark/thermostat/`) list the planned sketches in their
READMEs; the sketches are still to be written.

## Adding an assignment

No Python changes:

1. A handout in `handouts/` (only needed for `make-plan`).
2. A plan in `plans/<assignment>.json`, written by hand or with `make-plan`.
3. Sketch folders and `labels.yaml` in `benchmark/<assignment>/`.
4. Optionally, simulated submissions in `scenarios/<assignment>/` for `--rig fake`.

A plan can only use measurements the firmware implements. `docs/protocol.md` lists the
commands; the command table in `firmware/src/cmd.c` shows which exist so far.

## Repository layout

```
src/grader/   host software: CLI, runner, protocol, transports, flasher, LLM client, planner
firmware/     STM32 measuring-board firmware (Zephyr)
config/       pinmap.yaml, rig_profile.yaml, llm.yaml
plans/        test plans, meta files, logs/ of LLM plan generation
handouts/     assignment handouts
benchmark/    sketch folders + labels.yaml per assignment
scenarios/    simulated submissions for the fake rig
scripts/      rig_check.py, gen_pins_h.py
docs/         protocol.md, DESIGN.md, decisions.md, zephyr_setup.md
tests/        pytest suite
```

## Development

```powershell
pytest                                  # pytest -m live also calls the real API (costs money)
ruff check . ; ruff format --check .
python scripts/gen_pins_h.py --check    # firmware pin table matches config/pinmap.yaml
grader export-schema --check            # schemas/plan.schema.json matches plan.py
```

After changing `config/pinmap.yaml`, run `python scripts/gen_pins_h.py`, then rebuild and
reflash the firmware. Otherwise the host refuses to grade because the pin maps differ.
