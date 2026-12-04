#pragma once

#include "hittable.hpp"
#include "rtweekend.hpp"

class HittableList : public Hittable {
public:
  std::vector<shared_ptr<Hittable>> _objects;

  HittableList() {}
  HittableList(shared_ptr<Hittable> object) { add(object); }

  void clear() { _objects.clear(); };

  void add(shared_ptr<Hittable> object) { _objects.push_back(object); }

  bool hit(const Ray &ray, Interval t, HitRecord &hit) const {
    HitRecord tmp_rec;
    bool hit_anything = false;
    auto closest_so_far = t._max;

    for (const auto &object : _objects) {
      if (object->hit(ray, Interval(t._min, closest_so_far), tmp_rec)) {
        hit_anything = true;
        closest_so_far = tmp_rec._t;
        hit = tmp_rec;
      }
    }

    return hit_anything;
  }
};
