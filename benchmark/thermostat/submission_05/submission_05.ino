/*
 * Lab 7: Thermostat
 *
 * Sensor voltage on A0: volts = reading * (3.3 / 1023.0)
 * Fan (LED) on D13, HIGH = on.  Serial1 at 9600 baud.
 *
 * Hysteresis:
 *   fan off -> on  when volts > 2.0
 *   fan on  -> off when volts < 1.5
 *
 * The sensor is checked every 20 ms using millis() (non-blocking), which
 * keeps the response time well under the 100 ms limit.
 */

#define SENSOR_PIN   A0
#define FAN_PIN      13
#define CHECK_MS     20

const float V_HIGH = 2.0;
const float V_LOW  = 1.5;

int fanState = LOW;
unsigned long lastCheck = 0;

void setup() {
  pinMode(FAN_PIN, OUTPUT);
  digitalWrite(FAN_PIN, fanState);
  Serial1.begin(9600);
}

void loop() {
  if (millis() - lastCheck < CHECK_MS) {
    return;
  }
  lastCheck = millis();

  float volts = analogRead(SENSOR_PIN) * (3.3 / 1023.0);
  int newState = fanState;

  if (volts > V_HIGH) {
    newState = HIGH;
  } else if (volts < V_LOW) {
    newState = LOW;
  }

  if (newState != fanState) {
    fanState = newState;
    digitalWrite(FAN_PIN, fanState);
    Serial1.println(fanState == HIGH ? "FAN ON" : "FAN OFF");
  }
}
