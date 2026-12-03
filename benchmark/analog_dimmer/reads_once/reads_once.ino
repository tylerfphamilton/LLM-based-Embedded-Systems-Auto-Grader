// Lab 6: Analog dimmer
//
// Hardware: pot wiper on A0 (0 to 3.3 V), LED on D5.
//
// The pot reading (0-1023) is converted to an analogWrite value
// (0-255) with:  pwm = reading * 255 / 1023
// e.g. 1.65 V reads about 511 -> 511*255/1023 = 127 -> 50 % duty.
//
// analogWrite() keeps the PWM running in hardware once it is set,
// so loop() has nothing left to do.

const int potPin = A0;
const int ledPin = 5;

void setup() {
  pinMode(ledPin, OUTPUT);

  int reading = analogRead(potPin);
  int pwm = (long)reading * 255 / 1023;
  analogWrite(ledPin, pwm);
}

void loop() {
}
