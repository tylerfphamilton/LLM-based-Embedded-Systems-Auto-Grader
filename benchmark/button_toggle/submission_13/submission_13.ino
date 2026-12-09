/*
 * Lab 4 - Debounced toggle using a pin-change interrupt
 *
 * The interrupt (CHANGE on D2) only records *when* the pin last changed.
 * loop() waits until the pin has been quiet for QUIET_MS, then reads the
 * settled level. A settled LOW that differs from the last settled level
 * is a new press -> toggle the LED and print the new state.
 *
 * D2 = button (INPUT_PULLUP, LOW = pressed), D13 = LED, Serial1 @ 9600.
 */

const int BUTTON_PIN = 2;
const int LED_PIN = 13;
const unsigned long QUIET_MS = 10;

volatile unsigned long lastEdgeMs = 0;   // written in the ISR
int settled = HIGH;                       // last debounced level
bool ledOn = false;

void onEdge() {
  lastEdgeMs = millis();
}

void setup() {
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);
  Serial1.begin(9600);
  attachInterrupt(digitalPinToInterrupt(BUTTON_PIN), onEdge, CHANGE);
}

void loop() {
  noInterrupts();
  unsigned long edge = lastEdgeMs;        // copy safely
  interrupts();

  if (millis() - edge < QUIET_MS) {
    return;                               // still bouncing
  }

  int level = digitalRead(BUTTON_PIN);
  if (level != settled) {
    settled = level;
    if (settled == LOW) {
      ledOn = !ledOn;
      digitalWrite(LED_PIN, ledOn ? HIGH : LOW);
      Serial1.println(ledOn ? "ON" : "OFF");
    }
  }
}
