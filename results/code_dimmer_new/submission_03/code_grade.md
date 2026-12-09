# Code-only grade: submission_03

> Baseline: claude-sonnet-5 read the code only (no hardware, no measurement).

| Requirement | Verdict | Reason |
|---|---|---|
| The sketch reads the potentiometer voltage on pin A0 using analogRead() at the default 10-bit resolution (values 0-1023). | PASS | The sketch calls analogRead(POT\_PIN) on A0 both in the calibration loop and in loop(), using the default 10-bit resolution (0-1023) with no resolution-changing library calls. (submission\_03.ino:27) |
| The sketch sets the LED brightness on pin D5 using analogWrite() with an 8-bit value (0-255). | PASS | analogWrite(LED\_PIN, duty) is called on pin D5 (LED\_PIN = 5) with duty computed as an 8-bit value via corrected\*255/1023, which falls in 0-255. (submission\_03.ino:39) |
| The PWM duty cycle on D5 is linearly proportional to the voltage on A0, such that 0 V produces 0% duty cycle, 3.3 V produces 100% duty cycle, and the duty cycle at any voltage in between is within ±3 percentage points of the linear relationship (for example about 50% at 1.65 V). | FAIL | The code subtracts an 'offset' captured at startup (average of 32 analogRead() samples, lines 26-29) from every later reading before scaling (line 33, 38). This offset is not a small fixed ADC bias but simply whatever voltage the pot happened to be at power-on; if the pot is not at 0 V when the Arduino boots, the whole 0-1023 to 0-255 mapping is shifted, so 0 V no longer maps to duty 0 and 3.3 V no longer maps to duty 255 (e.g. an offset of ~511 would make full-scale 3.3V only produce ~50% duty), breaking the required linear 0%/100% endpoints well beyond the ±3pp tolerance. (submission\_03.ino:29) |
| When the voltage on A0 changes, the PWM duty cycle on D5 updates to follow the new value within 50 ms. | PASS | loop() performs a single analogRead() and analogWrite() per iteration with no delay() or blocking calls, so it re-samples and updates the PWM duty essentially every loop iteration (microseconds), well within the 50 ms requirement. (submission\_03.ino:32) |
| The sketch does not produce any serial output. | PASS | The sketch never includes Serial.begin() or any Serial.print\* call anywhere in the file. |
