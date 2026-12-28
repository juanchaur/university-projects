// Computational Geometry, project 3, rewritten: lay a flat road mesh on a terrain.
// Every road triangle is clipped (seen from above) by the terrain triangles under it.
#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <vector>

struct Vertex { double x = 0, y = 0, z = 0, u = 0, v = 0; };
struct TriMesh { std::vector<Vertex> points; std::vector<std::array<std::uint32_t, 3>> triangles; };

namespace road_detail {
// Twice the signed area. The sign says on which side of a->b the point lies, so no
// comparison of areas and no epsilon are needed.
[[nodiscard]] inline double side(const Vertex& a, const Vertex& b, const Vertex& p) {
    return (b.x - a.x) * (p.z - a.z) - (b.z - a.z) * (p.x - a.x);
}
[[nodiscard]] inline Vertex mix(const Vertex& a, const Vertex& b, double t) {
    return {std::lerp(a.x, b.x, t), std::lerp(a.y, b.y, t), std::lerp(a.z, b.z, t), std::lerp(a.u, b.u, t), std::lerp(a.v, b.v, t)};
}
using Tri = std::array<Vertex, 3>;
[[nodiscard]] inline Tri corners(const TriMesh& m, std::size_t i) {
    const auto& t = m.triangles[i]; Tri r{m.points[t[0]], m.points[t[1]], m.points[t[2]]};
    if (side(r[0], r[1], r[2]) < 0) std::swap(r[1], r[2]);
    return r;
}
// Finds the terrain triangles near a road triangle without looking at all of them.
class Grid {
public:
    explicit Grid(const TriMesh& m) {
        x0_ = z0_ = 1e300; double x1 = -1e300, z1 = -1e300;
        for (const auto& p : m.points) { x0_ = std::min(x0_, p.x); z0_ = std::min(z0_, p.z); x1 = std::max(x1, p.x); z1 = std::max(z1, p.z); }
        n_ = std::clamp(static_cast<int>(std::sqrt(m.triangles.size() / 2.0)), 1, 1024);
        sx_ = n_ / std::max(x1 - x0_, 1e-12); sz_ = n_ / std::max(z1 - z0_, 1e-12);
        cells_.resize(static_cast<std::size_t>(n_) * n_); seen_.assign(m.triangles.size(), 0);
        for (std::uint32_t i = 0; i < m.triangles.size(); ++i) visit(corners(m, i), [&](auto& c) { c.push_back(i); });
    }
    template <class F> void near(const Tri& t, F&& f) {
        ++stamp_;
        visit(t, [&](const auto& c) { for (auto i : c) if (seen_[i] != stamp_) { seen_[i] = stamp_; f(i); } });
    }
private:
    template <class F> void visit(const Tri& t, F&& f) {
        const auto [ax, bx] = std::minmax({t[0].x, t[1].x, t[2].x}); const auto [az, bz] = std::minmax({t[0].z, t[1].z, t[2].z});
        const auto c = [&](double v) { return std::clamp(static_cast<int>(std::floor(v)), 0, n_ - 1); };
        for (int z = c((az - z0_) * sz_); z <= c((bz - z0_) * sz_); ++z) for (int x = c((ax - x0_) * sx_); x <= c((bx - x0_) * sx_); ++x) f(cells_[static_cast<std::size_t>(z) * n_ + x]);
    }
    double x0_, z0_, sx_, sz_; int n_; std::uint32_t stamp_ = 0;
    std::vector<std::vector<std::uint32_t>> cells_; std::vector<std::uint32_t> seen_;
};
}  // namespace road_detail

[[nodiscard]] inline TriMesh drape(const TriMesh& road, const TriMesh& terrain) {
    using namespace road_detail;
    TriMesh out; Grid grid(terrain); std::vector<Vertex> poly, next;
    for (std::size_t r = 0; r < road.triangles.size(); ++r) {
        const Tri rt = corners(road, r);
        grid.near(rt, [&](std::uint32_t ti) {
            const Tri tt = corners(terrain, ti); const double area = side(tt[0], tt[1], tt[2]);
            if (area <= 0) return;                                     // vertical triangle: nothing from above
            poly.assign(rt.begin(), rt.end());
            for (int e = 0; e < 3 && !poly.empty(); ++e) {             // Sutherland-Hodgman clipping
                const Vertex &a = tt[e], &b = tt[(e + 1) % 3]; next.clear();
                for (std::size_t i = 0; i < poly.size(); ++i) {
                    const Vertex &p = poly[i], &q = poly[(i + 1) % poly.size()]; const double dp = side(a, b, p), dq = side(a, b, q);
                    if (dp >= 0) next.push_back(p);                    // texture coordinates come along for free
                    if ((dp > 0 && dq < 0) || (dp < 0 && dq > 0)) next.push_back(mix(p, q, dp / (dp - dq)));
                }
                poly.swap(next);
            }
            if (poly.size() < 3) return;
            const auto first = static_cast<std::uint32_t>(out.points.size());
            for (Vertex p : poly) {                                    // height from the terrain
                const double w0 = side(tt[1], tt[2], p) / area, w1 = side(tt[2], tt[0], p) / area;
                p.y = w0 * tt[0].y + w1 * tt[1].y + (1 - w0 - w1) * tt[2].y; out.points.push_back(p);
            }
            for (std::uint32_t i = 1; i + 1 < poly.size(); ++i)        // the piece is convex: a fan is enough
                if (side(poly[0], poly[i], poly[i + 1]) > 0) out.triangles.push_back({first, first + i, first + i + 1});
        });
    }
    return out;
}
[[nodiscard]] inline double areaFromAbove(const TriMesh& m) {
    double a = 0; for (std::size_t i = 0; i < m.triangles.size(); ++i) { const auto t = road_detail::corners(m, i); a += road_detail::side(t[0], t[1], t[2]) / 2; } return a;
}
