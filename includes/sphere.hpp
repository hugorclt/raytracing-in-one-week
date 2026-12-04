#pragma once

#include "hittable.hpp"
#include <memory>

class Sphere : public Hittable {
private:
  point3 _center;
  double _radius;
  std::shared_ptr<Material> _material;

public:
  Sphere(const point3 &center, double radius,
         std::shared_ptr<Material> material)
      : _center(center), _radius(std::fmax(0, radius)), _material(material) {}

  bool hit(const Ray &r, Interval t, HitRecord &rec) const override {
    vec3 oc = _center - r.origin();
    auto a = r.dir().length_squared();
    auto h = dot(r.dir(), oc);
    auto c = oc.length_squared() - _radius * _radius;
    auto discriminant = h * h - a * c;

    if (discriminant < 0) {
      return false;
    } else {
      auto sqrtd = sqrt(discriminant);
      auto root = (h - sqrtd) / a;
      if (!t.surround(root)) {
        root = (h + sqrtd) / a;
        if (!t.surround(root)) {
          return false;
        }
      }

      rec._t = root;
      rec._p = r.at(rec._t);
      vec3 outward_normal = (rec._p - _center) / _radius;
      rec.set_face_normal(r, outward_normal);
      rec._material = _material;
      return true;
    }
  }
};
