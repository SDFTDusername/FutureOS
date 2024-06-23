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

  screen.addWidget(new Widgets::Label("Label 1"));
  screen.addWidget(new Widgets::Button("Button 1"));
  screen.addWidget(new Widgets::Button("Button 2"));
  
  screen.addWidget(new Widgets::Spacing());

  screen.addWidget(new Widgets::Label("Label 2"));
  screen.addWidget(new Widgets::Button("Button 3"));
  screen.addWidget(new Widgets::Button("Button 4", Widgets::Center));
  screen.addWidget(new Widgets::Button("Button 5", Widgets::Right));

  screen.addWidget(new Widgets::Spacing());

  screen.addWidget(new Widgets::Button("Button 6"));
  screen.addWidget(new Widgets::Button("Button 7"));
  screen.addWidget(new Widgets::Button("Button 8"));

  screen.addWidget(new Widgets::Spacing());
  screen.addWidget(new Widgets::Spacing());
  screen.addWidget(new Widgets::Spacing());

  screen.addWidget(new Widgets::Button("Button 9",  Widgets::Right));
  screen.addWidget(new Widgets::Button("Button 10", Widgets::Right));
  screen.addWidget(new Widgets::Button("Button 11", Widgets::Right));

  screen.selection = 1;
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