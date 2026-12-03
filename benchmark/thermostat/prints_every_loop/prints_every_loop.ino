/*
 * Lab 7 -- thermostat
 *
 * Sensor: A0, 0..3.3 V -> 0..1023, volts = raw * 3.3 / 1023
 * Fan:    D13 LED, HIGH = on
 * Serial1 at 9600 baud reports the fan state
 *
 * Hysteresis: on above 2.0 V, off below 1.5 V, no change in between.
 * Logic first decides the state, then the outputs are written from
 * that state at the end of each loop so the LED and the report always
 * agree.
 */

#define TEMP_PIN  A0
#define FAN_PIN   13

const float V_ON  = 2.0;
const float V_OFF = 1.5;

bool fanOn = false;

void setup() {
  pinMode(FAN_PIN, OUTPUT);
  digitalWrite(FAN_PIN, LOW);
  Serial1.begin(9600);
}

void loop() {
  float volts = analogRead(TEMP_PIN) * 3.3 / 1023.0;

  // decide the new state
  if (volts > V_ON) {
    fanOn = true;
  } else if (volts < V_OFF) {
    fanOn = false;
  }

  // drive the outputs
  digitalWrite(FAN_PIN, fanOn ? HIGH : LOW);
  Serial1.println(fanOn ? "FAN ON" : "FAN OFF");
}
