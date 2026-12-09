# Code-only grade: correct_alt_style

> Baseline: claude-sonnet-5 read the code only (no hardware, no measurement).

| Requirement | Verdict | Reason |
|---|---|---|
| The sketch reads the temperature sensor on pin A0 using analogRead() at the default 10-bit resolution (0-1023 over 0-3.3 V) and converts the reading to a voltage using 3.3 V as the reference, without using a library. | PASS | readMillivolts() calls analogRead(SENSOR) where SENSOR is A0, and converts the raw 0-1023 reading to millivolts via raw\*3300/1023, correctly using the 3.3 V reference without any library. (correct\_alt\_style.ino:27-30) |
| Immediately after reset, the fan output on pin D13 is off (LOW). | PASS | setup() explicitly sets digitalWrite(FAN\_LED, LOW) and initial state is FAN\_IDLE, so the fan is off immediately after reset. (correct\_alt\_style.ino:34) |
| The fan output on pin D13 turns on (HIGH) when the A0 voltage rises above 2.0 V. | PASS | In the FAN\_IDLE case, when mv \> ON\_MV (2000 mV = 2.0 V) the state becomes FAN\_RUNNING and FAN\_LED is set HIGH. (correct\_alt\_style.ino:43-46) |
| The fan output on pin D13 turns off (LOW) when the A0 voltage falls below 1.5 V. | PASS | In the FAN\_RUNNING case, when mv \< OFF\_MV (1500 mV = 1.5 V) the state becomes FAN\_IDLE and FAN\_LED is set LOW. (correct\_alt\_style.ino:51-54) |
| While the A0 voltage is between 1.5 V and 2.0 V, the fan output on pin D13 keeps its current state (stays off if it was off, stays on if it was on). | PASS | The switch statement only transitions on mv\>2000 (from IDLE) or mv\<1500 (from RUNNING); values between 1500 and 2000 do not satisfy either condition so the state and LED stay unchanged. (correct\_alt\_style.ino:41-57) |
| All serial output is sent on Serial1 (pins D0/D1) at 9600 baud, not on the USB Serial port. | PASS | Serial1.begin(9600) is called in setup and all println calls use Serial1, not Serial. (correct\_alt\_style.ino:35) |
| When the fan turns on, the sketch prints the line "FAN ON" on Serial1 exactly once for that change. | PASS | "FAN ON" is printed exactly once, inside the if(mv \> ON\_MV) block right after the state transition to FAN\_RUNNING. (correct\_alt\_style.ino:46) |
| When the fan turns off, the sketch prints the line "FAN OFF" on Serial1 exactly once for that change. | PASS | "FAN OFF" is printed exactly once, inside the if(mv \< OFF\_MV) block right after the state transition to FAN\_IDLE. (correct\_alt\_style.ino:54) |
| The sketch prints no message on Serial1 at start-up. | PASS | setup() only configures the pin and starts Serial1; it contains no print/println calls. (correct\_alt\_style.ino:32-36) |
| The sketch prints nothing on Serial1 while the fan state does not change. | PASS | Serial1.println calls occur only inside the conditional branches that perform a state transition, so no output happens when the state doesn't change. (correct\_alt\_style.ino:41-57) |
| The LED state and the corresponding Serial1 message follow a change in the A0 voltage within 100 ms. | PASS | loop() reads A0, evaluates state, and updates LED/Serial1 every iteration with only a 10 ms delay, so any change is reflected well within 100 ms. (correct\_alt\_style.ino:38-59) |
| The sketch keeps reading A0 repeatedly inside loop() without using long delay() calls that would block updates for more than 100 ms. | PASS | loop() calls readMillivolts() (analogRead) every iteration and only blocks for delay(10) ms, far under the 100 ms limit, so A0 is sampled frequently without long blocking delays. (correct\_alt\_style.ino:39,59) |
