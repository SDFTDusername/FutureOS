#include <Arduino.h>
#include <SPI.h>
#include <SD.h>
#include "buzzer.h"
/*
#include <string>
#include "buttons.h"
#include "gui.h"
#include "function_objects.h"
*/

/*
Screens screens = Screens();

double deltaTime = 0;
int count = 0;

unsigned long startTime;

Screen* appsScreen() {
  Screen* screen = new Screen;

  screen->addWidget(new Widgets::Label("Apps", Widgets::HorizontalAlignment::CENTER));
  
  screen->addWidget(new Widgets::Spacing());

  screen->addWidget(new Widgets::Button("Back", [screen] { screen->close(); }, Widgets::HorizontalAlignment::CENTER));

  screen->addWidget(new Widgets::Spacing());

  screen->addWidget(new Widgets::Button("Timer", Widgets::HorizontalAlignment::CENTER));
  screen->addWidget(new Widgets::Button("Notepad", Widgets::HorizontalAlignment::CENTER));
  screen->addWidget(new Widgets::Button("CMD", Widgets::HorizontalAlignment::CENTER));
  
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
*/

uint8_t testArray[10] = { 12, 85, 4, 102, 221, 93, 27, 57, 92, 111 };

bool pinNoNo(uint8_t pin) {
  if (pin == 14) true;

  if (pin == 39) true;
  if (pin == 35) true;
  if (pin == 27) true;

  if (pin == 13) true;
  if (pin == 34) true;
  if (pin == 36) true;
  
  if (pin == 15) true;
  if (pin == 21) true;

  return false;
}

bool tryThis(uint8_t sck, uint8_t miso, uint8_t mosi, uint8_t cs) {
  if (pinNoNo(sck)) return false;
  if (pinNoNo(miso)) return false;
  if (pinNoNo(mosi)) return false;
  if (pinNoNo(cs)) return false;

  if (sck == miso || sck == mosi || sck == cs) return false;
  if (miso == sck || miso == mosi || miso == cs) return false;
  if (mosi == sck || mosi == miso || mosi == cs) return false;
  if (cs == sck || cs == miso || cs == mosi) return false;

/*
  Serial.print("sck: ");
  Serial.print(sck);
  Serial.print(", miso: ");
  Serial.print(miso);
  Serial.print(", mosi: ");
  Serial.print(mosi);
  Serial.print(", cs: ");
  Serial.println(cs);
  */

  SPIClass spi = SPIClass(VSPI);

  spi.begin(sck, miso, mosi, cs); // CS is handled by SD library
  uint8_t attempts = 0;

  // Initialize SD card with custom SPI and CS pin
  if (!SD.begin(cs, spi)) {
    //Serial.println("Initialization failed!");
    return false;
  }
  //Serial.println("Initialization done.");

  // Rest of your SD card code...
  File myFile = SD.open("test.txt", FILE_WRITE);
  if (myFile) {
    //Serial.print("Writing to test.txt...");
    myFile.write(testArray, 10);
    myFile.close();
    //Serial.println("done.");
    ++attempts;
  } else {
    //Serial.println("error writing test.txt");
  }

  myFile = SD.open("test.txt");
  if (myFile) {
    //Serial.println("test.txt:");
    int i = 0;
    bool success = true;
    while (myFile.available()) {
      uint8_t byte = myFile.read();
      if (i >= 10 || testArray[i] != byte) {
        success = false;
        break;
      }
      //Serial.print((int)byte);
      //Serial.print(" ");
      ++i;
    }
    myFile.close();
    if (success)
      ++attempts;
  } else {
    //Serial.println("error reading test.txt");
  }

  if (attempts == 2) {
    File newFile = SD.open("pins.txt", FILE_WRITE);

    newFile.print("sck: ");
    newFile.println((int)sck);

    newFile.print("miso: ");
    newFile.println((int)miso);

    newFile.print("mosi: ");
    newFile.println((int)mosi);

    newFile.print("cs: ");
    newFile.println((int)cs);

    newFile.close();
    return true;
  }

  return false;
}

void setup() {
  // Open serial communications and wait for port to open:
  //Serial.begin(9600);
  //while (!Serial) {
  //  ; // wait for serial port to connect. Needed for native USB port only
  //}

  tone(BUZZER_PIN, 500, 100);
  tone(BUZZER_PIN, 750, 100);
  tone(BUZZER_PIN, 500, 100);
  delay(1000);

  bool worked = false;
  for (int sck = 0; sck <= 39; ++sck) {
    for (int miso = 0; miso <= 39; ++miso) {
      for (int mosi = 0; mosi <= 39; ++mosi) {
        for (int cs = 0; cs <= 39; ++cs) {
          if (tryThis(sck, miso, mosi, cs)) {
            //Serial.println("Found it!");
            worked = true;
            break;
          }
        }
        if (worked) break;
      }
      if (worked) break;
    }
    if (worked) break;
  }

  while (1) {
    tone(BUZZER_PIN, 1000, 100);
    tone(BUZZER_PIN, 1500, 100);
    tone(BUZZER_PIN, 2000, 100);
    tone(BUZZER_PIN, 2500, 100);
    tone(BUZZER_PIN, 2000, 100);
    tone(BUZZER_PIN, 1500, 100);
  }

  /*
  Buzzer::init();
  Buttons::init();
  Display::init();

  screens.addScreen(mainScreen());
  */
}

/*
void loopStart() {
  startTime = millis();

  Buzzer::update();
  Buttons::update();
}

void loopEnd() {
  deltaTime = ((double)(millis() - startTime)) / 1000;
}
*/

void loop() {
  /*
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
  */
}