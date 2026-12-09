# Code-only grade: submission_04

> Baseline: claude-sonnet-5 read the code only (no hardware, no measurement).

| Requirement | Verdict | Reason |
|---|---|---|
| The sketch reads the potentiometer voltage on pin A0 using analogRead() at the default 10-bit resolution (values 0-1023). | PASS | loop() calls analogRead(POT) on A0 (sketch.ino:21) and no analogReadResolution() call is made, so the default 10-bit (0-1023) resolution is used as required. (submission\_04.ino:21) |
| The sketch sets the LED brightness on pin D5 using analogWrite() with an 8-bit value (0-255). | PASS | loop() computes level = map(raw, 0, 1023, 0, 255) and calls analogWrite(LED, level) on pin D5 (LED defined as 5), producing the required 8-bit PWM value. (submission\_04.ino:22-23) |
| The PWM duty cycle on D5 is linearly proportional to the voltage on A0, such that 0 V produces 0% duty cycle, 3.3 V produces 100% duty cycle, and the duty cycle at any voltage in between is within ±3 percentage points of the linear relationship (for example about 50% at 1.65 V). | FAIL | pinMode(POT, INPUT\_PULLUP) on line 16 enables the internal pull-up resistor on A0, which forms an unintended parallel resistor with the potentiometer's wiper-to-ground path. This loads the divider and skews the voltage actually seen by the ADC away from the true 0-3.3V linear range of the pot, so even though map() itself is linear, the resulting duty cycle vs. actual pot voltage will deviate from the required linear relationship by more than the ±3 percentage-point tolerance, especially near the low end where the pull-up current dominates. (submission\_04.ino:16) |
| When the voltage on A0 changes, the PWM duty cycle on D5 updates to follow the new value within 50 ms. | PASS | loop() re-reads A0 and updates analogWrite every iteration with only a short delay(5) (line 24), which is far under the 50 ms budget and does not block the loop from tracking changes. (submission\_04.ino:20-24) |
| The sketch does not produce any serial output. | PASS | There is no Serial.begin() or any Serial.print/println call anywhere in the sketch, so no serial output is produced. |
