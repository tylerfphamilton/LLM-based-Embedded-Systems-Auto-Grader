# Code-only grade: submission_09

> Baseline: claude-sonnet-5 read the code only (no hardware, no measurement).

| Requirement | Verdict | Reason |
|---|---|---|
| The signal on pin D5 must have a frequency of 1 kHz, within ±2% (980–1020 Hz). | FAIL | TIMER2 is set up with CC\[0\]=250 and CC\[1\]=1000 but the code never sets NRF\_TIMER2-\>SHORTS (e.g. TIMER\_SHORTS\_COMPARE1\_CLEAR\_Msk) to reset the counter at the end of the 1 ms period. Without that, the free-running 16-bit counter only matches CC\[0\]/CC\[1\] again after it wraps at 65536 ticks (65.536 ms), so the real toggle period is about 65.536 ms (~15.3 Hz), not 1 kHz. (submission\_09.ino:36-52) |
| The signal on pin D5 must have a duty cycle of 25%, within ±1 percentage point (24–26%). | FAIL | Because the timer never clears at CC\[1\] (no SHORTS configured), the pin is low only ~750 us out of each ~65536 us period and high the rest, giving a duty cycle of about 99%, not the intended 25% (which only holds if the timer resets every 1000 us as the comment assumes). (submission\_09.ino:42-43) |
| The PWM signal on D5 must start automatically after reset without any serial input or button press. | PASS | All PWM/timer/PPI/GPIOTE setup and NRF\_TIMER2-\>TASKS\_START = 1 happen unconditionally in setup(), with loop() empty, so the signal (whatever its actual frequency/duty) starts automatically on reset with no serial or button input required. (submission\_09.ino:52-53) |
| The PWM signal on D5 must be stable (correct frequency and duty cycle) within 50 ms after reset. | FAIL | Since the missing SHORTS/clear configuration means the correct 1 kHz/25% waveform is never actually produced at any time (the real period is ~65.5 ms with ~99% duty), the signal cannot be 'stable at the correct frequency and duty cycle' within 50 ms or ever. (submission\_09.ino:36-52) |
