// Lab 4: debounced button toggle (counter / integrator debounce)
//
// D2: button to GND, INPUT_PULLUP (LOW = pressed)
// D13: LED, Serial1 @ 9600: prints ON / OFF on each toggle
//
// The button is sampled once per millisecond. A counter moves up by one
// for every "pressed" sample and down by one for every "released" sample,
// limited to 0..MAX_COUNT. The debounced state only changes when the
// counter hits an end, so short bounces just move it back and forth.

const int BUTTON_PIN = 2;
const int LED_PIN = 13;
const int MAX_COUNT = 5;          // ~5 ms of consistent samples

int counter = 0;
bool pressed = false;             // debounced state
bool ledOn = false;
unsigned long lastSample = 0;

void setup() {
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);
  Serial1.begin(9600);
}

void loop() {
  if (millis() == lastSample) {
    return;                       // one sample per ms
  }
  lastSample = millis();

  if (digitalRead(BUTTON_PIN) == LOW) {
    if (counter < MAX_COUNT) counter++;
  } else {
    if (counter > 0) counter--;
  }

  if (!pressed && counter == MAX_COUNT) {
    pressed = true;               // new press: toggle
    ledOn = !ledOn;
    digitalWrite(LED_PIN, ledOn ? HIGH : LOW);
    Serial1.println(ledOn ? "ON" : "OFF");
  } else if (pressed && counter == 0) {
    pressed = false;              // fully released
  }
}
