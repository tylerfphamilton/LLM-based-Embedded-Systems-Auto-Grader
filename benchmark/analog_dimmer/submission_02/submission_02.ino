// Lab 6: analog dimmer
//
// A0 = pot wiper, D5 = LED (PWM)
//
// The default reference on the Nano 33 BLE is the supply rail (VDD), which
// moves around with USB load and LED current. The internal reference is
// regulated, so readings are steadier. AR_INTERNAL2V4 uses the internal
// reference with the gain set for the full input range.
//
// reading 0..1023 -> duty 0..255:  duty = reading * 255 / 1023

const int potPin = A0;
const int ledPin = 5;

void setup() {
  pinMode(ledPin, OUTPUT);
  analogReference(AR_INTERNAL2V4);
}

void loop() {
  long reading = analogRead(potPin);
  int duty = reading * 255 / 1023;
  analogWrite(ledPin, duty);
}
