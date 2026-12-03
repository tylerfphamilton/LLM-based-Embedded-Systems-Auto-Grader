// Lab 6 - Analog dimmer
// Reads the pot on A0 and drives the LED brightness with PWM.
//
// ADC:  10-bit, 0..1023 for 0..3.3 V
// PWM:  8-bit,  0..255  for 0..100 %
// level = reading * 255 / 1023  (done with map())

#define POT_INPUT   A0
#define LED_OUTPUT  6

void setup() {
  pinMode(LED_OUTPUT, OUTPUT);
}

void loop() {
  int potValue = analogRead(POT_INPUT);
  int ledLevel = map(potValue, 0, 1023, 0, 255);
  analogWrite(LED_OUTPUT, ledLevel);
  delay(10);
}
