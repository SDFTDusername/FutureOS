#include <Arduino.h>
#include <string>
#include "buzzer.h"
#include "buttons.h"
#include "gui.h"

Screen screen = Screen();

double deltaTime = 0;
int count = 0;

unsigned long startTime;

void setup() {
  Buzzer::init();
  Buttons::init();
  Display::init();

  screen.addWidget(new Widgets::CheckBox("CheckBox1"));
  screen.addWidget(new Widgets::CheckBox("CheckBox2"));
  screen.addWidget(new Widgets::CheckBox("CheckBox3"));

  screen.addWidget(new Widgets::Spacing());

  for (int i = 0; i < 10; ++i)
    screen.addWidget(new Widgets::RadioButton("RadioButton" + std::to_string(i), 0));
}

void loopStart() {
  startTime = millis();

  Buzzer::update();
  Buttons::update();
}

void loopEnd() {
  deltaTime = ((double)(millis() - startTime)) / 1000;
}

void loop() {
  loopStart();
  
  if (Buttons::pressed[BUTTON_LS]) {
    screen.nextSelection();
    Buzzer::play(1000, 100);
  }

  if (Buttons::pressed[BUTTON_RS]) {
    screen.pressSelection();
    Buzzer::play(2000, 100);
  }

  screen.update(deltaTime);
  screen.draw();

  loopEnd();
}