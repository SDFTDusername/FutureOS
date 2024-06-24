#include "widgets.h"

namespace Widgets {
  // Widget
  std::string Widget::getTag() {
    return this->tag;
  }

  Widget* Widget::setTag(std::string tag) {
    this->tag = tag;
    return this;
  }

  // Spacing
  bool Spacing::selectable() {
    return false;
  }

  void Spacing::draw(const Vector2& offset, bool selected) {

  }

  void Spacing::press() {

  }

  Spacing::Spacing() {
    this->size = Vector2(Display::tft.width(), 4);
  }

  // Label
  bool Label::selectable() {
    return false;
  }

  void Label::draw(const Vector2& offset, bool selected) {
    Display::drawText(text.c_str(), offset.x, offset.y);
  }

  void Label::press() {

  }

  Label::Label(const std::string& text, HorizontalAlignment horizontalAlignment) {
    this->horizontalAlignment = horizontalAlignment;
    this->size = Vector2(text.length() * 6, 8);
    this->text = text;
  }

  // Button
  bool Button::selectable() {
    return true;
  }
      
  void Button::draw(const Vector2& offset, bool selected) {
    if (selected) {
      Display::tft.fillRect(offset.x, offset.y, size.x, size.y, ST77XX_WHITE);
      Display::drawText(text.c_str(), offset.x + 2, offset.y + 2, 1, ST77XX_BLACK);
    } else {
      Display::tft.drawRect(offset.x, offset.y, size.x, size.y, ST77XX_WHITE);
      Display::drawText(text.c_str(), offset.x + 2, offset.y + 2, 1, ST77XX_WHITE);
    }
  }

  void Button::press() {
    functionPointer();
  }

  Button::Button(const std::string& text, void (*functionPointer)(void), HorizontalAlignment horizontalAlignment) {
    this->horizontalAlignment = horizontalAlignment;
    this->size = Vector2(text.length() * 6 + 3, 8 + 3);
    this->text = text;
    this->functionPointer = functionPointer;
  }

  // Textbox
  bool TextBox::selectable() {
    return true;
  }

  void TextBox::draw(const Vector2& offset, bool selected) {

  }

  void TextBox::press() {

  }

  TextBox::TextBox(const std::string&, HorizontalAlignment horizontalAlignment) {
    this->horizontalAlignment = horizontalAlignment;
    this->size = Vector2(Display::tft.width(), 8 + 3);
    this->text = text;
  }

  // NumericBox
  bool NumericBox::selectable() {
    return true;
  }

  void NumericBox::draw(const Vector2& offset, bool selected) {

  }

  void NumericBox::press() {

  }

  NumericBox::NumericBox(float value, HorizontalAlignment horizontalAlignment) {
    this->horizontalAlignment = horizontalAlignment;
    this->size = Vector2(Display::tft.width(), 8 + 3);
    this->value = value;
  }
}