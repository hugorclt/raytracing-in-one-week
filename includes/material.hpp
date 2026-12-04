#pragma once

#include "hittable.hpp"
#include "rtweekend.hpp"
#include "vec3.hpp"

class Material {
public:
  virtual ~Material() = default;

  virtual bool scatter(const Ray &r_in, const HitRecord &rec,
                       color &attenuation, Ray &r_out) const {
    (void)r_in;
    (void)rec;
    (void)attenuation;
    (void)r_out;
    return false;
  }
};

class Lambertian : public Material {
public:
  Lambertian(const color &albedo) : _albedo(albedo) {}

  bool scatter(const Ray &r_in, const HitRecord &rec, color &attenuation,
               Ray &r_out) const {
    (void)r_in;
    auto scatter_direction = rec._normal + random_unit_vector();

    if (scatter_direction.near_zero()) {
      scatter_direction = rec._normal;
    }

    r_out = Ray(rec._p, scatter_direction);
    attenuation = _albedo;
    return true;
  }

private:
  color _albedo;
};

class Metal : public Material {
public:
  Metal(const color &albedo, double fuzz)
      : _albedo(albedo), _fuzz(fuzz < 1 ? fuzz : 1) {}

  bool scatter(const Ray &r_in, const HitRecord &rec, color &attenuation,
               Ray &r_out) const {
    auto scatter_direction = reflect(r_in.dir(), rec._normal);
    scatter_direction =
        unit_vector(scatter_direction) + (_fuzz * random_unit_vector());

    r_out = Ray(rec._p, scatter_direction);
    attenuation = _albedo;
    return true;
  }

private:
  color _albedo;
  double _fuzz;
};

class Dielectric : public Material {
public:
  Dielectric(double refraction_index) : _refraction_index(refraction_index) {}

  bool scatter(const Ray &r_in, const HitRecord &rec, color &attenuation,
               Ray &r_out) const override {
    attenuation = color(1.0, 1.0, 1.0);

    double ri = rec._front_face ? (1.0 / _refraction_index) : _refraction_index;
    vec3 unit_direction = unit_vector(r_in.dir());

    double cos_theta = std::fmin(dot(-unit_direction, rec._normal), 1.0);
    double sin_theta = std::sqrt(1.0 - cos_theta * cos_theta);
    vec3 direction;

    if (ri * sin_theta > 1.0 || reflectance(cos_theta, ri) > random_double()) {
      direction = reflect(unit_direction, rec._normal);
    } else {
      direction = refract(unit_direction, rec._normal, ri);
    }
    r_out = Ray(rec._p, direction);
    return true;
  }

private:
  double _refraction_index;

  static double reflectance(double cosine, double refraction_index) {
    auto r0 = (1 - refraction_index) / (1 + refraction_index);
    r0 = r0 * r0;
    return r0 + (1 - r0) * std::pow((1 - cosine), 5);
  }
};
