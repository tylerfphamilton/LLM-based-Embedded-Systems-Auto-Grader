/*
 * Lab 6 - Analog dimmer
 *
 * Reads the pot voltage on A0 and sets the LED brightness on D5.
 *
 * Conversion (done in floating point so nothing gets truncated early):
 *   fraction = reading / 1023.0        (0.0 at 0 V, 1.0 at 3.3 V)
 *   level    = fraction * 255          (analogWrite range)
 * The result is rounded to the nearest integer before writing.
 */

#define POT  A0
#define LED  5

// Turn a 10-bit ADC reading into an 8-bit PWM level.
int readingToLevel(int reading) {
  float fraction = reading / 1023.0f;
  int level = (int)(fraction * 255.0f + 0.5f);
  return constrain(level, 0, 255);
}

void setup() {
  pinMode(LED, OUTPUT);
}

void loop() {
  int raw = analogRead(POT);
  analogWrite(LED, readingToLevel(raw));
  delay(5);   // small pause, well under the 50 ms response limit
}
