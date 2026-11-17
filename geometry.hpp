#pragma once

#include <cstdlib>
#include <limits>


const double infinity = std::numeric_limits<double>::infinity();
const double pi = 3.1415926535897932385;

// Utility Functions

inline double degrees_to_radians(double degrees) {
    return degrees * pi / 180.0;
}

inline double random_double() {
    return std::rand() / (RAND_MAX + 1.0);
}

inline double random_double(double min, double max) {
    return min + (max-min)*random_double();
}



// Common Headers

#include "color.hpp"
#include "ray.hpp"
#include "vec3.hpp"
