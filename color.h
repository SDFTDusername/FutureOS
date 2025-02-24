#pragma once
#include <math.h>
#include <stdint.h>

struct Color {
  uint8_t red;
  uint8_t green;
  uint8_t blue;
  uint8_t alpha;
  
  Color(uint8_t red, uint8_t green, uint8_t blue, uint8_t alpha = 255);
};