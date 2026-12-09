# Autograder report: analog_dimmer_opus

**Submission:** `wrong_input_pin`  
**Result: 1 of 6 checks passed** · 5 failed · 0 borderline · 0 could not be measured

> Sets several voltages on A0 with the DAC and checks that the PWM duty cycle on D5 follows the line 0 V → 0 %, 3.3 V → 100 % within ±3 percentage points, no more than 50 ms after each change (rising and falling).

| Requirement | Quantity | Expected | Measured | Verdict |
|---|---|---|---|---|
| At 0.2 V on A0 the duty cycle on D5 is about 6 % (±3 points). | `duty_pct` | ≈ 6.1% ± 3 pt | 7.81% | ✅ PASS |
| Within 50 ms of A0 rising to 1.0 V, the duty cycle on D5 is about 30 % (±3 points). | `duty_pct` | ≈ 30.3% ± 3 pt | 7.84% | ❌ FAIL |
| Within 50 ms of A0 changing to 1.65 V, the duty cycle on D5 is about 50 % (±3 points). | `duty_pct` | ≈ 50% ± 3 pt | 7.88% | ❌ FAIL |
| Within 50 ms of A0 changing to 2.5 V, the duty cycle on D5 is about 76 % (±3 points). | `duty_pct` | ≈ 75.8% ± 3 pt | 7.86% | ❌ FAIL |
| Within 50 ms of A0 changing to 3.1 V, the duty cycle on D5 is about 94 % (±3 points). | `duty_pct` | ≈ 93.9% ± 3 pt | 7.9% | ❌ FAIL |
| Within 50 ms of A0 dropping from 3.1 V to 0.5 V, the duty cycle on D5 falls to about 15 % (±3 points). | `duty_pct` | ≈ 15.2% ± 3 pt | 7.83% | ❌ FAIL |

## What to fix

### ❌ Within 50 ms of A0 rising to 1.0 V, the duty cycle on D5 is about 30 % (±3 points). (`duty_pct`)

- **Why:** measured 7.84%, but expected ≈ 30.3% ± 3 pt
- **Feedback:** The code reads the potentiometer from kPotPin = A1 (line 9), but the autograder's DAC is driving A0. Since A1 is left floating or tied to some fixed level, analogRead() returns a roughly constant raw value regardless of the voltage the test applies to A0, which is why duty\_pct stays pinned near 7.8-7.9% for every test voltage instead of tracking it. Change kPotPin to A0 and re-test.
- **Where to look:** wrong\_input\_pin.ino:9

### ❌ Within 50 ms of A0 changing to 1.65 V, the duty cycle on D5 is about 50 % (±3 points). (`duty_pct`)

- **Why:** measured 7.88%, but expected ≈ 50% ± 3 pt
- **Feedback:** Same cause as *Within 50 ms of A0 rising to 1.0 V, the duty cycle on D5 is about 30 % (±3 points).* (`duty_pct`). Same root cause: input read from A1 instead of A0, so duty cycle does not track the applied voltage.
- **Where to look:** wrong\_input\_pin.ino:9

### ❌ Within 50 ms of A0 changing to 2.5 V, the duty cycle on D5 is about 76 % (±3 points). (`duty_pct`)

- **Why:** measured 7.86%, but expected ≈ 75.8% ± 3 pt
- **Feedback:** Same cause as *Within 50 ms of A0 rising to 1.0 V, the duty cycle on D5 is about 30 % (±3 points).* (`duty_pct`). Same root cause: input read from A1 instead of A0, so duty cycle does not track the applied voltage.
- **Where to look:** wrong\_input\_pin.ino:9

### ❌ Within 50 ms of A0 changing to 3.1 V, the duty cycle on D5 is about 94 % (±3 points). (`duty_pct`)

- **Why:** measured 7.9%, but expected ≈ 93.9% ± 3 pt
- **Feedback:** Same cause as *Within 50 ms of A0 rising to 1.0 V, the duty cycle on D5 is about 30 % (±3 points).* (`duty_pct`). Same root cause: input read from A1 instead of A0, so duty cycle does not track the applied voltage.
- **Where to look:** wrong\_input\_pin.ino:9

### ❌ Within 50 ms of A0 dropping from 3.1 V to 0.5 V, the duty cycle on D5 falls to about 15 % (±3 points). (`duty_pct`)

- **Why:** measured 7.83%, but expected ≈ 15.2% ± 3 pt
- **Feedback:** Same cause as *Within 50 ms of A0 rising to 1.0 V, the duty cycle on D5 is about 30 % (±3 points).* (`duty_pct`). Same root cause: input read from A1 instead of A0, so duty cycle does not track the applied voltage (it does not fall when A0 drops because A0 is never read).
- **Where to look:** wrong\_input\_pin.ino:9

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
