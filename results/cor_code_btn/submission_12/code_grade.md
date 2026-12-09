# Code-only grade: submission_12

> Baseline: claude-sonnet-5 read the code only (no hardware, no measurement).

| Requirement | Verdict | Reason |
|---|---|---|
| The on-board LED (pin D13) is off immediately after the board resets or powers up. | PASS | setup() calls digitalWrite(LED, LOW) right after pinMode, so the LED starts off on reset. (submission\_12.ino:25) |
| Each press of the button on pin D2 toggles the LED: the first press turns it on, the next press turns it off, and so on. | PASS | On a confirmed press (armed, waiting, now-since\>=CONFIRM\_MS) the code flips ledState with !ledState and writes it to the LED, correctly alternating ON/OFF on successive presses. (submission\_12.ino:41-42) |
| The LED changes state within 20 ms of a valid button press, so the user notices no delay. | PASS | The loop is non-blocking and the confirmation delay is only CONFIRM\_MS = 8 ms, so the LED updates well within 20 ms of a stable press being detected. (submission\_12.ino:15,38-44) |
| A single physical button press toggles the LED exactly once, even though the contacts bounce. | UNSURE | The debounce algorithm itself (confirm-then-toggle, then require a clean release before re-arming) is logically sound and non-blocking, but it uses only an 8 ms confirmation window; whether this is long enough to suppress a given real button's bounce (which can sometimes exceed 8 ms) is a hardware-timing question that cannot be settled by reading the code alone. (submission\_12.ino:15,33-53) |
| On every toggle, the board prints the new LED state, either ON or OFF, on its own line over Serial1 at 9600 baud. | PASS | On every confirmed toggle the code calls Serial1.println(ledState ? "ON" : "OFF"), printing the new state on its own line. (submission\_12.ino:43) |
| The code uses the Serial1 object (pins D0/D1) configured at 9600 baud for the state messages, not the USB Serial port. | PASS | Serial1.begin(9600) is called in setup and Serial1.println is used for the state messages; the USB Serial object is never used. (submission\_12.ino:26) |
| The code configures pin D2 as INPUT\_PULLUP to read the button, since there is no external resistor. | PASS | pinMode(BTN, INPUT\_PULLUP) is called with BTN = 2, matching the requirement to use the internal pull-up on D2. (submission\_12.ino:13,23) |
