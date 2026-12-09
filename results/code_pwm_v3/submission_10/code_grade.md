# Code-only grade: submission_10

> Baseline: claude-sonnet-5 read the code only (no hardware, no measurement).

| Requirement | Verdict | Reason |
|---|---|---|
| The signal on pin D5 must have a frequency of 1 kHz, within ±2% (980–1020 Hz). | FAIL | The code triggers TASKS\_SEQSTART\[0\] once (line 26) with SEQ\[0\].CNT=1 (line 23), REFRESH=0 (line 24) and LOOP=0 (line 19), and never sets the SHORTS register (e.g. SEQEND0-\>SEQSTART0 or LOOPSDONE-\>SEQSTART0) to restart playback. Per the nRF52 PWM peripheral behaviour, with LOOP=0 and no SHORTS the sequence plays its single value for exactly one PWM period (~1 ms) and then the PWM instance stops, so no continuous 1 kHz waveform is produced after the first period. (submission\_10.ino:19) |
| The signal on pin D5 must have a duty cycle of 25%, within ±1 percentage point (24–26%). | FAIL | While the single compare value 250 with polarity bit set (line 11) would give a correct 25% duty cycle for one period, the sequence is never looped (LOOP=0 at line 19, no SHORTS configured) so the 25% duty waveform is not sustained beyond the first ~1 ms pulse; a measurable repeating 25% duty signal is not produced. (submission\_10.ino:11) |
| The PWM signal on D5 must start automatically after reset without any serial input or button press. | PASS | setup() configures and starts the PWM peripheral itself, calling NRF\_PWM0-\>TASKS\_SEQSTART\[0\] = 1 unconditionally with no dependency on Serial or button input, so the (brief) waveform begins automatically after reset. (submission\_10.ino:26) |
| The PWM signal on D5 must be stable (correct frequency and duty cycle) within 50 ms after reset. | FAIL | Because LOOP=0 and no SHORTS re-trigger SEQSTART (lines 19-26), the PWM sequence completes after a single ~1 ms period and the peripheral stops generating further transitions, so well before the 50 ms window the pin is no longer toggling at 1 kHz/25% duty but is stuck at a static level. (submission\_10.ino:19) |
