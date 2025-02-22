#pragma once
#include <Arduino.h>

#define BUZZER_PIN 14

namespace Buzzer {
  extern bool enabled;
  extern bool playing;

  extern unsigned long endMillis;

  bool play(unsigned int frequency, unsigned long duration); // Returns true if the buzzer was playing
  bool stop(); // Returns true if the buzzer was already playing

  void init(bool enabled = true);
  bool update(); // Returns true if the buzzer was stopped
};