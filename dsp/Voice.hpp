#pragma once
#include "Matrix.hpp"
#include <cstdint>

namespace awakth {
constexpr float tau = 6.28318530718f;
constexpr int stride = 8;
struct Stereo {
    float l = 0, r = 0;
    Stereo &operator+=(Stereo s) {
        l += s.l;
        r += s.r;
        return *this;
    }
    Stereo operator*(float v) const { return {l * v, r * v}; }
};
inline float clip(float x) {
    if (x > 3)
        return 1;
    if (x < -3)
        return -1;
    return x * (27 + x * x) / (27 + 9 * x * x);
}
inline float randomBipolar(uint32_t &state) {
    state ^= state << 13;
    state ^= state >> 17;
    state ^= state << 5;
    return (state >> 8) * (1.f / 8388608.f) - 1;
}
// Piecewise polynomial around the jump. dt is the phase travelled in one sample.
inline float blep(float t, float dt) {
    if (t < dt) {
        float v = t / dt - 1;
        return -v * v;
    }
    if (t > 1 - dt) {
        float v = (t - 1) / dt + 1;
        return v * v;
    }
    return 0;
}
inline float saw(float t, float dt) {
    return 2 * t - 1 - blep(t, dt);
}
struct Envelope {
    enum Phase { Silent, Rise, Fall, Hold, End } phase = Silent;
    // A float can stop moving before reaching Hold at high sample rates.
    double value = 0, slope = 0, decay = 0, release = 0;
    float rate = 0, lastAttack = 0, lastDecay = 0, lastRelease = 0;
    void begin() { phase = Rise; }
    void stop() {
        if (phase != Silent && phase != End)
            phase = End;
    }
    void configure(const Patch &p, int i, float sr) {
        // Sustain moves independently. Recompute rates only when their inputs change.
        if (sr == rate && lastAttack == p[i] && lastDecay == p[i + 1] && lastRelease == p[i + 3])
            return;
        rate = sr;
        lastAttack = p[i];
        lastDecay = p[i + 1];
        lastRelease = p[i + 3];
        slope = 1.0 / (double(sr) * seconds(lastAttack));
        decay = -std::expm1(-5.0 / (double(sr) * seconds(lastDecay)));
        release = -std::expm1(-8.0 / (double(sr) * seconds(lastRelease)));
    }
    float tick(float sustain) {
        switch (phase) {
        case Rise:
            value += slope;
            if (value >= 1) {
                value = 1;
                phase = Fall;
            }
            break;
        case Fall:
            value += decay * (sustain - value);
            if (std::abs(value - sustain) < .0001f)
                phase = Hold;
            break;
        case Hold:
            value = sustain;
            break;
        case End:
            value -= release * value;
            if (value < .0001f) {
                phase = Silent;
                value = 0;
            }
            break;
        case Silent:
            break;
        }
        return value;
    }
};
struct Bank {
    struct Lane {
        float phase = 0, dt = 0, l = 0, r = 0, dl = 0, dr = 0;
        float p0 = 0, p1 = 0, p2 = 0;
    };
    std::array<Lane, 9> lanes{};
    int count = 0;
    float pulseWidth = .5f;
    uint32_t rng = 1;
    void start(uint32_t seed, bool reset) {
        rng = seed | 1;
        for (int n = 0; n < 9; ++n) {
            auto &v = lanes[n];
            v = {};
            v.phase = reset ? std::fmod(.618034f * n + .25f, 1.f) : .5f + .5f * randomBipolar(rng);
        }
    }
    void control(const Patch &p, int i, float note, float sr, float detuneMod, float widthMod,
                 float panMod, float pwm = 0) {
        pulseWidth = std::clamp(.5f + .45f * pwm, .05f, .95f);
        int n = int(p[i + Unison]);
        float detune = spread(std::clamp(p[i + Detune] + detuneMod, 0.f, 1.f));
        float width = std::clamp(p[i + Width] + widthMod, 0.f, 1.f);
        float blend = p[i + Blend];
        float hz = 440 * std::exp2((note - 69 + p[i + Tune] + p[i + Fine] * .01f) / 12);
        // Preserve the energy of the central lane (the inner pair in even stacks).
        int center = (n & 1) ? 1 : 2;
        float outer = blend * 1.35f;
        float norm =
            p[i + Gain] * p[i + Enabled] / std::sqrt(float(center) + (n - center) * outer * outer);
        count = n;
        for (int k = 0; k < n; ++k) {
            Lane &v = lanes[k];
            float d = n == 1 ? 0 : float(2 * k - n + 1) / (n - 1);
            float offset = d * (.75f + .25f * std::abs(d)) * detune;
            float ratio = hz * std::exp2(offset / 1200) / sr;
            // Alternate pair orientation so the right side isn't consistently sharp.
            float pan = std::clamp(
                p[i + Pan] + panMod + width * d * ((std::min(k, n - 1 - k) & 1) ? -1 : 1), -1.f, 1.f);
            float a = norm * (std::abs(2 * k - n + 1) < 2 ? 1 : outer) *
                      std::clamp((.49f - ratio) * 16, 0.f, 1.f);
            v.dt = std::min(ratio, .49f);
            v.dl = (std::sqrt(1 - pan) * a - v.l) / stride;
            v.dr = (std::sqrt(1 + pan) * a - v.r) / stride;
        }
    }
    Stereo next(int wave, float phaseMod = 0) {
        Stereo s;
        for (int k = 0; k < count; ++k) {
            auto &v = lanes[k];
            float t = v.phase, dt = v.dt, x;
            if (phaseMod != 0) {
                t += phaseMod;
                t -= std::floor(t);
            }
            switch (wave) {
            case 0:
                x = std::sin(t * tau) * .8f;
                break;
            case 1:
                x = 1 - 4 * std::abs(t - .5f);
                break;
            case 2: {
                float edge = t < pulseWidth ? t + (1 - pulseWidth) : t - pulseWidth;
                x = .63f *
                    ((t < pulseWidth ? 1 : -1) + blep(t, dt) - blep(edge, dt) - (2 * pulseWidth - 1));
                break;
            }
            case 3:
                x = randomBipolar(rng);
                break;
            case 5: {
                const float w = randomBipolar(rng);
                v.p0 = .99765f * v.p0 + w * .0990460f;
                v.p1 = .96300f * v.p1 + w * .2965164f;
                v.p2 = .57000f * v.p2 + w * 1.0526913f;
                x = (v.p0 + v.p1 + v.p2 + w * .1848f) * .24f;
                break;
            }
            default:
                x = saw(t, dt);
            }
            v.phase += dt;
            if (v.phase >= 1)
                v.phase -= 1;
            v.l += v.dl;
            v.r += v.dr;
            s.l += x * v.l;
            s.r += x * v.r;
        }
        return s;
    }
};

// The cutoff and drive follow the filter letter. Integrator history follows
// the signal path, so blending two sources never mixes their feedback state.
struct FilterSettings {
    int mode = 0;
    float g = 0, k = 0, a = 0, drive = 0;
    void configure(int type, float cutoff, float resonance, float sr) {
        mode = type;
        g = std::tan(.5f * tau * std::clamp(cutoff / sr, .0001f, .445f));
        k = 1.44f - 1.22f * std::clamp(resonance, 0.f, 1.f);
        a = 1 / (1 + g * (k + g));
    }
    bool cascaded() const { return mode == 0 || mode == 4; }
};

// Trapezoidal state-variable filter. The second stage runs only at 24 dB/octave.
struct Filter {
    struct Integrators {
        float z1 = 0, z2 = 0;
        float process(float x, const FilterSettings &f) {
            float band = f.a * (z1 + f.g * (x - z2)), low = z2 + f.g * band;
            z1 = 2 * band - z1;
            z2 = 2 * low - z2;
            return f.mode < 2    ? low
                   : f.mode == 2 ? band
                   : f.mode == 6 ? x - f.k * band
                                 : x - f.k * band - low;
        }
    };
    Integrators state[2][2]{};
    int mode = -1;
    Stereo process(Stereo s, const FilterSettings &f) {
        if (mode != f.mode) {
            *this = {};
            mode = f.mode;
        }
        auto channel = [&](float x, int ch) {
            const float d = f.drive;
            x += d * (clip(x * (1 + 3 * d)) - x);
            if (mode == 5)
                return x;
            float y = state[ch][0].process(x, f);
            if (f.cascaded())
                y = state[ch][1].process(y, f);
            return y;
        };
        return {channel(s.l, 0), channel(s.r, 1)};
    }
};

// Gains for A only, B only and A through B, for one source layer.
// A centered split is the original independent A and B signal path.
using FilterGains = std::array<float, 3>;
inline FilterGains filterGains(Routing routing, int source, float balance) {
    const float left = std::max(-balance, 0.f), right = std::max(balance, 0.f);
    switch (routing) {
    case Routing::Serial:
        return {left, right, 1.f - std::abs(balance)};
    case Routing::Parallel:
        return {.5f * (1 - balance), .5f * (1 + balance), 0};
    default:
        return source ? FilterGains{0, 1 - left, 0} : FilterGains{1 - right, 0, 0};
    }
}
struct FilterPaths {
    Filter paths[3];
    FilterGains gains{}, target{}, delta{};
    int remaining = -1;
    Routing mode = Routing::Split;
    void control(Routing next, int n, float balance, float sr) {
        const auto weights = filterGains(next, n, balance);
        if (remaining < 0) {
            gains = weights;
            remaining = 0;
        } else if (weights != target) {
            // A mode change fades from the actual current mix, including mid-fade reversals.
            // Balance is already smoothed by the engine. Interpolate voice modulation as well.
            remaining = next != mode ? int(sr * .008f) : std::max(remaining, stride);
            for (int i = 0; i < 3; ++i)
                delta[i] = (weights[i] - gains[i]) / remaining;
        }
        target = weights;
        mode = next;
    }
    Stereo process(Stereo s, int n, const FilterSettings &a, const FilterSettings &b) {
        if (remaining > 0) {
            for (int i = 0; i < 3; ++i)
                gains[i] += delta[i];
            if (--remaining == 0)
                gains = target;
        }
        if (!remaining && mode == Routing::Split) {
            paths[1 - n].mode = paths[2].mode = -1;
            return paths[n].process(s, n ? b : a) * gains[n];
        }
        const Stereo left = paths[0].process(s, a);
        Stereo result = left * gains[0];
        result += paths[1].process(s, b) * gains[1];
        if (mode == Routing::Serial || gains[2])
            result += paths[2].process(left, b) * gains[2];
        else
            paths[2].mode = -1;
        return result;
    }
};
struct Part {
    Bank groups[2];
    FilterSettings filter;
    FilterPaths paths;
    Envelope amp, env;
    float modLevel = 1, sustain = 0, filterSustain = 0, fm = 0;
    float liveCutoff = .8f, liveRes = .19f;
    bool active = false;
    void control(const Patch &p, int n, float note, float velocity, const mod::Frame &frame,
                 float sr) {
        auto offset = [&](mod::VoiceTarget t) { return frame.layer(n, t); };
        int base = osc(2 * n), i = layer(n);
        active = p[base + Enabled] > .0001f || p[base + OscSize + Enabled] > .0001f;
        sustain = p[i + Sustain];
        filterSustain = p[i + FSustain];
        fm = std::clamp(p[FmA + n] + frame.offset[mod::FmA + n], 0.f, 1.f);
        filter.drive = p[i + Drive];
        amp.configure(p, i + Attack, sr);
        env.configure(p, i + FAttack, sr);
        float octaves =
            env.value * p[i + Env] * 6 + (note - 60) * p[i + Track] / 12 + offset(mod::Cutoff) * 5;
        const float hz = frequency(p[i + Cutoff]) * std::exp2(octaves);
        liveCutoff = std::clamp(std::log2(std::max(hz, 20.f) / 20.f) / 9.965784f, 0.f, 1.f);
        liveRes = std::clamp(p[i + Resonance] + offset(mod::Resonance), 0.f, 1.f);
        filter.configure(int(p[i + Type]), hz, liveRes, sr);
        if (!active)
            return;
        for (int j = 0; j < 2; ++j) {
            int o = base + j * OscSize;
            if (p[o + Enabled] > .0001f) {
                const int k = 2 * n + j;
                groups[j].control(p, o,
                                  note + 12 * (offset(mod::Pitch) + frame.osc(k, mod::OscPitch)), sr,
                                  offset(mod::Detune) + frame.osc(k, mod::OscDetune),
                                  offset(mod::Width) + frame.osc(k, mod::OscWidth),
                                  offset(mod::Pan) + frame.osc(k, mod::OscPan),
                                  offset(mod::PulseWidth) + frame.osc(k, mod::OscPulse));
            }
        }
        modLevel = (1 - p[Velocity] * (1 - velocity)) * std::clamp(1 + offset(mod::Level), 0.f, 2.f);
    }
    Stereo tick(const Patch &p, int n, const FilterSettings &a, const FilterSettings &b) {
        int base = osc(2 * n);
        float level = amp.tick(sustain);
        env.tick(filterSustain);
        if (!active || amp.phase == Envelope::Silent)
            return {};
        Stereo s;
        const int o0 = base, o1 = base + OscSize;
        const bool e0 = p[o0 + Enabled] > .0001f, e1 = p[o1 + Enabled] > .0001f;
        Stereo modOsc;
        if (e1)
            modOsc = groups[1].next(int(p[o1 + Wave]));
        if (e0) {
            const float phaseMod = e1 && fm > 0 ? .35f * fm * (modOsc.l + modOsc.r) : 0.f;
            s += groups[0].next(int(p[o0 + Wave]), phaseMod);
        }
        if (e1)
            s += modOsc;
        return paths.process(s, n, a, b) * level * modLevel;
    }
};
struct Voice {
    Part parts[2];
    int note = -1, channel = 0;
    uint64_t serial = 0;
    float pitch = 0, velocity = 0;
    bool released = false;
    float noteRandom = 0, alternate = 1, ageSeconds = 0, releaseVelocity = 0;
    float liveBalance = 0;
    Stereo last{}, tail{};
    void start(const Patch &p, int key, int ch, float vel, uint64_t time, bool legato) {
        bool glide = note >= 0 && !released && p[Mode] > 0;
        if (!glide)
            pitch = float(key);
        note = key;
        channel = ch;
        velocity = vel;
        serial = time;
        uint32_t seed = 0x6cc21fu ^ uint32_t(time * 2654435761u);
        noteRandom = randomBipolar(seed);
        alternate = (time & 1) ? 1.f : -1.f;
        ageSeconds = releaseVelocity = 0;
        released = false;
        if (glide && legato)
            return;
        tail = last;
        for (int n = 0; n < 2; ++n) {
            auto &part = parts[n];
            part = {};
            part.amp.begin();
            part.env.begin();
            for (int j = 0; j < 2; ++j) {
                int index = 2 * n + j;
                part.groups[j].start(0x91a0c35bu + uint32_t(time * 7919 + index * 53239),
                                     p[osc(index) + Reset] > 0);
            }
        }
    }
    void stop() {
        released = true;
        for (auto &part : parts) {
            part.amp.stop();
            part.env.stop();
        }
    }
    void noteSources(mod::Inputs &in) const {
        in[mod::Velocity] = velocity;
        in[mod::InverseVelocity] = 1 - velocity;
        in[mod::Key] = (note - 60) / 60.f;
        in[mod::KeyPositive] = note / 127.f;
        in[mod::NoteGate] = released ? 0.f : 1.f;
        in[mod::NoteAge] = ageSeconds;
        in[mod::ReleaseVelocity] = releaseVelocity;
        in[mod::NoteRandom] = noteRandom;
        in[mod::Alternate] = alternate;
        for (int n = 0; n < 2; ++n) {
            in[mod::AmpA + n] = float(parts[n].amp.value);
            in[mod::FilterA + n] = float(parts[n].env.value);
        }
    }
    void control(const Patch &p, float sr, const mod::Matrix &matrix, mod::Inputs in) {
        if (p[Mode] > 0)
            pitch += (note - pitch) * std::min(1.f, 5 * stride / (sr * seconds(p[Glide])));
        else
            pitch = note;
        noteSources(in);
        ageSeconds = std::min(1.f, ageSeconds + stride / sr);
        Patch local = p;
        float balance = p[FilterBalance];
        for (int n = 0; n < 2; ++n) {
            in[mod::Amp] = in[mod::AmpA + n];
            in[mod::Filter] = in[mod::FilterA + n];
            const auto frame = matrix.evaluate(in);
            // One balance per note. Generic envelope sources follow A when present.
            if (n == 0 || !parts[0].active)
                balance = std::clamp(p[FilterBalance] + frame.offset[mod::FilterBalance], -1.f, 1.f);
            mod::applyLayer(local, n, frame);
            const float vibrato = frame.layer(n, mod::Vibrato) * in[mod::Lfo1];
            parts[n].control(local, n, pitch + in[mod::Bend] * p[BendRange] + vibrato * .6f, velocity,
                             frame, sr);
        }
        liveBalance = balance;
        for (int n = 0; n < 2; ++n)
            parts[n].paths.control(Routing(int(p[FilterRouting])), n, balance, sr);
    }
    Stereo tick(const Patch &p) {
        tail = tail * .96f;
        if (std::abs(tail.l) + std::abs(tail.r) < 1.e-10f)
            tail = {};
        last = tail;
        for (int n = 0; n < 2; ++n)
            last += parts[n].tick(p, n, parts[0].filter, parts[1].filter);
        // Keep held layers in sync and let the short voice-steal fade finish.
        if (released && tail.l == 0 && tail.r == 0 &&
            (!parts[0].active || parts[0].amp.phase == Envelope::Silent) &&
            (!parts[1].active || parts[1].amp.phase == Envelope::Silent))
            note = -1;
        return last;
    }
};
} // namespace awakth
