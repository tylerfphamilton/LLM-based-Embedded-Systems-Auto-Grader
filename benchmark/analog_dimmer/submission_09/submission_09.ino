/*
  Lab 6: Analog dimmer

  A0  - potentiometer wiper (0..3.3 V)
  D5  - LED

  The LED is updated every UPDATE_MS using millis(), so loop() never
  blocks and the LED follows the pot within 10 ms.

  Scaling: map(reading, 0, 1024, 0, 256) splits the 1024 ADC codes into
  256 equal bins (4 codes each), so code 1023 lands on 255. constrain()
  keeps the result in range just in case.
*/

#define POT_PIN    A0
#define LED_PIN    5
#define UPDATE_MS  10

unsigned long lastUpdate = 0;

void setup() {
  pinMode(LED_PIN, OUTPUT);
}

void loop() {
  unsigned long now = millis();
  if (now - lastUpdate < UPDATE_MS) {
    return;
  }
  lastUpdate = now;

  int reading = analogRead(POT_PIN);
  int level = constrain(map(reading, 0, 1024, 0, 256), 0, 255);
  analogWrite(LED_PIN, level);
}
