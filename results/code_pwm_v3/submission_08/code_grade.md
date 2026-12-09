# Code-only grade: submission_08

> Baseline: claude-sonnet-5 read the code only (no hardware, no measurement).

| Requirement | Verdict | Reason |
|---|---|---|
| The signal on pin D5 must have a frequency of 1 kHz, within ±2% (980–1020 Hz). | PASS | PWM clock is 16MHz/DIV\_16 = 1MHz, COUNTERTOP=1000 in UP mode gives a period of 1000 cycles at 1MHz = 1ms, i.e. 1kHz, matching the requirement. (submission\_08.ino:24-25) |
| The signal on pin D5 must have a duty cycle of 25%, within ±1 percentage point (24–26%). | PASS | The compare value 250 with bit 15 set (0x8000) in seq0 makes the pin stay in its active state for 250 of the 1000 COUNTERTOP ticks, i.e. a 25% duty cycle, consistent with the nRF52 PWM polarity-bit convention and the student's comment '0.25 ms high'. (submission\_08.ino:15) |
| The PWM signal on D5 must start automatically after reset without any serial input or button press. | FAIL | setup() calls Serial.begin() and then blocks on 'while (!Serial) { }' before any PWM registers are configured; on the native-USB Nano 33 BLE this loop only exits once a host opens the serial port, so the PWM will not start automatically after reset without a host interacting with the USB serial connection. (submission\_08.ino:19) |
| The PWM signal on D5 must be stable (correct frequency and duty cycle) within 50 ms after reset. | FAIL | Because PWM configuration (lines 21-33) only executes after the blocking 'while (!Serial) { }' at line 19 returns, the PWM signal cannot become stable within 50 ms of reset unless a serial host happens to attach almost instantly; in the common case of running from a power supply with no open serial monitor, the PWM never starts at all. (submission\_08.ino:19) |
