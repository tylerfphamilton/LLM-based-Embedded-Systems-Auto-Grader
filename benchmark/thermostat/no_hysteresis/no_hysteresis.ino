// Lab 7 - thermostat
//
// A0 = sensor (0-3.3V), D13 = fan LED, Serial1 9600 for messages
//
// volts = analogRead * 3.3 / 1023
// The switch point is set halfway between the 1.5 V and 2.0 V limits
// from the handout, at 1.75 V. The fan state is only changed (and a
// message printed) when it actually needs to change, so each change
// is reported exactly once.

#define SENSOR_PIN  A0
#define FAN_PIN     13
#define SWITCH_V    1.75

bool fan = false;

void setup() {
  pinMode(FAN_PIN, OUTPUT);
  digitalWrite(FAN_PIN, LOW);
  Serial1.begin(9600);
}

void loop() {
  float v = analogRead(SENSOR_PIN) * 3.3 / 1023.0;
  bool shouldBeOn = (v > SWITCH_V);

  if (shouldBeOn != fan) {
    fan = shouldBeOn;
    digitalWrite(FAN_PIN, fan ? HIGH : LOW);
    Serial1.println(fan ? "FAN ON" : "FAN OFF");
  }
}
