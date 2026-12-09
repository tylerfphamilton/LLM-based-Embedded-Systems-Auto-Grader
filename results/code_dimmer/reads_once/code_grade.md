# Code-only grade: reads_once

> Baseline: claude-sonnet-5 read the code only (no hardware, no measurement).

| Requirement | Verdict | Reason |
|---|---|---|
| The sketch reads the potentiometer voltage on pin A0 using analogRead() at the default 10-bit resolution (values 0-1023). | PASS | setup() calls analogRead(potPin) where potPin = A0, using the default 10-bit resolution (no analogReadResolution() call changes it), yielding values 0-1023. (reads\_once.ino:18) |
| The sketch sets the LED brightness on pin D5 using analogWrite() with an 8-bit value (0-255). | PASS | analogWrite(ledPin, pwm) is called with ledPin = 5 (D5) and pwm computed in the 0-255 range via reading\*255/1023. (reads\_once.ino:20) |
| The PWM duty cycle on D5 is linearly proportional to the voltage on A0, such that 0 V produces 0% duty cycle, 3.3 V produces 100% duty cycle, and the duty cycle at any voltage in between is within ±3 percentage points of the linear relationship (for example about 50% at 1.65 V). | PASS | The conversion pwm = (long)reading \* 255 / 1023 is a correct linear mapping from the 0-1023 ADC range to 0-255 PWM, giving 0 at 0 V, 255 (100%) at full-scale (3.3V), and ~127 (50%) at mid-scale, within the required tolerance, and the cast to long avoids the integer division pitfall mentioned in the hint. (reads\_once.ino:19) |
| When the voltage on A0 changes, the PWM duty cycle on D5 updates to follow the new value within 50 ms. | FAIL | The analogRead/analogWrite conversion happens only once in setup(); loop() is empty and never re-reads A0, so if the potentiometer voltage changes after setup, the PWM duty cycle will not update at all (not within 50 ms or ever), contradicting the requirement to keep reading A0 in loop(). (reads\_once.ino:23) |
| The sketch does not produce any serial output. | PASS | The sketch contains no Serial.begin() or Serial.print()/println() calls anywhere, so it produces no serial output. |
