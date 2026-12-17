// Included inside Editor. The plots use base patch values, with live phase
// and detector readings passed from the processor once per render block.
fx::Motion motion{};
plots::Room roomPlot;
static constexpr float displayHeight = 58, eqTravel = (displayHeight - 12) * .96f;
Clock::time_point lastPlot{};

bool updatePlots() {
    if (page != EffectsPage || Clock::now() - lastPlot < std::chrono::milliseconds(30))
        return false;
    lastPlot = Clock::now();
    const fx::Motion next{p[Phaser] ? instrument->sweep.load(std::memory_order_relaxed) : 0.f,
                          p[Chorus] ? instrument->spin.load(std::memory_order_relaxed) : 0.f,
                          p[Comp] ? instrument->detector.load(std::memory_order_relaxed) : 0.f};
    const bool changed =
        next.sweep != motion.sweep || next.spin != motion.spin || next.detector != motion.detector;
    motion = next;
    return changed;
}
template <class Function> void plotLine(Rect b, C ink, Function fn) {
    beginPath();
    const int samples = int(b.w);
    for (int n = 0; n <= samples; ++n) {
        const float t = float(n) / samples;
        const float x = b.x + t * b.w, y = b.cy() - .48f * b.h * std::clamp(fn(t), -1.f, 1.f);
        if (n)
            lineTo(x, y);
        else
            moveTo(x, y);
    }
    strokeColor(ink);
    strokeWidth(1.5f);
    stroke();
}

