/*
 * Lab 4 - Button toggle with shift-register debounce
 *
 * Every 1 ms the raw button level is shifted into a 16-bit history
 * (1 = released, 0 = pressed, newest sample in bit 0). The top 3 bits are
 * forced to 1, so only the last 13 samples matter:
 *     history == 0xF000
 * means one "released" sample followed by 12 "pressed" samples in a row,
 * i.e. the button has just settled down. That pattern can only appear
 * once per press, so bounces can't cause a second toggle.
 *
 * D2 = button (INPUT_PULLUP), LED_BUILTIN = LED, Serial1 = 9600 baud.
 */

#define BTN_PIN 2

uint16_t history = 0xFFFF;    // start as "released"
bool led = false;
unsigned long tick = 0;

void setup() {
  pinMode(BTN_PIN, INPUT_PULLUP);
  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, LOW);
  Serial1.begin(9600);
}

void loop() {
  unsigned long now = millis();
  if (now == tick) return;    // one sample per ms
  tick = now;

  history = (history << 1) | (digitalRead(BTN_PIN) == HIGH ? 1 : 0) | 0xE000;

  if (history == 0xF000) {
    led = !led;
    digitalWrite(LED_BUILTIN, led ? HIGH : LOW);
    Serial1.println(led ? "ON" : "OFF");
  }
}
