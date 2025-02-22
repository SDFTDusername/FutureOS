#include "buzzer.h"

namespace Buzzer {
  bool playing = false;
  unsigned long endMillis;

  bool play(unsigned int frequency, unsigned long duration) {
    bool oldPlaying = playing;

    tone(BUZZER_PIN, frequency);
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

  void init() {
    pinMode(BUZZER_PIN, OUTPUT);
  }

  bool update() {
    if (playing && millis() >= endMillis)
      return stop();
    
    return false;
  }
};