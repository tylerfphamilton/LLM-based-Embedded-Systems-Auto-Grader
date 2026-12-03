// Lab 7: Thermostat with hysteresis
//
// sensor on A0, fan LED on D13, messages on Serial1 (9600 baud)
//
// analogRead gives 0..1023 for 0..3.3 V (about 3.2 mV per count).
// Thresholds from the handout:
//   ON_LEVEL  = 2.0 V
//   OFF_LEVEL = 1.5 V
// fan turns on above ON_LEVEL, off below OFF_LEVEL, otherwise unchanged.

const int SENSOR_PIN = A0;
const int FAN_PIN = 13;

const float ON_LEVEL = 2.0;
const float OFF_LEVEL = 1.5;

bool fanOn = false;

void setup() {
  pinMode(FAN_PIN, OUTPUT);
  digitalWrite(FAN_PIN, LOW);
  Serial1.begin(9600);
}

void loop() {
  int level = analogRead(SENSOR_PIN);

  if (!fanOn && level > ON_LEVEL) {
    fanOn = true;
    digitalWrite(FAN_PIN, HIGH);
    Serial1.println("FAN ON");
  } else if (fanOn && level < OFF_LEVEL) {
    fanOn = false;
    digitalWrite(FAN_PIN, LOW);
    Serial1.println("FAN OFF");
  }
}
