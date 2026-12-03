// Lab 7 - Thermostat with hysteresis
//
// Reads the sensor on A0, converts to millivolts, and switches the fan
// (LED on D13) with a hysteresis band. Changes are printed on Serial1.
//
// ADC: 10 bits -> 0..1023 covers the full analog range (0..5000 mV)
//   mV = reading * 5000 / 1023
// ON  when mV > 2000
// OFF when mV < 1500

const int SENSOR = A0;
const int FAN    = 13;

const long FULL_SCALE_MV = 5000;
const long ON_MV         = 2000;
const long OFF_MV        = 1500;

bool fanIsOn = false;

long sensorMillivolts() {
  return (long)analogRead(SENSOR) * FULL_SCALE_MV / 1023;
}

void setup() {
  pinMode(FAN, OUTPUT);
  digitalWrite(FAN, LOW);
  Serial1.begin(9600);
}

void loop() {
  long mv = sensorMillivolts();

  if (!fanIsOn && mv > ON_MV) {
    fanIsOn = true;
    digitalWrite(FAN, HIGH);
    Serial1.println("FAN ON");
  }
  if (fanIsOn && mv < OFF_MV) {
    fanIsOn = false;
    digitalWrite(FAN, LOW);
    Serial1.println("FAN OFF");
  }
}
