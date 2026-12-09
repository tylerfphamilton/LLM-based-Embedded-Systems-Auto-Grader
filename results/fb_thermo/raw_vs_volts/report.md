# Autograder report: thermostat_opus

**Submission:** `raw_vs_volts`  
**Result: 10 of 17 checks passed** · 7 failed · 0 borderline · 0 could not be measured

> Thermostat with hysteresis: the DAC drives the sensor voltage on A0. The plan checks that the fan LED on D13 turns on above 2.0 V, turns off below 1.5 V and keeps its state in between, and that each change prints exactly one FAN ON / FAN OFF line on Serial1 at 9600 baud within 100 ms.

| Requirement | Quantity | Expected | Measured | Verdict |
|---|---|---|---|---|
| Nothing is printed on Serial1 at start-up while the voltage stays low. | `byte_count` | = 0 | 0 | ✅ PASS |
| The fan LED on D13 is off after reset. | `final_level` | = 0 | 1 | ❌ FAIL |
| The fan LED on D13 is off after reset. | `edge_count` | = 0 | 0 | ✅ PASS |
| Rising to 1.75 V (between the thresholds) from below prints nothing. | `byte_count` | = 0 | 0 | ✅ PASS |
| Between 1.5 V and 2.0 V, coming from below, the fan stays off. | `final_level` | = 0 | 1 | ❌ FAIL |
| Between 1.5 V and 2.0 V, coming from below, the fan stays off. | `edge_count` | = 0 | 0 | ✅ PASS |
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

### ❌ The fan LED on D13 is off after reset. (`final_level`)

- **Why:** measured 1, but expected = 0
- **Feedback:** In loop(), \`level\` is the raw analogRead() value (0..1023), but it is compared directly against ON\_LEVEL (2.0) and OFF\_LEVEL (1.5), which are meant to be volts. Since almost any raw ADC reading is far above 2.0, the condition \`level \> ON\_LEVEL\` on line 28 is true on the very first loop iteration, so the fan turns on immediately at reset instead of staying off. Convert \`level\` to volts (e.g. level \* 3.3 / 1023.0) before comparing it to ON\_LEVEL/OFF\_LEVEL.
- **Where to look:** raw\_vs\_volts.ino:28

### ❌ Between 1.5 V and 2.0 V, coming from below, the fan stays off. (`final_level`)

- **Why:** measured 1, but expected = 0
- **Feedback:** Same cause as *The fan LED on D13 is off after reset.* (`final_level`). Same cause: the fan is already turned on right after reset because raw ADC counts are compared to the voltage threshold 2.0 instead of a converted voltage.
- **Where to look:** raw\_vs\_volts.ino:28

### ❌ Rising above 2.0 V prints FAN ON exactly once and nothing more. (`text`)

- **Why:** received "", but expected matches /^FAN ON\\r?\\n$/
- **Feedback:** Same cause as *The fan LED on D13 is off after reset.* (`final_level`). Because the fan already switches on during the very first loop() iteration (before the trace/UART collection window is armed), the 'FAN ON' message is sent too early and is missed by this check's capture window, so nothing is observed. Same root cause as the raw/voltage comparison bug in loop().
- **Where to look:** raw\_vs\_volts.ino:31

### ❌ The fan LED turns on within 100 ms when the voltage rises above 2.0 V. (`edge_count`)

- **Why:** measured 0, but expected = 1
- **Feedback:** Same cause as *The fan LED on D13 is off after reset.* (`final_level`). Since the LED is already driven HIGH at startup (fan turns on immediately due to the raw-vs-volts bug), there is no edge left to detect when the voltage is later raised above 2.0 V — the pin was already high.
- **Where to look:** raw\_vs\_volts.ino:28

### ❌ Falling below 1.5 V prints FAN OFF exactly once and nothing more. (`text`)

- **Why:** received "", but expected matches /^FAN OFF\\r?\\n$/
- **Feedback:** Same cause as *The fan LED on D13 is off after reset.* (`final_level`). Because \`level\` (raw ADC counts) is compared to OFF\_LEVEL (1.5) without converting to volts, \`level \< OFF\_LEVEL\` on line 32 is essentially never true, so the FAN OFF branch never executes and no message is printed.
- **Where to look:** raw\_vs\_volts.ino:32

### ❌ The fan LED turns off within 100 ms when the voltage falls below 1.5 V. (`final_level`)

- **Why:** measured 1, but expected = 0
- **Feedback:** Same cause as *The fan LED on D13 is off after reset.* (`final_level`). Same cause: the OFF comparison on line 32 compares raw ADC counts to the voltage constant OFF\_LEVEL, so it is never satisfied and the LED never turns off.
- **Where to look:** raw\_vs\_volts.ino:32

### ❌ The fan LED turns off within 100 ms when the voltage falls below 1.5 V. (`edge_count`)

- **Why:** measured 0, but expected = 1
- **Feedback:** Same cause as *The fan LED on D13 is off after reset.* (`final_level`). Same cause: the falling-edge transition never fires because the OFF condition on line 32 never evaluates true due to the unconverted raw ADC value.
- **Where to look:** raw\_vs\_volts.ino:32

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
