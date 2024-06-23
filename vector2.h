#pragma once
#include <math.h>

struct Vector2 {
  float x = 0;
  float y = 0;
  
  Vector2(float x, float y);
  Vector2();

  Vector2 normalize();
  float length();

  Vector2 operator+(const Vector2& other);
  Vector2 operator-(const Vector2& other);
  Vector2 operator*(const Vector2& other);
  Vector2 operator/(const Vector2& other);

  void operator+=(const Vector2& other);
  void operator-=(const Vector2& other);
  void operator*=(const Vector2& other);
  void operator/=(const Vector2& other);
  
  Vector2 operator*(float other);
  void operator*=(float other);

  Vector2 operator/(float other);
  void operator/=(float other);

  bool operator==(const Vector2& other);
  bool operator!=(const Vector2& other);
  
  bool operator<(const Vector2& other);
  bool operator>(const Vector2& other);
  bool operator<=(const Vector2& other);
  bool operator>=(const Vector2& other);
};