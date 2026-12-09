# Code-only grade: wrong_text

> Baseline: claude-sonnet-5 read the code only (no hardware, no measurement).

| Requirement | Verdict | Reason |
|---|---|---|
| The sketch reads the temperature sensor on pin A0 using analogRead() at the default 10-bit resolution (0-1023 over 0-3.3 V) and converts the reading to a voltage using 3.3 V as the reference, without using a library. | PASS | loop() calls analogRead(PIN\_SENSOR) where PIN\_SENSOR=A0, and converts with volts = reading/1023.0\*3.3, matching the required 10-bit/3.3V conversion without any library. (wrong\_text.ino:39) |
| Immediately after reset, the fan output on pin D13 is off (LOW). | PASS | setup() explicitly sets digitalWrite(PIN\_FAN, LOW) and running is initialized to false, so the fan is off immediately after reset. (wrong\_text.ino:34) |
| The fan output on pin D13 turns on (HIGH) when the A0 voltage rises above 2.0 V. | PASS | In loop(), when volts \> TURN\_ON\_V (2.0f) and the fan is currently off, applyFan(true) sets D13 HIGH. (wrong\_text.ino:41) |
| The fan output on pin D13 turns off (LOW) when the A0 voltage falls below 1.5 V. | PASS | In loop(), when volts \< TURN\_OFF\_V (1.5f) and the fan is currently on, applyFan(false) sets D13 LOW. (wrong\_text.ino:43) |
| While the A0 voltage is between 1.5 V and 2.0 V, the fan output on pin D13 keeps its current state (stays off if it was off, stays on if it was on). | PASS | Between 1.5V and 2.0V neither condition in loop() is true (volts\>2.0 or volts\<1.5), so applyFan is never called and the state (running/D13) remains unchanged. (wrong\_text.ino:41) |
| All serial output is sent on Serial1 (pins D0/D1) at 9600 baud, not on the USB Serial port. | PASS | Serial1.begin(9600) is used in setup, and all prints use Serial1.println, not the USB Serial port. (wrong\_text.ino:35) |
| When the fan turns on, the sketch prints the line "FAN ON" on Serial1 exactly once for that change. | FAIL | The sketch prints "Fan on" instead of the required exact text "FAN ON" (case differs). (wrong\_text.ino:26) |
| When the fan turns off, the sketch prints the line "FAN OFF" on Serial1 exactly once for that change. | FAIL | The sketch prints "Fan off" instead of the required exact text "FAN OFF" (case differs). (wrong\_text.ino:28) |
| The sketch prints no message on Serial1 at start-up. | PASS | setup() only configures the pin and begins Serial1; it never calls Serial1.print/println, so nothing is printed at start-up. (wrong\_text.ino:32) |
| The sketch prints nothing on Serial1 while the fan state does not change. | PASS | Serial1.println calls only occur inside applyFan(), which is only invoked when the state actually transitions in loop(); no print happens otherwise. (wrong\_text.ino:41) |
| The LED state and the corresponding Serial1 message follow a change in the A0 voltage within 100 ms. | PASS | loop() has no delay() or blocking calls; it reads A0 and updates the LED/Serial1 immediately each iteration, so changes are reflected essentially immediately, well within 100 ms. (wrong\_text.ino:38) |
| The sketch keeps reading A0 repeatedly inside loop() without using long delay() calls that would block updates for more than 100 ms. | PASS | loop() repeatedly calls analogRead() every iteration with no delay() calls anywhere in the file, so it does not block updates. (wrong\_text.ino:38) |
