# Code-only grade: submission_13

> Baseline: claude-sonnet-5 read the code only (no hardware, no measurement).

| Requirement | Verdict | Reason |
|---|---|---|
| The on-board LED (pin D13) is off immediately after the board resets or powers up. | PASS | setup() sets LED\_PIN as OUTPUT and immediately writes LOW to it before anything else runs, so the LED starts off. (submission\_13.ino:26-27) |
| Each press of the button on pin D2 toggles the LED: the first press turns it on, the next press turns it off, and so on. | PASS | In loop(), once the pin level has settled and the new settled level is LOW (a press), ledOn is flipped and written to LED\_PIN, so each press alternates the LED state. (submission\_13.ino:44-46) |
| The LED changes state within 20 ms of a valid button press, so the user notices no delay. | PASS | There are no blocking delay() calls; loop() polls continuously and toggles the LED as soon as the pin has been quiet for QUIET\_MS = 10 ms, well under the 20 ms threshold. (submission\_13.ino:37-46) |
| A single physical button press toggles the LED exactly once, even though the contacts bounce. | PASS | The CHANGE interrupt records the time of the last edge, and loop() only accepts a new settled level after it has been stable for QUIET\_MS (10 ms); a toggle only fires when the settled level transitions to LOW, so bouncing edges before settling are ignored and one press yields exactly one toggle. (submission\_13.ino:20-22,37-48) |
| On every toggle, the board prints the new LED state, either ON or OFF, on its own line over Serial1 at 9600 baud. | PASS | Immediately after toggling ledOn, the code calls Serial1.println(ledOn ? "ON" : "OFF"), printing the new state on its own line on every toggle. (submission\_13.ino:47) |
| The code uses the Serial1 object (pins D0/D1) configured at 9600 baud for the state messages, not the USB Serial port. | PASS | Serial1.begin(9600) is called in setup() and all state messages use Serial1.println, never the USB Serial object. (submission\_13.ino:28,47) |
| The code configures pin D2 as INPUT\_PULLUP to read the button, since there is no external resistor. | PASS | pinMode(BUTTON\_PIN, INPUT\_PULLUP) is called with BUTTON\_PIN = 2, correctly configuring D2 with the internal pull-up. (submission\_13.ino:12,25) |
