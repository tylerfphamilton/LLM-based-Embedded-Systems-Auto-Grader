# Autograder report: pwm_1khz_opus

**Submission:** `submission_07`  
**Result: 0 of 3 checks passed** · 3 failed · 0 borderline · 0 could not be measured

> Checks that a 1 kHz, 25 % duty square wave appears on D5 by itself after reset, without any serial input or button press.

| Requirement | Quantity | Expected | Measured | Verdict |
|---|---|---|---|---|
| After reset, a signal appears on D5 by itself, without any serial input or button press. | `frequency_hz` | any value (not null) | no value (null) | ❌ FAIL |
| The signal on D5 has a frequency of 1 kHz and a duty cycle of 25 %. | `frequency_hz` | ≈ 1000 Hz ± 2% | no value (null) | ❌ FAIL |
| The signal on D5 has a frequency of 1 kHz and a duty cycle of 25 %. | `duty_pct` | ≈ 25% ± 1 pt | no value (null) | ❌ FAIL |

## What to fix

### ❌ After reset, a signal appears on D5 by itself, without any serial input or button press. (`frequency_hz`)

- **Why:** measured no value (null), but expected any value (not null)
- **Feedback:** The code configures and loads sequence SEQ\[0\] with the duty-cycle data (duty\_seq), but pwm\_start() triggers NRF\_PWM0-\>TASKS\_SEQSTART\[1\] instead of TASKS\_SEQSTART\[0\]. This starts playback of sequence B (SEQ\[1\]), whose PTR/CNT registers were never initialized, so the PWM peripheral has no valid data to output and produces no edges on D5. Check line 31 in submission\_07.ino and change it to start SEQSTART\[0\] to match the configured sequence.
- **Where to look:** submission\_07.ino:31

### ❌ The signal on D5 has a frequency of 1 kHz and a duty cycle of 25 %. (`frequency_hz`)

- **Why:** nothing was measured for 'frequency\_hz' (null, e.g. no signal or no response); expected ≈ 1000 Hz ± 2%
- **Feedback:** Same cause as *After reset, a signal appears on D5 by itself, without any serial input or button press.* (`frequency_hz`). Same root cause: SEQSTART\[1\] is triggered instead of SEQSTART\[0\], so no signal reaches D5 and frequency cannot be measured.
- **Where to look:** submission\_07.ino:31

### ❌ The signal on D5 has a frequency of 1 kHz and a duty cycle of 25 %. (`duty_pct`)

- **Why:** nothing was measured for 'duty\_pct' (null, e.g. no signal or no response); expected ≈ 25% ± 1 pt
- **Feedback:** Same cause as *After reset, a signal appears on D5 by itself, without any serial input or button press.* (`frequency_hz`). Same root cause: SEQSTART\[1\] is triggered instead of SEQSTART\[0\], so no signal reaches D5 and duty cycle cannot be measured.
- **Where to look:** submission\_07.ino:31

## Not graded automatically

- **Use one of the nRF52840's hardware timers / PWM peripherals, not loop()-based toggling with delay()/delayMicroseconds() or analogWrite().**: The pin shows the same signal whichever way it is made, so this is checked at the TA code review.
- **Comment the register values or constants you chose and explain how you computed them.**: Comments and code style can't be seen on the pins. They are checked at the TA review.
- **Submit a single sketch folder with the .ino file and any .cpp/.h files it uses.**: This is about how you hand in the files, which the test rig can't measure.

## Assumptions the grader made

- The handout gives no frequency tolerance, so the default of ±2 % is used (980–1020 Hz).
- The handout gives no duty-cycle tolerance, so the default of ±1 percentage point is used (24–26 %).
- Measuring starts 1000 ms after reset because the Nano needs about 0.5 s to boot before setup() runs. 'Shortly after reset' is read as within that time.
- A 200 ms window (about 200 periods) is long enough to average the frequency and duty cycle.
