# Code-only grade: submission_04

> Baseline: claude-sonnet-5 read the code only (no hardware, no measurement).

| Requirement | Verdict | Reason |
|---|---|---|
| The sketch reads the temperature sensor on pin A0 using analogRead() at the default 10-bit resolution (0-1023 over 0-3.3 V) and converts the reading to a voltage using 3.3 V as the reference, without using a library. | PASS | analogRead(SENSOR) at line 27 uses the default 10-bit resolution on A0, and the thresholds are converted from volts to counts using 1023/3.3 (lines 15-16), consistent with the handout's hint that counts-vs-counts comparison is acceptable; no library is used. (submission\_04.ino:15) |
| Immediately after reset, the fan output on pin D13 is off (LOW). | PASS | setup() explicitly sets digitalWrite(FAN, LOW) and fanOn is initialized to false, so the fan is off immediately after reset. (submission\_04.ino:22) |
| The fan output on pin D13 turns on (HIGH) when the A0 voltage rises above 2.0 V. | PASS | When counts \> ON\_COUNTS (620, corresponding to 2.0 V) and the fan was off, it is turned on via digitalWrite(FAN, HIGH). (submission\_04.ino:29-32) |
| The fan output on pin D13 turns off (LOW) when the A0 voltage falls below 1.5 V. | PASS | When counts \< OFF\_COUNTS (465, corresponding to 1.5 V) and the fan was on, it is turned off via digitalWrite(FAN, LOW). (submission\_04.ino:33-36) |
| While the A0 voltage is between 1.5 V and 2.0 V, the fan output on pin D13 keeps its current state (stays off if it was off, stays on if it was on). | PASS | Between OFF\_COUNTS (465) and ON\_COUNTS (620) neither branch's condition is true, so fanOn and the LED state remain unchanged, implementing hysteresis. (submission\_04.ino:29-37) |
| All serial output is sent on Serial1 (pins D0/D1) at 9600 baud, not on the USB Serial port. | PASS | Serial1.begin(9600) is called in setup, and all prints use Serial1.println, not the USB Serial port. (submission\_04.ino:23) |
| When the fan turns on, the sketch prints the line "FAN ON" on Serial1 exactly once for that change. | PASS | "FAN ON" is printed exactly once inside the if branch that fires only on the off-to-on transition (guarded by !fanOn). (submission\_04.ino:32) |
| When the fan turns off, the sketch prints the line "FAN OFF" on Serial1 exactly once for that change. | PASS | "FAN OFF" is printed exactly once inside the else-if branch that fires only on the on-to-off transition (guarded by fanOn). (submission\_04.ino:36) |
| The sketch prints no message on Serial1 at start-up. | PASS | setup() only calls pinMode, digitalWrite, and Serial1.begin; no print statement is issued at start-up. (submission\_04.ino:20-24) |
| The sketch prints nothing on Serial1 while the fan state does not change. | PASS | Prints only occur inside the two state-transition branches; when counts stay within the hysteresis band or state doesn't change, no print statement executes. (submission\_04.ino:29-37) |
| The LED state and the corresponding Serial1 message follow a change in the A0 voltage within 100 ms. | PASS | loop() contains no delay() calls and immediately updates the LED and prints the message in the same iteration a transition is detected, so response time is bound only by loop speed, well under 100 ms. (submission\_04.ino:26-38) |
| The sketch keeps reading A0 repeatedly inside loop() without using long delay() calls that would block updates for more than 100 ms. | PASS | loop() calls analogRead(SENSOR) on every iteration with no delay() or other blocking calls present anywhere in the sketch. (submission\_04.ino:27) |
