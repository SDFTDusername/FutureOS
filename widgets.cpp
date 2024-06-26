#include "widgets.h"

namespace Widgets {
  // Widget
  std::string Widget::getTag() {
    return tag;
  }

  Widget* Widget::setTag(std::string tag) {
    this->tag = tag;
    return this;
  }

  Widget::Widget() {
    updateSize();
  }

  // TextWidget

  std::string TextWidget::getText() {
    return text;
  }

  TextWidget* TextWidget::setText(const std::string& text) {
    this->text = text;
    updateSize();
    return this;
  }

  void TextWidget::updateSize() {
    size = Vector2(text.length() * 6, 8);
  }

  // Spacing

  void Spacing::updateSize() {
    size = Vector2(Display::tft.width(), 4);
  }

  // Label

  void Label::draw(const Vector2& offset, bool selected) {
    Display::drawText(text.c_str(), offset.x, offset.y);
  }

  Label::Label(const std::string& text, HorizontalAlignment horizontalAlignment) {
    this->horizontalAlignment = horizontalAlignment;
    setText(text);
  }

  // Button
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
    if (functionPointer != nullptr)
      functionPointer();
  }

  void Button::updateSize() {
    size = Vector2(text.length() * 6 + 3, 8 + 3);
  }

  Button::Button(const std::string& text, void (*functionPointer)(void), HorizontalAlignment horizontalAlignment) : TextWidget() {
    this->horizontalAlignment = horizontalAlignment;
    this->functionPointer = functionPointer;
    setText(text);
  }

  /*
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
  */
}