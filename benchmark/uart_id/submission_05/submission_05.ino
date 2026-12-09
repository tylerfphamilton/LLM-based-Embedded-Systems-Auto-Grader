/*
 * Lab 5: "student ID" responder
 *
 * Serial1, 9600 8N1. Bytes go into a fixed buffer until '\n'.
 *   - '\r' is skipped, so LF and CRLF endings both work
 *   - empty lines are ignored
 *   - a line longer than the buffer is thrown away and answered with ERR
 *
 * Replies (computed in setup() from the ID string):
 *   ID?  -> 000782046
 *   SUM? -> sum of the digits
 *   HEX? -> sprintf "%lX" (upper case, no leading zeros)
 */

#define LINE_MAX 24

static const char STUDENT_ID[] = "000782046";

static char lineBuf[LINE_MAX];
static int  lineLen = 0;
static bool overflow = false;

static char sumStr[8];
static char hexStr[12];

static void reply(const char *cmd) {
  if (overflow) {
    Serial1.println("ERR");
    return;
  }
  switch (cmd[0]) {
    case 'I':
      if (strcmp(cmd, "ID?") == 0)  { Serial1.println(STUDENT_ID); return; }
      break;
    case 'S':
      if (strcmp(cmd, "SUM?") == 0) { Serial1.println(sumStr); return; }
      break;
    case 'H':
      if (strcmp(cmd, "HEX?") == 0) { Serial1.println(hexStr); return; }
      break;
  }
  Serial1.println("ERR");
}

void setup() {
  Serial1.begin(9600);

  int sum = 0;
  unsigned long value = 0;
  for (const char *p = STUDENT_ID; *p; p++) {
    sum += *p - '0';
    value = value * 10 + (*p - '0');
  }
  sprintf(sumStr, "%d", sum);
  sprintf(hexStr, "%lX", value);
}

void loop() {
  while (Serial1.available()) {
    char c = Serial1.read();

    if (c == '\r') continue;

    if (c == '\n') {
      lineBuf[lineLen] = '\0';
      if (lineLen > 0 || overflow) {
        reply(lineBuf);
      }
      lineLen = 0;
      overflow = false;
    } else if (lineLen < LINE_MAX - 1) {
      lineBuf[lineLen++] = c;
    } else {
      overflow = true;
    }
  }
}
