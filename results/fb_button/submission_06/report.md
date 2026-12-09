# Autograder report: button_toggle_opus_c

**Submission:** `submission_06`  
**Result: 12 of 20 checks passed** · 8 failed · 0 borderline · 0 could not be measured

> Debounced push-button toggle of the D13 LED with ON/OFF reports on Serial1 at 9600 baud. Checks the LED is off at start, that bouncy presses toggle exactly once and quickly, that bouncy releases do not toggle, the serial messages, and the internal pull-up on D2.

| Requirement | Quantity | Expected | Measured | Verdict |
|---|---|---|---|---|
| The LED is off after reset and stays off while the button is not pressed. | `final_level` | = 0 | 0 | ✅ PASS |
| The LED is off after reset and stays off while the button is not pressed. | `edge_count` | = 0 | 0 | ✅ PASS |
| The first bouncy press turns the LED on exactly once, within 100 ms. | `delay_ms` | any value (not null) | 0.012 ms | ✅ PASS |
| The first bouncy press turns the LED on exactly once, within 100 ms. | `delay_ms` | ≤ 100 ms | 0.012 ms | ✅ PASS |
| The first bouncy press turns the LED on exactly once, within 100 ms. | `to_edge_count` | = 1 | 3 | ❌ FAIL |
| After the first press the sketch prints ON on its own line on Serial1 at 9600 baud. | `text` | matches /^ON\\r?\\n$/ | "ON\\r\\nOFF\\r\\nON\\r\\n" | ❌ FAIL |
| After the first press the sketch prints ON on its own line on Serial1 at 9600 baud. | `framing_errors` | = 0 | 0 | ✅ PASS |
| The LED stays on after the first press. | `final_level` | = 1 | 0 | ❌ FAIL |
| The LED stays on after the first press. | `edge_count` | = 0 | 1 | ❌ FAIL |
| Releasing the button, even with bounce, does not change the LED. | `edge_count` | = 0 | 0 | ✅ PASS |
| Releasing the button, even with bounce, does not change the LED. | `final_level` | = 1 | 0 | ❌ FAIL |
| Releasing the button prints nothing on Serial1. | `byte_count` | = 0 | 0 | ✅ PASS |
| The second bouncy press turns the LED off exactly once, within 100 ms. | `delay_ms` | any value (not null) | 0.013 ms | ✅ PASS |
| The second bouncy press turns the LED off exactly once, within 100 ms. | `delay_ms` | ≤ 100 ms | 0.013 ms | ✅ PASS |
| The second bouncy press turns the LED off exactly once, within 100 ms. | `to_edge_count` | = 1 | 3 | ❌ FAIL |
| After the second press the sketch prints OFF on its own line on Serial1. | `text` | matches /^OFF\\r?\\n$/ | "ON\\r\\nOFF\\r\\nON\\r\\n" | ❌ FAIL |
| After the second press the sketch prints OFF on its own line on Serial1. | `framing_errors` | = 0 | 0 | ✅ PASS |
| The LED stays off after the second press. | `final_level` | = 0 | 0 | ✅ PASS |
| The LED stays off after the second press. | `edge_count` | = 0 | 1 | ❌ FAIL |
| The button pin uses the internal pull-up, so it reads HIGH when the button is not pressed. | `final_level` | = 1 | 1 | ✅ PASS |

## What to fix

### ❌ The first bouncy press turns the LED on exactly once, within 100 ms. (`to_edge_count`)

- **Why:** measured 3, but expected = 1
- **Feedback:** The measured 3 edges instead of 1 shows the LED toggled three times during what should be a single press. In loop() (sketch.ino:27-31) the toggle fires whenever the button reads LOW and the lockout window has elapsed, with no check that the button was previously released or that this is a new press. If the simulated press is held down longer than LOCKOUT\_MS (200 ms), the lockout expires while the pin is still LOW, so the sketch toggles again on its own, then again, producing the ON/OFF/ON pattern seen in the collected UART text. The fix is to detect an actual falling edge (a transition from HIGH to LOW) rather than just checking the instantaneous level after a timeout.
- **Where to look:** submission\_06.ino:27

