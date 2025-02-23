#include <Arduino.h>
#include <string>
#include "buzzer.h"
#include "buttons.h"
#include "gui.h"
#include "function_objects.h"

Screens screens = Screens();

double deltaTime = 0;
int count = 0;

unsigned long startTime;

void setup() {
  Buzzer::init();
  Buttons::init();
  Display::init();

  Screen* nextScreen = new Screen();
  nextScreen->addWidget(new Widgets::Label("this is my new screen do you like it its like really awesome kthxbai"));
  nextScreen->addWidget(new Widgets::Button("back", [nextScreen] {
    nextScreen->close(false);
  }));
  nextScreen->setSelection(1);

  Screen* screen = new Screen();

  screen->addWidget(new Widgets::Label("Lorem ipsum", Widgets::HorizontalAlignment::LEFT));
  screen->addWidget(new Widgets::Label("Lorem ipsum", Widgets::HorizontalAlignment::CENTER));
  screen->addWidget(new Widgets::Label("Lorem ipsum", Widgets::HorizontalAlignment::RIGHT));
  
  screen->addWidget(new Widgets::Spacing());

  screen->addWidget(new Widgets::Label("Lorem ipsum dolor sit amet, consectetur adipiscing elit.", Widgets::HorizontalAlignment::LEFT));
  screen->addWidget(new Widgets::Label("Lorem ipsum dolor sit amet, consectetur adipiscing elit.", Widgets::HorizontalAlignment::CENTER));
  screen->addWidget(new Widgets::Label("Lorem ipsum dolor sit amet, consectetur adipiscing elit.", Widgets::HorizontalAlignment::RIGHT));

  screen->addWidget(new Widgets::Spacing());

  screen->addWidget(new Widgets::Button("open new screen", [nextScreen] {
    screens.addScreen(nextScreen);
  }, Widgets::HorizontalAlignment::CENTER));

  screen->addWidget(new Widgets::Spacing());

  for (int i = 0; i < 20; ++i)
    screen->addWidget(new Widgets::RadioButton(std::string("RadioButton") + std::to_string(i + 1), 0));

  screen->setSelection(8);
  screens.addScreen(screen);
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
  
  if (screens.getSelected() && Buttons::pressed[BUTTON_LS])
    if (screens.nextSelection())
      Buzzer::play(1000, 100);

  if (screens.getSelected() && Buttons::pressed[BUTTON_RS]) {
    screens.pressSelection();
    Buzzer::play(2000, 100);
  }

  screens.update(deltaTime);
  screens.draw();

  loopEnd();
}