/*
 * Lab 7 - Thermostat with hysteresis
 *
 * A0  : temperature sensor voltage, 0..3.3 V
 * D13 : fan (on-board LED, HIGH = on)
 * Serial1 @ 9600 : "FAN ON" / "FAN OFF" on each change
 *
 * Everything is done in millivolts with integer math:
 *   mV = reading * 3300 / 1023
 * Thresholds: ON above 2000 mV, OFF below 1500 mV.
 *
 * Two-state machine:
 *   FAN_IDLE    -> FAN_RUNNING  when mV > 2000
 *   FAN_RUNNING -> FAN_IDLE     when mV < 1500
 * Any voltage in the 1500..2000 band leaves the state alone.
 */

#define SENSOR   A0
#define FAN_LED  13

const long ON_MV  = 2000;
const long OFF_MV = 1500;

enum FanState { FAN_IDLE, FAN_RUNNING };
FanState state = FAN_IDLE;

long readMillivolts() {
  long raw = analogRead(SENSOR);
  return raw * 3300L / 1023L;
}

void setup() {
  pinMode(FAN_LED, OUTPUT);
  digitalWrite(FAN_LED, LOW);
  Serial1.begin(9600);
}

void loop() {
  long mv = readMillivolts();

  switch (state) {
    case FAN_IDLE:
      if (mv > ON_MV) {
        state = FAN_RUNNING;
        digitalWrite(FAN_LED, HIGH);
        Serial1.println("FAN ON");
      }
      break;

    case FAN_RUNNING:
      if (mv < OFF_MV) {
        state = FAN_IDLE;
        digitalWrite(FAN_LED, LOW);
        Serial1.println("FAN OFF");
      }
      break;
  }

  delay(10);   // ~100 samples per second is plenty
}
