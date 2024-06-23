#include "screen.h"

void Screen::addWidget(Widgets::Widget* widget) {
  widgets.push_back(widget);
}

void Screen::removeWidget(const uint8_t& index) {
  
}

Widgets::Widget* Screen::getWidget(const uint8_t& index) {
  return widgets[index];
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
  widgets[selection]->press();
}

void Screen::draw() {
  uint16_t y = 0;

  for (uint8_t i = 0; i < widgets.size(); ++i) {
    Widgets::Widget* widget = widgets[i];
    Vector2 offset = Vector2(0, y);

    switch (widget->horizontalAlignment) {
      case Widgets::Left:
        offset.x = 0;
        break;
      case Widgets::Center:
        offset.x = (Display::tft.width() / 2) - (widget->size.x / 2);
        break;
      case Widgets::Right:
        offset.x = Display::tft.width() - widget->size.x;
        break;
    }
    
    widget->draw(offset, i == selection);
    y += widget->size.y + 4;
  }
}

Screen::Screen() {
  widgets.setStorage(widgetsArray);
}

Screen::~Screen() {
  for (uint8_t i = 0; i < widgets.size(); ++i)
    delete widgets[i];
}