delay::Clock delayClock() const {
    return delay::clock(int(p[Division]), int(p[DelayShift]));
}
void setDelayClock(delay::Clock c) {
    // Prefer the original automation value when the clock is one of the old eight.
    const int base = delay::closestBase(c);
    const int shift = c.row - delay::original[base].row;
    if (p[Division] != base)
        change(Division, base);
    if (p[DelayShift] != shift)
        change(DelayShift, shift);
}
void shiftClock(int delta) {
    auto c = delayClock();
    c.row = std::clamp(c.row + delta, 0, 6);
    setDelayClock(c);
}
void divisionList() {
    constexpr const char *columns[] = {"TRIPLET", "STRAIGHT", "DOTTED"};
    const Rect r = menuBox(282, 238);
    glass(r);
    edge(r, f.edge);
    const auto current = delayClock();
    for (int col = 0; col < 3; ++col) {
        const float x = r.x + 7 + 90 * col;
        label(x + 44, r.y + 16, columns[col], 11, f.sub);
        for (int row = 0; row < 7; ++row) {
            const Rect cell{x, r.y + 29 + 29 * row, 88, 27};
            const bool selected = current.row == row && current.column == col;
            if (selected || cell.has(mx, my))
                box(cell, fade(f.light, cell.has(mx, my) ? .24f : .12f), 2);
            label(cell.cx(), cell.cy(), delay::Clock{row, col}.label(), 13,
                  selected ? f.accent : white);
            add(cell, Kind::Item, row * 3 + col);
        }
    }
}
void patternList() {
    const Rect r = menuBox(218, 29 * std::size(delay::patterns) + 12);
    glass(r);
    edge(r, f.edge);
    for (int i = 0; i < int(std::size(delay::patterns)); ++i) {
        const auto &pattern = delay::patterns[i];
        const Rect row{r.x + 6, r.y + 6 + i * 29, r.w - 12, 28};
        menuRow(row, i == p[DelayPattern], pattern.name, i);
        for (int k = 0; k < 8; ++k) {
            constexpr float pingPong[] = {0, 1, 0, -.73f, 0, .53f, 0, -.39f};
            const float g = i ? pattern.taps[k] : pingPong[k];
            const float h = std::abs(g) * 10;
            const float x = row.x + 110 + k * 11;
            box({x, row.cy() - .5f, 7, 1}, fade(f.sub, .4f));
            if (g)
                box({x, row.cy() - (g > 0 ? h : 0), 7, h}, g > 0 ? f.accent : f.secondary, 1);
        }
    }
}
float delaySeconds() const {
    return delayBeats(p[Division], p[DelayShift]) * 60 / (hostBpm ? hostBpm : p[Tempo]);
}
std::string firstEcho() const {
    const float step = std::min(delaySeconds(), delay::maxSeconds);
    const float t = p[DelayPattern]
                        ? step * delay::firstStep(int(p[DelayPattern]), p[DelaySwing])
                        : step + delay::classicOffset(step, delay::maxSeconds, p[DelaySwing]);
    return std::to_string(std::lround(t * 1000)) + " ms";
}
void divisionControl(float x, float y) {
    const Rect field{x - 46, y - 15, 92, 30};
    glass(field);
    Rect middle{field.x + 17, field.y, field.w - 34, field.h};
    add(middle, Kind::Choice, Division);
    const float arrow = middle.x + middle.w - 6;
    const C ink = over(middle) ? white : f.light;
    label(x - 5, y, delayClock().label(), 12, ink);
    line(arrow - 3, y - 1, arrow, y + 2, ink, 1.3f);
    line(arrow, y + 2, arrow + 3, y - 1, ink, 1.3f);
    for (int d : {-1, 1}) {
        const Rect side{x + 37.5f * d - 8.5f, field.y, 17, field.h};
        add(side, Kind::Nudge, DelayShift, d);
        const C tint = over(side) ? white : silver;
        line(side.cx() - 3, y, side.cx() + 3, y, tint, 1.25f);
        if (d > 0)
            line(side.cx(), y - 3, side.cx(), y + 3, tint, 1.25f);
    }
    const bool limited = delaySeconds() > delay::maxSeconds;
    const int ms = int(std::lround(std::min(delaySeconds(), delay::maxSeconds) * 1000));
    label(x, y + 34, std::to_string(ms) + (limited ? " ms MAX" : " ms"), 11.5f,
          limited ? warning : f.light);
}
void echoPlot(Rect b, float sr) {
    // Adaptive beat axis. Each division is at least one step wide.
    const float tempo = hostBpm ? hostBpm : p[Tempo];
    const float step = std::min(delaySeconds(), delay::maxSeconds);
    const float beatsPerStep = step * tempo / 60;
    const float span = std::clamp(8.f / beatsPerStep, 8.f, 32.f);
    const float filter = std::abs(plots::low(plots::delay(2000, sr), fx::damping(p[Damp])));
    float level = (p[Echo] ? p[Echo] : 1.f) * filter;
    line(b.x, b.cy(), b.x + b.w, b.cy(), fade(f.sub, .5f));
    label(b.x + 4, b.y + 5, "L", 9, f.sub);
    label(b.x + 4, b.y + b.h - 5, "R", 9, f.sub);
    auto tap = [&](float time, float g) {
        if (time > span || std::abs(g) <= .001f)
            return;
        const float x = b.x + (b.w - 2) * time / span;
        const float h = b.h * .48f * (1 + plots::decibels(std::abs(g)) / 60);
        box({x - 2, b.cy() - (g < 0 ? 0 : h), 4, h},
            p[Echo] ? (g < 0 ? f.secondary : f.accent) : silver, .5f);
    };
    const int pattern = int(p[DelayPattern]);
    const auto taps = delay::levels(pattern);
    const float offset = delay::classicOffset(step, delay::maxSeconds, p[DelaySwing]) / step;
    for (int i = 0; i < span && level > .001f; i += pattern ? 4 : 1) {
        if (pattern) {
            for (int j = 0; j < 8; ++j)
                tap(i + delay::position(j, p[DelaySwing]), level * taps[j]);
        } else {
            tap(i + 1 + (i % 2 ? 0 : offset), i % 2 ? -level : level);
        }
        level *= p[Feedback] * filter;
    }
}
void reverbPlot(Rect b, C ink) {
    roomPlot.update(p);
    const float scale = (p[Reverb] ? p[Reverb] : 1.f) / .034f;
    auto height = [&](float amplitude) {
        return .48f * b.h * std::clamp(1 + plots::decibels(scale * amplitude) / 72, 0.f, 1.f);
    };
    float envelope = 0;
    for (int i = 0; i < plots::Room::bins; ++i) {
        float x = b.x + b.w * i / (plots::Room::bins - 1);
        const auto bin = roomPlot.peaks[i];
        const float top = height(bin.l), bottom = height(bin.r);
        if (top + bottom > .1f)
            line(x, b.cy() - top, x, b.cy() + bottom, ink, 1.3f);
    }
    beginPath();
    for (int i = 0; i < plots::Room::bins; ++i) {
        const auto bin = roomPlot.peaks[i];
        envelope = std::max(envelope * .969f, height(std::max(bin.l, bin.r)));
        const float x = b.x + b.w * i / (plots::Room::bins - 1);
        if (i)
            lineTo(x, b.cy() - envelope);
        else
            moveTo(x, b.cy() - envelope);
    }
    strokeWidth(1.4f);
    strokeColor(p[Reverb] ? f.secondary : silver);
    stroke();
}
void effectGraph(Rect r, int parameter, bool active) {
    glass(r);
    const C ink = active ? f.accent : f.sub;
    const C reference = fade(f.sub, .42f);
    const Rect b = r.inset(6);
    const float sr = std::max(8000.f, float(getSampleRate()));
    grid(b, parameter == Echo ? 8 : 6, 4);
    switch (parameter) {
    case Distortion: {
        // A rising ramp through the waveshaper and its tone filter.
        plotLine(b, reference, [](float t) { return t * 2 - 1; });
        const float drive = p[Distortion];
        Smooth filter{fx::driven(-1, drive)};
        plotLine(b, ink, [&](float t) {
            const float x = 2 * t - 1;
            const float wet = filter.low(fx::driven(x, drive), fx::tone(p[Tone]));
            return x + drive * (wet - x);
        });
        break;
    }
    case Phaser: {
        const float pole = fx::phaserPole(motion.sweep);
        // The grey line previews the notch locations even when the mix is dry.
        auto response = [&](float t, float mix) {
            return .65f + plots::phaserDb(t, sr, pole, mix) / 12;
        };
        plotLine(b, active ? reference : ink, [&](float t) { return response(t, 1.f); });
        if (active)
            plotLine(b, ink, [&](float t) { return response(t, p[Phaser]); });
        break;
    }
    case Chorus: {
        const float cycles = std::min(4.f, 4 * hertz(p[ChorusRate]));
        for (int c = 0; c < 2; ++c)
            plotLine(b, active && !c ? f.secondary : ink, [&](float t) {
                return (fx::chorusDelay(motion.spin + t * cycles, c) - .011f) / .004f;
            });
        break;
    }
    case Bass: {
        const plots::Equalizer eq(p, sr);
        plotLine(b, ink, [&](float t) { return eq.db(t) / 12; });
        for (int id : {Bass, Treble}) {
            const float t = id == Bass ? .1f : .9f;
            const float x = b.x + b.w * t,
                        y = b.cy() - .48f * b.h * std::clamp(eq.db(t) / 12, -1.f, 1.f);
            Rect grab{x - 9, y - 9, 18, 18};
            add(grab, Kind::EqHandle, id);
            box({x - 3, y - 3, 6, 6}, over(grab) || held == id ? white : ink, 1);
        }
        break;
    }
    case Echo:
        echoPlot(b, sr);
        break;
    case Reverb:
        reverbPlot(b, ink);
        break;
    case Comp: {
        // Static gain reduction, before make-up and output soft clipping.
        plotLine(b, reference, [](float t) { return 2 * t - 1; });
        auto curve = [&](float t) { return 2 * plots::compressed(t, p[Comp]) - 1; };
        plotLine(b, ink, curve);
        if (active && motion.detector > .001f) {
            const float t = std::min(1.f, motion.detector);
            box({b.x + t * b.w - 3, b.cy() - .48f * b.h * curve(t) - 3, 6, 6}, f.secondary, 3);
        }
        break;
    }
    }
}

