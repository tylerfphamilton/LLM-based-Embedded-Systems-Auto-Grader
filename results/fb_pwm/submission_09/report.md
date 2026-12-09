# Autograder report: pwm_1khz_opus

**Submission:** `submission_09`  
**Result: 0 of 3 checks passed** · 3 failed · 0 borderline · 0 could not be measured

> Checks that a 1 kHz, 25 % duty square wave appears on D5 by itself after reset, without any serial input or button press.

| Requirement | Quantity | Expected | Measured | Verdict |
|---|---|---|---|---|
| After reset, a signal appears on D5 by itself, without any serial input or button press. | `frequency_hz` | any value (not null) | no value (null) | ❌ FAIL |
| The signal on D5 has a frequency of 1 kHz and a duty cycle of 25 %. | `frequency_hz` | ≈ 1000 Hz ± 2% | 15.413 Hz | ❌ FAIL |
| The signal on D5 has a frequency of 1 kHz and a duty cycle of 25 %. | `duty_pct` | ≈ 25% ± 1 pt | 98.86% | ❌ FAIL |

## What to fix

### ❌ After reset, a signal appears on D5 by itself, without any serial input or button press. (`frequency_hz`)

- **Why:** measured no value (null), but expected any value (not null)
- **Feedback:** Same cause as *The signal on D5 has a frequency of 1 kHz and a duty cycle of 25 %.* (`frequency_hz`). This is the same missing-SHORTS bug: with a real period near 65.5 ms, the short initial sampling window used for this check only captures a single edge (edge\_count=1), which is not enough to compute a frequency, so the tool reports null instead of treating it as 'no signal'.
- **Where to look:** submission\_09.ino:43

### ❌ The signal on D5 has a frequency of 1 kHz and a duty cycle of 25 %. (`frequency_hz`)

- **Why:** measured 15.413 Hz, but expected ≈ 1000 Hz ± 2%
- **Feedback:** The timer never resets after reaching CC\[1\]. There is no TIMER2-\>SHORTS = TIMER\_SHORTS\_COMPARE1\_CLEAR\_Msk (or equivalent TASKS\_CLEAR tied to COMPARE\[1\] via PPI), so the 16-bit TIMER2 counter free-runs from 0 to 65536 ticks (1 µs/tick) before wrapping, giving a real period of about 65.536 ms instead of the intended 1000 µs. That is roughly a 65x longer period, matching the measured 15.413 Hz versus the expected 1000 Hz (1000/15.413 ≈ 64.9). Check the PPI/SHORTS configuration around CC\[1\] = T\_PERIOD\_US (line 43) and the lack of any clear-on-compare mechanism before TASKS\_START on line 52.
- **Where to look:** submission\_09.ino:43

### ❌ The signal on D5 has a frequency of 1 kHz and a duty cycle of 25 %. (`duty_pct`)

- **Why:** measured 98.86%, but expected ≈ 25% ± 1 pt
- **Feedback:** Same cause as *The signal on D5 has a frequency of 1 kHz and a duty cycle of 25 %.* (`frequency_hz`). Same root cause as pwm.frequency\_hz: because the timer never clears at CC\[1\], the pin stays high for nearly the whole 65.536 ms overflow period (toggling low only for the first 250 µs each cycle), producing ~98.86% high time instead of the intended 25%.
- **Where to look:** submission\_09.ino:43

## Not graded automatically

- **Use one of the nRF52840's hardware timers / PWM peripherals, not loop()-based toggling with delay()/delayMicroseconds() or analogWrite().**: The pin shows the same signal whichever way it is made, so this is checked at the TA code review.
- **Comment the register values or constants you chose and explain how you computed them.**: Comments and code style can't be seen on the pins. They are checked at the TA review.
- **Submit a single sketch folder with the .ino file and any .cpp/.h files it uses.**: This is about how you hand in the files, which the test rig can't measure.

## Assumptions the grader made

- The handout gives no frequency tolerance, so the default of ±2 % is used (980–1020 Hz).
- The handout gives no duty-cycle tolerance, so the default of ±1 percentage point is used (24–26 %).
- Measuring starts 1000 ms after reset because the Nano needs about 0.5 s to boot before setup() runs. 'Shortly after reset' is read as within that time.
- A 200 ms window (about 200 periods) is long enough to average the frequency and duty cycle.
