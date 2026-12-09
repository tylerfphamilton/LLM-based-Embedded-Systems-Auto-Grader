# Autograder report: button_toggle_opus_c

**Submission:** `submission_05`  
**Result: 12 of 20 checks passed** · 8 failed · 0 borderline · 0 could not be measured

> Debounced push-button toggle of the D13 LED with ON/OFF reports on Serial1 at 9600 baud. Checks the LED is off at start, that bouncy presses toggle exactly once and quickly, that bouncy releases do not toggle, the serial messages, and the internal pull-up on D2.

| Requirement | Quantity | Expected | Measured | Verdict |
|---|---|---|---|---|
| The LED is off after reset and stays off while the button is not pressed. | `final_level` | = 0 | 0 | ✅ PASS |
| The LED is off after reset and stays off while the button is not pressed. | `edge_count` | = 0 | 0 | ✅ PASS |
| The first bouncy press turns the LED on exactly once, within 100 ms. | `delay_ms` | any value (not null) | 0.047 ms | ✅ PASS |
| The first bouncy press turns the LED on exactly once, within 100 ms. | `delay_ms` | ≤ 100 ms | 0.047 ms | ✅ PASS |
| The first bouncy press turns the LED on exactly once, within 100 ms. | `to_edge_count` | = 1 | 2 | ❌ FAIL |
| After the first press the sketch prints ON on its own line on Serial1 at 9600 baud. | `text` | matches /^ON\\r?\\n$/ | "ON\\r\\nOFF\\r\\n" | ❌ FAIL |
| After the first press the sketch prints ON on its own line on Serial1 at 9600 baud. | `framing_errors` | = 0 | 0 | ✅ PASS |
| The LED stays on after the first press. | `final_level` | = 1 | 0 | ❌ FAIL |
| The LED stays on after the first press. | `edge_count` | = 0 | 0 | ✅ PASS |
| Releasing the button, even with bounce, does not change the LED. | `edge_count` | = 0 | 2 | ❌ FAIL |
| Releasing the button, even with bounce, does not change the LED. | `final_level` | = 1 | 0 | ❌ FAIL |
| Releasing the button prints nothing on Serial1. | `byte_count` | = 0 | 9 | ❌ FAIL |
| The second bouncy press turns the LED off exactly once, within 100 ms. | `delay_ms` | any value (not null) | 0.034 ms | ✅ PASS |
| The second bouncy press turns the LED off exactly once, within 100 ms. | `delay_ms` | ≤ 100 ms | 0.034 ms | ✅ PASS |
| The second bouncy press turns the LED off exactly once, within 100 ms. | `to_edge_count` | = 1 | 2 | ❌ FAIL |
| After the second press the sketch prints OFF on its own line on Serial1. | `text` | matches /^OFF\\r?\\n$/ | "ON\\r\\nOFF\\r\\n" | ❌ FAIL |
| After the second press the sketch prints OFF on its own line on Serial1. | `framing_errors` | = 0 | 0 | ✅ PASS |
| The LED stays off after the second press. | `final_level` | = 0 | 0 | ✅ PASS |
| The LED stays off after the second press. | `edge_count` | = 0 | 0 | ✅ PASS |
| The button pin uses the internal pull-up, so it reads HIGH when the button is not pressed. | `final_level` | = 1 | 1 | ✅ PASS |

## What to fix

### ❌ The first bouncy press turns the LED on exactly once, within 100 ms. (`to_edge_count`)

- **Why:** measured 2, but expected = 1
- **Feedback:** kDebounce is declared as 5 (line 15) and compared directly against a micros() timestamp (line 40, 'now - tChange \>= kDebounce'), so the debounce window is actually 5 microseconds, not 5 milliseconds. That is far too short to filter switch bounce, so each bouncy edge of the first press is treated as settled and toggles the LED again almost immediately (2 edges measured instead of 1), flipping it back off and printing both ON and OFF.
- **Where to look:** submission\_05.ino:15

