# `thermostat` benchmark (sketches still to be written)

Planned submissions for `plans/thermostat.json` (handout: `handouts/thermostat.md`). Each
folder `X/` needs `X/X.ino`. Don't name the bug in the sketch (no "Planted bug" or
"Scenario:" comments: `test_scenario_sketch_links_exist` rejects them, and the LLM must not
read the answer).

The plan steps A0 through 1.0, 1.8, 2.1, 1.7, 1.4, 2.6 and 1.0 V (steps `start`, `mid_up`,
`on`, `mid_down`, `off`, `on_again`, `off_again`). For each, it arms a 120 ms trace of D13
(`<step>_fan`: `final_level`, `edge_count`) and a 150 ms Serial1 read at 9600 baud
(`<step>_msg`: `text` for a change, `byte_count` 0 otherwise), then sets the voltage. The
rig sets A0 to 0.2 V before every reset (D71), so a correct sketch boots with the fan off.

| Submission | Faulty | Bug | Checks that should FAIL |
|---|---|---|---|
| `correct` | no | — | none |
| `correct_alt_style` | no | state machine (`enum` state + `switch`), a different structure | none |
| `no_hysteresis` | yes | one threshold at 1.75 V | `mid_up` and `mid_down` (all three), `on` and `off` (`text`, `edge_count`) |
| `swapped_thresholds` | yes | on above 1.5 V, off below 2.0 V | from `mid_up` on, most checks; the exact set depends on the order of the two `if`s |
| `assumes_5v` | yes | converts with 5000 mV full scale (reads 1.5× too high), so it switches too early | `mid_up` (turns on at 1.8 V), `on` and `on_again` (`text`, `edge_count`), `off` and `off_again` (never turns off: it sees 2.1 and 1.5 V) |
| `prints_every_loop` | yes | prints the state on every pass of `loop()` | every `_msg` check |
| `led_inverted` | yes | LED LOW means on | every `final_level` |
| `too_slow` | yes | `delay(500)` in `loop()` | usually `on`, `off`, `on_again`, `off_again` (the change comes after the 120 ms trace); a late edge or message may also land in the next step's window |
| `raw_vs_volts` | yes | compares the raw count (0–1023) with 2.0 and 1.5 | the fan is on from boot and never turns off: `start` and `mid_up` `final_level`, every `on*` and `off*` change check |
| `wrong_text` | yes | prints `Fan on` / `Fan off` | `on`, `off`, `on_again`, `off_again` `text` |

Notes for writing the sketches:

* Use the default 10-bit `analogRead` (0–1023 over 3.3 V); the LED on D13 is the fan
  (HIGH = on); `Serial1.begin(9600)`.
* No start-up message: print only on a change of state, with `Serial1.println` (`\r\n`).
* `scenarios/thermostat/` simulates `correct`, `no_hysteresis` and `prints_every_loop`.
  They have no `sketch:` link yet. Once a sketch exists, add
  `sketch: benchmark/thermostat/<name>` to its scenario so the feedback tests can read the
  code.

Once the sketches exist:

```powershell
grader batch --plan plans/thermostat.json --submissions benchmark/thermostat --rig serial --out out/thermo_hw --feedback none
```
