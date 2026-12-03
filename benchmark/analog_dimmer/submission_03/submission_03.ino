/*
  Lab 6 - Analog Dimmer

  Pot on A0, LED on D5.

  ADC offset calibration: the SAADC can have a small offset, so at start-up
  (pot at its rest position) I average 32 readings and store that as the
  zero point. Every later reading has the offset removed before scaling:

    corrected = reading - offset          (clamped at 0)
    duty      = corrected * 255 / 1023

  The calibration takes a few ms, so the LED is ready almost immediately.
*/

#define POT_PIN  A0
#define LED_PIN  5
#define CAL_SAMPLES 32

int adcOffset = 0;

void setup() {
  pinMode(LED_PIN, OUTPUT);

  long total = 0;
  for (int i = 0; i < CAL_SAMPLES; i++) {
    total += analogRead(POT_PIN);
  }
  adcOffset = total / CAL_SAMPLES;
}

void loop() {
  int corrected = analogRead(POT_PIN) - adcOffset;
  if (corrected < 0) {
    corrected = 0;
  }

  int duty = (long)corrected * 255 / 1023;
  analogWrite(LED_PIN, duty);
}
