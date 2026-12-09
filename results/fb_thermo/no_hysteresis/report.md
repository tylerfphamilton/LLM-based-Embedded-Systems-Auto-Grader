# Autograder report: thermostat_opus

**Submission:** `no_hysteresis`  
**Result: 12 of 17 checks passed** · 5 failed · 0 borderline · 0 could not be measured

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
| Falling below 1.5 V prints FAN OFF exactly once and nothing more. | `text` | matches /^FAN OFF\\r?\\n$/ | "FAN OFF\\r\\n" | ✅ PASS |
| Falling below 1.5 V prints FAN OFF exactly once and nothing more. | `framing_errors` | = 0 | 0 | ✅ PASS |
| The fan LED turns off within 100 ms when the voltage falls below 1.5 V. | `final_level` | = 0 | 0 | ✅ PASS |
| The fan LED turns off within 100 ms when the voltage falls below 1.5 V. | `edge_count` | = 1 | 1 | ✅ PASS |

## What to fix

### ❌ Rising to 1.75 V (between the thresholds) from below prints nothing. (`byte_count`)

- **Why:** measured 8, but expected = 0
- **Feedback:** The code uses a single comparison 'v \> SWITCH\_V' with SWITCH\_V = 1.75 (line 13, used at line 25) instead of two separate thresholds (2.0 V to turn on, 1.5 V to turn off) with a held state in between. So as soon as the voltage crosses 1.75 V while rising, 'shouldBeOn' flips and a message is printed, even though it is still well below the 2.0 V 'turn on' limit. Replace the single SWITCH\_V constant with two constants (e.g. ON\_V=2.0, OFF\_V=1.5) and only change 'fan' when v exceeds ON\_V or drops below OFF\_V.
- **Where to look:** no\_hysteresis.ino:13

### ❌ Between 1.5 V and 2.0 V, coming from below, the fan stays off. (`final_level`)

- **Why:** measured 1, but expected = 0
- **Feedback:** Same cause as *Rising to 1.75 V (between the thresholds) from below prints nothing.* (`byte_count`). Same single-threshold bug: crossing 1.75 V turns the fan on even though the voltage is still under the 2.0 V 'on' limit required by the hysteresis spec.
- **Where to look:** no\_hysteresis.ino:25

### ❌ Between 1.5 V and 2.0 V, coming from below, the fan stays off. (`edge_count`)

- **Why:** measured 1, but expected = 0
- **Feedback:** Same cause as *Rising to 1.75 V (between the thresholds) from below prints nothing.* (`byte_count`). Same single-threshold bug causes an unwanted LOW-to-HIGH edge on D13 at 1.75 V instead of staying off until 2.0 V.
- **Where to look:** no\_hysteresis.ino:29

### ❌ Rising above 2.0 V prints FAN ON exactly once and nothing more. (`text`)

- **Why:** received "", but expected matches /^FAN ON\\r?\\n$/
- **Feedback:** Same cause as *Rising to 1.75 V (between the thresholds) from below prints nothing.* (`byte_count`). Because the fan already turned on earlier when the voltage merely passed 1.75 V (see the single-threshold bug on line 13/25), by the time this test raises the voltage above 2.0 V 'fan' is already true, so the 'if (shouldBeOn != fan)' guard on line 27 is false and no new 'FAN ON' line is printed.
- **Where to look:** no\_hysteresis.ino:27

### ❌ The fan LED turns on within 100 ms when the voltage rises above 2.0 V. (`edge_count`)

- **Why:** measured 0, but expected = 1
- **Feedback:** Same cause as *Rising to 1.75 V (between the thresholds) from below prints nothing.* (`byte_count`). Same root cause: the LED was already switched HIGH during the earlier mid-range step (crossing 1.75 V), so no new rising edge occurs when the voltage is raised above 2.0 V in this test window.
- **Where to look:** no\_hysteresis.ino:29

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
