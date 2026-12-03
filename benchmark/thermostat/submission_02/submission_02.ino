// Lab 7: thermostat with hysteresis
//
// Sensor on A0, fan LED on D13 (HIGH = on), Serial1 at 9600 baud.
//
// ADC conversion: the nRF52840 SAADC uses a 0.6 V internal reference with
// a gain of 1/6, which gives a 3.6 V full-scale range, so
//   volts = reading * 3.6 / 1023
//
// Fan turns on above 2.0 V and off below 1.5 V; between the two it keeps
// its current state.

#define SENSOR      A0
#define FAN         13
#define ADC_FULL_V  3.6
#define ON_VOLTS    2.0
#define OFF_VOLTS   1.5

bool fanRunning = false;

void setFan(bool on) {
  fanRunning = on;
  digitalWrite(FAN, on ? HIGH : LOW);
  Serial1.println(on ? "FAN ON" : "FAN OFF");
}

void setup() {
  pinMode(FAN, OUTPUT);
  digitalWrite(FAN, LOW);
  Serial1.begin(9600);
}

void loop() {
  float volts = analogRead(SENSOR) * ADC_FULL_V / 1023.0;

  if (!fanRunning && volts > ON_VOLTS) {
    setFan(true);
  } else if (fanRunning && volts < OFF_VOLTS) {
    setFan(false);
  }
}
