# Autograder report: uart_id_opus_p

**Submission:** `lf_only`  
**Result: 7 of 11 checks passed** · 4 failed · 0 borderline · 0 could not be measured

> Serial1 (9600 8N1) command responder: ID?, SUM?, HEX? answered with per-student values, ERR for unknown commands, empty lines ignored, no extra output.

| Requirement | Quantity | Expected | Measured | Verdict |
|---|---|---|---|---|
| The sketch prints nothing on Serial1 after start-up (no start-up message or debug output). | `byte_count` | = 0 | 0 | ✅ PASS |
| Sending 'ID?' ending in \\n gets your 9-digit ID (with leading zeros) back as one line. | `text` | matches /^000851093\\r?\\n$/ | "000851093\\r\\n" | ✅ PASS |
| Sending 'ID?' ending in \\n gets your 9-digit ID (with leading zeros) back as one line. | `framing_errors` | = 0 | 0 | ✅ PASS |
| Sending 'SUM?' ending in \\r\\n gets the sum of your ID's digits back as one line. | `text` | matches /^26\\r?\\n$/ | "ERR\\r\\n" | ❌ FAIL |
| Sending 'HEX?' gets your ID as upper-case hex with no leading zeros back as one line. | `text` | matches /^CFC95\\r?\\n$/ | "CFC95\\r\\n" | ✅ PASS |
| Sending 'HEX?' ending in \\r\\n also gets the hex ID back (the \\r is not part of the command). | `text` | matches /^CFC95\\r?\\n$/ | "ERR\\r\\n" | ❌ FAIL |
| An unknown command gets 'ERR' back as one line. | `text` | matches /^ERR\\r?\\n$/ | "ERR\\r\\n" | ✅ PASS |
| Empty lines are ignored and get no reply. | `byte_count` | = 0 | 5 | ❌ FAIL |
| Sending 'SUM?' ending in \\n also gets the digit sum back. | `text` | matches /^26\\r?\\n$/ | "26\\r\\n" | ✅ PASS |
| The sketch keeps answering: 'ID?' sent again (ending in \\r\\n) still gets your ID back. | `text` | matches /^000851093\\r?\\n$/ | "ERR\\r\\n" | ❌ FAIL |
| The sketch keeps answering: 'ID?' sent again (ending in \\r\\n) still gets your ID back. | `framing_errors` | = 0 | 0 | ✅ PASS |

## What to fix

### ❌ Sending 'SUM?' ending in \\r\\n gets the sum of your ID's digits back as one line. (`text`)

- **Why:** received "ERR\\r\\n", but expected matches /^26\\r?\\n$/
- **Feedback:** Same cause as *The sketch keeps answering: 'ID?' sent again (ending in \\r\\n) still gets your ID back.* (`text`). Same cause: the trailing '\\r' from the \\r\\n line ending is left in cmd, so "SUM?\\r" never matches "SUM?" and the code replies ERR instead of the sum.
- **Where to look:** lf\_only.ino:21

### ❌ Sending 'HEX?' ending in \\r\\n also gets the hex ID back (the \\r is not part of the command). (`text`)

- **Why:** received "ERR\\r\\n", but expected matches /^CFC95\\r?\\n$/
- **Feedback:** Same cause as *The sketch keeps answering: 'ID?' sent again (ending in \\r\\n) still gets your ID back.* (`text`). Same cause: the trailing '\\r' from the \\r\\n line ending is left in cmd, so "HEX?\\r" never matches "HEX?" and the code replies ERR instead of the hex value.
- **Where to look:** lf\_only.ino:21

### ❌ Empty lines are ignored and get no reply. (`byte_count`)

- **Why:** measured 5, but expected = 0
- **Feedback:** Same cause as *The sketch keeps answering: 'ID?' sent again (ending in \\r\\n) still gets your ID back.* (`text`). Same root cause as the CRLF mismatches: when an empty line is sent as just "\\r\\n", readStringUntil('\\n') returns "\\r" (length 1, not 0), so the cmd.length()==0 check on line 23 does not catch it and the sketch falls through to send 'ERR' instead of staying silent. Trimming the trailing '\\r' before the length check would fix this too.
- **Where to look:** lf\_only.ino:23

### ❌ The sketch keeps answering: 'ID?' sent again (ending in \\r\\n) still gets your ID back. (`text`)

- **Why:** received "ERR\\r\\n", but expected matches /^000851093\\r?\\n$/
- **Feedback:** readStringUntil('\\n') only strips the trailing '\\n', so when a line ends in \\r\\n (as in the CRLF test) the '\\r' stays at the end of cmd. That means cmd is "ID?\\r" instead of "ID?", so the comparison cmd == "ID?" on line 27 fails and falls through to the ERR branch. The fix is to trim a trailing '\\r' (e.g. cmd.trim() or check for cmd.endsWith("\\r")) before comparing.
- **Where to look:** lf\_only.ino:21

## Not graded automatically

- **Comment your code.**: Code comments cannot be observed electrically.

## Assumptions the grader made

- The handout does not define 'promptly'; each reply must arrive within a 500 ms window after the command is sent.
- A reply is accepted with either a \\r\\n or a \\n line ending, and nothing else may be sent in the window.
- Silence at start-up is checked for 1000 ms after the 1000 ms boot wait; output sent earlier than that is not seen.
- Answering for as long as the board is powered is checked by sending ID? again at the end of the test; longer operation is not tested.
