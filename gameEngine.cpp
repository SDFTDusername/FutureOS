#include "gameEngine.h"

namespace GameEngine {
  RectObject::RectObject() {
    position = Vector2();
    size = Vector2();
    velocity = Vector2();
    color = ST7735_WHITE;
  }

  RectObject::RectObject(Vector2 position, Vector2 size) {
    this->position = position;
    this->size = size;
    velocity = Vector2();
    color = ST7735_WHITE;
  }

  RectObject::RectObject(Vector2 position, Vector2 size, uint16_t colour) {
    this->position = position;
    this->size = size;
    velocity = Vector2();
    this->color = color;
  }

  bool RectObject::intersecting(Vector2 other) {
    return (
      other.x >= position.x &&
      other.x < position.x + size.x &&
      other.y >= position.y &&
      other.y < position.y + size.y
    );
  }

  bool RectObject::intersecting(RectObject other) {
    return (
      position.x + size.x > other.position.x &&
      position.x < other.position.x + other.size.x &&
      position.y + size.y > other.position.y &&
      position.y < other.position.y + other.size.y
    );
  }

  bool RectObject::intersecting(CircleObject other) {
    float testX = other.position.x;
    float testY = other.position.y;
    
    if (other.position.x < position.x)
      testX = position.x;
    else if (other.position.x > position.x + size.x)
      testX = position.x + size.x;
    
    if (other.position.y < position.y)
      testY = position.y;
    else if (other.position.y > position.y + size.y)
      testY = position.y + size.y;

    float distX = other.position.x - testX;
    float distY = other.position.y - testY;
    float distance = sqrt((distX * distX) + (distY * distY));
    
    return distance < other.radius;
  }

  void RectObject::draw() {
    Display::tft.fillRect(round(position.x), round(position.y), round(size.x), round(size.y), color);
  }

  CircleObject::CircleObject() {
    position = Vector2();
    radius = 0;
    velocity = Vector2();
    color = ST7735_WHITE;
  }

  CircleObject::CircleObject(Vector2 position, float radius) {
    this->position = position;
    this->radius = radius;
    velocity = Vector2();
    color = ST7735_WHITE;
  }

  CircleObject::CircleObject(Vector2 position, float radius, uint16_t color) {
    this->position = position;
    this->radius = radius;
    velocity = Vector2();
    this->color = color;
  }

  bool CircleObject::intersecting(Vector2 other) {
    float distX = position.x - other.x;
    float distY = position.y - other.y;
    float distance = sqrt((distX * distX) + (distY * distY));
    return distance < radius;
  }

  bool CircleObject::intersecting(CircleObject other) {
    float distX = position.x - other.position.x;
    float distY = position.y - other.position.y;
    float distance = sqrt((distX * distX) + (distY * distY));
    return distance < radius + other.radius;
  }

  bool CircleObject::intersecting(RectObject other) {
    return other.intersecting(*this);
  }

  void CircleObject::draw() {
    Display::tft.fillCircle(round(position.x), round(position.y), round(radius), color);
  }
}