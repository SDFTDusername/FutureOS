#pragma once
#include <Adafruit_NeoPixel.h>
#include <stdint.h>
#include "color.h"

#define LED_PIN 13
#define LED_COUNT 3

namespace Lights {
  extern Adafruit_NeoPixel pixels;

  void setBrightness(uint8_t brightness);
  uint8_t getBrightness();

  void setPixelColor(uint8_t index, Color color, bool showChanges = false, bool waitShow = true);
  void setAllPixelColors(Color color, bool showChanges = false, bool waitShow = true);

  Color getPixelColor(uint8_t index);
  
  void clear(bool showChanges = false, bool waitShow = true);

  void init();
  void show(bool waitShow = true);
}