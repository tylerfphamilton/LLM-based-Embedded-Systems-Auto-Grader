/*
  Lab 7: Thermostat

  Sensor -> A0, fan LED -> D13, status -> Serial1 (9600).

  Voltage: v = reading * (3.3 / 1023)

  Hysteresis band is 1.5 V to 2.0 V:
    LOW_V  = 1.5 V  turn-on point
    HIGH_V = 2.0 V  turn-off point
  The fan only changes state when the voltage leaves the band.
*/

const int   sensorPin = A0;
const int   fanPin    = 13;
const float LOW_V     = 1.5;
const float HIGH_V    = 2.0;

bool fanRunning = false;

void setup() {
  pinMode(fanPin, OUTPUT);
  digitalWrite(fanPin, LOW);
  Serial1.begin(9600);
}

void loop() {
  float v = analogRead(sensorPin) * (3.3 / 1023.0);

  if (!fanRunning && v > LOW_V) {
    fanRunning = true;
    digitalWrite(fanPin, HIGH);
    Serial1.println("FAN ON");
  } else if (fanRunning && v < HIGH_V) {
    fanRunning = false;
    digitalWrite(fanPin, LOW);
    Serial1.println("FAN OFF");
  }
}
