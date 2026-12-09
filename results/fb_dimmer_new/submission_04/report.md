# Autograder report: analog_dimmer_opus

**Submission:** `submission_04`  
**Result: 2 of 6 checks passed** · 4 failed · 0 borderline · 0 could not be measured

> Sets several voltages on A0 with the DAC and checks that the PWM duty cycle on D5 follows the line 0 V → 0 %, 3.3 V → 100 % within ±3 percentage points, no more than 50 ms after each change (rising and falling).

| Requirement | Quantity | Expected | Measured | Verdict |
|---|---|---|---|---|
| At 0.2 V on A0 the duty cycle on D5 is about 6 % (±3 points). | `duty_pct` | ≈ 6.1% ± 3 pt | 12.2% | ❌ FAIL |
| Within 50 ms of A0 rising to 1.0 V, the duty cycle on D5 is about 30 % (±3 points). | `duty_pct` | ≈ 30.3% ± 3 pt | 35.12% | ❌ FAIL |
| Within 50 ms of A0 changing to 1.65 V, the duty cycle on D5 is about 50 % (±3 points). | `duty_pct` | ≈ 50% ± 3 pt | 53.7% | ❌ FAIL |
| Within 50 ms of A0 changing to 2.5 V, the duty cycle on D5 is about 76 % (±3 points). | `duty_pct` | ≈ 75.8% ± 3 pt | 78.06% | ✅ PASS |
| Within 50 ms of A0 changing to 3.1 V, the duty cycle on D5 is about 94 % (±3 points). | `duty_pct` | ≈ 93.9% ± 3 pt | 95.34% | ✅ PASS |
| Within 50 ms of A0 dropping from 3.1 V to 0.5 V, the duty cycle on D5 falls to about 15 % (±3 points). | `duty_pct` | ≈ 15.2% ± 3 pt | 20.75% | ❌ FAIL |

## What to fix

### ❌ At 0.2 V on A0 the duty cycle on D5 is about 6 % (±3 points). (`duty_pct`)

- **Why:** measured 12.2%, but expected ≈ 6.1% ± 3 pt
- **Feedback:** pinMode(POT, INPUT\_PULLUP) on line 16 enables the internal pull-up resistor on A0, which sources current back into the potentiometer wiper and raises the voltage the ADC sees above what the pot alone would produce. This offset is a roughly constant voltage added to the true wiper voltage, so it causes the largest relative duty-cycle error at low input voltages (here nearly doubling the duty from 6% to 12%) and shrinks (in relative terms) as the input voltage rises. Try removing INPUT\_PULLUP and using plain INPUT (or set pinMode(POT, INPUT) and rely on the pot's own divider) to confirm the ADC readings return to the expected linear mapping.
- **Where to look:** submission\_04.ino:16

### ❌ Within 50 ms of A0 rising to 1.0 V, the duty cycle on D5 is about 30 % (±3 points). (`duty_pct`)

- **Why:** measured 35.12%, but expected ≈ 30.3% ± 3 pt
- **Feedback:** Same cause as *At 0.2 V on A0 the duty cycle on D5 is about 6 % (±3 points).* (`duty_pct`). Same pull-up-induced voltage offset as the 0.2 V case inflates the ADC reading and resulting duty cycle.
- **Where to look:** submission\_04.ino:16

### ❌ Within 50 ms of A0 changing to 1.65 V, the duty cycle on D5 is about 50 % (±3 points). (`duty_pct`)

- **Why:** measured 53.7%, but expected ≈ 50% ± 3 pt
- **Feedback:** Same cause as *At 0.2 V on A0 the duty cycle on D5 is about 6 % (±3 points).* (`duty_pct`). Same pull-up-induced voltage offset as the 0.2 V case inflates the ADC reading and resulting duty cycle.
- **Where to look:** submission\_04.ino:16

### ❌ Within 50 ms of A0 dropping from 3.1 V to 0.5 V, the duty cycle on D5 falls to about 15 % (±3 points). (`duty_pct`)

- **Why:** measured 20.75%, but expected ≈ 15.2% ± 3 pt
- **Feedback:** Same cause as *At 0.2 V on A0 the duty cycle on D5 is about 6 % (±3 points).* (`duty_pct`). Same pull-up-induced voltage offset as the 0.2 V case inflates the ADC reading and resulting duty cycle, even after the voltage drops.
- **Where to look:** submission\_04.ino:16

## Not graded automatically

- **Read A0 with analogRead() at the default 10-bit resolution, without a library.**: Which function or library the code uses can't be seen electrically. Only the resulting duty cycle is checked.
- **Set the brightness with analogWrite() on D5 (8 bits).**: Which API produces the PWM can't be seen electrically. Only the duty cycle on D5 is checked.
- **0 V gives exactly 0 % and 3.3 V gives exactly 100 %.**: The rig's DAC can't output below 200 mV or above 3100 mV. Also, a constant level has no PWM edges to measure, so these points are checked at 200 mV and 3100 mV instead.
- **PWM frequency.**: The handout says the frequency is not graded.
- **No serial output is needed.**: This is not a requirement to check, and the serial port isn't used.
- **Comment your code, including the reading-to-duty-cycle conversion.**: Comments and code style can't be observed electrically.

## Assumptions the grader made

- The rig's DAC can only output 200–3100 mV, so the 0 V and 3.3 V end points are checked at nearby voltages (200 mV and 3100 mV) on the same line.
- Expected duty cycles are computed as mV / 3300 × 100 %, using the ±3 percentage point tolerance from the handout.
- Each measurement starts 50 ms after the voltage change, which is the 50 ms response limit from the handout.
- A 100 ms freq\_duty window covers many periods of the Nano's default analogWrite PWM (about 500 Hz).
