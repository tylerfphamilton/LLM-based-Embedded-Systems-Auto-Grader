# Lab 7: Thermostat with hysteresis (mock handout)

> Mock handout written for testing `grader make-plan` with analog inputs and a serial
> report. It is not an official course document.

## Goal

Turn a fan on and off from a temperature sensor's voltage, with hysteresis so the fan
doesn't switch rapidly near the threshold, and report each change over a serial port.

## Hardware

* A temperature sensor's output on pin **A0**. Its voltage (0–3.3 V) stands for the
  temperature: a higher voltage is a higher temperature.
* The fan is shown by the on-board LED on pin **D13**: LED on (HIGH) = fan on.
* **Serial1** (pins D0/D1), not the USB `Serial` port, at **9600 baud**.

## Requirements

1. Read A0 with `analogRead()` (the default 10-bit resolution, 0–1023, over 0–3.3 V) and
   convert the reading to a voltage. Don't use a library.
2. The fan is **off** after reset.
3. The fan turns **on** when the voltage rises **above 2.0 V**.
4. The fan turns **off** when the voltage falls **below 1.5 V**.
5. Between 1.5 V and 2.0 V the fan **keeps its current state** (hysteresis): if it was
   off it stays off, if it was on it stays on.
6. On every change of state, print `FAN ON` or `FAN OFF` (the new state) on its own line on
   Serial1, **exactly once** per change. Print nothing else: no message at start-up, and
   nothing while the state doesn't change.
7. The LED and the message must follow a change of the voltage within **100 ms**: keep
   reading A0 in `loop()`, and don't block it with long `delay()` calls.
8. Comment your code, including the thresholds and how you convert the reading to volts.

## Submission

Submit your sketch folder.

## Hints

* The analog reference is 3.3 V, not 5 V.
* Compare volts with volts (or counts with counts): a raw reading of 600 is not 2.0 V.
