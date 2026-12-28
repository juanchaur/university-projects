// Runs the 2010 seam carving and the rewrite on the same photo.
#include "Imagen.h"
#include "../modern/seam_carving.hpp"
#include <Magick++.h>
#include <chrono>
#include <cstdio>
#include <string>
int main(int, char** v) {
    const int seams = std::stoi(v[2]); Imagen R = lee(v[1], 0), G = lee(v[1], 1), B = lee(v[1], 2);
    Image im{R.cols(), R.fils(), {}}; for (int y = 0; y < R.fils(); y++) for (int x = 0; x < R.cols(); x++) for (Imagen* c : {&R, &G, &B}) im.rgb.push_back((*c)(y, x));
    auto t0 = std::chrono::steady_clock::now(); long ties = 0, rows = 0;
    for (int i = 0; i < seams; i++) {                    // the same calls as main() in mainprueba.cpp
        Imagen& e = R.gradiente(); e.gradienteAcumulado(); std::vector<int> s = e.calculaCamino();
        for (int y = e.fils() - 2; y >= 0; y--) { int m = s[e.fils() - 2 - y]; if (m > 0 && m < e.cols() - 1) { rows++; float l = e(y, m - 1), c = e(y, m), r = e(y, m + 1); ties += l == r && l < c; } }
        Imagen &a = R.eliminaCamino(s), &b = G.eliminaCamino(s), &c = B.eliminaCamino(s); R = a; G = b; B = c; delete &a; delete &b; delete &c; delete &e;
    }
    auto t1 = std::chrono::steady_clock::now(); SeamCarver sc(im); for (int i = 0; i < seams; i++) sc.removeSeam(); auto t2 = std::chrono::steady_clock::now();
    const double a = std::chrono::duration<double, std::milli>(t1 - t0).count(), b = std::chrono::duration<double, std::milli>(t2 - t1).count();
    std::printf("%dx%d, %d seams: 2010 %.0f ms   now %.0f ms   (%.1fx)\nrows where the old tie-break took a worse pixel: %ld of %ld\n", im.width, im.height, seams, a, b, a / b, ties, rows);
    escribe((char*)"old.png", R, G, B); const Image o = sc.result(); Magick::Blob blob(o.rgb.data(), o.rgb.size()); Magick::Image out; out.size(Magick::Geometry(o.width, o.height)); out.depth(8); out.magick("RGB"); out.read(blob); out.magick("PNG"); out.write("new.png");
}
