#include "geometry.hpp"
#include "hittable.hpp"
#include "hittable_list.hpp"
#include "sphere.hpp"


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

color ray_color(const ray& r, const hittable& world) {
    hit_record rec;

    if (world.hit(r, interval(0, infinity), rec)) {
        return 0.5 * (rec.normal + color(1, 1, 1));
    }
    // double t = hit_sphere(point3(0, 0, -1), 0.5, r);
    // // if (hit_sphere(point3(3, 0, 3), 0.5, r)) {
    //     // return color(1, 0, 0);
    // // }
    // if (t > 0) {
    //     vec3 N = r.at(t) - sphere_center;
    //     return 0.5 * color(N.x() + 1, N.y() + 1, N.z() + 1);
    // }

    vec3 unit_direction = unit_vector(r.direction());
    double a = 0.5 * (unit_direction.y() + 1.0);
    return (1.0 - a) * color(1.0, 1.0, 1.0) + a * color(0.5, 0.7, 1.0);
}

int main() {

    auto aspect_ratio = 16.0 / 9.0;
    int image_width = 800;

    int image_height = int(image_width / aspect_ratio);
    image_height = (image_height < 1) ? 1 : image_height;

    hittable_list world;
    world.add(std::make_shared<sphere>(point3(0, 0, -1), 0.5));
    world.add(std::make_shared<sphere>(point3(0, -100.5, -1), 100));


    double focal_length = 1.0;
    double viewport_height = 2.0;
    double viewport_width = viewport_height * (double(image_width) / image_height);
    point3 camera_center = point3(0, 0, 0);

    vec3 viewport_u = vec3(viewport_width, 0, 0);
    vec3 viewport_v = vec3(0, -viewport_height, 0);

    vec3 pixel_delta_u = viewport_u / image_width;
    vec3 pixel_delta_v = viewport_v / image_height;

    point3 viewport_upper_left = camera_center - vec3(0, 0, focal_length) - viewport_u / 2 - viewport_v / 2;
    point3 pixel00_loc = viewport_upper_left + 0.5 * (pixel_delta_u + pixel_delta_v);

 
    std::cout << "P3\n" << image_width << ' ' << image_height << "\n255\n";
    for (int j = 0; j < image_height; j++) {
        std::clog << "\rScanlines remaining: " << (image_height - j) << ' ' << std::flush;
        for (int i = 0; i < image_width; i++) {
            point3 pixel_center = pixel00_loc + (i * pixel_delta_u) + (j * pixel_delta_v);
            vec3 ray_direction = pixel_center - camera_center;

            ray r(camera_center, ray_direction);

            color pixel_color = ray_color(r, world);
            // write_color()
            // color pixel_color = color(double(i) / (image_width - 1), double(j) / (image_height - 1), 0);
            write_color(std::cout, pixel_color);
            // std::cout << ir << ' ' << ig << ' ' << ib << '\n';
        }
        
    }
}
