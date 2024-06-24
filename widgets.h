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

      virtual bool selectable() = 0;
      
      virtual void draw(const Vector2& offset, bool selected = false) = 0;
      virtual void press() = 0;
    
    protected:
      std::string tag = "";
  };

  class Spacing : public Widget {
    public:
      bool selectable();

      void draw(const Vector2& offset, bool selected = false);
      void press();

      Spacing();
  };

  class Label : public Widget {
    public:
      std::string text;

      bool selectable();

      void draw(const Vector2& offset, bool selected = false);
      void press();

      Label(const std::string& text, HorizontalAlignment horizontalAlignment = Left);
  };

  class Button : public Widget {
    public:
      std::string text;

      void (*functionPointer)(void);

      bool selectable();
      
      void draw(const Vector2& offset, bool selected = false);
      void press();

      Button(const std::string&, void (*functionPointer)(void), HorizontalAlignment horizontalAlignment = Left);
  };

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
}