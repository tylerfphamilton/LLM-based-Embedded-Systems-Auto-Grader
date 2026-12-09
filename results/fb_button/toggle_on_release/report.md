# Autograder report: button_toggle_opus_c

**Submission:** `toggle_on_release`  
**Result: 8 of 20 checks passed** · 12 failed · 0 borderline · 0 could not be measured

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
| Releasing the button, even with bounce, does not change the LED. | `edge_count` | = 0 | 1 | ❌ FAIL |
| Releasing the button, even with bounce, does not change the LED. | `final_level` | = 1 | 1 | ✅ PASS |
| Releasing the button prints nothing on Serial1. | `byte_count` | = 0 | 4 | ❌ FAIL |
| The second bouncy press turns the LED off exactly once, within 100 ms. | `delay_ms` | any value (not null) | no value (null) | ❌ FAIL |
| The second bouncy press turns the LED off exactly once, within 100 ms. | `delay_ms` | ≤ 100 ms | no value (null) | ❌ FAIL |
| The second bouncy press turns the LED off exactly once, within 100 ms. | `to_edge_count` | = 1 | 0 | ❌ FAIL |
| After the second press the sketch prints OFF on its own line on Serial1. | `text` | matches /^OFF\\r?\\n$/ | "" | ❌ FAIL |
| After the second press the sketch prints OFF on its own line on Serial1. | `framing_errors` | = 0 | 0 | ✅ PASS |
| The LED stays off after the second press. | `final_level` | = 0 | 1 | ❌ FAIL |
| The LED stays off after the second press. | `edge_count` | = 0 | 0 | ✅ PASS |
| The button pin uses the internal pull-up, so it reads HIGH when the button is not pressed. | `final_level` | = 1 | 1 | ✅ PASS |

## What to fix

### ❌ The first bouncy press turns the LED on exactly once, within 100 ms. (`delay_ms`)

- **Why:** measured no value (null), but expected any value (not null)
- **Feedback:** Same cause as *The first bouncy press turns the LED on exactly once, within 100 ms.* (`to_edge_count`). Same root cause: the toggle is deferred to release, so no edge occurs during the press window and delay\_ms is never recorded.
- **Where to look:** toggle\_on\_release.ino:27

### ❌ The first bouncy press turns the LED on exactly once, within 100 ms. (`delay_ms`)

- **Why:** nothing was measured for 'delay\_ms' (null, e.g. no signal or no response); expected ≤ 100 ms
- **Feedback:** Same cause as *The first bouncy press turns the LED on exactly once, within 100 ms.* (`to_edge_count`). Same root cause: no toggle happens during the press, so no delay value can be under 100 ms.
- **Where to look:** toggle\_on\_release.ino:27

### ❌ The first bouncy press turns the LED on exactly once, within 100 ms. (`to_edge_count`)

