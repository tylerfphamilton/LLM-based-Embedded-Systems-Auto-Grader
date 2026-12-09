# Code-only grade: submission_07

> Baseline: claude-sonnet-5 read the code only (no hardware, no measurement).

| Requirement | Verdict | Reason |
|---|---|---|
| The signal on pin D5 must have a frequency of 1 kHz, within ±2% (980–1020 Hz). | FAIL | The code configures SEQ\[0\] (PTR/CNT/REFRESH) with the 1kHz/25% duty data, but pwm\_start() triggers NRF\_PWM0-\>TASKS\_SEQSTART\[1\], starting sequence 1 instead. SEQ\[1\] was never configured (CNT defaults to 0, an empty buffer), so this task cannot play back the configured compare value, and the correctly-computed 1kHz waveform in SEQ\[0\] is never actually output. (submission\_07.ino:31) |
| The signal on pin D5 must have a duty cycle of 25%, within ±1 percentage point (24–26%). | FAIL | Same root cause as frequency: the 250/1000 (25%) compare value lives in SEQ\[0\], but TASKS\_SEQSTART\[1\] starts the unconfigured SEQ\[1\] (CNT=0), so the intended duty-cycle waveform is never generated on the pin. (submission\_07.ino:31) |
| The PWM signal on D5 must start automatically after reset without any serial input or button press. | PASS | setup() unconditionally calls pwm\_init() then pwm\_start() with no Serial.available(), digitalRead(), or other gating condition, so whatever signal the PWM module does produce begins immediately after reset without any user interaction. (submission\_07.ino:34-37) |
| The PWM signal on D5 must be stable (correct frequency and duty cycle) within 50 ms after reset. | FAIL | Because TASKS\_SEQSTART\[1\] starts the unconfigured sequence 1 (CNT=0) instead of the configured SEQ\[0\], the module never loads the 250/1000 compare value, so no correct 1kHz/25% waveform is ever produced, let alone stabilized within 50 ms. (submission\_07.ino:31) |
