# Autograder report: button_toggle_opus_c

**Submission:** `no_response`  
**Result: 9 of 20 checks passed** · 11 failed · 0 borderline · 0 could not be measured

> Debounced push-button toggle of the D13 LED with ON/OFF reports on Serial1 at 9600 baud. Checks the LED is off at start, that bouncy presses toggle exactly once and quickly, that bouncy releases do not toggle, the serial messages, and the internal pull-up on D2.

| Requirement | Quantity | Expected | Measured | Verdict |
|---|---|---|---|---|
| The LED is off after reset and stays off while the button is not pressed. | `final_level` | = 0 | 0 | ✅ PASS |
| The LED is off after reset and stays off while the button is not pressed. | `edge_count` | = 0 | 0 | ✅ PASS |
| The first bouncy press turns the LED on exactly once, within 100 ms. | `delay_ms` | any value (not null) | no value (null) | ❌ FAIL |
| The first bouncy press turns the LED on exactly once, within 100 ms. | `delay_ms` | ≤ 100 ms | no value (null) | ❌ FAIL |
| The first bouncy press turns the LED on exactly once, within 100 ms. | `to_edge_count` | = 1 | 0 | ❌ FAIL |
| After the first press the sketch prints ON on its own line on Serial1 at 9600 baud. | `text` | matches /^ON\\r?\\n$/ | "" | ❌ FAIL |
| After the first press the sketch prints ON on its own line on Serial1 at 9600 baud. | `framing_errors` | = 0 | 0 | ✅ PASS |
| The LED stays on after the first press. | `final_level` | = 1 | 0 | ❌ FAIL |
| The LED stays on after the first press. | `edge_count` | = 0 | 0 | ✅ PASS |
| Releasing the button, even with bounce, does not change the LED. | `edge_count` | = 0 | 0 | ✅ PASS |
| Releasing the button, even with bounce, does not change the LED. | `final_level` | = 1 | 0 | ❌ FAIL |
| Releasing the button prints nothing on Serial1. | `byte_count` | = 0 | 0 | ✅ PASS |
| The second bouncy press turns the LED off exactly once, within 100 ms. | `delay_ms` | any value (not null) | no value (null) | ❌ FAIL |
| The second bouncy press turns the LED off exactly once, within 100 ms. | `delay_ms` | ≤ 100 ms | no value (null) | ❌ FAIL |
| The second bouncy press turns the LED off exactly once, within 100 ms. | `to_edge_count` | = 1 | 0 | ❌ FAIL |
| After the second press the sketch prints OFF on its own line on Serial1. | `text` | matches /^OFF\\r?\\n$/ | "" | ❌ FAIL |
| After the second press the sketch prints OFF on its own line on Serial1. | `framing_errors` | = 0 | 0 | ✅ PASS |
| The LED stays off after the second press. | `final_level` | = 0 | 0 | ✅ PASS |
| The LED stays off after the second press. | `edge_count` | = 0 | 0 | ✅ PASS |
| The button pin uses the internal pull-up, so it reads HIGH when the button is not pressed. | `final_level` | = 1 | 0 | ❌ FAIL |

## What to fix

### ❌ The first bouncy press turns the LED on exactly once, within 100 ms. (`delay_ms`)

- **Why:** measured no value (null), but expected any value (not null)
- **Feedback:** Same cause as *The button pin uses the internal pull-up, so it reads HIGH when the button is not pressed.* (`final_level`). No toggle is detected because the button is wired/read on the wrong pin (see pullup.final\_level).
- **Where to look:** no\_response.ino:3

### ❌ The first bouncy press turns the LED on exactly once, within 100 ms. (`delay_ms`)

- **Why:** nothing was measured for 'delay\_ms' (null, e.g. no signal or no response); expected ≤ 100 ms
- **Feedback:** Same cause as *The button pin uses the internal pull-up, so it reads HIGH when the button is not pressed.* (`final_level`). Same root cause: button pin mismatch prevents any press from being detected.
- **Where to look:** no\_response.ino:3

### ❌ The first bouncy press turns the LED on exactly once, within 100 ms. (`to_edge_count`)

- **Why:** measured 0, but expected = 1
- **Feedback:** Same cause as *The button pin uses the internal pull-up, so it reads HIGH when the button is not pressed.* (`final_level`). No LED edge occurs because the sketch is polling pin 3 instead of D2, so the simulated press on D2 is never seen.
- **Where to look:** no\_response.ino:3

