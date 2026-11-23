#pragma once

#include "ray.hpp"
#include "vec3.hpp"

class HitRecord {
public:
  point3 _p;
  vec3 _normal;
  double _t;
};

class Hittable {
public:
  virtual ~Hittable() = default;
  virtual bool hit(const Ray &r, double ray_tmin, double ray_tmax,
                   HitRecord &rec) const = 0;
};