### ❌ After the first press the sketch prints ON on its own line on Serial1 at 9600 baud. (`text`)

- **Why:** received "ON\\r\\nOFF\\r\\nON\\r\\n", but expected matches /^ON\\r?\\n$/
- **Feedback:** Same cause as *The first bouncy press turns the LED on exactly once, within 100 ms.* (`to_edge_count`). Same root cause as the extra toggles: the level-based lockout logic re-triggers while the button is still held, producing ON, then OFF, then ON instead of a single ON line.
- **Where to look:** submission\_06.ino:27

### ❌ The LED stays on after the first press. (`final_level`)

- **Why:** measured 0, but expected = 1
- **Feedback:** Same cause as *The first bouncy press turns the LED on exactly once, within 100 ms.* (`to_edge_count`). Because of the extra spurious toggles from the same lockout bug, the LED ends up OFF (0) instead of staying ON after the first press.
- **Where to look:** submission\_06.ino:27

### ❌ The LED stays on after the first press. (`edge_count`)

- **Why:** measured 1, but expected = 0
- **Feedback:** Same cause as *The first bouncy press turns the LED on exactly once, within 100 ms.* (`to_edge_count`). The unexpected extra edge is a consequence of the same level-based re-triggering bug during the held press.
- **Where to look:** submission\_06.ino:27

### ❌ Releasing the button, even with bounce, does not change the LED. (`final_level`)

- **Why:** measured 0, but expected = 1
- **Feedback:** Same cause as *The first bouncy press turns the LED on exactly once, within 100 ms.* (`to_edge_count`). The LED is left in the wrong state (0 instead of 1) because the earlier self-retriggering during the still-held press already flipped it back off before release was even measured; same cause as the lockout/level-detection bug.
- **Where to look:** submission\_06.ino:27

### ❌ The second bouncy press turns the LED off exactly once, within 100 ms. (`to_edge_count`)

- **Why:** measured 3, but expected = 1
- **Feedback:** Same cause as *The first bouncy press turns the LED on exactly once, within 100 ms.* (`to_edge_count`). Same level-based lockout bug: during the second held press the sketch again toggles three times instead of once.
- **Where to look:** submission\_06.ino:27

### ❌ After the second press the sketch prints OFF on its own line on Serial1. (`text`)

- **Why:** received "ON\\r\\nOFF\\r\\nON\\r\\n", but expected matches /^OFF\\r?\\n$/
- **Feedback:** Same cause as *The first bouncy press turns the LED on exactly once, within 100 ms.* (`to_edge_count`). The repeated ON/OFF/ON output is produced by the same self-retriggering logic, so it does not match the expected single OFF line.
- **Where to look:** submission\_06.ino:27

### ❌ The LED stays off after the second press. (`edge_count`)

- **Why:** measured 1, but expected = 0
- **Feedback:** Same cause as *The first bouncy press turns the LED on exactly once, within 100 ms.* (`to_edge_count`). The extra edge after the second press is caused by the same level-based lockout bug producing additional toggles while the button is still held.
- **Where to look:** submission\_06.ino:27

## Not graded automatically

- **Implement debouncing in software, without blocking delay() calls.**: How the debouncing is coded can't be seen from the pins. Only how it behaves (one toggle per bouncy press) is graded.
- **Comment your code.**: Code style and comments can't be measured electrically.

## Assumptions the grader made

- The handout gives no number for 'quickly', so the LED must change within 100 ms of the first press edge, which is about when people start to notice a delay.
- Each press and the first release are bounced 7 times at 1 ms (7 ms of bounce) to check debouncing.
- Serial lines may end in either \\n or \\r\\n (println style), and nothing else may be printed during a toggle.
- The LED is active-high (HIGH = on), as with the Nano 33 BLE on-board LED on D13.
- The 'exactly once' check counts every LED edge for 500 ms after the press, so a sketch that toggles again late is also caught.
