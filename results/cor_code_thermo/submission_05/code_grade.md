# Code-only grade: submission_05

> Baseline: claude-sonnet-5 read the code only (no hardware, no measurement).

| Requirement | Verdict | Reason |
|---|---|---|
| The sketch reads the temperature sensor on pin A0 using analogRead() at the default 10-bit resolution (0-1023 over 0-3.3 V) and converts the reading to a voltage using 3.3 V as the reference, without using a library. | PASS | analogRead(SENSOR\_PIN) is called on A0 at default 10-bit resolution and converted with volts = reading \* (3.3/1023.0), matching the 3.3V reference, no library used. (submission\_05.ino:37) |
| Immediately after reset, the fan output on pin D13 is off (LOW). | PASS | fanState is initialized to LOW and digitalWrite(FAN\_PIN, fanState) is called in setup() before any sensor read, so the fan starts off. (submission\_05.ino:22-27) |
| The fan output on pin D13 turns on (HIGH) when the A0 voltage rises above 2.0 V. | PASS | The condition \`if (volts \> V\_HIGH)\` sets newState = HIGH when volts exceeds 2.0, turning the fan on. (submission\_05.ino:40-41) |
| The fan output on pin D13 turns off (LOW) when the A0 voltage falls below 1.5 V. | PASS | The condition \`else if (volts \< V\_LOW)\` sets newState = LOW when volts drops below 1.5, turning the fan off. (submission\_05.ino:42-43) |
| While the A0 voltage is between 1.5 V and 2.0 V, the fan output on pin D13 keeps its current state (stays off if it was off, stays on if it was on). | PASS | newState is initialized to the current fanState and only changed by the two threshold checks; between 1.5V and 2.0V neither branch fires, so the state is preserved. (submission\_05.ino:38-44) |
| All serial output is sent on Serial1 (pins D0/D1) at 9600 baud, not on the USB Serial port. | PASS | Serial1.begin(9600) is used for initialization and Serial1.println is used for output; the USB Serial port is never used. (submission\_05.ino:28) |
| When the fan turns on, the sketch prints the line "FAN ON" on Serial1 exactly once for that change. | PASS | When newState != fanState and the new state is HIGH, Serial1.println("FAN ON") is printed exactly once inside the change block. (submission\_05.ino:46-49) |
| When the fan turns off, the sketch prints the line "FAN OFF" on Serial1 exactly once for that change. | PASS | When newState != fanState and the new state is LOW, Serial1.println("FAN OFF") is printed exactly once inside the change block. (submission\_05.ino:46-49) |
| The sketch prints no message on Serial1 at start-up. | PASS | setup() only calls pinMode, digitalWrite, and Serial1.begin; no print statement is executed at start-up. (submission\_05.ino:25-29) |
| The sketch prints nothing on Serial1 while the fan state does not change. | PASS | The Serial1.println call is guarded by \`if (newState != fanState)\`, so nothing is printed when the state does not change. (submission\_05.ino:46-49) |
| The LED state and the corresponding Serial1 message follow a change in the A0 voltage within 100 ms. | PASS | The sensor is sampled every CHECK\_MS=20 ms via millis(), and any state change immediately updates the LED and prints the message in the same loop iteration, well within the 100 ms requirement. (submission\_05.ino:17,32-49) |
| The sketch keeps reading A0 repeatedly inside loop() without using long delay() calls that would block updates for more than 100 ms. | PASS | loop() uses a millis()-based non-blocking check (no delay() call) to read A0 every 20 ms, satisfying the non-blocking requirement. (submission\_05.ino:31-37) |
