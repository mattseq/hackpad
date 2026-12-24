#include <Arduino.h>
#include <HijelHID_BLEKeyboard.h>

#define SWITCH_PIN D1
#define LED_PIN LED_BUILTIN

HijelHID_BLEKeyboard keyboard("XIAO Keyboard", "DIY");

bool previousState = HIGH;

void setup() {
  pinMode(SWITCH_PIN, INPUT_PULLUP);
  pinMode(LED_PIN, OUTPUT);

  keyboard.begin();
}

void loop() {
  bool pressed = digitalRead(SWITCH_PIN) == LOW;

  if (pressed && !previousState && keyboard.isConnected()) {
    keyboard.tap(KEY_SPACE);
  }

  previousState = pressed;

  digitalWrite(LED_PIN, keyboard.isConnected() ? LOW : HIGH);

  delay(20);
}
