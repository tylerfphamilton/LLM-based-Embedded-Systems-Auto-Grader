# Autograder report: pwm_1khz_opus

**Submission:** `broken`  
**Result: 0 of 3 checks passed** · 3 failed · 0 borderline · 0 could not be measured

> Checks that a 1 kHz, 25 % duty square wave appears on D5 by itself after reset, without any serial input or button press.

**Your sketch did not compile, so no checks were run.**

```

[92mUsed platform[0m     [92mVersion[0m [90mPath[0m
[93marduino:mbed_nano[0m 4.6.0   [90mC:\Users\seanh\AppData\Local\Arduino15\packages\arduino\hardware\mbed_nano\4.6.0[0m
C:\Users\seanh\embedded_autograder\LLM-based-Embedded-Systems-Auto-Grader\benchmark\pwm_1khz\broken\broken.ino:13:1: error: expected ',' or ';' before 'void'
 void setup() {
 ^~~~
Error during build: exit status 1

```

| Requirement | Quantity | Expected | Measured | Verdict |
|---|---|---|---|---|
| After reset, a signal appears on D5 by itself, without any serial input or button press. | `frequency_hz` | any value (not null) | no value (null) | ❌ FAIL |
| The signal on D5 has a frequency of 1 kHz and a duty cycle of 25 %. | `frequency_hz` | ≈ 1000 Hz ± 2% | no value (null) | ❌ FAIL |
| The signal on D5 has a frequency of 1 kHz and a duty cycle of 25 %. | `duty_pct` | ≈ 25% ± 1 pt | no value (null) | ❌ FAIL |

## What to fix

### ❌ After reset, a signal appears on D5 by itself, without any serial input or button press. (`frequency_hz`)

- **Why:** the sketch did not compile
- **Feedback:** The sketch fails to compile because line 11, \`mbed::PwmOut pwm(digitalPinToPinName(D5))\`, is missing a terminating semicolon. This causes a syntax error that merges it with the following \`void setup()\` declaration, so the build never succeeds and no signal can be measured. Add a \`;\` at the end of line 11.
- **Where to look:** broken.ino:11

### ❌ The signal on D5 has a frequency of 1 kHz and a duty cycle of 25 %. (`frequency_hz`)

- **Why:** the sketch did not compile
- **Feedback:** Same cause as *After reset, a signal appears on D5 by itself, without any serial input or button press.* (`frequency_hz`). Same compile error as starts.frequency\_hz prevents any binary from being produced, so frequency cannot be measured.
- **Where to look:** broken.ino:11

### ❌ The signal on D5 has a frequency of 1 kHz and a duty cycle of 25 %. (`duty_pct`)

- **Why:** the sketch did not compile
- **Feedback:** Same cause as *After reset, a signal appears on D5 by itself, without any serial input or button press.* (`frequency_hz`). Same compile error as starts.frequency\_hz prevents any binary from being produced, so duty cycle cannot be measured.
- **Where to look:** broken.ino:11

## Not graded automatically

- **Use one of the nRF52840's hardware timers / PWM peripherals, not loop()-based toggling with delay()/delayMicroseconds() or analogWrite().**: The pin shows the same signal whichever way it is made, so this is checked at the TA code review.
- **Comment the register values or constants you chose and explain how you computed them.**: Comments and code style can't be seen on the pins. They are checked at the TA review.
- **Submit a single sketch folder with the .ino file and any .cpp/.h files it uses.**: This is about how you hand in the files, which the test rig can't measure.

## Assumptions the grader made

- The handout gives no frequency tolerance, so the default of ±2 % is used (980–1020 Hz).
- The handout gives no duty-cycle tolerance, so the default of ±1 percentage point is used (24–26 %).
- Measuring starts 1000 ms after reset because the Nano needs about 0.5 s to boot before setup() runs. 'Shortly after reset' is read as within that time.
- A 200 ms window (about 200 periods) is long enough to average the frequency and duty cycle.
