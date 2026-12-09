# Code-only grade: submission_07

> Baseline: claude-sonnet-5 read the code only (no hardware, no measurement).

| Requirement | Verdict | Reason |
|---|---|---|
| The sketch reads the potentiometer voltage on pin A0 using analogRead() at the default 10-bit resolution (values 0-1023). | PASS | The sketch calls analogRead(POT\_PIN) with POT\_PIN = A0 in both setup() and loop(), using the default 10-bit resolution (no analogReadResolution() call changes it), producing values 0-1023. (submission\_07.ino:24) |
| The sketch sets the LED brightness on pin D5 using analogWrite() with an 8-bit value (0-255). | PASS | analogWrite(LED\_PIN, ...) is called with LED\_PIN = 5 (D5), and the value passed is produced by map(avg, 0, 1023, 0, 255), an 8-bit value in 0-255. (submission\_07.ino:36) |
| The PWM duty cycle on D5 is linearly proportional to the voltage on A0, such that 0 V produces 0% duty cycle, 3.3 V produces 100% duty cycle, and the duty cycle at any voltage in between is within ±3 percentage points of the linear relationship (for example about 50% at 1.65 V). | PASS | map(avg, 0, 1023, 0, 255) performs a linear scaling from the ADC range to the 8-bit PWM range, giving 0 at 0V, 255 (100%) at full scale, and a linear mapping in between with rounding error well under ±3 percentage points. (submission\_07.ino:36) |
| When the voltage on A0 changes, the PWM duty cycle on D5 updates to follow the new value within 50 ms. | PASS | loop() contains no blocking delay() and performs a fast analogRead() plus ring-buffer update each pass; the 8-sample moving average fully refreshes within a handful of loop iterations (well under 1 ms given analogRead's typical duration), so the duty cycle tracks a changed input voltage within 50 ms. (submission\_07.ino:29) |
| The sketch does not produce any serial output. | PASS | The sketch never calls Serial.begin() or any Serial print function, so it produces no serial output. |
