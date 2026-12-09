# Autograder report: analog_dimmer

**Submission:** `wrong_output_pin`  
**Result: 0 of 8 checks passed** · 8 failed · 0 borderline · 0 could not be measured

> The voltage on A0 (0-3.3 V) sets the PWM duty cycle of an LED on D5 with analogWrite: proportional, 0 V -> 0 %, 3.3 V -> 100 %, within 3 percentage points, following a change within 50 ms.

| Requirement | Quantity | Expected | Measured | Verdict |
|---|---|---|---|---|
| At 0.5 V on A0, D5 outputs PWM with a 15.2 % duty cycle (proportional to the voltage) | `duty_pct` | ≈ 15.2% ± 3 pt | no value (null) | ❌ FAIL |
| At 0.5 V on A0, D5 outputs PWM with a 15.2 % duty cycle (proportional to the voltage) | `frequency_hz` | any value (not null) | no value (null) | ❌ FAIL |
| At 1.65 V on A0, D5 outputs PWM with a 50 % duty cycle (proportional to the voltage) | `duty_pct` | ≈ 50% ± 3 pt | no value (null) | ❌ FAIL |
| At 1.65 V on A0, D5 outputs PWM with a 50 % duty cycle (proportional to the voltage) | `frequency_hz` | any value (not null) | no value (null) | ❌ FAIL |
| At 2.8 V on A0, D5 outputs PWM with an 84.8 % duty cycle (proportional to the voltage) | `duty_pct` | ≈ 84.8% ± 3 pt | no value (null) | ❌ FAIL |
| At 2.8 V on A0, D5 outputs PWM with an 84.8 % duty cycle (proportional to the voltage) | `frequency_hz` | any value (not null) | no value (null) | ❌ FAIL |
| Back down at 1.0 V on A0, the duty cycle follows the voltage down to 30.3 % | `duty_pct` | ≈ 30.3% ± 3 pt | no value (null) | ❌ FAIL |
| Back down at 1.0 V on A0, the duty cycle follows the voltage down to 30.3 % | `frequency_hz` | any value (not null) | no value (null) | ❌ FAIL |

## What to fix

### ❌ At 0.5 V on A0, D5 outputs PWM with a 15.2 % duty cycle (proportional to the voltage) (`duty_pct`)

- **Why:** nothing was measured for 'duty\_pct' (null, e.g. no signal or no response); expected ≈ 15.2% ± 3 pt
- **Feedback:** _Detailed feedback is not available yet._

### ❌ At 0.5 V on A0, D5 outputs PWM with a 15.2 % duty cycle (proportional to the voltage) (`frequency_hz`)

- **Why:** measured no value (null), but expected any value (not null)
- **Feedback:** _Detailed feedback is not available yet._

### ❌ At 1.65 V on A0, D5 outputs PWM with a 50 % duty cycle (proportional to the voltage) (`duty_pct`)

- **Why:** nothing was measured for 'duty\_pct' (null, e.g. no signal or no response); expected ≈ 50% ± 3 pt
- **Feedback:** _Detailed feedback is not available yet._

### ❌ At 1.65 V on A0, D5 outputs PWM with a 50 % duty cycle (proportional to the voltage) (`frequency_hz`)

- **Why:** measured no value (null), but expected any value (not null)
- **Feedback:** _Detailed feedback is not available yet._

### ❌ At 2.8 V on A0, D5 outputs PWM with an 84.8 % duty cycle (proportional to the voltage) (`duty_pct`)

- **Why:** nothing was measured for 'duty\_pct' (null, e.g. no signal or no response); expected ≈ 84.8% ± 3 pt
- **Feedback:** _Detailed feedback is not available yet._

### ❌ At 2.8 V on A0, D5 outputs PWM with an 84.8 % duty cycle (proportional to the voltage) (`frequency_hz`)

- **Why:** measured no value (null), but expected any value (not null)
- **Feedback:** _Detailed feedback is not available yet._

### ❌ Back down at 1.0 V on A0, the duty cycle follows the voltage down to 30.3 % (`duty_pct`)

- **Why:** nothing was measured for 'duty\_pct' (null, e.g. no signal or no response); expected ≈ 30.3% ± 3 pt
- **Feedback:** _Detailed feedback is not available yet._

### ❌ Back down at 1.0 V on A0, the duty cycle follows the voltage down to 30.3 % (`frequency_hz`)

- **Why:** measured no value (null), but expected any value (not null)
- **Feedback:** _Detailed feedback is not available yet._

## Not graded automatically

- **Read A0 with analogRead(), not a library**: Not observable electrically
- **Code is commented, including the reading-to-duty conversion**: Not observable electrically
- **The duty cycle follows a change within 50 ms**: Checked only loosely: each measurement starts 100 ms after the voltage changes (the analog rules ask for at least 50 ms of settling), so a sketch slower than 50 ms but faster than 100 ms still passes

## Assumptions the grader made

- The expected duty cycle is the voltage / 3.3 V x 100 %: 0.5 V -\> 15.2 %, 1.65 V -\> 50 %, 2.8 V -\> 84.8 %, 1.0 V -\> 30.3 %
- Tolerance is the handout's 3 percentage points; this also covers the Nano's analogRead reading up to about 1.2 % high (D70)
- The PWM frequency is not checked: the handout doesn't give one, and analogWrite's core chooses it. Only that a PWM signal is present (frequency\_hz is not null)
- The test voltages stay within 200-3100 mV, the range the rig's DAC can output, so 0 % and 100 % are not measured directly
- The last step comes back down from 2.8 V to 1.0 V, so a sketch that reads A0 only once or only ever increases the duty fails it
