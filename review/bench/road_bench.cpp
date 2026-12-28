// Runs the 2011 road code and the rewrite on the same terrain and the same curve.
#include "decals.h"
#include "spline.h"
#include "../modern/road.hpp"
#include <chrono>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <random>
static TriMesh convert(Mesh& m, bool uv) {
    TriMesh r; for (unsigned i = 0; i < m.getNumberOfPoints(); i++) { Vector3 p = m.getPoint(i); r.points.push_back({p.x, p.y, p.z, uv ? p.uCoordinates.first : 0, uv ? p.uCoordinates.second : 0}); }
    for (unsigned i = 0; i < m.getNumberOfTriangles(); i++) { Triangle t = m.getTriangle(i); r.triangles.push_back({(unsigned)t.v[0], (unsigned)t.v[1], (unsigned)t.v[2]}); } return r;
}
template <class F> static double ms(F&& f) { auto a = std::chrono::steady_clock::now(); f(); return std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - a).count(); }
int main(int, char** v) {
    std::ofstream null("/dev/null"); auto* keep = std::cout.rdbuf(null.rdbuf());
    Mesh terrain; terrain.loadUsingParser(v[1]);
    Splines s; const float c[][2] = {{-150, -100}, {-60, -190}, {40, -170}, {90, -40}}; Vector3* k = 0; for (auto& p : c) k = s.addPoint(Vector3(p[0], 0, p[1]));
    s.addPoint(*k); s.addPoint(Vector3(60, 0, 190)); s.addPoint(Vector3(-80, 0, 120));
    Mesh* curve = s.createMesh(0.1, 5.0);
    const TriMesh T = convert(terrain, false), C = convert(*curve, true);
    std::mt19937 g(1); std::uniform_real_distribution<double> u(0, 1); int hitOld = 0, hitNew = 0; const int N = 20000;
    for (int i = 0; i < N; i++) {      // random points that are inside a triangle by construction
        const unsigned t = g() % T.triangles.size(); double a = u(g), b = u(g); if (a + b > 1) { a = 1 - a; b = 1 - b; }
        const auto q = road_detail::corners(T, t); Vertex p; p.x = q[0].x + a * (q[1].x - q[0].x) + b * (q[2].x - q[0].x); p.z = q[0].z + a * (q[1].z - q[0].z) + b * (q[2].z - q[0].z);
        hitOld += pointInsideTriangle2D(&terrain, t, Vector3(p.x, 0, p.z));
        using road_detail::side; hitNew += side(q[0], q[1], p) >= 0 && side(q[1], q[2], p) >= 0 && side(q[2], q[0], p) >= 0;
    }
    Mesh* old = 0; const double to = ms([&] { old = meshAgainstMesh(&terrain, curve); }); TriMesh now; double tn = 1e9; for (int i = 0; i < 5; i++) tn = std::min(tn, ms([&] { now = drape(C, T); }));
    std::cout.rdbuf(keep); const double full = areaFromAbove(now); const TriMesh O = convert(*old, true);
    std::printf("terrain %zu triangles, road %zu triangles\n", T.triangles.size(), C.triangles.size());
    std::printf("points recognised as inside: 2011 %.1f%%   now %.1f%%\n", 100. * hitOld / N, 100. * hitNew / N);
    std::printf("2011: %zu triangles, %.1f%% of the road covered, %.1f ms\n", O.triangles.size(), 100 * areaFromAbove(O) / full, to);
    double lo = 1e9, hi = -1e9, lo2 = 1e9, hi2 = -1e9; for (auto& q : O.points) { lo = std::min(lo, q.v); hi = std::max(hi, q.v); } for (auto& q : now.points) { lo2 = std::min(lo2, q.v); hi2 = std::max(hi2, q.v); }
    std::printf("texture v (should be 0 to 1): 2011 %.2f to %.2f   now %.2f to %.2f\n", lo, hi, lo2, hi2);
    std::printf("now : %zu triangles, the reference, %.2f ms\n", now.triangles.size(), tn);
}
