#include "gui.h"

// Screens

void Screens::addScreen(Screen* screen) {
  screen->screens = this;
  screens.push_back(screen);
}

bool Screens::changeScreen(Screen* screen, bool deletePointer) {
  bool success = removeScreenIndex(screens.size() - 1, deletePointer);
  addScreen(screen);

  return success;
}

bool Screens::removeScreen(Screen* screen, bool deletePointer) {
  size_t index = getScreenIndex(screen);

  if (index == -1)
    return false;
  
  return removeScreenIndex(index, deletePointer);
}

bool Screens::removeScreenIndex(size_t index, bool deletePointer) {
  if (index < 0 || index >= screens.size())
    return false;
  
  if (deletePointer)
    delete screens[index];
  screens.remove(index);

  return true;
}

size_t Screens::getScreenIndex(Screen* screen) {
  for (size_t i = 0; i < screens.size(); ++i)
    if (screens[i] == screen)
      return i;

  return -1;
}

Screen* Screens::getScreen(size_t index) {
  if (index < 0 || index >= screens.size())
    return nullptr;
  
  return screens[index];
}

size_t Screens::getScreenCount() {
  return screens.size();
}

void Screens::clearScreens(bool deletePointers) {
  if (deletePointers)
    for (size_t i = 0; i < screens.size(); ++i)
      delete screens[i];
  
  screens.clear();
}

void Screens::update(double deltaTime) {
  if (screens.size() > 0)
    screens[screens.size() - 1]->update(deltaTime);
}

Screen* Screens::getCurrentScreen() {
  if (screens.size() > 0)
    return screens[screens.size() - 1];
  
  return nullptr;
}

size_t Screens::getSelection() {
  if (screens.size() > 0)
    return screens[screens.size() - 1]->getSelection();
  
  return -1;
}

void Screens::setSelection(size_t selection) {
  if (screens.size() > 0)
    screens[screens.size() - 1]->setSelection(selection);
}

bool Screens::getSelected() {
  if (screens.size() > 0)
    return screens[screens.size() - 1]->getSelected();
  
  return false;
}

void Screens::setSelected(bool selected) {
  if (screens.size() > 0)
    screens[screens.size() - 1]->setSelected(selected);
}

bool Screens::nextSelection() {
  if (screens.size() > 0)
    return screens[screens.size() - 1]->nextSelection();
  
  return false;
}

bool Screens::previousSelection() {
  if (screens.size() > 0)
    return screens[screens.size() - 1]->previousSelection();
  
  return false;
}

void Screens::pressSelection() {
  if (screens.size() > 0)
    return screens[screens.size() - 1]->pressSelection();
}

void Screens::draw() {
  if (screens.size() > 0)
    screens[screens.size() - 1]->draw();
}

Screens::Screens(bool deletePointersOnDeconstruction) {
  this->deletePointersOnDeconstruction = deletePointersOnDeconstruction;
}

Screens::~Screens() {
  if (deletePointersOnDeconstruction)
    for (size_t i = 0; i < screens.size(); ++i)
      delete screens[i];
}

// Screen

void Screen::close(bool deletePointer) {
  if (screens != nullptr)
    screens->removeScreen(this, deletePointer);
}

bool Screen::change(Screen* screen, bool deletePointer) {
  if (screens != nullptr)
    return screens->changeScreen(screen, deletePointer);

  return false;
}

void Screen::addWidget(Widgets::Widget* widget) {
  widget->screen = this;
  widgets.push_back(widget);
  updateTargetScroll();
}

bool Screen::removeWidget(Widgets::Widget* widget, bool deletePointer) {
  size_t index = getWidgetIndex(widget);

  if (index == -1)
    return false;
  
  updateTargetScroll();
  return removeWidgetIndex(index, deletePointer);
}

bool Screen::removeWidgetIndex(size_t index, bool deletePointer) {
  if (index < 0 || index >= widgets.size())
    return false;
  
  if (deletePointer)
    delete widgets[index];
  widgets.remove(index);
  
  updateTargetScroll();

  return true;
}

size_t Screen::getWidgetIndex(Widgets::Widget* widget) {
  for (size_t i = 0; i < widgets.size(); ++i)
    if (widgets[i] == widget)
      return i;

  return -1;
}

Widgets::Widget* Screen::getWidget(size_t index) {
  if (index < 0 || index >= widgets.size())
    return nullptr;
  
  return widgets[index];
}

size_t Screen::getWidgetIndexByTag(std::string tag) {
  for (size_t i = 0; i < widgets.size(); ++i)
    if (widgets[i]->getTag() == tag)
      return i;

  return -1;
}

Widgets::Widget* Screen::getWidgetByTag(std::string tag) {
  for (size_t i = 0; i < widgets.size(); ++i)
    if (widgets[i]->getTag() == tag)
      return widgets[i];

  return nullptr;
}

size_t Screen::getWidgetCount() {
  return widgets.size();
}

