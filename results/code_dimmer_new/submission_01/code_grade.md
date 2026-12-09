# Code-only grade: submission_01

> Baseline: claude-sonnet-5 read the code only (no hardware, no measurement).

| Requirement | Verdict | Reason |
|---|---|---|
| The sketch reads the potentiometer voltage on pin A0 using analogRead() at the default 10-bit resolution (values 0-1023). | PASS | loop() calls analogRead(POT\_PIN) with POT\_PIN = A0, and the sketch never calls analogReadResolution(), so the default 10-bit (0-1023) resolution is used as required. (submission\_01.ino:28) |
| The sketch sets the LED brightness on pin D5 using analogWrite() with an 8-bit value (0-255). | PASS | The LED is driven with analogWrite(LED\_PIN, current) where LED\_PIN = 5 (D5) and current is an int clamped between 0 and 255 by the step logic, matching the 8-bit PWM requirement. (submission\_01.ino:38) |
| The PWM duty cycle on D5 is linearly proportional to the voltage on A0, such that 0 V produces 0% duty cycle, 3.3 V produces 100% duty cycle, and the duty cycle at any voltage in between is within ±3 percentage points of the linear relationship (for example about 50% at 1.65 V). | PASS | target = map(analogRead(POT\_PIN), 0, 1023, 0, 255) is a correct linear mapping from the 0-1023 ADC range to the 0-255 PWM range, giving 0 at 0 V and 255 (100%) at 3.3 V with linear in-between values; once current settles to target (which it always eventually does via the ++/-- stepping), the duty cycle matches this line well within ±3 points. (submission\_01.ino:28) |
| When the voltage on A0 changes, the PWM duty cycle on D5 updates to follow the new value within 50 ms. | FAIL | Instead of writing target directly, the code only nudges current toward target by one step every STEP\_MS=2ms (lines 30-38). For a large change in A0 (e.g. a full-scale swing requiring up to 255 steps), this takes up to ~510 ms to settle, far exceeding the 50 ms response requirement; only changes small enough to be covered by ~25 steps (about 10 percentage points) would update within 50 ms. (submission\_01.ino:30) |
| The sketch does not produce any serial output. | PASS | The sketch contains no Serial.begin() or Serial.print/println calls anywhere, so it produces no serial output. |
