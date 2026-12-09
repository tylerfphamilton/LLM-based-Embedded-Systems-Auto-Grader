# Code-only grade: submission_06

> Baseline: claude-sonnet-5 read the code only (no hardware, no measurement).

| Requirement | Verdict | Reason |
|---|---|---|
| The sketch reads the temperature sensor on pin A0 using analogRead() at the default 10-bit resolution (0-1023 over 0-3.3 V) and converts the reading to a voltage using 3.3 V as the reference, without using a library. | PASS | readVolts() calls analogRead(SENSOR\_PIN) on A0 and converts using sum/4.0f \* 3.3f / 1023.0f, the standard 10-bit/3.3V conversion, with no library used. (submission\_06.ino:18-24) |
| Immediately after reset, the fan output on pin D13 is off (LOW). | PASS | setup() sets FAN\_PIN as OUTPUT and immediately writes LOW, and the fan flag starts false. (submission\_06.ino:33-34) |
| The fan output on pin D13 turns on (HIGH) when the A0 voltage rises above 2.0 V. | PASS | nextFanState() returns true when volts \> FAN\_ON\_ABOVE (2.0V), which loop() applies to set the LED HIGH. (submission\_06.ino:27) |
| The fan output on pin D13 turns off (LOW) when the A0 voltage falls below 1.5 V. | PASS | nextFanState() returns false when volts \< FAN\_OFF\_BELOW (1.5V), applied in loop() to set the LED LOW. (submission\_06.ino:28) |
| While the A0 voltage is between 1.5 V and 2.0 V, the fan output on pin D13 keeps its current state (stays off if it was off, stays on if it was on). | PASS | When volts is between 1.5 and 2.0, nextFanState() falls through to 'return current', preserving the existing fan state. (submission\_06.ino:29) |
| All serial output is sent on Serial1 (pins D0/D1) at 9600 baud, not on the USB Serial port. | PASS | Serial1.begin(9600) is called in setup and all output uses Serial1.println, never the USB Serial object. (submission\_06.ino:35) |
| When the fan turns on, the sketch prints the line "FAN ON" on Serial1 exactly once for that change. | PASS | On a change to fan=true, Serial1.println("FAN ON") is executed exactly once inside the state-change block. (submission\_06.ino:43) |
| When the fan turns off, the sketch prints the line "FAN OFF" on Serial1 exactly once for that change. | PASS | On a change to fan=false, Serial1.println("FAN OFF") is executed exactly once inside the state-change block. (submission\_06.ino:43) |
| The sketch prints no message on Serial1 at start-up. | PASS | setup() only configures the pin and begins Serial1; it contains no print statements. (submission\_06.ino:32-36) |
| The sketch prints nothing on Serial1 while the fan state does not change. | PASS | The Serial1.println call is inside 'if (next != fan)', so nothing is printed when the state is unchanged. (submission\_06.ino:40-44) |
| The LED state and the corresponding Serial1 message follow a change in the A0 voltage within 100 ms. | PASS | loop() has no delay calls and performs only 4 fast analogRead() calls per iteration before updating the LED/serial on a change, so updates occur well within 100 ms of each loop pass. (submission\_06.ino:38-44) |
| The sketch keeps reading A0 repeatedly inside loop() without using long delay() calls that would block updates for more than 100 ms. | PASS | loop() repeatedly calls readVolts() (which does 4 analogRead calls) every iteration with no delay() anywhere in the sketch. (submission\_06.ino:38-44) |
