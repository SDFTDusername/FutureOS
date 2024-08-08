#include <Arduino.h>
#include "buttons.h"
#include "gui.h"
#include <string>
#include "FS.h"
#include "SD.h"
#include "SPI.h"

#define BUZZER_PIN 14

double deltaTime = 0;

Screen screen = Screen();

std::string currentPath = "/";

int sck = 18;
int miso = 19;
int mosi = 23;
int cs = 12;

void listDir(fs::FS& fs, const std::string& dirname) {
  enableSD();

  File root = fs.open(dirname.c_str());
  if (!root) {
    screen.addWidget(new Widgets::Label("Failed to open directory"));
    return;
  }

  if (!root.isDirectory()) {
    screen.addWidget(new Widgets::Label("Not a directory"));
    return;
  }

  File file = root.openNextFile();
  while (file) {
    file = root.openNextFile();
    if (file.isDirectory()) {
      screen.addWidget(new Widgets::Button(std::string(file.name()) + "/"));
    } else {
      screen.addWidget(new Widgets::Button(std::string(file.name())));
    }
  }

  enableTFT();
}

void enableSD() {
  digitalWrite(TFT_CS, HIGH);
  digitalWrite(cs, LOW);
}

void enableTFT() {
  digitalWrite(cs, HIGH);
  digitalWrite(TFT_CS, LOW);
}

void setup() {
  pinMode(BUZZER_PIN, OUTPUT);

  pinMode(TFT_CS, INPUT);
  pinMode(cs, INPUT);

  enableTFT();

  Buttons::init();
  Display::init();

  enableSD();

  SPI.begin(sck, miso, mosi, cs);
  if (!SD.begin(cs)) {
    screen.addWidget(new Widgets::Label("Card mount failed"));
    return;
  }

  if (SD.cardType() == CARD_NONE) {
    screen.addWidget(new Widgets::Label("No SD card attached"));
    return;
  }

  listDir(SD, currentPath);

  /*
  screen.addWidget(new Widgets::Label("Awesome counter!", Widgets::CENTER));
  screen.addWidget(new Widgets::Spacing());

  screen.addWidget(new Widgets::Button("Increase", []() {
    ++count;
    screen.getWidgetByTag<Widgets::Label>("count")->setText(std::to_string(count));
  }));
  
  screen.addWidget(new Widgets::Button("Decrease", []() {
    --count;
    screen.getWidgetByTag<Widgets::Label>("count")->setText(std::to_string(count));
  }));

  screen.addWidget(new Widgets::Spacing());
  screen.addWidget((new Widgets::Label("0", Widgets::CENTER))->setTag("count"));
  screen.addWidget(new Widgets::Spacing());

  screen.selection = 2;
  */

  enableTFT();
}

bool aPressed = false;
bool bPressed = false;

bool aJustPressed = false;
bool bJustPressed = false;

unsigned long startTime;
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