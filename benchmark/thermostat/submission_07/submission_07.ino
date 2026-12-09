// Lab 7 - thermostat
//
// Reading -> millivolts with map(): map(reading, 0, 1023, 0, 3300)
// (10-bit ADC, 3.3 V full scale). Integer millivolts avoid floats.
//
// ON  threshold: 2000 mV (fan turns on above this)
// OFF threshold: 1500 mV (fan turns off below this)
// Between them the fan keeps its state.
//
// A0 sensor, D13 fan LED (HIGH = on), Serial1 9600 baud.

#define SENSOR_PIN  A0
#define FAN_PIN     13
#define ON_MV       2000
#define OFF_MV      1500

bool fanOn = false;

void setFan(bool on) {
  if (on == fanOn) return;          // only act on a real change
  fanOn = on;
  digitalWrite(FAN_PIN, fanOn ? HIGH : LOW);
  Serial1.println(fanOn ? "FAN ON" : "FAN OFF");
}

void setup() {
  pinMode(FAN_PIN, OUTPUT);
  digitalWrite(FAN_PIN, LOW);
  Serial1.begin(9600);
}

void loop() {
  long mv = map(analogRead(SENSOR_PIN), 0, 1023, 0, 3300);

  if (mv > ON_MV) {
    setFan(true);
  } else if (mv < OFF_MV) {
    setFan(false);
  }
}
