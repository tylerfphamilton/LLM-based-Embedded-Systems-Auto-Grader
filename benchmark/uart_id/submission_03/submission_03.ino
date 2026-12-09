// Lab 5 - ID responder over Serial1 (9600 baud)
//
// The ID is stored as a number. For the ID? reply it is printed with
// "%09lu" so it is always 9 digits with the leading zeros put back.
// SUM is computed with % 10 / 10 on the number (leading zeros add 0).
// HEX uses Serial1.print(value, HEX), which prints upper-case digits.
//
// Both '\r' and '\n' end a command; an empty command is ignored, so a
// CRLF line ending just produces one command plus one ignored empty one.

const unsigned long STUDENT_ID = 204689UL;   // 000204689

char cmd[20];
uint8_t len = 0;

int digitSum(unsigned long v) {
  int s = 0;
  while (v > 0) {
    s += v % 10;
    v /= 10;
  }
  return s;
}

void execute() {
  if (strcmp(cmd, "ID?") == 0) {
    char buf[12];
    snprintf(buf, sizeof(buf), "%09lu", STUDENT_ID);
    Serial1.println(buf);
  } else if (strcmp(cmd, "SUM?") == 0) {
    Serial1.println(digitSum(STUDENT_ID));
  } else if (strcmp(cmd, "HEX?") == 0) {
    Serial1.println(STUDENT_ID, HEX);
  } else {
    Serial1.println("ERR");
  }
}

void setup() {
  Serial1.begin(9600);
}

void loop() {
  while (Serial1.available()) {
    char c = (char)Serial1.read();
    if (c == '\r' || c == '\n') {
      if (len > 0) {
        cmd[len] = '\0';
        execute();
        len = 0;
      }
    } else if (len < sizeof(cmd) - 1) {
      cmd[len++] = c;
    }
  }
}
