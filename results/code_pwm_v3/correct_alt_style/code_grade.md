# Code-only grade: correct_alt_style

> Baseline: claude-sonnet-5 read the code only (no hardware, no measurement).

| Requirement | Verdict | Reason |
|---|---|---|
| The signal on pin D5 must have a frequency of 1 kHz, within ±2% (980–1020 Hz). | PASS | wave-\>period\_ms(1) sets a 1 ms period on the mbed::PwmOut hardware PWM, which corresponds to exactly 1000 Hz. (correct\_alt\_style.ino:14) |
| The signal on pin D5 must have a duty cycle of 25%, within ±1 percentage point (24–26%). | PASS | wave-\>pulsewidth\_us(250) sets the high time to 250 us out of a 1000 us period, giving exactly 25% duty cycle as intended by HIGH\_TIME\_US. (correct\_alt\_style.ino:15) |
| The PWM signal on D5 must start automatically after reset without any serial input or button press. | PASS | setup() unconditionally calls startWave() which configures and starts the PwmOut; there is no wait for serial input or button press, so the signal starts automatically on reset. (correct\_alt\_style.ino:18-20) |
| The PWM signal on D5 must be stable (correct frequency and duty cycle) within 50 ms after reset. | PASS | The hardware PWM peripheral (mbed::PwmOut) is configured directly in setup() with fixed period and pulsewidth values, so the correct 1kHz/25% waveform is active as soon as setup() completes, well within 50 ms of reset. (correct\_alt\_style.ino:12-20) |
