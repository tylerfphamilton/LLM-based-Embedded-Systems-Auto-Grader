// Lab 7 - Thermostat with hysteresis
//
// To avoid float math in the loop, the two voltage thresholds are turned
// into ADC counts once (10-bit ADC, 3.3 V full scale):
//   counts = volts * 1023 / 3.3
//   ON  : 2.0 V -> 620 counts
//   OFF : 1.5 V -> 465 counts
// and the raw reading is compared with those directly.
//
// A0 = sensor, D13 = fan LED (HIGH = on), Serial1 9600 = FAN ON / FAN OFF

const int SENSOR = A0;
const int FAN = 13;

const int ON_COUNTS  = (int)(2.0 * 1023 / 3.3);   // 620
const int OFF_COUNTS = (int)(1.5 * 1023 / 3.3);   // 465

bool fanOn = false;

void setup() {
  pinMode(FAN, OUTPUT);
  digitalWrite(FAN, LOW);
  Serial1.begin(9600);
}

void loop() {
  int counts = analogRead(SENSOR);

  if (!fanOn && counts > ON_COUNTS) {
    fanOn = true;
    digitalWrite(FAN, HIGH);
    Serial1.println("FAN ON");
  } else if (fanOn && counts < OFF_COUNTS) {
    fanOn = false;
    digitalWrite(FAN, LOW);
    Serial1.println("FAN OFF");
  }
}
