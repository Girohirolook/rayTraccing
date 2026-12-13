#pragma once

#include <SDL2/SDL.h>

#include <SDL2/SDL_video.h>
#include <SDL_keycode.h>
#include <SDL_loadso.h>
#include <SDL_pixels.h>
#include <SDL_render.h>

#include "color.hpp"
#include "hittable.hpp"
#include "geometry.hpp"
#include "vec3.hpp"
#include <SDL_stdinc.h>
#include <cmath>
#include <cstdint>
#include <iostream>
#include <vector>
#include <mutex>
#include "material.hpp"


struct camera_settings {
    double aspect_ratio;
    int image_width;
    int samples_per_pixel;
    int max_depth;
    double vfov;
    point3 lookfrom, lookat;
    vec3 vup;
    double sensivity;
    double move_speed;
};

class camera {
public:
    double aspect_ratio = 1.0;
    int image_width  = 100;
    int samples_per_pixel = 10;
    int max_depth = 10;

    double vfov = 90;
    point3 lookfrom = point3(0,0,0);
    point3 lookat = point3(0,0,-1);
    vec3 vup = vec3(0,1,0);
    double sensivity = 0.001;
    double move_speed = 1.0;

    const std::vector<uint32_t>& get_pixels() const {
        return pixels;
    }


    void render(const hittable& world) {
        std::cout << "P3\n" << image_width << ' ' << image_height << "\n255\n";
        // for (int k = 0; k < image_height * image_width; k++) {
            // 
        // }

        for (int y = 0; y < image_height; y++) {
            std::clog << "\rScanlines remaining: " << (image_height - y) << ' ' << std::flush;
            for (int x = 0; x < image_width; x++) {
                color pixel_color(0, 0, 0);
                for (int sample = 0; sample < samples_per_pixel; sample++) {
                    ray r = get_ray(x, y);
                    pixel_color += ray_color(r, max_depth, world);
                }

                write_color(x, y, pixel_color * pixel_samples_scale);
            }
        }
    }

    void render_one_ray() {
        
    }

    void first_init(camera_settings& settings) {
        static std::once_flag flag;
        std::call_once(flag, &camera::initialize, this, settings);
    }

    void move_forward() {
        vec3 forward = unit_vector(lookat - lookfrom);
        lookfrom += forward * move_speed;
        lookat += forward * move_speed;
        update();
    }

    void move_back() {
        vec3 forward = -unit_vector(lookat - lookfrom);
        lookfrom += forward * move_speed;
        lookat += forward * move_speed;
        update();
    }

    void move_right() {
        vec3 forward = unit_vector(lookat - lookfrom);
        vec3 right = unit_vector(cross(forward, vup));
        lookfrom += right * move_speed;
        lookat += right * move_speed;
        update();
    }

    void move_left() {
        vec3 forward = unit_vector(lookat - lookfrom);
        vec3 right = unit_vector(cross(-forward, vup));
        lookfrom += right * move_speed;
        lookat += right * move_speed;
        update();
    }

    void rotate(double d_yaw, double d_pitch) {
        yaw += d_yaw * sensivity;
        pitch += d_pitch * sensivity;

        const double max_pitch = 89.0 * M_PI / 180.0;
        pitch = std::clamp(pitch, -max_pitch, max_pitch);

        lookat = lookfrom + vec3(
            std::sin(yaw) * std::cos(pitch),
            std::sin(pitch),
            std::cos(yaw) * std::cos(pitch)
        );
        // first_init();   // или ваш update_view()
        update();
    }

    void update() {
        center = lookfrom;

        double focal_length = (lookfrom - lookat).length();
        double theta = degrees_to_radians(vfov);
        double h = std::tan(theta/2);
        double viewport_height = 2 * h * focal_length;
        double viewport_width = viewport_height * (double(image_width) / image_height);

        w = unit_vector(lookfrom - lookat);
        u = unit_vector(cross(vup, w));
        v = cross(w, u);

        vec3 viewport_u = viewport_width * u;
        vec3 viewport_v = viewport_height * -v;

        pixel_delta_u = viewport_u / image_width;
        pixel_delta_v = viewport_v / image_height;

        point3 viewport_upper_left = center - (focal_length * w) - viewport_u/2 - viewport_v/2;

        pixel00_loc = viewport_upper_left + 0.5 * (pixel_delta_u + pixel_delta_v);
    }


private:
    int image_height;
    double pixel_samples_scale;
    double yaw, pitch;

