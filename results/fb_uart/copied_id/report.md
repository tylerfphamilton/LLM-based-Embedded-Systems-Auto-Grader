# Autograder report: uart_id_opus_p

**Submission:** `copied_id`  
**Result: 5 of 11 checks passed** · 6 failed · 0 borderline · 0 could not be measured

> Serial1 (9600 8N1) command responder: ID?, SUM?, HEX? answered with per-student values, ERR for unknown commands, empty lines ignored, no extra output.

| Requirement | Quantity | Expected | Measured | Verdict |
|---|---|---|---|---|
| The sketch prints nothing on Serial1 after start-up (no start-up message or debug output). | `byte_count` | = 0 | 0 | ✅ PASS |
| Sending 'ID?' ending in \\n gets your 9-digit ID (with leading zeros) back as one line. | `text` | matches /^000638205\\r?\\n$/ | "000412387\\r\\n" | ❌ FAIL |
| Sending 'ID?' ending in \\n gets your 9-digit ID (with leading zeros) back as one line. | `framing_errors` | = 0 | 0 | ✅ PASS |
| Sending 'SUM?' ending in \\r\\n gets the sum of your ID's digits back as one line. | `text` | matches /^24\\r?\\n$/ | "25\\r\\n" | ❌ FAIL |
| Sending 'HEX?' gets your ID as upper-case hex with no leading zeros back as one line. | `text` | matches /^9BCFD\\r?\\n$/ | "64AE3\\r\\n" | ❌ FAIL |
| Sending 'HEX?' ending in \\r\\n also gets the hex ID back (the \\r is not part of the command). | `text` | matches /^9BCFD\\r?\\n$/ | "64AE3\\r\\n" | ❌ FAIL |
| An unknown command gets 'ERR' back as one line. | `text` | matches /^ERR\\r?\\n$/ | "ERR\\r\\n" | ✅ PASS |
| Empty lines are ignored and get no reply. | `byte_count` | = 0 | 0 | ✅ PASS |
| Sending 'SUM?' ending in \\n also gets the digit sum back. | `text` | matches /^24\\r?\\n$/ | "25\\r\\n" | ❌ FAIL |
| The sketch keeps answering: 'ID?' sent again (ending in \\r\\n) still gets your ID back. | `text` | matches /^000638205\\r?\\n$/ | "000412387\\r\\n" | ❌ FAIL |
| The sketch keeps answering: 'ID?' sent again (ending in \\r\\n) still gets your ID back. | `framing_errors` | = 0 | 0 | ✅ PASS |

## What to fix

### ❌ Sending 'ID?' ending in \\n gets your 9-digit ID (with leading zeros) back as one line. (`text`)

- **Why:** received "000412387\\r\\n", but expected matches /^000638205\\r?\\n$/
- **Feedback:** Your code replies with the ID string stored in the \#define MY\_ID "000412387" (sketch.ino line 5), but the grader expected a different 9-digit ID for your account. Since SUM? and HEX? are both derived from MY\_ID, every value you send is consistently wrong by the same root cause: check that the constant on line 5 actually matches the ID you were assigned (not a copied or placeholder value).
- **Where to look:** copied\_id.ino:5

### ❌ Sending 'SUM?' ending in \\r\\n gets the sum of your ID's digits back as one line. (`text`)

- **Why:** received "25\\r\\n", but expected matches /^24\\r?\\n$/
- **Feedback:** Same cause as *Sending 'ID?' ending in \\n gets your 9-digit ID (with leading zeros) back as one line.* (`text`). Same cause: sumDigits() correctly sums the digits of MY\_ID, but MY\_ID itself is wrong, so 25 is produced instead of the expected 24.
- **Where to look:** copied\_id.ino:5

### ❌ Sending 'HEX?' gets your ID as upper-case hex with no leading zeros back as one line. (`text`)

- **Why:** received "64AE3\\r\\n", but expected matches /^9BCFD\\r?\\n$/
- **Feedback:** Same cause as *Sending 'ID?' ending in \\n gets your 9-digit ID (with leading zeros) back as one line.* (`text`). Same cause: HEX? converts MY\_ID to hex correctly, but since MY\_ID is wrong the hex output (64AE3) differs from the expected value (9BCFD).
- **Where to look:** copied\_id.ino:5

### ❌ Sending 'HEX?' ending in \\r\\n also gets the hex ID back (the \\r is not part of the command). (`text`)

- **Why:** received "64AE3\\r\\n", but expected matches /^9BCFD\\r?\\n$/
- **Feedback:** Same cause as *Sending 'ID?' ending in \\n gets your 9-digit ID (with leading zeros) back as one line.* (`text`). Same cause as above: wrong MY\_ID constant produces an incorrect hex value regardless of line ending.
- **Where to look:** copied\_id.ino:5

### ❌ Sending 'SUM?' ending in \\n also gets the digit sum back. (`text`)

- **Why:** received "25\\r\\n", but expected matches /^24\\r?\\n$/
- **Feedback:** Same cause as *Sending 'ID?' ending in \\n gets your 9-digit ID (with leading zeros) back as one line.* (`text`). Same cause as above: the digit sum is computed from the wrong MY\_ID constant.
- **Where to look:** copied\_id.ino:5

### ❌ The sketch keeps answering: 'ID?' sent again (ending in \\r\\n) still gets your ID back. (`text`)

- **Why:** received "000412387\\r\\n", but expected matches /^000638205\\r?\\n$/
- **Feedback:** Same cause as *Sending 'ID?' ending in \\n gets your 9-digit ID (with leading zeros) back as one line.* (`text`). Same cause as above: the ID reply is still built from the incorrect MY\_ID constant on the second request.
- **Where to look:** copied\_id.ino:5

## Not graded automatically

- **Comment your code.**: Code comments cannot be observed electrically.

## Assumptions the grader made

- The handout does not define 'promptly'; each reply must arrive within a 500 ms window after the command is sent.
- A reply is accepted with either a \\r\\n or a \\n line ending, and nothing else may be sent in the window.
- Silence at start-up is checked for 1000 ms after the 1000 ms boot wait; output sent earlier than that is not seen.
- Answering for as long as the board is powered is checked by sending ID? again at the end of the test; longer operation is not tested.
