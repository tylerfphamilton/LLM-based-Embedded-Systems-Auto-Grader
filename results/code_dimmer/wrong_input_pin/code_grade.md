# Code-only grade: wrong_input_pin

> Baseline: claude-sonnet-5 read the code only (no hardware, no measurement).

| Requirement | Verdict | Reason |
|---|---|---|
| The sketch reads the potentiometer voltage on pin A0 using analogRead() at the default 10-bit resolution (values 0-1023). | FAIL | The sketch reads from pin A1 (\`const int kPotPin = A1;\`) instead of A0 as specified in the hardware setup. It does use analogRead() at the default 10-bit resolution, but on the wrong pin. (wrong\_input\_pin.ino:9) |
| The sketch sets the LED brightness on pin D5 using analogWrite() with an 8-bit value (0-255). | PASS | The sketch calls analogWrite(kLedPin, level) where kLedPin is 5, and level is produced by map(raw, 0, 1023, 0, 255), which is an 8-bit value (0-255). (wrong\_input\_pin.ino:23) |
| The PWM duty cycle on D5 is linearly proportional to the voltage on A0, such that 0 V produces 0% duty cycle, 3.3 V produces 100% duty cycle, and the duty cycle at any voltage in between is within ±3 percentage points of the linear relationship (for example about 50% at 1.65 V). | PASS | map(raw, 0, 1023, 0, 255) produces a linear scaling of the analog reading to the PWM range, so 0 maps to 0, 1023 maps to 255, and intermediate values are proportional within rounding error, satisfying the ±3 percentage point tolerance. (wrong\_input\_pin.ino:20) |
| When the voltage on A0 changes, the PWM duty cycle on D5 updates to follow the new value within 50 ms. | PASS | loop() continuously calls analogRead() and analogWrite() with no delay() calls, so updates happen essentially every loop iteration, well within the 50 ms requirement. (wrong\_input\_pin.ino:18-25) |
| The sketch does not produce any serial output. | PASS | There are no Serial.begin() or Serial.print()/println() calls anywhere in the sketch, so no serial output is produced. |
