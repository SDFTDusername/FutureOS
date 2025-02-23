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

  screen.addWidget(new Widgets::Label("Lorem ipsum", Widgets::HorizontalAlignment::LEFT));
  screen.addWidget(new Widgets::Label("Lorem ipsum", Widgets::HorizontalAlignment::CENTER));
  screen.addWidget(new Widgets::Label("Lorem ipsum", Widgets::HorizontalAlignment::RIGHT));
  
  screen.addWidget(new Widgets::Spacing());

  screen.addWidget(new Widgets::Label("Lorem ipsum dolor sit amet, consectetur adipiscing elit.", Widgets::HorizontalAlignment::LEFT));
  screen.addWidget(new Widgets::Label("Lorem ipsum dolor sit amet, consectetur adipiscing elit.", Widgets::HorizontalAlignment::CENTER));
  screen.addWidget(new Widgets::Label("Lorem ipsum dolor sit amet, consectetur adipiscing elit.", Widgets::HorizontalAlignment::RIGHT));

  screen.addWidget(new Widgets::Spacing());

  screen.addWidget(new Widgets::Button("ok", nullptr, Widgets::HorizontalAlignment::CENTER));

  screen.setSelection(8);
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
  
  if (screen.getSelected() && Buttons::pressed[BUTTON_LS])
    if (screen.nextSelection())
      Buzzer::play(1000, 100);

  if (screen.getSelected() && Buttons::pressed[BUTTON_RS]) {
    screen.pressSelection();
    Buzzer::play(2000, 100);
  }

  screen.update(deltaTime);
  screen.draw();

  loopEnd();
}