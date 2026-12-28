// Computer Graphics 1, project 6, rewritten: a uniform cubic B-spline.
#pragma once
#include <algorithm>
#include <span>
#include <stdexcept>

struct Vec3 {
    double x = 0, y = 0, z = 0;
    friend Vec3 operator+(Vec3 a, Vec3 b) { return {a.x + b.x, a.y + b.y, a.z + b.z}; }
    friend Vec3 operator*(Vec3 a, double s) { return {a.x * s, a.y * s, a.z * s}; }
};

// u runs from 0 to 1 over the whole curve; both ends are valid.
[[nodiscard]] inline Vec3 bspline(std::span<const Vec3> p, double u) {
    if (p.size() < 4) throw std::invalid_argument("a cubic B-spline needs at least 4 control points");
    const auto segments = static_cast<double>(p.size() - 3);
    const double s = std::clamp(u, 0.0, 1.0) * segments;
    const auto i = static_cast<std::size_t>(std::min(s, segments - 1));   // u = 1 stays in the last segment
    const double t = s - static_cast<double>(i), t2 = t * t, t3 = t2 * t, m = 1 - t;
    return (p[i] * (m * m * m) + p[i + 1] * (3 * t3 - 6 * t2 + 4) + p[i + 2] * (-3 * t3 + 3 * t2 + 3 * t + 1) + p[i + 3] * t3) * (1.0 / 6);
}
