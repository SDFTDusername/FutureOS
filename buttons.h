#pragma once
#include <Arduino.h>
#include <stdint.h>

#define BUTTON_COUNT 11

// BUTTON PINS

#define PIN_BTN_LS 34
#define PIN_BTN_RS 35

#define PIN_BTN_UP    25
#define PIN_BTN_DOWN  26
#define PIN_BTN_LEFT  0 // 14 ?
#define PIN_BTN_RIGHT 0 // 15 ?

#define PIN_BTN_A 0 // 3 ?
#define PIN_BTN_B 32
#define PIN_BTN_X 33
#define PIN_BTN_Y 0 // 9 ?

#define PIN_BTN_OPTIONS 16 // ?

// BUTTON INDEXES

#define BUTTON_LS 0
#define BUTTON_RS 1

#define BUTTON_UP    2
#define BUTTON_DOWN  3
#define BUTTON_LEFT  4
#define BUTTON_RIGHT 5

#define BUTTON_A 6
#define BUTTON_B 7
#define BUTTON_X 8
#define BUTTON_Y 9

#define BUTTON_OPTIONS 10

namespace Buttons {
  extern bool down[BUTTON_COUNT];
  extern bool pressed[BUTTON_COUNT];
  extern bool released[BUTTON_COUNT];

  extern bool useExtension;

  void _updateButton(uint8_t index, bool justPressed);

  void init(bool extensionConnected = false);
  void update();
}