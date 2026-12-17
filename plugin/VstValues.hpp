#pragma once
#include "Parameters.hpp"
#include <iomanip>
#include <locale>
#include <sstream>

namespace awakth::vst {
// Only the VST3 plain-value and text interfaces use physical units. Keep DSP
// values, state symbols and the host's normalized automation scale unchanged.
inline bool detune(int id) {
    return id < osc(4) && id % OscSize == Detune;
}
inline const char *unit(int id) {
    if (detune(id))
        return "ct";
    switch (specs[id].unit) {
    case Unit::Percent:
        return "%";
    case Unit::Seconds:
    case Unit::Milliseconds:
        return "ms";
    case Unit::Frequency:
    case Unit::Rate:
        return "Hz";
    case Unit::Db:
        return "dB";
    case Unit::BPM:
        return "BPM";
    case Unit::Cents:
        return "ct";
    case Unit::Integer:
        return "";
    }
    return "";
}
inline double plain(int id, float v) {
    if (detune(id))
        return spread(v);
    switch (specs[id].unit) {
    case Unit::Percent:
        return 100. * v;
    case Unit::Seconds:
        return seconds(v) * 1000.f;
    case Unit::Frequency:
        return v == 1 ? 20000. : frequency(v);
    case Unit::Rate:
        return hertz(v);
    default:
        return v;
    }
}
inline double normalized(int id, double value) {
    const auto &s = specs[id];
    if (!std::isfinite(value))
        return s.norm(s.def);
    value = std::clamp(value, plain(id, s.lo), plain(id, s.hi));
    if (detune(id))
        return std::sqrt(value / 72.);
    switch (s.unit) {
    case Unit::Percent:
        return s.norm(float(value / 100));
    case Unit::Seconds:
        return timeFromMs(float(value));
    case Unit::Frequency:
        return std::clamp(std::log2(value / 20.) / 9.965784, 0., 1.);
    case Unit::Rate:
        return std::clamp(std::log2(value / .05) / 9., 0., 1.);
    default:
        return s.norm(s.clamp(float(value)));
    }
}
inline std::string format(int id, float v) {
    std::ostringstream stream;
    stream.imbue(std::locale::classic());
    stream << std::fixed << std::setprecision(4) << plain(id, v);
    std::string text = stream.str();
    text.erase(text.find_last_not_of('0') + 1);
    if (text.back() == '.')
        text.pop_back();
    return text;
}
// Labels are resolved by DPF first. Accept numbers in the published unit
// and the alternate units used on compact editor readouts.
inline bool parse(int id, std::string text, double &out) {
    if (specs[id].options)
        return false;
    for (char &c : text) {
        if (c == ',')
            c = '.';
        if (c >= 'A' && c <= 'Z')
            c += 'a' - 'A';
    }
    std::istringstream stream(text);
    stream.imbue(std::locale::classic());
    double value;
    if (!(stream >> value) || !std::isfinite(value))
        return false;
    std::string suffix, junk;
    stream >> suffix;
    if (stream >> junk)
        return false;
    std::string expected = unit(id);
    for (char &c : expected)
        if (c >= 'A' && c <= 'Z')
            c += 'a' - 'A';
    if ((expected == "ms" && suffix == "s") || (expected == "hz" && suffix == "khz"))
        value *= 1000;
    else if (!suffix.empty() && suffix != expected)
        return false;
    if (!std::isfinite(value))
        return false;
    out = normalized(id, value);
    return true;
}
} // namespace awakth::vst
