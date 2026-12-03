// Lab 6 -- analog dimmer
//
// pot -> A0, LED -> D5
//
// 1. read A0: 0..1023 (10-bit)
// 2. scale to 0..255 with map()
// 3. write to the LED with analogWrite()
//
// The LED is wired from D5 through the resistor to ground, and
// analogWrite sets how long the pin is pulled low each period, so the
// value is flipped (255 - level) to make the LED brighter as the
// voltage goes up.

#define POT_PIN  A0
#define LED_PIN  5

void setup() {
  pinMode(LED_PIN, OUTPUT);
}

void loop() {
  int adc   = analogRead(POT_PIN);
  int level = map(adc, 0, 1023, 0, 255);
  analogWrite(LED_PIN, 255 - level);
}
