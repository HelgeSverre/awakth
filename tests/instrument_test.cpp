#include "ComputerKeyboard.hpp"
#include "EffectPlots.hpp"
#include "Engine.hpp"
#include "EnvelopeEdit.hpp"
#include "Layout.hpp"
#include "ProgramMenu.hpp"
#include "Programs.hpp"
#include "QuickMod.hpp"
#include "Tail.hpp"
#include "UserPresets.hpp"
#include <chrono>
#include <complex>
#include <cstdlib>
#include <iostream>
#include <set>

using namespace awakth;
#define CHECK(expr)                                                                                  \
    do {                                                                                             \
        if (!(expr)) {                                                                               \
            std::cerr << __FILE__ << ":" << __LINE__ << " failed " << #expr << "\n";                 \
            std::exit(1);                                                                            \
        }                                                                                            \
    } while (false)

struct Energy {
    double left = 0, right = 0, sum = 0, diff = 0, dc = 0;
    float peak = 0;
    int samples = 0;
    void add(Stereo s) {
        CHECK(std::isfinite(s.l) && std::isfinite(s.r));
        peak = std::max({peak, std::abs(s.l), std::abs(s.r)});
        CHECK(peak <= 1.00001f);
        left += s.l * s.l;
        right += s.r * s.r;
        sum += (s.l + s.r) * (s.l + s.r);
        diff += (s.l - s.r) * (s.l - s.r);
        dc += s.l;
        ++samples;
    }
    double rms() const { return std::sqrt((left + right) / (2 * samples)); }
};
Patch preset(const std::string &name) {
    for (auto &prog : programs)
        if (name == prog.name)
            return prog.patch;
    std::cerr << "Missing program " << name << "\n";
    std::exit(1);
}
Patch initSaw() {
    auto patch = preset("Init Saw");
    // The DSP tests add the modulation routes they need to the dry saw.
    for (int n = 0; n < mod::routes; ++n) {
        const int id = route(n);
        if (patch[id] >= mod::Macro1 && patch[id] <= mod::Macro4)
            patch[id] = mod::Off;
    }
    return patch;
}
Energy measure(Engine &e, int length) {
    Energy s;
    for (int i = 0; i < length; ++i)
        s.add(e.sample());
    return s;
}
void computerKeyboard() {
    ComputerKeyboard keys;
    Engine engine;
    engine.prepare(48000);
    engine.reset(initSaw());
    int events = 0;
    auto send = [&](int pitch, int velocity) {
        ++events;
        engine.midi(velocity ? 0x9e : 0x8e, pitch, velocity);
    };
    CHECK(keys.firstNote() == 48 && keys.label(60) == 'A' && keys.label(61) == 'W');
    CHECK(!keys.handle('q', true, send));
    for (char key : std::string_view("aADg"))
        CHECK(keys.handle(key, true, send));
    CHECK(events == 3);
    CHECK(engine.keyboard() == ((1u << 12) | (1u << 16) | (1u << 19)));
    CHECK(measure(engine, 2048).rms() > .01);
    keys.handle('D', false, send);
    CHECK(engine.keyboard() == ((1u << 12) | (1u << 19)));
    keys.handle('x', true, send);
    keys.handle('x', true, send);
    CHECK(keys.firstNote() == 60 && keys.label(72) == 'A');
    keys.handle('a', false, send);
    CHECK(engine.keyboard(keys.firstNote()) == (1u << 7));
    keys.releaseAll(send);
    CHECK(events == 6 && engine.keyboard() == 0);

    // K and a newly transposed A can share the same pitch.
    keys.handle('k', true, send);
    keys.handle('x', true, send);
    keys.handle('a', true, send);
    keys.handle('k', false, send);
    CHECK(events == 7 && engine.keyboard(keys.firstNote()) == (1u << 12));
    keys.releaseAll(send);
    CHECK(events == 8 && engine.keyboard(keys.firstNote()) == 0);
    for (char key : std::string_view("zx")) {
        for (int n = 0; n < 12; ++n) {
            keys.handle(key, true, send);
            keys.handle(key, false, send);
        }
        CHECK(keys.firstNote() == (key == 'z' ? 12 : 84));
        keys.handle(U'ø', true, send);
        CHECK(engine.keyboard(keys.firstNote()) == (1u << 28));
        keys.releaseAll(send);
        CHECK(engine.keyboard(keys.firstNote()) == 0);
    }
}
void envelopeEditing() {
    const int attack = layer(0) + Attack;
    CHECK(display(attack, timeFromMs(1.57f)) == "1.6 ms");
    CHECK(envelopeDetail(attack, timeFromMs(1.57f)) == "1.57 ms");
    CHECK(display(attack, timeFromMs(1.72f)) == "1.7 ms");
    CHECK(display(attack, timeFromMs(2.46f)) == "2.5 ms");
    CHECK(display(attack, timeFromMs(120)) == "120 ms");
    CHECK(display(attack, timeFromMs(2500)) == "2.50 s");
    CHECK(seconds(1 / EnvelopePlot::timeDrag) / seconds(0) < 1.06f);
    CHECK(seconds(1 / EnvelopePlot::valueDrag) / seconds(0) < 1.03f);
    CHECK(std::abs(seconds(nudgeTime(timeFromMs(10), -1)) - .0099f) < 1.e-7f);
    CHECK(std::abs(seconds(nudgeTime(timeFromMs(1000), -1)) - .999f) < 1.e-6f);
    CHECK(nudgeTime(0, -1) == 0 && nudgeTime(1, 1) == 1);
    EnvelopeEdit edit;
    edit.id = attack;
    float input = 0;
    for (auto text : {"", ".", "0", "0.99", "8192.01"}) {
        edit.text = text;
        CHECK(!edit.parse(input));
    }
    for (float ms : {1.f, 10.f, 1000.f, 8192.f}) {
        edit.text = std::to_string(int(ms));
        CHECK(edit.parse(input) && std::abs(seconds(input) * 1000 - ms) < .001f);
    }
    edit.id = layer(1) + FSustain;
    edit.text = "0";
    CHECK(edit.parse(input) && input == 0);
    edit.text = "100";
    CHECK(edit.parse(input) && input == 1);
    // Hit areas must remain separate when a short envelope is flat at either limit.
    for (int mask = 0; mask < 16; ++mask) {
        const EnvelopePlot plot(0, 0, mask & 1, (mask >> 1) & 1, (mask >> 2) & 1, (mask >> 3) & 1);
        float right = 0;
        for (auto point : {plot.attack, plot.decay, plot.sustain, plot.release}) {
            auto r = point.hit();
            CHECK(r.x >= right && r.x + r.w <= EnvelopePlot::width);
            CHECK(r.y >= 0 && r.y + r.h <= EnvelopePlot::height);
            right = r.x + r.w;
        }
    }
}
void envelopeTiming() {
    for (int sr : {44100, 48000, 96000, 192000, 384000}) {
        for (int i : {layer(0) + Attack, layer(1) + FAttack}) {
            for (float time : {0.f, .62f, 1.f}) {
                Patch p = initial();
                p[i] = p[i + 1] = time;
                Envelope e;
                e.configure(p, i, sr);
                e.begin();
                const double frames = double(sr) * seconds(time);
                int attack = 0;
                while (e.phase == Envelope::Rise && attack < frames + 2) {
                    e.tick(.85f);
                    ++attack;
                }
                CHECK(e.phase == Envelope::Fall && std::abs(attack - frames) <= 1);
                for (int j = 0; j < 2 * frames && e.phase != Envelope::Hold; ++j)
                    e.tick(.85f);
                CHECK(e.phase == Envelope::Hold);
                CHECK(e.tick(.4f) == .4f);

                // Key-up partway through a rise must release from the current level.
                e = {};
                e.begin();
                e.configure(p, i, sr);
                for (int j = 0; j < frames / 2; ++j)
                    e.tick(.85f);
                const double atOff = e.value;
                e.stop();
                p[i + 3] = timeFromMs(100);
                e.configure(p, i, sr);
                CHECK(e.value == atOff && e.phase == Envelope::End);
                for (int j = 0; j < sr / 20; ++j)
                    e.tick(.85f);
                CHECK(std::abs(e.value / atOff - std::exp(-4.0)) < 1.e-6);
                for (int j = 0; j < sr / 10; ++j)
                    e.tick(.85f);
                CHECK(e.phase == Envelope::Silent && e.value == 0);
            }
        }
    }
    auto p = preset("First Light");
    p[layer(0) + Release] = timeFromMs(120);
    CHECK(preset("First Light Tight") == p);
    p = preset("Afterimage");
    p[layer(0) + Decay] = timeFromMs(160);
    CHECK(preset("Afterimage Short") == p);
    p = preset("Polar Drift");
    p[layer(0) + Attack] = p[layer(1) + Attack] = timeFromMs(380);
    CHECK(preset("Polar Drift Fast") == p);
}
void schema() {
    std::set<std::string> symbols;
    for (const auto &s : specs) {
        CHECK(!s.symbol.empty() && symbols.insert(s.symbol).second);
        CHECK(s.clamp(s.def) == s.def);
        CHECK(s.clamp(NAN) == s.def);
        CHECK(std::abs(s.value(s.norm(s.def)) - s.def) < .0001f);
    }
    std::set<std::string> titles;
    for (auto &prog : programs) {
        CHECK(prog.name && prog.kind && titles.insert(prog.name).second);
        // A kind outside every menu group would hide the program.
        CHECK(programGroup(prog) >= 0);
        for (int i = 0; i < Count; ++i) {
            CHECK(specs[i].clamp(prog.patch[i]) == prog.patch[i]);
            CHECK(!display(i, prog.patch[i]).empty());
        }
    }
    int numBlack = 0;
    for (int n = 0; n < 36; ++n) {
        auto r = keyRect(n);
        CHECK(r.x >= 0 && r.x + r.w <= W && r.y + r.h <= H);
        CHECK(keyAt(r.cx(), r.y + r.h - 10) == n);
        numBlack += black(n);
    }
    CHECK(numBlack == 15 && keyAt(0, 0) == -1);
    std::cout << Count << " unique parameters and " << programs.size() << " presets\n";
}
void alias() {
    // Coherent high saw test. Subtract all harmonics below Nyquist by projection.
    constexpr int size = 4096, bin = 427;
    constexpr int harmonics = (size / 2) / bin;
    double power[2]{};
    std::complex<double> bins[2][harmonics + 1]{};
    for (int i = 0; i < size; ++i) {
        float t = float((i * bin) % size) / size;
        double signal[] = {2 * t - 1, saw(t, float(bin) / size)};
        for (int j = 0; j < 2; ++j) {
            power[j] += signal[j] * signal[j] / size;
            for (int k = 0; k <= harmonics; ++k)
                bins[j][k] += std::polar(1.0, 6.283185307179586 * k * t) * (signal[j] / size);
        }
    }
    for (int j = 0; j < 2; ++j)
        for (int k = 0; k <= harmonics; ++k)
            power[j] -= std::norm(bins[j][k]) * (k ? 2 : 1);
    CHECK(power[1] > 0 && power[1] < power[0] * .12);
    std::cout << "High saw out-of-harmonic power reduction " << 10 * std::log10(power[0] / power[1])
              << " dB\n";
}
void programMenuLayout() {
    const auto lines = programMenu();
    std::vector<int> seen(programs.size());
    std::vector<int> order;
    for (const auto &line : lines)
        if (line.program >= 0) {
            ++seen[line.program];
            order.push_back(line.program);
        }
    for (int count : seen)
        CHECK(count == 1);
    // Each column fits the window and the menu fits beside the header's program name.
    for (float height : programColumnHeights(lines))
        CHECK(height <= H - 10);
    CHECK(290 * programColumnHeights(lines).size() <= W - 16);
    // A variation follows its original.
    auto at = [&](const char *name) {
        for (size_t i = 0; i < order.size(); ++i)
            if (std::string(programs[order[i]].name) == name)
                return int(i);
        return -1;
    };
    CHECK(at("First Light Tight") == at("First Light") + 1);
    CHECK(at("Afterimage Short") == at("Afterimage") + 1);
    CHECK(at("Polar Drift Fast") == at("Polar Drift") + 1);
}
void presets() {
    Engine e;
    for (int sr : {44100, 48000, 96000}) {
        e.prepare(sr);
        for (auto &prog : programs) {
            e.reset(prog.patch);
            CHECK(measure(e, 64).peak == 0);
            for (int key : {50, 57, 66, 73})
                e.midi(0x90, key, 105);
            auto s = measure(e, sr / 2);
            CHECK(s.rms() > .001);
            if (sr == 48000)
                std::cout << prog.name << "  peak " << s.peak << "  RMS " << s.rms() << "\n";
            e.midi(0xb0, 123, 0);
            CHECK(e.keyboard() == 0);
        }
    }
}
void modWheel() {
    // Every factory patch gives the mod wheel an audible job. Renders are deterministic
    // after reset, so any difference comes from the wheel.
    Engine e;
    e.prepare(48000);
    for (auto &prog : programs) {
        std::vector<Stereo> down;
        double energy = 0, change = 0;
        for (float wheel : {0.f, 1.f}) {
            Patch p = prog.patch;
            p[Wheel] = wheel;
            e.reset(p);
            for (int key : {45, 57, 64})
                e.midi(0x90, key, 100);
            for (int i = 0; i < 24000; ++i) {
                Stereo s = e.sample();
                if (wheel == 0) {
                    down.push_back(s);
                    energy += s.l * s.l + s.r * s.r;
                } else {
                    float l = s.l - down[i].l, r = s.r - down[i].r;
                    change += l * l + r * r;
                }
            }
        }
        CHECK(change > .01 * energy);
    }
}
void factoryMacros() {
    constexpr int sr = 48000;
    Engine engine;
    engine.prepare(sr);
    for (const auto &prog : programs) {
        const bool fx = std::string(prog.kind) == "FX";
        const int key = fx || prog.patch[Tune] < 0 ? 50 : 60;
        const int release = fx ? 7 * sr : 9 * sr / 10;
        const int frames = release + (fx ? 2 * sr : sr / 2);
        auto render = [&](const Patch &patch, auto sample) {
            engine.reset(patch);
            engine.midi(0x90, key, 100);
            for (int i = 0; i < frames; ++i) {
                // Overlap two notes to exercise glide. Hold FX for their full sweep.
                if (!fx && i == sr / 3)
                    engine.midi(0x90, key + 7, 105);
                if (!fx && i == sr / 2)
                    engine.midi(0x80, key, 0);
                if (i == release)
                    engine.midi(0x80, fx ? key : key + 7, 0);
                sample(i, engine.sample());
            }
        };
        std::vector<Stereo> down(frames);
        double energy = 0;
        render(prog.patch, [&](int i, Stereo s) {
            down[i] = s;
            energy += s.l * s.l + s.r * s.r;
        });
        for (int n = 0; n < 4; ++n) {
            auto patch = prog.patch;
            const int row = route(mod::routes - 4 + n);
            CHECK(patch[Macro + n] == 0 && patch[row] == mod::Macro1 + n && patch[row + 2] != 0);
            patch[Macro + n] = 1;
            double change = 0;
            render(patch, [&](int i, Stereo s) {
                const float left = s.l - down[i].l, right = s.r - down[i].r;
                change += left * left + right * right;
            });
            if (!(change > .0009 * energy))
                std::cerr << prog.name << " macro " << n + 1 << " has too little effect\n";
            CHECK(change > .0009 * energy);
        }
    }
}
void pitchAndWidth() {
    Engine e;
    e.prepare(48000);
    auto p = initSaw();
    p[Wave] = 0;
    e.reset(p);
    e.midi(0x90, 69, 127);
    measure(e, 24000);
    float old = 0;
    int crossings = 0;
    for (int n = 0; n < 48000; ++n) {
        auto s = e.sample();
        if (old <= 0 && s.l > 0)
            ++crossings;
        old = s.l;
    }
    CHECK(std::abs(crossings - 440) <= 1);
    p[Wave] = 4;
    double minimum = 1, maximum = 0;
    for (int n = 1; n <= 9; ++n) {
        p[Unison] = n;
        e.reset(p);
        e.midi(0x90, 69, 120);
        auto s = measure(e, 48000);
        CHECK(std::abs(s.dc / s.samples) < .002);
        CHECK(s.sum > .58 * s.diff);
        if (n == 1)
            CHECK(s.diff == 0);
        else
            CHECK(s.diff > .02 * s.sum);
        minimum = std::min(minimum, s.rms());
        maximum = std::max(maximum, s.rms());
    }
    CHECK(maximum / minimum < 1.4);
    std::cout << "A4 cycles " << crossings << ", unison level range "
              << 20 * std::log10(maximum / minimum) << " dB\n";
    p[Width] = 0;
    e.reset(p);
    e.midi(0x90, 60, 106);
    CHECK(measure(e, 48000).diff == 0);
}
void lifecycle() {
    Engine e;
    e.prepare(48000);
    auto p = initSaw();
    e.reset(p);
    e.midi(0x90, 60, 106);
    e.midi(0xb0, 64, 127);
    e.midi(0x80, 60, 0);
    CHECK(measure(e, 48000).rms() > .04);
    e.midi(0xb0, 64, 0);
    measure(e, 48000);
    CHECK(e.voiceCount() == 0);
    CHECK(measure(e, 512).peak < .00001f);
    e.midi(0x90, 60, 106);
    e.midi(0x90, 60, 96);
    e.midi(0x80, 60, 0);
    CHECK(e.keyboard() != 0);
    e.midi(0x90, 60, 0);
    CHECK(e.keyboard() == 0);
    p[Polyphony] = 3;
    e.reset(p);
    for (int i = 0; i < 100; ++i) {
        e.midi(0x90, 48 + i % 31, 100);
        measure(e, 33);
        CHECK(e.voiceCount() <= 3);
    }
    e.midi(0xb0, 120, 0);
    CHECK(e.voiceCount() == 0);
    p[Mode] = 2;
    e.reset(p);
    e.midi(0x90, 60, 100);
    measure(e, 1024);
    e.midi(0x90, 64, 100);
    e.midi(0x80, 64, 0);
    CHECK(e.voiceCount() == 1 && e.keyboard() == (1u << 12));
    e.midi(0x80, 60, 0);
    measure(e, 48000);
    CHECK(e.voiceCount() == 0);
    p[Arp] = 1;
    p[Mode] = 0;
    p[Rate] = 2;
    e.reset(p);
    e.update(p, 120);
    e.midi(0x90, 57, 110);
    e.midi(0x90, 64, 110);
    measure(e, 5999);
    CHECK(e.currentStep() == 0);
    measure(e, 3);
    CHECK(e.currentStep() == 1);
    e.midi(0xb0, 123, 0);
    CHECK(e.currentStep() == -1);
}
void layerRelease() {
    Engine e;
    e.prepare(48000);
    for (int n : {0, 1}) {
        auto p = initSaw();
        auto tail = [&] { return tailSeconds([&](int id) { return p[id]; }, 120); };
        const int shortGroup = osc(2 * n + 1) + Enabled;
        const int longGroup = osc(2 * (1 - n)) + Enabled;
        p[osc(0) + Enabled] = 0;
        p[shortGroup] = 1;
        p[layer(n) + Release] = timeFromMs(15);
        p[layer(1 - n) + Release] = timeFromMs(500);
        CHECK(tail() < .06f);
        e.reset(p);
        e.midi(0x90, 60, 115);
        CHECK(measure(e, 2400).rms() > .001);
        e.midi(0x80, 60, 0);
        measure(e, 960);
        CHECK(e.voiceCount() == 0);

        // A temporarily muted layer keeps its envelope position while the key is down.
        p[shortGroup] = 0;
        e.reset(p);
        e.midi(0x90, 60, 115);
        CHECK(measure(e, 4800).peak == 0 && e.voiceCount() == 1);
        p[shortGroup] = 1;
        e.update(p, 120);
        CHECK(measure(e, 2400).rms() > .001);
        e.midi(0x80, 60, 0);
        measure(e, 96);
        // Bring in the other layer before the short release has ended.
        p[longGroup] = 1;
        e.update(p, 120);
        CHECK(tail() > .5f);
        measure(e, 2400);
        CHECK(e.voiceCount() == 1 && measure(e, 480).rms() > .001);
        p[longGroup] = 0;
        e.update(p, 120);
        measure(e, int(48000 * tail()));
        CHECK(e.voiceCount() == 0);
    }
    // An immediate release of the replacement voice must let the old note fade.
    Voice v;
    auto p = initSaw();
    mod::Matrix matrix;
    matrix.read(p);
    v.start(p, 60, 0, 1, 1, false);
    v.control(p, 48000, matrix, {});
    for (int i = 0; i < 1200; ++i)
        v.tick(p);
    const float last = v.last.l;
    CHECK(std::abs(last) > .001);
    v.start(p, 65, 0, 1, 2, false);
    v.stop();
    CHECK(v.tick(p).l == last * .96f && v.note == 65);
    for (int i = 0; i < 1024 && v.note >= 0; ++i)
        v.tick(p);
    CHECK(v.note < 0 && v.last.l == 0 && v.last.r == 0);
}
// Exercise the signal path, including the modulation sources that need MIDI,
// an overlap, a release, a pulse oscillator or a running delay to be audible.
void matrixAudio() {
    static_assert(Master == 98 && Step == 129 && route(5) == 95 && route(6) == 145);
    auto assign = [](Patch &p, int row, int src, int dst, float depth) {
        const int i = route(row);
        p[i] = float(src);
        p[i + 1] = float(dst);
        p[i + 2] = depth;
    };
    auto base = initial();
    for (int n = 0; n < 4; ++n) {
        int i = osc(n);
        base[i + Enabled] = 1;
        base[i + Wave] = 2;
        base[i + Unison] = 3;
        base[i + Gain] = .23f;
        base[i + Width] = .5f;
    }
    for (int n = 0; n < 2; ++n) {
        int i = layer(n);
        base[i + Cutoff] = .5f;
        base[i + Attack] = base[i + FAttack] = timeFromMs(15);
        base[i + Decay] = base[i + FDecay] = timeFromMs(52);
        base[i + Sustain] = base[i + FSustain] = .52f;
        base[i + Release] = base[i + FRelease] = timeFromMs(110);
        base[i + Env] = .25f;
        base[Macro + 2 * n] = base[Macro + 2 * n + 1] = .65f;
    }
    base[Mode] = 2;
    base[Glide] = .55f;
    base[Gate] = .42f;
    base[Rate] = base[Division] = 0;
    base[Distortion] = base[Phaser] = base[Trance] = .3f;
    assign(base, 0, mod::Lfo1, mod::Pan, .15f);
    assign(base, 1, mod::Lfo2, mod::Level, .12f);
    Engine engine;
    engine.prepare(48000);
    const int frames = 14000;
    std::vector<Stereo> reference(frames);
    auto render = [&](const Patch &p, bool record = false) {
        engine.reset(p);
        engine.update(p, 180);
        engine.midi(0x91, 51, 80);
        for (int cc : {1, 2, 4, 7, 10, 11, 64, 74})
            engine.midi(0xb1, cc, 95);
        engine.midi(0xa1, 51, 70);
        engine.midi(0xd1, 92, 0);
        engine.midi(0xe1, 0, 77);
        double difference = 0;
        for (int j = 0; j < frames; ++j) {
            if (j == 4100)
                engine.midi(0x91, 67, 85);
            if (j == 7600)
                engine.midi(0xb1, 64, 0);
            if (j == 8000) {
                engine.midi(0x81, 51, 81);
                engine.midi(0x81, 67, 81);
            }
            auto s = engine.sample();
            CHECK(std::isfinite(s.l) && std::isfinite(s.r) && std::abs(s.l) <= 1.001f &&
                  std::abs(s.r) <= 1.001f);
            if (record)
                reference[j] = s;
            difference += std::abs(reference[j].l - s.l) + std::abs(reference[j].r - s.r);
        }
        return difference;
    };
    render(base, true);
    auto p = base;
    assign(p, 15, mod::Off, mod::Pitch, .7f);
    CHECK(render(p) == 0);
    for (int src = 1; src < mod::SourceCount; ++src) {
        assign(p, 15, src, mod::Pan, .34f);
        auto delta = render(p);
        if (delta < 1.e-5)
            std::cerr << "Inactive source " << mod::sources[src] << "\n";
        CHECK(delta > 1.e-5);
    }
    // A hardware macro and the corresponding host lane must reach the
    // same matrix source. A different MIDI channel must leave this note alone.
    for (int n = 0; n < 4; ++n) {
        auto via = [&](float macro, int channel) {
            auto patch = initial();
            patch[Macro + n] = macro;
            assign(patch, 15, mod::Macro1 + n, mod::Pitch, .25f);
            engine.reset(patch);
            engine.midi(0x90, 60, 105);
            if (channel >= 0)
                engine.midi(0xb0 + channel, 16 + n, 127);
            return measure(engine, 2048).rms();
        };
        const double dry = via(0, -1), wet = via(1, -1);
        CHECK(std::abs(wet - dry) > 1.e-6);
        CHECK(via(0, 0) == wet);
        CHECK(via(0, 1) == dry);
    }
    for (int dst = 0; dst < mod::TargetCount; ++dst) {
        if (mod::depthTarget(dst))
            continue;
        assign(p, 15, mod::Constant, dst, .2f);
        auto delta = render(p);
        if (delta < 1.e-5)
            std::cerr << "Inactive target " << mod::labels[dst] << "\n";
        CHECK(delta > 1.e-5);
    }
    for (int n = 0; n < mod::routes; ++n) {
        p = base;
        int driver = n == 15 ? 14 : 15;
        assign(p, n, mod::Constant, mod::Pan, 0);
        render(p, true);
        assign(p, driver, mod::Wheel, mod::RouteDepth + n, -.65f);
        CHECK(render(p) > 1.e-5);
    }
    // Targeting B2 must not affect A or B1. Opposite amounts cancel before clipping.
    p = initSaw();
    render(p, true);
    assign(p, 9, mod::Macro1, mod::oscBase(3) + mod::OscPitch, 1);
    p[Macro] = 1;
    CHECK(render(p) == 0);
    assign(p, 9, mod::Macro1, mod::layerBase(0) + mod::Pitch, -1);
    CHECK(render(p) > 1.e-5);
    assign(p, 10, mod::Macro1, mod::Pitch, 1);
    CHECK(render(p) == 0);
    auto tail = [&] { return tailSeconds([&](int id) { return p[id]; }, 120); };
    float dry = tail();
    assign(p, 15, mod::Wheel, mod::layerBase(1) + mod::AmpRelease, 1);
    CHECK(tail() == dry);
    assign(p, 15, mod::Wheel, mod::layerBase(0) + mod::AmpRelease, 1);
    CHECK(tail() > 9);
    assign(p, 15, mod::Wheel, mod::Delay, 1);
    CHECK(tail() > dry);
    assign(p, 15, mod::Wheel, mod::Reverb, 1);
    CHECK(tail() > dry);
    assign(p, 15, mod::Macro3, mod::AmpRelease, .14f);
    const float extended = .04f + 1.16f * seconds(p[layer(0) + Release] + .14f);
    CHECK(std::abs(tail() - extended) < .0001f);
    assign(p, 14, mod::Wheel, mod::RouteDepth + 15, .5f);
    CHECK(tail() > 9);
    std::cout << mod::SourceCount - 1 << " modulation sources and " << mod::TargetCount
              << " targets rendered\n";
}
void stress() {
    Engine e;
    e.prepare(48000);
    auto p = initial();
    for (int i = 0; i < 4; ++i) {
        p[osc(i) + Enabled] = 1;
        p[osc(i) + Unison] = 9;
    }
    p[Phaser] = p[Chorus] = p[Reverb] = p[Feedback] = .9f;
    e.reset(p);
    for (int k = 0; k < 16; ++k)
        e.midi(0x90, 48 + k, 125);
    auto t = std::chrono::steady_clock::now();
    auto s = measure(e, 48000);
    CHECK(s.peak > .1f);
    double ms =
        std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t).count();
    std::cout << "16 notes x 36 lanes, ms per audio second " << ms << "\n";
    uint32_t rng = 318817;
    for (int i = 0; i < 200; ++i) {
        for (int j = 0; j < Count; ++j)
            p[j] = specs[j].value(.5f + .7f * randomBipolar(rng));
        e.update(p, 40 + 340 * (i % 7) / 6.f);
        e.midi(0x90, i % 128, 100);
        measure(e, 256);
        e.midi(0x80, i % 128, 0);
    }
    e.reset(initial());
    CHECK(measure(e, 10000).peak == 0);
}
void effectDisplays() {
    // Compare plotted curves to a DFT of the audio implementation's impulse.
    for (float sr : {44100.f, 48000.f, 96000.f}) {
        auto p = initial();
        p[Bass] = 6;
        p[Treble] = -4;
        p[Phaser] = .73f;
        const float pole = fx::phaserPole(.09f);
        plots::Equalizer eq(p, sr);
        for (float x : {0.f, .15f, .5f, .75f, .9f, 1.f}) {
            Strip strip;
            std::complex<double> measured{};
            const double step = -tau * plots::frequencyAt(x, sr) / sr;
            for (int i = 0; i < 2048; ++i) {
                float response = strip.process(i == 0 ? 1.f : 0.f, p, pole, eq.bass, eq.treble,
                                               eq.lowGain, eq.highGain);
                measured += double(response) * std::polar(1., i * step);
            }
            const float db = eq.db(x) + plots::phaserDb(x, sr, pole, p[Phaser]);
            CHECK(std::abs(plots::decibels(float(std::abs(measured))) - db) < .002f);
            CHECK(std::isfinite(plots::phaserDb(x, sr, pole, 1)));
            CHECK(plots::compressed(x, 0) == x);
            CHECK(plots::compressed(x, 1) <= x);
        }
    }
    plots::Room room;
    auto tail = [&](float decay, float air) {
        Patch p{};
        p[Tail] = decay;
        p[Air] = air;
        room.update(p);
        float total = 0;
        for (int i = 0; i < room.bins; ++i) {
            auto sample = room.peaks[i];
            CHECK(std::isfinite(sample.l + sample.r));
            if (i > room.bins / 3)
                total += sample.l + sample.r;
        }
        return total;
    };
    const float shortTail = tail(0, 1), longTail = tail(1, 1);
    CHECK(longTail > shortTail && longTail == tail(1, 1));
    CHECK(tail(1, 0) < longTail);
}
void filterRouting() {
    static_assert(FilterRouting == 182 && FilterBalance == 183);
    static_assert(mod::RouteDepth == 123 && mod::FilterBalance == 139);
    auto p = initial();
    CHECK(p[FilterRouting] == 0 && p[FilterBalance] == 0);
    // Compare the editor's magnitude to an impulse through each of the actual filters.
    for (float sr : {44100.f, 48000.f, 96000.f}) {
        for (int mode = 0; mode < 7; ++mode) {
            FilterSettings f;
            f.configure(mode, 1800, .68f, sr);
            for (float hz : {900.f, 1800.f, 3600.f}) {
                Filter state;
                std::complex<double> response{};
                for (int i = 0; i < 2048; ++i) {
                    Stereo out = state.process({i ? 0.f : 1.f, 0}, f);
                    CHECK(out.r == 0);
                    response += std::polar(1., -6.283185307179586 * hz * i / sr) * double(out.l);
                }
                const float measured = plots::decibels(float(std::abs(response)));
                if (mode == 6 && hz == 1800.f)
                    CHECK(measured < -60.f && plots::filterDb(f, hz, sr) < -60.f);
                else
                    CHECK(std::abs(measured - plots::filterDb(f, hz, sr)) < .005f);
            }
        }
    }
    // A and B have different responses and drive. In Serial the center must
    // really cascade the stages, including the second nonlinear drive.
    FilterSettings a, b;
    a.configure(0, 1800, .4f, 48000);
    b.configure(3, 550, .2f, 48000);
    a.drive = .33f;
    b.drive = .57f;
    for (int n : {0, 1})
        for (auto mode : {Routing::Split, Routing::Parallel, Routing::Serial})
            for (float balance : {-1.f, -.5f, 0.f, .5f, 1.f}) {
                FilterPaths mix;
                mix.control(mode, n, balance, 48000);
                Filter fa, fb, fab;
                for (int j = 0; j < 384; ++j) {
                    const Stereo in{.38f * std::sin(j * .1f), .2f * std::cos(j * .14f)};
                    const auto left = fa.process(in, a), right = fb.process(in, b),
                               both = fab.process(left, b);
                    auto expected = [&](float x, float y, float z) {
                        if (mode == Routing::Split)
                            return n ? y * std::min(1.f, 1 + balance)
                                     : x * std::min(1.f, 1 - balance);
                        if (mode == Routing::Parallel)
                            return x + (y - x) * (.5f + .5f * balance);
                        return z + ((balance < 0 ? x : y) - z) * std::abs(balance);
                    };
                    const auto out = mix.process(in, n, a, b);
                    CHECK(std::abs(out.l - expected(left.l, right.l, both.l)) < 1.e-6f);
                    CHECK(std::abs(out.r - expected(left.r, right.r, both.r)) < 1.e-6f);
                }
            }

    // A routing switch, even one reversed during a fade, must never step the output.
    FilterPaths mix;
    a.configure(5, 1200, 0, 48000);
    b = a;
    a.drive = 0;
    b.drive = 0;
    const Stereo signal{.5f, .5f};
    float last = 0;
    for (int frame = 0; frame < 1000; ++frame) {
        const auto mode =
            frame < 100 || (frame >= 215 && frame < 290) ? Routing::Split : Routing::Serial;
        mix.control(mode, 0, 1, 48000);
        const float output = mix.process(signal, 0, a, b).l;
        CHECK(std::abs(output - last) < .002f);
        last = output;
    }
    CHECK(last == .5f);

    // One A oscillator through B. B's own filter envelope must work even though
    // B's amp envelope and its source oscillators are silent.
    p = initSaw();
    p[layer(1) + Type] = 1;
    p[layer(1) + Cutoff] = .4f;
    p[layer(1) + Env] = 0;
    p[FilterBalance] = 1;
    Engine e;
    e.prepare(48000);
    auto play = [&] {
        e.reset(p);
        e.midi(0x90, 60, 115);
        return measure(e, 12000).rms();
    };
    CHECK(play() == 0);
    p[FilterRouting] = 1;
    const auto dark = play();
    CHECK(dark > .0001);
    p[FilterRouting] = 2;
    CHECK(play() == dark);
    p[layer(1) + Env] = 1;
    const auto open = play();
    CHECK(open > dark * 1.1);
    p[layer(1) + Attack] = 1;
    p[layer(1) + Sustain] = 0;
    CHECK(play() == open);
    p[FilterBalance] = 0;
    p[route(15)] = mod::Velocity;
    p[route(15) + 1] = mod::FilterBalance;
    p[route(15) + 2] = 1;
    mod::Matrix matrix;
    matrix.read(p);
    for (float velocity : {.25f, .75f}) {
        Voice v;
        v.start(p, 60, 0, velocity, 1, false);
        v.control(p, 48000, matrix, {});
        CHECK(v.parts[0].paths.gains[1] == velocity);
        CHECK(v.parts[1].paths.gains[2] == 1 - velocity);
    }
}
void delayPatterns() {
    for (int i = 0; i < 8; ++i) {
        CHECK(delay::clock(i, 0).label() == divisions[i]);
        CHECK(delayBeats(i, 0) == beats[i]);
    }
    const float factors[3] = {2.f / 3, 1, 1.5f};
    for (int row = 0; row < 7; ++row)
        for (int col = 0; col < 3; ++col) {
            const int base = delay::closestBase({row, col});
            const int shift = row - delay::original[base].row;
            CHECK(specs[DelayShift].clamp(shift) == shift);
            CHECK(delay::clock(base, shift).column == col);
            CHECK(delayBeats(base, shift) == std::ldexp(factors[col], row - 4));
        }

    Patch p{};
    p[Echo] = 1;
    p[Division] = 4;
    p[DelayShift] = -1; // 1/16 at 120 BPM, 6000 samples
    p[DelaySwing] = .5f;
    p[Feedback] = .5f;
    Rack rack;
    rack.prepare(48000);
    auto value = [&](int id) { return p[id]; };
    // Fourteen feedback passes to -80 dB, plus the initial echo.
    CHECK(std::abs(tailSeconds(value, 120) - (.04f + 15 * .125f + .03125f)) < 1.e-5f);
    // Odd clock steps move 1500 samples. Both pairs still take 24000 samples.
    constexpr int times[] = {3750, 7500, 9750, 12000, 15750, 19500, 21750, 24000};
    for (int pattern = 0; pattern < int(std::size(delay::patterns)); ++pattern) {
        p[DelayPattern] = pattern;
        if (pattern)
            CHECK(std::abs(tailSeconds(value, 120) - (.04f + 15 * .5f)) < 1.e-5f);
        rack.reset();
        rack.control(p);
        rack.process({.1f, .1f}, p, 24000);
        float first = 0;
        int next = 0;
        for (int i = 1; i <= 48000; ++i) {
            const auto out = rack.process({}, p, 24000);
            const float peak = std::max(std::abs(out.l), std::abs(out.r));
            if (i != times[next % 8] + (next / 8) * 24000) {
                if (!first)
                    CHECK(peak == 0);
                continue;
            }
            const float g = pattern ? delay::patterns[pattern].taps[next % 8]
                                    : (next % 2 == 0   ? 0
                                       : next % 4 == 1 ? 1
                                                       : -1);
            if (!g) {
                CHECK(peak < 1.e-5f);
            } else {
                CHECK(peak > .0003f && (out.l > out.r) == (g > 0));
                if (!first) {
                    CHECK(i == 6000 * delay::firstStep(pattern, .5f));
                    first = peak;
                }
                if (pattern && i == 24000 + 6000 * delay::firstStep(pattern, .5f))
                    CHECK(peak > .46f * first && peak < .51f * first);
            }
            ++next;
        }
        CHECK(next == 16 && first > 0);
    }
    // At the slow end, the last tap can use the entire twelve-second line.
    p[DelayPattern] = 2;
    p[Division] = 7;
    p[DelayShift] = 2;
    p[Feedback] = 0;
    CHECK(tailSeconds(value, 60) > 12 && tailSeconds(value, 60) < 12.1f);
    rack.prepare(8000);
    rack.reset();
    rack.control(p);
    rack.process({.1f, .1f}, p, 8000);
    for (int i = 1; i < 96000; ++i)
        rack.process({}, p, 8000);
    CHECK(rack.process({}, p, 8000).r > .04f);
}
void effectsAndClock() {
    Patch p = initSaw();
    auto value = [&](int id) { return p[id]; };
    float dry = tailSeconds(value, 120);
    p[Echo] = .75f;
    p[Division] = 5;
    p[Feedback] = .5f;
    float wet = tailSeconds(value, 120);
    CHECK(wet > dry + 4 && tailSeconds(value, 60) > wet);
    Rack rack;
    rack.prepare(48000);
    rack.reset();
    rack.control(p);
    rack.process({.2f, .2f}, p, 24000);
    // At 120 BPM a dotted eighth is 18,000 samples. Repeats alternate sides.
    for (int i = 1; i <= 36000; ++i) {
        Stereo s = rack.process({}, p, 24000);
        if (i < 18000)
            CHECK(std::abs(s.l) < 1.e-6f && std::abs(s.r) < 1.e-6f);
        if (i == 18000)
            CHECK(s.l > .01f && s.l > std::abs(s.r));
        if (i == 36000)
            CHECK(s.r > .01f && s.r > std::abs(s.l));
    }
    p[Reverb] = .28f;
    CHECK(tailSeconds(value, 120) > wet);
    Engine e;
    e.prepare(48000);
    e.reset(p);
    e.midi(0x90, 60, 110);
    measure(e, 4096);
    e.midi(0x80, 60, 0);
    measure(e, 24000);
    CHECK(measure(e, 8192).rms() > .0001);
    measure(e, int(48000 * tailSeconds(value, 138)));
    CHECK(measure(e, 2048).peak < .0001f);

    // Changes in the host's block partition must not restart oscillators or clocks.
    p = programs[5].patch;
    Engine other;
    other.prepare(48000);
    other.reset(p);
    e.reset(p);
    for (int n = 0; n < 44100; ++n) {
        if (n % 63 == 0)
            e.update(p, 138);
        if (n % 512 == 0)
            other.update(p, 138);
        if (n == 57 || n == 24130) {
            auto msg = n == 57 ? 0x90 : 0x80;
            e.midi(msg, 63, 90);
            other.midi(msg, 63, 90);
        }
        auto a = e.sample(), b = other.sample();
        CHECK(a.l == b.l && a.r == b.r);
        if (n < 57)
            CHECK(a.l == 0 && a.r == 0);
    }
}
void edgeCases() {
    // Unclamped fractional mode/arp/polyphony values must not retrigger held voices.
    Engine e, ref;
    e.prepare(48000);
    ref.prepare(48000);
    auto p = initSaw();
    p[Mode] = 1;
    e.reset(p);
    ref.reset(p);
    e.midi(0x90, 60, 110);
    ref.midi(0x90, 60, 110);
    measure(e, 1024);
    measure(ref, 1024);
    auto noisy = p;
    noisy[Mode] = 1.001f;
    noisy[Arp] = .001f;
    noisy[Polyphony] = 15.999f;
    e.update(noisy, 138);
    ref.update(p, 138);
    for (int i = 0; i < 512; ++i) {
        auto a = e.sample(), b = ref.sample();
        CHECK(a.l == b.l && a.r == b.r);
    }

    // MIDI real-time / system messages (e.g. clock 0xF8) must not clobber lastChannel.
    p = initSaw();
    p[route(15)] = mod::Wheel;
    p[route(15) + 1] = mod::Master;
    p[route(15) + 2] = 1;
    e.reset(p);
    e.midi(0xb0, 1, 127);
    e.midi(0xf8, 0, 0);
    e.midi(0x90, 60, 110);
    const double withClock = measure(e, 2048).rms();
    e.reset(p);
    e.midi(0xb0, 1, 127);
    e.midi(0x90, 60, 110);
    CHECK(std::abs(withClock - measure(e, 2048).rms()) < 1.e-6);

    // Random (S&H) LFO must be active immediately on its first cycle.
    p = initSaw();
    p[lfo(1)] = 4;
    p[lfo(1) + 2] = 1;
    p[lfo(1) + 3] = 6; // 2 bars
    p[route(0)] = mod::Lfo2;
    p[route(0) + 1] = mod::Pan;
    p[route(0) + 2] = 1;
    e.reset(p);
    e.midi(0x90, 60, 110);
    const auto sh = measure(e, 2048);
    CHECK(sh.diff > .001 * sh.sum);

    // delayBeats must clamp out-of-range inputs safely.
    CHECK(delayBeats(-5, -9) == delayBeats(0, -3));
    CHECK(delayBeats(99, 99) == delayBeats(7, 3));

    // Pink noise is audible and finite.
    p = initSaw();
    p[osc(0) + Wave] = 5;
    e.reset(p);
    e.midi(0x90, 60, 110);
    CHECK(measure(e, 4096).rms() > .01);

    // FM phase modulation changes carrier output when A2 is enabled.
    p = initSaw();
    p[osc(0) + Wave] = 0;
    p[osc(1) + Enabled] = 1;
    p[osc(1) + Wave] = 0;
    p[osc(1) + Tune] = 19;
    p[osc(1) + Gain] = .4f;
    e.reset(p);
    e.midi(0x90, 60, 110);
    std::vector<Stereo> dryFm(2048);
    for (auto &s : dryFm)
        s = e.sample();
    p[FmA] = .75f;
    e.reset(p);
    e.midi(0x90, 60, 110);
    double fmDiff = 0;
    for (int i = 0; i < 2048; ++i) {
        auto s = e.sample();
        fmDiff += std::abs(s.l - dryFm[i].l) + std::abs(s.r - dryFm[i].r);
    }
    CHECK(fmDiff > 5.0);

    // LFO Retrig resets LFO phase on each note trigger.
    p = initSaw();
    p[osc(0) + Reset] = 1;
    p[layer(0) + Release] = timeFromMs(15);
    p[lfo(0)] = 2; // Ramp
    p[lfo(0) + 1] = .4f;
    p[lfo(0) + 2] = 1;
    p[Lfo1Retrig] = 1;
    p[route(0)] = mod::Lfo1;
    p[route(0) + 1] = mod::Pan;
    p[route(0) + 2] = 1;
    e.reset(p);
    e.midi(0x90, 60, 110);
    std::vector<Stereo> first(512);
    for (auto &s : first)
        s = e.sample();
    e.midi(0x80, 60, 0);
    measure(e, 24000);
    e.midi(0x90, 60, 110);
    double retrigDiff = 0;
    for (int i = 0; i < 512; ++i) {
        auto s = e.sample();
        retrigDiff += std::abs(s.l - first[i].l) + std::abs(s.r - first[i].r);
    }
    CHECK(retrigDiff < 1.e-3);

    // Reverb Pre-Delay extends tailSeconds and delays wet onset.
    p = initSaw();
    p[Reverb] = .8f;
    p[Tail] = .6f;
    auto tailOf = [&](const Patch &q) { return tailSeconds([&](int id) { return q[id]; }, 120); };
    const float noPre = tailOf(p);
    p[PreDelay] = 100;
    CHECK(tailOf(p) > noPre + .09f);

    // Live filter state tracks modulated cutoff while a note is playing.
    p = initSaw();
    p[layer(0) + Type] = 0;
    p[layer(0) + Cutoff] = .3f;
    p[layer(0) + Env] = .8f;
    e.reset(p);
    CHECK(!e.filterState().active);
    e.midi(0x90, 60, 120);
    measure(e, 128);
    CHECK(e.filterState().active && e.filterState().cutoff[0] > .45f);

    // QuickMod target mapping and UserPresets serialization round-trip.
    CHECK(modTargetForParameter(layer(0) + Cutoff) == mod::layerBase(0) + mod::Cutoff);
    CHECK(modTargetForParameter(FilterBalance) == mod::FilterBalance);
    CHECK(modTargetForParameter(FmA) == mod::FmA);
    CHECK(modTargetForParameter(Echo) == mod::Delay);
    CHECK(modTargetForParameter(Master) == mod::Master);
    CHECK(modTargetForParameter(Mode) == -1);
    const Patch samplePatch = preset("Hyperion Uplifter");
    const std::string text = serializePatch(samplePatch);
    Patch restored{};
    CHECK(deserializePatch(text, restored) && restored == samplePatch);
    CHECK(sanitizePresetName(" My / Patch! 01 ") == "My  Patch 01");
}
int main() {
    schema();
    envelopeEditing();
    envelopeTiming();
    computerKeyboard();
    alias();
    programMenuLayout();
    presets();
    modWheel();
    factoryMacros();
    pitchAndWidth();
    lifecycle();
    layerRelease();
    effectDisplays();
    filterRouting();
    delayPatterns();
    effectsAndClock();
    edgeCases();
    matrixAudio();
    stress();
}
