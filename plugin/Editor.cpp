#include "Application.hpp"
#include "ComputerKeyboard.hpp"
#include "EffectPlots.hpp"
#include "EnvelopeEdit.hpp"
#include "ProgramMenu.hpp"
#include "Programs.hpp"
#include "QuickMod.hpp"
#include "Shared.hpp"
#include "Surface.hpp"
#include "UserPresets.hpp"
#include "Window.hpp"
#include <chrono>
#ifdef AWAKTH_CAPTURE
#include "Engine.hpp"
#include <cstdlib>
#endif

START_NAMESPACE_DISTRHO
using namespace awakth;
class Editor final : public Surface {
    Instrument *instrument = nullptr;
    const bool standalone = getApp().isStandalone();
    ComputerKeyboard typing;
    EnvelopeEdit entry;
    enum Page { SynthPage, FiltersPage, MatrixPage, EffectsPage };
    int page = SynthPage, program = 0, focus = -1, playing = 0, currentStep = -1;
    int menu = -1, audition = -1;
    uint64_t notes = 0;
    Rect anchor{};
    Hit drag{};
    float lastX = 0, lastY = 0, dragValue = 0, meter[2]{};
    float hostBpm = 0;
    int paired = -1;
    float resOffset = 0;
    bool linked = false;
    float linkOffset = 0;
    DGL_NAMESPACE::MouseCursor cursor = DGL_NAMESPACE::kMouseCursorArrow;
    int previous = -1;
    Kind previousKind = Kind::Keybed;
    using Clock = std::chrono::steady_clock;
    Clock::time_point click{};
    struct LiveFilterView {
        float cutoff[2]{.8f, .64f}, resonance[2]{.19f, .19f}, balance = 0;
        bool active = false;
    } liveFilter{};
    std::vector<UserPreset> userPresets;
    Patch clipboard{};
    bool hasClipboard = false;
    int quickModTarget = -1;
    std::string notice;
    Clock::time_point noticeUntil{};

  public:
    Editor() {
        if (void *raw = getPluginInstancePointer())
            instrument = static_cast<Instrument *>(static_cast<Plugin *>(raw));
        if (standalone)
            getWindow().setIgnoringKeyRepeat(true);
    }
    ~Editor() override { release(); }

