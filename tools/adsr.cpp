// Offline measurements of the actual per-sample envelopes. No audio driver or plugin host.
#include "Engine.hpp"
#include "Programs.hpp"
#include <cstdio>
using namespace awakth;

namespace {
constexpr int rate = 48000;
constexpr double step = 60.0 / 138.0 / 4;
constexpr double gate = .68;
constexpr int frames(double time, int sr = rate) {
    return int(time * sr + .5);
}

bool enabled(const Patch &p, int part) {
    return p[osc(2 * part) + Enabled] || p[osc(2 * part + 1) + Enabled];
}

// Compare the same isolated note for each patch, before the sequencer and effects.
// Both envelopes run even if a filter is bypassed or its depth is zero.
void phrase(const Program &program) {
    const auto &p = program.patch;
    Voice v;
    v.start(p, 60, 0, 1, 1, false);
    int frame = 0;
    mod::Matrix matrix;
    matrix.read(p);
    auto tick = [&] {
        if (frame % stride == 0)
            v.control(p, rate, matrix, {});
        v.tick(p);
        ++frame;
    };
    const int off = frames(gate * step);
    while (frame < off)
        tick();
    const double atOff[] = {v.parts[0].amp.value, v.parts[1].amp.value};
    v.stop();
    int silent[2]{};
    float next[2]{};
    while (v.note >= 0 && frame - off < rate * 12) {
        tick();
        for (int n : {0, 1}) {
            const auto &amp = v.parts[n].amp;
            if (amp.phase == Envelope::Silent && !silent[n])
                silent[n] = frame - off;
            if (frame == frames(step))
                next[n] = amp.value;
        }
    }
    for (int n : {0, 1}) {
        if (!enabled(p, n))
            continue;
        const int i = layer(n);
        std::printf("\"%s\",%c", program.name, 'A' + n);
        for (int j : {i + Attack, i + FAttack})
            std::printf(",%.3f,%.3f,%.1f,%.3f", 1000 * seconds(p[j]), 1000 * seconds(p[j + 1]),
                        100 * p[j + 2], 1000 * seconds(p[j + 3]));
        std::printf(",%.6f,%.6f,%.3f,%.3f\n", atOff[n], next[n], 1000.0 * silent[n] / rate,
                    1000.0 * (frame - off) / rate);
    }
}

// Sustain automation after a one-second hold, using Engine::control's smoothing.
double sustainEdit(int sr) {
    auto p = initial();
    const int i = layer(0);
    Envelope e;
    e.configure(p, i + Attack, sr);
    e.begin();
    float s = p[i + Sustain];
    for (int j = 0; j < sr; ++j)
        e.tick(s);
    const float smoothing = 1 - std::exp(-stride / (sr * .004f));
    for (int j = 0; j < frames(.020, sr); ++j) {
        if (j % stride == 0)
            s += smoothing * (.4f - s);
        e.tick(s);
    }
    return e.value;
}

void timing(int sr) {
    int count = 0, stuck = 0;
    double worst = 0;
    for (const auto &program : programs) {
        const auto &p = program.patch;
        for (int n : {0, 1}) {
            if (!enabled(p, n))
                continue;
            for (int i : {layer(n) + Attack, layer(n) + FAttack}) {
                Envelope e;
                e.configure(p, i, sr);
                e.begin();
                // Two decay times leave exp(-10) of the initial gap, below the hold threshold.
                const int end = frames(seconds(p[i]) + 2.0 * seconds(p[i + 1]), sr) + 4;
                const float target = p[i + 2];
                for (int j = 0; j < end && e.phase != Envelope::Hold; ++j)
                    e.tick(target);
                ++count;
                const auto previous = e.value;
                e.tick(target);
                if (e.phase == Envelope::Fall && e.value == previous) {
                    ++stuck;
                    worst = std::max(worst, std::abs(double(e.value) - target));
                }
            }
        }
    }
    auto p = initial();
    const int i = layer(0) + Attack;
    p[i] = 1;
    Envelope e;
    e.configure(p, i, sr);
    e.begin();
    int samples = 0;
    while (e.phase == Envelope::Rise && samples < sr * 10) {
        e.tick(1);
        ++samples;
    }
    std::fprintf(stderr,
                 "%6d Hz   max attack %8.3f ms   stalled decays %2d/%d   largest error %.5f pp"
                 "   sustain after 20 ms %.2f%%\n",
                 sr, samples * 1000.0 / sr, stuck, count, worst * 100, sustainEdit(sr) * 100);
}
} // namespace

int main() {
    std::puts("program,layer,amp_A_ms,amp_D_ms,amp_S_pct,amp_R_ms,filter_A_ms,filter_D_ms,"
              "filter_S_pct,filter_R_ms,amp_at_off,amp_at_next_step,amp_silent_ms_after_off,"
              "voice_free_ms_after_off");
    for (const auto &program : programs)
        phrase(program);
    for (int sr : {44100, 48000, 96000, 192000, 384000})
        timing(sr);
}
