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

uint8_t flashlightState = 0;
uint8_t displayRotation = 3;

void initDisplay() {
  Display::init(displayRotation);
}

std::string getFlashlightText() {
  switch (flashlightState) {
    case 0:
      return "Light: Off";
    case 1:
      return "Light: Red";
    case 2:
      return "Light: Green";
    case 3:
      return "Light: Blue";
    case 4:
      return "Light: Yellow";
    case 5:
      return "Light: Cyan";
    case 6:
      return "Light: Pink";
    case 7:
      return "Light: White";
    default:
      return "Light:";
  }
}

Screen* flashlightScreen() {
  Screen* screen = new Screen;

  screen->addWidget(new Widgets::Label("Flashlight", Widgets::HorizontalAlignment::CENTER));
  
  screen->addWidget(new Widgets::Spacing());

  screen->addWidget(new Widgets::Button("Back", [screen] { screen->close(); }, Widgets::HorizontalAlignment::CENTER));

  screen->addWidget((new Widgets::Button(getFlashlightText(), [screen] {
    ++flashlightState;
    if (flashlightState > 7) flashlightState = 0;

    Widgets::Button* flashlightButton = screen->getWidgetByTag<Widgets::Button>("flashlight");
    flashlightButton->setText(getFlashlightText());

    switch (flashlightState) {
      case 0:
        Lights::clear(true);
        break;
      case 1:
        Lights::setAllPixelColors(Color(255, 0, 0), true);
        break;
      case 2:
        Lights::setAllPixelColors(Color(0, 255, 0), true);
        break;
      case 3:
        Lights::setAllPixelColors(Color(0, 0, 255), true);
        break;
      case 4:
        Lights::setAllPixelColors(Color(255, 255, 0), true);
        break;
      case 5:
        Lights::setAllPixelColors(Color(0, 255, 255), true);
        break;
      case 6:
        Lights::setAllPixelColors(Color(255, 0, 255), true);
        break;
      case 7:
        Lights::setAllPixelColors(Color(255, 255, 255), true);
        break;
      default:
        Lights::clear(true);
        break;
    }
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

  screen->addWidget((new Widgets::CheckBox("Enable Buzzer", Widgets::HorizontalAlignment::CENTER))->setChecked(Buzzer::enabled)->setTag("enableBuzzer"));

  screen->addWidget(new Widgets::Spacing());
  
  screen->addWidget(new Widgets::Label("Display Rotation", Widgets::HorizontalAlignment::CENTER));
  screen->addWidget((new Widgets::RadioButton("Landscape", 0, Widgets::HorizontalAlignment::CENTER))->setChecked(displayRotation == 3));
  screen->addWidget((new Widgets::RadioButton("Portrait", 0, Widgets::HorizontalAlignment::CENTER))->setChecked(displayRotation == 2));
  screen->addWidget((new Widgets::RadioButton("Landscape (Flipped)", 0, Widgets::HorizontalAlignment::CENTER))->setChecked(displayRotation == 1));
  screen->addWidget((new Widgets::RadioButton("Portrait (Flipped)", 0, Widgets::HorizontalAlignment::CENTER))->setChecked(displayRotation == 0));

  screen->addWidget(new Widgets::Spacing());

  screen->addWidget(new Widgets::Button("Apply", [screen] {
    Buzzer::enabled = screen->getWidgetByTag<Widgets::CheckBox>("enableBuzzer")->getChecked();

    uint8_t oldDisplayRotation = displayRotation;

    switch (screen->getChosenRadioButtonIndex(0)) {
      case 0:
        displayRotation = 3;
        break;
      case 1:
        displayRotation = 2;
        break;
      case 2:
        displayRotation = 1;
        break;
      case 3:
        displayRotation = 0;
        break;
    }

    if (displayRotation != oldDisplayRotation)
      initDisplay();
  }, Widgets::HorizontalAlignment::CENTER));
  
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
  Buzzer::init(true);
  Buttons::init();
  initDisplay();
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