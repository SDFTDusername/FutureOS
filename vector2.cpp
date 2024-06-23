#include "vector2.h"

Vector2::Vector2(float x, float y) {
  this->x = x;
  this->y = y;
}

Vector2::Vector2() {
  x = 0;
  y = 0;
}

Vector2 Vector2::normalize() {
  float l = x * x + y * y;

  if (l != 0) {
    l = sqrt(l);
    return Vector2(x, y) / l;
  }

  return Vector2(x, y);
}

float Vector2::length() {
  return sqrt(x * x + y * y);
}

Vector2 Vector2::operator+(const Vector2& other) {
  return Vector2(x + other.x, y + other.y);
}

Vector2 Vector2::operator-(const Vector2& other) {
  return Vector2(x - other.x, y - other.y);
}

Vector2 Vector2::operator*(const Vector2& other) {
  return Vector2(x * other.x, y * other.y);
}

Vector2 Vector2::operator/(const Vector2& other) {
  return Vector2(x / other.x, y / other.y);
}

void Vector2::operator+=(const Vector2& other) {
  x += other.x;
  y += other.y;
}

void Vector2::operator-=(const Vector2& other) {
  x -= other.x;
  y -= other.y;
}

void Vector2::operator*=(const Vector2& other) {
  x *= other.x;
  y *= other.y;
}

void Vector2::operator/=(const Vector2& other) {
  x /= other.x;
  y /= other.y;
}

Vector2 Vector2::operator*(float other) {
  return Vector2(x * other, y * other);
}

void Vector2::operator*=(float other) {
  x *= other;
  y *= other;
}

Vector2 Vector2::operator/(float other) {
  return Vector2(x / other, y / other);
}

void Vector2::operator/=(float other) {
  x /= other;
  y /= other;
}

bool Vector2::operator==(const Vector2& other) {
  return x == other.x && y == other.y;
}

bool Vector2::operator!=(const Vector2& other) {
  return x != other.x || y != other.y;
}

bool Vector2::operator<(const Vector2& other) {
  return x == other.x ? (y < other.y) : (x < other.x);
}

bool Vector2::operator>(const Vector2& other) {
  return x == other.x ? (y > other.y) : (x > other.x);
}

bool Vector2::operator<=(const Vector2& other) {
  return x == other.x ? (y <= other.y) : (x < other.x);
}

bool Vector2::operator>=(const Vector2& other) {
  return x == other.x ? (y >= other.y) : (x > other.x);
}