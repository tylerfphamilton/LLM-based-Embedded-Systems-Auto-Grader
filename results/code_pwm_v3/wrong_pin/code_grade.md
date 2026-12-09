# Code-only grade: wrong_pin

> Baseline: claude-sonnet-5 read the code only (no hardware, no measurement).

| Requirement | Verdict | Reason |
|---|---|---|
| The signal on pin D5 must have a frequency of 1 kHz, within ±2% (980–1020 Hz). | FAIL | The code configures mbed::PwmOut on PWM\_PIN = D6 (line 10), not D5. Even though the period calculation (16 MHz / 16 prescaler = 1 MHz tick, 1000 counts = 1 ms = 1 kHz) is correct, the 1 kHz signal is produced on D6, not on D5 as required. (wrong\_pin.ino:10) |
| The signal on pin D5 must have a duty cycle of 25%, within ±1 percentage point (24–26%). | FAIL | pwm.write(DUTY) with DUTY=0.25 would correctly set a 25% duty cycle, but this is applied to the PwmOut object bound to D6 (line 10, line 12), not D5, so there is no correctly-dutied signal on D5. (wrong\_pin.ino:12) |
| The PWM signal on D5 must start automatically after reset without any serial input or button press. | FAIL | The PwmOut is configured and started in setup() with no serial/button gating, so the signal does start automatically after reset -- but on D6, not D5, so the requirement for an auto-starting signal on D5 is not met. (wrong\_pin.ino:10) |
| The PWM signal on D5 must be stable (correct frequency and duty cycle) within 50 ms after reset. | FAIL | setup() configures the PWM period and duty before loop() runs, so the signal would be stable quickly after boot, but again this stable signal appears on D6 (digitalPinToPinName(PWM\_PIN) with PWM\_PIN=D6), not on D5 as the requirement specifies. (wrong\_pin.ino:10) |