    point3 center;
    point3 pixel00_loc;
    vec3 pixel_delta_u;
    vec3 pixel_delta_v;
    vec3 u, v, w;
    std::vector<uint32_t> pixels;


    void initialize(camera_settings& settings) {
        aspect_ratio = settings.aspect_ratio;
        image_width = settings.image_width;
        samples_per_pixel = settings.samples_per_pixel;
        max_depth = settings.max_depth;
        vfov = settings.vfov,
        lookfrom = settings.lookfrom;
        lookat = settings.lookat;
        vup = settings.vup;
        sensivity = settings.sensivity;
        move_speed = settings.move_speed;

        vec3 dir = unit_vector(lookat - lookfrom);
        yaw = std::atan2(dir.x(), dir.z());
        pitch = std::asin(dir.y());


        image_height = int(image_width / aspect_ratio);
        image_height = (image_height < 1) ? 1 : image_height;
        pixel_samples_scale = 1.0 / samples_per_pixel;
        center = lookfrom;

        double focal_length = (lookfrom - lookat).length();
        double theta = degrees_to_radians(vfov);
        double h = std::tan(theta/2);
        double viewport_height = 2 * h * focal_length;
        double viewport_width = viewport_height * (double(image_width) / image_height);

        w = unit_vector(lookfrom - lookat);
        u = unit_vector(cross(vup, w));
        v = cross(w, u);

        vec3 viewport_u = viewport_width * u;
        vec3 viewport_v = viewport_height * -v;

        pixel_delta_u = viewport_u / image_width;
        pixel_delta_v = viewport_v / image_height;

        point3 viewport_upper_left = center - (focal_length * w) - viewport_u/2 - viewport_v/2;

        pixel00_loc = viewport_upper_left + 0.5 * (pixel_delta_u + pixel_delta_v);

        pixels.resize(image_width * image_height);
    }

    void write_color(int x, int y, const color& pixel_color) {
        double r = pixel_color.x();
        double g = pixel_color.y();
        double b = pixel_color.z();

        r = linear_to_gamma(r);
        g = linear_to_gamma(g);
        b = linear_to_gamma(b);

        static const interval intensity(0.000, 0.999);
        int rbyte = int(256 * intensity.clamp(r));
        int gbyte = int(256 * intensity.clamp(g));
        int bbyte = int(256 * intensity.clamp(b));

        pixels[y * image_width + x] = (255u << 24) | (rbyte << 16) | (gbyte << 8) | bbyte;
    }


    ray get_ray(int i, int j) const {
        auto offset = sample_square();
        auto pixel_sample = pixel00_loc
                          + ((i + offset.x()) * pixel_delta_u)
                          + ((j + offset.y()) * pixel_delta_v);
        auto ray_origin = center;
        auto ray_direction = pixel_sample - ray_origin;
        return ray(ray_origin, ray_direction);
    }

    vec3 sample_square() const {
        return vec3(random_double() - 0.5, random_double() - 0.5, 0);
    }


    color ray_color(const ray& r, int depth, const hittable& world) const {
        if (depth <= 0) {
            return color(0, 0, 0);
        }

        hit_record rec;
        if (world.hit(r, interval(0.001, infinity), rec)) {
            ray scattered;
            color attenuation;
            if (rec.mat->scatter(r, rec, attenuation, scattered)) {
                return attenuation * ray_color(scattered, depth - 1, world);
            }
            return color(0, 0, 0);
        }
        vec3 unit_direction = unit_vector(r.direction());
        double a = 0.5 * (unit_direction.y() + 1.0);
        return (1.0 - a) * color(1.0, 1.0, 1.0) + a * color(0.5, 0.7, 1.0);
    }

};