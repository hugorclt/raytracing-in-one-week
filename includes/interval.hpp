#pragma once

#include "rtweekend.hpp"
class Interval {
public:
  double _min, _max;

  Interval() : _min(-infinity), _max(infinity) {}
  Interval(double min, double max) : _min(min), _max(max) {}

  double size() const { return _max - _min; }

  bool contains(double value) const { return _min <= value && value <= _max; }

  bool surround(double value) const { return _min < value && value < _max; }

  double clamp(double x) const {
    if (x < _min)
      return _min;
    if (x > _max)
      return _max;
    return x;
  }

  static const Interval empty, universe;
};

const Interval Interval::empty = Interval(+infinity, -infinity);
const Interval Interval::universe = Interval(-infinity, +infinity);
