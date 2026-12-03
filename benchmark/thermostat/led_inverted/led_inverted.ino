// Lab 7 - thermostat w/ hysteresis
//
// A0 -> sensor voltage. volts = counts * 3.3 / 1023
// D13 -> on-board LED standing in for the fan. The Nano 33 BLE's
//        on-board LEDs are wired active-low, so LOW lights the LED.
// Serial1 @ 9600 -> "FAN ON"/"FAN OFF" when the state changes
//
// Fan on above 2.0 V, off below 1.5 V, hold in between.

const int sensorPin = A0;
const int ledPin = 13;

const int LED_LIT  = LOW;
const int LED_DARK = HIGH;

bool fanOn = false;

void setup() {
  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, LED_DARK);   // start with the fan off
  Serial1.begin(9600);
}

void loop() {
  int counts = analogRead(sensorPin);
  float volts = counts * 3.3 / 1023.0;

  if (!fanOn && volts > 2.0) {
    fanOn = true;
    digitalWrite(ledPin, LED_LIT);
    Serial1.println("FAN ON");
  } else if (fanOn && volts < 1.5) {
    fanOn = false;
    digitalWrite(ledPin, LED_DARK);
    Serial1.println("FAN OFF");
  }
}
