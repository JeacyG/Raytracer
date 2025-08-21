#ifndef COLOR_H
#define COLOR_H

#include "utils.h"
#include "interval.h"
#include "vec3.h"

inline double linear_to_gamma(const double linear_value) {
    if (linear_value > 0.0) {
        return sqrt(linear_value);
    }

    return 0.0;
}

inline void write_color(std::ofstream& out, const vec3& pixel_color) {
    double r = pixel_color[0];
    double g = pixel_color[1];
    double b = pixel_color[2];

    r = linear_to_gamma(r);
    g = linear_to_gamma(g);
    b = linear_to_gamma(b);

    static const interval intensity(0.000, 0.999);
    const int rByte = int(255.999 * intensity.clamp(r));
    const int gByte = int(255.999 * intensity.clamp(g));
    const int bByte = int(255.999 * intensity.clamp(b));

    out << rByte << ' ' << gByte << ' ' << bByte << '\n';
}

#endif //COLOR_H
