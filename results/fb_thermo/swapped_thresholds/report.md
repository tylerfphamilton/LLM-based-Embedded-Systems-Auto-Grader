# Autograder report: thermostat_opus

**Submission:** `swapped_thresholds`  
**Result: 11 of 17 checks passed** · 6 failed · 0 borderline · 0 could not be measured

> Thermostat with hysteresis: the DAC drives the sensor voltage on A0. The plan checks that the fan LED on D13 turns on above 2.0 V, turns off below 1.5 V and keeps its state in between, and that each change prints exactly one FAN ON / FAN OFF line on Serial1 at 9600 baud within 100 ms.

| Requirement | Quantity | Expected | Measured | Verdict |
|---|---|---|---|---|
| Nothing is printed on Serial1 at start-up while the voltage stays low. | `byte_count` | = 0 | 0 | ✅ PASS |
| The fan LED on D13 is off after reset. | `final_level` | = 0 | 0 | ✅ PASS |
| The fan LED on D13 is off after reset. | `edge_count` | = 0 | 0 | ✅ PASS |
| Rising to 1.75 V (between the thresholds) from below prints nothing. | `byte_count` | = 0 | 478 | ❌ FAIL |
| Between 1.5 V and 2.0 V, coming from below, the fan stays off. | `final_level` | = 0 | 0 | ✅ PASS |
| Between 1.5 V and 2.0 V, coming from below, the fan stays off. | `edge_count` | = 0 | 66 | ❌ FAIL |
| Rising above 2.0 V prints FAN ON exactly once and nothing more. | `text` | matches /^FAN ON\\r?\\n$/ | "AN OFF\\r\\nFAN ON\\r\\n" | ❌ FAIL |
| Rising above 2.0 V prints FAN ON exactly once and nothing more. | `framing_errors` | = 0 | 0 | ✅ PASS |
| The fan LED turns on within 100 ms when the voltage rises above 2.0 V. | `final_level` | = 1 | 1 | ✅ PASS |
| The fan LED turns on within 100 ms when the voltage rises above 2.0 V. | `edge_count` | = 1 | 1 | ✅ PASS |
| Falling to 1.75 V (between the thresholds) from above prints nothing. | `byte_count` | = 0 | 478 | ❌ FAIL |
| Between 1.5 V and 2.0 V, coming from above, the fan stays on. | `final_level` | = 1 | 1 | ✅ PASS |
| Between 1.5 V and 2.0 V, coming from above, the fan stays on. | `edge_count` | = 0 | 66 | ❌ FAIL |
| Falling below 1.5 V prints FAN OFF exactly once and nothing more. | `text` | matches /^FAN OFF\\r?\\n$/ | "\\nFAN ON\\r\\nFAN OFF\\r\\n" | ❌ FAIL |
| Falling below 1.5 V prints FAN OFF exactly once and nothing more. | `framing_errors` | = 0 | 0 | ✅ PASS |
| The fan LED turns off within 100 ms when the voltage falls below 1.5 V. | `final_level` | = 0 | 0 | ✅ PASS |
| The fan LED turns off within 100 ms when the voltage falls below 1.5 V. | `edge_count` | = 1 | 1 | ✅ PASS |

## What to fix

### ❌ Rising to 1.75 V (between the thresholds) from below prints nothing. (`byte_count`)

- **Why:** measured 478, but expected = 0
- **Feedback:** The turn-on/turn-off conditions in loop() (sketch.ino:30 and :34) use LOW\_V (1.5V) as the turn-on threshold and HIGH\_V (2.0V) as the turn-off threshold, instead of the other way around. At a mid-band voltage like 1.75V this makes the fan state oscillate every loop iteration: v \> LOW\_V is true so it turns ON, then on the next pass v \< HIGH\_V is also true so it turns OFF, repeating indefinitely, which is why so many FAN ON/FAN OFF messages and edges are seen in the supposedly 'silent' middle band. Swap which threshold is used for the 'turn on' vs 'turn off' comparison so hysteresis only switches state when leaving the band from the correct side.
- **Where to look:** swapped\_thresholds.ino:30

