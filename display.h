#pragma once
#include "Adafruit_GFX_Buffer.h"
#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>
#include <SPI.h>
#include <string>

#define TFT_CS 5
#define TFT_RST -1
#define TFT_DC 4
#define TFT_SCLK 18
#define TFT_MOSI 23

#define TFT_WIDTH 128
#define TFT_HEIGHT 160

namespace Display {
  extern Adafruit_GFX_Buffer<Adafruit_ST7735> tft;

  void drawText(const char* text, int16_t x, int16_t y, uint8_t size = 1, uint16_t color = ST77XX_WHITE);
  void drawText(const std::string& text, int16_t x, int16_t y, uint8_t size = 1, uint16_t color = ST77XX_WHITE);

  void init(uint8_t rotation = 3);
}