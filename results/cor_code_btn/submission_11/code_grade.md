# Code-only grade: submission_11

> Baseline: claude-sonnet-5 read the code only (no hardware, no measurement).

| Requirement | Verdict | Reason |
|---|---|---|
| The on-board LED (pin D13) is off immediately after the board resets or powers up. | PASS | setup() sets pinMode(LED\_BUILTIN, OUTPUT) and then digitalWrite(LED\_BUILTIN, LOW) before any loop iteration, so the LED is off immediately after reset. (submission\_11.ino:23-24) |
| Each press of the button on pin D2 toggles the LED: the first press turns it on, the next press turns it off, and so on. | PASS | The shift-register history only matches the unique pattern 0xF000 (one released sample followed by 12 pressed samples) once per confirmed press transition, never on release, so led = !led fires exactly once per physical press, alternating ON/OFF correctly. (submission\_11.ino:35-38) |
| The LED changes state within 20 ms of a valid button press, so the user notices no delay. | PASS | Once the button signal is stable (no further bounce), the toggle fires after 12ms of consecutive samples (12 ms debounce window), which is within the 20ms budget, and the LED update happens immediately via digitalWrite with no delay() in the path. (submission\_11.ino:33-38) |
| A single physical button press toggles the LED exactly once, even though the contacts bounce. | PASS | The 13-sample shift-register pattern 0xF000 can only occur once per clean press transition (it requires a specific one-then-zeros bit pattern that is consumed/shifted away on the next sample), so bouncing contacts cannot cause more than one toggle per press. (submission\_11.ino:33-39) |
| On every toggle, the board prints the new LED state, either ON or OFF, on its own line over Serial1 at 9600 baud. | PASS | Serial1.println(led ? "ON" : "OFF") is called exactly on each toggle, printing the new state on its own line. (submission\_11.ino:38) |
| The code uses the Serial1 object (pins D0/D1) configured at 9600 baud for the state messages, not the USB Serial port. | PASS | Serial1.begin(9600) is used in setup and all prints go through Serial1; the USB Serial object is never referenced. (submission\_11.ino:25) |
| The code configures pin D2 as INPUT\_PULLUP to read the button, since there is no external resistor. | PASS | pinMode(BTN\_PIN, INPUT\_PULLUP) is called with BTN\_PIN defined as 2, matching the requirement to use the internal pull-up on D2. (submission\_11.ino:15,22) |
