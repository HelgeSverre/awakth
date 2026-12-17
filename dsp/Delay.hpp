#pragma once

#include <algorithm>
#include <array>
#include <cmath>
#include <string>

namespace awakth::delay {
// Each row doubles the duration, from 1/64 through 1/1. The middle
// column is straight. Keep the eight original Delay Time positions.
struct Clock {
    int row, column;
    std::string label() const {
        const auto fraction =
            row <= 6 ? "1/" + std::to_string(1 << (6 - row)) : std::to_string(1 << (row - 6)) + "/1";
        return fraction + (column == 0 ? " T" : column == 2 ? " D" : "");
    }
};
inline constexpr Clock original[] = {{1, 1}, {2, 0}, {2, 1}, {3, 0}, {3, 1}, {3, 2}, {4, 1}, {5, 1}};
inline constexpr float scales[] = {.125f, .25f, .5f, 1, 2, 4, 8};
inline Clock clock(int division, int shift) {
    Clock c = original[division];
    c.row += shift;
    return c;
}
inline int closestBase(Clock requested) {
    int best = -1;
    for (int i = 0; i < int(std::size(original)); ++i) {
        if (original[i].column != requested.column)
            continue;
        if (best < 0 ||
            std::abs(requested.row - original[i].row) < std::abs(requested.row - original[best].row))
            best = i;
    }
    return best;
}

// Four clock steps per phrase, split into eight half-step positions.
// The sign selects the channel (positive left, negative right). The
// magnitudes are relative tap levels. Each phrase feeds back as one unit.
struct Pattern {
    const char *name;
    std::array<float, 8> taps;
};
inline constexpr Pattern patterns[] = {
    {"Ping Pong", {}},
    {"Offbeat", {0, 1, 0, 0, 0, -.84f, 0, 0}},
    {"Skip", {0, .94f, 0, -.48f, 0, 0, 0, -.76f}},
    {"Gallop", {0, .8f, -.48f, .62f, 0, -.8f, .48f, -.62f}},
    {"Tresillo", {0, 0, 1, 0, 0, -.76f, 0, .64f}},
    {"Crosswind", {.58f, 0, -.82f, 0, 0, .78f, -.44f, 0}},
    {"Answer", {0, 1, 0, 0, -.52f, .44f, 0, -.88f}},
    {"Doublet", {.52f, -.96f, 0, 0, -.52f, .96f, 0, 0}},
    {"Staircase", {0, .35f, 0, -.52f, 0, .75f, 0, -1}},
    {"Scatter", {-.38f, .8f, 0, .46f, -.68f, 0, 0, .54f}},
    {"Roll", {0, .92f, 0, -.65f, 0, .46f, -.38f, .32f}},
    {"Mirror", {.38f, -.62f, .85f, 0, -.85f, .62f, -.38f, 0}},
    {"Rush", {0, .76f, 0, -.46f, .4f, -.51f, .64f, -.8f}},
};
inline constexpr auto patternNames = [] {
    std::array<const char *, std::size(patterns)> names{};
    for (size_t i = 0; i < names.size(); ++i)
        names[i] = patterns[i].name;
    return names;
}();
inline auto levels(int pattern) {
    auto taps = patterns[pattern].taps;
    float energy = 0;
    for (float g : taps)
        energy += g * g;
    const float scale = 1 / std::sqrt(std::max(1.f, energy));
    for (auto &g : taps)
        g *= scale;
    return taps;
}
inline constexpr float maxSeconds = 3;
inline float classicOffset(float duration, float limit, float swing) {
    return std::min(.5f * duration * swing, limit - duration);
}
// Swing delays the odd steps by up to half a clock. Interpolate the
// half steps between their neighbours so the four-step cycle never drifts.
inline float position(int tap, float swing) {
    constexpr float offsets[] = {.25f, .5f, .25f, 0};
    return .5f * (tap + 1) + swing * offsets[tap % 4];
}
inline float firstStep(int pattern, float swing) {
    if (pattern == 0)
        return position(1, swing);
    for (int i = 0; i < 8; ++i)
        if (patterns[pattern].taps[i])
            return position(i, swing);
    return 1;
}
} // namespace awakth::delay
