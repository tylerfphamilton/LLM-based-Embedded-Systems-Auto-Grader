# Autograder report: analog_dimmer_sonnet

**Submission:** `wrong_output_pin`  
**Result: 0 of 4 checks passed** · 4 failed · 0 borderline · 0 could not be measured

> Set A0 with the DAC at several voltages and check that the PWM duty cycle on D5 is proportional to A0/3.3 V within ±3 points, and that it follows a change within 50 ms.

| Requirement | Quantity | Expected | Measured | Verdict |
|---|---|---|---|---|
| At 0.2 V on A0 the duty cycle is about 6 % (A0 / 3.3 V). | `duty_pct` | ≈ 6.06% ± 3 pt | no value (null) | ❌ FAIL |
| At 1.65 V on A0 the duty cycle is about 50 %, reached within 50 ms of the change. | `duty_pct` | ≈ 50% ± 3 pt | no value (null) | ❌ FAIL |
| At 3.1 V on A0 the duty cycle is about 94 %, reached within 50 ms of the change. | `duty_pct` | ≈ 93.94% ± 3 pt | no value (null) | ❌ FAIL |
| When the voltage drops to 0.8 V the duty cycle follows down to about 24 % within 50 ms. | `duty_pct` | ≈ 24.24% ± 3 pt | no value (null) | ❌ FAIL |

## What to fix

### ❌ At 0.2 V on A0 the duty cycle is about 6 % (A0 / 3.3 V). (`duty_pct`)

- **Why:** nothing was measured for 'duty\_pct' (null, e.g. no signal or no response); expected ≈ 6.06% ± 3 pt
- **Feedback:** _Detailed feedback is not available yet._

### ❌ At 1.65 V on A0 the duty cycle is about 50 %, reached within 50 ms of the change. (`duty_pct`)

- **Why:** nothing was measured for 'duty\_pct' (null, e.g. no signal or no response); expected ≈ 50% ± 3 pt
- **Feedback:** _Detailed feedback is not available yet._

### ❌ At 3.1 V on A0 the duty cycle is about 94 %, reached within 50 ms of the change. (`duty_pct`)

- **Why:** nothing was measured for 'duty\_pct' (null, e.g. no signal or no response); expected ≈ 93.94% ± 3 pt
- **Feedback:** _Detailed feedback is not available yet._

### ❌ When the voltage drops to 0.8 V the duty cycle follows down to about 24 % within 50 ms. (`duty_pct`)

- **Why:** nothing was measured for 'duty\_pct' (null, e.g. no signal or no response); expected ≈ 24.24% ± 3 pt
- **Feedback:** _Detailed feedback is not available yet._

## Not graded automatically

- **Use analogRead() with the default 10-bit resolution, no library**: Not observable electrically; only the resulting duty cycle is graded.
- **PWM frequency is whatever analogWrite() produces**: The handout says the frequency is not graded.
- **No serial output is needed**: No serial pin is part of this lab's wiring to check.
- **Comment your code, including the conversion**: Comments cannot be observed electrically.

## Assumptions the grader made

- The handout's ±3 percentage points tolerance is used on every duty cycle check.
- The DAC only outputs 200-3100 mV, so 0 V and 3.3 V are checked at 0.2 V and 3.1 V with the expected duty computed as mV/3300.
- The 50 ms response requirement is checked by waiting 50 ms after each voltage change before measuring (the rig's minimum wait).
- The measurement window is 100 ms, covering many PWM periods at the Nano's default analogWrite frequency.