### ❌ After the first press the sketch prints ON on its own line on Serial1 at 9600 baud. (`text`)

- **Why:** received "", but expected matches /^ON\\r?\\n$/
- **Feedback:** Same cause as *The button pin uses the internal pull-up, so it reads HIGH when the button is not pressed.* (`final_level`). Since the button press on D2 is never read, the toggle logic (and its Serial1.println("ON")) never executes.
- **Where to look:** no\_response.ino:3

### ❌ The LED stays on after the first press. (`final_level`)

- **Why:** measured 0, but expected = 1
- **Feedback:** Same cause as *The button pin uses the internal pull-up, so it reads HIGH when the button is not pressed.* (`final_level`). The LED never turns on because the press on D2 is not detected by the code (same pin mismatch).
- **Where to look:** no\_response.ino:3

### ❌ Releasing the button, even with bounce, does not change the LED. (`final_level`)

- **Why:** measured 0, but expected = 1
- **Feedback:** Same cause as *The button pin uses the internal pull-up, so it reads HIGH when the button is not pressed.* (`final_level`). The LED remains off (never toggled on in the first place) due to the same pin mismatch.
- **Where to look:** no\_response.ino:3

### ❌ The second bouncy press turns the LED off exactly once, within 100 ms. (`delay_ms`)

- **Why:** measured no value (null), but expected any value (not null)
- **Feedback:** Same cause as *The button pin uses the internal pull-up, so it reads HIGH when the button is not pressed.* (`final_level`). Same root cause: the second press on D2 is never read by the sketch.
- **Where to look:** no\_response.ino:3

### ❌ The second bouncy press turns the LED off exactly once, within 100 ms. (`delay_ms`)

- **Why:** nothing was measured for 'delay\_ms' (null, e.g. no signal or no response); expected ≤ 100 ms
- **Feedback:** Same cause as *The button pin uses the internal pull-up, so it reads HIGH when the button is not pressed.* (`final_level`). Same root cause: the second press on D2 is never read by the sketch.
- **Where to look:** no\_response.ino:3

### ❌ The second bouncy press turns the LED off exactly once, within 100 ms. (`to_edge_count`)

- **Why:** measured 0, but expected = 1
- **Feedback:** Same cause as *The button pin uses the internal pull-up, so it reads HIGH when the button is not pressed.* (`final_level`). Same root cause: no edge is produced because the button pin is wrong.
- **Where to look:** no\_response.ino:3

### ❌ After the second press the sketch prints OFF on its own line on Serial1. (`text`)

- **Why:** received "", but expected matches /^OFF\\r?\\n$/
- **Feedback:** Same cause as *The button pin uses the internal pull-up, so it reads HIGH when the button is not pressed.* (`final_level`). Same root cause: without detecting the press, Serial1.println("OFF") is never reached.
- **Where to look:** no\_response.ino:3

### ❌ The button pin uses the internal pull-up, so it reads HIGH when the button is not pressed. (`final_level`)

- **Why:** measured 0, but expected = 1
- **Feedback:** The sketch defines \`const int buttonPin = 3;\` on line 3, but the autograder drives and samples the button on pin D2 (see the ARM/TRACE D2 commands in the log). Since the code never configures or reads D2 with INPUT\_PULLUP, that pin floats and reads LOW, causing every button-related check to fail. Check that buttonPin matches the pin required by the assignment (D2) and that pinMode(buttonPin, INPUT\_PULLUP) is applied to that same pin.
- **Where to look:** no\_response.ino:3

## Not graded automatically

- **Implement debouncing in software, without blocking delay() calls.**: How the debouncing is coded can't be seen from the pins. Only how it behaves (one toggle per bouncy press) is graded.
- **Comment your code.**: Code style and comments can't be measured electrically.

## Assumptions the grader made

- The handout gives no number for 'quickly', so the LED must change within 100 ms of the first press edge, which is about when people start to notice a delay.
- Each press and the first release are bounced 7 times at 1 ms (7 ms of bounce) to check debouncing.
- Serial lines may end in either \\n or \\r\\n (println style), and nothing else may be printed during a toggle.
- The LED is active-high (HIGH = on), as with the Nano 33 BLE on-board LED on D13.
- The 'exactly once' check counts every LED edge for 500 ms after the press, so a sketch that toggles again late is also caught.
