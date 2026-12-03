// Lab 6: analog dimmer
// Potentiometer wiper on A0 (0-3.3 V), LED on D5.
//
// analogRead() returns 0..1023 for 0..3.3 V (10-bit default).
// analogWrite() takes 0..255 for 0..100 % duty.
// map() scales one range onto the other linearly:
//   duty = reading * 255 / 1023
// so 0 V -> 0, 1.65 V (~511) -> ~127 (50 %), 3.3 V (1023) -> 255.

const int POT_PIN = A0;
const int LED_PIN = 5;

void setup() {
  pinMode(LED_PIN, OUTPUT);
}

void loop() {
  int reading = analogRead(POT_PIN);             // 0..1023
  int duty = map(reading, 0, 1023, 0, 255);      // 0..255
  analogWrite(LED_PIN, duty);
}