- **Why:** measured 0, but expected = 1
- **Feedback:** In loop(), the toggle action is gated by \`if (stable == HIGH)\` (line 27), which fires when the button is released rather than when it is pressed (stable == LOW, the FALLING edge the grader is watching for). So a press alone produces zero D13 edges within the 500 ms window, matching the measured 0 instead of 1. Change the condition to trigger on \`stable == LOW\` so the toggle happens on press.
- **Where to look:** toggle\_on\_release.ino:27

### ❌ After the first press the sketch prints ON on its own line on Serial1 at 9600 baud. (`text`)

- **Why:** received "", but expected matches /^ON\\r?\\n$/
- **Feedback:** Same cause as *The first bouncy press turns the LED on exactly once, within 100 ms.* (`to_edge_count`). Same root cause: since the toggle (and the Serial1.println on line 30) only fires on release, nothing is printed during the press phase, giving an empty string instead of "ON".
- **Where to look:** toggle\_on\_release.ino:30

### ❌ The LED stays on after the first press. (`final_level`)

- **Why:** measured 0, but expected = 1
- **Feedback:** Same cause as *The first bouncy press turns the LED on exactly once, within 100 ms.* (`to_edge_count`). Same root cause: because the LED is only turned on at release (not press), it is still LOW at the point this check samples it.
- **Where to look:** toggle\_on\_release.ino:29

### ❌ Releasing the button, even with bounce, does not change the LED. (`edge_count`)

- **Why:** measured 1, but expected = 0
- **Feedback:** Same cause as *The first bouncy press turns the LED on exactly once, within 100 ms.* (`to_edge_count`). Same root cause: the release (rising edge on D2) is exactly when \`stable == HIGH\` becomes true, so the code toggles the LED at release instead of at press, producing an unwanted edge here.
- **Where to look:** toggle\_on\_release.ino:27

### ❌ Releasing the button prints nothing on Serial1. (`byte_count`)

- **Why:** measured 4, but expected = 0
- **Feedback:** Same cause as *The first bouncy press turns the LED on exactly once, within 100 ms.* (`to_edge_count`). Same root cause: the release triggers the misplaced toggle block, which also calls Serial1.println (line 30), printing "ON\\r\\n" (4 bytes) when the release should be silent.
- **Where to look:** toggle\_on\_release.ino:30

### ❌ The second bouncy press turns the LED off exactly once, within 100 ms. (`delay_ms`)

- **Why:** measured no value (null), but expected any value (not null)
- **Feedback:** Same cause as *The first bouncy press turns the LED on exactly once, within 100 ms.* (`to_edge_count`). Same root cause: the second press, like the first, does not trigger the toggle because it only happens on release, so no delay is recorded.
- **Where to look:** toggle\_on\_release.ino:27

### ❌ The second bouncy press turns the LED off exactly once, within 100 ms. (`delay_ms`)

- **Why:** nothing was measured for 'delay\_ms' (null, e.g. no signal or no response); expected ≤ 100 ms
- **Feedback:** Same cause as *The first bouncy press turns the LED on exactly once, within 100 ms.* (`to_edge_count`). Same root cause: no edge occurs during the second press window because the toggle is tied to release.
- **Where to look:** toggle\_on\_release.ino:27

### ❌ The second bouncy press turns the LED off exactly once, within 100 ms. (`to_edge_count`)

- **Why:** measured 0, but expected = 1
- **Feedback:** Same cause as *The first bouncy press turns the LED on exactly once, within 100 ms.* (`to_edge_count`). Same root cause: the second press produces zero D13 edges for the same reason as the first press.
- **Where to look:** toggle\_on\_release.ino:27

### ❌ After the second press the sketch prints OFF on its own line on Serial1. (`text`)

- **Why:** received "", but expected matches /^OFF\\r?\\n$/
- **Feedback:** Same cause as *The first bouncy press turns the LED on exactly once, within 100 ms.* (`to_edge_count`). Same root cause: no print occurs during the press phase since the toggle/print block only runs on release.
- **Where to look:** toggle\_on\_release.ino:30

### ❌ The LED stays off after the second press. (`final_level`)

- **Why:** measured 1, but expected = 0
- **Feedback:** Same cause as *The first bouncy press turns the LED on exactly once, within 100 ms.* (`to_edge_count`). Same root cause: because the earlier release already toggled the LED on (see release\_no\_toggle), the LED is now out of sync and reads HIGH (1) here instead of the expected OFF state.
- **Where to look:** toggle\_on\_release.ino:27

## Not graded automatically

- **Implement debouncing in software, without blocking delay() calls.**: How the debouncing is coded can't be seen from the pins. Only how it behaves (one toggle per bouncy press) is graded.
- **Comment your code.**: Code style and comments can't be measured electrically.

## Assumptions the grader made

- The handout gives no number for 'quickly', so the LED must change within 100 ms of the first press edge, which is about when people start to notice a delay.
- Each press and the first release are bounced 7 times at 1 ms (7 ms of bounce) to check debouncing.
- Serial lines may end in either \\n or \\r\\n (println style), and nothing else may be printed during a toggle.
- The LED is active-high (HIGH = on), as with the Nano 33 BLE on-board LED on D13.
- The 'exactly once' check counts every LED edge for 500 ms after the press, so a sketch that toggles again late is also caught.
