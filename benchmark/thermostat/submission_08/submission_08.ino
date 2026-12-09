/*
 * Lab 7 - Thermostat with hysteresis
 *
 * Inputs / outputs:
 *   A0       sensor voltage, 0..3.3 V
 *   D13      fan indicator LED (HIGH = on)
 *   Serial1  9600 baud, one line per change
 *
 * volts = reading / 1023.0 * 3.3
 *
 * Fan rule:
 *   currently off: switch on only if volts > 2.0
 *   currently on : switch off only if volts < 1.5
 *
 * A 15 ms pause between checks keeps the ADC from being hammered; the
 * worst-case response is still far under 100 ms.
 */

const int SENSOR_PIN = A0;
const int FAN_LED = LED_BUILTIN;
const float TURN_ON_ABOVE = 2.0;
const float TURN_OFF_BELOW = 1.5;

bool fanRunning = false;

void setup() {
  pinMode(FAN_LED, OUTPUT);
  digitalWrite(FAN_LED, LOW);
  Serial1.begin(9600);
}

void loop() {
  float volts = analogRead(SENSOR_PIN) / 1023.0 * 3.3;

  if (fanRunning) {
    if (volts < TURN_OFF_BELOW) {
      fanRunning = false;
      digitalWrite(FAN_LED, LOW);
      Serial1.println("FAN OFF");
    }
  } else {
    if (volts > TURN_ON_ABOVE) {
      fanRunning = true;
      digitalWrite(FAN_LED, HIGH);
      Serial1.println("FAN ON");
    }
  }

  delay(15);
}
