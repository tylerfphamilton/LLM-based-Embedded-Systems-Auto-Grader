# Autograder report: pwm_1khz_opus

**Submission:** `submission_03`  
**Result: 2 of 3 checks passed** · 1 failed · 0 borderline · 0 could not be measured

> Checks that a 1 kHz, 25 % duty square wave appears on D5 by itself after reset, without any serial input or button press.

| Requirement | Quantity | Expected | Measured | Verdict |
|---|---|---|---|---|
| After reset, a signal appears on D5 by itself, without any serial input or button press. | `frequency_hz` | any value (not null) | 252.48 Hz | ✅ PASS |
| The signal on D5 has a frequency of 1 kHz and a duty cycle of 25 %. | `frequency_hz` | ≈ 1000 Hz ± 2% | 252.49 Hz | ❌ FAIL |
| The signal on D5 has a frequency of 1 kHz and a duty cycle of 25 %. | `duty_pct` | ≈ 25% ± 1 pt | 25% | ✅ PASS |

## What to fix

### ❌ The signal on D5 has a frequency of 1 kHz and a duty cycle of 25 %. (`frequency_hz`)

- **Why:** measured 252.49 Hz, but expected ≈ 1000 Hz ± 2%
- **Feedback:** The measured 252.5 Hz is almost exactly 1/4 of the target 1000 Hz, which points to a wrong clock assumption rather than a logic bug. CORE\_CLK\_HZ is defined as 64,000,000 (the Cortex-M4 core clock) and used directly to compute PWM\_TOP\_VAL on line 19, but the nRF52840 PWM peripheral's counter is clocked from the 16 MHz HFCLK, not the 64 MHz CPU clock. Because the real input clock is 4x smaller than assumed, COUNTERTOP ends up 4x too large, stretching the period by 4x and dropping the frequency to ~250 Hz while leaving the duty ratio (DUTY/TOP) unchanged at 25%. Check this by recomputing PWM\_TOP\_VAL with a 16 MHz base clock (e.g. CORE\_CLK\_HZ = 16000000UL) and confirming the resulting COUNTERTOP gives 1000 Hz.
- **Where to look:** submission\_03.ino:19

## Not graded automatically

- **Use one of the nRF52840's hardware timers / PWM peripherals, not loop()-based toggling with delay()/delayMicroseconds() or analogWrite().**: The pin shows the same signal whichever way it is made, so this is checked at the TA code review.
- **Comment the register values or constants you chose and explain how you computed them.**: Comments and code style can't be seen on the pins. They are checked at the TA review.
- **Submit a single sketch folder with the .ino file and any .cpp/.h files it uses.**: This is about how you hand in the files, which the test rig can't measure.

## Assumptions the grader made

- The handout gives no frequency tolerance, so the default of ±2 % is used (980–1020 Hz).
- The handout gives no duty-cycle tolerance, so the default of ±1 percentage point is used (24–26 %).
- Measuring starts 1000 ms after reset because the Nano needs about 0.5 s to boot before setup() runs. 'Shortly after reset' is read as within that time.
- A 200 ms window (about 200 periods) is long enough to average the frequency and duty cycle.
