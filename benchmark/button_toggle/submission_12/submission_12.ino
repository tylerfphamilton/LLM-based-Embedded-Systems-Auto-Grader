// Lab 4 - debounced toggle
//
// Pins: D2 button to ground (internal pull-up, LOW while pressed),
//       D13 LED, Serial1 9600 baud for the state messages.
//
// Debounce logic (no delay()):
//  - armed:   waiting for a press. When D2 first reads LOW, note the time.
//  - If D2 is still LOW CONFIRM_MS later, it's a real press: toggle and disarm.
//    If it went HIGH in the meantime, it was noise; start over.
//  - Re-arm only after D2 has read HIGH continuously for CONFIRM_MS, so
//    bounces on release can't count as another press.

const int BTN = 2;
const int LED = 13;
const unsigned long CONFIRM_MS = 8;

bool armed = true;
bool waiting = false;          // saw a LOW, waiting to confirm
unsigned long since = 0;       // start time of the current check
bool ledState = false;

void setup() {
  pinMode(BTN, INPUT_PULLUP);
  pinMode(LED, OUTPUT);
  digitalWrite(LED, LOW);
  Serial1.begin(9600);
}

void loop() {
  bool down = (digitalRead(BTN) == LOW);
  unsigned long now = millis();

  if (armed) {
    if (!waiting) {
      if (down) { waiting = true; since = now; }
    } else if (!down) {
      waiting = false;                       // bounce, not a press
    } else if (now - since >= CONFIRM_MS) {
      waiting = false;
      armed = false;
      ledState = !ledState;
      digitalWrite(LED, ledState ? HIGH : LOW);
      Serial1.println(ledState ? "ON" : "OFF");
      since = now;
    }
  } else {
    // wait for a clean release before accepting another press
    if (down) {
      since = now;
    } else if (now - since >= CONFIRM_MS) {
      armed = true;
    }
  }
}
