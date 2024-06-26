#pragma once
#include "vector2.h"
#include "display.h"
#include <string>

namespace Widgets {
  enum HorizontalAlignment {
    Left,
    Center,
    Right
  };

  class Widget {
    public:
      Vector2 size = Vector2();
      HorizontalAlignment horizontalAlignment = Left;

      std::string getTag();
      Widget* setTag(std::string tag);

      virtual bool selectable() { return false; }
      
      virtual void draw(const Vector2& offset, bool selected = false) {}
      virtual void press() {}

      Widget();
    
    protected:
      std::string tag = "";
      virtual void updateSize() {}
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
    protected:
      void updateSize();
  };

  class Label : public TextWidget {
    public:
      void draw(const Vector2& offset, bool selected = false);
      Label(const std::string& text, HorizontalAlignment horizontalAlignment = Left);
  };

  class Button : public TextWidget {
    public:
      void (*functionPointer)(void) = nullptr;

      bool selectable() { return true; }
      
      void draw(const Vector2& offset, bool selected = false);
      void press();

      Button(const std::string&, void (*functionPointer)(void) = nullptr, HorizontalAlignment horizontalAlignment = Left);
    
    protected:
      void updateSize();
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