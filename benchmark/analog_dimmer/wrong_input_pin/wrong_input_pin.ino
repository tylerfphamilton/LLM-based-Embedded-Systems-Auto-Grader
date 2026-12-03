/*
 * Lab 6 - Analog dimmer
 *
 * Potentiometer wiper -> analog input, LED -> D5 (PWM).
 * Reading is 10 bits (0-1023), output is 8 bits (0-255),
 * so the reading is scaled by 255/1023 with map().
 */

const int kPotPin = A1;
const int kLedPin = 5;

int lastLevel = -1;   // only update the PWM when the level changes

void setup() {
  pinMode(kLedPin, OUTPUT);
}

void loop() {
  int raw   = analogRead(kPotPin);
  int level = map(raw, 0, 1023, 0, 255);

  if (level != lastLevel) {
    analogWrite(kLedPin, level);
    lastLevel = level;
  }
}
