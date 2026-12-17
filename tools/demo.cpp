// Eight bars at 138 BPM, played entirely by Awakth. No external effects or samples.
#include "Engine.hpp"
#include "Programs.hpp"
#include <fstream>
#include <iostream>
#include <vector>

using namespace awakth;
int main(int argc, char **argv) {
    constexpr int sr = 48000, bpm = 138;
    constexpr double tick = sr * 60.0 / bpm / 4;
    constexpr int frames = int(tick * 128) + sr * 3;
    // F# minor, D major, A major, E major.
    const int harmony[4][4] = {
        {54, 61, 69, 73}, {50, 57, 66, 73}, {52, 57, 64, 73}, {52, 59, 68, 71}};
    const int melody[] = {1, -1, 3, 2, -1, 1, 2, -1, 3, 2, -1, 3, 1, -1, 2, -1};
    Engine lead, pad;
    lead.prepare(sr);
    pad.prepare(sr);
    Patch patch = programs[3].patch;
    lead.reset(patch);
    pad.reset(programs[6].patch);
    std::vector<Stereo> audio(frames);
    int next = 0, previous = -1;
    float peak = 0;
    for (int frame = 0; frame < frames; ++frame) {
        if (next <= 128 && frame >= int(next * tick)) {
            if (previous >= 0)
                lead.midi(0x80, previous, 0);
            previous = -1;
            int chord = (next / 16) % 4;
            if (next % 16 == 0) {
                if (next)
                    for (int key : harmony[(chord + 3) % 4])
                        pad.midi(0x80, key, 0);
                if (next < 128)
                    for (int key : harmony[chord])
                        pad.midi(0x90, key, 85);
            }
            if (next < 128) {
                float t = std::clamp((next - 32) / 38.f, 0.f, 1.f);
                patch[layer(0) + Cutoff] = .42f + .48f * t;
                patch[layer(0) + Env] = .74f - .6f * t;
                patch[layer(0) + Sustain] = .12f + .84f * t;
                patch[osc(0) + Detune] = .41f + .16f * t;
                patch[osc(1) + Enabled] = next >= 64;
                patch[osc(1) + Gain] = .28f;
                lead.update(patch, bpm);
                int degree = melody[next % 16];
                if (degree >= 0) {
                    previous = harmony[chord][degree] + (next % 16 == 12 ? 12 : 0);
                    lead.midi(0x90, previous, next % 4 ? 103 : 119);
                }
            }
            ++next;
        }
        Stereo v = lead.sample();
        v += pad.sample() * .36f;
        audio[frame] = v * std::min(1.f, (frames - frame) / 24000.f);
        peak = std::max({peak, std::abs(v.l), std::abs(v.r)});
    }
    if (!std::isfinite(peak) || peak < .01f)
        return 1;
    std::ofstream file(argc > 1 ? argv[1] : "Awakth.wav", std::ios::binary);
    auto word = [&](uint32_t v, int bytes) {
        for (int i = 0; i < bytes; ++i)
            file.put(char((v >> (8 * i)) & 255));
    };
    file << "RIFF";
    word(frames * 4 + 36, 4);
    file << "WAVEfmt ";
    word(16, 4);
    word(1, 2);
    word(2, 2);
    word(sr, 4);
    word(sr * 4, 4);
    word(4, 2);
    word(16, 2);
    file << "data";
    word(frames * 4, 4);
    for (auto s : audio)
        for (float v : {s.l, s.r})
            word(uint16_t(int16_t(v * 29000 / peak)), 2);
    std::cout << "Rendered " << frames << " stereo frames, raw peak " << peak << "\n";
    return file ? 0 : 1;
}
