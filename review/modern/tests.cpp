// Small tests for the rewritten versions. Each one checks something the old code got wrong.
#include "bspline.hpp"
#include "raster.hpp"
#include "road.hpp"
#include "seam_carving.hpp"
#include <cstdio>
#include <random>
#include <set>
static int bad = 0;
#define CHECK(c) do { if (!(c)) { ++bad; std::printf("FAILED line %d: %s\n", __LINE__, #c); } } while (0)
int main() {
    for (int x = -7; x <= 7; ++x) for (int y = -7; y <= 7; ++y) {
        const auto l = line({0, 0}, {x, y});
        CHECK(l.front() == (Pixel{0, 0}) && l.back() == (Pixel{x, y}));
        CHECK(l.size() == static_cast<std::size_t>(std::max(std::abs(x), std::abs(y)) + 1));
        for (std::size_t i = 1; i < l.size(); ++i) CHECK(std::max(std::abs(l[i].x - l[i-1].x), std::abs(l[i].y - l[i-1].y)) == 1);
    }
    for (int r = 0; r < 60; ++r) { const auto c = circle({3, 4}, r); CHECK(std::set<Pixel>(c.begin(), c.end()).size() == c.size());
        for (auto p : c) CHECK(std::abs(std::hypot(p.x - 3, p.y - 4) - r) < 1); }
    const std::vector<Vec3> cp{{0,0,0},{10,10,0},{20,0,0},{30,10,0},{40,0,0}};
    CHECK(std::abs(bspline(cp, 1).x - 30) < 1e-9); CHECK(std::abs(bspline(cp, 0).x - 10) < 1e-9);
    CHECK(std::abs(bspline(cp, .5 - 1e-9).y - bspline(cp, .5 + 1e-9).y) < 1e-6);
    std::mt19937 g(1); Image im{40, 30, std::vector<std::uint8_t>(40 * 30 * 3)}; for (auto& b : im.rgb) b = static_cast<std::uint8_t>(g());
    SeamCarver s(im), t(im); s.removeSeam(); s.removeSeam();           // incremental energy must equal a fresh start
    t.removeSeam(); SeamCarver fresh(t.result()); fresh.removeSeam(); CHECK(s.result().rgb == fresh.result().rgb); CHECK(s.result().width == 38);
    TriMesh terrain, road; std::uniform_real_distribution<double> h(0, 50);
    for (int z = 0; z <= 50; ++z) for (int x = 0; x <= 50; ++x) terrain.points.push_back({x * 10. - 250, h(g), z * 10. - 250, 0, 0});
    for (std::uint32_t z = 0; z < 50; ++z) for (std::uint32_t x = 0; x < 50; ++x) { const std::uint32_t i = z * 51 + x; terrain.triangles.push_back({i, i + 1, i + 51}); terrain.triangles.push_back({i + 1, i + 52, i + 51}); }
    for (double a : {0.0, 0.3, 0.785398, 1.2}) {                       // any direction: the road must be covered exactly
        road = {}; const double c = std::cos(a), q = std::sin(a);
        for (int i = 0; i <= 40; ++i) for (int k : {-1, 1}) road.points.push_back({(i * 10 - 200) * c - k * 5 * q, 0, (i * 10 - 200) * q + k * 5 * c, (k + 1) / 2., double(i)});
        for (std::uint32_t i = 0; i < 40; ++i) { road.triangles.push_back({2*i, 2*i+1, 2*i+2}); road.triangles.push_back({2*i+1, 2*i+3, 2*i+2}); }
        const TriMesh d = drape(road, terrain); CHECK(std::abs(areaFromAbove(d) - 4000) < 1e-6);
        for (const auto& p : d.points) CHECK(p.y >= -1e-9 && p.y <= 50 + 1e-9 && p.u >= -1e-9 && p.u <= 1 + 1e-9);
    }
    std::puts(bad ? "Some tests failed" : "All tests passed"); return bad != 0;
}
