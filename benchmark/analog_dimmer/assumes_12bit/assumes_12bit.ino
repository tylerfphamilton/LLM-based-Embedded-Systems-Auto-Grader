/*
  Lab 6: Analog Dimmer

  The nRF52840 has a 12-bit SAADC, so analogRead() gives 0..4095
  over 0..3.3 V. analogWrite() is 8 bits (0..255).

  duty = reading * 255 / 4095
  Multiply first in a long so the intermediate value (up to
  4095*255 = 1,044,225) doesn't overflow and nothing truncates early.
*/

const uint8_t ANALOG_IN = A0;
const uint8_t PWM_OUT   = 5;
const long    ADC_MAX   = 4095;
const long    PWM_MAX   = 255;

void setup() {
  pinMode(PWM_OUT, OUTPUT);
}

void loop() {
  long reading = analogRead(ANALOG_IN);
  long duty = reading * PWM_MAX / ADC_MAX;
  analogWrite(PWM_OUT, (int)duty);
  delay(2);
}
