#include "buttons.h"

namespace Buttons {
  // Pressed
  bool lsPressed = false;
  bool rsPressed = false;
  
  bool upPressed    = false;
  bool downPressed  = false;
  bool leftPressed  = false;
  bool rightPressed = false;
  
  bool aPressed = false;
  bool bPressed = false;
  bool xPressed = false;
  bool yPressed = false;
  
  bool optionsPressed = false;

  // Just pressed
  bool lsJustPressed = false;
  bool rsJustPressed = false;
  
  bool upJustPressed    = false;
  bool downJustPressed  = false;
  bool leftJustPressed  = false;
  bool rightJustPressed = false;
  
  bool aJustPressed = false;
  bool bJustPressed = false;
  bool xJustPressed = false;
  bool yJustPressed = false;
  
  bool optionsJustPressed = false;

  bool useExtension;

  bool ls() { return digitalRead(PIN_BTN_LS) == LOW; }
  bool rs() { return digitalRead(PIN_BTN_RS) == LOW; }

  bool up()    { return digitalRead(PIN_BTN_UP) ==    LOW; }
  bool down()  { return digitalRead(PIN_BTN_DOWN) ==  LOW; }
  bool left()  { return digitalRead(PIN_BTN_LEFT) ==  LOW; }
  bool right() { return digitalRead(PIN_BTN_RIGHT) == LOW; }

  bool a() { return digitalRead(PIN_BTN_A) == LOW; }
  bool b() { return digitalRead(PIN_BTN_B) == LOW; }
  bool x() { return digitalRead(PIN_BTN_X) == LOW; }
  bool y() { return digitalRead(PIN_BTN_Y) == LOW; }

  bool options() { return digitalRead(PIN_BTN_OPTIONS) == LOW; }

  void _updateButton(bool& pressed, bool& justPressed, const bool& isPressed) {
    if (pressed != isPressed) {
      pressed = isPressed;
      if (isPressed)
        justPressed = true;
    } else
      justPressed = false;
  }

  void init(bool extensionPlugged) {
    useExtension = extensionPlugged;
    
    pinMode(PIN_BTN_LS, INPUT);
    pinMode(PIN_BTN_RS, INPUT);

    if (useExtension) {
      pinMode(PIN_BTN_UP,    INPUT);
      pinMode(PIN_BTN_DOWN,  INPUT);
      pinMode(PIN_BTN_LEFT,  INPUT);
      pinMode(PIN_BTN_RIGHT, INPUT);
      
      pinMode(PIN_BTN_A, INPUT);
      pinMode(PIN_BTN_B, INPUT);
      pinMode(PIN_BTN_X, INPUT);
      pinMode(PIN_BTN_Y, INPUT);
      
      pinMode(PIN_BTN_OPTIONS, INPUT);
    }
  }

  void update() {
    _updateButton(lsPressed, lsJustPressed, ls());
    _updateButton(rsPressed, rsJustPressed, rs());
    
    if (useExtension) {
      _updateButton(leftPressed,  leftJustPressed,  left());
      _updateButton(rightPressed, rightJustPressed, right());
      _updateButton(upPressed,    upJustPressed,    up());
      _updateButton(downPressed,  downJustPressed,  down());
      
      _updateButton(aPressed, aJustPressed, a());
      _updateButton(bPressed, bJustPressed, b());
      _updateButton(xPressed, xJustPressed, x());
      _updateButton(yPressed, yJustPressed, y());
      
      _updateButton(optionsPressed, optionsJustPressed, options());
    }
  }
}