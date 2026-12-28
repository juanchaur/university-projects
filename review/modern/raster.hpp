// Computer Graphics 1, project 1, rewritten: lines and circles as pixels.
#pragma once
#include <cmath>
#include <cstdlib>
#include <vector>

struct Pixel {
    int x = 0, y = 0;
    auto operator<=>(const Pixel&) const = default;
};

// Bresenham in all eight octants, integers only. It never changes its inputs.
[[nodiscard]] inline std::vector<Pixel> line(Pixel a, Pixel b) {
    const int dx = std::abs(b.x - a.x), dy = -std::abs(b.y - a.y);
    const int sx = a.x < b.x ? 1 : -1, sy = a.y < b.y ? 1 : -1;
    std::vector<Pixel> out;
    out.reserve(static_cast<std::size_t>(std::max(dx, -dy)) + 1);
    for (int err = dx + dy;;) {
        out.push_back(a);
        if (a == b) return out;
        const int e2 = 2 * err;
        if (e2 >= dy) { err += dy; a.x += sx; }
        if (e2 <= dx) { err += dx; a.y += sy; }
    }
}

// Midpoint circle. Points on the axes and diagonals are only added once.
[[nodiscard]] inline std::vector<Pixel> circle(Pixel c, int r) {
    std::vector<Pixel> out;
    if (r <= 0) return {c};
    for (int x = 0, y = r, d = 1 - r; x <= y; ++x) {
        const auto four = [&](int u, int v) {
            out.push_back({c.x + u, c.y + v});
            if (u) out.push_back({c.x - u, c.y + v});
            if (v) out.push_back({c.x + u, c.y - v});
            if (u && v) out.push_back({c.x - u, c.y - v});
        };
        four(x, y);
        if (x != y) four(y, x);
        if (d < 0) d += 2 * x + 3;
        else { d += 2 * (x - y) + 5; --y; }
    }
    return out;
}
