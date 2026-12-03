// Lab 6 - dimmer
// A0: pot (0 - 3.3V), D5: LED
//
// Convert the 10 bit reading to an 8 bit PWM value:
//   brightness = reading / 1023 * 255
// reading/1023 is the fraction of full scale, times 255 gives the
// analogWrite value.

int potPin = A0;
int ledPin = 5;

void setup() {
  pinMode(ledPin, OUTPUT);
}

void loop() {
  int reading = analogRead(potPin);
  int brightness = reading / 1023 * 255;
  analogWrite(ledPin, brightness);
}
