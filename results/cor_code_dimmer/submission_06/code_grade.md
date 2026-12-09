# Code-only grade: submission_06

> Baseline: claude-sonnet-5 read the code only (no hardware, no measurement).

| Requirement | Verdict | Reason |
|---|---|---|
| The sketch reads the potentiometer voltage on pin A0 using analogRead() at the default 10-bit resolution (values 0-1023). | PASS | loop() calls analogRead(POT\_PIN) where POT\_PIN is defined as A0, using the default 10-bit resolution (no analogReadResolution() call changes it), matching the 0-1023 range used in toDuty(). (submission\_06.ino:25) |
| The sketch sets the LED brightness on pin D5 using analogWrite() with an 8-bit value (0-255). | PASS | analogWrite(LED\_PIN, ...) is called with LED\_PIN defined as 5, and toDuty() returns a uint8\_t value bounded by the formula to 0-255. (submission\_06.ino:25) |
| The PWM duty cycle on D5 is linearly proportional to the voltage on A0, such that 0 V produces 0% duty cycle, 3.3 V produces 100% duty cycle, and the duty cycle at any voltage in between is within ±3 percentage points of the linear relationship (for example about 50% at 1.65 V). | PASS | toDuty() computes (reading\*255+511)/1023, a linear mapping with rounding to nearest integer, giving 0 at reading=0, 255 at reading=1023, and ~128 at reading=512 (1.65V), well within ±3 percentage points of the ideal line. (submission\_06.ino:17) |
| When the voltage on A0 changes, the PWM duty cycle on D5 updates to follow the new value within 50 ms. | PASS | loop() continuously reads A0 and writes the new duty cycle every iteration with no delay() calls, so updates happen as fast as the loop can execute, easily within 50 ms. (submission\_06.ino:24) |
| The sketch does not produce any serial output. | PASS | There is no Serial.begin() or any Serial.print/println call anywhere in the sketch. |
