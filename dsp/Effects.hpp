#pragma once
#include "Voice.hpp"
#include <vector>

namespace awakth {
struct DelayLine {
    std::vector<float> data;
    int head = 0;
    void prepare(int size) {
        data.assign(size, 0.f);
        head = 0;
    }
    void clear() {
        std::fill(data.begin(), data.end(), 0.f);
        head = 0;
    }
    void push(float x) {
        data[head] = x;
        if (++head == int(data.size()))
            head = 0;
    }
    float read(float delay) const {
        int count = int(data.size());
        float pos = head - std::clamp(delay, 1.f, float(count - 2));
        if (pos < 0)
            pos += count;
        int i = std::min(int(pos), count - 1);
        return data[i] + (pos - i) * (data[i + 1 == count ? 0 : i + 1] - data[i]);
    }
};
struct Smooth {
    float value = 0;
    float low(float input, float coefficient) {
        value += coefficient * (input - value);
        return value;
    }
};
struct Strip {
    Smooth tint, bass, treble, echo, lowCut;
    float stages[4]{};
    float process(float x, const Patch &p, float phase, float low, float high, float lowGain,
                  float highGain) {
        float drive = p[Distortion];
        float dirty = tint.low(clip(x * (1 + 12 * drive)), .06f + .9f * p[Tone]);
        x += drive * (dirty - x);
        float ph = x;
        for (auto &z : stages) {
            float v = z - phase * ph;
            z = ph + phase * v;
            ph = v;
        }
        x += .5f * p[Phaser] * (ph - x);
        float lo = bass.low(x, low), hi = x - treble.low(x, high);
        return x + lo * lowGain + hi * highGain;
    }
};
class Rack {
    DelayLine chorus[2], echo[2], room[8];
    Smooth damping[8], side;
    Strip strips[2];
    float sr = 48000, bottom = 0, top = 0, cross = 0;
    float sweep = 0, spin = 0, dt = 0, detector = 0, release = 0;
    float lowGain = 0, highGain = 0, gain = 0, phaserStep = 0, chorusStep = 0;

  public:
    void prepare(float sampleRate) {
        sr = sampleRate;
        for (auto &l : chorus)
            l.prepare(int(sr * .04f) + 3);
        for (auto &l : echo)
            l.prepare(int(sr * 3) + 3);
        constexpr float lengths[] = {.0297f, .0371f, .0411f, .0437f, .0313f, .0343f, .0397f, .0479f};
        for (int i = 0; i < 8; ++i)
            room[i].prepare(int(sr * lengths[i]) | 1);
        bottom = 1 - std::exp(-tau * 185 / sr);
        top = 1 - std::exp(-tau * 4100 / sr);
        cross = 1 - std::exp(-tau * 105 / sr);
        release = 1 - std::exp(-1 / (.115f * sr));
    }
    void reset() {
        for (auto &l : chorus)
            l.clear();
        for (auto &l : echo)
            l.clear();
        for (auto &l : room)
            l.clear();
        for (auto &filter : damping)
            filter = {};
        for (auto &strip : strips)
            strip = {};
        side = {};
        sweep = spin = detector = dt = 0;
    }
    void control(const Patch &p) {
        lowGain = std::exp2(p[Bass] / 6.0206f) - 1;
        highGain = std::exp2(p[Treble] / 6.0206f) - 1;
        gain = std::exp2(p[Master] / 6.0206f);
        phaserStep = hertz(p[PhaserRate]) / sr;
        chorusStep = hertz(p[ChorusRate]) / sr;
    }
    Stereo process(Stereo in, const Patch &p, float beatLength, float delayScale = 1) {
        sweep += phaserStep;
        if (sweep >= 1)
            --sweep;
        spin += chorusStep;
        if (spin >= 1)
            --spin;
        const float phase = .71f + .245f * std::sin(tau * sweep);
        float c[2] = {in.l, in.r};
        float wet[2];
        const float target = std::min(3.f * sr, beats[int(p[Division])] * beatLength * delayScale);
        if (dt == 0)
            dt = target;
        dt += (target - dt) * (.00045f * 48000 / sr);
        for (int i = 0; i < 2; ++i) {
            auto &s = strips[i];
            float x = s.process(c[i], p, phase, bottom, top, lowGain, highGain);
            float delay = sr * (.011f + .0035f * std::sin(tau * (spin + i * .31f)));
            float mod = chorus[i].read(delay);
            chorus[i].push(x);
            c[i] = x + p[Chorus] * .5f * (mod - x);
            wet[i] = s.echo.low(echo[i].read(dt), .05f + .9f * (1 - p[Damp]));
        }
        echo[0].push(.5f * (c[0] + c[1]) + p[Feedback] * wet[1]);
        echo[1].push(p[Feedback] * wet[0]);
        float send[2];
        for (int i = 0; i < 2; ++i) {
            c[i] += p[Echo] * wet[i];
            send[i] = c[i] - strips[i].lowCut.low(c[i], cross);
        }
        // Eight delay lines mixed with an energy-preserving Householder reflection.
        float taps[8], sum = 0;
        for (int i = 0; i < 8; ++i) {
            taps[i] = damping[i].low(room[i].data[room[i].head], .14f + .8f * p[Air]);
            sum += taps[i];
        }
        for (int i = 0; i < 8; ++i) {
            float input = send[i % 2] * (i < 4 ? .34f : -.34f);
            room[i].push(input + (.46f + .497f * p[Tail]) * (taps[i] - .25f * sum));
        }
        c[0] += p[Reverb] * (taps[0] - taps[2] + taps[5] - taps[7]);
        c[1] += p[Reverb] * (taps[1] - taps[3] + taps[6] - taps[4]);
        float bassSide = side.low((c[0] - c[1]) * .5f, cross);
        c[0] -= bassSide;
        c[1] += bassSide;
        float peak = std::max(std::abs(c[0]), std::abs(c[1]));
        detector += (peak - detector) * (peak > detector ? std::min(1.f, 500 / sr) : release);
        float reduction = std::max(0.f, detector - .16f) * p[Comp] * 6;
        float level = gain * (1 + p[Comp] * .7f) / std::sqrt(1 + reduction);
        return {clip(c[0] * level), clip(c[1] * level)};
    }
};
} // namespace awakth
