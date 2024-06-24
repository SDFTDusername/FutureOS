#include "screen.h"

void Screen::addWidget(Widgets::Widget* widget) {
  widgets.push_back(widget);
}

bool Screen::removeWidget(Widgets::Widget* widget) {
  int16_t index = getWidgetIndex(widget);

  if (index == -1)
    return false;
  
  return removeWidgetIndex(index);
}

bool Screen::removeWidgetIndex(const uint8_t& index) {
  if (index < 0 || index >= widgets.size())
    return false;
  
  widgets.remove(index);
  return true;
}

int16_t Screen::getWidgetIndex(Widgets::Widget* widget) {
  for (uint8_t i = 0; i < widgets.size(); ++i)
    if (widgets[i] == widget)
      return i;

  return -1;
}

Widgets::Widget* Screen::getWidget(const uint8_t& index) {
  if (index < 0 || index >= widgets.size())
    return nullptr;
  
  return widgets[index];
}

int16_t Screen::getWidgetIndexByTag(std::string tag) {
  for (uint8_t i = 0; i < widgets.size(); ++i)
    if (widgets[i]->getTag() == tag)
      return i;

  return -1;
}

Widgets::Widget* Screen::getWidgetByTag(std::string tag) {
  for (uint8_t i = 0; i < widgets.size(); ++i)
    if (widgets[i]->getTag() == tag)
      return widgets[i];

  return nullptr;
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
  
}

Screen::~Screen() {
  for (uint8_t i = 0; i < widgets.size(); ++i)
    delete widgets[i];
}