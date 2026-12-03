// Lab 7: thermostat with hysteresis
// Sensor on A0 (0-3.3 V, higher = hotter), fan = LED on D13 (HIGH = on),
// state changes reported on Serial1 at 9600 baud.
//
// Conversion: volts = reading * 3.3 / 1023   (10-bit ADC, 3.3 V reference)
// Thresholds: fan turns on above 2.0 V, off below 1.5 V; in between the
// fan keeps whatever state it already has.

const int SENSOR_PIN = A0;
const int FAN_PIN = 13;
const float ON_VOLTS = 2.0;
const float OFF_VOLTS = 1.5;

bool fanOn = false;

void setFan(bool on) {
  fanOn = on;
  digitalWrite(FAN_PIN, on ? HIGH : LOW);
  Serial1.println(on ? "FAN ON" : "FAN OFF");
}

void setup() {
  pinMode(FAN_PIN, OUTPUT);
  digitalWrite(FAN_PIN, LOW);   // fan off after reset
  Serial1.begin(9600);
}

void loop() {
  int reading = analogRead(SENSOR_PIN);
  float volts = reading * 3.3 / 1023.0;

  if (!fanOn && volts > ON_VOLTS) {
    setFan(true);
  } else if (fanOn && volts < OFF_VOLTS) {
    setFan(false);
  }
}
