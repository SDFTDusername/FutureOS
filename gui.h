#pragma once
#include <string>
#include <cmath>
#include <algorithm>
#include <Array.h>
#include "display.h"
#include "vector2.h"
#include "bitmaps.h"
#include "utils.h"

#define GUI_SCROLL_WAIT_DURATION 2000

namespace Widgets {
  class Widget;
}

class Screen {
  public:
    void addWidget(Widgets::Widget* widget);

    bool removeWidget(Widgets::Widget* widget);
    bool removeWidgetIndex(const uint8_t& index);

    int16_t getWidgetIndex(Widgets::Widget* widget);

    template <typename T> inline T* getWidget(const uint8_t index) { return (T*)getWidget(index); }
    Widgets::Widget* getWidget(const uint8_t& index);

    int16_t getWidgetIndexByTag(std::string tag);

    template <typename T> inline T* getWidgetByTag(std::string tag) { return (T*)getWidgetByTag(tag); }
    Widgets::Widget* getWidgetByTag(std::string tag);

    uint8_t getWidgetCount();
    void clearWidgets();

    uint8_t getSelection();
    void setSelection(uint8_t selection);

    bool getSelected();
    void setSelected(bool selected);

    bool nextSelection();
    bool previousSelection();

    void pressSelection();

    double getTargetScroll();
    void setTargetScroll(double targetScroll);

    int getScroll();

    void update(double deltaTime);
    void draw();

    Screen();
    ~Screen();
  
  private:
    Array<Widgets::Widget*, 32> widgets;

    uint8_t selection = 0;
    bool selected = false;

    double scroll = 0;
    double oldScroll = 0;
    double targetScroll = 0;

    void selectionChanged();

    void updateTargetScroll();
    void updateScroll(double deltaTime);
};

namespace Widgets {
  enum HorizontalAlignment {
    LEFT,
    CENTER,
    RIGHT
  };

  enum WidgetType {
    NONE,
    SPACING,
    LABEL,
    BUTTON,
    CHECK_BOX,
    RADIO_BUTTON
  };

  class Widget {
    public:
      Vector2 size = Vector2();

      HorizontalAlignment horizontalAlignment = LEFT;

      std::string getTag();
      Widget* setTag(std::string tag);

      virtual WidgetType getType() { return NONE; }
      virtual bool selectable() { return false; }

      Vector2 getOffset();
      bool getScrolling();
      
      virtual void update();
      virtual void draw(const Vector2& offset, bool selected = false) {}

      virtual void press(::Screen* screen = nullptr) {}

      Widget();
    
    protected:
      std::string tag = "";

      Vector2 offset = Vector2();
      bool scrolling = false;

      virtual void updateSize() {}
      void updateScrolling();
  };

  class TextWidget : public Widget {
    public:
      std::string getText();
      TextWidget* setText(const std::string& text);

    protected:
      std::string text = "";
      void updateSize();
  };

  class Spacing : public Widget {
    public:
      WidgetType getType() { return SPACING; }

    protected:
      void updateSize();
  };

  class Label : public TextWidget {
    public:
      WidgetType getType() { return LABEL; }

      void draw(const Vector2& offset, bool selected = false);
      Label(const std::string& text, HorizontalAlignment horizontalAlignment = LEFT);
  };

  class Button : public TextWidget {
    public:
      void (*functionPointer)(void) = nullptr;

      WidgetType getType() { return BUTTON; }
      bool selectable() { return true; }
      
      void draw(const Vector2& offset, bool selected = false);
      void press(::Screen* screen = nullptr);

      Button(const std::string& text, void (*functionPointer)(void) = nullptr, HorizontalAlignment horizontalAlignment = LEFT);
    
    protected:
      void updateSize();
  };

  class CheckBox : public TextWidget {
    public:
      bool getChecked();
      CheckBox* setChecked(bool checked);

      WidgetType getType() { return CHECK_BOX; }
      bool selectable() { return true; }

      void draw(const Vector2& offset, bool selected = false);
      void press(::Screen* screen = nullptr);

      CheckBox(const std::string& text, HorizontalAlignment horizontalAlignment = LEFT);
    
    protected:
      void updateSize();

    private:
      bool checked = false;
  };

  class RadioButton : public TextWidget {
    public:
      bool getChecked();
      RadioButton* setChecked(bool checked);

      uint8_t getGroup();
      RadioButton* setGroup(uint8_t group);

      WidgetType getType() { return RADIO_BUTTON; }
      bool selectable() { return true; }

      void draw(const Vector2& offset, bool selected = false);
      void press(::Screen* screen = nullptr);

      RadioButton(const std::string& text, uint8_t group, HorizontalAlignment horizontalAlignment = LEFT);
    
    protected:
      void updateSize();

    private:
      bool checked = false;
      uint8_t group = 0;
  };

  /*
  class TextBox : public Widget {
    public:
      std::string text;

      bool selectable();

      void draw(const Vector2& offset, bool selected = false);
      void press();

      TextBox(const std::string& = "", HorizontalAlignment horizontalAlignment = Left);
  };

  class NumericBox : public Widget {
    public:
      float value;
      bool isInteger = false;

      bool selectable();

      void draw(const Vector2& offset, bool selected = false);
      void press();

      NumericBox(float value = 0, HorizontalAlignment horizontalAlignment = Left);
  };
  */
}