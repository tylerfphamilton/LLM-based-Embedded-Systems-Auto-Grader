# Code-only grade: wrong_prescaler

> Baseline: claude-sonnet-5 read the code only (no hardware, no measurement).

| Requirement | Verdict | Reason |
|---|---|---|
| The signal on pin D5 must have a frequency of 1 kHz, within ±2% (980–1020 Hz). | FAIL | period\_us is computed as PRESCALER\*COUNTER\_TOP\*1e6/BASE\_CLOCK\_HZ = 32\*1000\*1e6/16e6 = 2000 microseconds, giving a period of 2 ms and a frequency of 500 Hz, not 1 kHz. The student's own comment (16 MHz/32 = 500 kHz tick, 1000 ticks per period) also works out to 500 Hz, confirming the off-by-factor-of-two error mentioned in the hint. (wrong\_prescaler.ino:14) |
| The signal on pin D5 must have a duty cycle of 25%, within ±1 percentage point (24–26%). | PASS | pwm.write(DUTY) with DUTY = 0.25f sets the PwmOut duty cycle to 25% of whatever period is configured, independent of the (incorrect) period value, so the duty ratio itself is correct at 25%. (wrong\_prescaler.ino:16) |
| The PWM signal on D5 must start automatically after reset without any serial input or button press. | PASS | The mbed::PwmOut object is configured and started entirely inside setup() via period\_us() and write(), with loop() left empty; no serial input or button press is required, so the signal starts automatically on reset. (wrong\_prescaler.ino:13) |
| The PWM signal on D5 must be stable (correct frequency and duty cycle) within 50 ms after reset. | FAIL | Although the hardware PWM peripheral begins outputting almost immediately after setup() runs (well within 50 ms), the output frequency is fixed at 500 Hz instead of the required 1 kHz (see period\_us calculation at line 14), so the signal never reaches the correct frequency/duty combination, failing the 'correct frequency and duty cycle' stability requirement. (wrong\_prescaler.ino:14) |
