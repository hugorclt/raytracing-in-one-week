#pragma once

#include "color.hpp"
#include "hittable.hpp"
#include "hittable_list.hpp"
#include "material.hpp"
#include "ray.hpp"
#include "rtweekend.hpp"
#include "vec3.hpp"
#include <string>
#include <thread>

class Camera {
public:
  double aspect_ratio = 1.0;
  int image_width = 100;
  int samples_per_pixel = 10;
  int max_depth = 10;
  double vfov = 90;
  point3 look_from = point3(0, 0, 0);
  point3 lookat = point3(0, 0, -1);
  vec3 vup = vec3(0, 1, 0);

  double defocus_angle = 0;
  double focus_dist = 10;

  void render(const Hittable &world) {
    initialize();

    std::cout << "P3\n" << image_width << ' ' << _image_height << "\n255\n";
    std::vector<std::thread> threads;
    threads.reserve(MAX_THREAD);

    for (int i = 0; i < MAX_THREAD; i++) {

      threads.emplace_back([this, i, &world]() { ray_render(i, world); });
    }

    const int total = image_width * _image_height;
    while (true) {
      int done = std::min(_rendered_count.load(), total);
      std::clog << "\rRendu : " << (100 * done / total) << " %" << std::flush;
      if (done >= total)
        break;
      std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
    std::clog << "\n";

    for (auto &t : threads) {
      t.join();
    }

    for (auto &pixel : _render_window) {
      write_color(std::cout, pixel);
    }
  }

  void ray_render(int index, const Hittable &world) {
    seed_rng(index);

    while (true) {
      int pixel_number = _rendered_count.fetch_add(1);
      if (pixel_number >= image_width * _image_height) {
        break;
      }

      int x = pixel_number % image_width;
      int y = pixel_number / image_width;
      for (int sample = 0; sample < samples_per_pixel; sample++) {
        Ray r = get_ray(x, y);
        _render_window[pixel_number] += ray_color(r, world, max_depth);
      }
      _render_window[pixel_number] *= _pixel_sample_scale;
    }
  }

private:
  int _image_height;
  point3 _center;
  point3 _pixel00_loc;
  vec3 _pixel_delta_u;
  vec3 _pixel_delta_v;
  double _pixel_sample_scale;
  vec3 u, v, w;
  vec3 defocus_disk_u;
  vec3 defocus_disk_v;
  std::vector<color> _render_window;
  std::atomic<int> _rendered_count{0};

  void initialize() {
    // cool stuff
    _image_height = (int(image_width / aspect_ratio));
    _image_height = _image_height < 1 ? 1 : _image_height;

    _pixel_sample_scale = 1.0 / samples_per_pixel;

    _center = look_from;

    auto theta = degrees_to_radian(vfov);
    auto h = std::tan(theta / 2);
    auto viewport_height = 2 * h * focus_dist;
    auto viewport_width =
        viewport_height * (double(image_width) / _image_height);

    w = unit_vector(look_from - lookat);
    u = unit_vector(cross(vup, w));
    v = cross(w, u);

    auto viewport_u = viewport_width * u;
    auto viewport_v = viewport_height * -v;

    _pixel_delta_u = viewport_u / image_width;
    _pixel_delta_v = viewport_v / _image_height;

    auto viewport_upper_left =
        _center - (focus_dist * w) - viewport_u / 2 - viewport_v / 2;
    _pixel00_loc =
        viewport_upper_left + 0.5 * (_pixel_delta_u + _pixel_delta_v);

    auto defocus_radius =
        focus_dist * std::tan(degrees_to_radian(defocus_angle / 2));
    defocus_disk_u = u * defocus_radius;
    defocus_disk_v = v * defocus_radius;

    // multithreading cool stuff
    _render_window.resize(image_width * _image_height);
  }

  color ray_color(const Ray &r, const Hittable &world, int depth) const {
    if (depth <= 0)
      return color(0, 0, 0);

    HitRecord rec;
    if (world.hit(r, Interval(0.001, infinity), rec)) {
      Ray scattered;
      color attenuation;

      if (rec._material->scatter(r, rec, attenuation, scattered))
        return attenuation * ray_color(scattered, world, depth - 1);
      return color(0, 0, 0);
    }

    vec3 unit_direction = unit_vector(r.dir());
    auto a = 0.5 * (unit_direction.y() + 1.0);
    return (1.0 - a) * color(1.0, 1.0, 1.0) + a * color(0.5, 0.7, 1.0);
  }

  Ray get_ray(int i, int j) const {
    auto offset = sample_square();
    auto pixel_sample = _pixel00_loc + ((i + offset.x()) * _pixel_delta_u) +
                        ((j + offset.y()) * _pixel_delta_v);

    auto ray_origin = (defocus_angle <= 0) ? _center : defocus_disk_sample();
    auto ray_direction = pixel_sample - ray_origin;

    return Ray(ray_origin, ray_direction);
  }

  vec3 sample_square() const {
    return vec3(random_double() - 0.5, random_double() - 0.5, 0);
  }

  point3 defocus_disk_sample() const {
    auto p = random_in_unit_disk();
    return _center + (p[0] * defocus_disk_u) + (p[1] * defocus_disk_v);
  }
};
