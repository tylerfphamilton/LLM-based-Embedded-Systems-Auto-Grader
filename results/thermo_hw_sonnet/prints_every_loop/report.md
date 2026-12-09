# Autograder report: thermostat_sonnet

**Submission:** `prints_every_loop`  
**Result: 16 of 23 checks passed** · 7 failed · 0 borderline · 0 could not be measured

> Thermostat with hysteresis: LED on D13 follows A0 (on above 2.0 V, off below 1.5 V, hold in between) and Serial1 reports each change once at 9600 baud.

| Requirement | Quantity | Expected | Measured | Verdict |
|---|---|---|---|---|
| Nothing is printed on Serial1 when the voltage is low after reset | `byte_count` | = 0 | 291 | ❌ FAIL |
| The fan (LED) is off at low voltage after reset and does not toggle | `final_level` | = 0 | 0 | ✅ PASS |
| The fan (LED) is off at low voltage after reset and does not toggle | `edge_count` | = 0 | 0 | ✅ PASS |
| Between 1.5 V and 2.0 V, coming from below, the fan stays off | `final_level` | = 0 | 0 | ✅ PASS |
| Between 1.5 V and 2.0 V, coming from below, the fan stays off | `edge_count` | = 0 | 0 | ✅ PASS |
| No message is printed while the fan stays off in the hysteresis band | `byte_count` | = 0 | 389 | ❌ FAIL |
| The LED turns on within 100 ms when the voltage rises above 2.0 V | `final_level` | = 1 | 1 | ✅ PASS |
| The LED turns on within 100 ms when the voltage rises above 2.0 V | `edge_count` | = 1 | 1 | ✅ PASS |
| FAN ON is printed once on its own line within 100 ms of the rise | `text` | matches /^FAN ON\\r?\\n$/ | "OFF\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON" | ❌ FAIL |
| FAN ON is printed once on its own line within 100 ms of the rise | `framing_errors` | = 0 | 0 | ✅ PASS |
| The fan stays on while the voltage stays high | `final_level` | = 1 | 1 | ✅ PASS |
| The fan stays on while the voltage stays high | `edge_count` | = 0 | 0 | ✅ PASS |
| Nothing more is printed while the state doesn't change | `byte_count` | = 0 | 487 | ❌ FAIL |
| Between 1.5 V and 2.0 V, coming from above, the fan stays on | `final_level` | = 1 | 1 | ✅ PASS |
| Between 1.5 V and 2.0 V, coming from above, the fan stays on | `edge_count` | = 0 | 0 | ✅ PASS |
| No message is printed while the fan stays on in the hysteresis band | `byte_count` | = 0 | 390 | ❌ FAIL |
| The LED turns off within 100 ms when the voltage falls below 1.5 V | `final_level` | = 0 | 0 | ✅ PASS |
| The LED turns off within 100 ms when the voltage falls below 1.5 V | `edge_count` | = 1 | 1 | ✅ PASS |
| FAN OFF is printed once on its own line within 100 ms of the fall | `text` | matches /^FAN OFF\\r?\\n$/ | "FAN ON\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nF" | ❌ FAIL |
| FAN OFF is printed once on its own line within 100 ms of the fall | `framing_errors` | = 0 | 0 | ✅ PASS |
| The fan stays off while the voltage stays low | `final_level` | = 0 | 0 | ✅ PASS |
| The fan stays off while the voltage stays low | `edge_count` | = 0 | 0 | ✅ PASS |
| Nothing more is printed after FAN OFF | `byte_count` | = 0 | 487 | ❌ FAIL |

## What to fix

### ❌ Nothing is printed on Serial1 when the voltage is low after reset (`byte_count`)

- **Why:** measured 291, but expected = 0
- **Feedback:** _Detailed feedback is not available yet._

### ❌ No message is printed while the fan stays off in the hysteresis band (`byte_count`)

- **Why:** measured 389, but expected = 0
- **Feedback:** _Detailed feedback is not available yet._

### ❌ FAN ON is printed once on its own line within 100 ms of the rise (`text`)

- **Why:** received "OFF\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON\\r\\nFAN ON", but expected matches /^FAN ON\\r?\\n$/
- **Feedback:** _Detailed feedback is not available yet._

### ❌ Nothing more is printed while the state doesn't change (`byte_count`)

- **Why:** measured 487, but expected = 0
- **Feedback:** _Detailed feedback is not available yet._

### ❌ No message is printed while the fan stays on in the hysteresis band (`byte_count`)

- **Why:** measured 390, but expected = 0
- **Feedback:** _Detailed feedback is not available yet._

### ❌ FAN OFF is printed once on its own line within 100 ms of the fall (`text`)

- **Why:** received "FAN ON\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nFAN OFF\\r\\nF", but expected matches /^FAN OFF\\r?\\n$/
- **Feedback:** _Detailed feedback is not available yet._

### ❌ Nothing more is printed after FAN OFF (`byte_count`)

- **Why:** measured 487, but expected = 0
- **Feedback:** _Detailed feedback is not available yet._

## Not graded automatically

- **Read A0 with analogRead() and don't use a library**: Code structure cannot be observed electrically.
- **Comment your code, including thresholds and conversion to volts**: Comments cannot be observed electrically.
- **Print nothing at start-up**: Start-up output happens while the board is still booting after reset; only silence after boot is checked.

## Assumptions the grader made

- No tolerance is needed for the numeric limits: the 100 ms response time is checked with a 100 ms window, and the thresholds are tested at least 150 mV away from them.
- A 100 ms measurement window starting just before the voltage step is used to check the 100 ms response limit.
- Start-up output happens during boot wait, so it cannot be observed; only silence after boot is checked.
- Serial1 lines may end in LF or CRLF, so the text match accepts both.
- Test voltages: 1000 mV (clearly low), 1350 mV (150 mV below 1.5 V), 1750 mV (between), 2150 mV (150 mV above 2.0 V).
- Steady-state checks re-apply the same DAC voltage as a harmless stimulus step.
