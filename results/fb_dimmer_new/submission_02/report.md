# Autograder report: analog_dimmer_opus

**Submission:** `submission_02`  
**Result: 1 of 6 checks passed** · 5 failed · 0 borderline · 0 could not be measured

> Sets several voltages on A0 with the DAC and checks that the PWM duty cycle on D5 follows the line 0 V → 0 %, 3.3 V → 100 % within ±3 percentage points, no more than 50 ms after each change (rising and falling).

| Requirement | Quantity | Expected | Measured | Verdict |
|---|---|---|---|---|
| At 0.2 V on A0 the duty cycle on D5 is about 6 % (±3 points). | `duty_pct` | ≈ 6.1% ± 3 pt | 7.82% | ✅ PASS |
| Within 50 ms of A0 rising to 1.0 V, the duty cycle on D5 is about 30 % (±3 points). | `duty_pct` | ≈ 30.3% ± 3 pt | 41.35% | ❌ FAIL |
| Within 50 ms of A0 changing to 1.65 V, the duty cycle on D5 is about 50 % (±3 points). | `duty_pct` | ≈ 50% ± 3 pt | 68.37% | ❌ FAIL |
| Within 50 ms of A0 changing to 2.5 V, the duty cycle on D5 is about 76 % (±3 points). | `duty_pct` | ≈ 75.8% ± 3 pt | no value (null) | ❌ FAIL |
| Within 50 ms of A0 changing to 3.1 V, the duty cycle on D5 is about 94 % (±3 points). | `duty_pct` | ≈ 93.9% ± 3 pt | no value (null) | ❌ FAIL |
| Within 50 ms of A0 dropping from 3.1 V to 0.5 V, the duty cycle on D5 falls to about 15 % (±3 points). | `duty_pct` | ≈ 15.2% ± 3 pt | 20.44% | ❌ FAIL |

## What to fix

### ❌ Within 50 ms of A0 rising to 1.0 V, the duty cycle on D5 is about 30 % (±3 points). (`duty_pct`)

- **Why:** measured 41.35%, but expected ≈ 30.3% ± 3 pt
- **Feedback:** setup() calls analogReference(AR\_INTERNAL2V4), which makes the ADC's full-scale value 2.4 V instead of the 3.3 V the assignment assumes. So analogRead() returns readings as if the input were scaled over 0–2.4 V, inflating the computed duty by a factor of about 3.3/2.4 ≈ 1.375 (30.3% × 1.375 ≈ 41.6%, matching the measured 41.35%). Check line 17 in submission\_02.ino and either remove the analogReference() call (use AR\_DEFAULT) or rescale the reading math in loop() to match a 2.4 V reference.
- **Where to look:** submission\_02.ino:17

### ❌ Within 50 ms of A0 changing to 1.65 V, the duty cycle on D5 is about 50 % (±3 points). (`duty_pct`)

- **Why:** measured 68.37%, but expected ≈ 50% ± 3 pt
- **Feedback:** Same cause as *Within 50 ms of A0 rising to 1.0 V, the duty cycle on D5 is about 30 % (±3 points).* (`duty_pct`). Same wrong-reference scaling issue as duty\_1000mv (1.65 V × 1.375 ≈ 2.27 V-equivalent reading, giving ~68.75% instead of 50%).
- **Where to look:** submission\_02.ino:17

### ❌ Within 50 ms of A0 changing to 2.5 V, the duty cycle on D5 is about 76 % (±3 points). (`duty_pct`)

- **Why:** nothing was measured for 'duty\_pct' (null, e.g. no signal or no response); expected ≈ 75.8% ± 3 pt
- **Feedback:** Same cause as *Within 50 ms of A0 rising to 1.0 V, the duty cycle on D5 is about 30 % (±3 points).* (`duty_pct`). Because of the same 2.4 V reference, once A0 reaches or exceeds 2.4 V the ADC reading saturates at 1023, making duty = reading\*255/1023 = 255, i.e. analogWrite() holds D5 permanently HIGH with no toggling edges — which the frequency counter reports as 'no signal' rather than 100% duty.
- **Where to look:** submission\_02.ino:17

### ❌ Within 50 ms of A0 changing to 3.1 V, the duty cycle on D5 is about 94 % (±3 points). (`duty_pct`)

- **Why:** nothing was measured for 'duty\_pct' (null, e.g. no signal or no response); expected ≈ 93.9% ± 3 pt
- **Feedback:** Same cause as *Within 50 ms of A0 rising to 1.0 V, the duty cycle on D5 is about 30 % (±3 points).* (`duty_pct`). Same saturation effect as duty\_2500mv: at 3.1 V the ADC reading is clipped to 1023 due to the 2.4 V reference, producing a constant-HIGH output on D5 with zero edges.
- **Where to look:** submission\_02.ino:17

### ❌ Within 50 ms of A0 dropping from 3.1 V to 0.5 V, the duty cycle on D5 falls to about 15 % (±3 points). (`duty_pct`)

- **Why:** measured 20.44%, but expected ≈ 15.2% ± 3 pt
- **Feedback:** Same cause as *Within 50 ms of A0 rising to 1.0 V, the duty cycle on D5 is about 30 % (±3 points).* (`duty_pct`). Same wrong-reference scaling issue as duty\_1000mv (0.5 V × 1.375 ≈ 0.69 V-equivalent reading, giving ~20.6% instead of 15.2%, matching the measured 20.44%).
- **Where to look:** submission\_02.ino:17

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
