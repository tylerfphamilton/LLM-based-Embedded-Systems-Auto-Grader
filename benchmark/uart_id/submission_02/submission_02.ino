/*
 * Lab 5 - Serial "student ID" responder
 *
 * Serial1 @ 9600. Characters are collected into a String until '\n';
 * trim() then removes the '\r' of a CRLF ending (and any spaces).
 *
 * My ID: 000957130
 * The digit sum and the hex form are both worked out in code:
 *   - sum: add each character's digit value
 *   - hex: repeatedly take value % 16 and look up the digit in
 *          "0123456789ABCDEF", building the string from the right
 */

const String MY_ID = "000957130";

String rx = "";
String sumText, hexText;

String toHexUpper(unsigned long v) {
  const char digits[] = "0123456789ABCDEF";
  if (v == 0) return "0";
  String s = "";
  while (v > 0) {
    s = String(digits[v % 16]) + s;
    v /= 16;
  }
  return s;
}

void setup() {
  Serial1.begin(9600);

  int sum = 0;
  unsigned long value = 0;
  for (unsigned int i = 0; i < MY_ID.length(); i++) {
    int d = MY_ID.charAt(i) - '0';
    sum += d;
    value = value * 10 + d;
  }
  sumText = String(sum);
  hexText = toHexUpper(value);
}

void loop() {
  while (Serial1.available() > 0) {
    char c = Serial1.read();
    if (c != '\n') {
      rx += c;
      continue;
    }

    rx.trim();
    if (rx.length() > 0) {
      if (rx.equals("ID?"))        Serial1.println(MY_ID);
      else if (rx.equals("SUM?"))  Serial1.println(sumText);
      else if (rx.equals("HEX?"))  Serial1.println(hexText);
      else                         Serial1.println("ERR");
    }
    rx = "";
  }
}
