#pragma once
#include "Parameters.hpp"

namespace awakth {
// Conservative time to fall below -80 dB. Echo feeds the room, so the two
// decay times add. Include the longest supported beat if the transport is unknown.
template <class Parameter> float tailSeconds(Parameter value, float bpm) {
    const float tempo = std::isfinite(bpm) && bpm > 0 ? std::clamp(bpm, 40.f, 400.f) : 40.f;
    // The host sees the base patch. Include possible modulation during a tail
    // even if an effect is dry at key-up or another route drives its depth.
    std::array<bool, mod::routes> modulatedDepth{};
    for (int n = 0; n < mod::routes; ++n) {
        const int i = route(n);
        const int target = int(value(i + 1));
        if (value(i) != mod::Off && mod::depthTarget(target))
            modulatedDepth[target - mod::RouteDepth] = true;
    }
    std::array<float, mod::TargetCount> increase{};
    for (int n = 0; n < mod::routes; ++n) {
        const int i = route(n), source = int(value(i)), target = int(value(i + 1));
        if (source == mod::Off || mod::depthTarget(target))
            continue;
        // Macros range from 0 to 1, including hardware input and automation.
        const bool fixedMacro = source >= mod::Macro1 && source <= mod::Macro4 && !modulatedDepth[n];
        const float depth = fixedMacro ? std::max(0.f, value(i + 2)) : 1.f;
        increase[target] = std::min(1.f, increase[target] + depth);
    }
    auto upper = [&](int id, int target) { return specs[id].clamp(value(id) + increase[target]); };
    float release = 0;
    for (int n : {0, 1}) {
        if (value(osc(2 * n) + Enabled) || value(osc(2 * n + 1) + Enabled)) {
            const float offset =
                increase[mod::AmpRelease] + increase[mod::layerBase(n) + mod::AmpRelease];
            release = std::max(release, seconds(std::min(1.f, value(layer(n) + Release) + offset)));
        }
    }
    auto repeats = [](float feedback) {
        if (feedback <= 0)
            return 1.f;
        return 1.f + std::ceil(std::log(.0001f) / std::log(std::min(feedback, .96f)));
    };
    float length = 1.16f * release + .04f;
    if (upper(Echo, mod::Delay) > 0) {
        const float step =
            std::min(delay::maxSeconds, delayBeats(value(Division), value(DelayShift)) * 60 / tempo *
                                            std::exp2(2 * increase[mod::DelayTime]));
        const float count = repeats(upper(Feedback, mod::Feedback));
        length += value(DelayPattern) ? count * 4 * step
                                      : count * step + delay::classicOffset(step, delay::maxSeconds,
                                                                            value(DelaySwing));
    }
    if (upper(Reverb, mod::Reverb) > 0)
        length += value(PreDelay) * .001f + .048f * repeats(.46f + .497f * upper(Tail, mod::Decay));
    return length;
}
} // namespace awakth
