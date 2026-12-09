# Autograder report: thermostat_opus

**Submission:** `led_inverted`  
**Result: 12 of 17 checks passed** · 5 failed · 0 borderline · 0 could not be measured

> Thermostat with hysteresis: the DAC drives the sensor voltage on A0. The plan checks that the fan LED on D13 turns on above 2.0 V, turns off below 1.5 V and keeps its state in between, and that each change prints exactly one FAN ON / FAN OFF line on Serial1 at 9600 baud within 100 ms.

| Requirement | Quantity | Expected | Measured | Verdict |
|---|---|---|---|---|
| Nothing is printed on Serial1 at start-up while the voltage stays low. | `byte_count` | = 0 | 0 | ✅ PASS |
| The fan LED on D13 is off after reset. | `final_level` | = 0 | 1 | ❌ FAIL |
| The fan LED on D13 is off after reset. | `edge_count` | = 0 | 0 | ✅ PASS |
| Rising to 1.75 V (between the thresholds) from below prints nothing. | `byte_count` | = 0 | 0 | ✅ PASS |
| Between 1.5 V and 2.0 V, coming from below, the fan stays off. | `final_level` | = 0 | 1 | ❌ FAIL |
| Between 1.5 V and 2.0 V, coming from below, the fan stays off. | `edge_count` | = 0 | 0 | ✅ PASS |
| Rising above 2.0 V prints FAN ON exactly once and nothing more. | `text` | matches /^FAN ON\\r?\\n$/ | "FAN ON\\r\\n" | ✅ PASS |
| Rising above 2.0 V prints FAN ON exactly once and nothing more. | `framing_errors` | = 0 | 0 | ✅ PASS |
| The fan LED turns on within 100 ms when the voltage rises above 2.0 V. | `final_level` | = 1 | 0 | ❌ FAIL |
| The fan LED turns on within 100 ms when the voltage rises above 2.0 V. | `edge_count` | = 1 | 1 | ✅ PASS |
| Falling to 1.75 V (between the thresholds) from above prints nothing. | `byte_count` | = 0 | 0 | ✅ PASS |
| Between 1.5 V and 2.0 V, coming from above, the fan stays on. | `final_level` | = 1 | 0 | ❌ FAIL |
| Between 1.5 V and 2.0 V, coming from above, the fan stays on. | `edge_count` | = 0 | 0 | ✅ PASS |
| Falling below 1.5 V prints FAN OFF exactly once and nothing more. | `text` | matches /^FAN OFF\\r?\\n$/ | "FAN OFF\\r\\n" | ✅ PASS |
| Falling below 1.5 V prints FAN OFF exactly once and nothing more. | `framing_errors` | = 0 | 0 | ✅ PASS |
| The fan LED turns off within 100 ms when the voltage falls below 1.5 V. | `final_level` | = 0 | 1 | ❌ FAIL |
| The fan LED turns off within 100 ms when the voltage falls below 1.5 V. | `edge_count` | = 1 | 1 | ✅ PASS |

## What to fix

### ❌ The fan LED on D13 is off after reset. (`final_level`)

- **Why:** measured 1, but expected = 0
- **Feedback:** The checker reads the raw digital level on D13 and expects HIGH=on/LOW=off, but the code defines LED\_LIT = LOW and LED\_DARK = HIGH (lines 13-14) to match the on-board LED's active-low wiring. This inverts every level the checker sees: at reset digitalWrite(ledPin, LED\_DARK) drives the pin HIGH, which the grader reads as '1' even though the code intends it as 'off'. Check the LED\_LIT/LED\_DARK definitions and either drive the pin directly with HIGH=on, LOW=off, or confirm with the grader what polarity it expects on D13.
- **Where to look:** led\_inverted.ino:13

### ❌ Between 1.5 V and 2.0 V, coming from below, the fan stays off. (`final_level`)

- **Why:** measured 1, but expected = 0
- **Feedback:** Same cause as *The fan LED on D13 is off after reset.* (`final_level`). Same inverted LED\_LIT/LED\_DARK mapping as the reset-state check: the pin is HIGH (meaning 'off' in the code's own logic) but the checker reads that HIGH as level 1, expecting 0.
- **Where to look:** led\_inverted.ino:13

### ❌ The fan LED turns on within 100 ms when the voltage rises above 2.0 V. (`final_level`)

- **Why:** measured 0, but expected = 1
- **Feedback:** Same cause as *The fan LED on D13 is off after reset.* (`final_level`). Same inverted LED\_LIT/LED\_DARK mapping: turning the fan on drives the pin LOW (line 30, LED\_LIT = LOW), so the checker reads level 0 even though the code logically means 'on'.
- **Where to look:** led\_inverted.ino:30

### ❌ Between 1.5 V and 2.0 V, coming from above, the fan stays on. (`final_level`)

- **Why:** measured 0, but expected = 1
- **Feedback:** Same cause as *The fan LED on D13 is off after reset.* (`final_level`). Same inverted LED\_LIT/LED\_DARK mapping: the fan stays on (pin held LOW), which the checker reads as level 0 instead of the expected 1.
- **Where to look:** led\_inverted.ino:13

### ❌ The fan LED turns off within 100 ms when the voltage falls below 1.5 V. (`final_level`)

- **Why:** measured 1, but expected = 0
- **Feedback:** Same cause as *The fan LED on D13 is off after reset.* (`final_level`). Same inverted LED\_LIT/LED\_DARK mapping: turning the fan off drives the pin HIGH (line 34, LED\_DARK = HIGH), so the checker reads level 1 even though the code means 'off'.
- **Where to look:** led\_inverted.ino:34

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
