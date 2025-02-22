#include <Arduino.h>
#include <string>
#include "buzzer.h"
#include "buttons.h"
#include "gui.h"

Screen screen = Screen();

double deltaTime = 0;
int count = 0;

unsigned long startTime;

Widgets::Label* ls_widget = new Widgets::Label("000");
Widgets::Label* rs_widget = new Widgets::Label("000");

Widgets::Label* up_widget = new Widgets::Label("000");
Widgets::Label* down_widget = new Widgets::Label("000");
Widgets::Label* left_widget = new Widgets::Label("000");
Widgets::Label* right_widget = new Widgets::Label("000");

Widgets::Label* a_widget = new Widgets::Label("000");
Widgets::Label* b_widget = new Widgets::Label("000");
Widgets::Label* x_widget = new Widgets::Label("000");
Widgets::Label* y_widget = new Widgets::Label("000");

Widgets::Label* options_widget = new Widgets::Label("000");

void setup() {
  Buzzer::init();
  Buttons::init(false); // Don't use extension
  Display::init();

  screen.addWidget(ls_widget);
  screen.addWidget(rs_widget);
  
  if (Buttons::useExtension) {
    screen.addWidget(up_widget);
    screen.addWidget(down_widget);
    screen.addWidget(left_widget);
    screen.addWidget(right_widget);

    screen.addWidget(a_widget);
    screen.addWidget(b_widget);
    screen.addWidget(x_widget);
    screen.addWidget(y_widget);

    screen.addWidget(options_widget);
  }

  /*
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
  */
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
  
  /*
  if (Buttons::released[BUTTON_LS])
    screen.nextSelection();
  
  if (Buttons::released[BUTTON_RS])
    screen.pressSelection();
  */

  ls_widget->setText(std::string("LS:      ") + std::string(Buttons::down[BUTTON_LS] ? "1" : "0") + std::string(Buttons::pressed[BUTTON_LS] ? "1" : "0") + std::string(Buttons::released[BUTTON_LS] ? "1" : "0"));
  rs_widget->setText(std::string("RS:      ") + std::string(Buttons::down[BUTTON_RS] ? "1" : "0") + std::string(Buttons::pressed[BUTTON_RS] ? "1" : "0") + std::string(Buttons::released[BUTTON_RS] ? "1" : "0"));
  
  if (Buttons::useExtension) {
    up_widget->setText(std::string("UP:      ") + std::string(Buttons::down[BUTTON_UP] ? "1" : "0") + std::string(Buttons::pressed[BUTTON_UP] ? "1" : "0") + std::string(Buttons::released[BUTTON_UP] ? "1" : "0"));
    down_widget->setText(std::string("DOWN:    ") + std::string(Buttons::down[BUTTON_DOWN] ? "1" : "0") + std::string(Buttons::pressed[BUTTON_DOWN] ? "1" : "0") + std::string(Buttons::released[BUTTON_DOWN] ? "1" : "0"));
    left_widget->setText(std::string("LEFT:    ") + std::string(Buttons::down[BUTTON_LEFT] ? "1" : "0") + std::string(Buttons::pressed[BUTTON_LEFT] ? "1" : "0") + std::string(Buttons::released[BUTTON_LEFT] ? "1" : "0"));
    right_widget->setText(std::string("RIGHT:   ") + std::string(Buttons::down[BUTTON_RIGHT] ? "1" : "0") + std::string(Buttons::pressed[BUTTON_RIGHT] ? "1" : "0") + std::string(Buttons::released[BUTTON_RIGHT] ? "1" : "0"));

    a_widget->setText(std::string("A:       ") + std::string(Buttons::down[BUTTON_A] ? "1" : "0") + std::string(Buttons::pressed[BUTTON_A] ? "1" : "0") + std::string(Buttons::released[BUTTON_A] ? "1" : "0"));
    b_widget->setText(std::string("B:       ") + std::string(Buttons::down[BUTTON_B] ? "1" : "0") + std::string(Buttons::pressed[BUTTON_B] ? "1" : "0") + std::string(Buttons::released[BUTTON_B] ? "1" : "0"));
    x_widget->setText(std::string("X:       ") + std::string(Buttons::down[BUTTON_X] ? "1" : "0") + std::string(Buttons::pressed[BUTTON_X] ? "1" : "0") + std::string(Buttons::released[BUTTON_X] ? "1" : "0"));
    y_widget->setText(std::string("Y:       ") + std::string(Buttons::down[BUTTON_Y] ? "1" : "0") + std::string(Buttons::pressed[BUTTON_Y] ? "1" : "0") + std::string(Buttons::released[BUTTON_Y] ? "1" : "0"));

    options_widget->setText(std::string("OPTIONS: ") + std::string(Buttons::down[BUTTON_OPTIONS] ? "1" : "0") + std::string(Buttons::pressed[BUTTON_OPTIONS] ? "1" : "0") + std::string(Buttons::released[BUTTON_OPTIONS] ? "1" : "0"));
  }

  Display::tft.fillScreen(ST77XX_BLACK);
  screen.draw();
  Display::tft.display();

  loopEnd();
}