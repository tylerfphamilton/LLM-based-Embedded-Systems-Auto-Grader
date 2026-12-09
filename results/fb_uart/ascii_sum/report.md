# Autograder report: uart_id_opus_p

**Submission:** `ascii_sum`  
**Result: 9 of 11 checks passed** · 2 failed · 0 borderline · 0 could not be measured

> Serial1 (9600 8N1) command responder: ID?, SUM?, HEX? answered with per-student values, ERR for unknown commands, empty lines ignored, no extra output.

| Requirement | Quantity | Expected | Measured | Verdict |
|---|---|---|---|---|
| The sketch prints nothing on Serial1 after start-up (no start-up message or debug output). | `byte_count` | = 0 | 0 | ✅ PASS |
| Sending 'ID?' ending in \\n gets your 9-digit ID (with leading zeros) back as one line. | `text` | matches /^000194726\\r?\\n$/ | "000194726\\r\\n" | ✅ PASS |
| Sending 'ID?' ending in \\n gets your 9-digit ID (with leading zeros) back as one line. | `framing_errors` | = 0 | 0 | ✅ PASS |
| Sending 'SUM?' ending in \\r\\n gets the sum of your ID's digits back as one line. | `text` | matches /^29\\r?\\n$/ | "461\\r\\n" | ❌ FAIL |
| Sending 'HEX?' gets your ID as upper-case hex with no leading zeros back as one line. | `text` | matches /^2F8A6\\r?\\n$/ | "2F8A6\\r\\n" | ✅ PASS |
| Sending 'HEX?' ending in \\r\\n also gets the hex ID back (the \\r is not part of the command). | `text` | matches /^2F8A6\\r?\\n$/ | "2F8A6\\r\\n" | ✅ PASS |
| An unknown command gets 'ERR' back as one line. | `text` | matches /^ERR\\r?\\n$/ | "ERR\\r\\n" | ✅ PASS |
| Empty lines are ignored and get no reply. | `byte_count` | = 0 | 0 | ✅ PASS |
| Sending 'SUM?' ending in \\n also gets the digit sum back. | `text` | matches /^29\\r?\\n$/ | "461\\r\\n" | ❌ FAIL |
| The sketch keeps answering: 'ID?' sent again (ending in \\r\\n) still gets your ID back. | `text` | matches /^000194726\\r?\\n$/ | "000194726\\r\\n" | ✅ PASS |
| The sketch keeps answering: 'ID?' sent again (ending in \\r\\n) still gets your ID back. | `framing_errors` | = 0 | 0 | ✅ PASS |

## What to fix

### ❌ Sending 'SUM?' ending in \\r\\n gets the sum of your ID's digits back as one line. (`text`)

- **Why:** received "461\\r\\n", but expected matches /^29\\r?\\n$/
- **Feedback:** The SUM? reply is computed in setup() at ascii\_sum.ino:26 as \`idDigitSum += studentId\[i\];\`, which adds the raw ASCII character codes of the ID string instead of the numeric digit values. Each digit character's ASCII code is 48 ('0') higher than its value, so the sum comes out far too large (461 instead of 29). Fix by subtracting '0' from each character, e.g. \`idDigitSum += studentId\[i\] - '0';\`.
- **Where to look:** ascii\_sum.ino:26

### ❌ Sending 'SUM?' ending in \\n also gets the digit sum back. (`text`)

- **Why:** received "461\\r\\n", but expected matches /^29\\r?\\n$/
- **Feedback:** Same cause as *Sending 'SUM?' ending in \\r\\n gets the sum of your ID's digits back as one line.* (`text`). Same root cause as the SUM? CRLF check: the digit sum is computed from raw ASCII codes rather than digit values.
- **Where to look:** ascii\_sum.ino:26

## Not graded automatically

- **Comment your code.**: Code comments cannot be observed electrically.

## Assumptions the grader made

- The handout does not define 'promptly'; each reply must arrive within a 500 ms window after the command is sent.
- A reply is accepted with either a \\r\\n or a \\n line ending, and nothing else may be sent in the window.
- Silence at start-up is checked for 1000 ms after the 1000 ms boot wait; output sent earlier than that is not seen.
- Answering for as long as the board is powered is checked by sending ID? again at the end of the test; longer operation is not tested.
