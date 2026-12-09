// Lab 6 - analog dimmer with a little smoothing
//
// Hardware: pot wiper -> A0, LED -> D5
//
// Each pass through loop() takes one reading and keeps the last 8 in a
// ring buffer. The average of those 8 is used for the LED, which smooths
// out ADC noise. A reading takes well under a millisecond, so the whole
// buffer refreshes in a few ms, far inside the 50 ms requirement.
//
// average (0..1023) -> duty (0..255) with map().

const int POT_PIN = A0;
const int LED_PIN = 5;
const int N = 8;

int samples[N];
int idx = 0;
long total = 0;

void setup() {
  pinMode(LED_PIN, OUTPUT);
  // fill the buffer so the first average is valid
  for (int i = 0; i < N; i++) {
    samples[i] = analogRead(POT_PIN);
    total += samples[i];
  }
}

void loop() {
  total -= samples[idx];
  samples[idx] = analogRead(POT_PIN);
  total += samples[idx];
  idx = (idx + 1) % N;

  int avg = total / N;
  analogWrite(LED_PIN, map(avg, 0, 1023, 0, 255));
}
