# Autograder report: thermostat

**Submission:** `prints_every_loop`  
**Result: 14 of 21 checks passed** · 7 failed · 0 borderline · 0 could not be measured

> A voltage on A0 stands for the temperature. The fan (LED on D13) turns on above 2.0 V and off below 1.5 V, keeping its state in between (hysteresis), is off after reset, and each change prints FAN ON or FAN OFF once on Serial1 at 9600 baud, within 100 ms.

| Requirement | Quantity | Expected | Measured | Verdict |
|---|---|---|---|---|
| Below both thresholds (1.0 V), the fan stays off after reset and nothing is printed | `byte_count` | = 0 | 145 | ❌ FAIL |
| Below both thresholds (1.0 V), the fan stays off after reset and nothing is printed | `final_level` | = 0 | 0 | ✅ PASS |
| Below both thresholds (1.0 V), the fan stays off after reset and nothing is printed | `edge_count` | = 0 | 0 | ✅ PASS |
| Between the thresholds coming from below (1.8 V), the fan stays off and nothing is printed (hysteresis) | `byte_count` | = 0 | 145 | ❌ FAIL |
| Between the thresholds coming from below (1.8 V), the fan stays off and nothing is printed (hysteresis) | `final_level` | = 0 | 0 | ✅ PASS |
| Between the thresholds coming from below (1.8 V), the fan stays off and nothing is printed (hysteresis) | `edge_count` | = 0 | 0 | ✅ PASS |
| Above 2.0 V (2.1 V), the fan turns on within 100 ms and FAN ON is printed once | `text` | matches /^FAN ON? $/ | "F\\r\\nFAN OFF\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN O" | ❌ FAIL |
| Above 2.0 V (2.1 V), the fan turns on within 100 ms and FAN ON is printed once | `final_level` | = 1 | 1 | ✅ PASS |
| Above 2.0 V (2.1 V), the fan turns on within 100 ms and FAN ON is printed once | `edge_count` | = 1 | 1 | ✅ PASS |
| Between the thresholds coming from above (1.7 V), the fan stays on and nothing is printed (hysteresis) | `byte_count` | = 0 | 145 | ❌ FAIL |
| Between the thresholds coming from above (1.7 V), the fan stays on and nothing is printed (hysteresis) | `final_level` | = 1 | 1 | ✅ PASS |
| Between the thresholds coming from above (1.7 V), the fan stays on and nothing is printed (hysteresis) | `edge_count` | = 0 | 0 | ✅ PASS |
| Below 1.5 V (1.4 V), the fan turns off within 100 ms and FAN OFF is printed once | `text` | matches /^FAN OFF? $/ | "N ON\\r\\nFAN ON\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN O" | ❌ FAIL |
| Below 1.5 V (1.4 V), the fan turns off within 100 ms and FAN OFF is printed once | `final_level` | = 0 | 0 | ✅ PASS |
| Below 1.5 V (1.4 V), the fan turns off within 100 ms and FAN OFF is printed once | `edge_count` | = 1 | 1 | ✅ PASS |
| Above 2.0 V again (2.6 V), the fan turns on again and FAN ON is printed once | `text` | matches /^FAN ON? $/ | "AN OFF\\r\\nFAN OFF\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nF" | ❌ FAIL |
| Above 2.0 V again (2.6 V), the fan turns on again and FAN ON is printed once | `final_level` | = 1 | 1 | ✅ PASS |
| Above 2.0 V again (2.6 V), the fan turns on again and FAN ON is printed once | `edge_count` | = 1 | 1 | ✅ PASS |
| Below 1.5 V again (1.0 V), the fan turns off again and FAN OFF is printed once | `text` | matches /^FAN OFF? $/ | "N ON\\r\\nFAN ON\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OF" | ❌ FAIL |
| Below 1.5 V again (1.0 V), the fan turns off again and FAN OFF is printed once | `final_level` | = 0 | 0 | ✅ PASS |
| Below 1.5 V again (1.0 V), the fan turns off again and FAN OFF is printed once | `edge_count` | = 1 | 1 | ✅ PASS |

## What to fix

### ❌ Below both thresholds (1.0 V), the fan stays off after reset and nothing is printed (`byte_count`)

- **Why:** measured 145, but expected = 0
- **Feedback:** _Detailed feedback is not available yet._

### ❌ Between the thresholds coming from below (1.8 V), the fan stays off and nothing is printed (hysteresis) (`byte_count`)

- **Why:** measured 145, but expected = 0
- **Feedback:** _Detailed feedback is not available yet._

### ❌ Above 2.0 V (2.1 V), the fan turns on within 100 ms and FAN ON is printed once (`text`)

- **Why:** received "F\\r\\nFAN OFF\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN O", but expected matches /^FAN ON? $/
- **Feedback:** _Detailed feedback is not available yet._

### ❌ Between the thresholds coming from above (1.7 V), the fan stays on and nothing is printed (hysteresis) (`byte_count`)

- **Why:** measured 145, but expected = 0
- **Feedback:** _Detailed feedback is not available yet._

### ❌ Below 1.5 V (1.4 V), the fan turns off within 100 ms and FAN OFF is printed once (`text`)

- **Why:** received "N ON\\r\\nFAN ON\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN O", but expected matches /^FAN OFF? $/
- **Feedback:** _Detailed feedback is not available yet._

### ❌ Above 2.0 V again (2.6 V), the fan turns on again and FAN ON is printed once (`text`)

- **Why:** received "AN OFF\\r\\nFAN OFF\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nF", but expected matches /^FAN ON? $/
- **Feedback:** _Detailed feedback is not available yet._

### ❌ Below 1.5 V again (1.0 V), the fan turns off again and FAN OFF is printed once (`text`)

- **Why:** received "N ON\\r\\nFAN ON\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OF", but expected matches /^FAN OFF? $/
- **Feedback:** _Detailed feedback is not available yet._

## Not graded automatically

- **Read A0 with analogRead(), not a library**: Not observable electrically
- **Code is commented, including the thresholds and the reading-to-volts conversion**: Not observable electrically

## Assumptions the grader made

- Thresholds are tested at least 100 mV away on each side (2.1 V and 2.6 V above 2.0 V; 1.4 V and 1.0 V below 1.5 V), never at the threshold: the Nano's analogRead reads up to about 1.2 % high (D70)
- The hysteresis band is checked from both directions at 1.8 V (from below, fan stays off) and 1.7 V (from above, fan stays on), each 200 mV from both thresholds
- The rig sets A0 to 200 mV before every reset (D71), so the sketch boots well below both thresholds with the fan off
- Each change is one concurrent group armed before the voltage changes: the LED is traced for 120 ms (the handout's 100 ms plus margin) and Serial1 is read for 150 ms
- 'Nothing printed' means no bytes at all in the 150 ms window; a message is exactly one line, ending in   with an optional 
- Exactly one LED edge per change (edge\_count 1) also catches a fan that flickers or switches twice
