// Computer Graphics 2, project 1, rewritten: remove vertical seams in place.
#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <limits>
#include <vector>

struct Image {
    int width = 0, height = 0;
    std::vector<std::uint8_t> rgb;                       // rows of width * 3 bytes
};

class SeamCarver {
public:
    explicit SeamCarver(Image im) : im_(std::move(im)), stride_(im_.width), w_(im_.width) {
        const auto n = static_cast<std::size_t>(stride_) * im_.height;
        grey_.resize(n); energy_.resize(n); cost_.resize(n); seam_.resize(im_.height);
        for (std::size_t i = 0; i < n; ++i)              // all three channels count, not just red
            grey_[i] = 0.299f * im_.rgb[3 * i] + 0.587f * im_.rgb[3 * i + 1] + 0.114f * im_.rgb[3 * i + 2];
        for (int y = 0; y < im_.height; ++y) for (int x = 0; x < w_; ++x) updateEnergy(x, y);
    }
    // Returns the energy of the seam it removed.
    float removeSeam() {
        const int h = im_.height;
        std::copy_n(&energy_[0], w_, &cost_[0]);
        for (int y = 1; y < h; ++y) {
            const float* up = &cost_[at(0, y - 1)]; const float* e = &energy_[at(0, y)]; float* c = &cost_[at(0, y)];
            c[0] = e[0] + std::min(up[0], up[std::min(1, w_ - 1)]);
            for (int x = 1; x < w_ - 1; ++x) c[x] = e[x] + std::min(std::min(up[x - 1], up[x]), up[x + 1]);
            if (w_ > 1) c[w_ - 1] = e[w_ - 1] + std::min(up[w_ - 2], up[w_ - 1]);
        }
        const float* last = &cost_[at(0, h - 1)];
        int x = static_cast<int>(std::min_element(last, last + w_) - last);
        const float total = last[x];
        for (int y = h - 1; y >= 0; --y) {
            if (y < h - 1) {
                const float* c = &cost_[at(0, y)];
                const int lo = std::max(0, x - 1), hi = std::min(w_ - 1, x + 1);
                x = static_cast<int>(std::min_element(c + lo, c + hi + 1) - c);
            }
            seam_[y] = x;
        }
        for (int y = 0; y < h; ++y) {                    // close the gap in each row
            const auto s = at(seam_[y], y), e = at(w_, y);
            std::copy(grey_.begin() + s + 1, grey_.begin() + e, grey_.begin() + s);
            std::copy(energy_.begin() + s + 1, energy_.begin() + e, energy_.begin() + s);
            std::copy(im_.rgb.begin() + 3 * (s + 1), im_.rgb.begin() + 3 * e, im_.rgb.begin() + 3 * s);
        }
        --w_;
        for (int y = 0; y < h; ++y)                      // only the pixels beside the seam changed
            for (int k = std::max(0, seam_[y] - 2); k <= std::min(w_ - 1, seam_[y] + 1); ++k) updateEnergy(k, y);
        return total;
    }
    [[nodiscard]] Image result() const {
        Image r{w_, im_.height, {}}; r.rgb.reserve(static_cast<std::size_t>(w_) * im_.height * 3);
        for (int y = 0; y < im_.height; ++y) r.rgb.insert(r.rgb.end(), im_.rgb.begin() + 3 * at(0, y), im_.rgb.begin() + 3 * at(w_, y));
        return r;
    }
private:
    [[nodiscard]] std::ptrdiff_t at(int x, int y) const { return static_cast<std::ptrdiff_t>(y) * stride_ + x; }
    void updateEnergy(int x, int y) {
        const auto g = [&](int u, int v) { return grey_[at(std::clamp(u, 0, w_ - 1), std::clamp(v, 0, im_.height - 1))]; };
        const float c = g(x, y);
        energy_[at(x, y)] = std::abs(c - g(x, y - 1)) + std::abs(c - g(x, y + 1)) + std::abs(c - g(x - 1, y)) + std::abs(c - g(x + 1, y));
    }
    Image im_; int stride_, w_;
    std::vector<float> grey_, energy_, cost_; std::vector<int> seam_;
};
