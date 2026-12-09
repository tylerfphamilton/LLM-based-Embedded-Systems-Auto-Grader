# Autograder report: uart_id_opus_p

**Submission:** `usb_serial`  
**Result: 4 of 11 checks passed** · 7 failed · 0 borderline · 0 could not be measured

> Serial1 (9600 8N1) command responder: ID?, SUM?, HEX? answered with per-student values, ERR for unknown commands, empty lines ignored, no extra output.

| Requirement | Quantity | Expected | Measured | Verdict |
|---|---|---|---|---|
| The sketch prints nothing on Serial1 after start-up (no start-up message or debug output). | `byte_count` | = 0 | 0 | ✅ PASS |
| Sending 'ID?' ending in \\n gets your 9-digit ID (with leading zeros) back as one line. | `text` | matches /^000580274\\r?\\n$/ | "" | ❌ FAIL |
| Sending 'ID?' ending in \\n gets your 9-digit ID (with leading zeros) back as one line. | `framing_errors` | = 0 | 0 | ✅ PASS |
| Sending 'SUM?' ending in \\r\\n gets the sum of your ID's digits back as one line. | `text` | matches /^26\\r?\\n$/ | "" | ❌ FAIL |
| Sending 'HEX?' gets your ID as upper-case hex with no leading zeros back as one line. | `text` | matches /^8DAB2\\r?\\n$/ | "" | ❌ FAIL |
| Sending 'HEX?' ending in \\r\\n also gets the hex ID back (the \\r is not part of the command). | `text` | matches /^8DAB2\\r?\\n$/ | "" | ❌ FAIL |
| An unknown command gets 'ERR' back as one line. | `text` | matches /^ERR\\r?\\n$/ | "" | ❌ FAIL |
| Empty lines are ignored and get no reply. | `byte_count` | = 0 | 0 | ✅ PASS |
| Sending 'SUM?' ending in \\n also gets the digit sum back. | `text` | matches /^26\\r?\\n$/ | "" | ❌ FAIL |
| The sketch keeps answering: 'ID?' sent again (ending in \\r\\n) still gets your ID back. | `text` | matches /^000580274\\r?\\n$/ | "" | ❌ FAIL |
| The sketch keeps answering: 'ID?' sent again (ending in \\r\\n) still gets your ID back. | `framing_errors` | = 0 | 0 | ✅ PASS |

## What to fix

### ❌ Sending 'ID?' ending in \\n gets your 9-digit ID (with leading zeros) back as one line. (`text`)

- **Why:** received "", but expected matches /^000580274\\r?\\n$/
- **Feedback:** The assignment requires responses on Serial1, but the sketch calls Serial.begin() in setup() and uses Serial.read()/Serial.println() everywhere in loop() and handle(). Since the test harness is reading from Serial1, none of the bytes written to the USB Serial port ever reach it, so every response comes back empty. Check setup() line 24 and all Serial.\* calls in loop()/handle() and change them to Serial1.
- **Where to look:** usb\_serial.ino:24

### ❌ Sending 'SUM?' ending in \\r\\n gets the sum of your ID's digits back as one line. (`text`)

- **Why:** received "", but expected matches /^26\\r?\\n$/
- **Feedback:** Same cause as *Sending 'ID?' ending in \\n gets your 9-digit ID (with leading zeros) back as one line.* (`text`). Same cause: code talks to Serial instead of Serial1.
- **Where to look:** usb\_serial.ino:24

### ❌ Sending 'HEX?' gets your ID as upper-case hex with no leading zeros back as one line. (`text`)

- **Why:** received "", but expected matches /^8DAB2\\r?\\n$/
- **Feedback:** Same cause as *Sending 'ID?' ending in \\n gets your 9-digit ID (with leading zeros) back as one line.* (`text`). Same cause: code talks to Serial instead of Serial1.
- **Where to look:** usb\_serial.ino:24

### ❌ Sending 'HEX?' ending in \\r\\n also gets the hex ID back (the \\r is not part of the command). (`text`)

- **Why:** received "", but expected matches /^8DAB2\\r?\\n$/
- **Feedback:** Same cause as *Sending 'ID?' ending in \\n gets your 9-digit ID (with leading zeros) back as one line.* (`text`). Same cause: code talks to Serial instead of Serial1.
- **Where to look:** usb\_serial.ino:24

### ❌ An unknown command gets 'ERR' back as one line. (`text`)

- **Why:** received "", but expected matches /^ERR\\r?\\n$/
- **Feedback:** Same cause as *Sending 'ID?' ending in \\n gets your 9-digit ID (with leading zeros) back as one line.* (`text`). Same cause: code talks to Serial instead of Serial1.
- **Where to look:** usb\_serial.ino:24

### ❌ Sending 'SUM?' ending in \\n also gets the digit sum back. (`text`)

- **Why:** received "", but expected matches /^26\\r?\\n$/
- **Feedback:** Same cause as *Sending 'ID?' ending in \\n gets your 9-digit ID (with leading zeros) back as one line.* (`text`). Same cause: code talks to Serial instead of Serial1.
- **Where to look:** usb\_serial.ino:24

### ❌ The sketch keeps answering: 'ID?' sent again (ending in \\r\\n) still gets your ID back. (`text`)

- **Why:** received "", but expected matches /^000580274\\r?\\n$/
- **Feedback:** Same cause as *Sending 'ID?' ending in \\n gets your 9-digit ID (with leading zeros) back as one line.* (`text`). Same cause: code talks to Serial instead of Serial1.
- **Where to look:** usb\_serial.ino:24

## Not graded automatically

- **Comment your code.**: Code comments cannot be observed electrically.

## Assumptions the grader made

- The handout does not define 'promptly'; each reply must arrive within a 500 ms window after the command is sent.
- A reply is accepted with either a \\r\\n or a \\n line ending, and nothing else may be sent in the window.
- Silence at start-up is checked for 1000 ms after the 1000 ms boot wait; output sent earlier than that is not seen.
- Answering for as long as the board is powered is checked by sending ID? again at the end of the test; longer operation is not tested.
