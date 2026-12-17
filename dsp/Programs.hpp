#pragma once
#include "Parameters.hpp"
namespace awakth {
struct Program {
    const char *name;
    const char *kind; // Selects the program's group in the menu (plugin/ProgramMenu.hpp).
    Patch patch;
};
inline auto makePrograms() {
    std::array<Program, 47> result{};
    int count = 0;
    Patch p = initial();
    auto add = [&](const char *name, const char *kind) { result[count++] = {name, kind, p}; };
    // Start from an earlier program's sound.
    auto from = [&](const std::string &name) {
        p = initial();
        for (int i = 0; i < count; ++i)
            if (name == result[i].name)
                p = result[i].patch;
    };
    auto amp = [&](int n, float a, float d, float s, float r) {
        int i = layer(n);
        p[i + Attack] = a;
        p[i + Decay] = d;
        p[i + Sustain] = s;
        p[i + Release] = r;
    };
    auto contour = [&](int n, float a, float d, float s, float r) {
        int i = layer(n);
        p[i + FAttack] = a;
        p[i + FDecay] = d;
        p[i + FSustain] = s;
        p[i + FRelease] = r;
    };
    auto dry = [&] { p[Chorus] = p[Echo] = p[Reverb] = 0; };
    // Indices into `sources` and `destinations`. Every patch gives the mod wheel a job.
    enum { FromLfo2 = 2, FromWheel, FromVelocity, FromAmpEnv = 6, FromFilterEnv, FromPressure };
    enum { ToCutoff, ToPitch, ToPan = 3, ToDetune, ToResonance = 6, ToVibrato };
    auto mod = [&](int n, int source, int target, float depth) {
        p[route(n)] = float(source);
        p[route(n) + 1] = float(target);
        p[route(n) + 2] = depth;
    };
    struct MacroRoute {
        int target;
        float depth;
    };
    // Keep the performance controls together in the final four matrix rows.
    auto macro = [&](int source, MacroRoute assignment) {
        mod(mod::routes - 4 + source - mod::Macro1, source, assignment.target, assignment.depth);
    };
    auto macros = [&](MacroRoute tone, MacroRoute motion, MacroRoute shape, MacroRoute space) {
        macro(mod::Macro1, tone);
        macro(mod::Macro2, motion);
        macro(mod::Macro3, shape);
        macro(mod::Macro4, space);
    };
    constexpr int filterA = mod::layerBase(0), filterB = mod::layerBase(1);
    // Leads keep the default wheel vibrato and thicken the stack as it rises.
    mod(1, FromWheel, ToDetune, .2f);
    macros({mod::Cutoff, .23f}, {mod::Detune, .21f}, {mod::AmpRelease, .12f}, {mod::Delay, .26f});
    add("First Light", "Lead");
    p[osc(1) + Enabled] = 1;
    p[osc(1) + Gain] = .32f;
    p[osc(1) + Detune] = .42f;
    p[osc(2) + Enabled] = 1;
    p[osc(2) + Gain] = .48f;
    p[osc(2) + Width] = .25f;
    p[layer(0) + Sustain] = 1;
    p[layer(0) + Cutoff] = .91f;
    p[Echo] = .27f;
    p[Reverb] = .28f;
    macros({mod::Resonance, .33f}, {mod::Detune, .22f}, {mod::AmpRelease, .12f}, {mod::Delay, .25f});
    add("Northern Line", "Lead");
    p[Mode] = 2;
    p[Glide] = .47f;
    p[osc(1) + Tune] = 7;
    p[osc(1) + Wave] = 2;
    p[Distortion] = .34f;
    p[layer(0) + Resonance] = .48f;
    p[layer(0) + Env] = .46f;
    p[layer(0) + Cutoff] = .6f;
    // Serial LP24 into resonant BP12 adds an aggressive formant scream while keeping low-mid punch.
    p[FilterRouting] = 2;
    p[FilterBalance] = -.35f;
    p[layer(1) + Type] = 2;
    p[layer(1) + Cutoff] = .64f;
    p[layer(1) + Resonance] = .46f;
    p[layer(1) + Drive] = .26f;
    p[layer(1) + Env] = .35f;
    mod(1, FromWheel, ToCutoff, .12f);
    mod(2, FromWheel, awakth::mod::FilterBalance, .45f);
    macros({mod::FilterBalance, .55f}, {mod::Glide, .23f}, {mod::AmpRelease, .12f},
           {mod::Delay, .25f});
    add("Overcurrent", "Hard lead");
    p = initial();
    p[osc(0) + Reset] = 1;
    p[osc(0) + Detune] = .41f;
    p[layer(0) + Cutoff] = .396f;
    p[layer(0) + Env] = .74f;
    p[layer(0) + FDecay] = .54f;
    p[layer(0) + FSustain] = .04f;
    p[layer(0) + Sustain] = .12f;
    p[layer(0) + Release] = .51f;
    p[Echo] = .32f;
    p[Feedback] = .49f;
    mod(0, FromWheel, ToCutoff, .2f);
    mod(1, FromVelocity, ToCutoff, .06f);
    macros({mod::Cutoff, .26f}, {mod::Detune, .22f}, {mod::AmpDecay, .12f}, {mod::Delay, .24f});
    add("Afterimage", "Pluck");
    p[osc(1) + Enabled] = 1;
    p[osc(1) + Wave] = 0;
    p[osc(1) + Tune] = 19;
    p[osc(1) + Gain] = .56f;
    p[FmA] = .22f;
    p[layer(0) + Resonance] = .36f;
    p[DelayPattern] = 5;
    p[Reverb] = .4f;
    p[PreDelay] = 35;
    macros({mod::FmA, .26f}, {mod::Detune, .18f}, {mod::AmpDecay, .13f}, {mod::Reverb, .24f});
    add("Ice Bell", "Pluck");
    p[FmA] = 0;
    p[Arp] = 3;
    p[Octaves] = 2;
    p[Rate] = 2;
    p[Step + 5] = p[Step + 12] = 0;
    p[Echo] = .21f;
    p[DelayPattern] = 3;
    p[DelaySwing] = .2f;
    p[PreDelay] = 25;
    macros({mod::Cutoff, .24f}, {mod::Detune, .20f}, {mod::GateTime, .24f}, {mod::Delay, .24f});
    add("Slipstream", "Arp");
    p = initial();
    p[osc(1) + Enabled] = p[osc(2) + Enabled] = p[osc(3) + Enabled] = 1;
    p[osc(3) + Tune] = 7;
    p[osc(3) + Wave] = 1;
    p[osc(1) + Gain] = .26f;
    for (int n = 0; n < 2; ++n) {
        int i = layer(n);
        p[i + Attack] = .76f;
        p[i + Release] = .85f;
        p[i + FAttack] = .83f;
        p[i + Cutoff] = .55f;
        p[i + Env] = .32f;
    }
    p[Reverb] = .48f;
    p[Tail] = .8f;
    p[Chorus] = .31f;
    mod(0, FromWheel, ToCutoff, .25f);
    mod(1, FromLfo2, ToCutoff, .21f);
    macros({mod::Cutoff, .26f}, {mod::RouteDepth + 1, .31f}, {mod::AmpAttack, -.15f},
           {mod::Reverb, .26f});
    add("Polar Drift", "Pad");
    p[Trance] = .95f;
    p[Step + 2] = p[Step + 6] = p[Step + 11] = p[Step + 14] = 0;
    p[layer(0) + Attack] = .42f;
    p[Phaser] = .31f;
    p[Reverb] = .24f;
    macros({mod::Cutoff, .24f}, {mod::GateMix, -.75f}, {mod::GateTime, .25f}, {mod::Delay, .26f});
    add("Night Ferry", "Gate");

    // Breakdown supersaw: nine-voice stacks an octave apart over a filtered sub-octave.
    p = initial();
    p[osc(0) + Unison] = 9;
    p[osc(0) + Detune] = .58f;
    p[osc(0) + Blend] = .74f;
    p[osc(0) + Width] = 1;
    p[osc(0) + Gain] = .7f;
    p[osc(1) + Enabled] = 1;
    p[osc(1) + Unison] = 9;
    p[osc(1) + Fine] = 4;
    p[osc(1) + Detune] = .5f;
    p[osc(1) + Gain] = .34f;
    p[osc(2) + Enabled] = 1;
    p[osc(2) + Detune] = .3f;
    p[osc(2) + Width] = .3f;
    p[osc(2) + Gain] = .3f;
    p[layer(0) + Cutoff] = .66f;
    p[layer(0) + Resonance] = .22f;
    p[layer(0) + Drive] = .1f;
    p[layer(0) + Env] = .18f;
    p[layer(0) + Track] = .3f;
    amp(0, .66f, .8f, 1, .84f);
    contour(0, .78f, .85f, .5f, .84f);
    p[layer(1) + Cutoff] = .56f;
    p[layer(1) + Resonance] = .1f;
    p[layer(1) + Env] = .1f;
    amp(1, .7f, .8f, 1, .84f);
    mod(0, FromWheel, ToCutoff, .2f);
    mod(1, FromLfo2, ToDetune, .12f);
    mod(2, FromWheel, ToDetune, .2f);
    p[Chorus] = .22f;
    p[Echo] = .14f;
    p[Division] = 6;
    p[Feedback] = .35f;
    p[Reverb] = .5f;
    p[Tail] = .82f;
    p[Air] = .58f;
    p[Bass] = -2;
    p[Treble] = 2;
    p[Comp] = .1f;
    macros({mod::Cutoff, .27f}, {mod::Detune, .20f}, {mod::AmpAttack, -.19f}, {mod::Reverb, .25f});
    add("Breakdown Supersaw", "Pad");

    // Pulse body, a triangle octave and a quiet breath of noise above 400 Hz.
    p = initial();
    p[osc(0) + Wave] = 2;
    p[osc(0) + Unison] = 5;
    p[osc(0) + Detune] = .3f;
    p[osc(0) + Width] = .8f;
    p[osc(0) + Gain] = .5f;
    p[osc(1) + Enabled] = 1;
    p[osc(1) + Wave] = 0;
    p[osc(1) + Unison] = 3;
    p[osc(1) + Tune] = 19;
    p[osc(1) + Detune] = .15f;
    p[osc(1) + Gain] = .18f;
    p[osc(2) + Enabled] = 1;
    p[osc(2) + Wave] = 1;
    p[osc(2) + Unison] = 7;
    p[osc(2) + Tune] = 12;
    p[osc(2) + Detune] = .38f;
    p[osc(2) + Width] = 1;
    p[osc(2) + Gain] = .42f;
    p[osc(3) + Enabled] = 1;
    p[osc(3) + Wave] = 3;
    p[osc(3) + Unison] = 2;
    p[osc(3) + Gain] = .05f;
    p[layer(0) + Type] = 1;
    p[layer(0) + Cutoff] = .78f;
    p[layer(0) + Resonance] = .3f;
    p[layer(0) + Env] = .14f;
    p[layer(0) + Track] = .35f;
    amp(0, .56f, .75f, .9f, .82f);
    contour(0, .5f, .8f, .6f, .8f);
    p[layer(1) + Type] = 3;
    p[layer(1) + Cutoff] = .43f;
    p[layer(1) + Resonance] = .1f;
    p[layer(1) + Env] = 0;
    amp(1, .6f, .75f, .9f, .82f);
    p[lfo(1) + 1] = .3f;
    mod(0, FromWheel, ToDetune, .25f);
    mod(1, FromLfo2, ToCutoff, .08f);
    p[Chorus] = .35f;
    p[ChorusRate] = .25f;
    p[Echo] = .18f;
    p[Feedback] = .45f;
    p[Damp] = .2f;
    p[Reverb] = .55f;
    p[Tail] = .86f;
    p[Air] = .85f;
    p[Bass] = -3;
    p[Treble] = 3;
    p[Comp] = .1f;
    p[Master] = -4;
    macros({mod::oscBase(3) + mod::OscLevel, .17f}, {mod::RouteDepth + 1, .25f},
           {mod::AmpAttack, -.18f}, {mod::Reverb, .23f});
    add("Glass Shimmer", "Pad");

    // Resonant saws swept in series through LP24 into HP12 in contrary motion, plus a slow phaser.
    p = initial();
    p[osc(0) + Detune] = .45f;
    p[osc(0) + Gain] = .7f;
    p[osc(2) + Enabled] = 1;
    p[osc(2) + Gain] = .3f;
    p[FilterRouting] = 2;
    p[layer(0) + Cutoff] = .52f;
    p[layer(0) + Resonance] = .55f;
    p[layer(0) + Env] = .25f;
    amp(0, .62f, .8f, 1, .86f);
    contour(0, .88f, .9f, .6f, .86f);
    p[layer(1) + Type] = 3;
    p[layer(1) + Cutoff] = .30f;
    p[layer(1) + Resonance] = .36f;
    p[layer(1) + Drive] = .18f;
    p[layer(1) + Env] = 0;
    amp(1, .62f, .8f, 1, .86f);
    p[lfo(1)] = 1;
    p[lfo(1) + 3] = 6;
    mod(0, FromWheel, ToResonance, .22f);
    mod(1, FromLfo2, awakth::mod::layerBase(0) + awakth::mod::Cutoff, .34f);
    mod(2, FromLfo2, awakth::mod::layerBase(1) + awakth::mod::Cutoff, -.18f);
    mod(3, FromWheel, ToCutoff, .12f);
    p[Phaser] = .4f;
    p[PhaserRate] = .12f;
    p[Chorus] = .2f;
    p[Echo] = .12f;
    p[Reverb] = .45f;
    p[Tail] = .78f;
    macros({filterA + mod::Cutoff, .22f}, {mod::Rate2, .35f}, {mod::AmpAttack, -.18f},
           {mod::Reverb, .25f});
    add("Filter Sweep", "Pad");

    // Low, driven and closed. The sine sub-octave and a wide pulse keep it warm.
    p = initial();
    p[osc(0) + Detune] = .36f;
    p[osc(0) + Gain] = .62f;
    p[osc(1) + Enabled] = 1;
    p[osc(1) + Tune] = -12;
    p[osc(1) + Detune] = .28f;
    p[osc(1) + Gain] = .4f;
    p[osc(2) + Enabled] = 1;
    p[osc(2) + Wave] = 0;
    p[osc(2) + Unison] = 3;
    p[osc(2) + Gain] = .3f;
    p[osc(3) + Enabled] = 1;
    p[osc(3) + Wave] = 2;
    p[osc(3) + Detune] = .42f;
    p[osc(3) + Width] = 1;
    p[osc(3) + Gain] = .25f;
    p[layer(0) + Cutoff] = .47f;
    p[layer(0) + Resonance] = .3f;
    p[layer(0) + Drive] = .3f;
    p[layer(0) + Env] = .2f;
    p[layer(0) + Track] = .2f;
    amp(0, .64f, .8f, .95f, .87f);
    contour(0, .8f, .9f, .4f, .87f);
    p[layer(1) + Type] = 1;
    p[layer(1) + Cutoff] = .55f;
    p[layer(1) + Resonance] = .15f;
    p[layer(1) + Env] = 0;
    amp(1, .64f, .8f, .95f, .87f);
    mod(0, FromWheel, ToCutoff, .25f);
    mod(1, FromLfo2, ToCutoff, .1f);
    p[Distortion] = .12f;
    p[Tone] = .35f;
    p[Chorus] = .25f;
    p[ChorusRate] = .2f;
    p[Echo] = .1f;
    p[Damp] = .7f;
    p[Reverb] = .42f;
    p[Tail] = .84f;
    p[Air] = .3f;
    p[Treble] = -2;
    p[Comp] = .15f;
    macros({mod::Cutoff, .25f}, {mod::Detune, .22f}, {mod::AmpAttack, -.18f}, {mod::Reverb, .26f});
    add("Dark Saws", "Pad");

    // Parallel band-pass formants near 800 Hz and 1.25 kHz, no key tracking.
    // LFO 2 gently morphs the filter balance between the two vowels.
    p = initial();
    p[osc(0) + Detune] = .3f;
    p[osc(1) + Enabled] = 1;
    p[osc(1) + Wave] = 4;
    p[osc(1) + Unison] = 5;
    p[osc(1) + Tune] = 0;
    p[osc(1) + Fine] = 6;
    p[osc(1) + Detune] = .34f;
    p[osc(1) + Gain] = .48f;
    p[FilterRouting] = 1;
    for (int n = 0; n < 2; ++n) {
        int i = layer(n);
        p[i + Type] = 2;
        p[i + Cutoff] = n ? .598f : .534f;
        p[i + Resonance] = .58f;
        p[i + Env] = p[i + Track] = 0;
        amp(n, .6f, .8f, 1, .8f);
    }
    p[lfo(1) + 1] = .28f;
    // The wheel shifts both formants up for a brighter vowel and deepens the vibrato.
    mod(0, FromWheel, ToVibrato, .4f);
    mod(1, FromAmpEnv, ToVibrato, .2f);
    mod(2, FromWheel, ToCutoff, .12f);
    mod(3, FromLfo2, awakth::mod::FilterBalance, .42f);
    p[Chorus] = .4f;
    p[Echo] = .1f;
    p[Reverb] = .55f;
    p[Tail] = .84f;
    p[Air] = .55f;
    p[Comp] = .15f;
    macros({mod::FilterBalance, .55f}, {mod::RouteDepth + 3, .37f}, {mod::AmpAttack, -.16f},
           {mod::Reverb, .23f});
    add("Vowel Choir", "Pad");

    // Quarter-note pump from the trance gate. Gate 100% keeps each step open.
    p = initial();
    p[osc(0) + Unison] = 9;
    p[osc(0) + Detune] = .55f;
    p[osc(0) + Gain] = .75f;
    p[osc(1) + Enabled] = 1;
    p[osc(1) + Unison] = 7;
    p[osc(1) + Detune] = .45f;
    p[osc(1) + Gain] = .3f;
    p[layer(0) + Cutoff] = .72f;
    p[layer(0) + Resonance] = .2f;
    p[layer(0) + Env] = .1f;
    amp(0, .45f, .8f, 1, .78f);
    p[Trance] = .85f;
    p[Gate] = 1;
    for (int n = 0; n < 16; ++n)
        p[Step + n] = n % 4 == 0 ? 0 : n % 4 == 1 ? .4f : n % 4 == 2 ? .78f : 1;
    p[Chorus] = .2f;
    p[Echo] = 0;
    p[Reverb] = .38f;
    p[Comp] = .2f;
    p[Master] = -3;
    mod(0, FromWheel, ToCutoff, .25f);
    macros({mod::Cutoff, .24f}, {mod::GateMix, -.65f}, {mod::AmpAttack, -.16f}, {mod::Reverb, .24f});
    add("Sidechain Pump", "Pad");

    p = initial();
    p[osc(0) + Wave] = 1;
    p[osc(0) + Unison] = 3;
    p[osc(0) + Detune] = .24f;
    p[layer(0) + Attack] = .48f;
    p[Echo] = .39f;
    p[DelayPattern] = 6;
    p[Reverb] = .42f;
    p[PreDelay] = 35;
    p[Division] = 6;
    macros({mod::Saturation, .32f}, {mod::Chorus, .29f}, {mod::AmpAttack, -.23f}, {mod::Delay, .25f});
    add("Vesper", "Keys");
    p = initial();
    p[osc(0) + Unison] = 9;
    p[osc(0) + Detune] = .65f;
    p[osc(1) + Enabled] = 1;
    p[osc(1) + Tune] = 0;
    p[osc(1) + Fine] = 8;
    p[osc(1) + Unison] = 9;
    p[osc(1) + Detune] = .5f;
    p[layer(0) + Cutoff] = .97f;
    dry();
    mod(0, FromWheel, ToDetune, .2f);
    macros({mod::Cutoff, -.40f}, {mod::Detune, .19f}, {mod::AmpRelease, .13f}, {mod::Reverb, .27f});
    add("Wide Awake", "Dry stack");
    p = initial();
    p[osc(0) + Unison] = 1;
    p[layer(0) + Type] = 5;
    p[layer(0) + Drive] = 0;
    p[Chorus] = p[Echo] = p[Reverb] = p[Comp] = p[Treble] = 0;
    p[layer(0) + Sustain] = 1;
    macros({mod::Saturation, .34f}, {mod::Chorus, .30f}, {mod::AmpRelease, .14f},
           {mod::Reverb, .26f});
    add("Init Saw", "Utility");

    p = initial();
    p[osc(0) + Wave] = 2;
    p[osc(0) + Tune] = -12;
    p[osc(0) + Unison] = 3;
    p[osc(0) + Width] = .1f;
    p[osc(0) + Detune] = .17f;
    p[layer(0) + Cutoff] = .336f;
    p[layer(0) + Resonance] = .3f;
    p[layer(0) + Drive] = .35f;
    p[layer(0) + Env] = .5f;
    p[layer(0) + Track] = .5f;
    p[layer(0) + FDecay] = .58f;
    p[layer(0) + FSustain] = 0;
    p[layer(0) + Release] = .36f;
    dry();
    p[Mode] = 1;
    p[Glide] = 0;
    p[Velocity] = .35f;
    p[Distortion] = .1f;
    p[Treble] = 0;
    p[Comp] = .3f;
    p[Master] = 1;
    mod(0, FromWheel, ToCutoff, .2f);
    mod(1, FromVelocity, ToCutoff, .06f);
    mod(2, FromWheel, ToResonance, .25f);
    macros({mod::Cutoff, .23f}, {mod::Detune, .24f}, {mod::AmpRelease, .19f}, {mod::Reverb, .16f});
    add("Square Pluck", "Bass");

    // Trance basses sound an octave below the played key. Mono modes retrigger cleanly
    // with near-zero glide. The rack keeps everything below 105 Hz centred.
    // Single reset saw plus a sine at the same pitch for 16th-note rolling lines.
    p = initial();
    p[osc(0) + Unison] = 1;
    p[osc(0) + Tune] = -12;
    p[osc(0) + Reset] = 1;
    p[osc(0) + Gain] = .8f;
    p[osc(1) + Enabled] = 1;
    p[osc(1) + Wave] = 0;
    p[osc(1) + Unison] = 1;
    p[osc(1) + Tune] = -12;
    p[osc(1) + Reset] = 1;
    p[osc(1) + Gain] = .5f;
    p[layer(0) + Cutoff] = .336f;
    p[layer(0) + Resonance] = .32f;
    p[layer(0) + Drive] = .3f;
    p[layer(0) + Env] = .5f;
    p[layer(0) + Track] = .5f;
    amp(0, .05f, .6f, .3f, .3f);
    contour(0, 0, .5f, 0, .4f);
    dry();
    p[Mode] = 1;
    p[Glide] = 0;
    p[Velocity] = .35f;
    p[Distortion] = .15f;
    p[Tone] = .5f;
    p[Bass] = 2;
    p[Treble] = 0;
    p[Comp] = .3f;
    p[Master] = 4;
    mod(0, FromWheel, ToCutoff, .2f);
    mod(1, FromVelocity, ToCutoff, .06f);
    mod(2, FromWheel, ToResonance, .2f);
    macros({mod::Cutoff, .24f}, {mod::Vibrato, .27f}, {mod::FilterDecay, .14f}, {mod::Reverb, .14f});
    add("Rolling 16ths", "Bass");

    // Rolling line with a resonant zap: a very short filter envelope into high resonance.
    p = initial();
    p[osc(0) + Unison] = 1;
    p[osc(0) + Tune] = -12;
    p[osc(0) + Reset] = 1;
    p[osc(0) + Gain] = .8f;
    p[osc(1) + Enabled] = 1;
    p[osc(1) + Wave] = 0;
    p[osc(1) + Unison] = 1;
    p[osc(1) + Tune] = -12;
    p[osc(1) + Reset] = 1;
    p[osc(1) + Gain] = .35f;
    p[layer(0) + Cutoff] = .3f;
    p[layer(0) + Resonance] = .72f;
    p[layer(0) + Drive] = .35f;
    p[layer(0) + Env] = .62f;
    p[layer(0) + Track] = .5f;
    amp(0, .05f, .58f, .25f, .3f);
    contour(0, 0, .44f, 0, .3f);
    dry();
    p[Mode] = 1;
    p[Glide] = 0;
    p[Velocity] = .35f;
    p[Distortion] = .15f;
    p[Tone] = .55f;
    p[Bass] = 1;
    p[Treble] = 0;
    p[Comp] = .3f;
    p[Master] = 1;
    mod(0, FromWheel, ToCutoff, .15f);
    mod(1, FromVelocity, ToCutoff, .06f);
    mod(2, FromWheel, ToResonance, .2f);
    macros({mod::Cutoff, .21f}, {mod::Vibrato, .29f}, {mod::FilterDecay, .17f}, {mod::Reverb, .15f});
    add("Resonant 16ths", "Bass");

    // The filter envelope also bends the pitch down from about two and a half semitones: a knock.
    p = initial();
    p[osc(0) + Unison] = 1;
    p[osc(0) + Tune] = -12;
    p[osc(0) + Reset] = 1;
    p[osc(0) + Gain] = .8f;
    p[osc(1) + Enabled] = 1;
    p[osc(1) + Wave] = 0;
    p[osc(1) + Unison] = 1;
    p[osc(1) + Tune] = -12;
    p[osc(1) + Reset] = 1;
    p[osc(1) + Gain] = .55f;
    p[layer(0) + Cutoff] = .4f;
    p[layer(0) + Resonance] = .25f;
    p[layer(0) + Drive] = .35f;
    p[layer(0) + Env] = .45f;
    p[layer(0) + Track] = .5f;
    amp(0, .05f, .62f, .4f, .32f);
    contour(0, 0, .52f, 0, .35f);
    dry();
    p[Mode] = 1;
    p[Glide] = 0;
    p[Velocity] = .35f;
    p[Distortion] = .1f;
    p[Treble] = 0;
    p[Comp] = .3f;
    p[Master] = 5;
    mod(0, FromWheel, ToCutoff, .2f);
    mod(1, FromFilterEnv, ToPitch, .2f);
    mod(2, FromVelocity, ToCutoff, .05f);
    macros({mod::Cutoff, .23f}, {mod::RouteDepth + 1, .20f}, {mod::AmpDecay, .15f},
           {mod::Reverb, .14f});
    add("Pitch Drop Pluck", "Bass");

    // Narrow saw body with a sine sub, and an octave-up bite on B that dies away quickly.
    p = initial();
    p[osc(0) + Unison] = 3;
    p[osc(0) + Tune] = -12;
    p[osc(0) + Detune] = .2f;
    p[osc(0) + Blend] = .5f;
    p[osc(0) + Width] = .15f;
    p[osc(0) + Reset] = 1;
    p[osc(0) + Gain] = .7f;
    p[osc(1) + Enabled] = 1;
    p[osc(1) + Wave] = 0;
    p[osc(1) + Unison] = 1;
    p[osc(1) + Tune] = -12;
    p[osc(1) + Reset] = 1;
    p[osc(1) + Gain] = .45f;
    p[osc(2) + Enabled] = 1;
    p[osc(2) + Unison] = 3;
    p[osc(2) + Tune] = 0;
    p[osc(2) + Detune] = .3f;
    p[osc(2) + Width] = .4f;
    p[osc(2) + Gain] = .25f;
    p[layer(0) + Cutoff] = .396f;
    p[layer(0) + Resonance] = .2f;
    p[layer(0) + Drive] = .25f;
    p[layer(0) + Env] = .32f;
    p[layer(0) + Track] = .4f;
    amp(0, .06f, .66f, .55f, .38f);
    contour(0, 0, .6f, .15f, .4f);
    p[layer(1) + Cutoff] = .496f;
    p[layer(1) + Resonance] = .3f;
    p[layer(1) + Env] = .42f;
    p[layer(1) + Track] = .4f;
    amp(1, .06f, .55f, .2f, .35f);
    contour(1, 0, .5f, 0, .4f);
    dry();
    p[Mode] = 1;
    p[Glide] = 0;
    p[Velocity] = .3f;
    p[Distortion] = .1f;
    p[Bass] = 1;
    p[Treble] = 0;
    p[Comp] = .35f;
    p[Master] = 4;
    mod(0, FromWheel, ToCutoff, .25f);
    mod(1, FromVelocity, ToCutoff, .06f);
    macros({mod::Cutoff, .24f}, {mod::Detune, .24f}, {mod::AmpRelease, .14f}, {mod::Reverb, .16f});
    add("Offbeat 8ths", "Bass");

    // Offbeat saw and pulse with a resonant "wow" from a quarter-second filter envelope.
    p = initial();
    p[osc(0) + Unison] = 3;
    p[osc(0) + Tune] = -12;
    p[osc(0) + Detune] = .15f;
    p[osc(0) + Blend] = .5f;
    p[osc(0) + Width] = .1f;
    p[osc(0) + Reset] = 1;
    p[osc(0) + Gain] = .7f;
    p[osc(1) + Enabled] = 1;
    p[osc(1) + Wave] = 2;
    p[osc(1) + Unison] = 1;
    p[osc(1) + Tune] = -12;
    p[osc(1) + Reset] = 1;
    p[osc(1) + Gain] = .35f;
    p[layer(0) + Cutoff] = .38f;
    p[layer(0) + Resonance] = .62f;
    p[layer(0) + Drive] = .3f;
    p[layer(0) + Env] = .48f;
    p[layer(0) + Track] = .45f;
    amp(0, .06f, .66f, .5f, .38f);
    contour(0, 0, .62f, .1f, .45f);
    dry();
    p[Mode] = 1;
    p[Glide] = 0;
    p[Velocity] = .3f;
    p[Distortion] = .12f;
    p[Bass] = 1;
    p[Treble] = 0;
    p[Comp] = .35f;
    p[Master] = 3;
    mod(0, FromWheel, ToCutoff, .2f);
    mod(1, FromVelocity, ToCutoff, .06f);
    mod(2, FromWheel, ToResonance, .2f);
    macros({mod::Cutoff, .22f}, {mod::Detune, .22f}, {mod::FilterDecay, .16f}, {mod::Reverb, .16f});
    add("Resonant Offbeat", "Bass");

    // Driven saw and pulse stacks through serial HP24 (sub cut around 135 Hz) into a
    // resonant LP24 pluck: no sub of its own. Play the same notes on Clean Sub underneath.
    p = initial();
    p[osc(0) + Unison] = 5;
    p[osc(0) + Tune] = -12;
    p[osc(0) + Detune] = .22f;
    p[osc(0) + Blend] = .6f;
    p[osc(0) + Width] = .35f;
    p[osc(0) + Gain] = .8f;
    p[osc(1) + Enabled] = 1;
    p[osc(1) + Wave] = 2;
    p[osc(1) + Unison] = 3;
    p[osc(1) + Tune] = -12;
    p[osc(1) + Detune] = .18f;
    p[osc(1) + Width] = .2f;
    p[osc(1) + Gain] = .45f;
    p[FilterRouting] = 2;
    p[layer(0) + Type] = 4;
    p[layer(0) + Cutoff] = .275f;
    p[layer(0) + Resonance] = .18f;
    p[layer(0) + Drive] = .35f;
    p[layer(0) + Env] = 0;
    p[layer(0) + Track] = .2f;
    amp(0, .08f, .7f, .85f, .4f);
    contour(0, 0, .62f, .35f, .5f);
    p[layer(1) + Type] = 0;
    p[layer(1) + Cutoff] = .44f;
    p[layer(1) + Resonance] = .32f;
    p[layer(1) + Drive] = .45f;
    p[layer(1) + Env] = .38f;
    p[layer(1) + Track] = .4f;
    contour(1, 0, .60f, .25f, .48f);
    dry();
    p[Mode] = 1;
    p[Glide] = 0;
    p[Velocity] = .3f;
    p[Distortion] = .2f;
    p[Tone] = .45f;
    p[Bass] = -6;
    p[Treble] = 0;
    p[Comp] = .3f;
    p[Master] = 4;
    mod(0, FromWheel, awakth::mod::layerBase(1) + awakth::mod::Cutoff, .24f);
    mod(1, FromVelocity, awakth::mod::layerBase(1) + awakth::mod::Cutoff, .08f);
    macros({filterB + mod::Cutoff, .25f}, {mod::Detune, .24f}, {filterB + mod::FilterDecay, .17f},
           {mod::Reverb, .20f});
    add("Mid Layer", "Bass");

    // Full key tracking holds the resonant peak on the fourth harmonic of every note, so
    // the nasal tone stays the same across the keyboard. The wheel moves it up an octave.
    p = initial();
    p[osc(0) + Unison] = 3;
    p[osc(0) + Tune] = -12;
    p[osc(0) + Detune] = .12f;
    p[osc(0) + Width] = .2f;
    p[osc(0) + Gain] = .75f;
    p[layer(0) + Cutoff] = .4725f;
    p[layer(0) + Resonance] = .7f;
    p[layer(0) + Drive] = .4f;
    p[layer(0) + Env] = .1f;
    p[layer(0) + Track] = 1;
    amp(0, .08f, .7f, .9f, .45f);
    contour(0, 0, .66f, .2f, .5f);
    dry();
    p[Mode] = 2;
    p[Glide] = .4f;
    p[Velocity] = .3f;
    p[Distortion] = .2f;
    p[Treble] = 0;
    p[Comp] = .3f;
    mod(0, FromWheel, ToCutoff, .2f);
    mod(1, FromWheel, ToResonance, .25f);
    macros({mod::Cutoff, .21f}, {mod::Glide, .20f}, {mod::AmpRelease, .13f}, {mod::Reverb, .16f});
    add("Resonant Mid", "Bass");

    // Wide saw stacks an octave apart over a mono, unfiltered sine sub on B. Legato slides.
    p = initial();
    p[osc(0) + Tune] = -12;
    p[osc(0) + Detune] = .32f;
    p[osc(0) + Blend] = .6f;
    p[osc(0) + Width] = .7f;
    p[osc(0) + Gain] = .65f;
    p[osc(1) + Enabled] = 1;
    p[osc(1) + Tune] = 0;
    p[osc(1) + Detune] = .3f;
    p[osc(1) + Width] = .9f;
    p[osc(1) + Gain] = .25f;
    p[osc(2) + Enabled] = 1;
    p[osc(2) + Wave] = 0;
    p[osc(2) + Unison] = 1;
    p[osc(2) + Gain] = .35f;
    p[layer(0) + Cutoff] = .64f;
    p[layer(0) + Resonance] = .25f;
    p[layer(0) + Drive] = .3f;
    p[layer(0) + Env] = .2f;
    p[layer(0) + Track] = .35f;
    amp(0, .1f, .7f, 1, .5f);
    contour(0, .2f, .7f, .5f, .5f);
    p[layer(1) + Type] = 5;
    amp(1, .1f, .7f, 1, .5f);
    dry();
    p[Reverb] = .08f;
    p[Tail] = .4f;
    p[Mode] = 2;
    p[Glide] = .45f;
    p[Distortion] = .15f;
    p[Treble] = 0;
    p[Comp] = .3f;
    p[Master] = -3;
    mod(0, FromWheel, ToCutoff, .2f);
    mod(1, FromWheel, ToDetune, .2f);
    macros({filterA + mod::Cutoff, .25f}, {mod::Detune, .23f}, {mod::AmpRelease, .13f},
           {mod::Reverb, .15f});
    add("Supersaw Bass", "Bass");

    // Two detuned saw pairs beat against each other above a clean, unfiltered sine sub.
    p = initial();
    p[osc(0) + Unison] = 2;
    p[osc(0) + Tune] = -12;
    p[osc(0) + Detune] = .3f;
    p[osc(0) + Width] = .2f;
    p[osc(0) + Gain] = .7f;
    p[osc(1) + Enabled] = 1;
    p[osc(1) + Unison] = 2;
    p[osc(1) + Tune] = -12;
    p[osc(1) + Detune] = .45f;
    p[osc(1) + Width] = .3f;
    p[osc(1) + Gain] = .5f;
    p[osc(2) + Enabled] = 1;
    p[osc(2) + Wave] = 0;
    p[osc(2) + Unison] = 1;
    p[osc(2) + Gain] = .45f;
    p[layer(0) + Cutoff] = .5f;
    p[layer(0) + Resonance] = .35f;
    p[layer(0) + Drive] = .45f;
    p[layer(0) + Env] = .12f;
    p[layer(0) + Track] = .3f;
    amp(0, .1f, .7f, 1, .45f);
    contour(0, .3f, .75f, .4f, .6f);
    p[layer(1) + Type] = 6;
    p[layer(1) + Cutoff] = .54f;
    p[layer(1) + Resonance] = .55f;
    p[layer(1) + Drive] = .2f;
    p[layer(1) + Env] = 0;
    p[FilterRouting] = 2;
    p[FilterBalance] = -.2f;
    amp(1, .1f, .7f, 1, .45f);
    p[lfo(1)] = 1;
    p[lfo(1) + 3] = 4;
    mod(0, FromWheel, ToDetune, .3f);
    mod(1, FromLfo2, awakth::mod::layerBase(1) + awakth::mod::Cutoff, .26f);
    mod(2, FromWheel, awakth::mod::layerBase(0) + awakth::mod::Cutoff, .18f);
    dry();
    p[Reverb] = .06f;
    p[Tail] = .4f;
    p[Mode] = 2;
    p[Glide] = .45f;
    p[Distortion] = .25f;
    p[Tone] = .45f;
    p[Treble] = 0;
    p[Comp] = .3f;
    macros({filterA + mod::Cutoff, .25f}, {mod::Rate2, .36f}, {mod::AmpRelease, .13f},
           {mod::Reverb, .16f});
    add("Detuned Reese", "Bass");

    // Reset sine with a little triangle, saturated before a 12 dB low-pass. The wheel opens
    // a closed saw on B an octave up for grit. At the sub's own pitch its inverted
    // fundamental would cancel the sine.
    p = initial();
    p[osc(0) + Wave] = 0;
    p[osc(0) + Unison] = 1;
    p[osc(0) + Tune] = -12;
    p[osc(0) + Reset] = 1;
    p[osc(0) + Gain] = .85f;
    p[osc(1) + Enabled] = 1;
    p[osc(1) + Wave] = 1;
    p[osc(1) + Unison] = 1;
    p[osc(1) + Tune] = -12;
    p[osc(1) + Reset] = 1;
    p[osc(1) + Gain] = .2f;
    p[layer(0) + Type] = 1;
    p[layer(0) + Cutoff] = .45f;
    p[layer(0) + Resonance] = .1f;
    p[layer(0) + Drive] = .35f;
    p[layer(0) + Env] = .1f;
    p[layer(0) + Track] = .5f;
    amp(0, .1f, .7f, 1, .42f);
    contour(0, 0, .5f, 0, .4f);
    p[osc(2) + Enabled] = 1;
    p[osc(2) + Unison] = 1;
    p[osc(2) + Tune] = 0;
    p[osc(2) + Reset] = 1;
    p[osc(2) + Gain] = .35f;
    p[layer(1) + Cutoff] = .15f;
    p[layer(1) + Resonance] = .15f;
    p[layer(1) + Drive] = .3f;
    p[layer(1) + Env] = 0;
    p[layer(1) + Track] = .5f;
    amp(1, .1f, .7f, 1, .42f);
    dry();
    p[Mode] = 1;
    p[Glide] = .25f;
    p[Velocity] = .2f;
    p[Treble] = 0;
    p[Comp] = .2f;
    p[Master] = -1;
    mod(0, FromWheel, ToCutoff, .6f);
    macros({filterB + mod::Cutoff, .50f}, {mod::Glide, .35f}, {mod::AmpRelease, .13f},
           {mod::Reverb, .16f});
    add("Clean Sub", "Bass");

    // At pitch, resonant and legato: overlapping notes slide, velocity accents open the filter.
    // Serial LP24 into a resonant HP12 tightens the sub and adds acid squelch.
    p = initial();
    p[osc(0) + Unison] = 1;
    p[osc(0) + Gain] = .8f;
    p[FilterRouting] = 2;
    p[FilterBalance] = -.25f;
    p[layer(0) + Cutoff] = .38f;
    p[layer(0) + Resonance] = .78f;
    p[layer(0) + Drive] = .45f;
    p[layer(0) + Env] = .55f;
    p[layer(0) + Track] = .35f;
    amp(0, .05f, .62f, .7f, .35f);
    contour(0, 0, .56f, .05f, .4f);
    p[layer(1) + Type] = 3;
    p[layer(1) + Cutoff] = .22f;
    p[layer(1) + Resonance] = .32f;
    p[layer(1) + Drive] = .25f;
    p[layer(1) + Env] = .1f;
    p[layer(1) + Track] = .3f;
    contour(1, 0, .52f, 0, .38f);
    mod(0, FromWheel, ToResonance, .2f);
    mod(1, FromVelocity, awakth::mod::layerBase(0) + awakth::mod::Cutoff, .2f);
    mod(2, FromWheel, awakth::mod::layerBase(0) + awakth::mod::Cutoff, .18f);
    dry();
    p[Echo] = .14f;
    p[Feedback] = .3f;
    p[Damp] = .5f;
    p[Reverb] = .1f;
    p[Mode] = 2;
    p[Glide] = .5f;
    p[Velocity] = .45f;
    p[Distortion] = .3f;
    p[Tone] = .55f;
    p[Comp] = .25f;
    macros({filterA + mod::Cutoff, .24f}, {mod::Glide, .23f}, {filterA + mod::FilterDecay, .16f},
           {mod::Delay, .16f});
    add("Acid Slide", "Bass");

    // Sequenced basses: hold notes and the arpeggiator or trance gate plays the line. Each
    // reuses a playable bass voice from above.
    // Hold a note and the arpeggiator rolls it in sixteenths, skipping each downbeat for the kick.
    p = initial();
    p[osc(0) + Unison] = 1;
    p[osc(0) + Tune] = -12;
    p[osc(0) + Reset] = 1;
    p[osc(0) + Gain] = .8f;
    p[osc(1) + Enabled] = 1;
    p[osc(1) + Wave] = 0;
    p[osc(1) + Unison] = 1;
    p[osc(1) + Tune] = -12;
    p[osc(1) + Reset] = 1;
    p[osc(1) + Gain] = .45f;
    p[layer(0) + Cutoff] = .34f;
    p[layer(0) + Resonance] = .45f;
    p[layer(0) + Drive] = .3f;
    p[layer(0) + Env] = .55f;
    p[layer(0) + Track] = .5f;
    amp(0, .05f, .58f, .3f, .3f);
    contour(0, 0, .48f, 0, .35f);
    dry();
    p[Mode] = 1;
    p[Glide] = 0;
    p[Arp] = 1;
    p[Rate] = 2;
    p[Gate] = .6f;
    for (int n = 0; n < 16; ++n)
        p[Step + n] = n % 4 == 0 ? 0 : n % 4 == 1 ? 1 : n % 4 == 2 ? .72f : .86f;
    p[Velocity] = .35f;
    p[Distortion] = .15f;
    p[Bass] = 1;
    p[Treble] = 0;
    p[Comp] = .3f;
    p[Master] = 4;
    mod(0, FromWheel, ToCutoff, .2f);
    mod(1, FromVelocity, ToCutoff, .08f);
    mod(2, FromWheel, ToResonance, .15f);
    macros({mod::Cutoff, .22f}, {mod::Vibrato, .28f}, {mod::GateTime, .24f}, {mod::Reverb, .15f});
    add("Arp Roller", "Arp bass");

    // Up two octaves: kick, octave, root, octave in every beat. The root carries the accent.
    from("Arp Roller");
    p[Octaves] = 2;
    p[layer(0) + Cutoff] = .36f;
    for (int n = 0; n < 16; ++n)
        p[Step + n] = n % 4 == 0 ? 0 : n % 4 == 1 ? .85f : n % 4 == 2 ? 1 : .8f;
    add("Octave Roller", "Arp bass");

    // Eighth-note triplets with a three-step pattern: rest on the beat, then two hits.
    from("Pitch Drop Pluck");
    p[Arp] = 1;
    p[Rate] = 3;
    p[Length] = 3;
    p[Gate] = .55f;
    for (int n = 0; n < 16; ++n)
        p[Step + n] = n % 3 == 0 ? 0 : n % 3 == 1 ? 1 : .8f;
    p[Master] = 6;
    macro(mod::Macro3, {mod::GateTime, .25f});
    add("Triplet Roller", "Arp bass");

    // Offbeat eighths from a held note, with the first offbeat of each bar accented.
    from("Resonant Offbeat");
    p[Arp] = 1;
    p[Rate] = 4;
    p[Gate] = .7f;
    for (int n = 0; n < 16; ++n)
        p[Step + n] = n % 2 == 0 ? 0 : n % 8 == 1 ? 1 : .8f;
    macro(mod::Macro3, {mod::GateTime, .25f});
    add("Arp Offbeat", "Arp bass");

    // Hold a chord: up and down over two octaves in sixteenths, with accents and rests in a
    // 16-step pattern. The accents open the filter through velocity.
    from("Acid Slide");
    p[Mode] = 1;
    p[Arp] = 3;
    p[Octaves] = 2;
    p[Rate] = 2;
    p[Gate] = .5f;
    constexpr float acid[16] = {1,    .55f, .55f, 0, .9f,  .55f, 0,    .55f,
                                .55f, 1,    .55f, 0, .55f, .9f,  .55f, .55f};
    for (int n = 0; n < 16; ++n)
        p[Step + n] = acid[n];
    macro(mod::Macro2, {mod::GateMix, .56f});
    macro(mod::Macro3, {mod::GateTime, .28f});
    add("Acid Sequence", "Arp bass");

    // The trance gate chops a held reese in sixteenths without restarting its envelopes.
    from("Detuned Reese");
    p[Trance] = 1;
    p[Rate] = 2;
    p[Gate] = .62f;
    for (int n = 0; n < 16; ++n)
        p[Step + n] = n % 4 == 0 ? 0 : n % 4 == 1 ? 1 : n % 4 == 2 ? .75f : .9f;
    p[Reverb] = 0;
    p[Master] = -3;
    macro(mod::Macro2, {mod::GateMix, -.70f});
    macro(mod::Macro3, {mod::GateTime, .26f});
    add("Gated Reese", "Gate bass");

    // Sidechain-style pump in 1/32 steps: eight smaller steps per beat keep the bass from clicking.
    from("Supersaw Bass");
    p[Trance] = .9f;
    p[Rate] = 0;
    p[Gate] = 1;
    constexpr float pump[8] = {0, .2f, .38f, .55f, .7f, .82f, .92f, 1};
    for (int n = 0; n < 16; ++n)
        p[Step + n] = pump[n % 8];
    p[Master] = -1;
    macro(mod::Macro2, {mod::GateMix, -.65f});
    add("Pumping Supersaw", "Gate bass");

    // Shorter variations from the envelope auditions. Keep the original program indices.
    from("First Light");
    p[layer(0) + Release] = timeFromMs(120);
    add("First Light Tight", "Lead");
    from("Afterimage");
    p[layer(0) + Decay] = timeFromMs(160);
    add("Afterimage Short", "Pluck");
    from("Polar Drift");
    p[layer(0) + Attack] = p[layer(1) + Attack] = timeFromMs(380);
    add("Polar Drift Fast", "Pad");

    // A lead, stab, arp, gate and riser, appended at the end to keep program indices.
    // Mono pulse lead with portamento over a square an octave down. Aftertouch adds vibrato too.
    p = initial();
    p[osc(0) + Wave] = 2;
    p[osc(0) + Unison] = 3;
    p[osc(0) + Detune] = .18f;
    p[osc(0) + Width] = .4f;
    p[osc(0) + Gain] = .7f;
    p[osc(1) + Enabled] = 1;
    p[osc(1) + Wave] = 2;
    p[osc(1) + Unison] = 1;
    p[osc(1) + Tune] = -12;
    p[osc(1) + Gain] = .35f;
    p[layer(0) + Cutoff] = .74f;
    p[layer(0) + Resonance] = .25f;
    p[layer(0) + Drive] = .2f;
    p[layer(0) + Env] = .22f;
    p[layer(0) + Track] = .3f;
    amp(0, .2f, .7f, 1, .6f);
    contour(0, 0, .66f, .5f, .6f);
    p[Mode] = 2;
    p[Glide] = .55f;
    p[Velocity] = .4f;
    p[Distortion] = .1f;
    p[Chorus] = .1f;
    p[Echo] = .3f;
    p[Feedback] = .45f;
    p[Damp] = .35f;
    p[Reverb] = .3f;
    p[Tail] = .7f;
    mod(1, FromWheel, ToCutoff, .1f);
    mod(2, FromPressure, ToVibrato, .4f);
    p[Master] = -2;
    macros({mod::PulseWidth, .32f}, {mod::Glide, .22f}, {mod::AmpRelease, .13f}, {mod::Delay, .24f});
    add("Glide Square", "Lead");

    // Supersaw chord hit: the amp falls to silence in about 400 ms even when held.
    p = initial();
    p[osc(0) + Unison] = 9;
    p[osc(0) + Detune] = .5f;
    p[osc(0) + Width] = 1;
    p[osc(0) + Gain] = .7f;
    p[osc(1) + Enabled] = 1;
    p[osc(1) + Unison] = 7;
    p[osc(1) + Detune] = .4f;
    p[osc(1) + Gain] = .3f;
    p[osc(2) + Enabled] = 1;
    p[osc(2) + Gain] = .25f;
    p[layer(0) + Cutoff] = .476f;
    p[layer(0) + Resonance] = .2f;
    p[layer(0) + Drive] = .15f;
    p[layer(0) + Env] = .52f;
    p[layer(0) + Track] = .4f;
    amp(0, .08f, .66f, 0, .55f);
    contour(0, 0, .63f, .05f, .55f);
    p[layer(1) + Cutoff] = .5f;
    p[layer(1) + Env] = .35f;
    amp(1, .08f, .66f, 0, .55f);
    contour(1, 0, .6f, 0, .55f);
    p[Chorus] = .2f;
    p[Echo] = .2f;
    p[Division] = 4;
    p[DelayPattern] = 1;
    p[Feedback] = .3f;
    p[Reverb] = .42f;
    p[PreDelay] = 45;
    p[Tail] = .78f;
    p[Comp] = .2f;
    mod(0, FromWheel, ToCutoff, .2f);
    mod(1, FromVelocity, ToCutoff, .06f);
    p[Master] = -3;
    macros({mod::Cutoff, .24f}, {mod::Detune, .20f}, {mod::AmpDecay, .13f}, {mod::Reverb, .24f});
    add("Chord Stab", "Stab");

    // Hold a chord: up three octaves in sixteenths, accented on each beat, into a dotted echo.
    p = initial();
    p[osc(0) + Detune] = .35f;
    p[osc(0) + Gain] = .75f;
    p[osc(1) + Enabled] = 1;
    p[osc(1) + Wave] = 0;
    p[osc(1) + Unison] = 1;
    p[osc(1) + Gain] = .25f;
    p[layer(0) + Cutoff] = .46f;
    p[layer(0) + Resonance] = .35f;
    p[layer(0) + Env] = .55f;
    p[layer(0) + Track] = .4f;
    amp(0, .05f, .6f, .1f, .5f);
    contour(0, 0, .56f, 0, .5f);
    p[Arp] = 1;
    p[Octaves] = 3;
    p[Rate] = 2;
    p[Gate] = .5f;
    for (int n = 0; n < 16; ++n)
        p[Step + n] = n % 4 == 0 ? 1 : n % 4 == 2 ? .8f : .6f;
    p[Echo] = .3f;
    p[DelayPattern] = 4;
    p[DelaySwing] = .15f;
    p[Feedback] = .45f;
    p[Reverb] = .35f;
    p[PreDelay] = 30;
    mod(0, FromWheel, ToCutoff, .2f);
    mod(1, FromVelocity, ToCutoff, .08f);
    macros({mod::Cutoff, .24f}, {mod::Detune, .23f}, {mod::GateTime, .29f}, {mod::Delay, .25f});
    add("Climbing Arp", "Arp");

    // Syncopated sixteenth gate on bright supersaw chords. Parallel LP24 + HP12 filters
    // shift balance with each step's accent while the echo fills the gaps.
    p = initial();
    p[osc(0) + Unison] = 9;
    p[osc(0) + Detune] = .55f;
    p[osc(0) + Width] = 1;
    p[osc(0) + Gain] = .75f;
    p[osc(1) + Enabled] = 1;
    p[osc(1) + Unison] = 7;
    p[osc(1) + Detune] = .45f;
    p[osc(1) + Gain] = .3f;
    p[FilterRouting] = 1;
    p[FilterBalance] = -.25f;
    p[layer(0) + Cutoff] = .72f;
    p[layer(0) + Resonance] = .22f;
    p[layer(0) + Env] = .1f;
    amp(0, .1f, .8f, 1, .5f);
    p[layer(1) + Type] = 3;
    p[layer(1) + Cutoff] = .48f;
    p[layer(1) + Resonance] = .34f;
    p[layer(1) + Env] = 0;
    p[Trance] = 1;
    p[Gate] = .6f;
    constexpr float gate[16] = {1, 0, .7f, 1, 0, .8f, 1, 0, 1, 0, .7f, 1, 0, .8f, .9f, .6f};
    for (int n = 0; n < 16; ++n)
        p[Step + n] = gate[n];
    p[Chorus] = .15f;
    p[Echo] = .22f;
    p[Feedback] = .4f;
    p[Reverb] = .35f;
    p[Comp] = .2f;
    mod(0, FromWheel, ToCutoff, .15f);
    mod(1, awakth::mod::StepValue, awakth::mod::FilterBalance, .5f);
    macros({mod::FilterBalance, .48f}, {mod::GateMix, -.68f}, {mod::GateTime, .28f},
           {mod::Delay, .24f});
    add("Gated Supersaw", "Gate");

    // Hold one note for a four-bar riser at 138 BPM. Noise opens through a resonant low-pass
    // while a saw layer climbs an octave on its filter envelope.
    p = initial();
    p[osc(0) + Wave] = 3;
    p[osc(0) + Unison] = 4;
    p[osc(0) + Width] = 1;
    p[osc(0) + Gain] = .5f;
    p[osc(2) + Enabled] = 1;
    p[osc(2) + Unison] = 7;
    p[osc(2) + Tune] = 0;
    p[osc(2) + Detune] = .6f;
    p[osc(2) + Width] = 1;
    p[osc(2) + Gain] = .3f;
    p[layer(0) + Type] = 1;
    p[layer(0) + Cutoff] = .3f;
    p[layer(0) + Resonance] = .35f;
    p[layer(0) + Env] = 1;
    p[layer(0) + Track] = 0;
    p[layer(1) + Type] = 3;
    p[layer(1) + Cutoff] = .43f;
    p[layer(1) + Env] = 0;
    const float rise = timeFromMs(4 * 4 * 60000 / 138.f);
    for (int n = 0; n < 2; ++n) {
        amp(n, rise, 1, 1, .85f);
        contour(n, rise, 1, 1, .85f);
    }
    p[lfo(1) + 1] = .5f;
    mod(0, FromWheel, ToCutoff, .2f);
    mod(1, FromFilterEnv, ToPitch, 1);
    mod(2, FromLfo2, ToPan, .3f);
    p[Velocity] = .2f;
    p[Phaser] = .25f;
    p[PhaserRate] = .2f;
    p[Echo] = .25f;
    p[Division] = 6;
    p[Feedback] = .55f;
    p[Reverb] = .5f;
    p[Tail] = .9f;
    p[Air] = .8f;
    p[Comp] = .2f;
    p[Master] = 0;
    macros({filterA + mod::Cutoff, .30f}, {mod::RouteDepth + 2, .43f}, {mod::AmpRelease, .13f},
           {mod::Delay, .25f});
    add("Noise Riser", "FX");

    // Four-bar euphoric trance uplifter: stereo noise, supersaw and fifth pulse cascade
    // through serial HP24 -> BP12 while the filter envelope accelerates LFO 1 flutter,
    // deepens its route depth, shifts filter balance and sweeps pitch up an octave.
    // Motion brings in a 16th-note stutter gate.
    p = initial();
    p[osc(0) + Wave] = 5;
    p[osc(0) + Unison] = 5;
    p[osc(0) + Width] = 1;
    p[osc(0) + Gain] = .42f;
    p[osc(1) + Enabled] = 1;
    p[osc(1) + Wave] = 4;
    p[osc(1) + Unison] = 9;
    p[osc(1) + Tune] = 0;
    p[osc(1) + Detune] = .65f;
    p[osc(1) + Blend] = .8f;
    p[osc(1) + Width] = 1;
    p[osc(1) + Gain] = .58f;
    p[osc(2) + Enabled] = 1;
    p[osc(2) + Wave] = 2;
    p[osc(2) + Unison] = 5;
    p[osc(2) + Tune] = 7;
    p[osc(2) + Detune] = .48f;
    p[osc(2) + Width] = .85f;
    p[osc(2) + Gain] = .34f;
    p[FilterRouting] = 2;
    p[FilterBalance] = -.35f;
    p[layer(0) + Type] = 4;
    p[layer(0) + Cutoff] = .18f;
    p[layer(0) + Resonance] = .48f;
    p[layer(0) + Drive] = .28f;
    p[layer(0) + Env] = .78f;
    p[layer(0) + Track] = 0;
    p[layer(1) + Type] = 2;
    p[layer(1) + Cutoff] = .34f;
    p[layer(1) + Resonance] = .58f;
    p[layer(1) + Drive] = .22f;
    p[layer(1) + Env] = .62f;
    p[layer(1) + Track] = 0;
    for (int n = 0; n < 2; ++n) {
        amp(n, rise, 1, 1, .85f);
        contour(n, rise, 1, 1, .85f);
    }
    p[lfo(0)] = 0;
    p[lfo(0) + 1] = .38f;
    p[lfo(0) + 2] = .85f;
    p[lfo(0) + 3] = 0;
    p[Lfo1Retrig] = 1;
    p[lfo(1)] = 2;
    p[lfo(1) + 2] = .75f;
    p[lfo(1) + 3] = 2;
    p[Rate] = 2;
    p[Gate] = .58f;
    constexpr float rushGate[16] = {1, .4f, .85f, .5f, 1, .4f, .9f, .6f,
                                    1, .6f, 1,    .7f, 1, .8f, 1,   1};
    for (int n = 0; n < 16; ++n)
        p[Step + n] = rushGate[n];
    mod(0, FromWheel, ToCutoff, .25f);
    mod(1, awakth::mod::FilterA, ToPitch, 1);
    mod(2, awakth::mod::FilterA, awakth::mod::Rate1, .55f);
    mod(3, awakth::mod::Lfo1, awakth::mod::layerBase(1) + awakth::mod::Cutoff, .22f);
    mod(4, awakth::mod::FilterA, awakth::mod::RouteDepth + 3, .65f);
    mod(5, awakth::mod::FilterA, awakth::mod::FilterBalance, .7f);
    mod(6, awakth::mod::FilterA, ToDetune, .35f);
    mod(7, FromLfo2, ToPan, .42f);
    mod(8, awakth::mod::FilterA, awakth::mod::PhaserRate, .45f);
    mod(9, FromWheel, ToResonance, .25f);
    p[Velocity] = .2f;
    p[Distortion] = .18f;
    p[Tone] = .68f;
    p[Phaser] = .42f;
    p[PhaserRate] = .18f;
    p[Chorus] = .28f;
    p[Echo] = .36f;
    p[Division] = 2;
    p[DelayPattern] = 12;
    p[Feedback] = .62f;
    p[Damp] = .25f;
    p[Reverb] = .56f;
    p[PreDelay] = 40;
    p[Tail] = .9f;
    p[Air] = .85f;
    p[Comp] = .25f;
    p[Master] = -2;
    macros({filterB + mod::Cutoff, .26f}, {mod::GateMix, .85f}, {mod::AmpRelease, .13f},
           {mod::Delay, .24f});
    add("Hyperion Uplifter", "FX");

    // Post-drop trance downlifter and impact sweep: sub-drop sine, noise wash and detuned
    // saw/pulse dive through parallel LP24 and resonant BP12 filters while LFO 1 decelerates
    // across the fall and wobbles the filter balance. Space stretches the delay feedback.
    p = initial();
    p[osc(0) + Wave] = 3;
    p[osc(0) + Unison] = 7;
    p[osc(0) + Width] = 1;
    p[osc(0) + Gain] = .58f;
    p[osc(1) + Enabled] = 1;
    p[osc(1) + Wave] = 4;
    p[osc(1) + Unison] = 7;
    p[osc(1) + Tune] = -12;
    p[osc(1) + Detune] = .55f;
    p[osc(1) + Width] = .75f;
    p[osc(1) + Gain] = .48f;
    p[osc(2) + Enabled] = 1;
    p[osc(2) + Wave] = 0;
    p[osc(2) + Unison] = 1;
    p[osc(2) + Tune] = -24;
    p[osc(2) + Reset] = 1;
    p[osc(2) + Gain] = .62f;
    p[osc(3) + Enabled] = 1;
    p[osc(3) + Wave] = 2;
    p[osc(3) + Unison] = 5;
    p[osc(3) + Tune] = 0;
    p[osc(3) + Detune] = .45f;
    p[osc(3) + Width] = .9f;
    p[osc(3) + Gain] = .28f;
    p[FilterRouting] = 1;
    p[FilterBalance] = 0;
    p[layer(0) + Type] = 0;
    p[layer(0) + Cutoff] = .22f;
    p[layer(0) + Resonance] = .52f;
    p[layer(0) + Drive] = .36f;
    p[layer(0) + Env] = .85f;
    p[layer(0) + Track] = 0;
    amp(0, .04f, .92f, .08f, .86f);
    contour(0, 0, .9f, 0, .85f);
    p[layer(1) + Type] = 2;
    p[layer(1) + Cutoff] = .28f;
    p[layer(1) + Resonance] = .68f;
    p[layer(1) + Drive] = .25f;
    p[layer(1) + Env] = .75f;
    p[layer(1) + Track] = 0;
    amp(1, .04f, .92f, .08f, .86f);
    contour(1, .08f, .78f, .05f, .82f);
    p[lfo(0)] = 0;
    p[lfo(0) + 1] = .42f;
    p[lfo(0) + 2] = .85f;
    p[lfo(0) + 3] = 0;
    p[Lfo1Retrig] = 1;
    p[lfo(1)] = 1;
    p[lfo(1) + 2] = .8f;
    p[lfo(1) + 3] = 4;
    mod(0, FromWheel, ToCutoff, .3f);
    mod(1, awakth::mod::FilterA, ToPitch, .95f);
    mod(2, awakth::mod::FilterA, awakth::mod::Rate1, .48f);
    mod(3, awakth::mod::Lfo1, awakth::mod::FilterBalance, .65f);
    mod(4, awakth::mod::FilterB, awakth::mod::layerBase(1) + awakth::mod::Resonance, .25f);
    mod(5, FromLfo2, ToPan, .55f);
    mod(6, awakth::mod::FilterA, awakth::mod::Saturation, .45f);
    mod(7, awakth::mod::Lfo1, awakth::mod::PulseWidth, .6f);
    mod(8, FromWheel, awakth::mod::FilterBalance, .5f);
    p[Velocity] = .25f;
    p[Distortion] = .22f;
    p[Tone] = .52f;
    p[Phaser] = .48f;
    p[PhaserRate] = .22f;
    p[Chorus] = .3f;
    p[Echo] = .38f;
    p[Division] = 5;
    p[DelayPattern] = 5;
    p[Feedback] = .58f;
    p[Damp] = .42f;
    p[Reverb] = .62f;
    p[PreDelay] = 50;
    p[Tail] = .92f;
    p[Air] = .74f;
    p[Comp] = .28f;
    p[Master] = -2;
    macros({mod::Cutoff, .27f}, {mod::RouteDepth + 3, .30f}, {mod::AmpDecay, -.15f},
           {mod::Feedback, .34f});
    add("Gravity Downlifter", "FX");

    // Psy-trance morphing FX and rhythmic laser texture: a 12-step polymetric loop and
    // synced 1/16 S&H LFO snap between parallel resonant BP12 and HP24 filters, randomize
    // LFO 1 pitch chirps, warp delay time and deepen the phaser over note age.
    p = initial();
    p[osc(0) + Wave] = 2;
    p[osc(0) + Unison] = 5;
    p[osc(0) + Tune] = 0;
    p[osc(0) + Detune] = .38f;
    p[osc(0) + Width] = .9f;
    p[osc(0) + Gain] = .58f;
    p[osc(1) + Enabled] = 1;
    p[osc(1) + Wave] = 4;
    p[osc(1) + Unison] = 5;
    p[osc(1) + Tune] = 19;
    p[osc(1) + Detune] = .52f;
    p[osc(1) + Width] = 1;
    p[osc(1) + Gain] = .32f;
    p[osc(2) + Enabled] = 1;
    p[osc(2) + Wave] = 1;
    p[osc(2) + Unison] = 3;
    p[osc(2) + Tune] = -12;
    p[osc(2) + Detune] = .22f;
    p[osc(2) + Width] = .45f;
    p[osc(2) + Gain] = .42f;
    p[osc(3) + Enabled] = 1;
    p[osc(3) + Wave] = 3;
    p[osc(3) + Unison] = 3;
    p[osc(3) + Width] = 1;
    p[osc(3) + Gain] = .14f;
    p[FmA] = .28f;
    p[FilterRouting] = 1;
    p[FilterBalance] = 0;
    p[layer(0) + Type] = 2;
    p[layer(0) + Cutoff] = .42f;
    p[layer(0) + Resonance] = .82f;
    p[layer(0) + Drive] = .42f;
    p[layer(0) + Env] = .35f;
    p[layer(0) + Track] = .3f;
    amp(0, .14f, .72f, .85f, .76f);
    contour(0, .05f, .64f, .25f, .72f);
    p[layer(1) + Type] = 4;
    p[layer(1) + Cutoff] = .62f;
    p[layer(1) + Resonance] = .78f;
    p[layer(1) + Drive] = .38f;
    p[layer(1) + Env] = .25f;
    p[layer(1) + Track] = .2f;
    amp(1, .14f, .72f, .85f, .76f);
    contour(1, .08f, .58f, .3f, .72f);
    p[lfo(0)] = 0;
    p[lfo(0) + 1] = .78f;
    p[lfo(0) + 2] = .85f;
    p[lfo(0) + 3] = 0;
    p[lfo(1)] = 4;
    p[lfo(1) + 2] = .9f;
    p[lfo(1) + 3] = 1;
    p[Lfo2Retrig] = 1;
    p[Rate] = 2;
    p[Length] = 12;
    p[Gate] = .72f;
    p[Trance] = .55f;
    constexpr float psySteps[16] = {1,   .25f, .85f, 0,   .95f, .4f, 0,    .8f,
                                    .3f, 1,    .55f, .2f, 1,    .4f, .75f, .5f};
    for (int n = 0; n < 16; ++n)
        p[Step + n] = psySteps[n];
    mod(0, FromWheel, ToCutoff, .32f);
    mod(1, FromLfo2, awakth::mod::layerBase(0) + awakth::mod::Cutoff, .38f);
    mod(2, awakth::mod::StepRamp, awakth::mod::layerBase(1) + awakth::mod::Cutoff, -.34f);
    mod(3, awakth::mod::Lfo1, awakth::mod::oscBase(0) + awakth::mod::OscPitch, .18f);
    mod(4, FromLfo2, awakth::mod::Rate1, .42f);
    mod(5, awakth::mod::StepValue, awakth::mod::FilterBalance, .85f);
    mod(6, awakth::mod::Lfo1, awakth::mod::PulseWidth, .7f);
    mod(7, FromLfo2, ToPan, .65f);
    mod(8, FromWheel, awakth::mod::RouteDepth + 3, .6f);
    mod(9, awakth::mod::NoteAge, awakth::mod::Phaser, .55f);
    mod(10, awakth::mod::StepRamp, awakth::mod::DelayTime, .12f);
    p[Velocity] = .3f;
    p[Distortion] = .24f;
    p[Tone] = .62f;
    p[Phaser] = .35f;
    p[PhaserRate] = .42f;
    p[Chorus] = .25f;
    p[Echo] = .42f;
    p[Division] = 2;
    p[DelayPattern] = 9;
    p[DelaySwing] = .28f;
    p[Feedback] = .62f;
    p[Damp] = .28f;
    p[Reverb] = .5f;
    p[PreDelay] = 30;
    p[Tail] = .84f;
    p[Air] = .82f;
    p[Comp] = .22f;
    p[Master] = -2;
    macros({mod::FmA, .23f}, {mod::GateMix, .45f}, {mod::GateTime, .24f}, {mod::Delay, .24f});
    add("Psychedelic Morph", "FX");

    return result;
}
inline const auto programs = makePrograms();
} // namespace awakth
