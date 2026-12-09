# Autograder report: pwm_1khz_opus

**Submission:** `submission_05`  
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
- **Possible causes:** No edges at all were seen on D5, which can come from several different places in pwm\_driver\_start(). Most likely: the GPIO pin itself is never switched to output mode — the code only writes PSEL.OUT (line 11-12) to route the PWM peripheral to P1.13, but never sets the pin's direction bit (e.g. via NRF\_P1-\>DIRSET or a pinMode()/nrf\_gpio\_cfg\_output() call), so the pad can stay high-impedance even though the peripheral is toggling internally. Second candidate: SEQ\[0\].CNT is set to sizeof(s\_seq) (line 23), which is a byte count (2) rather than the number of 16-bit samples in the sequence (1); this count/units mix-up can make the EasyDMA sequence engine stall before any sample is output. Third candidate: double check that PWM\_PSEL\_OUT\_PORT\_Pos/PIN\_Pos (line 11-12) actually encode port 1 / pin 13 the way the nRF52840 expects, since a wrong bit position would silently route the signal to an unused or non-existent pin.
- **Where to look:** pwm\_driver.cpp:11

### ❌ The signal on D5 has a frequency of 1 kHz and a duty cycle of 25 %. (`frequency_hz`)

- **Why:** nothing was measured for 'frequency\_hz' (null, e.g. no signal or no response); expected ≈ 1000 Hz ± 2%
- **Possible causes:** Same cause as *After reset, a signal appears on D5 by itself, without any serial input or button press.* (`frequency_hz`). Same missing-signal issue as starts.frequency\_hz.
- **Where to look:** pwm\_driver.cpp:11

### ❌ The signal on D5 has a frequency of 1 kHz and a duty cycle of 25 %. (`duty_pct`)

- **Why:** nothing was measured for 'duty\_pct' (null, e.g. no signal or no response); expected ≈ 25% ± 1 pt
- **Possible causes:** Same cause as *After reset, a signal appears on D5 by itself, without any serial input or button press.* (`frequency_hz`). Same missing-signal issue as starts.frequency\_hz.
- **Where to look:** pwm\_driver.cpp:11

## Not graded automatically

- **Use one of the nRF52840's hardware timers / PWM peripherals, not loop()-based toggling with delay()/delayMicroseconds() or analogWrite().**: The pin shows the same signal whichever way it is made, so this is checked at the TA code review.
- **Comment the register values or constants you chose and explain how you computed them.**: Comments and code style can't be seen on the pins. They are checked at the TA review.
- **Submit a single sketch folder with the .ino file and any .cpp/.h files it uses.**: This is about how you hand in the files, which the test rig can't measure.

## Assumptions the grader made

- The handout gives no frequency tolerance, so the default of ±2 % is used (980–1020 Hz).
- The handout gives no duty-cycle tolerance, so the default of ±1 percentage point is used (24–26 %).
- Measuring starts 1000 ms after reset because the Nano needs about 0.5 s to boot before setup() runs. 'Shortly after reset' is read as within that time.
- A 200 ms window (about 200 periods) is long enough to average the frequency and duty cycle.
