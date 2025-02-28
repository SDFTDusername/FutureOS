#pragma once
#include <string>
#include <cmath>
#include <algorithm>
#include <Array.h>
#include <sstream>
#include "display.h"
#include "vector2.h"
#include "bitmaps.h"
#include "utils.h"
#include "function_objects.h"

#define GUI_SCROLL_WAIT_DURATION 2000

class Screen;

class Screens {
  public:
    bool deletePointersOnDeconstruction = true;

    void addScreen(Screen* screen);
    bool changeScreen(Screen* screen, bool deletePointer = true);

    bool removeScreen(Screen* screen, bool deletePointer = true);
    bool removeScreenIndex(size_t index, bool deletePointer = true);

    size_t getScreenIndex(Screen* screen);
    Screen* getScreen(size_t index);

    size_t getScreenCount();
    void clearScreens(bool deletePointers = true);

    Screen* getCurrentScreen();

    size_t getSelection();
    void setSelection(size_t selection);

    bool getSelected();
    void setSelected(bool selected);

    bool nextSelection();
    bool previousSelection();

    bool pressSelection();

    void update(double deltaTime);
    void draw();

    Screens(bool deletePointersOnDeconstruction = true);
    ~Screens();
  
  private:
    Array<Screen*, 32> screens;
};

namespace Widgets {
  class Widget;
}

class Screen {
  public:
    bool deletePointersOnDeconstruction = true;
    Screens* screens = nullptr;

    void close(bool deletePointer = true);
    bool change(Screen* screen, bool deletePointer = true);

    void addWidget(Widgets::Widget* widget);

    bool removeWidget(Widgets::Widget* widget, bool deletePointer = true);
    bool removeWidgetIndex(size_t index, bool deletePointer = true);

    size_t getWidgetIndex(Widgets::Widget* widget);

    template <typename T> inline T* getWidget(size_t index) { return dynamic_cast<T*>(getWidget(index)); }
    Widgets::Widget* getWidget(size_t index);

    size_t getWidgetIndexByTag(std::string tag);

    template <typename T> inline T* getWidgetByTag(std::string tag) { return dynamic_cast<T*>(getWidgetByTag(tag)); }
    Widgets::Widget* getWidgetByTag(std::string tag);

    size_t getWidgetCount();
    void clearWidgets(bool deletePointers = true);

    size_t getSelection();
    void setSelection(size_t selection);

    bool getSelected();
    void setSelected(bool selected);

    bool nextSelection();
    bool previousSelection();

    bool pressSelection();

    double getTargetScroll();
    void setTargetScroll(double targetScroll);

    int getScroll();

    void update(double deltaTime);
    void draw();

    Screen(bool deletePointersOnDeconstruction = true);
    ~Screen();
  
  private:
    Array<Widgets::Widget*, 32> widgets;

    size_t selection = 0;
    bool selected = false;

    double scroll = 0;
    double oldScroll = 0;
    double targetScroll = 0;

    void selectionChanged();

    void updateTargetScroll();
    void updateScroll(double deltaTime);
};

namespace Widgets {
  enum class HorizontalAlignment {
    LEFT,
    CENTER,
    RIGHT
  };

  enum class TextAlignment {
    LEFT,
    CENTER,
    RIGHT
  };

  enum class WidgetType {
    NONE,
    SPACING,
    LABEL,
    BUTTON,
    CHECK_BOX,
    RADIO_BUTTON
  };

  class Widget {
    public:
      Screen* screen = nullptr;

      Vector2 size = Vector2();

      HorizontalAlignment horizontalAlignment = HorizontalAlignment::LEFT;

      std::string getTag();
      Widget* setTag(std::string tag);

      void remove(bool deletePointer = true);

      virtual WidgetType getType() { return WidgetType::NONE; }
      virtual bool selectable() { return false; }

      Vector2 getOffset();
      bool getScrolling();
      
      virtual void update();
      virtual void draw(const Vector2& offset, bool selected = false) {}

