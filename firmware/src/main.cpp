#include <Arduino.h>
#include <HijelHID_BLEKeyboard.h>

#define SWITCH_PIN D1
#define LED_PIN LED_BUILTIN

HijelHID_BLEKeyboard keyboard("XIAO Keyboard", "DIY");

constexpr unsigned long PRESS_MS = 1;
constexpr unsigned long RELEASE_MS = 5;

int lastReading = HIGH;
int stableState = HIGH;
unsigned long lastChange = 0;

void setup() {
  pinMode(SWITCH_PIN, INPUT_PULLUP);
  pinMode(LED_PIN, OUTPUT);
  keyboard.begin();
}

void loop() {
  int reading = digitalRead(SWITCH_PIN);
  unsigned long now = millis();

  // restart the timer whenever the raw input changes.
  if (reading != lastReading) {
    lastReading = reading;
    lastChange = now;
  }

  // use different debounce times for press and release
  unsigned long debounceMs = (reading == LOW) ? PRESS_MS : RELEASE_MS;

  // only if reading hasnt changed in the last `debounceMs`
  if (reading != stableState && now - lastChange >= debounceMs) {
    stableState = reading;

    if (stableState == LOW && keyboard.isConnected()) {
      keyboard.tap(KEY_SPACE);
    }
  }

  digitalWrite(LED_PIN, keyboard.isConnected() ? LOW : HIGH);
}
