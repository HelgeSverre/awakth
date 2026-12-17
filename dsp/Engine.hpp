#pragma once
#include "Effects.hpp"

namespace awakth {
struct Lfo {
    float phase = 0, hold = 0;
    uint32_t rng = 1;
    float next(const Patch &p, int i, float sr, float beat, float syncScale = 1) {
        float period = periods[int(p[i + 3])];
        phase += stride * (period > 0 ? syncScale / (period * beat) : hertz(p[i + 1]) / sr);
        if (phase >= 1) {
            phase -= 1;
            hold = randomBipolar(rng);
        }
        float y;
        switch (int(p[i])) {
        case 0:
            y = std::sin(phase * tau);
            break;
        case 1:
            y = 1 - 4 * std::abs(phase - .5f);
            break;
        case 2:
            y = phase * 2 - 1;
            break;
        case 3:
            y = phase < .5f ? 1 : -1;
            break;
        default:
            y = hold;
        }
        return p[i + 2] * y;
    }
};

struct LiveFilter {
    float cutoff[2]{.8f, .64f};
    float resonance[2]{.19f, .19f};
    float balance = 0;
    bool active = false;
};

class Engine {
    struct Key {
        int note = 0, channel = 0;
        float velocity = 0;
        bool down = false;
        uint64_t order = 0;
    };
    struct Channel {
        bool sustain = false;
        mod::Inputs cc{};
        std::array<float, 128> poly{};
        void read(mod::Inputs &in, const Patch &patch, int key) const {
            in[mod::Wheel] = std::max(patch[Wheel], cc[mod::Wheel]);
            in[mod::Bend] = std::clamp(patch[Bend] + cc[mod::Bend], -1.f, 1.f);
            in[mod::Pressure] = cc[mod::Pressure];
            // Like CC1, controller gestures can raise the programmed level
            // without overwriting the patch or the DAW automation lane.
            for (int n = 0; n < 4; ++n)
                in[mod::Macro1 + n] = std::max(patch[Macro + n], cc[mod::Macro1 + n]);
            in[mod::PolyPressure] = key < 0 ? 0 : poly[key];
            for (int j = mod::Breath; j < mod::SourceCount; ++j)
                in[j] = cc[j];
        }
    };
    std::array<Key, 128> keys{};
    std::array<Channel, 16> channels{};
    std::array<Voice, 16> voices{};
    Lfo lfos[2];
    Rack rack;
    Patch p = initial(), target = p, shared = p;
    mod::Shared sharedMod;
    LiveFilter liveFilter{};
    int lastChannel = 0;
    bool alternate = false;
    float sr = 48000, beat = 48000 * 60 / 138.f, smoothing = .03f, gateLevel = 1;
    int held = 0, counter = 0, step = -1;
    uint64_t age = 0, tick = 0;
    uint32_t rng = 0x88cf1;
    double phase = 0;
    bool gated = false;

