# Code-only grade: submission_05

> Baseline: claude-sonnet-5 read the code only (no hardware, no measurement).

| Requirement | Verdict | Reason |
|---|---|---|
| The signal on pin D5 must have a frequency of 1 kHz, within ±2% (980–1020 Hz). | PASS | PWM0 clock is 16MHz/16=1MHz (PRESCALER\_DIV\_16), COUNTERTOP=1000 in Up counting mode gives frequency = 1MHz/1000 = 1kHz exactly, matching the required 1kHz within tolerance. (pwm\_driver.cpp:16-17) |
| The signal on pin D5 must have a duty cycle of 25%, within ±1 percentage point (24–26%). | PASS | s\_seq\[0\] = compare \| 0x8000 sets POLARITY=1 (start high) with COMPARE=250 out of COUNTERTOP=1000, giving a 25% high-time duty cycle, matching the required 25%. (pwm\_driver.cpp:9) |
| The PWM signal on D5 must start automatically after reset without any serial input or button press. | PASS | setup() unconditionally calls pwm\_driver\_start(), which enables PWM0 and triggers TASKS\_SEQSTART\[0\], with no serial reads or button waits anywhere in the sketch, so the signal starts automatically after reset. (submission\_05.ino:18-19) |
| The PWM signal on D5 must be stable (correct frequency and duty cycle) within 50 ms after reset. | PASS | The PWM peripheral is configured and started synchronously in setup() with no delays, loops, or blocking waits beforehand, so the hardware-generated 1kHz/25% waveform on D5 (P1.13) is established almost immediately after reset, well within the 50ms window. (submission\_05.ino:18-19) |
