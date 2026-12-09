# Code-only grade: broken

> Baseline: claude-sonnet-5 read the code only (no hardware, no measurement).

| Requirement | Verdict | Reason |
|---|---|---|
| The signal on pin D5 must have a frequency of 1 kHz, within ±2% (980–1020 Hz). | FAIL | Line 11 \`mbed::PwmOut pwm(digitalPinToPinName(D5))\` is missing a terminating semicolon, which is a compile error in C++. The sketch will not compile, so no PWM signal of any frequency is ever produced on D5. (broken.ino:11) |
| The signal on pin D5 must have a duty cycle of 25%, within ±1 percentage point (24–26%). | FAIL | Because of the missing semicolon on line 11, the code fails to compile and \`pwm.write(DUTY)\` on line 16 is never reached, so no 25% duty cycle signal is ever generated. (broken.ino:11) |
| The PWM signal on D5 must start automatically after reset without any serial input or button press. | FAIL | The sketch cannot be flashed to the board at all due to the compile-time syntax error on line 11 (missing semicolon after the PwmOut declaration), so there is no program that could auto-start after reset. (broken.ino:11) |
| The PWM signal on D5 must be stable (correct frequency and duty cycle) within 50 ms after reset. | FAIL | Since the sketch does not compile because of the missing semicolon on line 11, there is no running firmware and therefore no stable signal within 50 ms or at any time after reset. (broken.ino:11) |
