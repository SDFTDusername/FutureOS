#include <Arduino.h>
#include <string>
#include "buzzer.h"
#include "buttons.h"
#include "gui.h"
#include "color.h"
#include "lights.h"
#include "function_objects.h"

Screens screens = Screens();

double deltaTime = 0;
unsigned long startTime;

int flashlightEnabled = 0;

std::string getFlashlightText() {
  if (flashlightEnabled == 0)
    return "Light: Off";
  else if (flashlightEnabled == 1)
    return "Light: Red";
  else if (flashlightEnabled == 2)
    return "Light: Green";
  else if (flashlightEnabled == 3)
    return "Light: Blue";
  else if (flashlightEnabled == 4)
    return "Light: Yellow";
  else if (flashlightEnabled == 5)
    return "Light: Cyan";
  else if (flashlightEnabled == 6)
    return "Light: Pink";
  else if (flashlightEnabled == 7)
    return "Light: White";
  
  return "Light: ";
}

Screen* flashlightScreen() {
  Screen* screen = new Screen;

  screen->addWidget(new Widgets::Label("Flashlight", Widgets::HorizontalAlignment::CENTER));
  
  screen->addWidget(new Widgets::Spacing());

  screen->addWidget(new Widgets::Button("Back", [screen] { screen->close(); }, Widgets::HorizontalAlignment::CENTER));

  screen->addWidget((new Widgets::Button(getFlashlightText(), [screen] {
    ++flashlightEnabled;
    if (flashlightEnabled > 7) flashlightEnabled = 0;

    Widgets::Button* flashlightButton = screen->getWidgetByTag<Widgets::Button>("flashlight");
    flashlightButton->setText(getFlashlightText());

    if (flashlightEnabled == 0)
      Lights::clear(true);
    else if (flashlightEnabled == 1)
      Lights::setAllPixelColors(Color(255, 0, 0), true);
    else if (flashlightEnabled == 2)
      Lights::setAllPixelColors(Color(0, 255, 0), true);
    else if (flashlightEnabled == 3)
      Lights::setAllPixelColors(Color(0, 0, 255), true);
    else if (flashlightEnabled == 4)
      Lights::setAllPixelColors(Color(255, 255, 0), true);
    else if (flashlightEnabled == 5)
      Lights::setAllPixelColors(Color(0, 255, 255), true);
    else if (flashlightEnabled == 6)
      Lights::setAllPixelColors(Color(255, 0, 255), true);
    else if (flashlightEnabled == 7)
      Lights::setAllPixelColors(Color(255, 255, 255), true);
  }, Widgets::HorizontalAlignment::CENTER))->setTag("flashlight"));
  
  screen->setSelection(2);
  return screen;
}

Screen* appsScreen() {
  Screen* screen = new Screen;

  screen->addWidget(new Widgets::Label("Apps", Widgets::HorizontalAlignment::CENTER));
  
  screen->addWidget(new Widgets::Spacing());

  screen->addWidget(new Widgets::Button("Back", [screen] { screen->close(); }, Widgets::HorizontalAlignment::CENTER));

  screen->addWidget(new Widgets::Spacing());

  screen->addWidget(new Widgets::Button("Flashlight", [] { screens.addScreen(flashlightScreen()); }, Widgets::HorizontalAlignment::CENTER));
  
  screen->setSelection(2);
  return screen;
}

Screen* settingsScreen() {
  Screen* screen = new Screen;

  screen->addWidget(new Widgets::Label("Settings", Widgets::HorizontalAlignment::CENTER));
  
  screen->addWidget(new Widgets::Spacing());

  screen->addWidget(new Widgets::Button("Back", [screen] { screen->close(); }, Widgets::HorizontalAlignment::CENTER));

  screen->addWidget(new Widgets::Spacing());

  screen->addWidget((new Widgets::CheckBox("Enable Buzzer", Widgets::HorizontalAlignment::CENTER))->setChecked(true));

  screen->addWidget(new Widgets::Spacing());
  
  screen->addWidget(new Widgets::Label("Display Rotation", Widgets::HorizontalAlignment::CENTER));
  screen->addWidget((new Widgets::RadioButton("Landscape", 0, Widgets::HorizontalAlignment::CENTER))->setChecked(true));
  screen->addWidget(new Widgets::RadioButton("Portrait", 0, Widgets::HorizontalAlignment::CENTER));
  
  screen->setSelection(2);
  return screen;
}

Screen* exitScreen() {
  Screen* screen = new Screen;
  screen->addWidget((new Widgets::Label("You may now turn off\nyour FutureBoard.", Widgets::HorizontalAlignment::CENTER))->setTextAlignment(Widgets::TextAlignment::CENTER));
  return screen;
}

Screen* mainScreen() {
  Screen* screen = new Screen;

  screen->addWidget(new Widgets::Label("FutureOS 0.0.1", Widgets::HorizontalAlignment::CENTER));

  screen->addWidget(new Widgets::Spacing());

  screen->addWidget(new Widgets::Button("Apps", [] { screens.addScreen(appsScreen()); }, Widgets::HorizontalAlignment::CENTER));
  screen->addWidget(new Widgets::Button("Settings", [] { screens.addScreen(settingsScreen()); }, Widgets::HorizontalAlignment::CENTER));
  screen->addWidget(new Widgets::Button("Exit", [screen] { screen->change(exitScreen()); }, Widgets::HorizontalAlignment::CENTER));
  
  screen->setSelection(2);
  return screen;
}

void setup() {
  Buzzer::init();
  Buttons::init();
  Display::init();
  Lights::init();

  screens.addScreen(mainScreen());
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

  if (screens.getSelected() && Buttons::pressed[BUTTON_RS])
    if (screens.pressSelection())
      Buzzer::play(2000, 100);

  screens.update(deltaTime);
  screens.draw();

  loopEnd();
}