/*
  Lab 6 - analog dimmer

  A0: potentiometer (0..3.3 V -> 0..1023)
  D5: LED

  The pot reading is compared against the midpoint of the ADC range
  (1023 / 2 = 511, about 1.65 V). Above it the LED is driven on, below
  it the LED is off. The pin is updated every pass through loop(), so
  the LED follows the pot right away.
*/

#define POT_PIN    A0
#define LED_PIN    5
#define THRESHOLD  511

void setup() {
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);
}

void loop() {
  int value = analogRead(POT_PIN);

  if (value > THRESHOLD) {
    digitalWrite(LED_PIN, HIGH);
  } else {
    digitalWrite(LED_PIN, LOW);
  }
}
