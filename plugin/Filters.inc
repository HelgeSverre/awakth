// Included inside Editor. Both pages edit the same two filters and mixer.
bool hasSource(int n) const {
    return p[osc(2 * n) + Enabled] || p[osc(2 * n + 1) + Enabled];
}
bool filterFed(int n) const {
    return hasSource(n) || (p[FilterRouting] && hasSource(1 - n));
}
bool filterActive(int n) const {
    const float weight = 1 - std::max(0.f, n ? -p[FilterBalance] : p[FilterBalance]);
    return filterFed(n) && weight > 0;
}
std::string balanceLabel() const {
    const float v = p[FilterBalance];
    const int percent = int(std::lround(std::abs(v) * 100));
    if (percent == 100)
        return v < 0 ? "A only" : "B only";
    if (!percent) {
        if (p[FilterRouting] == 0)
            return "A + B";
        return p[FilterRouting] == 1 ? "50 / 50" : "A into B";
    }
    if (p[FilterRouting] == 1) {
        const int b = int(std::lround((v + 1) * 50));
        return std::to_string(100 - b) + " / " + std::to_string(b);
    }
    return std::string(v < 0 ? "A  " : "B  ") + std::to_string(percent) + "%";
}
void balanceBar(float x, float y, float w) {
    const Rect r{x, y - 9, w, 18};
    add(r.inset(-3), Kind::Slider, FilterBalance);
    label(x - 13, y, "A", 11, f.accent);
    label(x + w + 13, y, "B", 11, f.secondary);
    glass(r);
    if (over(r) || held == FilterBalance)
        edge(r, f.light);
    for (int k = 1; k < 16; ++k) {
        const float h = k % 4 == 0 ? 4 : 2, xx = x + 2 + (w - 4) * k / 16;
        line(xx, y - h, xx, y + h, fade(f.sub, .48f));
    }
    const float pos = r.cx() + p[FilterBalance] * (w * .5f - 2);
    if (p[FilterBalance])
        box({std::min(r.cx(), pos), y - 1, std::abs(pos - r.cx()), 2},
            p[FilterBalance] < 0 ? f.accent : f.secondary, 0);
    if (liveFilter.active && std::abs(liveFilter.balance - p[FilterBalance]) > .005f) {
        const float lp = r.cx() + liveFilter.balance * (w * .5f - 2);
        box({std::min(pos, lp), y - 2, std::abs(lp - pos), 4}, fade(white, .45f), 1);
        box({lp - 1.5f, y - 5.5f, 3, 11}, f.accent, 1);
    }
    box({pos - 2.5f, y - 6.5f, 5, 13}, f.ink, 1);
}
void linkButton(Rect r, float size) {
    add(r, Kind::FilterLink);
    button(r, "LINK", linked, size);
}
void filterSummary() {
    label(499, 85, "FILTERS", 11, f.ink, ALIGN_LEFT, true, .45f);
    select({555, 73, 78, 24}, FilterRouting);
    linkButton({640, 73, 42, 23}, 10);
    for (int n = 0; n < 2; ++n) {
        const float cx = 540 + 100 * n;
        const int i = layer(n);
        select({cx - 41, 105, 82, 22}, i + Type);
        dial(cx, 170, 16, i + Cutoff, "", false, true,
             liveFilter.active ? liveFilter.cutoff[n] : -1.f);
        label(cx, 141, n ? "CUTOFF B" : "CUTOFF A", 11, n ? f.secondary : f.accent);
        label(cx, 201, display(i + Cutoff, p[i + Cutoff]), 11.5, filterFed(n) ? f.light : f.sub);
    }
    line(498, 214, 681, 214, f.edge);
    label(499, 232, "BAL", 10.5f, f.sub, ALIGN_LEFT);
    balanceBar(541, 232, 124);
}
void filterResponse(Rect r, int n) {
    const int i = layer(n);
    const C ink = n ? f.secondary : f.accent;
    glass(r);
    const Rect b{r.x + 10, r.y + 9, r.w - 20, r.h - 29};
    grid(b, 9, 4);
    FilterSettings settings;
    const float sr = std::max(8000.f, float(getSampleRate()));
    settings.configure(int(p[i + Type]), frequency(p[i + Cutoff]), p[i + Resonance], sr);
    auto yy = [&](float t) {
        const float db = plots::filterDb(settings, frequency(t), sr);
        return b.y + (12 - std::clamp(db, -48.f, 12.f)) * b.h / 60;
    };
    line(b.x, b.y + b.h * .2f, b.x + b.w, b.y + b.h * .2f, fade(f.sub, .45f));
    auto curve = [&] {
        beginPath();
        moveTo(b.x, yy(0));
        for (int j = 1; j <= int(b.w); ++j)
            lineTo(b.x + j, yy(j / b.w));
    };
    curve();
    lineTo(b.x + b.w, b.y + b.h);
    lineTo(b.x, b.y + b.h);
    closePath();
    fillPaint(linearGradient(b.x, b.y, b.x, b.y + b.h, fade(ink, .17f), fade(ink, .006f)));
    fill();
    curve();
    strokeWidth(1.7f);
    strokeColor(ink);
    stroke();
    if (liveFilter.active && settings.mode != 5 &&
        (std::abs(liveFilter.cutoff[n] - p[i + Cutoff]) > .004f ||
         std::abs(liveFilter.resonance[n] - p[i + Resonance]) > .004f)) {
        FilterSettings live;
        live.configure(settings.mode, frequency(liveFilter.cutoff[n]), liveFilter.resonance[n], sr);
        auto ly = [&](float t) {
            const float db = plots::filterDb(live, frequency(t), sr);
            return b.y + (12 - std::clamp(db, -48.f, 12.f)) * b.h / 60;
        };
        beginPath();
        moveTo(b.x, ly(0));
        for (int j = 1; j <= int(b.w); ++j)
            lineTo(b.x + j, ly(j / b.w));
        strokeWidth(1.25f);
        strokeColor(fade(white, .62f));
        stroke();
        const float lx = b.x + liveFilter.cutoff[n] * b.w, lyy = ly(liveFilter.cutoff[n]);
        box({lx - 2.5f, lyy - 2.5f, 5, 5}, white, 2.5f);
    }
    if (settings.mode != 5) {
        const float x = b.x + p[i + Cutoff] * b.w, y = yy(p[i + Cutoff]);
        line(x, y, x, b.y + b.h, fade(ink, .5f));
        add(b, Kind::FilterHandle, i + Cutoff);
        const float h = over(b) || held == i + Cutoff ? 4 : 3;
        box({x - h, y - h, h * 2, h * 2}, over(b) ? white : ink, 1);
    } else
        label(b.cx(), b.cy() + 8, "BYPASS", 12, f.sub);
    constexpr const char *freqs[] = {"20", "100", "1k", "10k", "20k"};
    constexpr float hz[] = {20, 100, 1000, 10000, 20000};
    for (int j = 0; j < 5; ++j)
        label(b.x + std::log10(hz[j] / 20) * b.w / 3, b.y + b.h + 10, freqs[j], 10, f.sub,
              j == 0   ? ALIGN_LEFT
              : j == 4 ? ALIGN_RIGHT
                       : ALIGN_CENTER);
}
void filterPanel(float x, int n) {
    const int i = layer(n);
    const C ink = n ? f.secondary : f.accent;
    panel({x, 65, 406, 380});
    label(x + 15, 86, n ? "FILTER B" : "FILTER A", 13, ink, ALIGN_LEFT, true, .65f);
    if (!filterFed(n))
        label(x + 112, 86, "NO INPUT", 10.5f, f.sub, ALIGN_LEFT);
    select({x + 269, 74, 96, 24}, i + Type);
    led(x + 385, 86, filterActive(n) && p[i + Type] != 5);
    filterResponse({x + 13, 108, 380, 105}, n);
    const int ids[] = {Cutoff, Resonance, Drive, Env, Track};
    const char *labs[] = {"CUTOFF", "RES", "DRIVE", "ENV", "TRACK"};
    for (int j = 0; j < 5; ++j) {
        float xx = x + (j == 0 ? 54.f : 139.f + 75 * (j - 1));
        int id = i + ids[j];
        const float live = !liveFilter.active ? -1.f
                           : j == 0           ? liveFilter.cutoff[n]
                           : j == 1           ? liveFilter.resonance[n]
                                              : -1.f;
        dial(xx, 270, j ? 17 : 23, id, "", false, j == 0, live);
        label(xx, 230, labs[j], 11, f.ink);
        label(xx, 311, display(id, p[id]), 11.5, f.light);
    }
    line(x + 13, 330, x + 393, 330, f.edge);
    envelope(x + 14, 331, i + FAttack, n ? "FILTER ENV B" : "FILTER ENV A", ink, true);
}
void routingDiagram(Routing mode) {
    glass({442, 155, 316, 129});
    auto wire = [&](float x, float y, float a, float b, C ink) { line(x, y, a, b, ink, 1.5f); };
    auto arrow = [&](float x, float y, C ink) {
        wire(x - 4, y - 3, x, y, ink);
        wire(x - 4, y + 3, x, y, ink);
    };
    auto node = [&](float cx, float cy, float w, const char *name, C ink) {
        Rect r{cx - w * .5f, cy - 14, w, 28};
        box(r, fade(ink, .08f), 2);
        edge(r, fade(ink, .6f), 2);
        label(cx, cy, name, 11.5f, ink);
    };
    const C neutral = f.sub;
    const char *input =
        hasSource(0) ? (hasSource(1) ? "A + B" : "A") : (hasSource(1) ? "B" : "EMPTY");
    auto pathColor = [&](int n) { return filterActive(n) ? (n ? f.secondary : f.accent) : silver; };
    if (mode == Routing::Serial) {
        node(486, 219, 60, input, f.ink);
        node(570, 219, 54, "FLT A", pathColor(0));
        node(651, 219, 54, "FLT B", pathColor(1));
        node(724, 219, 43, "OUT", f.ink);
        for (auto p : {std::array<float, 2>{516, 542}, {597, 623}, {678, 702}}) {
            wire(p[0], 219, p[1], 219, neutral);
            arrow(p[1], 219, neutral);
        }
    } else {
        if (mode == Routing::Parallel) {
            node(493, 219, 66, input, f.ink);
            wire(526, 219, 545, 219, neutral);
            wire(545, 191, 545, 247, neutral);
        }
        node(720, 219, 43, "OUT", f.ink);
        wire(670, 191, 670, 247, neutral);
        wire(670, 219, 697, 219, neutral);
        arrow(697, 219, neutral);
        for (int n = 0; n < 2; n++) {
            float y = 191 + 56 * n;
            const C ink = pathColor(n);
            if (mode == Routing::Split) {
                const bool first = p[osc(2 * n) + Enabled], second = p[osc(2 * n + 1) + Enabled];
                const char *source = first && second ? (n ? "B1 + B2" : "A1 + A2")
                                     : first         ? names[2 * n]
                                     : second        ? names[2 * n + 1]
                                                     : "EMPTY";
                node(493, y, 66, source, hasSource(n) ? f.ink : f.sub);
            }
            wire(mode == Routing::Parallel ? 545 : 526, y, 569, y, neutral);
            arrow(569, y, neutral);
            node(609, y, 76, n ? "FILTER B" : "FILTER A", ink);
            wire(647, y, 670, y, ink);
        }
    }
}
void filterPage() {
    filterPanel(9, 0);
    filterPanel(785, 1);
    panel({425, 65, 350, 380}, "ROUTING");
    const char *modes[] = {"SPLIT", "PARALLEL", "SERIAL"};
    for (int n = 0; n < 3; ++n) {
        const Rect tab{442.f + n * 107, 111, 102, 30};
        add(tab, Kind::Value, FilterRouting, n);
        button(tab, modes[n], p[FilterRouting] == n, 11.5);
    }
    routingDiagram(Routing(int(p[FilterRouting])));
    label(442, 309, "BALANCE", 12, f.ink, ALIGN_LEFT, true, .5f);
    label(757, 309, balanceLabel(), 12, f.light, ALIGN_RIGHT);
    balanceBar(464, 336, 272);
    line(440, 365, 760, 365, f.edge);
    linkButton({442, 385, 109, 32}, 12);
    label(570, 402, linked ? "Editing both filters" : "Edit both filters together", 11.5, f.sub,
          ALIGN_LEFT);
}
