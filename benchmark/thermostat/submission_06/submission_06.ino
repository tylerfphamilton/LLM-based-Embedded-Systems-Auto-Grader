// Lab 7 - thermostat with hysteresis
//
// readVolts(): averages 4 quick ADC readings and converts to volts
//              (volts = avg * 3.3 / 1023, 10-bit ADC on a 3.3 V reference)
// nextFanState(): the hysteresis rule on its own, so it is easy to check:
//              above 2.0 V -> on, below 1.5 V -> off, otherwise unchanged
// loop(): applies the rule and only touches the LED / serial on a change.
//
// Pins: A0 sensor, D13 fan LED (HIGH = on), Serial1 9600 baud.

const uint8_t SENSOR_PIN = A0;
const uint8_t FAN_PIN = 13;
const float FAN_ON_ABOVE = 2.0f;
const float FAN_OFF_BELOW = 1.5f;

bool fan = false;

float readVolts() {
  uint32_t sum = 0;
  for (int i = 0; i < 4; i++) {
    sum += analogRead(SENSOR_PIN);
  }
  return (sum / 4.0f) * 3.3f / 1023.0f;
}

bool nextFanState(bool current, float volts) {
  if (volts > FAN_ON_ABOVE) return true;
  if (volts < FAN_OFF_BELOW) return false;
  return current;
}

void setup() {
  pinMode(FAN_PIN, OUTPUT);
  digitalWrite(FAN_PIN, LOW);
  Serial1.begin(9600);
}

void loop() {
  bool next = nextFanState(fan, readVolts());
  if (next != fan) {
    fan = next;
    digitalWrite(FAN_PIN, fan ? HIGH : LOW);
    Serial1.println(fan ? "FAN ON" : "FAN OFF");
  }
}
