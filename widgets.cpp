#include "widgets.h"

namespace Widgets {
  bool Label::selectable() {
    return false;
  }

  void Label::draw(const Vector2& offset, bool selected) {
    Display::drawText(text, offset.x, offset.y);
  }

  Label::Label(char* text, HorizontalAlignment horizontalAlignment) {
    this->horizontalAlignment = horizontalAlignment;
    this->size = Vector2(strlen(text) * 6, 8);
    this->text = text;
  }

  bool Button::selectable() {
    return true;
  }
      
  void Button::draw(const Vector2& offset, bool selected) {
    if (selected) {
      Display::tft.fillRect(offset.x, offset.y, size.x, size.y, ST77XX_WHITE);
      Display::drawText(text, offset.x + 2, offset.y + 2, 1, ST77XX_BLACK);
    } else {
      Display::tft.drawRect(offset.x, offset.y, size.x, size.y, ST77XX_WHITE);
      Display::drawText(text, offset.x + 2, offset.y + 2, 1, ST77XX_WHITE);
    }
  }

  Button::Button(char* text, HorizontalAlignment horizontalAlignment) {
    this->horizontalAlignment = horizontalAlignment;
    this->size = Vector2(strlen(text) * 6 + 3, 8 + 3);
    this->text = text;
  }
}