#pragma once
#include <Arduino.h>

#define PIN_BTN_A 34
#define PIN_BTN_B 35

namespace Buttons {
  bool a();
  bool b();

  void init();
}