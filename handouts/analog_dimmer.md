# Lab 6: Analog dimmer (mock handout)

> Mock handout written for testing `grader make-plan` with analog inputs. It is not an
> official course document.

## Goal

Read a potentiometer with the ADC and use it to set the brightness of an LED with PWM.

## Hardware

* A potentiometer's wiper on pin **A0**. Its voltage goes from **0 V to 3.3 V** (the
  Nano's analog reference).
* An LED (with its resistor) on pin **D5**.
* No serial port is used.

## Requirements

1. Read the voltage on A0 with `analogRead()` (the default 10-bit resolution, 0–1023).
   Don't use a library.
2. Set the LED's brightness with `analogWrite()` on D5 (8 bits, 0–255).
3. The PWM duty cycle is **proportional** to the voltage on A0:
   * 0 V → 0 % (LED off);
   * 3.3 V → 100 % (LED fully on);
   * linear in between (for example 1.65 V → 50 %).
   The duty cycle must be within **±3 percentage points** of this line.
4. When the voltage changes, the duty cycle must follow within **50 ms**: keep reading
   A0 in `loop()`, and don't block it with long `delay()` calls.
5. The PWM frequency is whatever `analogWrite()` produces on the Nano; it is not graded.
6. No serial output is needed.
7. Comment your code, including how you convert the reading to a duty cycle.

## Submission

Submit your sketch folder.

## Hints

* Watch out for integer division: `reading / 1023 * 255` is 0 for every reading below
  1023.
* The ADC on the Nano 33 BLE reads 10 bits by default, not 12.
