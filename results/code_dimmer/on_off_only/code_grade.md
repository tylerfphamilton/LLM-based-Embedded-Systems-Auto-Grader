# Code-only grade: on_off_only

> Baseline: claude-sonnet-5 read the code only (no hardware, no measurement).

| Requirement | Verdict | Reason |
|---|---|---|
| The sketch reads the potentiometer voltage on pin A0 using analogRead() at the default 10-bit resolution (values 0-1023). | PASS | loop() calls analogRead(POT\_PIN) where POT\_PIN is A0, using the default 10-bit resolution (0-1023) since analogReadResolution() is never called. (on\_off\_only.ino:23) |
| The sketch sets the LED brightness on pin D5 using analogWrite() with an 8-bit value (0-255). | FAIL | The sketch never calls analogWrite(); it uses digitalWrite(LED\_PIN, HIGH/LOW) to drive D5 fully on or off, so there is no 8-bit PWM brightness control at all. (on\_off\_only.ino:26-28) |
| The PWM duty cycle on D5 is linearly proportional to the voltage on A0, such that 0 V produces 0% duty cycle, 3.3 V produces 100% duty cycle, and the duty cycle at any voltage in between is within ±3 percentage points of the linear relationship (for example about 50% at 1.65 V). | FAIL | The LED is simply switched fully on or fully off based on a threshold comparison (value \> 511), giving only two duty-cycle states (0% or 100%) instead of a duty cycle linear in the A0 reading. (on\_off\_only.ino:25-29) |
| When the voltage on A0 changes, the PWM duty cycle on D5 updates to follow the new value within 50 ms. | PASS | loop() re-reads A0 and updates the LED pin every iteration with no delay() or blocking calls, so the output (though on/off rather than PWM) updates essentially immediately on each loop pass, well under 50 ms. (on\_off\_only.ino:22-29) |
| The sketch does not produce any serial output. | PASS | The sketch contains no Serial.begin() or Serial.print\* calls anywhere in setup() or loop(). (on\_off\_only.ino:17-30) |
