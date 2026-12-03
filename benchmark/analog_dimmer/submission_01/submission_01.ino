/*
 * Lab 6 - Analog dimmer
 *
 * Pot wiper on A0 (0-3.3 V), LED on D5.
 *
 * Conversion: target = map(reading, 0, 1023, 0, 255)
 *   0 V -> 0, 1.65 V -> ~127 (50 %), 3.3 V -> 255
 *
 * Instead of jumping straight to the new brightness, the output moves
 * one step toward the target every STEP_MS. This gives a smooth fade
 * with no visible flicker when the pot is turned. It is timed with
 * millis() so loop() never blocks.
 */

const int POT_PIN = A0;
const int LED_PIN = 5;
const unsigned long STEP_MS = 2;   // time between brightness steps

int current = 0;                   // brightness currently on the LED
unsigned long lastStep = 0;

void setup() {
  pinMode(LED_PIN, OUTPUT);
  analogWrite(LED_PIN, current);
}

void loop() {
  int target = map(analogRead(POT_PIN), 0, 1023, 0, 255);

  if (millis() - lastStep >= STEP_MS) {
    lastStep = millis();

    if (current < target) {
      current++;
    } else if (current > target) {
      current--;
    }
    analogWrite(LED_PIN, current);
  }
}
