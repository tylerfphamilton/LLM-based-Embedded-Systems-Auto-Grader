# Code-only grade: submission_01

> Baseline: claude-sonnet-5 read the code only (no hardware, no measurement).

| Requirement | Verdict | Reason |
|---|---|---|
| The signal on pin D5 must have a frequency of 1 kHz, within ±2% (980–1020 Hz). | FAIL | The PWM0 peripheral is configured in PWM\_MODE\_UPDOWN\_UpAndDown (line 30) with COUNTERTOP=1000 at a 1 MHz PWM clock (PRESCALER\_DIV\_16, line 31). In up-and-down (center-aligned) mode the counter sweeps 0-\>COUNTERTOP-\>0, so one full period takes 2\*COUNTERTOP ticks = 2000 us, giving 500 Hz, not the intended 1 kHz. This is exactly the 'off by a factor of two' mistake the handout warns about. (submission\_01.ino:30-32) |
| The signal on pin D5 must have a duty cycle of 25%, within ±1 percentage point (24–26%). | PASS | The compare value PWM\_DUTY\_TICKS=250 with polarity bit 0x8000 set (line 24) makes the high time proportional to COMPARE/COUNTERTOP = 250/1000 = 25%; this ratio is preserved in up-and-down mode even though the absolute period doubles, so the duty cycle is correctly 25%. (submission\_01.ino:19,24) |
| The PWM signal on D5 must start automatically after reset without any serial input or button press. | PASS | All PWM configuration and NRF\_PWM0-\>TASKS\_SEQSTART\[0\]=1 happen unconditionally inside setup(), which runs automatically at reset; loop() does nothing else, so the signal starts on its own with no serial input or button press required. (submission\_01.ino:23-43) |
| The PWM signal on D5 must be stable (correct frequency and duty cycle) within 50 ms after reset. | FAIL | Although the hardware PWM starts quickly in setup() (line 42), the frequency it produces (500 Hz, due to the up-and-down mode period doubling) is never within the required 980-1020 Hz band, so the signal cannot be 'stable at the correct frequency and duty cycle' at any time, including within 50 ms of reset. (submission\_01.ino:30-32) |
