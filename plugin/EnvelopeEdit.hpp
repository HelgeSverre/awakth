#pragma once
#include "Parameters.hpp"

namespace awakth {
// Entry uses milliseconds even when the readout switches to seconds.
struct EnvelopeEdit {
    int id = -1;
    std::string text;
    bool invalid = false;
    bool level() const { return specs[id].unit == Unit::Percent; }
    void append(char c) {
        if (text.size() == 7)
            return;
        if (c == '.' || c == ',') {
            if (text.find('.') != std::string::npos)
                return;
            c = '.';
        } else if (c < '0' || c > '9')
            return;
        text += c;
        invalid = false;
    }
    bool parse(float &value) const {
        if (id < 0 || text.empty() || text.size() > 7 || text == ".")
            return false;
        // Only digits and a single decimal point. Avoid depending on the host locale.
        int digits = 0, scale = 1;
        bool decimal = false;
        for (char c : text) {
            if (c == '.' && !decimal) {
                decimal = true;
                continue;
            }
            if (c < '0' || c > '9')
                return false;
            digits = digits * 10 + (c - '0');
            if (decimal)
                scale *= 10;
        }
        const float number = float(digits) / scale;
        if (level() ? number > 100 : number < 1 || number > 8192)
            return false;
        value = level() ? number / 100.f : timeFromMs(number);
        return true;
    }
};

inline std::string envelopeDetail(int id, float value) {
    char buf[32];
    if (specs[id].unit == Unit::Percent)
        std::snprintf(buf, sizeof(buf), "%.2f%%", value * 100);
    else
        std::snprintf(buf, sizeof(buf), "%.2f ms", seconds(value) * 1000);
    return buf;
}

inline float nudgeTime(float value, float delta) {
    const float ms = seconds(value) * 1000;
    // Stepping down from exactly 10 ms or 1 s uses the smaller step below it.
    const float boundary = std::round(ms * 1000) / 1000 + (delta < 0 ? -.001f : 0.f);
    const float step = boundary < 10 ? .1f : boundary < 1000 ? 1.f : 10.f;
    return timeFromMs(ms + step * delta);
}
} // namespace awakth
