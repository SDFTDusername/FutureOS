#pragma once
#include "vector2.h"
#include "display.h"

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

      virtual bool selectable() = 0;
      
      virtual void draw(const Vector2& offset, bool selected = false) = 0;
      virtual void press() = 0;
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
      bool selectable();

      void draw(const Vector2& offset, bool selected = false);
      void press();

      Label(char* text, HorizontalAlignment horizontalAlignment = Left);

    private:
      char* text;
  };

  class Button : public Widget {
    public:
      void (*functionPointer)(void);

      bool selectable();
      
      void draw(const Vector2& offset, bool selected = false);
      void press();

      Button(char* text, void (*functionPointer)(void), HorizontalAlignment horizontalAlignment = Left);

    private:
      char* text;
  };

  class TextBox : public Widget {
    public:
      bool selectable();

      void draw(const Vector2& offset, bool selected = false);
      void press();

      TextBox(char* text = "", HorizontalAlignment horizontalAlignment = Left);

    private:
      char* text;
  };

  class NumericBox : public Widget {
    public:
      bool isInteger = false;

      bool selectable();

      void draw(const Vector2& offset, bool selected = false);
      void press();

      NumericBox(float value = 0, HorizontalAlignment horizontalAlignment = Left);

    private:
      float value;
  };
}