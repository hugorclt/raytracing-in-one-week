#pragma once

#include <atomic>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <memory>
#include <random>
#include <thread>
#include <vector>

#define MAX_THREAD 8

inline thread_local std::mt19937 generator;

using std::make_shared;
using std::shared_ptr;

const double infinity = std::numeric_limits<double>::infinity();
const double pi = 3.1415926535897932385;

inline void seed_rng(unsigned int t) { generator.seed(t); }
inline double degrees_to_radian(double degrees) { return degrees * pi / 180.0; }
inline double random_double() {
  thread_local std::uniform_real_distribution<double> distribution(0.0, 1.0);
  return distribution(generator);
}
inline double random_double(double min, double max) {
  return min + (max - min) * random_double();
}

#include "color.hpp"
#include "interval.hpp"
#include "ray.hpp"
