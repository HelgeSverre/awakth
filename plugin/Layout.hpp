#pragma once
#include <algorithm>
#include <array>
namespace awakth {
struct Rect {
    float x, y, w, h;
    bool has(float a, float b) const { return a >= x && b >= y && a < x + w && b < y + h; }
    float cx() const { return x + w * .5f; }
    float cy() const { return y + h * .5f; }
    Rect inset(float d) const { return {x + d, y + d, w - 2 * d, h - 2 * d}; }
};
constexpr float W = 1200, H = 744;
// Menu rows are 29 px. 24 of them fit the window when a list opens upward.
constexpr int menuRows = 24;
inline bool black(int n) {
    return (0x54a >> (n % 12)) & 1;
}
inline Rect keyRect(int n) {
    constexpr int where[] = {0, 1, 1, 2, 2, 3, 4, 4, 5, 5, 6, 6};
    constexpr float width = 1029.f / 21;
    float x = 156 + (where[n % 12] + 7 * (n / 12)) * width;
    if (black(n))
        return {x - 14, 598, 28, 84};
    return {x, 598, width - 1, 133};
}
inline int keyAt(float x, float y) {
    for (bool b : {true, false})
        for (int i = 0; i < 36; ++i)
            if (black(i) == b && keyRect(i).has(x, y))
                return i;
    return -1;
}
// Keep each handle reachable at zero time and at either sustain limit.
// Time is plotted in the same logarithmic units as its parameter. The
// untimed hold takes some of the space freed by shorter attacks and decays.
struct EnvelopePlot {
    static constexpr float width = 226, height = 97, margin = 12;
    static constexpr float rise = height - 2 * margin;
    static constexpr float travel = (width - 2 * margin - 6 - 24 - 28 - 24) / 3;
    // The diagram only has 40 px per stage. Use a longer relative drag for the 13 octaves.
    static constexpr float timeDrag = 160, valueDrag = 320;
    struct Point {
        float x, y;
        Rect hit() const { return {x - 12, y - 12, 24, 24}; }
    };
    Point origin, attack, decay, sustain, release;
    EnvelopePlot(float x, float y, float a, float d, float s, float r, bool compact = false) {
        const float dx = compact ? 143.f / width : 1.f;
        const float dy = compact ? 61.f / height : 1.f;
        origin = {x + dx * margin, y + dy * (margin + rise)};
        attack = {origin.x + dx * (6 + a * travel), y + dy * margin};
        decay = {attack.x + dx * (24 + d * travel), origin.y - dy * s * rise};
        sustain = {decay.x + dx * (28 + (2 - a - d) * travel * .5f), decay.y};
        release = {sustain.x + dx * (24 + r * travel), origin.y};
    }
};
enum class Kind {
    Knob,
    Slider,
    Bar,
    Choice,
    Button,
    Nudge,
    FilterHandle,
    FilterLink,
    GateOnly,
    Tab,
    Keybed,
    Program,
    Prev,
    Next,
    Value,
    TimeHandle,
    LevelHandle,
    EqHandle,
    EnvelopeValue,
    Item,
    Wheel
};
struct Hit {
    Rect box{};
    Kind kind = Kind::Keybed;
    int id = -1;
    int option = 0;
};
} // namespace awakth