      virtual bool press() { return false; }

      Widget();
      virtual ~Widget() = default;
    
    protected:
      std::string tag = "";

      Vector2 offset = Vector2();
      bool scrolling = false;

      virtual void updateSize() {}
      void updateScrolling();
  };

  class TextWidget : virtual public Widget {
    public:
      std::string getText();
      TextWidget* setText(const std::string& text);

      TextAlignment getTextAlignment();
      TextWidget* setTextAlignment(TextAlignment textAlignment);

    protected:
      std::string text = "";
      TextAlignment textAlignment = TextAlignment::LEFT;

      size_t lineCount;
      size_t largestLineLength;

      void updateSize();
      void drawText(std::string text, int16_t x, int16_t y, const Vector2& size, uint8_t fontSize = 1, uint16_t color = ST77XX_WHITE);
  };

  class InteractableWidget : virtual public Widget {
    public:
      bool hasPressedFunction();
      FunctionObject<void()> getPressedFunction();

      InteractableWidget* setPressedFunction(FunctionObject<void()> pressedFunction);
      InteractableWidget* removePressedFunction();
    
    protected:
      FunctionObject<void()> pressedFunction;
      bool pressedFunctionUsed;
  };

  class Spacing : public Widget {
    public:
      WidgetType getType() { return WidgetType::SPACING; }

      uint16_t getSpacing();
      void setSpacing(uint16_t spacing);

      Spacing(uint16_t spacing = 6);

    protected:
      uint16_t spacing;
      void updateSize();
  };

  class Label : public TextWidget {
    public:
      WidgetType getType() { return WidgetType::LABEL; }

      void draw(const Vector2& offset, bool selected = false);
      Label(const std::string& text, HorizontalAlignment horizontalAlignment = HorizontalAlignment::LEFT);
  };

  class Button : public TextWidget, public InteractableWidget {
    public:
      WidgetType getType() { return WidgetType::BUTTON; }
      bool selectable() { return true; }
      
      void draw(const Vector2& offset, bool selected = false);
      bool press();

      Button(const std::string& text, FunctionObject<void()> pressedFunction, HorizontalAlignment horizontalAlignment = HorizontalAlignment::LEFT);
      Button(const std::string& text, HorizontalAlignment horizontalAlignment = HorizontalAlignment::LEFT);
    
    protected:
      void updateSize();
  };

  class CheckBox : public TextWidget, public InteractableWidget {
    public:
      bool getChecked();
      CheckBox* setChecked(bool checked);

      WidgetType getType() { return WidgetType::CHECK_BOX; }
      bool selectable() { return true; }

      void draw(const Vector2& offset, bool selected = false);
      bool press();

      CheckBox(const std::string& text, FunctionObject<void()> pressedFunction, HorizontalAlignment horizontalAlignment = HorizontalAlignment::LEFT);
      CheckBox(const std::string& text, HorizontalAlignment horizontalAlignment = HorizontalAlignment::LEFT);
    
    protected:
      void updateSize();

    private:
      bool checked = false;
  };

  class RadioButton : public TextWidget, public InteractableWidget {
    public:
      bool getChecked();
      RadioButton* setChecked(bool checked);

      uint8_t getGroup();
      RadioButton* setGroup(uint8_t group);

      WidgetType getType() { return WidgetType::RADIO_BUTTON; }
      bool selectable() { return true; }

      void draw(const Vector2& offset, bool selected = false);
      bool press();

      RadioButton(const std::string& text, uint8_t group, FunctionObject<void()> pressedFunction, HorizontalAlignment horizontalAlignment = HorizontalAlignment::LEFT);
      RadioButton(const std::string& text, uint8_t group, HorizontalAlignment horizontalAlignment = HorizontalAlignment::LEFT);
    
    protected:
      void updateSize();

    private:
      bool checked = false;
      uint8_t group = 0;
      
      FunctionObject<void()> function;
      bool functionUsed;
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