#pragma once

#include "vec3.hpp"
#include "interval.hpp"
#include <cmath>
#include <cstdint>
#include <iostream>
#include <vector>

using color = vec3;

inline double linear_to_gamma(double linear_component) {
    if (linear_component > 0) {
        return std::sqrt(linear_component);
    }
    return 0;
}

