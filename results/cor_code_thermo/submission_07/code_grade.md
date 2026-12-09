# Code-only grade: submission_07

> Baseline: claude-sonnet-5 read the code only (no hardware, no measurement).

| Requirement | Verdict | Reason |
|---|---|---|
| The sketch reads the temperature sensor on pin A0 using analogRead() at the default 10-bit resolution (0-1023 over 0-3.3 V) and converts the reading to a voltage using 3.3 V as the reference, without using a library. | PASS | loop() calls analogRead(SENSOR\_PIN) on A0 (default 10-bit, 0-1023) and converts to millivolts with map(reading, 0, 1023, 0, 3300), which assumes the 3.3 V reference; no library is used, only built-in Arduino functions. (submission\_07.ino:33) |
| Immediately after reset, the fan output on pin D13 is off (LOW). | PASS | setup() explicitly sets digitalWrite(FAN\_PIN, LOW) and fanOn is initialized to false, so the fan is off immediately after reset. (submission\_07.ino:28) |
| The fan output on pin D13 turns on (HIGH) when the A0 voltage rises above 2.0 V. | PASS | loop() checks \`if (mv \> ON\_MV)\` where ON\_MV is 2000 (2.0 V) and calls setFan(true), which sets FAN\_PIN HIGH. (submission\_07.ino:35) |
| The fan output on pin D13 turns off (LOW) when the A0 voltage falls below 1.5 V. | PASS | loop() checks \`else if (mv \< OFF\_MV)\` where OFF\_MV is 1500 (1.5 V) and calls setFan(false), setting FAN\_PIN LOW. (submission\_07.ino:37) |
| While the A0 voltage is between 1.5 V and 2.0 V, the fan output on pin D13 keeps its current state (stays off if it was off, stays on if it was on). | PASS | When mv is between 1500 and 2000, neither the \`mv \> ON\_MV\` nor \`mv \< OFF\_MV\` branch is taken, so setFan is not called and the fan retains its previous state. (submission\_07.ino:35) |
| All serial output is sent on Serial1 (pins D0/D1) at 9600 baud, not on the USB Serial port. | PASS | Serial1.begin(9600) is called in setup and all prints use Serial1.println, matching the required port and baud rate. (submission\_07.ino:29) |
| When the fan turns on, the sketch prints the line "FAN ON" on Serial1 exactly once for that change. | PASS | setFan guards against redundant calls with \`if (on == fanOn) return;\`, so when the fan transitions to on it prints "FAN ON" exactly once via Serial1.println. (submission\_07.ino:20) |
| When the fan turns off, the sketch prints the line "FAN OFF" on Serial1 exactly once for that change. | PASS | The same guarded setFan function prints "FAN OFF" exactly once when the state changes to off. (submission\_07.ino:23) |
| The sketch prints no message on Serial1 at start-up. | PASS | setup() only configures the pin and starts Serial1; it contains no print statement, so nothing is printed at start-up. (submission\_07.ino:26) |
| The sketch prints nothing on Serial1 while the fan state does not change. | PASS | setFan immediately returns if the requested state equals the current fanOn state, preventing any print when the state does not change. (submission\_07.ino:20) |
| The LED state and the corresponding Serial1 message follow a change in the A0 voltage within 100 ms. | PASS | loop() contains no delay() or blocking calls; it reads A0 and updates the fan/message on every iteration, so updates occur as fast as the loop runs, well within 100 ms. (submission\_07.ino:32) |
| The sketch keeps reading A0 repeatedly inside loop() without using long delay() calls that would block updates for more than 100 ms. | PASS | loop() repeatedly calls analogRead on every pass with no delay() calls anywhere in the sketch, so reads are never blocked for long periods. (submission\_07.ino:32) |
