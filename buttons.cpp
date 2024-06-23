#include "buttons.h"

namespace Buttons {
  bool a() {
    return digitalRead(PIN_BTN_A) == LOW;
  }

  bool b() {
    return digitalRead(PIN_BTN_B) == LOW;
  }

  void init() {
    pinMode(PIN_BTN_A, INPUT);
    pinMode(PIN_BTN_B, INPUT);
  }
}