### ❌ Between 1.5 V and 2.0 V, coming from below, the fan stays off. (`edge_count`)

- **Why:** measured 66, but expected = 0
- **Feedback:** Same cause as *Rising to 1.75 V (between the thresholds) from below prints nothing.* (`byte_count`). Same oscillation caused by the swapped LOW\_V/HIGH\_V comparisons in loop().
- **Where to look:** swapped\_thresholds.ino:30

### ❌ Rising above 2.0 V prints FAN ON exactly once and nothing more. (`text`)

- **Why:** received "AN OFF\\r\\nFAN ON\\r\\n", but expected matches /^FAN ON\\r?\\n$/
- **Feedback:** Same cause as *Rising to 1.75 V (between the thresholds) from below prints nothing.* (`byte_count`). Because the fan keeps toggling in the mid band before the voltage ever reaches 2.0V, many extra FAN ON/FAN OFF lines are printed before the expected single 'FAN ON', so the captured text doesn't match the expected single-line pattern. This is a side effect of the same threshold-swap bug.
- **Where to look:** swapped\_thresholds.ino:30

### ❌ Falling to 1.75 V (between the thresholds) from above prints nothing. (`byte_count`)

- **Why:** measured 478, but expected = 0
- **Feedback:** Same cause as *Rising to 1.75 V (between the thresholds) from below prints nothing.* (`byte_count`). Same oscillation caused by the swapped LOW\_V/HIGH\_V comparisons in loop(), now observed while descending through the mid band.
- **Where to look:** swapped\_thresholds.ino:34

### ❌ Between 1.5 V and 2.0 V, coming from above, the fan stays on. (`edge_count`)

- **Why:** measured 66, but expected = 0
- **Feedback:** Same cause as *Rising to 1.75 V (between the thresholds) from below prints nothing.* (`byte_count`). Same oscillation caused by the swapped LOW\_V/HIGH\_V comparisons in loop().
- **Where to look:** swapped\_thresholds.ino:34

### ❌ Falling below 1.5 V prints FAN OFF exactly once and nothing more. (`text`)

- **Why:** received "\\nFAN ON\\r\\nFAN OFF\\r\\n", but expected matches /^FAN OFF\\r?\\n$/
- **Feedback:** Same cause as *Rising to 1.75 V (between the thresholds) from below prints nothing.* (`byte_count`). Extra FAN ON/FAN OFF toggling in the mid band (same threshold-swap bug) pollutes the capture before the expected single 'FAN OFF' line, so the text doesn't match the expected pattern.
- **Where to look:** swapped\_thresholds.ino:34

## Not graded automatically

- **Read A0 with analogRead() at the default 10-bit resolution and convert it to volts without a library.**: How the reading is done cannot be seen on the pins. Only the resulting thresholds are tested.
- **Comment your code, including the thresholds and the conversion to volts.**: Code comments cannot be checked electrically.

## Assumptions the grader made

- Test voltages are 1300 mV (below 1.5 V), 1750 mV (between the thresholds) and 2200 mV (above 2.0 V), each at least 200 mV from a threshold, so the Nano's ADC error of up to about 1.2% does not matter.
- The 100 ms limit is checked with a logic trace that starts when the voltage changes and lasts exactly 100 ms. The LED must have made its single change by the end of that window.
- The serial window after each change is 1000 ms long. The line must arrive once, and nothing else may follow while the voltage holds steady.
- Lines may end with \\r\\n (println) or just \\n.
- The first DAC write (1000 mV) happens right after the 1000 ms boot wait. Anything the sketch prints during setup() before then cannot be seen.
- The plan ends with A0 at 1000 mV, so the voltage is low when the next run resets the board.
