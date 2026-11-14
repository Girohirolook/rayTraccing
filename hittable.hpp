#pragma once

#include "interval.hpp"
#include "ray.hpp"


struct hit_record {
    point3 p;
    vec3 normal;
    double t;
    bool front_face;

    void set_face_normal(const ray& r, const vec3& outword_normal) {
        front_face = dot(r.direction(), outword_normal) < 0;
        normal = front_face ? outword_normal : -outword_normal;
    }
};


class hittable {
public:
    virtual ~hittable() = default;

    virtual bool hit(const ray& r, interval ray_t, hit_record& rec) const = 0;

};