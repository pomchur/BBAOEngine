#pragma once
#include <iostream>
#include <string_view>
#include <cstdlib>
#include <cstdint>
#include <cmath>
#include <vector>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

namespace bbm {
    inline double power(const double base, const double exponent) {
        double result = 1;
        for (int i = 0; i < exponent; i++) {
            result *= base;
        }
        return result;
    }

    inline glm::dvec2 quadraticFormula(const double a, const double b, const double c) {
        if (a == 0.0) return {0.0, 0.0};

        const double discriminant = (b * b) - (4.0 * a * c);
        if (discriminant < 0.0) return{0.0, 0.0};

        const double sqrtD = std::sqrt(discriminant);
        double x1 = (-b + sqrtD) / (2 * a);
        double x2 = (-b - sqrtD) / (2 * a);

        return {x1, x2};
    }
}
