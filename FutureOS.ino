#include <Arduino.h>
#include "buttons.h"
#include "screen.h"

#define BUZZER_PIN 14

double deltaTime = 0;

Screen screen = Screen();

void setup() {
  pinMode(BUZZER_PIN, OUTPUT);

  Buttons::init();
  Display::init();

  screen.addWidget(new Widgets::Label(Vector2(0, 0),                      "Label 1"));
  screen.addWidget(new Widgets::Button(Vector2(0, screen.highestY + 2),   "Button 1"));
  screen.addWidget(new Widgets::Button(Vector2(0, screen.highestY + 2),   "Button 2"));
  screen.addWidget(new Widgets::Label(Vector2(0, screen.highestY + 2),    "Label 2"));
  screen.addWidget(new Widgets::Button(Vector2(0, screen.highestY + 2),   "Button 3"));
  screen.addWidget(new Widgets::Button(Vector2(50, screen.highestY + 22), "Button 4"));

  screen.selection = 1;
}

bool aPressed = false;
bool bPressed = false;

bool aJustPressed = false;
bool bJustPressed = false;

unsigned long startTime;
void loopStart() {
  bool _aPressed = Buttons::a();
  bool _bPressed = Buttons::b();

  if (aPressed != _aPressed) {
    aPressed = _aPressed;
    if (_aPressed)
      aJustPressed = true;
  } else
    aJustPressed = false;
  
  if (bPressed != _bPressed) {
    bPressed = _bPressed;
    if (_bPressed)
      bJustPressed = true;
  } else
    bJustPressed = false;
  
  startTime = millis();
}

void loopEnd() {
  deltaTime = ((double)(millis() - startTime)) / 1000;
}

void loop() {
  if (aJustPressed)
    screen.nextSelection();
  
  if (bJustPressed)
    screen.pressSelection();

  loopStart();

  Display::tft.fillScreen(ST77XX_BLACK);
  screen.draw();
  Display::tft.display();

  loopEnd();
}