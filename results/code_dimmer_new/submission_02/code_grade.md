# Code-only grade: submission_02

> Baseline: claude-sonnet-5 read the code only (no hardware, no measurement).

| Requirement | Verdict | Reason |
|---|---|---|
| The sketch reads the potentiometer voltage on pin A0 using analogRead() at the default 10-bit resolution (values 0-1023). | PASS | loop() calls analogRead(potPin) on A0 (submission\_02.ino:21), and the sketch does not change the ADC resolution (default 10-bit, 0-1023), matching the requirement. (submission\_02.ino:21) |
| The sketch sets the LED brightness on pin D5 using analogWrite() with an 8-bit value (0-255). | PASS | analogWrite(ledPin, duty) is called with ledPin=5 (D5) and duty computed in the 0-255 range via reading\*255/1023 (submission\_02.ino:22-23). (submission\_02.ino:22) |
| The PWM duty cycle on D5 is linearly proportional to the voltage on A0, such that 0 V produces 0% duty cycle, 3.3 V produces 100% duty cycle, and the duty cycle at any voltage in between is within ±3 percentage points of the linear relationship (for example about 50% at 1.65 V). | FAIL | setup() calls analogReference(AR\_INTERNAL2V4) (submission\_02.ino:17), changing the ADC full-scale reference from the pot's actual 0-3.3V swing to 2.4V. This means any pot voltage above 2.4V saturates the ADC at 1023 (100% duty) instead of following the 0-3.3V linear mapping, and for intermediate voltages the resulting duty cycle differs from the expected line by far more than ±3 percentage points (e.g. 1.65V would read ~68% duty instead of the required ~50%). (submission\_02.ino:17) |
| When the voltage on A0 changes, the PWM duty cycle on D5 updates to follow the new value within 50 ms. | PASS | loop() repeatedly calls analogRead() and analogWrite() every iteration with no delay() or blocking calls, so the duty cycle updates essentially continuously, well within 50 ms. (submission\_02.ino:20-24) |
| The sketch does not produce any serial output. | PASS | The sketch contains no Serial.begin() or Serial.print() calls anywhere in setup() or loop(). |
