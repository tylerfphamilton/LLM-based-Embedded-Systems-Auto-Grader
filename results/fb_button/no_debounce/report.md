# Autograder report: button_toggle_opus_c

**Submission:** `no_debounce`  
**Result: 12 of 20 checks passed** · 8 failed · 0 borderline · 0 could not be measured

> Debounced push-button toggle of the D13 LED with ON/OFF reports on Serial1 at 9600 baud. Checks the LED is off at start, that bouncy presses toggle exactly once and quickly, that bouncy releases do not toggle, the serial messages, and the internal pull-up on D2.

| Requirement | Quantity | Expected | Measured | Verdict |
|---|---|---|---|---|
| The LED is off after reset and stays off while the button is not pressed. | `final_level` | = 0 | 0 | ✅ PASS |
| The LED is off after reset and stays off while the button is not pressed. | `edge_count` | = 0 | 0 | ✅ PASS |
| The first bouncy press turns the LED on exactly once, within 100 ms. | `delay_ms` | any value (not null) | 0.011 ms | ✅ PASS |
| The first bouncy press turns the LED on exactly once, within 100 ms. | `delay_ms` | ≤ 100 ms | 0.011 ms | ✅ PASS |
| The first bouncy press turns the LED on exactly once, within 100 ms. | `to_edge_count` | = 1 | 4 | ❌ FAIL |
| After the first press the sketch prints ON on its own line on Serial1 at 9600 baud. | `text` | matches /^ON\\r?\\n$/ | "ON\\r\\nOFF\\r\\nOFF\\r\\n" | ❌ FAIL |
| After the first press the sketch prints ON on its own line on Serial1 at 9600 baud. | `framing_errors` | = 0 | 0 | ✅ PASS |
| The LED stays on after the first press. | `final_level` | = 1 | 0 | ❌ FAIL |
| The LED stays on after the first press. | `edge_count` | = 0 | 0 | ✅ PASS |
| Releasing the button, even with bounce, does not change the LED. | `edge_count` | = 0 | 3 | ❌ FAIL |
| Releasing the button, even with bounce, does not change the LED. | `final_level` | = 1 | 1 | ✅ PASS |
| Releasing the button prints nothing on Serial1. | `byte_count` | = 0 | 13 | ❌ FAIL |
| The second bouncy press turns the LED off exactly once, within 100 ms. | `delay_ms` | any value (not null) | 0.011 ms | ✅ PASS |
| The second bouncy press turns the LED off exactly once, within 100 ms. | `delay_ms` | ≤ 100 ms | 0.011 ms | ✅ PASS |
| The second bouncy press turns the LED off exactly once, within 100 ms. | `to_edge_count` | = 1 | 4 | ❌ FAIL |
| After the second press the sketch prints OFF on its own line on Serial1. | `text` | matches /^OFF\\r?\\n$/ | "OFF\\r\\nOFF\\r\\nON\\r\\n" | ❌ FAIL |
| After the second press the sketch prints OFF on its own line on Serial1. | `framing_errors` | = 0 | 0 | ✅ PASS |
| The LED stays off after the second press. | `final_level` | = 0 | 1 | ❌ FAIL |
| The LED stays off after the second press. | `edge_count` | = 0 | 0 | ✅ PASS |
| The button pin uses the internal pull-up, so it reads HIGH when the button is not pressed. | `final_level` | = 1 | 1 | ✅ PASS |

## What to fix

### ❌ The first bouncy press turns the LED on exactly once, within 100 ms. (`to_edge_count`)

- **Why:** measured 4, but expected = 1
- **Feedback:** The ISR \`buttonPressed()\` (no\_debounce.ino:6-10) toggles \`ledState\` on every FALLING edge with no debounce timer, so each physical press (which bounces several times) fires the interrupt multiple times — here 4 edges instead of 1. Add a debounce check (e.g. ignore interrupts within ~20-50 ms of the previous one using \`millis()\`) before toggling.
- **Where to look:** no\_debounce.ino:6

### ❌ After the first press the sketch prints ON on its own line on Serial1 at 9600 baud. (`text`)

- **Why:** received "ON\\r\\nOFF\\r\\nOFF\\r\\n", but expected matches /^ON\\r?\\n$/
- **Feedback:** _Detailed feedback is not available yet._

### ❌ The LED stays on after the first press. (`final_level`)

- **Why:** measured 0, but expected = 1
- **Feedback:** Same cause as *The first bouncy press turns the LED on exactly once, within 100 ms.* (`to_edge_count`). Because the ISR toggles on every bounce edge, the 4 toggles from the first press leave \`ledState\` back at LOW (even number of toggles) instead of ON; same missing-debounce root cause.
- **Where to look:** no\_debounce.ino:7

### ❌ Releasing the button, even with bounce, does not change the LED. (`edge_count`)

- **Why:** measured 3, but expected = 0
- **Feedback:** Same cause as *The first bouncy press turns the LED on exactly once, within 100 ms.* (`to_edge_count`). The release of the button also produces contact bounce, generating extra FALLING edges that the undebounced ISR treats as new presses, causing 3 unwanted toggles; same missing-debounce root cause.
- **Where to look:** no\_debounce.ino:17

### ❌ Releasing the button prints nothing on Serial1. (`byte_count`)

- **Why:** measured 13, but expected = 0
- **Feedback:** Same cause as *The first bouncy press turns the LED on exactly once, within 100 ms.* (`to_edge_count`). Same missing-debounce cause: release bounce retriggers the ISR, setting \`changed\` and causing \`loop()\` to print extra ON/OFF lines when nothing should be printed.
- **Where to look:** no\_debounce.ino:21

### ❌ The second bouncy press turns the LED off exactly once, within 100 ms. (`to_edge_count`)

- **Why:** measured 4, but expected = 1
- **Feedback:** Same cause as *The first bouncy press turns the LED on exactly once, within 100 ms.* (`to_edge_count`). Same missing-debounce cause: the second press also bounces and re-triggers the ISR 4 times instead of once.
- **Where to look:** no\_debounce.ino:6

### ❌ After the second press the sketch prints OFF on its own line on Serial1. (`text`)

- **Why:** received "OFF\\r\\nOFF\\r\\nON\\r\\n", but expected matches /^OFF\\r?\\n$/
- **Feedback:** _Detailed feedback is not available yet._

### ❌ The LED stays off after the second press. (`final_level`)

- **Why:** measured 1, but expected = 0
- **Feedback:** Same cause as *The first bouncy press turns the LED on exactly once, within 100 ms.* (`to_edge_count`). Same missing-debounce cause: the even/odd number of spurious toggles from bounce leaves the LED ON instead of OFF after the second press.
- **Where to look:** no\_debounce.ino:7

## Not graded automatically

- **Implement debouncing in software, without blocking delay() calls.**: How the debouncing is coded can't be seen from the pins. Only how it behaves (one toggle per bouncy press) is graded.
- **Comment your code.**: Code style and comments can't be measured electrically.

## Assumptions the grader made

- The handout gives no number for 'quickly', so the LED must change within 100 ms of the first press edge, which is about when people start to notice a delay.
- Each press and the first release are bounced 7 times at 1 ms (7 ms of bounce) to check debouncing.
- Serial lines may end in either \\n or \\r\\n (println style), and nothing else may be printed during a toggle.
- The LED is active-high (HIGH = on), as with the Nano 33 BLE on-board LED on D13.
- The 'exactly once' check counts every LED edge for 500 ms after the press, so a sketch that toggles again late is also caught.
