# Code-only grade: int_division

> Baseline: claude-sonnet-5 read the code only (no hardware, no measurement).

| Requirement | Verdict | Reason |
|---|---|---|
| The sketch reads the potentiometer voltage on pin A0 using analogRead() at the default 10-bit resolution (values 0-1023). | PASS | loop() calls analogRead(potPin) where potPin = A0, using the default 10-bit resolution (0-1023) without any library call to change resolution. (int\_division.ino:17) |
| The sketch sets the LED brightness on pin D5 using analogWrite() with an 8-bit value (0-255). | PASS | loop() calls analogWrite(ledPin, brightness) with ledPin = 5 (D5), and brightness is declared as an int intended to range 0-255, matching the 8-bit PWM API. (int\_division.ino:19) |
| The PWM duty cycle on D5 is linearly proportional to the voltage on A0, such that 0 V produces 0% duty cycle, 3.3 V produces 100% duty cycle, and the duty cycle at any voltage in between is within ±3 percentage points of the linear relationship (for example about 50% at 1.65 V). | FAIL | Line 18 computes 'reading / 1023 \* 255' using integer arithmetic; since reading and 1023 are ints, reading/1023 truncates to 0 for every reading from 0 to 1022, so brightness is 0 for all but the single maximum reading (1023). This is far outside the required ±3 percentage point linear band for almost the entire input range. (int\_division.ino:18) |
| When the voltage on A0 changes, the PWM duty cycle on D5 updates to follow the new value within 50 ms. | PASS | loop() continuously calls analogRead and analogWrite every iteration with no delay() or blocking calls, so (aside from the proportionality bug) the output would track input changes well within 50 ms. (int\_division.ino:16) |
| The sketch does not produce any serial output. | PASS | The sketch contains no Serial.begin() or Serial.print\* calls anywhere in setup() or loop(). (int\_division.ino:12) |
