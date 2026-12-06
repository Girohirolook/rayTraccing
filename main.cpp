#include "geometry.hpp"
#include "hittable.hpp"
#include "hittable_list.hpp"
#include "material.hpp"
#include "sphere.hpp"
#include "camera.hpp"
#include "vec3.hpp"


#include <cmath>
#include <iostream>
#include <memory>


// double hit_sphere(const point3& center, double radius, const ray& r) {
//     vec3 oc = center - r.origin();
//     double a = r.direction().length_squared();
//     double h = dot(r.direction(), oc);
//     // double b = -2.0 * dot(r.direction(), oc);
//     double c = oc.length_squared() - radius * radius;
//     double discr = h * h - a * c;
//     if (discr < 0) {return -1;}
//     else {
//         return (h - std::sqrt(discr)) / a;
//     }
// }

// color ray_color(const ray& r, const hittable& world) {
//     hit_record rec;

//     if (world.hit(r, int0, infinity, rec)) {
//         return 0.5 * (rec.normal + color(1, 1, 1));
//     }
//     // double t = hit_sphere(point3(0, 0, -1), 0.5, r);
//     // // if (hit_sphere(point3(3, 0, 3), 0.5, r)) {
//     //     // return color(1, 0, 0);
//     // // }
//     // if (t > 0) {
//     //     vec3 N = r.at(t) - sphere_center;
//     //     return 0.5 * color(N.x() + 1, N.y() + 1, N.z() + 1);
//     // }

//     vec3 unit_direction = unit_vector(r.direction());
//     double a = 0.5 * (unit_direction.y() + 1.0);
//     return (1.0 - a) * color(1.0, 1.0, 1.0) + a * color(0.5, 0.7, 1.0);
// }

int main() {
    hittable_list world;

    auto material_ground = std::make_shared<lambertian>(color(0.8, 0.8, 0.0));
    auto material_center = std::make_shared<lambertian>(color(0.1, 0.2, 0.5));
    auto material_left = std::make_shared<lambertian>(color(0.3, 0.9, 0.5));
    // auto material_left = std::make_shared<metal>(color(0.8, 0.8, 0.8), 0.2);
    auto material_right = std::make_shared<metal>(color(0.8, 0.6, 0.2), 0.1);

    world.add(std::make_shared<sphere>(point3(0.0, -100.5, -1.0), 100, material_ground));
    world.add(make_shared<sphere>(point3( 0.0, 0.0, -1.2), 0.5, material_center));
    world.add(make_shared<sphere>(point3(-1.2, 0.0, -1.0), 0.5, material_left));
    world.add(make_shared<sphere>(point3( 1.0, 0.0, -2.0), 0.5, material_right));

    camera cam;

    cam.aspect_ratio = 16.0 / 9.0;
    cam.image_width  = 800;
    cam.samples_per_pixel = 10;
    cam.max_depth = 10;


    cam.render(world);
}
