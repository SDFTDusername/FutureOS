#include "widgets.h"

namespace Widgets {
  bool Label::selectable() {
    return false;
  }

  void Label::draw(bool selected) {
    Display::drawText(text, position.x, position.y);
  }

  Label::Label(const Vector2& position, char* text) {
    this->position = position;
    this->size = Vector2(strlen(text) * 6, 8);
    this->text = text;
  }

  bool Button::selectable() {
    return true;
  }
      
  void Button::draw(bool selected) {
    if (selected) {
      Display::tft.fillRect(position.x, position.y, size.x, size.y, ST77XX_WHITE);
      Display::drawText(text, position.x + 2, position.y + 2, 1, ST77XX_BLACK);
    } else {
      Display::tft.drawRect(position.x, position.y, size.x, size.y, ST77XX_WHITE);
      Display::drawText(text, position.x + 2, position.y + 2, 1, ST77XX_WHITE);
    }
  }

  Button::Button(const Vector2& position, char* text) {
    this->position = position;
    this->size = Vector2(strlen(text) * 6 + 3, 8 + 3);
    this->text = text;
  }
}