#pragma once

#include "vec3.hpp"

class Ray {
private:
  point3 _origin;
  vec3 _dir;

public:
  Ray() {}
  Ray(const point3 &origin, const vec3 &dir) : _origin(origin), _dir(dir) {}

  const point3 &origin() const { return _origin; }

  const vec3 &dir() const { return _dir; }

  point3 at(double t) const { return _origin + _dir * t; }
};
