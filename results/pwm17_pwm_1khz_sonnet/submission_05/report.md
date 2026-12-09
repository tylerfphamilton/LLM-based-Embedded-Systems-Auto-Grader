# Autograder report: pwm_1khz_sonnet

**Submission:** `submission_05`  
**Result: 0 of 3 checks passed** · 3 failed · 0 borderline · 0 could not be measured

> Checks that D5 outputs a 1 kHz, 25 % duty square wave that starts on its own after reset.

| Requirement | Quantity | Expected | Measured | Verdict |
|---|---|---|---|---|
| D5 outputs 1 kHz with 25 % duty cycle, started on its own after reset | `frequency_hz` | ≈ 1000 Hz ± 2% | no value (null) | ❌ FAIL |
| D5 outputs 1 kHz with 25 % duty cycle, started on its own after reset | `duty_pct` | ≈ 25% ± 1 pt | no value (null) | ❌ FAIL |
| The signal is stable: about 100 rising edges in 100 ms | `edge_count` | 98 – 102 | 0 | ❌ FAIL |

## What to fix

### ❌ D5 outputs 1 kHz with 25 % duty cycle, started on its own after reset (`frequency_hz`)

- **Why:** nothing was measured for 'frequency\_hz' (null, e.g. no signal or no response); expected ≈ 1000 Hz ± 2%
- **Feedback:** _Detailed feedback is not available yet._

### ❌ D5 outputs 1 kHz with 25 % duty cycle, started on its own after reset (`duty_pct`)

- **Why:** nothing was measured for 'duty\_pct' (null, e.g. no signal or no response); expected ≈ 25% ± 1 pt
- **Feedback:** _Detailed feedback is not available yet._

### ❌ The signal is stable: about 100 rising edges in 100 ms (`edge_count`)

- **Why:** measured 0, but expected 98 – 102
- **Feedback:** _Detailed feedback is not available yet._

## Not graded automatically

- **Use a hardware timer / PWM peripheral (no delay() loops or analogWrite())**: Cannot be observed electrically; checked by TAs at review.
- **Comment the register values and explain how they were computed**: Code comments are not observable on the pins.
- **No serial input or button press is needed**: Covered indirectly: the measurement runs after reset with no stimulus.

## Assumptions the grader made

- Frequency tolerance of 2 % is the default since the handout gives none.
- Duty cycle tolerance of 1 percentage point is the default since the handout gives none.
- Edge count of 98 to 102 in 100 ms allows for ±2 % frequency and window alignment.
