#pragma once
#include "Parameters.hpp"
namespace awakth {
struct Program {
    const char *name;
    const char *kind;
    Patch patch;
    bool column = false; // Starts a new column in the program menu.
};
inline auto makePrograms() {
    std::array<Program, 44> result{};
    int count = 0;
    bool split = false;
    Patch p = initial();
    auto add = [&](const char *name, const char *kind) {
        result[count++] = {name, kind, p, split};
        split = false;
    };
    auto column = [&] { split = true; };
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
    // Leads keep the default wheel vibrato and thicken the stack as it rises.
    mod(1, FromWheel, ToDetune, .2f);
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
    add("Northern Line", "Lead");
    p[Mode] = 2;
    p[Glide] = .47f;
    p[osc(1) + Tune] = 7;
    p[osc(1) + Wave] = 2;
    p[Distortion] = .34f;
    p[layer(0) + Resonance] = .48f;
    p[layer(0) + Env] = .46f;
    p[layer(0) + Cutoff] = .6f;
    mod(1, FromWheel, ToCutoff, .12f);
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
    add("Afterimage", "Pluck");
    p[osc(1) + Enabled] = 1;
    p[osc(1) + Wave] = 0;
    p[osc(1) + Tune] = 19;
    p[osc(1) + Gain] = .56f;
    p[layer(0) + Resonance] = .36f;
    p[Reverb] = .4f;
    add("Ice Bell", "Pluck");
    p[Arp] = 3;
    p[Octaves] = 2;
    p[Rate] = 2;
    p[Step + 5] = p[Step + 12] = 0;
    p[Echo] = .21f;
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
    add("Polar Drift", "Pad");
    p[Trance] = .95f;
    p[Step + 2] = p[Step + 6] = p[Step + 11] = p[Step + 14] = 0;
    p[layer(0) + Attack] = .42f;
    p[Phaser] = .31f;
    p[Reverb] = .24f;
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
    add("Glass Shimmer", "Pad");

    // Resonant saws swept by a two-bar triangle and a slow phaser.
    p = initial();
    p[osc(0) + Detune] = .45f;
    p[osc(0) + Gain] = .7f;
    p[osc(2) + Enabled] = 1;
    p[osc(2) + Gain] = .3f;
    p[layer(0) + Cutoff] = .5f;
    p[layer(0) + Resonance] = .55f;
    p[layer(0) + Env] = .25f;
    amp(0, .62f, .8f, 1, .86f);
    contour(0, .88f, .9f, .6f, .86f);
    p[layer(1) + Cutoff] = .45f;
    p[layer(1) + Resonance] = .2f;
    p[layer(1) + Env] = 0;
    amp(1, .62f, .8f, 1, .86f);
    p[lfo(1)] = 1;
    p[lfo(1) + 3] = 6;
    mod(0, FromWheel, ToResonance, .22f);
    mod(1, FromLfo2, ToCutoff, .32f);
    mod(2, FromWheel, ToCutoff, .1f);
    p[Phaser] = .4f;
    p[PhaserRate] = .12f;
    p[Chorus] = .2f;
    p[Echo] = .12f;
    p[Reverb] = .45f;
    p[Tail] = .78f;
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
    add("Dark Saws", "Pad");

    // Two fixed band-pass formants near 800 Hz and 1.2 kHz, no key tracking.
    p = initial();
    p[osc(0) + Detune] = .3f;
    p[osc(2) + Enabled] = 1;
    p[osc(2) + Unison] = 7;
    p[osc(2) + Tune] = 0;
    p[osc(2) + Detune] = .3f;
    p[osc(2) + Gain] = .84f;
    for (int n = 0; n < 2; ++n) {
        int i = layer(n);
        p[i + Type] = 2;
        p[i + Cutoff] = n ? .593f : .534f;
        p[i + Resonance] = .55f;
        p[i + Env] = p[i + Track] = 0;
        amp(n, .6f, .8f, 1, .8f);
    }
    // The wheel shifts both formants up for a brighter vowel and deepens the vibrato.
    mod(0, FromWheel, ToVibrato, .4f);
    mod(1, FromAmpEnv, ToVibrato, .2f);
    mod(2, FromWheel, ToCutoff, .1f);
    p[Chorus] = .4f;
    p[Echo] = .1f;
    p[Reverb] = .55f;
    p[Tail] = .84f;
    p[Air] = .55f;
    p[Comp] = .15f;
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
    add("Sidechain Pump", "Pad");

    p = initial();
    p[osc(0) + Wave] = 1;
    p[osc(0) + Unison] = 3;
    p[osc(0) + Detune] = .24f;
    p[layer(0) + Attack] = .48f;
    p[Echo] = .39f;
    p[Reverb] = .42f;
    p[Division] = 6;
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
    add("Wide Awake", "Dry stack");
    p = initial();
    p[osc(0) + Unison] = 1;
    p[layer(0) + Type] = 5;
    p[layer(0) + Drive] = 0;
    p[Chorus] = p[Echo] = p[Reverb] = p[Comp] = p[Treble] = 0;
    p[layer(0) + Sustain] = 1;
    add("Init Saw", "Utility");

    column();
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
    add("Resonant Offbeat", "Bass");

    // Driven saw and pulse stacks through a band-pass around 250-400 Hz, with the bass shelf
    // at -12 dB: no sub of its own. Play the same notes on Clean Sub underneath.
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
    p[layer(0) + Type] = 2;
    p[layer(0) + Cutoff] = .42f;
    p[layer(0) + Resonance] = .35f;
    p[layer(0) + Drive] = .5f;
    p[layer(0) + Env] = .3f;
    p[layer(0) + Track] = .4f;
    amp(0, .08f, .7f, .85f, .4f);
    contour(0, 0, .62f, .35f, .5f);
    dry();
    p[Mode] = 1;
    p[Glide] = 0;
    p[Velocity] = .3f;
    p[Distortion] = .2f;
    p[Tone] = .45f;
    p[Bass] = -12;
    p[Treble] = 0;
    p[Comp] = .3f;
    p[Master] = 6;
    mod(0, FromWheel, ToCutoff, .2f);
    mod(1, FromVelocity, ToCutoff, .05f);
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
    p[layer(1) + Type] = 5;
    amp(1, .1f, .7f, 1, .45f);
    p[lfo(1)] = 1;
    p[lfo(1) + 3] = 4;
    mod(0, FromWheel, ToDetune, .3f);
    mod(1, FromLfo2, ToCutoff, .1f);
    mod(2, FromWheel, ToCutoff, .12f);
    dry();
    p[Reverb] = .06f;
    p[Tail] = .4f;
    p[Mode] = 2;
    p[Glide] = .45f;
    p[Distortion] = .25f;
    p[Tone] = .45f;
    p[Treble] = 0;
    p[Comp] = .3f;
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
    add("Clean Sub", "Bass");

    // At pitch, resonant and legato: overlapping notes slide, velocity accents open the filter.
    p = initial();
    p[osc(0) + Unison] = 1;
    p[osc(0) + Gain] = .8f;
    p[layer(0) + Cutoff] = .38f;
    p[layer(0) + Resonance] = .78f;
    p[layer(0) + Drive] = .45f;
    p[layer(0) + Env] = .55f;
    p[layer(0) + Track] = .35f;
    amp(0, .05f, .62f, .7f, .35f);
    contour(0, 0, .56f, .05f, .4f);
    mod(0, FromWheel, ToResonance, .2f);
    mod(1, FromVelocity, ToCutoff, .2f);
    mod(2, FromWheel, ToCutoff, .15f);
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
    add("Acid Slide", "Bass");

    // Sequenced basses: hold notes and the arpeggiator or trance gate plays the line. Each
    // reuses a playable bass voice from the previous column.
    column();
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
    add("Triplet Roller", "Arp bass");

    // Offbeat eighths from a held note, with the first offbeat of each bar accented.
    from("Resonant Offbeat");
    p[Arp] = 1;
    p[Rate] = 4;
    p[Gate] = .7f;
    for (int n = 0; n < 16; ++n)
        p[Step + n] = n % 2 == 0 ? 0 : n % 8 == 1 ? 1 : .8f;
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

    // A lead, stab, arp, gate and riser, appended in their own column to keep program indices.
    // Mono pulse lead with portamento over a square an octave down. Aftertouch adds vibrato too.
    column();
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
    p[Feedback] = .3f;
    p[Reverb] = .42f;
    p[Tail] = .78f;
    p[Comp] = .2f;
    mod(0, FromWheel, ToCutoff, .2f);
    mod(1, FromVelocity, ToCutoff, .06f);
    p[Master] = -3;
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
    p[Feedback] = .45f;
    p[Reverb] = .35f;
    mod(0, FromWheel, ToCutoff, .2f);
    mod(1, FromVelocity, ToCutoff, .08f);
    add("Climbing Arp", "Arp");

    // Syncopated sixteenth gate on bright supersaw chords. The echo fills the gaps.
    p = initial();
    p[osc(0) + Unison] = 9;
    p[osc(0) + Detune] = .55f;
    p[osc(0) + Width] = 1;
    p[osc(0) + Gain] = .75f;
    p[osc(1) + Enabled] = 1;
    p[osc(1) + Unison] = 7;
    p[osc(1) + Detune] = .45f;
    p[osc(1) + Gain] = .3f;
    p[layer(0) + Cutoff] = .78f;
    p[layer(0) + Resonance] = .15f;
    p[layer(0) + Env] = .1f;
    amp(0, .1f, .8f, 1, .5f);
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
    add("Noise Riser", "FX");

    return result;
}
inline const auto programs = makePrograms();
} // namespace awakth