void Screen::clearWidgets(bool deletePointers) {
  if (deletePointers)
    for (size_t i = 0; i < widgets.size(); ++i)
      delete widgets[i];
  
  widgets.clear();
  updateTargetScroll();
}

size_t Screen::getSelection() {
  return selection;
}

void Screen::setSelection(size_t selection) {
  this->selection = selection;
  selected = true;
  selectionChanged();
}

bool Screen::getSelected() {
  return selected;
}

void Screen::setSelected(bool selected) {
  this->selected = selected;
  if (!selected)
    selection = 0;
}

bool Screen::nextSelection() {
  size_t currentSelection = selection;

  do {
    selection = (selection + 1) % widgets.size();

    if (selection == currentSelection)
      return false;
  } while (!widgets[selection]->selectable());

  selected = true;
  selectionChanged();

  return true;
}

bool Screen::previousSelection() {
  size_t currentSelection = selection;

  do {
    selection = mod(selection - 1, widgets.size());

    if (selection == currentSelection)
      return false;
  } while (!widgets[selection]->selectable());

  selected = true;
  selectionChanged();
  
  return true;
}

void Screen::pressSelection() {
  if (selected)
    widgets[selection]->press(this);
}

double Screen::getTargetScroll() {
  return targetScroll;
}

void Screen::setTargetScroll(double targetScroll) {
  this->targetScroll = targetScroll;
}

int Screen::getScroll() {
  return (int)(scroll + 0.5 - (scroll < 0));
}

void Screen::update(double deltaTime) {
  for (size_t i = 0; i < widgets.size(); ++i)
    widgets[i]->update();

  updateScroll(deltaTime);
}

void Screen::draw() {
  Display::tft.fillScreen(ST77XX_BLACK);
  uint16_t y = 0;

  for (size_t i = 0; i < widgets.size(); ++i) {
    Widgets::Widget* widget = widgets[i];
    Vector2 offset = Vector2(0, y - getScroll());

    if (!widget->getScrolling()) {
      switch (widget->horizontalAlignment) {
        case Widgets::LEFT:
          offset.x = 0;
          break;
        case Widgets::CENTER:
          offset.x = (Display::tft.width() / 2) - (widget->size.x / 2);
          break;
        case Widgets::RIGHT:
          offset.x = Display::tft.width() - widget->size.x;
          break;
      }
    }
    
    widget->draw(offset + widget->getOffset(), selected && i == selection);
    y += widget->size.y + 2;
  }
  
  Display::tft.display();
}

void Screen::selectionChanged() {
  updateTargetScroll();
}

void Screen::updateTargetScroll() {
  if (!selected)
    return;
  
  oldScroll = scroll;
  
  int16_t startY;
  int16_t endY;

  size_t widgetsSize = widgets.size();
  size_t endYIndex = std::min((size_t)selection + 1, widgetsSize);

  int16_t y = 0;
  for (size_t i = 0; i < widgetsSize; ++i) {
    if (i == selection)
      startY = std::max(0, y - 20);
    
    if (i == endYIndex)
      endY = y - 2 + 20;

    y += widgets[i]->size.y + 2;
  }

  endY = std::min<int16_t>(endY, y - 2) - Display::tft.height();

  if (targetScroll > startY) targetScroll = startY;
  else if (targetScroll < endY) targetScroll = endY;
}

void Screen::updateScroll(double deltaTime) {
  double speed = std::abs(targetScroll - oldScroll) * 2;

  if (scroll > targetScroll) {
    scroll -= deltaTime * speed;
    if (scroll < targetScroll)
      scroll = targetScroll;
  } else if (scroll < targetScroll) {
    scroll += deltaTime * speed;
    if (scroll > targetScroll)
      scroll = targetScroll;
  }
}

Screen::Screen(bool deletePointersOnDeconstruction) {
  this->deletePointersOnDeconstruction = deletePointersOnDeconstruction;
  updateTargetScroll();
}

Screen::~Screen() {
  if (deletePointersOnDeconstruction)
    for (size_t i = 0; i < widgets.size(); ++i)
      delete widgets[i];
}

// Widgets

namespace Widgets {
  // Widget

  void Widget::remove(bool deletePointer) {
    if (screen != nullptr)
      screen->removeWidget(this, deletePointer);
  }

  std::string Widget::getTag() {
    return tag;
  }

  Widget* Widget::setTag(std::string tag) {
    this->tag = tag;
    return this;
  }
  
  Vector2 Widget::getOffset() {
    return offset;
  }

  bool Widget::getScrolling() {
    return scrolling;
  }

  void Widget::update() {
    updateScrolling();
  }

