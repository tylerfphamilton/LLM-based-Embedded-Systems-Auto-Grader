# Autograder report: pwm_1khz_sonnet

**Submission:** `broken`  
**Result: 0 of 3 checks passed** · 3 failed · 0 borderline · 0 could not be measured

> Checks that D5 outputs a 1 kHz, 25 % duty square wave that starts on its own after reset.

**Your sketch did not compile, so no checks were run.**

```

[92mUsed platform[0m     [92mVersion[0m [90mPath[0m
[93marduino:mbed_nano[0m 4.6.0   [90mC:\Users\seanh\AppData\Local\Arduino15\packages\arduino\hardware\mbed_nano\4.6.0[0m
C:\Users\seanh\embedded_autograder\LLM-based-Embedded-Systems-Auto-Grader\benchmark\pwm_1khz\broken\broken.ino:13:1: error: expected ',' or ';' before 'void'
 void setup() {
 ^~~~
Error during build: exit status 1

```

| Requirement | Quantity | Expected | Measured | Verdict |
|---|---|---|---|---|
| D5 outputs 1 kHz with 25 % duty cycle, started on its own after reset | `frequency_hz` | ≈ 1000 Hz ± 2% | no value (null) | ❌ FAIL |
| D5 outputs 1 kHz with 25 % duty cycle, started on its own after reset | `duty_pct` | ≈ 25% ± 1 pt | no value (null) | ❌ FAIL |
| The signal is stable: about 100 rising edges in 100 ms | `edge_count` | 98 – 102 | no value (null) | ❌ FAIL |

## What to fix

### ❌ D5 outputs 1 kHz with 25 % duty cycle, started on its own after reset (`frequency_hz`)

- **Why:** the sketch did not compile
- **Feedback:** _Detailed feedback is not available yet._

### ❌ D5 outputs 1 kHz with 25 % duty cycle, started on its own after reset (`duty_pct`)

- **Why:** the sketch did not compile
- **Feedback:** _Detailed feedback is not available yet._

### ❌ The signal is stable: about 100 rising edges in 100 ms (`edge_count`)

- **Why:** the sketch did not compile
- **Feedback:** _Detailed feedback is not available yet._

## Not graded automatically

- **Use a hardware timer / PWM peripheral (no delay() loops or analogWrite())**: Cannot be observed electrically; checked by TAs at review.
- **Comment the register values and explain how they were computed**: Code comments are not observable on the pins.
- **No serial input or button press is needed**: Covered indirectly: the measurement runs after reset with no stimulus.

## Assumptions the grader made

- Frequency tolerance of 2 % is the default since the handout gives none.
- Duty cycle tolerance of 1 percentage point is the default since the handout gives none.
- Edge count of 98 to 102 in 100 ms allows for ±2 % frequency and window alignment.