### ❌ After the first press the sketch prints ON on its own line on Serial1 at 9600 baud. (`text`)

- **Why:** received "ON\\r\\nOFF\\r\\n", but expected matches /^ON\\r?\\n$/
- **Feedback:** Same cause as *The first bouncy press turns the LED on exactly once, within 100 ms.* (`to_edge_count`). Same debounce-units bug: the bounce on the first press is not filtered, so the code toggles twice and prints both 'ON' and 'OFF' instead of just 'ON'.
- **Where to look:** submission\_05.ino:15

### ❌ The LED stays on after the first press. (`final_level`)

- **Why:** measured 0, but expected = 1
- **Feedback:** Same cause as *The first bouncy press turns the LED on exactly once, within 100 ms.* (`to_edge_count`). Because the debounce window (line 15/40) is 1000x too short, the bounce during the first press causes a second toggle that turns the LED back off before the check reads its level.
- **Where to look:** submission\_05.ino:40

### ❌ Releasing the button, even with bounce, does not change the LED. (`edge_count`)

- **Why:** measured 2, but expected = 0
- **Feedback:** Same cause as *The first bouncy press turns the LED on exactly once, within 100 ms.* (`to_edge_count`). The same undersized debounce window means release bounce is also not filtered, so the release itself toggles the LED (and reprints a message) instead of being ignored.
- **Where to look:** submission\_05.ino:15

### ❌ Releasing the button, even with bounce, does not change the LED. (`final_level`)

- **Why:** measured 0, but expected = 1
- **Feedback:** Same cause as *The first bouncy press turns the LED on exactly once, within 100 ms.* (`to_edge_count`). Consequence of the same debounce bug: the unfiltered release toggles the LED to the wrong level.
- **Where to look:** submission\_05.ino:15

### ❌ Releasing the button prints nothing on Serial1. (`byte_count`)

- **Why:** measured 9, but expected = 0
- **Feedback:** Same cause as *The first bouncy press turns the LED on exactly once, within 100 ms.* (`to_edge_count`). Because release bounce is not filtered (same 5-microsecond debounce bug), the release incorrectly triggers Serial1.println on line 45, producing unwanted bytes.
- **Where to look:** submission\_05.ino:45

### ❌ The second bouncy press turns the LED off exactly once, within 100 ms. (`to_edge_count`)

- **Why:** measured 2, but expected = 1
- **Feedback:** Same cause as *The first bouncy press turns the LED on exactly once, within 100 ms.* (`to_edge_count`). Same root cause: the second press's bounce is not debounced either, so it toggles twice instead of once.
- **Where to look:** submission\_05.ino:15

### ❌ After the second press the sketch prints OFF on its own line on Serial1. (`text`)

- **Why:** received "ON\\r\\nOFF\\r\\n", but expected matches /^OFF\\r?\\n$/
- **Feedback:** Same cause as *The first bouncy press turns the LED on exactly once, within 100 ms.* (`to_edge_count`). Same root cause: the extra untoggled bounce edge causes both 'ON' and 'OFF' to be printed instead of only 'OFF'.
- **Where to look:** submission\_05.ino:15

## Not graded automatically

- **Implement debouncing in software, without blocking delay() calls.**: How the debouncing is coded can't be seen from the pins. Only how it behaves (one toggle per bouncy press) is graded.
- **Comment your code.**: Code style and comments can't be measured electrically.

## Assumptions the grader made

- The handout gives no number for 'quickly', so the LED must change within 100 ms of the first press edge, which is about when people start to notice a delay.
- Each press and the first release are bounced 7 times at 1 ms (7 ms of bounce) to check debouncing.
- Serial lines may end in either \\n or \\r\\n (println style), and nothing else may be printed during a toggle.
- The LED is active-high (HIGH = on), as with the Nano 33 BLE on-board LED on D13.
- The 'exactly once' check counts every LED edge for 500 ms after the press, so a sketch that toggles again late is also caught.
