# Autograder report: analog_dimmer_opus

**Submission:** `reads_once`  
**Result: 1 of 6 checks passed** · 5 failed · 0 borderline · 0 could not be measured

> Sets several voltages on A0 with the DAC and checks that the PWM duty cycle on D5 follows the line 0 V → 0 %, 3.3 V → 100 % within ±3 percentage points, no more than 50 ms after each change (rising and falling).

| Requirement | Quantity | Expected | Measured | Verdict |
|---|---|---|---|---|
| At 0.2 V on A0 the duty cycle on D5 is about 6 % (±3 points). | `duty_pct` | ≈ 6.1% ± 3 pt | 5.85% | ✅ PASS |
| Within 50 ms of A0 rising to 1.0 V, the duty cycle on D5 is about 30 % (±3 points). | `duty_pct` | ≈ 30.3% ± 3 pt | 5.85% | ❌ FAIL |
| Within 50 ms of A0 changing to 1.65 V, the duty cycle on D5 is about 50 % (±3 points). | `duty_pct` | ≈ 50% ± 3 pt | 5.86% | ❌ FAIL |
| Within 50 ms of A0 changing to 2.5 V, the duty cycle on D5 is about 76 % (±3 points). | `duty_pct` | ≈ 75.8% ± 3 pt | 5.85% | ❌ FAIL |
| Within 50 ms of A0 changing to 3.1 V, the duty cycle on D5 is about 94 % (±3 points). | `duty_pct` | ≈ 93.9% ± 3 pt | 5.85% | ❌ FAIL |
| Within 50 ms of A0 dropping from 3.1 V to 0.5 V, the duty cycle on D5 falls to about 15 % (±3 points). | `duty_pct` | ≈ 15.2% ± 3 pt | 5.85% | ❌ FAIL |

## What to fix

### ❌ Within 50 ms of A0 rising to 1.0 V, the duty cycle on D5 is about 30 % (±3 points). (`duty_pct`)

- **Why:** measured 5.85%, but expected ≈ 30.3% ± 3 pt
- **Feedback:** analogRead(potPin) and analogWrite(ledPin, pwm) are only called once inside setup() (reads\_once.ino:18-20), and loop() is empty, so the PWM duty is latched to whatever the pot read at power-up (~6%, matching the very first passed check at 0.2V) and never updates again. All later voltage changes on A0 are ignored, which is why every subsequent measurement reads the same ~5.85% instead of tracking the new voltage. To fix, move the read/convert/write sequence into loop() so it re-samples A0 continuously.
- **Where to look:** reads\_once.ino:18

### ❌ Within 50 ms of A0 changing to 1.65 V, the duty cycle on D5 is about 50 % (±3 points). (`duty_pct`)

- **Why:** measured 5.86%, but expected ≈ 50% ± 3 pt
- **Feedback:** Same cause as *Within 50 ms of A0 rising to 1.0 V, the duty cycle on D5 is about 30 % (±3 points).* (`duty_pct`). Same cause: PWM value is frozen from the single setup() read and never reflects the new A0 voltage.
- **Where to look:** reads\_once.ino:18

### ❌ Within 50 ms of A0 changing to 2.5 V, the duty cycle on D5 is about 76 % (±3 points). (`duty_pct`)

- **Why:** measured 5.85%, but expected ≈ 75.8% ± 3 pt
- **Feedback:** Same cause as *Within 50 ms of A0 rising to 1.0 V, the duty cycle on D5 is about 30 % (±3 points).* (`duty_pct`). Same cause: PWM value is frozen from the single setup() read and never reflects the new A0 voltage.
- **Where to look:** reads\_once.ino:18

### ❌ Within 50 ms of A0 changing to 3.1 V, the duty cycle on D5 is about 94 % (±3 points). (`duty_pct`)

- **Why:** measured 5.85%, but expected ≈ 93.9% ± 3 pt
- **Feedback:** Same cause as *Within 50 ms of A0 rising to 1.0 V, the duty cycle on D5 is about 30 % (±3 points).* (`duty_pct`). Same cause: PWM value is frozen from the single setup() read and never reflects the new A0 voltage.
- **Where to look:** reads\_once.ino:18

### ❌ Within 50 ms of A0 dropping from 3.1 V to 0.5 V, the duty cycle on D5 falls to about 15 % (±3 points). (`duty_pct`)

- **Why:** measured 5.85%, but expected ≈ 15.2% ± 3 pt
- **Feedback:** Same cause as *Within 50 ms of A0 rising to 1.0 V, the duty cycle on D5 is about 30 % (±3 points).* (`duty_pct`). Same cause: PWM value is frozen from the single setup() read and never reflects the new A0 voltage.
- **Where to look:** reads\_once.ino:18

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
