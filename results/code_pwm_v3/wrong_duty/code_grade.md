# Code-only grade: wrong_duty

> Baseline: claude-sonnet-5 read the code only (no hardware, no measurement).

| Requirement | Verdict | Reason |
|---|---|---|
| The signal on pin D5 must have a frequency of 1 kHz, within ±2% (980–1020 Hz). | PASS | period\_us is computed as PRESCALER\*COUNTER\_TOP\*1e6/BASE\_CLOCK\_HZ = 16\*1000\*1e6/16000000 = 1000 us, giving exactly 1 kHz, which is within the ±2% tolerance. (wrong\_duty.ino:14) |
| The signal on pin D5 must have a duty cycle of 25%, within ±1 percentage point (24–26%). | FAIL | COMPARE is set to COUNTER\_TOP/2 (line 9), so pwm.write((float)COMPARE/COUNTER\_TOP) on line 16 sets the duty cycle to 50%, not the required 25%. (wrong\_duty.ino:9) |
| The PWM signal on D5 must start automatically after reset without any serial input or button press. | PASS | setup() configures and starts the mbed::PwmOut (period\_us and write calls) with no wait for serial or button input, so the PWM runs automatically after reset. (wrong\_duty.ino:13) |
| The PWM signal on D5 must be stable (correct frequency and duty cycle) within 50 ms after reset. | FAIL | Although the PWM hardware starts immediately in setup() (well within 50 ms), the duty cycle it produces is 50% instead of the required 25%, so the signal is not 'stable at the correct frequency and duty cycle' as required. (wrong\_duty.ino:16) |
