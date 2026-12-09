# Autograder report: pwm_1khz_opus

**Submission:** `submission_06`  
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
- **Possible causes:** The command log shows edge\_count=0 on D5 at reset, meaning the pin never toggles at all, so several different setup bugs could explain it. Most likely: the GPIO pin P1.13 is never configured as an output (there is no pinMode()/nrf\_gpio\_cfg\_output() call anywhere in setup()), so even though PSEL.OUT routes the PWM channel to that pin, the pin's direction register (GPIO.DIRSET / PIN\_CNF) may still leave it high-impedance and undriven. Second candidate: the assumption in the comment that 'D5 = P1.13' may be wrong for this board's pin variant table, so PSEL.OUT is pointing at a pin that isn't actually D5 - check the board's variant.cpp/pins\_arduino.h pin map. Third candidate: NRF\_PWM3 may not be the peripheral instance actually wired/clocked for this chip variant - try switching to NRF\_PWM0 to see if the signal appears, which would confirm an instance-routing issue rather than a configuration-order issue.
- **Where to look:** submission\_06.ino:20

### ❌ The signal on D5 has a frequency of 1 kHz and a duty cycle of 25 %. (`frequency_hz`)

- **Why:** nothing was measured for 'frequency\_hz' (null, e.g. no signal or no response); expected ≈ 1000 Hz ± 2%
- **Possible causes:** Same cause as *After reset, a signal appears on D5 by itself, without any serial input or button press.* (`frequency_hz`). Same root cause as starts.frequency\_hz: no edges are produced on D5 at all.
- **Where to look:** submission\_06.ino:20

### ❌ The signal on D5 has a frequency of 1 kHz and a duty cycle of 25 %. (`duty_pct`)

- **Why:** nothing was measured for 'duty\_pct' (null, e.g. no signal or no response); expected ≈ 25% ± 1 pt
- **Possible causes:** Same cause as *After reset, a signal appears on D5 by itself, without any serial input or button press.* (`frequency_hz`). Same root cause as starts.frequency\_hz: with zero edges there is no waveform from which to compute a duty cycle.
- **Where to look:** submission\_06.ino:20

## Not graded automatically

- **Use one of the nRF52840's hardware timers / PWM peripherals, not loop()-based toggling with delay()/delayMicroseconds() or analogWrite().**: The pin shows the same signal whichever way it is made, so this is checked at the TA code review.
- **Comment the register values or constants you chose and explain how you computed them.**: Comments and code style can't be seen on the pins. They are checked at the TA review.
- **Submit a single sketch folder with the .ino file and any .cpp/.h files it uses.**: This is about how you hand in the files, which the test rig can't measure.

## Assumptions the grader made

- The handout gives no frequency tolerance, so the default of ±2 % is used (980–1020 Hz).
- The handout gives no duty-cycle tolerance, so the default of ±1 percentage point is used (24–26 %).
- Measuring starts 1000 ms after reset because the Nano needs about 0.5 s to boot before setup() runs. 'Shortly after reset' is read as within that time.
- A 200 ms window (about 200 periods) is long enough to average the frequency and duty cycle.
