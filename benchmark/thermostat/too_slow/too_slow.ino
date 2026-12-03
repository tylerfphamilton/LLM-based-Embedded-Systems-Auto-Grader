/*
  Lab 7 - Thermostat

  A0: sensor (0-3.3 V)  -> volts = reading * 3.3 / 1023
  D13: fan LED (HIGH = on)
  Serial1 9600: prints FAN ON / FAN OFF when the state changes

  Hysteresis: on > 2.0 V, off < 1.5 V.

  The sensor is sampled twice a second. Temperature changes slowly,
  and sampling less often also keeps noise from causing extra
  switching.
*/

#define SENSOR_PIN     A0
#define FAN_PIN        13
#define ON_THRESHOLD   2.0
#define OFF_THRESHOLD  1.5
#define SAMPLE_MS      500

bool fanState = false;

void setup() {
  pinMode(FAN_PIN, OUTPUT);
  digitalWrite(FAN_PIN, LOW);
  Serial1.begin(9600);
}

void loop() {
  float voltage = analogRead(SENSOR_PIN) * 3.3 / 1023.0;

  if (!fanState && voltage > ON_THRESHOLD) {
    fanState = true;
    digitalWrite(FAN_PIN, HIGH);
    Serial1.println("FAN ON");
  } else if (fanState && voltage < OFF_THRESHOLD) {
    fanState = false;
    digitalWrite(FAN_PIN, LOW);
    Serial1.println("FAN OFF");
  }

  delay(SAMPLE_MS);
}
