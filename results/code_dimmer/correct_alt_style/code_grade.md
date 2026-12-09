# Code-only grade: correct_alt_style

> Baseline: claude-sonnet-5 read the code only (no hardware, no measurement).

| Requirement | Verdict | Reason |
|---|---|---|
| The sketch reads the potentiometer voltage on pin A0 using analogRead() at the default 10-bit resolution (values 0-1023). | PASS | loop() calls analogRead(POT) where POT is \#defined as A0, and no analogReadResolution() call changes the default 10-bit resolution. (correct\_alt\_style.ino:27) |
| The sketch sets the LED brightness on pin D5 using analogWrite() with an 8-bit value (0-255). | PASS | analogWrite(LED, ...) is called with LED \#defined as pin 5 (D5), and readingToLevel() constrains the result to 0-255. (correct\_alt\_style.ino:28) |
| The PWM duty cycle on D5 is linearly proportional to the voltage on A0, such that 0 V produces 0% duty cycle, 3.3 V produces 100% duty cycle, and the duty cycle at any voltage in between is within ±3 percentage points of the linear relationship (for example about 50% at 1.65 V). | PASS | readingToLevel() computes fraction = reading/1023.0 and level = fraction\*255, a correct linear mapping from 0 V (0) to 3.3 V (255), avoiding integer division truncation by using floats. (correct\_alt\_style.ino:17-19) |
| When the voltage on A0 changes, the PWM duty cycle on D5 updates to follow the new value within 50 ms. | PASS | loop() re-reads A0 and updates the PWM every iteration with only a 5 ms delay, well under the 50 ms requirement and not blocking. (correct\_alt\_style.ino:26-30) |
| The sketch does not produce any serial output. | PASS | No Serial.begin() or Serial.print\* calls appear anywhere in the sketch. |
