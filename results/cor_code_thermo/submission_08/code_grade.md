# Code-only grade: submission_08

> Baseline: claude-sonnet-5 read the code only (no hardware, no measurement).

| Requirement | Verdict | Reason |
|---|---|---|
| The sketch reads the temperature sensor on pin A0 using analogRead() at the default 10-bit resolution (0-1023 over 0-3.3 V) and converts the reading to a voltage using 3.3 V as the reference, without using a library. | PASS | Uses analogRead(SENSOR\_PIN) on A0 at default 10-bit resolution and converts with volts = reading/1023.0\*3.3, matching the 3.3V reference, without any library. (submission\_08.ino:33) |
| Immediately after reset, the fan output on pin D13 is off (LOW). | PASS | setup() explicitly writes FAN\_LED LOW and fanRunning is initialized to false, so the fan starts off after reset. (submission\_08.ino:24) |
| The fan output on pin D13 turns on (HIGH) when the A0 voltage rises above 2.0 V. | PASS | When fanRunning is false and volts \> TURN\_ON\_ABOVE (2.0), the code sets fanRunning true and writes FAN\_LED HIGH. (submission\_08.ino:42) |
| The fan output on pin D13 turns off (LOW) when the A0 voltage falls below 1.5 V. | PASS | When fanRunning is true and volts \< TURN\_OFF\_BELOW (1.5), the code sets fanRunning false and writes FAN\_LED LOW. (submission\_08.ino:36) |
| While the A0 voltage is between 1.5 V and 2.0 V, the fan output on pin D13 keeps its current state (stays off if it was off, stays on if it was on). | PASS | Between 1.5V and 2.0V neither branch condition (volts \< 1.5 while on, volts \> 2.0 while off) is triggered, so the LED state and fanRunning remain unchanged. (submission\_08.ino:35) |
| All serial output is sent on Serial1 (pins D0/D1) at 9600 baud, not on the USB Serial port. | PASS | Serial1.begin(9600) is called in setup and all println calls use Serial1, never the USB Serial object. (submission\_08.ino:29) |
| When the fan turns on, the sketch prints the line "FAN ON" on Serial1 exactly once for that change. | PASS | On the on-transition the code calls Serial1.println("FAN ON") exactly once inside the if block that fires only on state change. (submission\_08.ino:45) |
| When the fan turns off, the sketch prints the line "FAN OFF" on Serial1 exactly once for that change. | PASS | On the off-transition the code calls Serial1.println("FAN OFF") exactly once inside the if block that fires only on state change. (submission\_08.ino:39) |
| The sketch prints no message on Serial1 at start-up. | PASS | setup() only configures the pin and begins Serial1; it contains no print statement, so nothing is sent at start-up. (submission\_08.ino:26) |
| The sketch prints nothing on Serial1 while the fan state does not change. | PASS | Both println calls are nested inside the conditions that detect an actual state transition, so no output occurs when the state stays the same (including the hysteresis band). (submission\_08.ino:35) |
| The LED state and the corresponding Serial1 message follow a change in the A0 voltage within 100 ms. | PASS | Each loop iteration reads A0, updates the LED/Serial1 message if needed, and then delays only 15ms, well under the 100ms requirement. (submission\_08.ino:49) |
| The sketch keeps reading A0 repeatedly inside loop() without using long delay() calls that would block updates for more than 100 ms. | PASS | loop() repeatedly calls analogRead and only uses a short 15ms delay, which does not block updates for anywhere near 100ms. (submission\_08.ino:49) |
