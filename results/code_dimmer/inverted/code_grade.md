# Code-only grade: inverted

> Baseline: claude-sonnet-5 read the code only (no hardware, no measurement).

| Requirement | Verdict | Reason |
|---|---|---|
| The sketch reads the potentiometer voltage on pin A0 using analogRead() at the default 10-bit resolution (values 0-1023). | PASS | loop() calls analogRead(POT\_PIN) where POT\_PIN is A0, using the default 10-bit resolution (0-1023) with no resolution change via analogReadResolution(). (inverted.ino:22) |
| The sketch sets the LED brightness on pin D5 using analogWrite() with an 8-bit value (0-255). | PASS | analogWrite(LED\_PIN, ...) is called with LED\_PIN defined as 5 (D5), and the value written is derived from map(adc, 0, 1023, 0, 255), an 8-bit range. (inverted.ino:24) |
| The PWM duty cycle on D5 is linearly proportional to the voltage on A0, such that 0 V produces 0% duty cycle, 3.3 V produces 100% duty cycle, and the duty cycle at any voltage in between is within ±3 percentage points of the linear relationship (for example about 50% at 1.65 V). | FAIL | The code deliberately inverts the mapped level with analogWrite(LED\_PIN, 255 - level) on line 24, so 0 V (adc=0, level=0) produces duty cycle 255 (100%) and 3.3 V (adc=1023, level=255) produces duty cycle 0 (0%). This is the inverse of the required 0 V-\>0%, 3.3 V-\>100% relationship, not within ±3 points of the required line. (inverted.ino:24) |
| When the voltage on A0 changes, the PWM duty cycle on D5 updates to follow the new value within 50 ms. | PASS | loop() continuously calls analogRead and analogWrite each iteration with no delay() or blocking calls, so the PWM output updates essentially every loop iteration, well within 50 ms. (inverted.ino:21-25) |
| The sketch does not produce any serial output. | PASS | The sketch contains no Serial.begin() or Serial.print\* calls anywhere in the file. |
