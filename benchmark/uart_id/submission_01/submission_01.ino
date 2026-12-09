// Lab 5: student ID responder (Serial1, 9600 8N1)
//
// Lines are read with readBytesUntil('\n'); a trailing '\r' (from CRLF)
// is removed before comparing. Empty lines get no reply.
// Replies are formatted with snprintf:
//   ID   -> the ID string as-is (keeps the leading zeros)
//   SUM  -> digit sum, computed at startup
//   HEX  -> "%lX" gives upper-case hex without leading zeros

const char ID_STR[] = "000318462";

char line[32];
char out[16];
int digitSum = 0;
unsigned long idValue = 0;

void setup() {
  Serial1.begin(9600);
  for (int i = 0; ID_STR[i]; i++) {
    digitSum += ID_STR[i] - '0';
    idValue = idValue * 10 + (ID_STR[i] - '0');
  }
}

void loop() {
  if (!Serial1.available()) return;

  size_t n = Serial1.readBytesUntil('\n', line, sizeof(line) - 1);
  if (n > 0 && line[n - 1] == '\r') n--;   // strip CR of a CRLF ending
  line[n] = '\0';
  if (n == 0) return;                      // empty line

  if (strcmp(line, "ID?") == 0) {
    Serial1.println(ID_STR);
  } else if (strcmp(line, "SUM?") == 0) {
    snprintf(out, sizeof(out), "%d", digitSum);
    Serial1.println(out);
  } else if (strcmp(line, "HEX?") == 0) {
    snprintf(out, sizeof(out), "%lX", idValue);
    Serial1.println(out);
  } else {
    Serial1.println("ERR");
  }
}
