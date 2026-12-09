# Autograder report: thermostat_opus

**Submission:** `assumes_5v`  
**Result: 9 of 17 checks passed** · 8 failed · 0 borderline · 0 could not be measured

> Thermostat with hysteresis: the DAC drives the sensor voltage on A0. The plan checks that the fan LED on D13 turns on above 2.0 V, turns off below 1.5 V and keeps its state in between, and that each change prints exactly one FAN ON / FAN OFF line on Serial1 at 9600 baud within 100 ms.

| Requirement | Quantity | Expected | Measured | Verdict |
|---|---|---|---|---|
| Nothing is printed on Serial1 at start-up while the voltage stays low. | `byte_count` | = 0 | 0 | ✅ PASS |
| The fan LED on D13 is off after reset. | `final_level` | = 0 | 0 | ✅ PASS |
| The fan LED on D13 is off after reset. | `edge_count` | = 0 | 0 | ✅ PASS |
| Rising to 1.75 V (between the thresholds) from below prints nothing. | `byte_count` | = 0 | 8 | ❌ FAIL |
| Between 1.5 V and 2.0 V, coming from below, the fan stays off. | `final_level` | = 0 | 1 | ❌ FAIL |
| Between 1.5 V and 2.0 V, coming from below, the fan stays off. | `edge_count` | = 0 | 1 | ❌ FAIL |
| Rising above 2.0 V prints FAN ON exactly once and nothing more. | `text` | matches /^FAN ON\\r?\\n$/ | "" | ❌ FAIL |
| Rising above 2.0 V prints FAN ON exactly once and nothing more. | `framing_errors` | = 0 | 0 | ✅ PASS |
| The fan LED turns on within 100 ms when the voltage rises above 2.0 V. | `final_level` | = 1 | 1 | ✅ PASS |
| The fan LED turns on within 100 ms when the voltage rises above 2.0 V. | `edge_count` | = 1 | 0 | ❌ FAIL |
| Falling to 1.75 V (between the thresholds) from above prints nothing. | `byte_count` | = 0 | 0 | ✅ PASS |
| Between 1.5 V and 2.0 V, coming from above, the fan stays on. | `final_level` | = 1 | 1 | ✅ PASS |
| Between 1.5 V and 2.0 V, coming from above, the fan stays on. | `edge_count` | = 0 | 0 | ✅ PASS |
| Falling below 1.5 V prints FAN OFF exactly once and nothing more. | `text` | matches /^FAN OFF\\r?\\n$/ | "" | ❌ FAIL |
| Falling below 1.5 V prints FAN OFF exactly once and nothing more. | `framing_errors` | = 0 | 0 | ✅ PASS |
| The fan LED turns off within 100 ms when the voltage falls below 1.5 V. | `final_level` | = 0 | 1 | ❌ FAIL |
| The fan LED turns off within 100 ms when the voltage falls below 1.5 V. | `edge_count` | = 1 | 0 | ❌ FAIL |

## What to fix

### ❌ Rising to 1.75 V (between the thresholds) from below prints nothing. (`byte_count`)

- **Why:** measured 8, but expected = 0
- **Feedback:** The board's actual analog reference voltage is lower than the 5000 mV assumed by FULL\_SCALE\_MV (sketch.ino:14) used in sensorMillivolts() (sketch.ino:21). Because analogRead() scales its 0-1023 output to the real (smaller) Vref, a true 1.75 V input produces a raw count that, when multiplied by 5000/1023, is reported as well above 2000 mV, so the ON threshold is crossed prematurely and 'FAN ON' is printed even though the real voltage is still in the hysteresis band. Verify this by checking the board's actual Vref (e.g. 3.3 V) against the 5000 used in the formula.
- **Where to look:** sketch.ino:14

### ❌ Between 1.5 V and 2.0 V, coming from below, the fan stays off. (`final_level`)

- **Why:** measured 1, but expected = 0
- **Feedback:** Same cause as *Rising to 1.75 V (between the thresholds) from below prints nothing.* (`byte_count`). Same scaling error: the fan is turned on prematurely at 1.75 V because of the assumed 5000 mV full scale.
- **Where to look:** sketch.ino:14

### ❌ Between 1.5 V and 2.0 V, coming from below, the fan stays off. (`edge_count`)

- **Why:** measured 1, but expected = 0
- **Feedback:** Same cause as *Rising to 1.75 V (between the thresholds) from below prints nothing.* (`byte_count`). Same scaling error: the LED edge seen here is the premature ON transition caused by the incorrect full-scale constant.
- **Where to look:** sketch.ino:14

### ❌ Rising above 2.0 V prints FAN ON exactly once and nothing more. (`text`)

- **Why:** received "", but expected matches /^FAN ON\\r?\\n$/
- **Feedback:** Same cause as *Rising to 1.75 V (between the thresholds) from below prints nothing.* (`byte_count`). Because the fan already turned ON early during the mid-rise test (due to the scaling bug), fanIsOn is already true by the time this check raises the voltage above 2.0 V, so the \`if (!fanIsOn && mv \> ON\_MV)\` condition at sketch.ino:33 is never true again and no new 'FAN ON' message is printed.
- **Where to look:** sketch.ino:33

### ❌ The fan LED turns on within 100 ms when the voltage rises above 2.0 V. (`edge_count`)

- **Why:** measured 0, but expected = 1
- **Feedback:** Same cause as *Rising to 1.75 V (between the thresholds) from below prints nothing.* (`byte_count`). Same reason: the LED was already driven HIGH in the earlier mid-rise step, so no new rising edge occurs during this test window.
- **Where to look:** sketch.ino:35

### ❌ Falling below 1.5 V prints FAN OFF exactly once and nothing more. (`text`)

- **Why:** received "", but expected matches /^FAN OFF\\r?\\n$/
- **Feedback:** Same cause as *Rising to 1.75 V (between the thresholds) from below prints nothing.* (`byte_count`). Because of the same scaling bug, the computed mV value never drops below OFF\_MV (1500) when the real voltage falls below 1.5 V (the inflated scaling keeps the computed value higher than actual), so the \`if (fanIsOn && mv \< OFF\_MV)\` branch at sketch.ino:38 never fires and 'FAN OFF' is never printed.
- **Where to look:** sketch.ino:38

### ❌ The fan LED turns off within 100 ms when the voltage falls below 1.5 V. (`final_level`)

- **Why:** measured 1, but expected = 0
- **Feedback:** Same cause as *Rising to 1.75 V (between the thresholds) from below prints nothing.* (`byte_count`). Same scaling bug prevents the computed mV from ever falling below OFF\_MV, so the fan output stays HIGH when it should turn off.
- **Where to look:** sketch.ino:38

### ❌ The fan LED turns off within 100 ms when the voltage falls below 1.5 V. (`edge_count`)

- **Why:** measured 0, but expected = 1
- **Feedback:** Same cause as *Rising to 1.75 V (between the thresholds) from below prints nothing.* (`byte_count`). Same scaling bug: no falling edge is produced because the OFF condition is never satisfied.
- **Where to look:** sketch.ino:38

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
