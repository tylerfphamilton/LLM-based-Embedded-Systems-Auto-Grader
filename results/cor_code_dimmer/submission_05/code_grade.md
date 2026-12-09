# Code-only grade: submission_05

> Baseline: claude-sonnet-5 read the code only (no hardware, no measurement).

| Requirement | Verdict | Reason |
|---|---|---|
| The sketch reads the potentiometer voltage on pin A0 using analogRead() at the default 10-bit resolution (values 0-1023). | PASS | loop() calls analogRead(POT) where POT is A0, using the default 10-bit resolution (no analogReadResolution() call changes this), giving values 0-1023. (submission\_05.ino:16) |
| The sketch sets the LED brightness on pin D5 using analogWrite() with an 8-bit value (0-255). | PASS | analogWrite(LED, reading \>\> 2) writes to LED which is pin 5 (D5), and the shifted value (reading\>\>2) ranges from 0 to 255, an 8-bit PWM value. (submission\_05.ino:17) |
| The PWM duty cycle on D5 is linearly proportional to the voltage on A0, such that 0 V produces 0% duty cycle, 3.3 V produces 100% duty cycle, and the duty cycle at any voltage in between is within ±3 percentage points of the linear relationship (for example about 50% at 1.65 V). | PASS | reading \>\> 2 is equivalent to integer division by 4, mapping 0..1023 linearly onto 0..255 (0 V-\>0, 3.3V(1023)-\>255, 1.65V(512)-\>128~50.2%), which is well within the ±3 percentage point tolerance of the ideal linear relationship. (submission\_05.ino:17) |
| When the voltage on A0 changes, the PWM duty cycle on D5 updates to follow the new value within 50 ms. | PASS | loop() continuously re-reads A0 and updates the PWM output every iteration with no delay() calls or blocking code, so it responds essentially immediately, well within 50 ms. (submission\_05.ino:15-18) |
| The sketch does not produce any serial output. | PASS | The sketch contains no Serial.begin() or Serial.print()/println() calls anywhere in the code. |
