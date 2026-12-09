# Code-only grade: submission_09

> Baseline: claude-sonnet-5 read the code only (no hardware, no measurement).

| Requirement | Verdict | Reason |
|---|---|---|
| The sketch reads the potentiometer voltage on pin A0 using analogRead() at the default 10-bit resolution (values 0-1023). | PASS | loop() calls analogRead(POT\_PIN) with POT\_PIN defined as A0, and no analogReadResolution() call is present, so the default 10-bit (0-1023) resolution is used. (submission\_09.ino:32) |
| The sketch sets the LED brightness on pin D5 using analogWrite() with an 8-bit value (0-255). | PASS | analogWrite(LED\_PIN, level) is called with LED\_PIN defined as 5 and level constrained to 0-255 via constrain(), matching the 8-bit PWM requirement. (submission\_09.ino:34) |
| The PWM duty cycle on D5 is linearly proportional to the voltage on A0, such that 0 V produces 0% duty cycle, 3.3 V produces 100% duty cycle, and the duty cycle at any voltage in between is within ±3 percentage points of the linear relationship (for example about 50% at 1.65 V). | PASS | level = constrain(map(reading, 0, 1024, 0, 256), 0, 255) computes level ≈ reading/4, which is a linear scaling of the 0-1023 ADC range to 0-255 duty, closely tracking the ideal proportional line (e.g. reading=512 gives level=128, ~50.2% vs ideal 50.05%), well within the ±3pp tolerance. (submission\_09.ino:33) |
| When the voltage on A0 changes, the PWM duty cycle on D5 updates to follow the new value within 50 ms. | PASS | loop() uses millis()-based non-blocking timing with UPDATE\_MS=10, re-reading A0 and updating the PWM output every 10 ms without any blocking delay() calls, well under the 50 ms requirement. (submission\_09.ino:26) |
| The sketch does not produce any serial output. | PASS | The sketch never calls Serial.begin() or any Serial print/write function anywhere in the file. |
