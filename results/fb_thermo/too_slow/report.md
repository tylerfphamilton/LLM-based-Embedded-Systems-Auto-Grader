# Autograder report: thermostat_opus

**Submission:** `too_slow`  
**Result: 13 of 17 checks passed** · 4 failed · 0 borderline · 0 could not be measured

> Thermostat with hysteresis: the DAC drives the sensor voltage on A0. The plan checks that the fan LED on D13 turns on above 2.0 V, turns off below 1.5 V and keeps its state in between, and that each change prints exactly one FAN ON / FAN OFF line on Serial1 at 9600 baud within 100 ms.

| Requirement | Quantity | Expected | Measured | Verdict |
|---|---|---|---|---|
| Nothing is printed on Serial1 at start-up while the voltage stays low. | `byte_count` | = 0 | 0 | ✅ PASS |
| The fan LED on D13 is off after reset. | `final_level` | = 0 | 0 | ✅ PASS |
| The fan LED on D13 is off after reset. | `edge_count` | = 0 | 0 | ✅ PASS |
| Rising to 1.75 V (between the thresholds) from below prints nothing. | `byte_count` | = 0 | 0 | ✅ PASS |
| Between 1.5 V and 2.0 V, coming from below, the fan stays off. | `final_level` | = 0 | 0 | ✅ PASS |
| Between 1.5 V and 2.0 V, coming from below, the fan stays off. | `edge_count` | = 0 | 0 | ✅ PASS |
| Rising above 2.0 V prints FAN ON exactly once and nothing more. | `text` | matches /^FAN ON\\r?\\n$/ | "FAN ON\\r\\n" | ✅ PASS |
| Rising above 2.0 V prints FAN ON exactly once and nothing more. | `framing_errors` | = 0 | 0 | ✅ PASS |
| The fan LED turns on within 100 ms when the voltage rises above 2.0 V. | `final_level` | = 1 | 0 | ❌ FAIL |
| The fan LED turns on within 100 ms when the voltage rises above 2.0 V. | `edge_count` | = 1 | 0 | ❌ FAIL |
| Falling to 1.75 V (between the thresholds) from above prints nothing. | `byte_count` | = 0 | 0 | ✅ PASS |
| Between 1.5 V and 2.0 V, coming from above, the fan stays on. | `final_level` | = 1 | 1 | ✅ PASS |
| Between 1.5 V and 2.0 V, coming from above, the fan stays on. | `edge_count` | = 0 | 0 | ✅ PASS |
| Falling below 1.5 V prints FAN OFF exactly once and nothing more. | `text` | matches /^FAN OFF\\r?\\n$/ | "FAN OFF\\r\\n" | ✅ PASS |
| Falling below 1.5 V prints FAN OFF exactly once and nothing more. | `framing_errors` | = 0 | 0 | ✅ PASS |
| The fan LED turns off within 100 ms when the voltage falls below 1.5 V. | `final_level` | = 0 | 1 | ❌ FAIL |
| The fan LED turns off within 100 ms when the voltage falls below 1.5 V. | `edge_count` | = 1 | 0 | ❌ FAIL |

## What to fix

### ❌ The fan LED turns on within 100 ms when the voltage rises above 2.0 V. (`final_level`)

- **Why:** measured 0, but expected = 1
- **Feedback:** The loop only samples the sensor and updates the fan state once every SAMPLE\_MS = 500 ms (see line 19, and the delay(SAMPLE\_MS) call at line 42), because the code blocks with delay() between samples. Since the test checks the LED state within 100 ms of the voltage change, the loop simply hasn't woken up yet to read the new voltage and react, so the LED is still off. Investigate by reducing or removing the delay-based sampling (e.g. use millis() timing instead of delay()) so the loop can react within the 100 ms window.
- **Where to look:** too\_slow.ino:42

### ❌ The fan LED turns on within 100 ms when the voltage rises above 2.0 V. (`edge_count`)

- **Why:** measured 0, but expected = 1
- **Feedback:** Same cause as *The fan LED turns on within 100 ms when the voltage rises above 2.0 V.* (`final_level`). Same cause: the 500 ms delay() in loop() means no edge is generated within the 100 ms trace window.
- **Where to look:** too\_slow.ino:42

### ❌ The fan LED turns off within 100 ms when the voltage falls below 1.5 V. (`final_level`)

- **Why:** measured 1, but expected = 0
- **Feedback:** Same cause as *The fan LED turns on within 100 ms when the voltage rises above 2.0 V.* (`final_level`). Same cause: the 500 ms delay() in loop() prevents the fan-off transition from being observed within the 100 ms window, so the LED is still reported as on.
- **Where to look:** too\_slow.ino:42

### ❌ The fan LED turns off within 100 ms when the voltage falls below 1.5 V. (`edge_count`)

- **Why:** measured 0, but expected = 1
- **Feedback:** Same cause as *The fan LED turns on within 100 ms when the voltage rises above 2.0 V.* (`final_level`). Same cause: the 500 ms delay() in loop() means no falling edge is captured within the 100 ms trace window.
- **Where to look:** too\_slow.ino:42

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
