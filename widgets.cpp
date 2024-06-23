#include "widgets.h"

namespace Widgets {
  bool Spacing::selectable() {
    return false;
  }

  void Spacing::draw(const Vector2& offset, bool selected) {

  }

  Spacing::Spacing(const int& size) {
    this->size.x = Display::tft.width();
    this->size.y = size;
  }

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

  bool TextBox::selectable() {
    return true;
  }

  void TextBox::draw(const Vector2& offset, bool selected) {

  }

  TextBox::TextBox(char* text, HorizontalAlignment horizontalAlignment) {
    this->horizontalAlignment = horizontalAlignment;
    this->size = Vector2(Display::tft.width(), 8 + 3);
    this->text = text;
  }

  bool NumericBox::selectable() {
    return true;
  }

  void NumericBox::draw(const Vector2& offset, bool selected) {

  }

  NumericBox::NumericBox(float value, HorizontalAlignment horizontalAlignment) {
    this->horizontalAlignment = horizontalAlignment;
    this->size = Vector2(Display::tft.width(), 8 + 3);
    this->value = value;
  }
}