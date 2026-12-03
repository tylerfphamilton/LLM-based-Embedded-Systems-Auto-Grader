# `analog_dimmer` benchmark (sketches still to be written)

Planned submissions for `plans/analog_dimmer.json` (handout: `handouts/analog_dimmer.md`).
Each folder `X/` needs `X/X.ino`. Don't name the bug in the sketch (no "Planted bug" or
"Scenario:" comments: `test_scenario_sketch_links_exist` rejects them, and the LLM must not
read the answer).

The plan sets A0 to 0.5, 1.65, 2.8 and then 1.0 V, waits 100 ms after each, and measures
D5 for 100 ms: `duty_pct` must be within 3 points of 15.2, 50, 84.8 and 30.3 %, and
`frequency_hz` must not be null (a PWM signal is present). The rig sets A0 to 0.2 V before
every reset (D71).

| Submission | Faulty | Bug | Checks that should FAIL |
|---|---|---|---|
| `correct` | no | uses `map(analogRead(A0), 0, 1023, 0, 255)` | none |
| `correct_alt_style` | no | float math (`v / 1023.0 * 255`), a different structure (e.g. a helper function) | none |
| `int_division` | yes | `val / 1023 * 255` in integers: 0 except at full scale | every check (D5 stays low: no PWM, duty `null`) |
| `assumes_12bit` | yes | divides by 4095, so the duty is about a quarter of the right value | every `duty_pct` (3.8, 12.5, 21.2, 7.6 %) |
| `inverted` | yes | writes `255 - x` | `duty_500`, `duty_2800`, `duty_1000` `duty_pct` (1.65 V gives 50 % either way) |
| `wrong_input_pin` | yes | reads A1 (floating) | most `duty_pct` checks; the exact set depends on what A1 floats to |
| `reads_once` | yes | reads A0 only in `setup()` | every `duty_pct` (stuck at the 0.2 V boot value, about 6 %) |
| `on_off_only` | yes | `digitalWrite` HIGH/LOW at a threshold instead of PWM | every check (a steady level: no PWM, duty `null`) |
| `wrong_output_pin` | yes | `analogWrite` on D6 | every check (nothing on D5) |

Notes for writing the sketches:

* Use the default 10-bit `analogRead` (0–1023 over 3.3 V) and `analogWrite` (0–255).
* No serial output, no long `delay()` in `loop()` (the handout asks for 50 ms).
* `scenarios/analog_dimmer/` simulates `correct`, `int_division` and `inverted`. They have
  no `sketch:` link yet. Once a sketch exists, add `sketch: benchmark/analog_dimmer/<name>`
  to its scenario so the feedback tests can read the code.

Once the sketches exist:

```powershell
grader batch --plan plans/analog_dimmer.json --submissions benchmark/analog_dimmer --rig serial --out out/dimmer_hw --feedback none
```
