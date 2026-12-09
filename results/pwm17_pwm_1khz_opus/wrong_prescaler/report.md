# Autograder report: pwm_1khz_opus

**Submission:** `wrong_prescaler`  
**Result: 2 of 3 checks passed** · 1 failed · 0 borderline · 0 could not be measured

> Checks that a 1 kHz, 25 % duty square wave appears on D5 by itself after reset, without any serial input or button press.

| Requirement | Quantity | Expected | Measured | Verdict |
|---|---|---|---|---|
| After reset, a signal appears on D5 by itself, without any serial input or button press. | `frequency_hz` | any value (not null) | 504.78 Hz | ✅ PASS |
| The signal on D5 has a frequency of 1 kHz and a duty cycle of 25 %. | `frequency_hz` | ≈ 1000 Hz ± 2% | 504.71 Hz | ❌ FAIL |
| The signal on D5 has a frequency of 1 kHz and a duty cycle of 25 %. | `duty_pct` | ≈ 25% ± 1 pt | 25% | ✅ PASS |

## What to fix

### ❌ The signal on D5 has a frequency of 1 kHz and a duty cycle of 25 %. (`frequency_hz`)

- **Why:** measured 504.71 Hz, but expected ≈ 1000 Hz ± 2%
- **Feedback:** _Detailed feedback is not available yet._

## Not graded automatically

- **Use one of the nRF52840's hardware timers / PWM peripherals, not loop()-based toggling with delay()/delayMicroseconds() or analogWrite().**: The pin shows the same signal whichever way it is made, so this is checked at the TA code review.
- **Comment the register values or constants you chose and explain how you computed them.**: Comments and code style can't be seen on the pins. They are checked at the TA review.
- **Submit a single sketch folder with the .ino file and any .cpp/.h files it uses.**: This is about how you hand in the files, which the test rig can't measure.

## Assumptions the grader made

- The handout gives no frequency tolerance, so the default of ±2 % is used (980–1020 Hz).
- The handout gives no duty-cycle tolerance, so the default of ±1 percentage point is used (24–26 %).
- Measuring starts 1000 ms after reset because the Nano needs about 0.5 s to boot before setup() runs. 'Shortly after reset' is read as within that time.
- A 200 ms window (about 200 periods) is long enough to average the frequency and duty cycle.
