#pragma once

#include "hittable.hpp"
#include "vec3.hpp"
#include <cmath>


class sphere: public hittable {
public:
    sphere(const point3& center, double radius) : center(center), radius(fmax(0, radius)) {};

    bool hit(const ray& r, double ray_tmin, double ray_tmax, hit_record& rec) const override {
        vec3 oc = center - r.origin();
        double a = r.direction().length_squared();
        double h = dot(r.direction(), oc);
        double c = oc.length_squared() - radius * radius;
        double discr = h * h - a * c;
        if (discr < 0) {return false;}
        double sqrtd = std::sqrt(discr);
        double root = (h - sqrtd) / a;
        if (root <= ray_tmin || root >= ray_tmax) {
            root = (h + sqrtd) / a;
            if (root <= ray_tmin || root >= ray_tmax) {
                return false;
            }
        }

        rec.t = root;
        rec.p = r.at(root);
        vec3 outword_normal = (rec.p - center) / radius; 
        rec.set_face_normal(r, outword_normal);

        return true;
    }
private:
    point3 center;
    double radius;
};