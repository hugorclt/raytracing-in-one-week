#pragma once

#include "rtweekend.hpp"
#include <memory>

class Material;

class HitRecord {
public:
  point3 _p;
  vec3 _normal;
  double _t;
  bool _front_face;
  std::shared_ptr<Material> _material;

  void set_face_normal(const Ray &ray, const vec3 &outward_normal) {
    // outside_normal is assumed to be normalized
    _front_face = dot(ray.dir(), outward_normal) < 0;
    _normal = _front_face ? outward_normal : -outward_normal;
  }
};

class Hittable {
public:
  virtual ~Hittable() = default;
  virtual bool hit(const Ray &r, Interval t, HitRecord &rec) const = 0;
};
