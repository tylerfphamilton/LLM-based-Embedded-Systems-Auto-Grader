/*
 * Lab 7 - Thermostat with hysteresis
 *
 * A0: sensor voltage (0-3.3 V), volts = reading * 3.3 / 1023
 * D13: fan LED (HIGH = on)
 * Serial1 @ 9600: "FAN ON" / "FAN OFF" on each change
 *
 * Thresholds: on above 2.0 V, off below 1.5 V, hold in between.
 *
 * Noise filter: a single noisy sample past a threshold shouldn't switch
 * the fan, so the voltage has to stay past the threshold for CONFIRM
 * samples in a row (sampled every SAMPLE_MS with millis(), no delay()).
 */

const int SENSOR_PIN = A0;
const int FAN_PIN = 13;
const float ON_V = 2.0;
const float OFF_V = 1.5;
const unsigned long SAMPLE_MS = 5;
const int CONFIRM = 40;

bool fanOn = false;
int streak = 0;              // consecutive samples past the active threshold
unsigned long lastSample = 0;

void setup() {
  pinMode(FAN_PIN, OUTPUT);
  digitalWrite(FAN_PIN, LOW);
  Serial1.begin(9600);
}

void loop() {
  if (millis() - lastSample < SAMPLE_MS) {
    return;
  }
  lastSample = millis();

  float v = analogRead(SENSOR_PIN) * 3.3 / 1023.0;
  bool pastThreshold = fanOn ? (v < OFF_V) : (v > ON_V);

  if (pastThreshold) {
    streak++;
  } else {
    streak = 0;
  }

  if (streak >= CONFIRM) {
    streak = 0;
    fanOn = !fanOn;
    digitalWrite(FAN_PIN, fanOn ? HIGH : LOW);
    Serial1.println(fanOn ? "FAN ON" : "FAN OFF");
  }
}
