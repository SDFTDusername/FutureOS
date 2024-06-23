#pragma once
#include "vector2.h"
#include "display.h"

namespace Widgets {
  class Widget {
    public:
      Vector2 position = Vector2();
      Vector2 size = Vector2();

      virtual bool selectable() = 0;
      
      virtual void draw(bool selected = false) = 0;
  };

  class Label : public Widget {
    public:
      bool selectable();

      void draw(bool selected = false);

      Label(const Vector2& position, char* text);

    private:
      char* text;
  };

  class Button : public Widget {
    public:
      bool selectable();
      
      void draw(bool selected = false);

      Button(const Vector2& position, char* text);

    private:
      char* text;
  };
}