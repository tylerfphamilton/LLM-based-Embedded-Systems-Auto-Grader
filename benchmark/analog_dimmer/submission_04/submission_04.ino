// Lab 6 - analog dimmer
//
// Hardware: potentiometer wiper -> A0, LED + resistor -> D5
//
// A0 is set to INPUT_PULLUP so it sits at a known level (full scale)
// instead of floating if the pot wire comes loose; with the pot
// connected, the wiper sets the voltage.
//
// Scaling: map(reading, 0, 1023, 0, 255) turns the 10-bit ADC value into
// the 8-bit analogWrite value, linear from 0 % to 100 %.

#define POT A0
#define LED 5

void setup() {
  pinMode(POT, INPUT_PULLUP);
  pinMode(LED, OUTPUT);
}

void loop() {
  int raw = analogRead(POT);
  int level = map(raw, 0, 1023, 0, 255);
  analogWrite(LED, level);
  delay(5);
}
