#pragma once

#include "hittable.hpp"

class Sphere : public Hittable {
private:
  point3 _center;
  double _radius;

public:
  Sphere(const point3 &center, double radius)
      : _center(center), _radius(std::fmax(0, radius)) {}

  bool hit(const Ray &r, double ray_tmin, double ray_tmax,
           HitRecord &rec) const {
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
      if (root <= ray_tmin || ray_tmax <= root) {
        root = (h + sqrtd) / a;
        if (root <= ray_tmin || ray_tmax <= root) {
          return false;
        }
      }

      rec._t = root;
      rec._p = r.at(rec._t);
      rec._normal = (rec._p - center) / radius;
      return true;
    }
  }
};
