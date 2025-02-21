#include <Arduino.h>
#include <string>
#include "buttons.h"
#include "gui.h"

#define BUZZER_PIN 14

Screen screen = Screen();

double deltaTime = 0;
int count = 0;

bool aPressed = false;
bool bPressed = false;

bool aJustPressed = false;
bool bJustPressed = false;

unsigned long startTime;

void setup() {
  pinMode(BUZZER_PIN, OUTPUT);

  Buttons::init();
  Display::init();

  screen.addWidget(new Widgets::Label("Awesome counter!", Widgets::CENTER));
  screen.addWidget(new Widgets::Spacing());

  screen.addWidget(new Widgets::Button("Increase", []() {
    ++count;
    screen.getWidgetByTag<Widgets::Label>("count")->setText(std::to_string(count));

    tone(BUZZER_PIN, 2000, 100);
  }));
  
  screen.addWidget(new Widgets::Button("Decrease", []() {
    --count;
    screen.getWidgetByTag<Widgets::Label>("count")->setText(std::to_string(count));

    tone(BUZZER_PIN, 1000, 100);
  }));

  screen.addWidget(new Widgets::Spacing());
  screen.addWidget((new Widgets::Label("0", Widgets::CENTER))->setTag("count"));
  screen.addWidget(new Widgets::Spacing());

  screen.selection = 2;
}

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