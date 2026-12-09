# Autograder report: thermostat_opus

**Submission:** `prints_every_loop`  
**Result: 12 of 17 checks passed** · 5 failed · 0 borderline · 0 could not be measured

> Thermostat with hysteresis: the DAC drives the sensor voltage on A0. The plan checks that the fan LED on D13 turns on above 2.0 V, turns off below 1.5 V and keeps its state in between, and that each change prints exactly one FAN ON / FAN OFF line on Serial1 at 9600 baud within 100 ms.

| Requirement | Quantity | Expected | Measured | Verdict |
|---|---|---|---|---|
| Nothing is printed on Serial1 at start-up while the voltage stays low. | `byte_count` | = 0 | 485 | ❌ FAIL |
| The fan LED on D13 is off after reset. | `final_level` | = 0 | 0 | ✅ PASS |
| The fan LED on D13 is off after reset. | `edge_count` | = 0 | 0 | ✅ PASS |
| Rising to 1.75 V (between the thresholds) from below prints nothing. | `byte_count` | = 0 | 485 | ❌ FAIL |
| Between 1.5 V and 2.0 V, coming from below, the fan stays off. | `final_level` | = 0 | 0 | ✅ PASS |
| Between 1.5 V and 2.0 V, coming from below, the fan stays off. | `edge_count` | = 0 | 0 | ✅ PASS |
| Rising above 2.0 V prints FAN ON exactly once and nothing more. | `text` | matches /^FAN ON\\r?\\n$/ | "\\nFAN OFF\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFA" | ❌ FAIL |
| Rising above 2.0 V prints FAN ON exactly once and nothing more. | `framing_errors` | = 0 | 0 | ✅ PASS |
| The fan LED turns on within 100 ms when the voltage rises above 2.0 V. | `final_level` | = 1 | 1 | ✅ PASS |
| The fan LED turns on within 100 ms when the voltage rises above 2.0 V. | `edge_count` | = 1 | 1 | ✅ PASS |
| Falling to 1.75 V (between the thresholds) from above prints nothing. | `byte_count` | = 0 | 484 | ❌ FAIL |
| Between 1.5 V and 2.0 V, coming from above, the fan stays on. | `final_level` | = 1 | 1 | ✅ PASS |
| Between 1.5 V and 2.0 V, coming from above, the fan stays on. | `edge_count` | = 0 | 0 | ✅ PASS |
| Falling below 1.5 V prints FAN OFF exactly once and nothing more. | `text` | matches /^FAN OFF\\r?\\n$/ | "N ON\\r\\nFAN ON\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN" | ❌ FAIL |
| Falling below 1.5 V prints FAN OFF exactly once and nothing more. | `framing_errors` | = 0 | 0 | ✅ PASS |
| The fan LED turns off within 100 ms when the voltage falls below 1.5 V. | `final_level` | = 0 | 0 | ✅ PASS |
| The fan LED turns off within 100 ms when the voltage falls below 1.5 V. | `edge_count` | = 1 | 1 | ✅ PASS |

## What to fix

### ❌ Nothing is printed on Serial1 at start-up while the voltage stays low. (`byte_count`)

- **Why:** measured 485, but expected = 0
- **Feedback:** loop() calls Serial1.println(fanOn ? "FAN ON" : "FAN OFF") unconditionally on every pass through loop(), so it prints the current state every iteration instead of only when the state changes. The code needs to remember the previous state and only call Serial1.println when fanOn differs from that previous value.
- **Where to look:** prints\_every\_loop.ino:40

### ❌ Rising to 1.75 V (between the thresholds) from below prints nothing. (`byte_count`)

- **Why:** measured 485, but expected = 0
- **Feedback:** Same cause as *Nothing is printed on Serial1 at start-up while the voltage stays low.* (`byte_count`). Same unconditional println on every loop iteration as in the start-up case.
- **Where to look:** prints\_every\_loop.ino:40

### ❌ Rising above 2.0 V prints FAN ON exactly once and nothing more. (`text`)

- **Why:** received "\\nFAN OFF\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFA", but expected matches /^FAN ON\\r?\\n$/
- **Feedback:** Same cause as *Nothing is printed on Serial1 at start-up while the voltage stays low.* (`byte_count`). Because println runs every loop instead of only on a transition, the 'FAN ON' line is repeated many times (and is preceded by leftover 'FAN OFF' lines from before the voltage rose), instead of appearing exactly once right after crossing 2.0 V.
- **Where to look:** prints\_every\_loop.ino:40

### ❌ Falling to 1.75 V (between the thresholds) from above prints nothing. (`byte_count`)

- **Why:** measured 484, but expected = 0
- **Feedback:** Same cause as *Nothing is printed on Serial1 at start-up while the voltage stays low.* (`byte_count`). Same unconditional println on every loop iteration as in the start-up case.
- **Where to look:** prints\_every\_loop.ino:40

### ❌ Falling below 1.5 V prints FAN OFF exactly once and nothing more. (`text`)

- **Why:** received "N ON\\r\\nFAN ON\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN", but expected matches /^FAN OFF\\r?\\n$/
- **Feedback:** Same cause as *Nothing is printed on Serial1 at start-up while the voltage stays low.* (`byte_count`). Same cause: println runs every loop, so 'FAN OFF' is repeated continuously instead of being printed exactly once when the voltage falls below 1.5 V.
- **Where to look:** prints\_every\_loop.ino:40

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
