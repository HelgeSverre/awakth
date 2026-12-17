#pragma once
#include "Effects.hpp"
#include <complex>

namespace awakth::plots {
using Complex = std::complex<float>;
inline Complex delay(float hz, float sr) {
    return std::polar(1.f, -tau * hz / sr);
}
inline Complex low(Complex z, float coefficient) {
    return coefficient / (1.f - (1.f - coefficient) * z);
}
inline float decibels(float amplitude) {
    return 20.f * std::log10(std::max(1.e-6f, amplitude));
}
inline float frequencyAt(float x, float sr) {
    return 20.f * std::pow(std::min(20000.f, .49f * sr) / 20.f, x);
}
// Evaluate the same trapezoidal state-variable stages used by Filter.
// This is the small-signal response at the base cutoff, before the envelopes.
inline float filterDb(const FilterSettings &f, float hz, float sr) {
    if (f.mode == 5)
        return 0;
    const float x = std::tan(.5f * tau * std::min(hz / sr, .499f)) / f.g;
    const float numerator = f.mode < 2    ? 1.f
                            : f.mode == 2 ? x
                            : f.mode == 6 ? std::abs(1 - x * x)
                                          : x * x;
    const float magnitude = numerator / std::hypot(1 - x * x, x * f.k);
    return decibels(f.cascaded() ? magnitude * magnitude : magnitude);
}

// Evaluate the actual one-pole shelves and four cascaded all-pass sections
// on the unit circle. Both displays have a logarithmic frequency axis.
struct Equalizer {
    float sr, bass, treble, lowGain, highGain;
    Equalizer(const Patch &p, float rate)
        : sr(rate), bass(fx::bassPole(rate)), treble(fx::treblePole(rate)),
          lowGain(std::exp2(p[Bass] / 6.0206f) - 1), highGain(std::exp2(p[Treble] / 6.0206f) - 1) {}
    float db(float x) const {
        const auto z = delay(frequencyAt(x, sr), sr);
        return decibels(std::abs(1.f + lowGain * low(z, bass) + highGain * (1.f - low(z, treble))));
    }
};
inline float phaserDb(float x, float sr, float pole, float mix) {
    const auto z = delay(frequencyAt(x, sr), sr);
    const auto stage = (z - pole) / (1.f - pole * z);
    const auto pair = stage * stage;
    return decibels(std::abs(1.f + .5f * mix * (pair * pair - 1.f)));
}
inline float compressed(float input, float amount) {
    return input / std::sqrt(1 + fx::reduction(input, amount));
}

// A private, lower-rate impulse probe keeps the editor independent of the
// playing voices. Use the wet signal after the direct impulse at sample zero.
struct Room {
    static constexpr int bins = 192;
    std::array<Stereo, bins> peaks{};
    float decay = -1, air = -1;
    Rack probe;
    void update(const Patch &p) {
        if (decay == p[Tail] && air == p[Air])
            return;
        if (decay < 0)
            probe.prepare(12000);
        decay = p[Tail];
        air = p[Air];
        Patch q{};
        q[Reverb] = 1;
        q[Tail] = decay;
        q[Air] = air;
        probe.reset();
        probe.control(q);
        probe.process({.1f, .1f}, q, 6000);
        // 192 bins of 75 samples span the first 1.2 seconds.
        for (auto &bin : peaks) {
            bin = {};
            for (int n = 0; n < 75; ++n) {
                const auto s = probe.process({}, q, 6000);
                bin.l = std::max(bin.l, std::abs(s.l));
                bin.r = std::max(bin.r, std::abs(s.r));
            }
        }
    }
};
} // namespace awakth::plots