  void Widget::updateScrolling() {
    uint16_t displayWidth = Display::tft.width();

    if (size.x > displayWidth) {
      double firstScrollDuration = (double)(size.x * 20);
      double secondScrollDuration = (double)(size.x * 10);
      
      unsigned long firstDuration = GUI_SCROLL_WAIT_DURATION + firstScrollDuration;
      unsigned long totalDuration = firstDuration + (GUI_SCROLL_WAIT_DURATION + secondScrollDuration);
      
      double modMillis = (double)(millis() % totalDuration);
      
      if (modMillis < firstDuration)
          offset.x = -std::max<double>(0, modMillis - GUI_SCROLL_WAIT_DURATION) / firstScrollDuration * (size.x - displayWidth);
      else
          offset.x = displayWidth - size.x + std::max<double>(0, modMillis - GUI_SCROLL_WAIT_DURATION - firstDuration) / secondScrollDuration * (size.x - displayWidth);

      scrolling = true;
    } else {
      offset.x = 0;
      scrolling = false;
    }
  }

  Widget::Widget() {
    updateSize();
  }

  // Spacing

  uint16_t Spacing::getSpacing() {
    return spacing;
  }

  void Spacing::setSpacing(uint16_t spacing) {
    this->spacing = spacing;
    updateSize();
  }

  void Spacing::updateSize() {
    size = Vector2(Display::tft.width(), spacing);
  }

  Spacing::Spacing(uint16_t spacing) {
    this->spacing = spacing;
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

  void Button::press(::Screen* screen) {
    if (functionUsed)
      function();
  }

  void Button::updateSize() {
    size = Vector2(text.length() * 6 + 3, 8 + 3);
  }

  Button::Button(const std::string& text, FunctionObject<void()> function, HorizontalAlignment horizontalAlignment) : TextWidget() {
    this->function = function;
    functionUsed = true;
    this->horizontalAlignment = horizontalAlignment;
    setText(text);
  }

  Button::Button(const std::string& text, HorizontalAlignment horizontalAlignment) : TextWidget() {
    functionUsed = false;
    this->horizontalAlignment = horizontalAlignment;
    setText(text);
  }

  // CheckBox

  bool CheckBox::getChecked() {
    return checked;
  }

  CheckBox* CheckBox::setChecked(bool checked) {
    this->checked = checked;
    return this;
  }

  void CheckBox::draw(const Vector2& offset, bool selected) {
    Display::tft.drawRect(offset.x + 2, offset.y + 2, 8, 8, ST77XX_WHITE); // Box

    if (checked)
      Display::tft.fillRect(offset.x + 4, offset.y + 4, 4, 4, ST77XX_WHITE); // Check

    if (selected)
      Display::tft.drawRect(offset.x, offset.y, size.x, size.y, ST77XX_WHITE); // Selection outline
    
    Display::drawText(text.c_str(), offset.x + 14, offset.y + 3, 1, ST77XX_WHITE); // Text
  }

  void CheckBox::press(Screen* screen) {
    setChecked(!getChecked());
  }

  void CheckBox::updateSize() {
    size = Vector2(text.length() * 6 + 15, 8 + 4);
  }

  CheckBox::CheckBox(const std::string& text, HorizontalAlignment horizontalAlignment) {
    this->horizontalAlignment = horizontalAlignment;
    setChecked(false);
    setText(text);
  }

  // RadioButton

  bool RadioButton::getChecked() {
    return checked;
  }

  RadioButton* RadioButton::setChecked(bool checked) {
    this->checked = checked;
    return this;
  }

  uint8_t RadioButton::getGroup() {
    return group;
  }

  RadioButton* RadioButton::setGroup(uint8_t group) {
    this->group = group;
    return this;
  }

  void RadioButton::draw(const Vector2& offset, bool selected) {
    Display::tft.drawXBitmap(offset.x + 2, offset.y + 2, radio_button_bits, radio_button_width, radio_button_height, ST77XX_WHITE); // Circle

    if (checked)
      Display::tft.drawXBitmap(offset.x + 2, offset.y + 2, radio_button_check_bits, radio_button_check_width, radio_button_check_height, ST77XX_WHITE); // Check

    if (selected)
      Display::tft.drawRect(offset.x, offset.y, size.x, size.y, ST77XX_WHITE); // Selection outline
    
    Display::drawText(text.c_str(), offset.x + 14, offset.y + 3, 1, ST77XX_WHITE); // Text
  }

  void RadioButton::press(::Screen* screen) {
    if (screen == nullptr)
      return;

    for (uint8_t i = 0; i < screen->getWidgetCount(); ++i) {
      Widget* widget = screen->getWidget(i);
      if (widget->getType() == RADIO_BUTTON) {
        RadioButton* radioButton = (RadioButton*)widget;
        if (radioButton->group == group)
          radioButton->setChecked(widget == this);
      }
    }
  }

  void RadioButton::updateSize() {
    size = Vector2(text.length() * 6 + 15, 8 + 4);
  }

  RadioButton::RadioButton(const std::string& text, uint8_t group, HorizontalAlignment horizontalAlignment) {
    this->horizontalAlignment = horizontalAlignment;
    setChecked(false);
    setGroup(group);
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