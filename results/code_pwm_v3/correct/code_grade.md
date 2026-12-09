# Code-only grade: correct

> Baseline: claude-sonnet-5 read the code only (no hardware, no measurement).

| Requirement | Verdict | Reason |
|---|---|---|
| The signal on pin D5 must have a frequency of 1 kHz, within ±2% (980–1020 Hz). | PASS | period\_us is computed as PRESCALER\*COUNTER\_TOP\*1e6/BASE\_CLOCK\_HZ = 16\*1000\*1e6/16e6 = 1000 us, giving exactly 1 kHz, and pwm.period\_us(1000) sets this directly on the hardware PWM peripheral via mbed::PwmOut. (correct.ino:14-15) |
| The signal on pin D5 must have a duty cycle of 25%, within ±1 percentage point (24–26%). | PASS | DUTY is set to 0.25 and pwm.write(DUTY) sets the duty cycle fraction of the PwmOut to 25%, matching the required duty cycle. (correct.ino:9,16) |
| The PWM signal on D5 must start automatically after reset without any serial input or button press. | PASS | The PWM is configured and started entirely within setup(), which runs automatically after reset with no dependency on Serial input or button presses; loop() is empty, confirming no interaction is required. (correct.ino:13-17) |
| The PWM signal on D5 must be stable (correct frequency and duty cycle) within 50 ms after reset. | PASS | setup() immediately configures the PWM period and duty via the nRF52840 hardware PWM peripheral (mbed::PwmOut) with no delays or waiting loops, so the output should be running at the correct frequency/duty well within 50 ms of reset. (correct.ino:13-17) |
