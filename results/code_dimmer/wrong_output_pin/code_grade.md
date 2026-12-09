# Code-only grade: wrong_output_pin

> Baseline: claude-sonnet-5 read the code only (no hardware, no measurement).

| Requirement | Verdict | Reason |
|---|---|---|
| The sketch reads the potentiometer voltage on pin A0 using analogRead() at the default 10-bit resolution (values 0-1023). | PASS | loop() calls analogRead(POT\_INPUT) where POT\_INPUT is defined as A0, using the default 10-bit resolution (0-1023) without any library resolution changes. (wrong\_output\_pin.ino:16) |
| The sketch sets the LED brightness on pin D5 using analogWrite() with an 8-bit value (0-255). | FAIL | LED\_OUTPUT is defined as pin 6, not D5, so analogWrite() drives pin 6 instead of the required D5 pin. (wrong\_output\_pin.ino:9) |
| The PWM duty cycle on D5 is linearly proportional to the voltage on A0, such that 0 V produces 0% duty cycle, 3.3 V produces 100% duty cycle, and the duty cycle at any voltage in between is within ±3 percentage points of the linear relationship (for example about 50% at 1.65 V). | FAIL | Although the map(potValue, 0, 1023, 0, 255) conversion is correctly linear and would satisfy the proportionality requirement, it is applied to pin 6 instead of D5, so D5 never receives any PWM signal at all (it is not even configured as OUTPUT), meaning the required duty cycle on D5 does not exist. (wrong\_output\_pin.ino:17-18) |
| When the voltage on A0 changes, the PWM duty cycle on D5 updates to follow the new value within 50 ms. | PASS | loop() re-reads A0 and updates the PWM output on every iteration with only a short delay(10) (10 ms), which is well under the 50 ms requirement and does not block the loop with a long delay. (wrong\_output\_pin.ino:16-19) |
| The sketch does not produce any serial output. | PASS | The sketch contains no Serial.begin() or Serial.print()/println() calls anywhere in setup() or loop(). |