void effects() {
    struct Module {
        const char *name;
        int first, count;
        Rect panel;
    };
    static constexpr Module units[] = {
        {"SATURATION", Distortion, 2, {9, 65, 288, 187}}, {"PHASER", Phaser, 2, {307, 65, 288, 187}},
        {"CHORUS", Chorus, 2, {605, 65, 288, 187}},       {"EQUALIZER", Bass, 2, {903, 65, 288, 187}},
        {"DELAY", Echo, 5, {9, 258, 500, 187}},           {"REVERB", Reverb, 4, {519, 258, 392, 187}},
        {"COMPRESSOR", Comp, 1, {921, 258, 270, 187}}};
    static constexpr const char *titles[] = {"DRIVE", "TONE",   "MIX", "RATE",     "MIX",      "RATE",
                                             "BASS",  "TREBLE", "MIX", "DIVISION", "FEEDBACK", "DAMP",
                                             "MIX",   "DECAY",  "AIR", "AMOUNT"};
    static_assert(std::size(titles) == Comp - Distortion + 1);
    int index = 0;
    for (const auto &unit : units) {
        Rect r = unit.panel;
        const bool active = p[unit.first] != 0 || (unit.first == Bass && p[Treble] != 0);
        panel(r);
        label(r.x + 13, r.y + 16, "0" + std::to_string(++index), 11, active ? f.accent : f.sub,
              ALIGN_LEFT);
        label(r.x + 37, r.y + 16, unit.name, 12.5f, f.ink, ALIGN_LEFT, true, .52f);
        led(r.x + r.w - 16, r.y + 16, active);
        if (unit.first == Echo) {
            label(r.x + r.w - 181, r.y + 16, "PATTERN", 11, f.sub, ALIGN_RIGHT);
            select({r.x + r.w - 170, r.y + 5, 136, 22}, DelayPattern);
        }
        const bool compressor = unit.first == Comp;
        const Rect graph = compressor ? Rect{r.x + 12, r.y + 37, 145, 136}
                                      : Rect{r.x + 12, r.y + 32, r.w - 24, displayHeight};
        effectGraph(graph, unit.first, active);
        for (int k = 0; k < unit.count; ++k) {
            const int id = unit.first == Echo && k == 4     ? DelaySwing
                           : unit.first == Reverb && k == 3 ? PreDelay
                                                            : unit.first + k;
            const float x = compressor ? r.x + 214 : r.x + 7 + (r.w - 14) * (k + .5f) / unit.count;
            const float y = r.y + (compressor ? 104 : 140), radius = compressor ? 22 : 18;
            const char *title = id == DelaySwing ? "SWING"
                                : id == PreDelay ? "PRE"
                                                 : titles[id - Distortion];
            label(x, y - radius - 18, title, 11.5f, f.ink);
            if (id == Division) {
                divisionControl(x, y);
            } else {
                dial(x, y, radius, id, "", false, k > 0 && unit.first != Bass);
                label(x, y + radius + 16, display(id, p[id]), 12, f.light);
            }
        }
    }
}
