# Code-only grade: borderline

> Baseline: claude-sonnet-5 read the code only (no hardware, no measurement).

| Requirement | Verdict | Reason |
|---|---|---|
| The signal on pin D5 must have a frequency of 1 kHz, within ±2% (980–1020 Hz). | PASS | PERIOD\_US = 981 microseconds gives a frequency of 1e6/981 ≈ 1019.4 Hz, which is within the ±2% tolerance band (980–1020 Hz). (borderline.ino:6) |
| The signal on pin D5 must have a duty cycle of 25%, within ±1 percentage point (24–26%). | PASS | pwm.write(DUTY) with DUTY = 0.25f sets the mbed PwmOut duty cycle fraction to exactly 25%, matching the requirement. (borderline.ino:13) |
| The PWM signal on D5 must start automatically after reset without any serial input or button press. | PASS | The PWM period and duty are configured directly in setup() via pwm.period\_us() and pwm.write(), with no serial or button-press gating, so the signal begins automatically after reset. (borderline.ino:11-14) |
| The PWM signal on D5 must be stable (correct frequency and duty cycle) within 50 ms after reset. | PASS | mbed::PwmOut configures the nRF52840 hardware PWM peripheral synchronously in setup(), which runs within microseconds of reset, so the signal is stable well within the 50 ms window; loop() does nothing further to disturb it. (borderline.ino:11-17) |
