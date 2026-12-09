# Code-only grade: submission_10

> Baseline: claude-sonnet-5 read the code only (no hardware, no measurement).

| Requirement | Verdict | Reason |
|---|---|---|
| The on-board LED (pin D13) is off immediately after the board resets or powers up. | PASS | In setup(), digitalWrite(LED\_PIN, LOW) is called right after pinMode, ensuring the LED is off immediately after reset. (submission\_10.ino:23) |
| Each press of the button on pin D2 toggles the LED: the first press turns it on, the next press turns it off, and so on. | PASS | The debounced 'pressed' flag transitions false-\>true only when the up/down counter reaches MAX\_COUNT, at which point ledOn is flipped with ledOn = !ledOn and written to the pin, so each full press-release cycle toggles the LED exactly once, alternating ON/OFF. (submission\_10.ino:39-43) |
| The LED changes state within 20 ms of a valid button press, so the user notices no delay. | PASS | The counter-based debounce only needs MAX\_COUNT=5 consecutive 1ms samples (~5ms) to register a press, after which digitalWrite happens immediately with no delay() calls, well under the 20ms threshold. (submission\_10.ino:13-42) |
| A single physical button press toggles the LED exactly once, even though the contacts bounce. | PASS | The up/down integrator counter only toggles the LED when it reaches MAX\_COUNT (sustained press) and requires the counter to fall back to 0 (sustained release) before allowing another toggle, which filters out bounce and gives exactly one toggle per physical press. (submission\_10.ino:33-46) |
| On every toggle, the board prints the new LED state, either ON or OFF, on its own line over Serial1 at 9600 baud. | PASS | Immediately after toggling, Serial1.println(ledOn ? "ON" : "OFF") prints the new state on its own line, and Serial1.begin(9600) sets the correct baud rate in setup(). (submission\_10.ino:43) |
| The code uses the Serial1 object (pins D0/D1) configured at 9600 baud for the state messages, not the USB Serial port. | PASS | Only Serial1.begin(9600) and Serial1.println are used; the USB Serial object is never referenced. (submission\_10.ino:24) |
| The code configures pin D2 as INPUT\_PULLUP to read the button, since there is no external resistor. | PASS | BUTTON\_PIN is defined as 2 and configured with pinMode(BUTTON\_PIN, INPUT\_PULLUP) in setup(). (submission\_10.ino:11,21) |
