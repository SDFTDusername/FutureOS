#include "screen.h"

void Screen::addWidget(Widgets::Widget* widget) {
  widgets.push_back(widget);
  
  int y = widget->position.y + widget->size.y;
  if (y > highestY)
    highestY = y;
}

void Screen::removeWidget(const uint8_t& index) {
  
}

void Screen::nextSelection() {
  uint8_t currentSelection = selection;

  do {
    selection = (selection + 1) % widgets.size();

    if (selection == currentSelection)
      break;
  } while (!widgets[selection]->selectable());
}

void Screen::pressSelection() {

}

void Screen::draw() {
  for (uint8_t i = 0; i < widgets.size(); ++i)
    widgets[i]->draw(i == selection);
}

Screen::Screen() {
  widgets.setStorage(widgetsArray);
}

Screen::~Screen() {
  for (uint8_t i = 0; i < widgets.size(); ++i)
    delete widgets[i];
}