# Code-only grade: submission_01

> Baseline: claude-sonnet-5 read the code only (no hardware, no measurement).

| Requirement | Verdict | Reason |
|---|---|---|
| The sketch configures Serial1 (pins D0/D1) for communication at 9600 baud, 8N1, instead of using the USB Serial port. | PASS | Serial1.begin(9600) is called in setup(), and the mbed core's default serial configuration is 8N1, matching the required format on the D0/D1 Serial1 port. (submission\_01.ino:18) |
| On receiving the command ID?, the board replies with the student's own 9-digit university ID, keeping any leading zeros. | PASS | ID\_STR is printed verbatim as a string via Serial1.println(ID\_STR), which preserves any leading zeros since it is stored as a char array rather than a numeric type. (submission\_01.ino:34) |
| On receiving the command SUM?, the board replies with the sum of the digits of the student's ID. | PASS | digitSum is accumulated in setup() by summing (ID\_STR\[i\]-'0') over the ID string's characters, giving the correct digit sum, then printed on SUM?. (submission\_01.ino:20) |
| On receiving the command HEX?, the board replies with the student's ID converted to upper-case hexadecimal, with no leading zeros. | PASS | idValue is built from the ID digits (fits safely in unsigned long for a 9-digit ID) and formatted with "%lX" via snprintf, producing upper-case hex without leading zeros. (submission\_01.ino:39) |
| On receiving any line that is not ID?, SUM?, or HEX?, the board replies with ERR. | PASS | The final else branch replies ERR for any line that doesn't match ID?, SUM?, or HEX?. (submission\_01.ino:41-42) |
| The board accepts command lines terminated by either \\n or \\r\\n, treating the \\r as part of the line ending rather than part of the command. | PASS | readBytesUntil('\\n', ...) reads up to the newline, and a trailing '\\r' from a CRLF ending is explicitly stripped before comparison, so both \\n and \\r\\n endings are accepted. (submission\_01.ino:28-29) |
| The board ignores empty lines (lines containing only a line ending) and does not send any reply for them. | PASS | After stripping the terminator, if n == 0 the function returns without sending any reply, correctly ignoring empty lines. (submission\_01.ino:31) |
| The board replies to each valid command within 100 ms of receiving the line ending. | PASS | The loop has no artificial delays; once Serial1.available() is true, it reads the line and immediately replies, so for the typical short command lines at 9600 baud the reply should be sent well within 100 ms of the line ending. (submission\_01.ino:26-43) |
| The board keeps answering correctly to repeated commands for as long as it stays powered, not only the first time. | PASS | loop() runs repeatedly and reuses the precomputed digitSum/idValue each time, with no one-shot flags or state that would stop it from answering subsequent commands. (submission\_01.ino:25-44) |
| Every reply sent by the board ends with \\r\\n or \\n. | PASS | All replies use Serial1.println(...), which appends \\r\\n after each reply. (submission\_01.ino:34-42) |
| The board prints nothing on Serial1 other than the defined replies, with no start-up message or debug output. | PASS | The only Serial1 writes in the sketch are the four println calls for ID, SUM, HEX, and ERR replies; there is no startup banner or debug print. (submission\_01.ino:17-23) |
