#pragma once

#include "hittable.hpp"
#include "interval.hpp"
#include "vec3.hpp"
#include <cmath>
#include <memory>


class sphere: public hittable {
public:
    sphere(const point3& center, double radius, std::shared_ptr<material> mat) : center(center), radius(fmax(0, radius)), mat(mat) {};

    bool hit(const ray& r, interval ray_t, hit_record& rec) const override {
        vec3 oc = center - r.origin();
        double a = r.direction().length_squared();
        double h = dot(r.direction(), oc);
        double c = oc.length_squared() - radius * radius;
        double discr = h * h - a * c;
        if (discr < 0) {return false;}
        double sqrtd = std::sqrt(discr);
        double root = (h - sqrtd) / a;
        if (!ray_t.surrounds(root)) {
            root = (h + sqrtd) / a;
            if (!ray_t.surrounds(root)) {
                return false;
            }
        }

        rec.t = root;
        rec.p = r.at(root);
        vec3 outword_normal = (rec.p - center) / radius; 
        rec.set_face_normal(r, outword_normal);
        rec.mat = mat;

        return true;
    }
private:
    point3 center;
    double radius;
    std::shared_ptr<material> mat;
};