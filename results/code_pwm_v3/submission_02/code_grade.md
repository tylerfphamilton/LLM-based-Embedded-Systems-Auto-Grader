# Code-only grade: submission_02

> Baseline: claude-sonnet-5 read the code only (no hardware, no measurement).

| Requirement | Verdict | Reason |
|---|---|---|
| The signal on pin D5 must have a frequency of 1 kHz, within ±2% (980–1020 Hz). | FAIL | The PWM sequence engine is configured with SEQ\[0\].CNT=1, SEQ\[0\].REFRESH=0 and LOOP=0, and SHORTS is never set to connect LOOPSDONE back to SEQSTART\[0\]. On the nRF52840 this means the sequence plays exactly once (1 PWM period = 1 ms) and then the engine stops (EVENTS\_STOPPED), leaving the pin fixed at its final level instead of generating a continuous 1 kHz square wave. (submission\_02.ino:35) |
| The signal on pin D5 must have a duty cycle of 25%, within ±1 percentage point (24–26%). | FAIL | Because playback halts after a single period (LOOP=0, no SHORTS.LOOPSDONE\_SEQSTART0, CNT=1/REFRESH=0), there is no sustained periodic waveform to exhibit a 25% duty cycle; after roughly 1 ms the pin settles at a constant level (effectively 0% or 100% duty) rather than repeating the 250/999 high-low pattern. (submission\_02.ino:39-44) |
| The PWM signal on D5 must start automatically after reset without any serial input or button press. | PASS | startPwm() is called unconditionally from setup(), which configures and triggers TASKS\_SEQSTART\[0\] with no dependency on Serial input or button presses, so the PWM attempt begins automatically on reset. (submission\_02.ino:47-49) |
| The PWM signal on D5 must be stable (correct frequency and duty cycle) within 50 ms after reset. | FAIL | Since LOOP=0 and no SHORTS auto-restart is configured, the single-entry sequence (CNT=1, REFRESH=0) completes after just one ~1 ms period and the PWM engine stops, so the signal is not stable at 1 kHz/25% duty throughout the 50 ms stability window — it disappears almost immediately. (submission\_02.ino:35-44) |
