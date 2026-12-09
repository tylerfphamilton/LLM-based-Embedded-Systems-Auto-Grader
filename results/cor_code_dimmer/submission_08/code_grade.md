# Code-only grade: submission_08

> Baseline: claude-sonnet-5 read the code only (no hardware, no measurement).

| Requirement | Verdict | Reason |
|---|---|---|
| The sketch reads the potentiometer voltage on pin A0 using analogRead() at the default 10-bit resolution (values 0-1023). | PASS | analogRead(POT\_PIN) reads A0 at default 10-bit resolution (0-1023) since no analogReadResolution() call changes it. (submission\_08.ino:21) |
| The sketch sets the LED brightness on pin D5 using analogWrite() with an 8-bit value (0-255). | PASS | analogWrite(LED\_PIN, ...) writes an 8-bit constrained value (0-255) to pin 5 (D5). (submission\_08.ino:23) |
| The PWM duty cycle on D5 is linearly proportional to the voltage on A0, such that 0 V produces 0% duty cycle, 3.3 V produces 100% duty cycle, and the duty cycle at any voltage in between is within ±3 percentage points of the linear relationship (for example about 50% at 1.65 V). | PASS | duty is computed linearly as (reading\*3.3/1023)/3.3\*255, which reduces to reading\*255/1023, giving 0 at 0V and 255 (100%) at 3.3V with no rounding errors beyond ±1 count, well within ±3pp. (submission\_08.ino:21-22) |
| When the voltage on A0 changes, the PWM duty cycle on D5 updates to follow the new value within 50 ms. | PASS | loop() continuously re-reads A0 and updates the PWM output every iteration with no delay() calls, so updates happen essentially every loop cycle, well under 50 ms. (submission\_08.ino:20-23) |
| The sketch does not produce any serial output. | PASS | The sketch never calls Serial.begin() or any Serial print function. |
