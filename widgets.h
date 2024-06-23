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
  };

  class Spacing : public Widget {
    public:
      bool selectable();

      void draw(const Vector2& offset, bool selected = false);

      Spacing(const int& size = 4);
  };

  class Label : public Widget {
    public:
      bool selectable();

      void draw(const Vector2& offset, bool selected = false);

      Label(char* text, HorizontalAlignment horizontalAlignment = Left);

    private:
      char* text;
  };

  class Button : public Widget {
    public:
      bool selectable();
      
      void draw(const Vector2& offset, bool selected = false);

      Button(char* text, HorizontalAlignment horizontalAlignment = Left);

    private:
      char* text;
  };

  class TextBox : public Widget {
    public:
      bool selectable();

      void draw(const Vector2& offset, bool selected = false);

      TextBox(char* text = "", HorizontalAlignment horizontalAlignment = Left);

    private:
      char* text;
  };

  class NumericBox : public Widget {
    public:
      bool isInteger = false;

      bool selectable();

      void draw(const Vector2& offset, bool selected = false);

      NumericBox(float value = 0, HorizontalAlignment horizontalAlignment = Left);

    private:
      float value;
  };
}