    void sound(Key key, float scale = 1, int shift = 0) {
        int note = key.note + shift;
        if (note > 127)
            return;
        int limit = p[Mode] ? 1 : int(p[Polyphony]);
        Voice *choice = &voices[0];
        for (int i = 0; i < limit; ++i) {
            Voice &v = voices[i];
            if (v.note < 0) {
                choice = &v;
                break;
            }
            if (v.released != choice->released ? v.released : v.serial < choice->serial)
                choice = &v;
        }
        const bool legato = p[Mode] == 2 && choice->note >= 0 && !choice->released;
        choice->start(p, note, key.channel, key.velocity * scale, ++age, p[Mode] == 2);
        if (!legato) {
            for (int n = 0; n < 2; ++n) {
                if (p[Lfo1Retrig + n] > 0) {
                    lfos[n].phase = 0;
                    lfos[n].hold = randomBipolar(lfos[n].rng);
                }
            }
        }
        alternate = !alternate;
        choice->alternate = alternate ? 1.f : -1.f;
        counter = 0;
    }
    void releaseAll() {
        for (auto &v : voices)
            if (v.note >= 0)
                v.stop();
    }
    void newest() {
        if (!held) {
            releaseAll();
            return;
        }
        Key key = keys[0];
        for (int j = 1; j < held; ++j)
            if (keys[j].order > key.order)
                key = keys[j];
        if (voices[0].note != key.note || voices[0].channel != key.channel || voices[0].released)
            sound(key);
    }
    void replay() {
        releaseAll();
        step = -1;
        phase = 0;
        tick = 0;
        gated = false;
        if (!p[Arp]) {
            if (p[Mode])
                newest();
            else
                for (int i = 0; i < held; ++i)
                    sound(keys[i]);
        }
    }
    void erase(int i) {
        Key key = keys[i];
        for (int j = i + 1; j < held; ++j)
            keys[j - 1] = keys[j];
        --held;
        if (!p[Arp] && !p[Mode]) {
            // Release only when the last overlapping press of this key has ended.
            for (int j = 0; j < held; ++j)
                if (keys[j].note == key.note && keys[j].channel == key.channel)
                    return;
            for (auto &v : voices)
                if (v.note == key.note && v.channel == key.channel)
                    v.stop();
        }
        if (!held) {
            releaseAll();
            step = -1;
            tick = 0;
            phase = 0;
        }
    }
    void press(int channel, int note, int velocity) {
        if (held == int(keys.size())) {
            int oldest = 0;
            for (int j = 1; j < held; ++j)
                if (keys[j].order < keys[oldest].order)
                    oldest = j;
            erase(oldest);
        }
        int i = held++;
        while (i > 0 && keys[i - 1].note > note) {
            keys[i] = keys[i - 1];
            --i;
        }
        keys[i] = {note, channel, velocity / 127.f, true, ++age};
        if (!p[Arp])
            sound(keys[i]);
    }
    void lift(int channel, int note, int velocity) {
        for (auto &v : voices)
            if (v.channel == channel && v.note == note && !v.released)
                v.releaseVelocity = velocity / 127.f;
        for (int i = 0; i < held; ++i)
            if (keys[i].note == note && keys[i].channel == channel && keys[i].down) {
                keys[i].down = false;
                if (!channels[channel].sustain)
                    erase(i);
                if (p[Mode] && !p[Arp])
                    newest();
                return;
            }
    }
    void rhythm() {
        if (!held)
            return;
        int direction = int(p[Arp]);
        if (step < 0 || phase >= 1) {
            if (phase >= 1)
                phase -= 1;
            step = int(tick % int(p[Length]));
            gated = false;
            if (direction) {
                releaseAll();
                int total = held * int(p[Octaves]);
                int index = int(tick % total);
                if (direction == 2)
                    index = total - index - 1;
                if (direction == 3 && total > 1) {
                    int period = 2 * total - 2;
                    int k = int(tick % period);
                    index = k < total ? k : period - k;
                }
                if (direction == 4) {
                    randomBipolar(rng);
                    index = int(rng % total);
                }
                float velocity = p[Step + step];
                if (velocity > 0) {
                    if (direction == 5) {
                        for (int i = 0; i < held; ++i)
                            sound(keys[i], velocity, 12 * int(tick % int(p[Octaves])));
                    } else
                        sound(keys[index % held], velocity, 12 * (index / held));
                }
            }
            ++tick;
        }
        if (!gated && phase >= shared[Gate]) {
            gated = true;
            if (direction)
                releaseAll();
        }
        phase += 1.0 / (beat * beats[int(p[Rate])]);
    }
    void control() {
        for (int i = 0; i < Count; ++i)
            if (p[i] != target[i]) {
                p[i] += smoothing * (target[i] - p[i]);
                if (std::abs(p[i] - target[i]) < .00001f)
                    p[i] = target[i];
            }
        mod::Matrix matrix;
        matrix.read(p);
        mod::Inputs common{};
        common[mod::Constant] = 1;
        if (step >= 0) {
            common[mod::StepValue] = p[Step + step];
            common[mod::StepGate] = gated ? 0 : p[Step + step];
            common[mod::StepRamp] = float(std::clamp(phase, 0., 1.));
            common[mod::StepPosition] = std::min(1.f, step / std::max(1.f, p[Length] - 1));
        }
        // A single control tick of latency allows LFO cross-modulation and feedback.
        for (int n = 0; n < 2; ++n) {
            int i = lfo(n);
            shared[i] = p[i];
            shared[i + 3] = p[i + 3];
            float v = lfos[n].next(shared, i, sr, beat, sharedMod.syncScale[n]);
            common[mod::Lfo1 + n] = v;
            common[mod::Lfo1Positive + n] = (v + shared[i + 2]) * .5f;
        }
        shared = p;
        mod::Frame global;
        if (matrix.global) {
            // Prefer the latest held note. During release use the latest remaining voice.
            const Voice *lead = nullptr;
            for (auto &v : voices)
                if (v.note >= 0 &&
                    (!lead || (lead->released != v.released ? !v.released : v.serial > lead->serial)))
                    lead = &v;
            auto in = common;
            channels[lead ? lead->channel : lastChannel].read(in, p, lead ? lead->note : -1);
            if (lead) {
                lead->noteSources(in);
                const int n = p[osc(0) + Enabled] > .0001f || p[osc(1) + Enabled] > .0001f ? 0 : 1;
                in[mod::Amp] = in[mod::AmpA + n];
                in[mod::Filter] = in[mod::FilterA + n];
            }
            global = matrix.evaluate(in, true);
        }
        sharedMod.apply(shared, global, smoothing);
        for (auto &voice : voices)
            if (voice.note >= 0) {
                auto in = common;
                channels[voice.channel].read(in, p, voice.note);
                voice.control(shared, sr, matrix, in);
            }
        const Voice *focus = nullptr;
        for (const auto &v : voices)
            if (v.note >= 0 &&
                (!focus || (focus->released != v.released ? !v.released : v.serial > focus->serial)))
                focus = &v;
        if (focus) {
            liveFilter.active = true;
            for (int n = 0; n < 2; ++n) {
                liveFilter.cutoff[n] = focus->parts[n].liveCutoff;
                liveFilter.resonance[n] = focus->parts[n].liveRes;
            }
            liveFilter.balance = focus->liveBalance;
        } else {
            liveFilter.active = false;
        }
        rack.control(shared);
    }

