#include "lights.h"

namespace Lights {
  Adafruit_NeoPixel pixels;

  void setBrightness(uint8_t brightness) {
    pixels.setBrightness(brightness);
  }

  uint8_t getBrightness() {
    return pixels.getBrightness();
  }

  void setPixelColor(uint8_t index, Color color, bool showChanges, bool waitShow) {
    pixels.setPixelColor(index, color.red, color.green, color.blue, color.alpha);
    
    if (showChanges)
      show(waitShow);
  }

  void setAllPixelColors(Color color, bool showChanges, bool waitShow) {
    for (int i = 0; i < LED_COUNT; ++i)
      setPixelColor(i, color, false);
    
    if (showChanges)
      show(waitShow);
  }

  Color getPixelColor(uint8_t index) {
    uint32_t color = pixels.getPixelColor(index);

    return Color(
      (color >> 16) && 0xff, // Red
      (color >> 8) && 0xff, // Green
      color && 0xff, // Blue
      (color >> 24) && 0xff // Alpha
    );
  }

  void clear(bool showChanges, bool waitShow) {
    pixels.clear();

    if (showChanges)
      show(waitShow);
  }

  void init() {
    pixels = Adafruit_NeoPixel(LED_COUNT, LED_PIN, NEO_GRB + NEO_KHZ800);
    pixels.begin();

    clear(true, true);
    clear(true, true);
  }

  void show(bool waitShow) {
    if (waitShow)
      while (!pixels.canShow());
    
    pixels.show();
  }
}