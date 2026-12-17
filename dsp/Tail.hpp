#pragma once
#include "Parameters.hpp"

namespace awakth {
// Conservative time to fall below -80 dB. Echo feeds the room, so the two
// decay times add. Include the longest supported beat if the transport is unknown.
template <class Parameter> float tailSeconds(Parameter value, float bpm) {
    const float tempo = std::isfinite(bpm) && bpm > 0 ? std::clamp(bpm, 40.f, 400.f) : 40.f;
    // The host sees the base patch. Include possible modulation during a tail
    // even if an effect is dry at key-up or another route drives its depth.
    std::array<bool, mod::TargetCount> connected{};
    for (int n = 0; n < mod::routes; ++n) {
        const int i = route(n);
        if (value(i) != mod::Off)
            connected[int(value(i + 1))] = true;
    }
    float release = 0;
    for (int n : {0, 1}) {
        if (value(osc(2 * n) + Enabled) || value(osc(2 * n + 1) + Enabled)) {
            bool varying =
                connected[mod::AmpRelease] || connected[mod::layerBase(n) + mod::AmpRelease];
            release = std::max(release, seconds(varying ? 1.f : value(layer(n) + Release)));
        }
    }
    auto repeats = [](float feedback) {
        if (feedback <= 0)
            return 1.f;
        return 1.f + std::ceil(std::log(.0001f) / std::log(std::min(feedback, .96f)));
    };
    float length = 1.16f * release + .04f;
    if (value(Echo) > 0 || connected[mod::Delay]) {
        const float step =
            std::min(delay::maxSeconds, delayBeats(value(Division), value(DelayShift)) * 60 / tempo *
                                            (connected[mod::DelayTime] ? 4 : 1));
        const float count = repeats(connected[mod::Feedback] ? specs[Feedback].hi : value(Feedback));
        length += value(DelayPattern) ? count * 4 * step
                                      : count * step + delay::classicOffset(step, delay::maxSeconds,
                                                                            value(DelaySwing));
    }
    if (value(Reverb) > 0 || connected[mod::Reverb])
        length += value(PreDelay) * .001f +
                  .048f * repeats(.46f + .497f * (connected[mod::Decay] ? 1.f : value(Tail)));
    return length;
}
} // namespace awakth
