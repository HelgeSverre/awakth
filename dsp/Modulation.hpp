#pragma once
#include <array>
#include <string>

namespace awakth::mod {
constexpr int routes = 16;
// The original factory programs and saved sessions use the first 9 source
// and 8 destination indices. New choices follow them.
enum Source {
    Off,
    Lfo1,
    Lfo2,
    Wheel,
    Velocity,
    Key,
    Amp,
    Filter,
    Pressure,
    Bend,
    ReleaseVelocity,
    NoteGate,
    NoteRandom,
    Alternate,
    KeyPositive,
    InverseVelocity,
    NoteAge,
    AmpA,
    AmpB,
    FilterA,
    FilterB,
    Lfo1Positive,
    Lfo2Positive,
    StepValue,
    StepGate,
    StepRamp,
    StepPosition,
    Macro1,
    Macro2,
    Macro3,
    Macro4,
    Constant,
    PolyPressure,
    Breath,
    Foot,
    Expression,
    Pedal,
    Timbre,
    Balance,
    Volume,
    SourceCount
};
inline constexpr const char *sources[] = {
    "Off",         "LFO 1",        "LFO 2",         "Wheel",        "Velocity",    "Key",
    "Amp Env",     "Filter Env",   "Pressure",      "Pitch Bend",   "Release Vel", "Note Gate",
    "Note Random", "Alternate",    "Key 0-1",       "Inv Velocity", "Note Age",    "Amp Env A",
    "Amp Env B",   "Filter Env A", "Filter Env B",  "LFO 1 +",      "LFO 2 +",     "Step Value",
    "Step Gate",   "Step Ramp",    "Step Position", "Macro 1",      "Macro 2",     "Macro 3",
    "Macro 4",     "Constant",     "Poly Pressure", "Breath CC2",   "Foot CC4",    "Expression CC11",
    "Pedal CC64",  "Timbre CC74",  "Pan CC10",      "Volume CC7"};
static_assert(std::size(sources) == SourceCount);
using Inputs = std::array<float, SourceCount>;

enum VoiceTarget {
    Cutoff,
    Pitch,
    Level,
    Pan,
    Detune,
    Width,
    Resonance,
    Vibrato,
    Blend,
    Fine,
    PulseWidth,
    Drive,
    EnvAmount,
    KeyTrack,
    AmpAttack,
    AmpDecay,
    AmpSustain,
    AmpRelease,
    FilterAttack,
    FilterDecay,
    FilterSustain,
    FilterRelease,
    VoiceCount
};
inline constexpr const char *voiceLabels[] = {
    "Cutoff",        "Pitch",        "Level",          "Pan",           "Detune",      "Width",
    "Resonance",     "Vibrato",      "Blend",          "Fine",          "Pulse Width", "Drive",
    "Env Amount",    "Key Track",    "Amp Attack",     "Amp Decay",     "Amp Sustain", "Amp Release",
    "Filter Attack", "Filter Decay", "Filter Sustain", "Filter Release"};
static_assert(std::size(voiceLabels) == VoiceCount);
constexpr int layerBase(int n) {
    return (n + 1) * VoiceCount;
}

enum OscTarget {
    OscPitch,
    OscFine,
    OscLevel,
    OscPan,
    OscDetune,
    OscBlend,
    OscWidth,
    OscPulse,
    OscCount
};
inline constexpr const char *oscLabels[] = {"Pitch",  "Fine",  "Level", "Pan",
                                            "Detune", "Blend", "Width", "Pulse Width"};
static_assert(std::size(oscLabels) == OscCount);
constexpr int oscBase(int n) {
    return 3 * VoiceCount + n * OscCount;
}

enum GlobalTarget {
    Saturation = oscBase(4),
    Tone,
    Phaser,
    PhaserRate,
    Chorus,
    ChorusRate,
    Bass,
    Treble,
    Delay,
    DelayTime,
    Feedback,
    Damping,
    Reverb,
    Decay,
    Brightness,
    Compression,
    Master,
    Rate1,
    Depth1,
    Rate2,
    Depth2,
    Glide,
    Sensitivity,
    GateTime,
    GateMix,
    RouteDepth,
    // Keep the published 16 depth slots in place.
    FilterBalance = RouteDepth + routes,
    FmA,
    FmB,
    TargetCount
};
constexpr bool depthTarget(int id) {
    return id >= RouteDepth && id < RouteDepth + routes;
}
constexpr bool sharedTarget(int id) {
    return id >= Saturation && id < RouteDepth;
}
inline constexpr const char *globalLabels[] = {
    "Saturation",  "Drive Tone", "Phaser Mix",    "Phaser Rate",  "Chorus Mix",
    "Chorus Rate", "Bass",       "Treble",        "Delay Mix",    "Delay Time",
    "Feedback",    "Damping",    "Reverb Mix",    "Reverb Decay", "Brightness",
    "Compression", "Master",     "LFO 1 Rate",    "LFO 1 Depth",  "LFO 2 Rate",
    "LFO 2 Depth", "Glide",      "Velocity Sens", "Gate Time",    "Gate Mix"};
static_assert(std::size(globalLabels) == RouteDepth - Saturation);

// Built once, before the processor runs. Keep the strings alive for the host's enumeration.
inline const auto labels = [] {
    std::array<std::string, TargetCount> result;
    for (int n = 0; n < 3; ++n)
        for (int j = 0; j < VoiceCount; ++j)
            result[n * VoiceCount + j] = std::string(n == 0   ? ""
                                                     : n == 1 ? "A "
                                                              : "B ") +
                                         voiceLabels[j];
    for (int n = 0; n < 4; ++n)
        for (int j = 0; j < OscCount; ++j)
            result[oscBase(n) + j] =
                std::string(n < 2 ? "A" : "B") + (n % 2 ? "2 " : "1 ") + oscLabels[j];
    for (int j = Saturation; j < RouteDepth; ++j)
        result[j] = globalLabels[j - Saturation];
    for (int n = 0; n < routes; ++n)
        result[RouteDepth + n] = "Mod " + std::to_string(n + 1) + " Depth";
    result[FilterBalance] = "Filter Balance";
    result[FmA] = "A FM Depth";
    result[FmB] = "B FM Depth";
    return result;
}();
inline const auto destinations = [] {
    std::array<const char *, TargetCount> result{};
    for (int i = 0; i < TargetCount; ++i)
        result[i] = labels[i].c_str();
    return result;
}();
} // namespace awakth::mod
