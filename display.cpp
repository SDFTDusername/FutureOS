#include "display.h"

namespace Display {
  // Adafruit_ST7735 tft = Adafruit_ST7735(TFT_CS, TFT_DC, TFT_RST);
  // Adafruit_ST7735 tft = Adafruit_ST7735(TFT_CS, TFT_DC, TFT_MOSI, TFT_SCLK, TFT_RST);

  Adafruit_GFX_Buffer<Adafruit_ST7735> tft = Adafruit_GFX_Buffer<Adafruit_ST7735>(TFT_WIDTH, TFT_HEIGHT, Adafruit_ST7735(TFT_CS, TFT_DC, TFT_RST));
  // Adafruit_GFX_Buffer<Adafruit_ST7735> tft = Adafruit_GFX_Buffer<Adafruit_ST7735>(TFT_WIDTH, TFT_HEIGHT, Adafruit_ST7735(TFT_CS, TFT_DC, TFT_MOSI, TFT_SCLK, TFT_RST));

  void drawText(const char* text, int16_t x, int16_t y, uint8_t size, uint16_t color, bool textWrap) {
    tft.setCursor(x, y);
    tft.setTextSize(size);
    tft.setTextColor(color);
    tft.setTextWrap(textWrap);
    tft.print(text);
  }

  void init() {
    tft.initR(INITR_BLACKTAB);
    tft.setRotation(3);
  }
}