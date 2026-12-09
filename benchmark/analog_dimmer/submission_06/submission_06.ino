/*
 * Lab 6: analog dimmer
 *
 * Potentiometer wiper on A0, LED on D5.
 *
 * duty = (reading * 255 + 511) / 1023
 *   Integer math with rounding: multiplying first keeps the precision,
 *   and adding half the divisor (511) rounds to the nearest value
 *   instead of always rounding down.
 *   0 V -> 0, 1.65 V (512) -> 128, 3.3 V (1023) -> 255.
 */

#define POT_PIN  A0
#define LED_PIN  5

uint8_t toDuty(uint16_t reading) {
  return (uint8_t)(((uint32_t)reading * 255u + 511u) / 1023u);
}

void setup() {
  pinMode(LED_PIN, OUTPUT);
}

void loop() {
  analogWrite(LED_PIN, toDuty(analogRead(POT_PIN)));
}
