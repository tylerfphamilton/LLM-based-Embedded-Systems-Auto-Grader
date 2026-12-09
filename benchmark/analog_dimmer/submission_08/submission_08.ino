// Lab 6 - analog dimmer
//
// Step 1: reading -> volts:   volts = reading * 3.3 / 1023   (10-bit, 3.3 V ref)
// Step 2: volts -> duty:      duty  = volts / 3.3 * 255       (0 V = 0, 3.3 V = 255)
// Going through volts makes the "proportional to voltage" rule from the
// handout explicit. lround() rounds to the nearest whole duty value.
//
// Pins: A0 = pot wiper, D5 = LED

#include <math.h>

const int POT_PIN = A0;
const int LED_PIN = 5;
const float VREF = 3.3;

void setup() {
  pinMode(LED_PIN, OUTPUT);
}

void loop() {
  float volts = analogRead(POT_PIN) * VREF / 1023.0;
  long duty = lround(volts / VREF * 255.0);
  analogWrite(LED_PIN, (int)constrain(duty, 0, 255));
}