  private:
    void parameterChanged(uint32_t id, float v) override {
        if (id < Count && p[id] != specs[id].clamp(v)) {
            p[id] = specs[id].clamp(v);
            repaint();
        }
    }
    void programLoaded(uint32_t id) override {
        if (id < programs.size()) {
            entry = {};
            previous = -1;
            program = id;
            p = programs[id].patch;
            repaint();
        }
    }
    void uiIdle() override {
#ifdef AWAKTH_CAPTURE
        captureIdle();
#else
        if (!instrument)
            return;
        bool changed = updatePlots();
        auto decay = [&](int i, float value) {
            float peak = std::max(value, meter[i] * .88f);
            if (peak < .0005f)
                peak = 0;
            if (meter[i] != peak) {
                meter[i] = peak;
                changed = true;
            }
        };
        decay(0, instrument->left.load());
        decay(1, instrument->right.load());
        const float tempo = instrument->bpm.load();
        const float bpm = instrument->hostTiming.load() && std::isfinite(tempo) && tempo > 0
                              ? std::clamp(tempo, 40.f, 400.f)
                              : 0;
        if (bpm != hostBpm) {
            hostBpm = bpm;
            changed = true;
        }
        int voices = instrument->playing.load(), step = instrument->step.load();
        uint64_t keys = instrument->keys.load();
        if (playing != voices || step != currentStep || keys != notes) {
            playing = voices;
            currentStep = step;
            notes = keys;
            changed = true;
        }
        if (page == SynthPage || page == FiltersPage) {
            const bool active = instrument->modActive.load(std::memory_order_relaxed);
            if (active != liveFilter.active) {
                liveFilter.active = active;
                changed = true;
            }
            if (active) {
                for (int n = 0; n < 2; ++n) {
                    const float c = instrument->modCutoff[n].load(std::memory_order_relaxed);
                    const float r = instrument->modRes[n].load(std::memory_order_relaxed);
                    if (std::abs(c - liveFilter.cutoff[n]) > .001f ||
                        std::abs(r - liveFilter.resonance[n]) > .001f) {
                        liveFilter.cutoff[n] = c;
                        liveFilter.resonance[n] = r;
                        changed = true;
                    }
                }
                const float b = instrument->modBalance.load(std::memory_order_relaxed);
                if (std::abs(b - liveFilter.balance) > .001f) {
                    liveFilter.balance = b;
                    changed = true;
                }
            }
        }
        if (!notice.empty() && Clock::now() > noticeUntil) {
            notice.clear();
            changed = true;
        }
        if (changed)
            repaint();
#endif
    }
    void presetArrow(Rect r, Kind kind) {
        add(r, kind);
        const float x = r.cx(), y = r.cy(), d = kind == Kind::Next ? 1.f : -1.f;
        line(x - d * 20, 16, x - d * 20, 41, f.edge);
        beginPath();
        moveTo(x - d * 2.5f, y - 6);
        lineTo(x + d * 2.5f, y);
        lineTo(x - d * 2.5f, y + 6);
        strokeColor(over(r) ? f.accent : f.ink);
        strokeWidth(1.7f);
        lineJoin(ROUND);
        lineCap(ROUND);
        stroke();
        lineCap(BUTT);
        lineJoin(MITER);
    }
    void header() {
        line(0, 57, W, 57, blackInk, 2);
        line(0, 59, W, 59, f.edge);
        fontFace("logo");
        fontSize(23);
        textLetterSpacing(.7f);
        textAlign(ALIGN_LEFT | ALIGN_MIDDLE);
        fillColor(f.ink);
        text(22, 29, "AWAKTH", nullptr);
        glass({138, 9, 367, 39});
        presetArrow({138, 9, 34, 39}, Kind::Prev);
        presetArrow({471, 9, 34, 39}, Kind::Next);
        add(programBrowser, Kind::Program);
        if (over(programBrowser))
            edge(programBrowser.inset(1), f.light);
        line(520, 12, 520, 45, f.edge);
        const char *tabs[] = {"SYNTH", "FILTERS", "MODULATION", "EFFECTS"};
        const float left[] = {536, 624, 718, 830, 915};
        for (int n = 0; n < 4; ++n) {
            Rect tab{left[n], 13, left[n + 1] - left[n] - 6, 30};
            add(tab, Kind::Tab, n);
            button(tab, tabs[n], n == page, 12);
        }
        glass({925, 11, 115, 35});
        for (int i = 0; i < 2; ++i) {
            label(936, 21 + 14 * i, i ? "R" : "L", 9, f.sub);
            float amount = 1 + std::log10(std::max(meter[i], .001f)) * .55f;
            for (int j = 0; j < 18; ++j)
                box({944.f + 5 * j, 17.f + 14 * i, 4, 9},
                    j < 18 * amount ? (j >= 15 ? warning : f.light) : C(54, 48, 39), .5f);
        }
        label(1084, 21, "MASTER", 11, f.ink);
        label(1084, 38, display(Master, p[Master]), 11, f.sub);
        dial(1153, 29, 16, Master, "", false);
    }
    void readout(Rect r, int id, const char *title) {
        const bool sync = id == Tempo && hostBpm;
        const bool active = !sync && (over(r) || held == id);
        label(r.cx(), r.y + 7, sync ? "HOST BPM" : title, 11, active ? f.light : f.sub);
        Rect b{r.x + 2, r.y + 16, r.w - 4, r.h - 16};
        glass(b);
        if (sync) {
            label(b.cx(), b.cy(), std::to_string(std::lround(hostBpm)), 12, f.ink);
            return;
        }
        add(r, Kind::Knob, id);
        if (specs[id].integer() || id == Tempo) {
            for (int delta : {-1, 1}) {
                Rect side{delta < 0 ? r.x : r.x + r.w - 15, b.y, 15, b.h};
                add(side, Kind::Nudge, id, delta);
                const C color = over(side) ? white : silver;
                float mid = side.cx() - delta;
                line(mid - 3, side.cy(), mid + 3, side.cy(), color, 1.25f);
                if (delta > 0)
                    line(mid, side.cy() - 3, mid, side.cy() + 3, color, 1.25f);
            }
        }
        if (active)
            edge(b, f.light);
        label(b.cx(), b.cy(), display(id, p[id]), 12.5f, f.light);
    }
    void waveform(Rect r, int id, int type) {
        add(r, Kind::Value, id, type);
        const bool on = p[id] == type;
        if (on || over(r))
            box(r.inset(1.5f), on ? f.selectedWave : C(57, 56, 53), 2);
        waveGlyph(r, type, on ? f.light : over(r) ? f.ink : silver);
    }
    void waveGlyph(Rect r, int type, C color) {
        beginPath();
        const float x = r.cx() - 10, y = r.cy();
        switch (type) {
        case 4:
            moveTo(x, y + 5.5f);
            lineTo(x + 20, y - 5.5f);
            lineTo(x + 20, y + 5.5f);
            break;
        case 2:
            moveTo(x, y + 5);
            lineTo(x, y - 5);
            lineTo(x + 10, y - 5);
            lineTo(x + 10, y + 5);
            lineTo(x + 20, y + 5);
            break;
        case 1:
            moveTo(x, y + 5);
            lineTo(x + 10, y - 5.5f);
            lineTo(x + 20, y + 5);
            break;
        case 0:
            moveTo(x, y);
            bezierTo(x + 3.5f, y - 7.5f, x + 6.5f, y - 7.5f, x + 10, y);
            bezierTo(x + 13.5f, y + 7.5f, x + 16.5f, y + 7.5f, x + 20, y);
            break;
        case 5:
            moveTo(x, y - 4.5f);
            lineTo(x + 3.5f, y + 3.5f);
            lineTo(x + 7, y - 2.5f);
            lineTo(x + 11, y + 2.5f);
            lineTo(x + 15.5f, y - 1.f);
            lineTo(x + 20, y + 1.5f);
            break;
        default:
            moveTo(x, y + 2);
            lineTo(x + 3, y - 4);
            lineTo(x + 6, y + 5);
            lineTo(x + 9, y - 6);
            lineTo(x + 13, y + 3);
            lineTo(x + 16, y - 3);
            lineTo(x + 20, y + 2);
        }
        lineJoin(ROUND);
        lineCap(ROUND);
        strokeColor(color);
        strokeWidth(1.65f);
        stroke();
        lineCap(BUTT);
        lineJoin(MITER);
    }
    void oscillator(float y, int n) {
        const int i = osc(n);
        const bool enabled = p[i + Enabled];
        Rect power{21, y + 10, 45, 27};
        add(power, Kind::Button, i + Enabled);
        button(power, "", false);
        led(31, power.cy(), enabled);
        label(50, power.cy(), names[n], 14, enabled ? white : silver);
        constexpr int order[] = {4, 2, 1, 0, 3, 5};
        constexpr float cell = 26;
        Rect shapes{72, y + 10, 6 * cell, 28};
        glass(shapes);
        for (int j = 0; j < 6; ++j)
            waveform({shapes.x + cell * j, shapes.y, cell, shapes.h}, i + Wave, order[j]);
        Rect phase{233, y + 10, 44, 27};
        button(phase, display(i + Reset, p[i + Reset]), false, 11.5f);
        add(phase, Kind::Button, i + Reset);
        if (n % 2 == 1) {
            readout({19, y + 44, 52, 37}, i + Unison, "VOICES");
            readout({71, y + 44, 52, 37}, i + Tune, "SEMI");
            readout({123, y + 44, 52, 37}, i + Fine, "FINE");
            readout({175, y + 44, 52, 37}, i + Pan, "PAN");
            readout({227, y + 44, 52, 37}, n == 1 ? FmA : FmB, "FM");
        } else {
            readout({19, y + 44, 65, 37}, i + Unison, "VOICES");
            readout({84, y + 44, 65, 37}, i + Tune, "SEMI");
            readout({149, y + 44, 65, 37}, i + Fine, "FINE");
            readout({214, y + 44, 65, 37}, i + Pan, "PAN");
        }
        dial(303, y + 46, 15, i + Detune, "DETUNE");
        dial(353, y + 46, 15, i + Blend, "BLEND");
        dial(403, y + 46, 15, i + Width, "WIDTH");
        dial(453, y + 46, 15, i + Gain, "LEVEL");
        Rect row{11, y + 1, 472, 89};
        if (!enabled && !over(row) && !(held >= i && held < i + OscSize))
            box(row, fade(blackInk, .39f), 0);
    }
#include "Filters.inc"
    void lfoRow(float x, float y, int n) {
        const int i = lfo(n);
        label(x + 12, y + 16, n ? "LFO 2" : "LFO 1", 12, f.ink, ALIGN_LEFT, true, .5f);
        constexpr int glyph[] = {0, 1, 4, 2, 3};
        Rect preview{x + 58, y + 5, 33, 22};
        add(preview, Kind::Choice, i);
        waveGlyph(preview, glyph[int(p[i])], over(preview) ? white : f.light);
        select({x + 11, y + 30, 92, 23}, i);
        select({x + 11, y + 60, 54, 23}, i + 3);
        const int retrig = Lfo1Retrig + n;
        Rect trig{x + 67, y + 60, 36, 23};
        add(trig, Kind::Button, retrig);
        button(trig, p[retrig] > 0 ? "TRIG" : "FREE", p[retrig] > 0, 10);
        dial(x + 131, y + 49, 14, p[i + 3] ? i + 3 : i + 1, "RATE");
        dial(x + 178, y + 49, 14, i + 2, "DEPTH");
    }
    void envelope(float x, float y, int id, const char *title, C color, bool compact = false) {
        label(x, y + 20, title, compact ? 11.5f : 13.f, f.ink, ALIGN_LEFT, true, .6f);
        Rect r{x, y + 38, compact ? 143.f : EnvelopePlot::width,
               compact ? 61.f : EnvelopePlot::height};
        glass(r);
        const EnvelopePlot plot(r.x, r.y, p[id], p[id + 1], p[id + 2], p[id + 3], compact);
        const float margin = compact ? 7.5f : EnvelopePlot::margin;
        grid(r.inset(margin), 4, 2);
        line(plot.origin.x, plot.origin.y, r.x + r.w - margin, plot.origin.y, f.edge);
        // A schematic of the four controls. The DSP keeps its exponential decay and release.
        const EnvelopePlot::Point nodes[] = {plot.attack, plot.decay, plot.sustain, plot.release};
        beginPath();
        moveTo(plot.origin.x, plot.origin.y);
        for (auto point : nodes)
            lineTo(point.x, point.y);
        strokeColor(color);
        strokeWidth(1.7f);
        stroke();
        const char *titles[] = {"Attack", "Decay", "Sustain", "Release"};
        for (int j = 0; j < 4; ++j) {
            const int param = id + j;
            auto point = nodes[j];
            Rect field = compact ? Rect{x + 156 + j * 55, y + 28, 54, 54}
                                 : Rect{x + j * r.w / 4, y + 140, r.w / 4, 42};
            const auto hit = point.hit().inset(compact ? 4.5f : 0.f);
            add(hit, j == 2 ? Kind::LevelHandle : Kind::TimeHandle, param);
            add(field, Kind::EnvelopeValue, param);
            const bool editing = entry.id == param;
            const bool active =
                entry.id >= 0 ? editing : held == param || (held < 0 && (over(hit) || over(field)));
            if (active) {
                const char *hint = j == 2 ? "Drag up / down" : "Drag left / right";
                if (editing)
                    hint = entry.level() ? "0 - 100%" : "1 - 8192 ms";
                else if (held == param && drag.kind == Kind::EnvelopeValue)
                    hint = "Shift for fine edits";
                else if (held < 0 && over(field))
                    hint = "Double-click to type";
                label(x + (compact ? 375 : r.w), y + 20, hint, 11, color, ALIGN_RIGHT);
                box(field, fade(color, .11f));
            }
            Rect handle{point.x - 3, point.y - 3, 6, 6};
            if (active)
                handle = handle.inset(-1);
            box(handle, active ? color : blackInk, .6f);
            edge(handle, active ? white : color, .6f, 1.5f);
            label(field.cx(), field.y + 10, titles[j], compact ? 10.5f : 12.f,
                  active ? color : f.sub);
            const float textY = field.y + (compact ? 40 : 28);
            if (compact)
                glass({field.x + 2, textY - 13, field.w - 4, 26});
            if (editing) {
                Rect input{field.x + 1, textY - 10, field.w - 2, 21};
                box(input, blackInk);
                edge(input, entry.invalid ? warning : f.secondary);
                label(field.cx(), textY, entry.text + "|", 12, white);
            } else
                label(field.cx(), textY, display(param, p[param]), compact ? 11.f : 12.5f,
                      active ? color : f.ink);
        }
    }
    void synth() {
        for (int n = 0; n < 2; ++n) {
            float y = 65 + 193 * n;
            panel({9, y, 473, 187});
            line(20, y + 94, 470, y + 94, fade(f.edge, .7f));
            oscillator(y + 2, n * 2);
            oscillator(y + 95, n * 2 + 1);
            panel({698, y, 493, 187});
            line(943, y + 10, 943, y + 177, f.edge);
            envelope(708, y, layer(n) + FAttack, n ? "FILTER ENV B" : "FILTER ENV A", f.secondary);
            envelope(954, y, layer(n) + Attack, n ? "AMP ENV B" : "AMP ENV A", f.accent);
            // With a shared signal a filter can be in use while its oscillator pair is off.
            Rect controls = filterFed(n) ? Rect{944, y + 1, 246, 185} : Rect{699, y + 1, 491, 185};
            if (!hasSource(n) && !over(controls) && !(held >= layer(n) && held < layer(n + 1)) &&
                !(entry.id >= layer(n) && entry.id < layer(n + 1)))
                box(controls, fade(blackInk, .29f), 0);
        }
        panel({488, 65, 204, 187});
        filterSummary();
        lfoPair(488);
    }
    void lfoPair(float x) {
        panel({x, 258, 204, 187});
        lfoRow(x, 258, 0);
        line(x + 10, 352, x + 193, 352, fade(f.edge, .7f));
        lfoRow(x, 351, 1);
    }
#include "Matrix.inc"
    void rhythm() {
        panel({9, 452, 1182, 81});
        const bool arp = p[Arp] > 0, gate = p[Trance] > .001f;
        label(21, 473, "ARP & GATE", 13, f.ink, ALIGN_LEFT, true, .65f);
        if (arp || gate) {
            const char *lane = !arp ? "Gate level" : gate ? "Velocity + gate" : "Step velocity";
            label(323, 473, lane, 12, f.secondary, ALIGN_RIGHT, false);
        }
        // Gate-only playback is a shortcut for the same two automation lanes.
        // It leaves the notes held and uses the pattern for amplitude.
        Rect off{20, 488, 32, 28}, gateOnly{55, 488, 39, 28};
        button(off, "Off", false, 11.5f);
        add(off, Kind::Value, Arp, 0);
        if (!arp && !gate)
            line(off.x + 6, 513, off.x + off.w - 6, 513, f.secondary, 2);
        button(gateOnly, "Gate", !arp && gate, 11.5f);
        add(gateOnly, Kind::GateOnly, Trance);
        line(100, 490, 100, 516, f.edge);
        const char *directions[] = {"Up", "Down", "Up/Down", "Rand", "Chord"};
        const float edges[] = {106, 137, 181, 240, 281, 329};
        for (int n = 0; n < 5; ++n) {
            Rect r{edges[n], 488, edges[n + 1] - edges[n] - 3, 28};
            add(r, Kind::Value, Arp, n + 1);
            button(r, directions[n], p[Arp] == n + 1, 11.5f);
        }
        line(336, 463, 336, 522, f.edge);
        readout({344, 470, 54, 46}, Octaves, "OCTAVES");
        label(435, 477, "RATE", 11, f.sub);
        select({404, 486, 62, 30}, Rate);
        readout({470, 470, 57, 46}, Tempo, "BPM");
        readout({530, 470, 57, 46}, Length, "STEPS");
        glass({596, 460, 448, 47});
        for (int n = 0; n < 16; ++n) {
            Rect bar{596.f + 28 * n, 460, 28, 47};
            Rect number{bar.x, 508, bar.w, 22};
            add(bar, Kind::Bar, Step + n);
            add(number, Kind::Value, Length, n + 1);
            const bool inLoop = n < p[Length], lit = n == currentStep;
            if (n == p[Length])
                line(bar.x, 461, bar.x, 506, f.secondary, 1.5f);
            else if (n % 4 == 0 && n)
                line(bar.x, 461, bar.x, 505, f.edge);
            Rect track{bar.x + 3, bar.y + 5, bar.w - 6, bar.h - 10};
            box(track, n % 4 ? C(40, 38, 36) : C(51, 48, 44), 1);
            const float h = p[Step + n] * track.h;
            C c = !inLoop            ? f.edge
                  : lit || over(bar) ? white
                  : arp || gate      ? f.accent
                                     : C(150, 139, 121);
            if (h > 0)
                grad({track.x, track.y + track.h - h, track.w, h}, c, fade(c, .72f), 1);
            if (lit || over(bar))
                edge(track.inset(-1), f.light, 1);
            if (over(number) || lit)
                box(number.inset(1), f.edge, 2);
            label(number.cx(), number.cy(), std::to_string(n + 1), 11.5f,
                  over(number) || lit ? white
                  : inLoop            ? (n % 4 == 0 ? f.ink : f.sub)
                                      : f.edge);
        }
        dial(1082, 493, 15, Gate, "GATE TIME");
        dial(1151, 493, 15, Trance, "GATE MIX");
    }
#include "Effects.inc"
    void footer() {
        for (int n = 0; n < 3; ++n) {
            Rect r{20.f + 74 * n, 542, 69, 27};
            button(r, n == 0 ? "POLY" : n == 1 ? "MONO" : "LEGATO", p[Mode] == n, 11.5f);
            add(r, Kind::Value, Mode, n);
        }
        label(257, 556, "NOTES   " + std::to_string(playing) + " /", 11, f.sub, ALIGN_LEFT);
        select({329, 543, 55, 26}, Polyphony);
        const char *controls[] = {"GLIDE", "VELOCITY", "BEND RANGE"};
        const int ids[] = {Glide, Velocity, BendRange};
        for (int i = 0; i < 3; ++i) {
            float x = 389 + i * 143;
            label(x + 73, 556, controls[i], 11, f.sub, ALIGN_RIGHT);
            Rect r{x + 79, 543, 59, 26};
            glass(r);
            add(r, Kind::Knob, ids[i]);
            if (over(r))
                edge(r, f.secondary);
            label(r.cx(), r.cy(), display(ids[i], p[ids[i]]), 12, f.light);
        }
        line(827, 542, 827, 572, f.edge);
        for (int n = 0; n < 4; ++n) {
            const float x = 862 + 87 * n;
            label(x, 556, "M" + std::to_string(n + 1), 12, f.ink);
            dial(x + 31, 556, 14, Macro + n, "", false, true);
        }
        line(0, 581, 1200, 581, blackInk, 2);
    }
    const char *envelopeHint(int id) const {
        const int i = id < layer(1) ? layer(0) : layer(1);
        if ((id == i + Decay || id == i + FDecay) && p[id + 1] == 1)
            return "Flat at 100% sustain";
        if (id >= i + FAttack) {
            if (p[i + Type] == 5 || p[i + Env] == 0)
                for (int j = 0; j < mod::routes; ++j)
                    if ((p[route(j)] == mod::Filter ||
                         p[route(j)] == (i == layer(0) ? mod::FilterA : mod::FilterB)) &&
                        p[route(j) + 2] != 0)
                        return "Routed via matrix";
            if (p[i + Type] == 5)
                return "Filter bypassed";
            if (p[i + Env] == 0)
                return "Filter depth 0%";
        }
        return nullptr;
    }
    void statusDisplay() {
        auto control = held >= 0 ? drag : target();
        int id = held >= 0 ? held : control.id;
        if (entry.id >= 0) {
            label(184, 29, specs[entry.id].name, 13, f.sub, ALIGN_LEFT);
            label(452, 29, entry.invalid ? "Outside range" : "Enter / Esc", 12,
                  entry.invalid ? warning : f.secondary, ALIGN_RIGHT);
        } else if (!popup && control.kind == Kind::GateOnly) {
            label(321, 29, "Pulse held notes without retriggering", 13, f.ink);
        } else if (!popup && control.kind == Kind::Value && id == Length) {
            label(321, 29, "End loop at step " + std::to_string(control.option), 13, f.ink);
        } else if (!popup && control.kind == Kind::Value && id == Arp && !control.option) {
            label(321, 29, "Stop arp and gate", 13, f.ink);
        } else if (!popup && control.kind == Kind::FilterLink) {
            label(321, 29, linked ? "Edit filters independently" : "Move both filters together", 13,
                  f.ink);
        } else if (!popup && control.kind == Kind::FilterHandle) {
            label(184, 29, id == layer(0) + Cutoff ? "Cutoff A" : "Cutoff B", 12, f.sub, ALIGN_LEFT);
            label(452, 29, display(id, p[id]) + "    Res " + display(id + 1, p[id + 1]), 12,
                  f.secondary, ALIGN_RIGHT);
        } else if (!popup && id == FilterBalance) {
            label(184, 29, "Filter Balance", 13, f.sub, ALIGN_LEFT);
            label(452, 29, balanceLabel(), 13, f.secondary, ALIGN_RIGHT);
        } else if (!popup && (id == Division || id == DelayShift)) {
            label(184, 29, "Delay  " + delayClock().label(), 13, f.sub, ALIGN_LEFT);
            label(452, 29, "First echo  " + firstEcho(), 13, f.secondary, ALIGN_RIGHT);
        } else if (!popup && id >= Macro && id < Macro + 4 && control.kind == Kind::Knob) {
            const int n = id - Macro;
            label(184, 29, "M" + std::to_string(n + 1) + "   /   CC" + std::to_string(16 + n), 12,
                  f.sub, ALIGN_LEFT);
            label(321, 29, macroSummary(n), 12, f.ink);
            label(452, 29, display(id, p[id]), 14, f.secondary, ALIGN_RIGHT);
        } else if (!popup && partner(id) >= 0) {
            const int field = (id - layer(0)) % LayerSize;
            label(184, 29, specs[layer(0) + field].name, 12, f.sub, ALIGN_LEFT);
            for (int n = 0; n < 2; ++n) {
                const int param = layer(n) + field;
                label(366 + 86 * n, 29, (n ? "B  " : "A  ") + display(param, p[param]), 12,
                      param == id ? f.secondary : white, ALIGN_RIGHT);
            }
        } else if (!popup && id >= 0 && control.kind != Kind::Tab) {
            label(184, 29, specs[id].name, 13, f.sub, ALIGN_LEFT);
            float value = control.kind == Kind::Value ? control.option : p[id];
            const bool envelope = control.kind == Kind::EnvelopeValue ||
                                  control.kind == Kind::TimeHandle ||
                                  control.kind == Kind::LevelHandle;
            const char *hint = envelope && held < 0 ? envelopeHint(id) : nullptr;
            const auto detail = envelope ? envelopeDetail(id, value) : display(id, value);
            label(452, 29, hint ? hint : detail, hint ? 12 : 14, f.secondary, ALIGN_RIGHT);
        } else if (!notice.empty() && Clock::now() <= noticeUntil) {
            label(321, 29, notice, 13, f.accent);
        } else {
            int match = -1;
            for (int i = 0; i < int(programs.size()); ++i)
                if (p == programs[i].patch)
                    match = i;
            if (match >= 0)
                program = match;
            label(184, 29, programs[program].kind, 11, f.sub, ALIGN_LEFT);
            label(452, 29, std::string(programs[program].name) + (match < 0 ? " *" : ""), 17, f.light,
                  ALIGN_RIGHT);
        }
    }
    static constexpr float wheelInset = 8;
    void performanceWheel(Rect r, int id) {
        add(r, Kind::Wheel, id);
        const bool pitch = id == Bend, active = held == id || over(r);
        const C tint = pitch ? f.secondary : f.accent;
        const float x = r.cx(), end = r.y + r.h - wheelInset;
        const float y = end - (r.h - 2 * wheelInset) * specs[id].norm(p[id]);

        // A recessed roller. Keep the grab area wider than the visible slot.
        Rect slot{x - 13, r.y, 26, r.h};
        box(slot, blackInk, 5);
        edge(slot, C(61, 59, 55), 5);
        Rect face = slot.inset(3);
        C mid = active ? C(69, 67, 61) : C(54, 53, 50);
        grad({face.x, face.y, face.w, face.h / 2 + 2}, C(18, 18, 17), mid, 2);
        grad({face.x, face.cy(), face.w, face.h / 2}, mid, C(15, 15, 14), 2);
        for (int i = -2; i <= 2; ++i) {
            float v = r.cy() + 5 * i;
            line(x - 7, v, x + 7, v, fade(blackInk, .55f));
        }
        box({x - 10, y - 2.5f, 20, 5}, blackInk, 1);
        box({x - 9, y - 1.5f, 18, 3}, tint, 1);
        if (pitch)
            for (int side : {-1, 1})
                line(x + side * 16, r.cy(), x + side * 20, r.cy(), f.sub);
        label(x, 720, pitch ? "PITCH" : "MOD", 11, active ? tint : f.ink);
    }
    void keyboard() {
        performanceWheel({26, 601, 48, 104}, Bend);
        performanceWheel({92, 601, 48, 104}, Wheel);
        box({152, 593, 1036, 141}, blackInk);
        add({155, 595, 1031, 138}, Kind::Keybed);
        for (bool b : {false, true})
            for (int n = 0; n < 36; ++n) {
                if (black(n) != b)
                    continue;
                Rect key = keyRect(n);
                const int note = typing.firstNote() + n;
                const bool on = note == audition || (notes & (1ull << n));
                if (b) {
                    box(key.inset(-1), blackInk, 3);
                    grad(key.inset(2), C(62, 61, 58), blackInk);
                    grad({key.x + 3, key.y + 7, 22, 67}, blackInk, on ? f.accent : C(42, 40, 39), 2);
                    line(key.x + 4, key.y + 74, key.x + 24, key.y + 74, silver);
                } else {
                    grad(key, C(166, 171, 181), C(170, 163, 152), 2);
                    grad({key.x, key.y, key.w, key.h - 5}, C(208, 203, 191),
                         on ? f.accent : C(236, 230, 215), 2);
                }
            }
    }
    static constexpr int bank = Count, quickModMenu = Count + 1;
    static constexpr Rect programBrowser{172, 9, 299, 39};
    void showNotice(std::string text) {
        notice = std::move(text);
        noticeUntil = Clock::now() + std::chrono::seconds(2);
    }
    void applyPatch(const Patch &values) {
        for (int i = 0; i < Count; ++i)
            if (p[i] != values[i])
                change(i, values[i]);
    }
    void quickModList() {
        static constexpr int quickSources[] = {mod::Wheel,  mod::Lfo1,     mod::Lfo2,
                                               mod::Filter, mod::Velocity, mod::Macro1,
                                               mod::Macro2, mod::Macro3,   mod::Macro4};
        const int existing = countRoutesForTarget(p, quickModTarget);
        const int rows = int(std::size(quickSources)) + (existing > 0 ? 1 : 0);
        const Rect r = menuBox(206, 34 + rows * 28 + 8);
        glass(r);
        edge(r, f.edge);
        label(r.x + 10, r.y + 18, "MOD  " + mod::labels[quickModTarget], 11.5f, f.sub, ALIGN_LEFT,
              true, .4f);
        line(r.x + 8, r.y + 30, r.x + r.w - 8, r.y + 30, f.edge);
        float y = r.y + 36;
        for (int src : quickSources) {
            menuRow({r.x + 6, y, r.w - 12, 27}, false, mod::sources[src], src);
            y += 28;
        }
        if (existing > 0)
            menuRow({r.x + 6, y, r.w - 12, 27}, false,
                    "Clear " + std::to_string(existing) + " route" + (existing > 1 ? "s" : ""), -1);
    }
    // Place a menu of the given size below its anchor, or above it when it does not fit.
    Rect menuBox(float w, float h) const {
        float x = std::clamp(anchor.cx() - w / 2, 8.f, W - w - 8), y = anchor.y + anchor.h + 5;
        if (y + h > H)
            y = std::max(5.f, anchor.y - h - 5);
        return {x, y, w, h};
    }
    void menuRow(Rect row, bool active, const std::string &name, int id) {
        if (row.has(mx, my) || active)
            box(row, fade(f.light, row.has(mx, my) ? .26f : .12f));
        label(row.x + 10, row.cy(), name, 13, active ? f.light : white, ALIGN_LEFT);
        add(row, Kind::Item, id);
    }
    // The programs by category, one heading per group (see ProgramMenu.hpp).
    void programList() {
        static const auto lines = programMenu();
        static const auto heights = programColumnHeights(lines);
        constexpr float column = 290, barHeight = 36;
        float contentHeight = *std::max_element(heights.begin(), heights.end());
        const int userLimit = std::min(int(userPresets.size()), 6);
        if (userLimit > 0)
            contentHeight =
                std::max(contentHeight, heights.back() + menuHeading + userLimit * menuItem);
        const Rect r = menuBox(column * heights.size(), contentHeight + barHeight);
        glass(r);
        edge(r, f.edge);
        const float dividerBottom = r.y + r.h - barHeight - 4;
        for (size_t c = 1; c < heights.size(); ++c)
            line(r.x + column * c, r.y + 10, r.x + column * c, dividerBottom, f.edge);
        std::vector<float> top(heights.size(), r.y + 6);
        for (const auto &l : lines) {
            const float left = r.x + column * l.column;
            float &y = top[l.column];
            if (l.program < 0) {
                const Rect bar{left + 6, y + 6, column - 12, 20};
                box(bar, fade(f.sub, .2f), 2);
                label(left + 16, bar.cy(), programGroups[l.group].heading, 12, f.ink, ALIGN_LEFT,
                      true, .6f);
                y += menuHeading;
                continue;
            }
            const Rect row{left + 6, y, column - 12, 28};
            y += menuItem;
            menuRow(row, l.program == program, programs[l.program].name, l.program);
            if (showsKind(l.group))
                label(left + column - 16, row.cy(), programs[l.program].kind, 11, silver,
                      ALIGN_RIGHT);
        }
        if (userLimit > 0) {
            const int col = int(heights.size()) - 1;
            const float left = r.x + column * col;
            float &y = top[col];
            const Rect bar{left + 6, y + 6, column - 12, 20};
            box(bar, fade(f.sub, .2f), 2);
            label(left + 16, bar.cy(), "USER", 12, f.accent, ALIGN_LEFT, true, .6f);
            y += menuHeading;
            for (int i = 0; i < userLimit; ++i) {
                const Rect row{left + 6, y, column - 12, 28};
                y += menuItem;
                menuRow(row, p == userPresets[i].patch, userPresets[i].name,
                        int(programs.size()) + i);
            }
        }
        const float footerY = r.y + r.h - barHeight;
        line(r.x + 8, footerY, r.x + r.w - 8, footerY, f.edge);
        constexpr const char *actions[] = {"INIT", "SAVE USER", "COPY PATCH", "PASTE PATCH"};
        for (int k = 0; k < 4; ++k) {
            const Rect btn{r.x + 10 + k * 108.f, footerY + 6, 100, 24};
            const bool disabled = k == 3 && !hasClipboard;
            if (!disabled)
                add(btn, Kind::Item, -1 - k);
            button(btn, actions[k], false, 10.5f);
            if (disabled)
                box(btn, fade(blackInk, .5f), 3);
        }
    }
    // Other lists wrap into balanced columns when they are taller than the window.
    void list() {
        hits.clear();
        box({0, 0, W, H}, fade(blackInk, .47f));
        if (menu == bank)
            return programList();
        if (menu == quickModMenu)
            return quickModList();
        if (menu == Division)
            return divisionList();
        if (menu == DelayPattern)
            return patternList();
        if (specs[menu].options == mod::sources)
            return sourceList();
        if (specs[menu].options == mod::destinations.data())
            return destinationList();
        int lo = int(specs[menu].lo), count = int(specs[menu].hi + 1) - lo;
        int columns = (count + menuRows - 1) / menuRows, rows = (count + columns - 1) / columns;
        float column = std::max(152.f, anchor.w);
        const Rect r = menuBox(column * columns, 29 * rows + 12);
        glass(r);
        edge(r, f.edge);
        for (int c = 1; c < columns; ++c)
            line(r.x + column * c, r.y + 10, r.x + column * c, r.y + r.h - 10, f.edge);
        for (int i = 0; i < count; ++i) {
            const float left = r.x + column * (i / rows);
            menuRow({left + 6, r.y + 6 + 29 * (i % rows), column - 12, 28}, i + lo == int(p[menu]),
                    display(menu, i + lo), i + lo);
        }
    }
    void onNanoDisplay() override {
        glStencilMask(0xffffffffu);
        glClearStencil(0);
        glClear(GL_STENCIL_BUFFER_BIT);
        save();
        scale(getWidth() / W, getHeight() / H);
#ifdef AWAKTH_CAPTURE
        prepareScene();
#endif
        hits.clear();
        popup = menu >= 0;
        grad({0, 0, W, H}, f.top, f.bottom, 0);
        header();
        switch (page) {
        case SynthPage:
            synth();
            break;
        case FiltersPage:
            filterPage();
            break;
        case MatrixPage:
            matrix();
            break;
        case EffectsPage:
            effects();
            break;
        }
        rhythm();
        footer();
        keyboard();
        statusDisplay();
        if (popup)
            list();
        restore();
    }
    Hit target() const {
        for (auto it = hits.rbegin(); it != hits.rend(); ++it)
            if (it->box.has(mx, my))
                return *it;
        return {};
    }
    void updateCursor() {
        using namespace DGL_NAMESPACE;
        const auto h = drag.box.w ? drag : target();
        auto next = h.box.w ? kMouseCursorHand : kMouseCursorArrow;
        switch (h.kind) {
        case Kind::Knob:
        case Kind::EnvelopeValue:
        case Kind::EqHandle:
        case Kind::LevelHandle:
        case Kind::Wheel:
            next = kMouseCursorUpDown;
            break;
        case Kind::TimeHandle:
        case Kind::Slider:
            next = kMouseCursorLeftRight;
            break;
        case Kind::FilterHandle:
        case Kind::Bar:
            next = kMouseCursorCrosshair;
            break;
        default:
            break;
        }
        if (cursor != next) {
            cursor = next;
            setCursor(cursor);
        }
    }
    void set(int id, float value) {
        value = specs[id].clamp(value);
        if (value == p[id])
            return;
        p[id] = value;
        setParameterValue(id, value);
        repaint();
    }
    void change(int id, float v) {
        editParameter(id, true);
        set(id, v);
        editParameter(id, false);
    }
    int partner(int id) const {
        if (!linked || id < layer(0) || id >= layer(2))
            return -1;
        const int field = (id - layer(0)) % LayerSize;
        if (field > Track)
            return -1;
        return layer(id < layer(1) ? 1 : 0) + field;
    }
    // Only mirror edits made here. Host automation and patch recalls always
    // write individual parameters, even while the link button is lit.
    void adjust(int id, float value, bool reset = false) {
        value = specs[id].clamp(value);
        if (const int other = partner(id); other >= 0) {
            const float next = specs[id].options ? value : p[other] + (value - p[id]);
            change(other, reset ? specs[other].def : next);
        }
        change(id, value);
    }
    void load(int index) {
        program = (index + int(programs.size())) % int(programs.size());
        applyPatch(programs[program].patch);
    }
    void play(int offset) {
        const int key = offset < 0 ? -1 : typing.firstNote() + offset;
        if (audition == key)
            return;
        if (instrument)
            instrument->audition.store(key);
        else {
            if (audition >= 0)
                sendNote(0, audition, 0);
            if (key >= 0)
                sendNote(0, key, 104);
        }
        audition = key;
        repaint();
    }
    void release() {
        play(-1);
        if (held >= 0) {
            if (held == Bend)
                set(held, 0);
            if (drag.kind == Kind::FilterHandle) {
                editParameter(held + 1, false);
                if (paired >= 0)
                    editParameter(paired + 1, false);
            }
            editParameter(held, false);
            held = -1;
        }
        if (paired >= 0) {
            editParameter(paired, false);
            paired = -1;
        }
        drag = {};
    }
    void move(bool fine) {
        if (drag.box.w <= 0)
            return;
        if (drag.kind == Kind::Keybed) {
            play(keyAt(mx, my));
            return;
        }
        if (held < 0)
            return;
        if (mx != lastX || my != lastY)
            previous = -1;
        Rect r = drag.box;
        if (drag.kind == Kind::Bar) {
            // Interpolate skipped columns when a fast stroke crosses several steps.
            const int to =
                Step + std::clamp(int(std::floor((mx - r.x) / r.w)) + drag.id - Step, 0, 15);
            const float value = std::clamp((r.y + r.h - 5 - my) / (r.h - 10), 0.f, 1.f);
            const float increment = (value - p[held]) / std::max(1, std::abs(to - held));
            while (held != to) {
                const float next = p[held] + increment;
                editParameter(held, false);
                held += held < to ? 1 : -1;
                editParameter(held, true);
                set(held, next);
            }
            focus = held;
            set(held, value);
        } else if (drag.kind == Kind::Slider)
            set(held, specs[held].value((mx - r.x - 5) / (r.w - 10)));
        else if (drag.kind == Kind::Wheel)
            set(held, specs[held].value((r.y + r.h - wheelInset - my) / (r.h - 2 * wheelInset)));
        else {
            float delta = (lastY - my + mx - lastX) / 155.f;
            if (drag.kind == Kind::FilterHandle) {
                delta = (mx - lastX) / r.w;
                const float res =
                    std::clamp(p[held + 1] + (fine ? .1f : 1.f) * (lastY - my) / r.h, 0.f, 1.f);
                set(held + 1, res);
                if (paired >= 0)
                    set(paired + 1, res + resOffset);
            }
            if (drag.kind == Kind::TimeHandle)
                delta = (mx - lastX) / EnvelopePlot::timeDrag;
            if (drag.kind == Kind::EnvelopeValue)
                delta = (lastY - my + mx - lastX) / EnvelopePlot::valueDrag;
            if (drag.kind == Kind::EqHandle)
                delta = (lastY - my) / eqTravel;
            if (drag.kind == Kind::LevelHandle)
                delta = (lastY - my) /
                        (page == FiltersPage ? EnvelopePlot::rise * 61 / 97 : EnvelopePlot::rise);
            dragValue = std::clamp(dragValue + (fine ? .1f : 1.f) * delta, 0.f, 1.f);
            const float value = specs[held].value(dragValue);
            set(held, value);
            if (paired >= 0)
                set(paired, value + linkOffset);
        }
        lastX = mx;
        lastY = my;
    }
    bool onMouse(const MouseEvent &e) override {
        mx = e.pos.getX() * W / getWidth();
        my = e.pos.getY() * H / getHeight();
        if (e.button == DGL_NAMESPACE::kMouseButtonRight) {
            if (!e.press || menu >= 0)
                return false;
            Hit h = target();
            if (h.box.w && h.id >= 0 && h.id < Count) {
                const int t = modTargetForParameter(h.id);
                if (t >= 0) {
                    quickModTarget = t;
                    menu = quickModMenu;
                    anchor = h.box;
                    repaint();
                    return true;
                }
            }
            return false;
        }
        if (e.button != DGL_NAMESPACE::kMouseButtonLeft)
            return false;
        if (!e.press) {
            release();
            updateCursor();
            repaint();
            return true;
        }
        if (entry.id >= 0) {
            entry = {};
            repaint();
        }
        Hit h = target();
        if (menu >= 0) {
            if (h.kind == Kind::Item) {
                if (menu == bank) {
                    if (h.id == -1) {
                        for (int i = 0; i < int(programs.size()); ++i)
                            if (std::string(programs[i].name) == "Init Saw")
                                load(i);
                        showNotice("Loaded Init Saw");
                    } else if (h.id == -2) {
                        userPresets = loadUserPresets();
                        std::string saved;
                        if (saveUserPreset(nextUserPresetName(userPresets), p, saved)) {
                            userPresets = loadUserPresets();
                            showNotice("Saved " + saved);
                        } else
                            showNotice("Could not save preset");
                    } else if (h.id == -3) {
                        clipboard = p;
                        hasClipboard = true;
                        showNotice("Copied patch");
                    } else if (h.id == -4 && hasClipboard) {
                        applyPatch(clipboard);
                        showNotice("Pasted patch");
                    } else if (h.id >= int(programs.size())) {
                        const int idx = h.id - int(programs.size());
                        if (idx >= 0 && idx < int(userPresets.size())) {
                            applyPatch(userPresets[idx].patch);
                            showNotice("Loaded " + userPresets[idx].name);
                        }
                    } else if (h.id >= 0)
                        load(h.id);
                } else if (menu == quickModMenu) {
                    if (h.id < 0) {
                        for (int r = 0; r < mod::routes; ++r)
                            if (p[route(r)] != mod::Off && int(p[route(r) + 1]) == quickModTarget) {
                                change(route(r), mod::Off);
                                change(route(r) + 2, 0);
                            }
                        showNotice("Cleared " + mod::labels[quickModTarget]);
                    } else {
                        const int slot = findFreeRoute(p);
                        if (slot >= 0) {
                            change(route(slot), float(h.id));
                            change(route(slot) + 1, float(quickModTarget));
                            change(route(slot) + 2, .35f);
                            showNotice(std::string(mod::sources[h.id]) + " -> " +
                                       mod::labels[quickModTarget]);
                        } else
                            showNotice("Mod matrix full (16/16)");
                    }
                } else if (menu == Division)
                    setDelayClock({h.id / 3, h.id % 3});
                else
                    adjust(menu, h.id);
            }
            menu = -1;
            repaint();
            return true;
        }
        if (!h.box.w)
            return false;
        int id = h.id;
        focus = -1;
        switch (h.kind) {
        case Kind::Keybed:
            drag = h;
            play(keyAt(mx, my));
            break;
        case Kind::GateOnly:
            change(Arp, 0);
            if (p[Trance] <= .001f)
                change(Trance, 1);
            break;
        case Kind::Value:
            if (id == Arp && h.option == 0)
                change(Trance, 0);
            change(id, h.option);
            break;
        case Kind::FilterLink:
            linked = !linked;
            break;
        case Kind::Nudge:
            focus = id;
            previous = -1;
            if (id == DelayShift)
                shiftClock(h.option);
            else
                change(id, p[id] + h.option);
            break;
        case Kind::Prev:
            load(program - 1);
            break;
        case Kind::Next:
            load(program + 1);
            break;
        case Kind::Program:
        case Kind::Choice:
            menu = h.kind == Kind::Program ? bank : id;
#ifndef AWAKTH_CAPTURE
            if (menu == bank)
                userPresets = loadUserPresets();
#endif
            anchor = h.box;
            break;
        case Kind::Button:
            change(id, !p[id]);
            break;
        case Kind::Tab:
            page = id;
            break;
        case Kind::Item:
            break;
        default: {
            auto now = Clock::now();
            focus = id;
            if (previous == id && previousKind == h.kind &&
                std::chrono::duration<double>(now - click).count() < .32) {
                if (h.kind == Kind::EnvelopeValue)
                    entry.id = id;
                else {
                    adjust(id, specs[id].def, true);
                    if (h.kind == Kind::FilterHandle)
                        adjust(id + 1, specs[id + 1].def, true);
                }
                previous = -1;
                break;
            }
            previous = id;
            previousKind = h.kind;
            click = now;
            held = id;
            drag = h;
            lastX = mx;
            lastY = my;
            dragValue = specs[id].norm(p[id]);
            editParameter(id, true);
            paired = partner(id);
            if (paired >= 0) {
                linkOffset = p[paired] - p[id];
                editParameter(paired, true);
            }
            if (h.kind == Kind::FilterHandle) {
                editParameter(id + 1, true);
                if (paired >= 0) {
                    resOffset = p[paired + 1] - p[id + 1];
                    editParameter(paired + 1, true);
                }
            }
            move(false);
        }
        }
        repaint();
        return true;
    }
    bool onMotion(const MotionEvent &e) override {
        mx = e.pos.getX() * W / getWidth();
        my = e.pos.getY() * H / getHeight();
        move(e.mod & DGL_NAMESPACE::kModifierShift);
        updateCursor();
        repaint();
        return true;
    }
    void nudge(int id, float delta) {
        if (id == Division || id == DelayShift)
            return shiftClock(delta > 0 ? 1 : -1);
        const auto &s = specs[id];
        if (s.unit == Unit::Seconds && id != Glide) {
            adjust(id, nudgeTime(p[id], delta));
            return;
        }
        adjust(id, p[id] + (s.integer() ? (delta > 0 ? 1 : -1) : delta * (s.hi - s.lo) * .01f));
    }
    bool onScroll(const ScrollEvent &e) override {
        mx = e.pos.getX() * W / getWidth();
        my = e.pos.getY() * H / getHeight();
        auto h = target();
        if (menu >= 0 || held >= 0 || entry.id >= 0 ||
            !(h.kind == Kind::Knob || h.kind == Kind::EnvelopeValue || h.kind == Kind::TimeHandle ||
              h.kind == Kind::LevelHandle || h.kind == Kind::FilterHandle ||
              h.kind == Kind::EqHandle || h.kind == Kind::Choice || h.kind == Kind::Slider ||
              h.kind == Kind::Bar || h.kind == Kind::Nudge) ||
            !e.delta.getY())
            return false;
        focus = h.id;
        nudge(h.id, e.delta.getY() * ((e.mod & DGL_NAMESPACE::kModifierShift) ? .1f : 1));
        return true;
    }
    void releasePlayingKeys() {
        typing.releaseAll([this](int key, int velocity) { sendNote(14, key, velocity); });
        release();
    }
    void uiFocus(bool focused, DGL_NAMESPACE::CrossingMode) override {
        if (!focused) {
            entry = {};
            previous = -1;
            repaint();
            if (standalone)
                releasePlayingKeys();
            else
                release();
        }
    }
    bool editEnvelope(unsigned key) {
        using namespace DGL_NAMESPACE;
        if (key == kKeyEscape)
            entry = {};
        else if (key == kKeyEnter || key == kKeyPadEnter) {
            float value;
            if (entry.parse(value)) {
                adjust(entry.id, value);
                entry = {};
            } else if (entry.text.empty())
                entry = {};
            else
                entry.invalid = true;
        } else if (key == kKeyBackspace || key == kKeyDelete) {
            if (!entry.text.empty())
                entry.text.pop_back();
            entry.invalid = false;
        } else if (key >= kKeyPad0 && key <= kKeyPad9)
            entry.append(char('0' + key - kKeyPad0));
        else if (key == kKeyPadDecimal || key == kKeyPadSeparator)
            entry.append('.');
        else if (key < 128)
            entry.append(char(key));
        repaint();
        return true;
    }
    bool onKeyboard(const KeyboardEvent &e) override {
        constexpr uint shortcuts = DGL_NAMESPACE::kModifierControl | DGL_NAMESPACE::kModifierAlt |
                                   DGL_NAMESPACE::kModifierSuper;
        if (entry.id >= 0 && e.press)
            return !(e.mod & shortcuts) && editEnvelope(e.key);
        if (e.press && e.key == DGL_NAMESPACE::kKeyEscape) {
            menu = -1;
            releasePlayingKeys();
            repaint();
            return true;
        }
        // Key-up must still reach the original note if a menu or shortcut
        // modifier was activated after the note started.
        if (standalone && (!e.press || (menu < 0 && !(e.mod & shortcuts)))) {
            const int before = typing.firstNote();
            if (typing.handle(e.key, e.press,
                              [this](int key, int velocity) { sendNote(14, key, velocity); })) {
                if (before != typing.firstNote()) {
                    if (instrument)
                        instrument->displayStart.store(typing.firstNote());
                    repaint();
                }
                return true;
            }
        }
        if (!e.press)
            return false;
        if (focus < 0 || menu >= 0 || held >= 0)
            return false;
        const float amount = (e.mod & DGL_NAMESPACE::kModifierShift) ? .1f : 1.f;
        if (e.key == DGL_NAMESPACE::kKeyUp || e.key == DGL_NAMESPACE::kKeyRight)
            nudge(focus, amount);
        else if (e.key == DGL_NAMESPACE::kKeyDown || e.key == DGL_NAMESPACE::kKeyLeft)
            nudge(focus, -amount);
        else
            return false;
        return true;
    }
#ifdef AWAKTH_CAPTURE
#include "Capture.inc"
#endif
};
UI *createUI() {
    return new Editor;
}
END_NAMESPACE_DISTRHO
