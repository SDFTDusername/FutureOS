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
  
  if (Buttons::released[BUTTON_LS])
    screen.nextSelection();
  
  if (Buttons::released[BUTTON_RS])
    screen.pressSelection();

  screen.update(deltaTime);
  screen.draw();

  loopEnd();
}