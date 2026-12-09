# Autograder report: button_toggle_opus_c

**Submission:** `submission_09`  
**Result: 17 of 20 checks passed** · 3 failed · 0 borderline · 0 could not be measured

> Debounced push-button toggle of the D13 LED with ON/OFF reports on Serial1 at 9600 baud. Checks the LED is off at start, that bouncy presses toggle exactly once and quickly, that bouncy releases do not toggle, the serial messages, and the internal pull-up on D2.

| Requirement | Quantity | Expected | Measured | Verdict |
|---|---|---|---|---|
| The LED is off after reset and stays off while the button is not pressed. | `final_level` | = 0 | 0 | ✅ PASS |
| The LED is off after reset and stays off while the button is not pressed. | `edge_count` | = 0 | 0 | ✅ PASS |
| The first bouncy press turns the LED on exactly once, within 100 ms. | `delay_ms` | any value (not null) | 6.144 ms | ✅ PASS |
| The first bouncy press turns the LED on exactly once, within 100 ms. | `delay_ms` | ≤ 100 ms | 6.144 ms | ✅ PASS |
| The first bouncy press turns the LED on exactly once, within 100 ms. | `to_edge_count` | = 1 | 1 | ✅ PASS |
| After the first press the sketch prints ON on its own line on Serial1 at 9600 baud. | `text` | matches /^ON\\r?\\n$/ | "\\r\\nOFF\\r\\nOFF\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\n" | ❌ FAIL |
| After the first press the sketch prints ON on its own line on Serial1 at 9600 baud. | `framing_errors` | = 0 | 0 | ✅ PASS |
| The LED stays on after the first press. | `final_level` | = 1 | 1 | ✅ PASS |
| The LED stays on after the first press. | `edge_count` | = 0 | 0 | ✅ PASS |
| Releasing the button, even with bounce, does not change the LED. | `edge_count` | = 0 | 0 | ✅ PASS |
| Releasing the button, even with bounce, does not change the LED. | `final_level` | = 1 | 1 | ✅ PASS |
| Releasing the button prints nothing on Serial1. | `byte_count` | = 0 | 293 | ❌ FAIL |
| The second bouncy press turns the LED off exactly once, within 100 ms. | `delay_ms` | any value (not null) | 17.621 ms | ✅ PASS |
| The second bouncy press turns the LED off exactly once, within 100 ms. | `delay_ms` | ≤ 100 ms | 17.621 ms | ✅ PASS |
| The second bouncy press turns the LED off exactly once, within 100 ms. | `to_edge_count` | = 1 | 1 | ✅ PASS |
| After the second press the sketch prints OFF on its own line on Serial1. | `text` | matches /^OFF\\r?\\n$/ | "N\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF" | ❌ FAIL |
| After the second press the sketch prints OFF on its own line on Serial1. | `framing_errors` | = 0 | 0 | ✅ PASS |
| The LED stays off after the second press. | `final_level` | = 0 | 0 | ✅ PASS |
| The LED stays off after the second press. | `edge_count` | = 0 | 0 | ✅ PASS |
| The button pin uses the internal pull-up, so it reads HIGH when the button is not pressed. | `final_level` | = 1 | 1 | ✅ PASS |

## What to fix

### ❌ After the first press the sketch prints ON on its own line on Serial1 at 9600 baud. (`text`)

- **Why:** received "\\r\\nOFF\\r\\nOFF\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\n", but expected matches /^ON\\r?\\n$/
- **Feedback:** Line 45 calls Serial1.println(ledOn ? "ON" : "OFF") unconditionally on every pass through loop(), so the message is printed hundreds of times per second instead of once when the state changes. The checker expects a single 'ON\\n' line after the press, but it sees a continuous flood of 'OFF'/'ON' lines. Add a flag or compare the new state to the previously printed state so the print only happens once right after ledOn is toggled (around lines 36-41).
- **Where to look:** submission\_09.ino:45

### ❌ Releasing the button prints nothing on Serial1. (`byte_count`)

- **Why:** measured 293, but expected = 0
- **Feedback:** Same cause as *After the first press the sketch prints ON on its own line on Serial1 at 9600 baud.* (`text`). Same cause as press1\_serial.text: the println on line 45 runs every loop iteration regardless of button state, so bytes keep streaming out during the release window too, instead of staying silent.
- **Where to look:** submission\_09.ino:45

### ❌ After the second press the sketch prints OFF on its own line on Serial1. (`text`)

- **Why:** received "N\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nON\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF\\r\\nOFF", but expected matches /^OFF\\r?\\n$/
- **Feedback:** Same cause as *After the first press the sketch prints ON on its own line on Serial1 at 9600 baud.* (`text`). Same cause as press1\_serial.text: because line 45 prints every loop regardless of a real toggle, the OFF message after the second press is buried in a continuous stream of repeated OFF lines rather than appearing as a single line.
- **Where to look:** submission\_09.ino:45

## Not graded automatically

- **Implement debouncing in software, without blocking delay() calls.**: How the debouncing is coded can't be seen from the pins. Only how it behaves (one toggle per bouncy press) is graded.
- **Comment your code.**: Code style and comments can't be measured electrically.

## Assumptions the grader made

- The handout gives no number for 'quickly', so the LED must change within 100 ms of the first press edge, which is about when people start to notice a delay.
- Each press and the first release are bounced 7 times at 1 ms (7 ms of bounce) to check debouncing.
- Serial lines may end in either \\n or \\r\\n (println style), and nothing else may be printed during a toggle.
- The LED is active-high (HIGH = on), as with the Nano 33 BLE on-board LED on D13.
- The 'exactly once' check counts every LED edge for 500 ms after the press, so a sketch that toggles again late is also caught.
