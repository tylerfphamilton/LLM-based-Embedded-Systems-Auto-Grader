// Lab 6 - Analog dimmer
// A0: pot (0-3.3 V), D5: LED
//
// The ADC gives 10 bits and analogWrite takes 8 bits, so dropping the two
// lowest bits (reading >> 2, i.e. dividing by 4) maps 0..1023 onto 0..255:
//   0 -> 0,  512 (1.65 V) -> 128 (~50 %),  1023 -> 255 (100 %)

const int POT = A0;
const int LED = 5;

void setup() {
  pinMode(LED, OUTPUT);
}

void loop() {
  int reading = analogRead(POT);
  analogWrite(LED, reading >> 2);
}