  public:
    void prepare(double rate) {
        sr = std::isfinite(rate) ? std::clamp(float(rate), 8000.f, 384000.f) : 48000;
        smoothing = 1 - std::exp(-stride / (sr * .004f));
        rack.prepare(sr);
    }
    void reset(const Patch &patch) {
        keys = {};
        channels = {};
        voices = {};
        lfos[0] = {};
        lfos[1] = {};
        lfos[1].rng = 1789;
        for (auto &l : lfos)
            l.hold = randomBipolar(l.rng);
        rack.reset();
        held = counter = 0;
        step = -1;
        age = tick = 0;
        phase = 0;
        gated = false;
        gateLevel = 1;
        rng = 0x88cf1;
        update(patch, 0);
        p = shared = target;
        sharedMod = {};
        liveFilter = {};
        lastChannel = 0;
        alternate = false;
    }
    void update(const Patch &patch, double bpm) {
        for (int i = 0; i < Count; ++i)
            target[i] = specs[i].clamp(patch[i]);
        const bool restart =
            p[Mode] != target[Mode] || p[Arp] != target[Arp] || p[Polyphony] != target[Polyphony];
        for (int i = 0; i < Count; ++i)
            if (specs[i].integer() && !(i < osc(4) && i % OscSize == Enabled))
                p[i] = target[i];
        float tempo =
            std::isfinite(bpm) && bpm > 0 ? std::clamp(float(bpm), 40.f, 400.f) : target[Tempo];
        beat = sr * 60 / tempo;
        if (restart)
            replay();
    }
    void midi(uint8_t status, uint8_t data, uint8_t value) {
        if (status < 0x80 || status >= 0xf0 || data > 127 || value > 127)
            return;
        int channel = status & 15;
        Channel &ch = channels[channel];
        lastChannel = channel;
        switch (status & 240) {
        case 0x90:
            if (value) {
                ch.poly[data] = 0;
                press(channel, data, value);
                break;
            }
            [[fallthrough]];
        case 0x80:
            lift(channel, data, value);
            break;
        case 0xe0:
            ch.cc[mod::Bend] = ((int(value) << 7) + data - 8192) / 8192.f;
            break;
        case 0xa0:
            ch.poly[data] = value / 127.f;
            break;
        case 0xd0:
            ch.cc[mod::Pressure] = data / 127.f;
            break;
        case 0xb0:
            switch (data) {
            case 1:
                ch.cc[mod::Wheel] = value / 127.f;
                break;
            case 2:
                ch.cc[mod::Breath] = value / 127.f;
                break;
            case 4:
                ch.cc[mod::Foot] = value / 127.f;
                break;
            case 7:
                ch.cc[mod::Volume] = value / 127.f;
                break;
            case 10:
                ch.cc[mod::Balance] = (int(value) - 64) / 64.f;
                break;
            case 11:
                ch.cc[mod::Expression] = value / 127.f;
                break;
            case 16:
            case 17:
            case 18:
            case 19:
                ch.cc[mod::Macro1 + data - 16] = value / 127.f;
                break;
            case 64:
                ch.cc[mod::Pedal] = value / 127.f;
                break;
            case 74:
                ch.cc[mod::Timbre] = value / 127.f;
                break;
            }
            if (data == 64 || data == 121 || data == 123 || data == 120) {
                if (data == 64)
                    ch.sustain = value >= 64;
                else
                    ch = {};
                if (!ch.sustain) {
                    for (int i = held - 1; i >= 0; --i)
                        if (keys[i].channel == channel &&
                            (!keys[i].down || data == 120 || data == 123))
                            erase(i);
                    if (data == 120)
                        for (auto &v : voices)
                            if (v.channel == channel)
                                v = {};
                    if (p[Mode] && !p[Arp])
                        newest();
                }
            }
            break;
        }
    }
    Stereo sample() {
        rhythm();
        if (counter == 0)
            control();
        counter = (counter + 1) % stride;
        Stereo sum;
        for (auto &v : voices)
            if (v.note >= 0)
                sum += v.tick(p);
        float gain = step < 0 ? 1 : 1 - shared[Trance] * (1 - (gated ? 0 : p[Step + step]));
        gateLevel += (gain - gateLevel) * std::min(1.f, 800 / sr);
        return rack.process(sum * (.31f * gateLevel), shared, beat, sharedMod.delayScale);
    }
    fx::Motion effectMotion() const { return rack.motion(); }
    LiveFilter filterState() const { return liveFilter; }
    int voiceCount() const {
        int n = 0;
        for (auto &v : voices)
            if (v.note >= 0)
                ++n;
        return n;
    }
    int currentStep() const { return held && (p[Arp] || shared[Trance] > .001f) ? step : -1; }
    uint64_t keyboard(int firstNote = 48) const {
        uint64_t result = 0;
        for (int i = 0; i < held; ++i)
            if (keys[i].note >= firstNote && keys[i].note < firstNote + 36)
                result |= uint64_t(1) << (keys[i].note - firstNote);
        return result;
    }
};
} // namespace awakth
