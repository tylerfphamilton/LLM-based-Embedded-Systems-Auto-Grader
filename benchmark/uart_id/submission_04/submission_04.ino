// Lab 5 - serial ID responder
//
// Serial1 at 9600 8N1. Each command is read with readStringUntil('\n').
// If the line ended in CRLF, the string still has the '\r' on the end,
// so it is removed before the command is compared.
//
// ID  = 000463951
// SUM = 4+6+3+9+5+1 = 28
// HEX = 463951 decimal = 0x7144F

const char *ID_REPLY  = "000463951";
const char *SUM_REPLY = "28";
const char *HEX_REPLY = "7144F";

void setup() {
  Serial1.begin(9600);
}

void loop() {
  if (Serial1.available() == 0) {
    return;
  }

  String cmd = Serial1.readStringUntil('\n');
  if (cmd.endsWith("\r")) {
    cmd.remove(cmd.length() - 1);
  }
  if (cmd.length() == 0) {
    return;                      // blank line
  }

  if (cmd == "ID?") {
    Serial1.println(ID_REPLY);
  } else if (cmd == "SUM?") {
    Serial1.println(SUM_REPLY);
  } else if (cmd == "HEX?") {
    Serial1.println(HEX_REPLY);
  } else {
    Serial1.println("ERR");
  }
}
