#include "buzzer.h"

namespace Buzzer {
  bool enabled;
  bool playing = false;

  unsigned long endMillis;

  bool play(unsigned int frequency, unsigned long duration) {
    bool oldPlaying = playing;

    if (enabled) tone(BUZZER_PIN, frequency);
    playing = true;

    endMillis = millis() + duration;

    return oldPlaying;
  }

  bool stop() {
    bool oldPlaying = playing;

    noTone(BUZZER_PIN);
    playing = false;

    return oldPlaying;
  }

  void init(bool enabled) {
    Buzzer::enabled = enabled;
    pinMode(BUZZER_PIN, OUTPUT);
  }

  bool update() {
    if (playing && millis() >= endMillis)
      return stop();
    
    return false;
  }
};