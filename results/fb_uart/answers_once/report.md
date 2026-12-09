# Autograder report: uart_id_opus_p

**Submission:** `answers_once`  
**Result: 5 of 11 checks passed** · 6 failed · 0 borderline · 0 could not be measured

> Serial1 (9600 8N1) command responder: ID?, SUM?, HEX? answered with per-student values, ERR for unknown commands, empty lines ignored, no extra output.

| Requirement | Quantity | Expected | Measured | Verdict |
|---|---|---|---|---|
| The sketch prints nothing on Serial1 after start-up (no start-up message or debug output). | `byte_count` | = 0 | 0 | ✅ PASS |
| Sending 'ID?' ending in \\n gets your 9-digit ID (with leading zeros) back as one line. | `text` | matches /^000903317\\r?\\n$/ | "000903317\\r\\n" | ✅ PASS |
| Sending 'ID?' ending in \\n gets your 9-digit ID (with leading zeros) back as one line. | `framing_errors` | = 0 | 0 | ✅ PASS |
| Sending 'SUM?' ending in \\r\\n gets the sum of your ID's digits back as one line. | `text` | matches /^23\\r?\\n$/ | "" | ❌ FAIL |
| Sending 'HEX?' gets your ID as upper-case hex with no leading zeros back as one line. | `text` | matches /^DC895\\r?\\n$/ | "" | ❌ FAIL |
| Sending 'HEX?' ending in \\r\\n also gets the hex ID back (the \\r is not part of the command). | `text` | matches /^DC895\\r?\\n$/ | "" | ❌ FAIL |
| An unknown command gets 'ERR' back as one line. | `text` | matches /^ERR\\r?\\n$/ | "" | ❌ FAIL |
| Empty lines are ignored and get no reply. | `byte_count` | = 0 | 0 | ✅ PASS |
| Sending 'SUM?' ending in \\n also gets the digit sum back. | `text` | matches /^23\\r?\\n$/ | "" | ❌ FAIL |
| The sketch keeps answering: 'ID?' sent again (ending in \\r\\n) still gets your ID back. | `text` | matches /^000903317\\r?\\n$/ | "" | ❌ FAIL |
| The sketch keeps answering: 'ID?' sent again (ending in \\r\\n) still gets your ID back. | `framing_errors` | = 0 | 0 | ✅ PASS |

## What to fix

### ❌ Sending 'SUM?' ending in \\r\\n gets the sum of your ID's digits back as one line. (`text`)

- **Why:** received "", but expected matches /^23\\r?\\n$/
- **Feedback:** The command-reading and reply logic lives entirely inside setup() (lines 25-33), which runs only once at startup and answers only the very first line it receives. Since loop() (line 36-37) is empty, no further input is ever read or replied to after that first command, so every subsequent command (SUM?, HEX?, ERR, repeated ID?) gets no response at all.
- **Where to look:** answers\_once.ino:27

### ❌ Sending 'HEX?' gets your ID as upper-case hex with no leading zeros back as one line. (`text`)

- **Why:** received "", but expected matches /^DC895\\r?\\n$/
- **Feedback:** Same cause as *Sending 'SUM?' ending in \\r\\n gets the sum of your ID's digits back as one line.* (`text`). Same cause as sum\_crlf.text: setup() already consumed the first command and loop() never reads Serial1 again.
- **Where to look:** answers\_once.ino:27

### ❌ Sending 'HEX?' ending in \\r\\n also gets the hex ID back (the \\r is not part of the command). (`text`)

- **Why:** received "", but expected matches /^DC895\\r?\\n$/
- **Feedback:** Same cause as *Sending 'SUM?' ending in \\r\\n gets the sum of your ID's digits back as one line.* (`text`). Same cause as sum\_crlf.text: no code runs after setup() to read or answer this command.
- **Where to look:** answers\_once.ino:27

### ❌ An unknown command gets 'ERR' back as one line. (`text`)

- **Why:** received "", but expected matches /^ERR\\r?\\n$/
- **Feedback:** Same cause as *Sending 'SUM?' ending in \\r\\n gets the sum of your ID's digits back as one line.* (`text`). Same cause as sum\_crlf.text: the unknown command is sent after the first reply, but setup() has already finished and loop() does nothing.
- **Where to look:** answers\_once.ino:27

### ❌ Sending 'SUM?' ending in \\n also gets the digit sum back. (`text`)

- **Why:** received "", but expected matches /^23\\r?\\n$/
- **Feedback:** Same cause as *Sending 'SUM?' ending in \\r\\n gets the sum of your ID's digits back as one line.* (`text`). Same cause as sum\_crlf.text: this is another command sent after the one-time setup() reply loop has exited.
- **Where to look:** answers\_once.ino:27

### ❌ The sketch keeps answering: 'ID?' sent again (ending in \\r\\n) still gets your ID back. (`text`)

- **Why:** received "", but expected matches /^000903317\\r?\\n$/
- **Feedback:** Same cause as *Sending 'SUM?' ending in \\r\\n gets the sum of your ID's digits back as one line.* (`text`). Same cause as sum\_crlf.text: even though this repeats the ID? command, setup() only answers once, so the second ID? request is never read.
- **Where to look:** answers\_once.ino:27

## Not graded automatically

- **Comment your code.**: Code comments cannot be observed electrically.

## Assumptions the grader made

- The handout does not define 'promptly'; each reply must arrive within a 500 ms window after the command is sent.
- A reply is accepted with either a \\r\\n or a \\n line ending, and nothing else may be sent in the window.
- Silence at start-up is checked for 1000 ms after the 1000 ms boot wait; output sent earlier than that is not seen.
- Answering for as long as the board is powered is checked by sending ID? again at the end of the test; longer operation is not tested.
