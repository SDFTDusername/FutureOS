#include "display.h"

namespace Display {
  Adafruit_GFX_Buffer<Adafruit_ST7735> tft = Adafruit_GFX_Buffer<Adafruit_ST7735>(TFT_WIDTH, TFT_HEIGHT, Adafruit_ST7735(TFT_CS, TFT_DC, TFT_RST));
  
  void drawText(const char* text, int16_t x, int16_t y, uint8_t size, uint16_t color) {
    tft.setTextSize(size);
    tft.setTextColor(color);
    tft.setTextWrap(false);

    tft.setCursor(x, y);
    tft.print(text);
  }

  void drawText(const std::string& text, int16_t x, int16_t y, uint8_t size, uint16_t color) {
    drawText(text.c_str(), x, y, size, color);
  }

  void init(uint8_t rotation) {
    tft.initR(INITR_BLACKTAB);
    tft.setRotation(rotation);
  }
}