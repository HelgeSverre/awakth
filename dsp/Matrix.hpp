#pragma once
#include "Parameters.hpp"

namespace awakth::mod {
// Selectors and amounts are shared by all voices. Compile just the connected rows
// once per control tick. Modulation never writes back to the host's base patch.
struct Frame {
    std::array<float, RouteDepth> offset{};
    float layer(int n, VoiceTarget t) const { return offset[t] + offset[layerBase(n) + t]; }
    float osc(int n, OscTarget t) const { return offset[oscBase(n) + t]; }
};
struct Matrix {
    struct Link {
        int row, source, target;
        float depth;
    };
    std::array<Link, routes> links{};
    int count = 0;
    bool global = false, depths = false;
    void read(const Patch &p) {
        count = 0;
        global = depths = false;
        for (int row = 0; row < routes; ++row) {
            const int i = route(row);
            if (p[i] == Off)
                continue;
            const int target = int(p[i + 1]);
            links[count++] = {row, int(p[i]), target, p[i + 2]};
            if (target >= RouteDepth)
                depths = true;
            else if (target >= Saturation)
                global = true;
        }
    }
    // Compute depth offsets from base amounts, then mix ordinary destinations.
    // This makes row order irrelevant and prevents recursive gain loops.
    Frame evaluate(const Inputs &in, bool shared = false) const {
        Frame out;
        std::array<float, routes> amount{};
        if (depths)
            for (int i = 0; i < count; ++i) {
                const auto &r = links[i];
                if (r.target >= RouteDepth)
                    amount[r.target - RouteDepth] += in[r.source] * r.depth;
            }
        for (int i = 0; i < count; ++i) {
            const auto &r = links[i];
            if (r.target >= RouteDepth || shared != (r.target >= Saturation))
                continue;
            const float depth = depths ? std::clamp(r.depth + amount[r.row], -1.f, 1.f) : r.depth;
            out.offset[r.target] += in[r.source] * depth;
        }
        return out;
    }
};
inline void adjust(Patch &p, int id, float delta) {
    if (delta != 0)
        p[id] = specs[id].clamp(p[id] + delta);
}
// Apply continuous voice controls in their native parameter domains.
// Pitch, vibrato, cutoff and stereo offsets are combined in the oscillator/filter.
inline void applyLayer(Patch &p, int n, const Frame &frame) {
    const int i = awakth::layer(n);
    adjust(p, i + awakth::Drive, frame.layer(n, Drive));
    adjust(p, i + Env, frame.layer(n, EnvAmount));
    adjust(p, i + Track, frame.layer(n, KeyTrack));
    for (int j = 0; j < 8; ++j)
        adjust(p, i + Attack + j, frame.layer(n, VoiceTarget(AmpAttack + j)));
    for (int k = 2 * n; k < 2 * n + 2; ++k) {
        const int o = awakth::osc(k);
        adjust(p, o + awakth::Fine, 50 * (frame.layer(n, Fine) + frame.osc(k, OscFine)));
        adjust(p, o + Gain, frame.osc(k, OscLevel));
        adjust(p, o + awakth::Blend, frame.layer(n, Blend) + frame.osc(k, OscBlend));
    }
}
inline constexpr int sharedParameters[] = {Distortion,
                                           awakth::Tone,
                                           awakth::Phaser,
                                           awakth::PhaserRate,
                                           awakth::Chorus,
                                           awakth::ChorusRate,
                                           awakth::Bass,
                                           awakth::Treble,
                                           Echo,
                                           -1,
                                           awakth::Feedback,
                                           Damp,
                                           awakth::Reverb,
                                           Tail,
                                           Air,
                                           Comp,
                                           awakth::Master,
                                           lfo(0) + 1,
                                           lfo(0) + 2,
                                           lfo(1) + 1,
                                           lfo(1) + 2,
                                           awakth::Glide,
                                           awakth::Velocity,
                                           Gate,
                                           Trance};
static_assert(std::size(sharedParameters) == RouteDepth - Saturation);
// Slew the shared offsets separately from parameter smoothing. Delay time
// and synced LFO rates are ratios, so their menu selections never jump.
struct Shared {
    std::array<float, RouteDepth - Saturation> smooth{};
    float delayScale = 1, syncScale[2]{1, 1};
    void apply(Patch &p, const Frame &frame, float alpha) {
        for (int j = 0; j < RouteDepth - Saturation; ++j) {
            auto &v = smooth[j];
            const float target = std::clamp(frame.offset[Saturation + j], -1.f, 1.f);
            v += alpha * (target - v);
            if (std::abs(target - v) < .00001f)
                v = target;
            const int id = sharedParameters[j];
            if (id >= 0)
                adjust(p, id,
                       v * ((id == awakth::Bass || id == awakth::Treble || id == awakth::Master)
                                ? 12.f
                                : 1.f));
        }
        delayScale = std::exp2(smooth[DelayTime - Saturation] * 2);
        for (int n = 0; n < 2; ++n)
            syncScale[n] = std::exp2(smooth[Rate1 + 2 * n - Saturation] * 4);
    }
};
} // namespace awakth::mod
