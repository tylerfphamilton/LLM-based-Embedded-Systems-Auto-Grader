# Code-only grade: assumes_12bit

> Baseline: claude-sonnet-5 read the code only (no hardware, no measurement).

| Requirement | Verdict | Reason |
|---|---|---|
| The sketch reads the potentiometer voltage on pin A0 using analogRead() at the default 10-bit resolution (values 0-1023). | PASS | The code calls analogRead(ANALOG\_IN) on A0 without ever calling analogReadResolution(), so on the Nano 33 BLE Sense it uses the default 10-bit resolution (0-1023), matching the requirement even though the comment mistakenly assumes 12 bits. (assumes\_12bit.ino:22) |
| The sketch sets the LED brightness on pin D5 using analogWrite() with an 8-bit value (0-255). | PASS | analogWrite(PWM\_OUT, (int)duty) is called on pin 5 (PWM\_OUT), with duty computed and cast to an int in the 0-255 range, which is standard 8-bit analogWrite usage. (assumes\_12bit.ino:24) |
| The PWM duty cycle on D5 is linearly proportional to the voltage on A0, such that 0 V produces 0% duty cycle, 3.3 V produces 100% duty cycle, and the duty cycle at any voltage in between is within ±3 percentage points of the linear relationship (for example about 50% at 1.65 V). | FAIL | The code divides by ADC\_MAX = 4095, assuming a 12-bit ADC, but analogRead() actually returns 0-1023 by default on this board (no analogReadResolution(12) call). So at full 3.3 V (reading=1023), duty = 1023\*255/4095 ≈ 63, i.e. about 25% duty cycle instead of 100%, far outside the ±3 percentage point tolerance. (assumes\_12bit.ino:23) |
| When the voltage on A0 changes, the PWM duty cycle on D5 updates to follow the new value within 50 ms. | PASS | loop() re-reads A0 and updates the PWM every iteration with only a short delay(2) (2 ms), so updates occur well within the 50 ms requirement. (assumes\_12bit.ino:25) |
| The sketch does not produce any serial output. | PASS | There are no Serial.begin() or Serial.print\* calls anywhere in the sketch, so no serial output is produced. |
