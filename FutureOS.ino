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

  screen.addWidget(new Widgets::Label("Awesome counter!", Widgets::CENTER));
  screen.addWidget(new Widgets::Spacing());

  screen.addWidget(new Widgets::Button("Increase", []() {
    ++count;
    screen.getWidgetByTag<Widgets::Label>("count")->setText(std::to_string(count));

    Buzzer::play(2000, 100);
  }));
  
  screen.addWidget(new Widgets::Button("Decrease", []() {
    --count;
    screen.getWidgetByTag<Widgets::Label>("count")->setText(std::to_string(count));

    Buzzer::play(1000, 100);
  }));

  screen.addWidget(new Widgets::Spacing());
  screen.addWidget((new Widgets::Label("0", Widgets::CENTER))->setTag("count"));
  screen.addWidget(new Widgets::Spacing());

  screen.selection = 2;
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

  Display::tft.fillScreen(ST77XX_BLACK);
  screen.draw();
  Display::tft.display();

  loopEnd();
}