#pragma once
#include "vector2.h"
#include "display.h"
#include <math.h>

namespace GameEngine {
  class ShapeObject;
  class RectObject;
  class CircleObject;

  class ShapeObject {
    public:
      Vector2 position;
      Vector2 velocity;
      uint16_t color;
  };

  class RectObject : public ShapeObject {
    public:
      Vector2 size;
      
      RectObject();
      RectObject(Vector2 position, Vector2 size);
      RectObject(Vector2 position, Vector2 size, uint16_t colour);
      
      boolean intersecting(Vector2 other);
      boolean intersecting(RectObject other);
      boolean intersecting(CircleObject other);

      void draw();
  };

  class CircleObject : public ShapeObject {
    public:
      float radius;
      
      CircleObject();
      CircleObject(Vector2 position, float radius);
      CircleObject(Vector2 position, float radius, uint16_t color);
      
      boolean intersecting(Vector2 other);
      boolean intersecting(CircleObject other);
      boolean intersecting(RectObject other);

      void draw();
  };
}