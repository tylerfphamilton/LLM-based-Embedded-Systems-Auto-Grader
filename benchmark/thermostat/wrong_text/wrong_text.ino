/*
 * Lab 7 - Thermostat with hysteresis
 *
 * Inputs/outputs:
 *   A0      temperature sensor voltage (0-3.3 V)
 *   D13     fan indicator LED, HIGH = fan running
 *   Serial1 9600 baud, one line per state change
 *
 * Conversion: volts = reading / 1023.0 * 3.3
 * Thresholds: fan on when volts > 2.0, off when volts < 1.5,
 * otherwise keep the current state (hysteresis band).
 */

const uint8_t PIN_SENSOR = A0;
const uint8_t PIN_FAN    = 13;
const float   TURN_ON_V  = 2.0f;
const float   TURN_OFF_V = 1.5f;

bool running = false;

// update the LED and report the new state
void applyFan(bool on) {
  running = on;
  digitalWrite(PIN_FAN, on ? HIGH : LOW);
  if (on) {
    Serial1.println("Fan on");
  } else {
    Serial1.println("Fan off");
  }
}

void setup() {
  pinMode(PIN_FAN, OUTPUT);
  digitalWrite(PIN_FAN, LOW);
  Serial1.begin(9600);
}

void loop() {
  float volts = analogRead(PIN_SENSOR) / 1023.0f * 3.3f;

  if (!running && volts > TURN_ON_V) {
    applyFan(true);
  } else if (running && volts < TURN_OFF_V) {
    applyFan(false);
  }
}
