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

  screen.addWidget(new Widgets::Button("Add label", []() {
    screen.addWidget(new Widgets::Label("Hello World!"));
  }));

  screen.addWidget(new Widgets::Button("Add label 2", []() {
    screen.addWidget(new Widgets::Label("Hi World!"));
  }));

  screen.selection = 0;
}

bool aPressed = false;
bool bPressed = false;

bool aJustPressed = false;
bool bJustPressed = false;

unsigned long startTime;
void loopStart() {
  startTime = millis();
  Buttons::update();
}

void loopEnd() {
  deltaTime = ((double)(millis() - startTime)) / 1000;
}

void loop() {
  if (Buttons::lsJustPressed)
    screen.nextSelection();
  
  if (Buttons::rsJustPressed)
    screen.pressSelection();

  loopStart();

  Display::tft.fillScreen(ST77XX_BLACK);
  screen.draw();
  Display::tft.display();

  loopEnd();
}