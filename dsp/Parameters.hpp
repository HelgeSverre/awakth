#pragma once
#include "Delay.hpp"
#include "Modulation.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <string>

namespace awakth {
// Hosts store the numeric indices. Append new parameters after the existing banks.
enum Osc { Enabled, Wave, Unison, Tune, Fine, Detune, Blend, Width, Pan, Gain, Reset, OscSize };
enum Layer {
    Type,
    Cutoff,
    Resonance,
    Drive,
    Env,
    Track,
    Attack,
    Decay,
    Sustain,
    Release,
    FAttack,
    FDecay,
    FSustain,
    FRelease,
    LayerSize
};
constexpr int osc(int n) {
    return n * OscSize;
}
constexpr int layer(int n) {
    return osc(4) + n * LayerSize;
}
constexpr int lfo(int n) {
    return layer(2) + n * 4;
}
constexpr int originalRoutes = 6;
constexpr int firstRoute = lfo(2);
enum Id {
    Master = firstRoute + 3 * originalRoutes,
    Mode,
    Glide,
    Bend,
    Wheel,
    BendRange,
    Velocity,
    Polyphony,
    Arp,
    Rate,
    Gate,
    Octaves,
    Length,
    Trance,
    Tempo,
    Distortion,
    Tone,
    Phaser,
    PhaserRate,
    Chorus,
    ChorusRate,
    Bass,
    Treble,
    Echo,
    Division,
    Feedback,
    Damp,
    Reverb,
    Tail,
    Air,
    Comp,
    Step,
    MoreRoutes = Step + 16,
    Macro = MoreRoutes + (mod::routes - originalRoutes) * 3,
    DelayShift = Macro + 4,
    DelayPattern,
    DelaySwing,
    FilterRouting,
    FilterBalance,
    PreDelay,
    Lfo1Retrig,
    Lfo2Retrig,
    FmA,
    FmB,
    Count
};
enum class Routing { Split, Parallel, Serial };
inline constexpr const char *routings[] = {"Split", "Parallel", "Serial"};
constexpr int route(int n) {
    return n < originalRoutes ? firstRoute + n * 3 : MoreRoutes + (n - originalRoutes) * 3;
}
using Patch = std::array<float, Count>;
inline constexpr const char *waves[] = {"Sine", "Triangle", "Pulse", "Noise", "Saw", "Pink"};
inline constexpr const char *filters[] = {"LP 24", "LP 12",  "BP 12",   "HP 12",
                                          "HP 24", "Bypass", "Notch 12"};
inline constexpr const char *shapes[] = {"Sine", "Triangle", "Ramp", "Square", "Random"};
inline constexpr const char *lfoModes[] = {"Free", "Retrig"};
inline constexpr const char *modes[] = {"Poly", "Mono", "Legato"};
inline constexpr const char *arps[] = {"Off", "Up", "Down", "Up + Down", "Random", "Chord"};
inline constexpr const char *divisions[] = {"1/32", "1/16 T", "1/16", "1/8 T",
                                            "1/8",  "1/8 D",  "1/4",  "1/2"};
inline constexpr float beats[] = {.125f, 1.f / 6, .25f, 1.f / 3, .5f, .75f, 1, 2};
inline constexpr const char *delayScales[] = {"1/8x", "1/4x", "1/2x", "1x", "2x", "4x", "8x"};
inline float delayBeats(float division, float shift) {
    return beats[std::clamp(int(std::round(division)), 0, 7)] *
           delay::scales[std::clamp(3 + int(std::round(shift)), 0, 6)];
}
inline constexpr const char *switches[] = {"Off", "On"};
inline constexpr const char *phases[] = {"Drift", "Reset"};
inline constexpr const char *syncs[] = {"Free", "1/16", "1/8", "1/4", "1/2", "1 bar", "2 bars"};
inline constexpr float periods[] = {0, .25f, .5f, 1, 2, 4, 8};
inline constexpr const char *names[] = {"A1", "A2", "B1", "B2"};

enum class Unit { Percent, Integer, Seconds, Frequency, Rate, Cents, Db, BPM, Milliseconds };
struct Spec {
    std::string name, symbol;
    float def, lo, hi;
    Unit unit;
    const char *const *options;
    bool integer() const { return unit == Unit::Integer; }
    float clamp(float v) const {
        v = std::isfinite(v) ? std::clamp(v, lo, hi) : def;
        return integer() ? std::round(v) : v;
    }
    float norm(float v) const { return (v - lo) / (hi - lo); }
    float value(float t) const { return clamp(lo + t * (hi - lo)); }
};
inline float seconds(float x) {
    return .001f * std::exp2(13 * x);
}
inline float timeFromMs(float ms) {
    return std::log2(std::clamp(ms, 1.f, 8192.f)) / 13.f;
}
inline float frequency(float x) {
    return 20 * std::exp2(9.965784f * x);
}
inline float hertz(float x) {
    return .05f * std::exp2(9 * x);
}
inline float spread(float x) {
    return 72 * x * x;
}

inline auto makeSpecs() {
    using U = Unit;
    std::array<Spec, Count> bank;
    auto put = [&](int id, std::string name, float def, float lo = 0, float hi = 1,
                   Unit unit = U::Percent, const char *const *opts = nullptr) {
        auto symbol = name;
        for (char &c : symbol)
            c = c == ' ' ? '_' : c >= 'A' && c <= 'Z' ? c + 32 : c;
        bank[id] = {name, symbol, def, lo, hi, unit, opts};
    };
    for (int n = 0; n < 4; ++n) {
        const int i = osc(n);
        const std::string s = std::string(names[n]) + " ";
        put(i + Enabled, s + "Power", n == 0, 0, 1, U::Integer, switches);
        put(i + Wave, n ? s + "Waveform" : "Waveform", 4, 0, 5, U::Integer, waves);
        put(i + Unison, s + "Voices", n ? 5 : 7, 1, 9, U::Integer);
        put(i + Tune, s + "Semitones", n == 1 ? 12 : n == 2 ? -12 : 0, -36, 36, U::Integer);
        put(i + Fine, s + "Fine", 0, -50, 50, U::Cents);
        put(i + Detune, n ? s + "Detune" : "Detune", .51f);
        put(i + Blend, n ? s + "Blend" : "Mix", .69f);
        put(i + Width, s + "Width", .89f);
        put(i + Pan, s + "Pan", 0, -1, 1);
        put(i + Gain, s + "Level", n ? .39f : .84f);
        put(i + Reset, s + "Phase", 0, 0, 1, U::Integer, phases);
    }
    for (int n = 0; n < 2; ++n) {
        int i = layer(n);
        std::string s = n ? "B " : "";
        put(i + Type, s + "Filter Type", 0, 0, 6, U::Integer, filters);
        put(i + Cutoff, s + "Cutoff", n ? .64f : .80f, 0, 1, U::Frequency);
        put(i + Resonance, s + "Resonance", .19f);
        put(i + Drive, s + "Drive", .14f);
        put(i + Env, s + "Filter Env Amount", .21f);
        put(i + Track, s + "Key Track", .28f);
        put(i + Attack, s + "Amp Attack", .18f, 0, 1, U::Seconds);
        put(i + Decay, s + "Amp Decay", .62f, 0, 1, U::Seconds);
        put(i + Sustain, s + "Amp Sustain", .85f);
        put(i + Release, s + "Amp Release", .63f, 0, 1, U::Seconds);
        put(i + FAttack, s + "Filter Attack", .12f, 0, 1, U::Seconds);
        put(i + FDecay, s + "Filter Decay", .62f, 0, 1, U::Seconds);
        put(i + FSustain, s + "Filter Sustain", .28f);
        put(i + FRelease, s + "Filter Release", .62f, 0, 1, U::Seconds);
        i = lfo(n);
        s = n ? "LFO 2 " : "LFO 1 ";
        put(i, s + "Shape", 0, 0, 4, U::Integer, shapes);
        put(i + 1, s + "Rate", n ? .37f : .74f, 0, 1, U::Rate);
        put(i + 2, s + "Depth", .75f);
        put(i + 3, s + "Sync", 0, 0, 6, U::Integer, syncs);
    }
    for (int n = 0; n < mod::routes; ++n) {
        std::string s = "Mod " + std::to_string(n + 1) + " ";
        put(route(n), s + "Source", n == 0 ? 3 : 0, 0, mod::SourceCount - 1, U::Integer,
            mod::sources);
        put(route(n) + 1, s + "Target", n == 0 ? 7 : 0, 0, mod::TargetCount - 1, U::Integer,
            mod::destinations.data());
        put(route(n) + 2, s + "Depth", n == 0 ? .52f : 0, -1, 1);
    }
    for (int n = 0; n < 4; ++n)
        put(Macro + n, "Macro " + std::to_string(n + 1), 0);
    put(Master, "Master", -5, -48, 6, U::Db);
    put(Mode, "Voice Mode", 0, 0, 2, U::Integer, modes);
    put(Glide, "Glide", .38f, 0, 1, U::Seconds);
    put(Bend, "Pitch Wheel", 0, -1, 1);
    put(Wheel, "Mod Wheel", 0);
    put(BendRange, "Pitch Bend Range", 2, 1, 24, U::Integer);
    put(Velocity, "Velocity Sensitivity", .55f);
    put(Polyphony, "Polyphony", 16, 1, 16, U::Integer);
    put(Arp, "Arpeggiator", 0, 0, 5, U::Integer, arps);
    put(Rate, "Arp Rate", 2, 0, 7, U::Integer, divisions);
    put(Gate, "Note Gate", .68f);
    put(Octaves, "Octaves", 1, 1, 4, U::Integer);
    put(Length, "Pattern Length", 16, 1, 16, U::Integer);
    put(Trance, "Trance Gate", 0);
    put(Tempo, "Internal Tempo", 138, 40, 240, U::BPM);
    put(Distortion, "Saturation", 0);
    put(Tone, "Distortion Tone", .62f);
    put(Phaser, "Phaser", 0);
    put(PhaserRate, "Phaser Rate", .33f, 0, 1, U::Rate);
    put(Chorus, "Chorus", .13f);
    put(ChorusRate, "Chorus Rate", .31f, 0, 1, U::Rate);
    put(Bass, "Bass", 0, -12, 12, U::Db);
    put(Treble, "Treble", 1, -12, 12, U::Db);
    put(Echo, "Delay", .19f);
    put(Division, "Delay Time", 5, 0, 7, U::Integer, divisions);
    put(DelayShift, "Delay Scale", 0, -3, 3, U::Integer, delayScales);
    put(DelayPattern, "Delay Pattern", 0, 0, delay::patternNames.size() - 1, U::Integer,
        delay::patternNames.data());
    put(DelaySwing, "Delay Swing", 0);
    put(FilterRouting, "Filter Routing", 0, 0, 2, U::Integer, routings);
    put(FilterBalance, "Filter Balance", 0, -1, 1);
    put(PreDelay, "Reverb Pre-Delay", 0, 0, 120, U::Milliseconds);
    put(Lfo1Retrig, "LFO 1 Mode", 0, 0, 1, U::Integer, lfoModes);
    put(Lfo2Retrig, "LFO 2 Mode", 0, 0, 1, U::Integer, lfoModes);
    put(FmA, "A FM Depth", 0);
    put(FmB, "B FM Depth", 0);
    put(Feedback, "Feedback", .39f, 0, .92f);
    put(Damp, "Delay Damping", .33f);
    put(Reverb, "Reverb", .21f);
    put(Tail, "Reverb Decay", .62f);
    put(Air, "Reverb Brightness", .63f);
    put(Comp, "Compression", .12f);
    for (int n = 0; n < 16; ++n)
        put(Step + n, "Step " + std::to_string(n + 1), n % 4 == 0 ? 1.f : n % 2 ? .55f : .81f);
    return bank;
}
inline const auto specs = makeSpecs();
inline Patch initial() {
    Patch p{};
    for (int i = 0; i < Count; ++i)
        p[i] = specs[i].def;
    return p;
}
inline std::string display(int id, float value) {
    const auto &s = specs[id];
    float v = s.clamp(value);
    if (s.options)
        return s.options[int(v - s.lo)];
    char buf[32];
    if (id < osc(4) && id % OscSize == Detune)
        std::snprintf(buf, sizeof(buf), "%.1f ct", spread(v));
    else
        switch (s.unit) {
        case Unit::Percent:
            std::snprintf(buf, sizeof(buf), "%.0f%%", v * 100);
            break;
        case Unit::Integer:
            std::snprintf(buf, sizeof(buf), "%d", int(v));
            break;
        case Unit::Db:
            std::snprintf(buf, sizeof(buf), "%+.1f dB", v);
            break;
        case Unit::BPM:
            std::snprintf(buf, sizeof(buf), "%.0f", v);
            break;
        case Unit::Milliseconds:
            std::snprintf(buf, sizeof(buf), "%.0f ms", v);
            break;
        case Unit::Cents:
            std::snprintf(buf, sizeof(buf), "%+.1f ct", v);
            break;
        case Unit::Rate:
            std::snprintf(buf, sizeof(buf), "%.2f Hz", hertz(v));
            break;
        case Unit::Frequency:
            if (frequency(v) >= 1000)
                std::snprintf(buf, sizeof(buf), "%.2f kHz", frequency(v) / 1000);
            else
                std::snprintf(buf, sizeof(buf), "%.0f Hz", frequency(v));
            break;
        case Unit::Seconds: {
            const float time = seconds(v);
            if (time >= 1)
                std::snprintf(buf, sizeof(buf), "%.2f s", time);
            else
                std::snprintf(buf, sizeof(buf), time < .01f ? "%.1f ms" : "%.0f ms", time * 1000);
            break;
        }
        }
    return buf;
}
} // namespace awakth
