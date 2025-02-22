#include "buttons.h"

namespace Buttons {
  bool down[BUTTON_COUNT];
  bool pressed[BUTTON_COUNT];
  bool released[BUTTON_COUNT];

  bool useExtension;

  void _updateButton(uint8_t index, bool isDown) {
    if (down[index] != isDown) {
      down[index] = isDown;

      if (isDown)
        pressed[index] = true;
      else
        released[index] = true;
    } else {
      pressed[index] = false;
      released[index] = false;
    }
  }

  void init(bool extensionPlugged) {
    useExtension = extensionPlugged;
    
    pinMode(PIN_BTN_LS, INPUT);
    pinMode(PIN_BTN_RS, INPUT);

    if (useExtension) {
      pinMode(PIN_BTN_UP,    INPUT);
      pinMode(PIN_BTN_DOWN,  INPUT);
      pinMode(PIN_BTN_LEFT,  INPUT);
      pinMode(PIN_BTN_RIGHT, INPUT);
      
      pinMode(PIN_BTN_A, INPUT);
      pinMode(PIN_BTN_B, INPUT);
      pinMode(PIN_BTN_X, INPUT);
      pinMode(PIN_BTN_Y, INPUT);
      
      pinMode(PIN_BTN_OPTIONS, INPUT);
    }
  }

  void update() {
    _updateButton(BUTTON_LS, digitalRead(PIN_BTN_LS) == LOW);
    _updateButton(BUTTON_RS, digitalRead(PIN_BTN_RS) == LOW);
    
    if (useExtension) {
      _updateButton(BUTTON_UP,    digitalRead(PIN_BTN_UP) == LOW);
      _updateButton(BUTTON_DOWN,  digitalRead(PIN_BTN_DOWN) == LOW);
      _updateButton(BUTTON_LEFT,  digitalRead(PIN_BTN_LEFT) == LOW);
      _updateButton(BUTTON_RIGHT, digitalRead(PIN_BTN_RIGHT) == LOW);
      
      _updateButton(BUTTON_A, digitalRead(PIN_BTN_A) == LOW);
      _updateButton(BUTTON_B, digitalRead(PIN_BTN_B) == LOW);
      _updateButton(BUTTON_X, digitalRead(PIN_BTN_X) == LOW);
      _updateButton(BUTTON_Y, digitalRead(PIN_BTN_Y) == LOW);
      
      _updateButton(BUTTON_OPTIONS, digitalRead(PIN_BTN_OPTIONS) == LOW);
    }
  }
}