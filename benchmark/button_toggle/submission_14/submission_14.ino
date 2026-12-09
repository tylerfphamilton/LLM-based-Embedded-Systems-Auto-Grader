// Lab 4: button toggle
//
// The debouncing is wrapped in a small struct so loop() stays readable.
// Debouncer::update() reads the pin and returns true exactly once, when
// the debounced level goes from released (HIGH) to pressed (LOW). The
// raw level has to stay the same for `holdMs` before it is accepted.
//
// Hardware: button D2 -> GND (INPUT_PULLUP), LED on LED_BUILTIN,
//           Serial1 at 9600 baud for "ON"/"OFF".

struct Debouncer {
  uint8_t pin;
  unsigned long holdMs;
  int raw;
  int stable;
  unsigned long rawSince;

  void begin(uint8_t p, unsigned long hold) {
    pin = p;
    holdMs = hold;
    pinMode(pin, INPUT_PULLUP);
    raw = stable = digitalRead(pin);
    rawSince = millis();
  }

  // true on a debounced HIGH -> LOW transition
  bool fell() {
    int now = digitalRead(pin);
    if (now != raw) {
      raw = now;
      rawSince = millis();
    }
    if (raw != stable && millis() - rawSince >= holdMs) {
      stable = raw;
      return stable == LOW;
    }
    return false;
  }
};

Debouncer button;
bool lit = false;

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, LOW);
  Serial1.begin(9600);
  button.begin(2, 6);
}

void loop() {
  if (button.fell()) {
    lit = !lit;
    digitalWrite(LED_BUILTIN, lit ? HIGH : LOW);
    Serial1.println(lit ? "ON" : "OFF");
  }
}
