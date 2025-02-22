#pragma once
#include <Arduino.h>

#define PIN_BTN_LS 34
#define PIN_BTN_RS 35

#define PIN_BTN_UP    0
#define PIN_BTN_DOWN  0
#define PIN_BTN_LEFT  0
#define PIN_BTN_RIGHT 0

#define PIN_BTN_A 0
#define PIN_BTN_B 0
#define PIN_BTN_X 0
#define PIN_BTN_Y 0

#define PIN_BTN_OPTIONS 0

namespace Buttons {
  // Pressed
  extern bool lsPressed;
  extern bool rsPressed;

  extern bool upPressed;
  extern bool downPressed;
  extern bool leftPressed;
  extern bool rightPressed;

  extern bool aPressed;
  extern bool bPressed;
  extern bool xPressed;
  extern bool yPressed;

  extern bool optionsPressed;

  // Just pressed
  extern bool lsJustPressed;
  extern bool rsJustPressed;

  extern bool upJustPressed;
  extern bool downJustPressed;
  extern bool leftJustPressed;
  extern bool rightJustPressed;

  extern bool aJustPressed;
  extern bool bJustPressed;
  extern bool xJustPressed;
  extern bool yJustPressed;

  extern bool optionsJustPressed;

  extern bool useExtension;

  bool ls();
  bool rs();

  bool up();
  bool down();
  bool left();
  bool right();

  bool a();
  bool b();
  bool x();
  bool y();

  bool options();

  void _updateButton(bool& pressed, bool& justPressed);

  void init(bool extensionConnected = false);
  void update();
}