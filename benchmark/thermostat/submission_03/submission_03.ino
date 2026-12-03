/*
  Lab 7 - Thermostat

  A0  : sensor, 0..3.3 V. volts = counts * 3.3 / 1023
  D13 : fan LED, HIGH = on
  Serial1 (9600): reports each change

  Hysteresis: ON above 2.0 V, OFF below 1.5 V.

  The two messages are stored as char arrays (with the line ending
  included) and sent with Serial1.write() as one block.
*/

const int sensorPin = A0;
const int fanPin = 13;

char msgOn[]  = "FAN ON\r\n";
char msgOff[] = "FAN OFF\r\n";

bool fan = false;

void report(char *msg, size_t len) {
  Serial1.write(msg, len);
}

void setup() {
  pinMode(fanPin, OUTPUT);
  digitalWrite(fanPin, LOW);
  Serial1.begin(9600);
}

void loop() {
  float volts = analogRead(sensorPin) * 3.3 / 1023.0;

  if (!fan && volts > 2.0) {
    fan = true;
    digitalWrite(fanPin, HIGH);
    report(msgOn, sizeof(msgOn));
  } else if (fan && volts < 1.5) {
    fan = false;
    digitalWrite(fanPin, LOW);
    report(msgOff, sizeof(msgOff));
  }
}
