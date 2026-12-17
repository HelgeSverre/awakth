// The two route columns share the same geometry. Each source, destination and
// bipolar amount is directly reachable without switching banks.
void routeColumn(float x, int first) {
    panel({x, 65, 483, 380});
    label(x + 16, 87, first ? "09 - 16" : "01 - 08", 12, f.sub, ALIGN_LEFT);
    label(x + 98, 87, "SOURCE", 11.5f, f.sub, ALIGN_CENTER, true, .45f);
    label(x + 257, 87, "DESTINATION", 11.5f, f.sub, ALIGN_CENTER, true, .45f);
    label(x + 400, 87, "AMOUNT", 11.5f, f.sub, ALIGN_CENTER, true, .45f);
    for (int j = 0; j < 8; ++j) {
        int n = first + j, i = route(n);
        float y = 125 + j * 40;
        const bool on = p[i] != 0;
        Rect row{x + 6, y - 19, 471, 38};
        line(x + 12, y - 20, x + 471, y - 20, fade(f.edge, .56f));
        if (over(row))
            box(row, fade(white, .025f), 2);
        label(x + 17, y, std::to_string(n + 1), 12, on ? white : silver);
        select({x + 33, y - 13, 128, 26}, i);
        line(x + 169, y, x + 182, y, on ? f.secondary : silver, 1.2f);
        line(x + 178, y - 4, x + 182, y, on ? f.secondary : silver, 1.2f);
        line(x + 178, y + 4, x + 182, y, on ? f.secondary : silver, 1.2f);
        select({x + 190, y - 13, 134, 26}, i + 1);
        Rect s{x + 336, y - 12, 84, 24};
        add(s, Kind::Slider, i + 2);
        glass(s);
        float v = p[i + 2], u = s.cx() + v * (s.w * .5f - 5);
        line(s.cx(), y - 8, s.cx(), y + 8, f.edge);
        if (v)
            box({std::min(s.cx(), u), y - 2, std::abs(s.cx() - u), 4}, v > 0 ? f.light : f.accent, 1);
        box({u - 2.5f, y - 7, 5, 14}, white, 1);
        Rect number{x + 423, y - 15, 56, 30};
        add(number, Kind::Knob, i + 2);
        label(number.cx(), y, display(i + 2, v), 12, over(number) ? f.secondary : f.ink);
        if (!on && !over(row) && !(held >= i && held <= i + 2))
            box(row, fade(blackInk, .34f), 0);
    }
}
std::string macroSummary(int n) const {
    int routes = 0, destination = 0;
    for (int j = 0; j < mod::routes; ++j) {
        if (p[route(j)] == mod::Macro1 + n) {
            ++routes;
            destination = route(j) + 1;
        }
    }
    if (!routes)
        return "Unassigned";
    if (routes > 1)
        return std::to_string(routes) + " routes";
    const int target = int(p[destination]);
    if (mod::depthTarget(target)) {
        const int controlled = route(target - mod::RouteDepth);
        const int underlying = int(p[controlled + 1]);
        if (p[controlled] != mod::Off && !mod::depthTarget(underlying))
            return mod::labels[underlying] + " Depth";
    }
    return mod::labels[target];
}
void matrix() {
    routeColumn(9, 0);
    routeColumn(498, 8);
    panel({987, 65, 204, 187}, "MACRO ROUTING");
    for (int n = 0; n < 4; ++n) {
        const float y = 119 + n * 37;
        if (n)
            line(999, y - 18, 1179, y - 18, fade(f.edge, .55f));
        label(1001, y, "M" + std::to_string(n + 1), 12, f.ink, ALIGN_LEFT);
        label(1029, y, "CC" + std::to_string(16 + n), 11, f.sub, ALIGN_LEFT);
        const auto target = macroSummary(n);
        label(1178, y, target, 11.5f, target == "Unassigned" ? silver : f.light, ALIGN_RIGHT);
    }
    lfoPair(987);
}

void routeChoice(Rect row, int value, const std::string &text, bool cell = false) {
    const bool active = p[menu] == value, hover = row.has(mx, my);
    if (active || hover)
        box(row.inset(1), fade(f.light, hover ? .24f : .14f), 2);
    else if (cell)
        box(row.inset(1), C(30, 30, 29), 2);
    label(cell ? row.cx() : row.x + 10, row.cy(), text, cell ? 12 : 13,
          active  ? f.secondary
          : hover ? white
          : cell  ? f.sub
                  : f.ink,
          cell ? ALIGN_CENTER : ALIGN_LEFT);
    add(row, Kind::Item, value);
}
void sourceList() {
    // Group related inputs without reordering their published numeric IDs.
    using namespace awakth::mod;
    constexpr int groups[][11] = {
        {Off, Lfo1, Lfo2, Lfo1Positive, Lfo2Positive, Amp, mod::Filter, AmpA, AmpB, FilterA, FilterB},
        {mod::Velocity, InverseVelocity, ReleaseVelocity, mod::Key, KeyPositive, NoteGate, NoteAge,
         NoteRandom, Alternate, -1, -1},
        {mod::Wheel, mod::Bend, Pressure, PolyPressure, Breath, Foot, Expression, Pedal, Timbre,
         Balance, Volume},
        {Macro1, Macro2, Macro3, Macro4, StepValue, StepGate, StepRamp, StepPosition, Constant, -1,
         -1}};
    const char *headings[] = {"LFO / ENVELOPE", "NOTE", "MIDI", "MACRO / STEP"};
    const float x = std::clamp(anchor.cx() - 324, 10.f, W - 658),
                y = std::clamp(anchor.cy() - 175, 14.f, H - 364);
    glass({x, y, 648, 350});
    for (int c = 0; c < 4; ++c) {
        const float left = x + 162 * c;
        if (c)
            line(left, y + 12, left, y + 338, f.edge);
        label(left + 16, y + 20, headings[c], 12, f.sub, ALIGN_LEFT, true, .6f);
        for (int j = 0; j < 11; ++j) {
            const int source = groups[c][j];
            if (source >= 0)
                routeChoice({left + 6, y + 35 + 28 * j, 150, 28}, source, sources[source]);
        }
    }
}
void destinationList() {
    // Each row offers every applicable scope. Selecting the column also selects
    // the parameter, so there is no intermediate category or layer menu.
    glass({63, 42, 1074, 659});
    const auto heading = [&](float x, float y, const char *title) {
        label(x, y, title, 12.5f, f.sub, ALIGN_LEFT, true, .5f);
    };
    heading(84, 66, "VOICE");
    heading(398, 66, "OSCILLATOR");
    heading(733, 66, "EFFECTS / OUT");
    heading(942, 66, "ROUTE DEPTH");
    for (float x : {376.f, 711.f, 920.f})
        line(x, 56, x, 687, f.edge);
    auto rowName = [&](float x, float y, float width, const char *title) {
        Rect row{x - 8, y, width, 27};
        if (row.has(mx, my))
            box(row, fade(white, .055f), 1);
        label(x, row.cy(), title, 13, row.has(mx, my) ? white : f.ink, ALIGN_LEFT);
    };
    for (int j = 0; j < mod::VoiceCount; ++j) {
        float y = 87 + 27 * j;
        rowName(84, y, 293, mod::voiceLabels[j]);
        for (int n = 0; n < 3; ++n)
            routeChoice({226.f + n * 46, y, 46, 27}, n * mod::VoiceCount + j,
                        n == 0   ? "All"
                        : n == 1 ? "A"
                                 : "B",
                        true);
    }
    for (int j = 0; j < mod::OscCount; ++j) {
        float y = 87 + 27 * j;
        rowName(398, y, 311, mod::oscLabels[j]);
        for (int n = 0; n < 4; ++n)
            routeChoice({519.f + n * 44, y, 44, 27}, mod::oscBase(n) + j, names[n], true);
    }
    line(398, 321, 689, 321, f.edge);
    heading(398, 343, "LFO / PERFORMANCE");
    for (int j = mod::Rate1; j < mod::RouteDepth; ++j)
        routeChoice({388, 360.f + (j - mod::Rate1) * 29, 310, 29}, j, mod::labels[j]);
    routeChoice({388, 592, 310, 29}, mod::FilterBalance, mod::labels[mod::FilterBalance]);
    routeChoice({388, 621, 310, 29}, mod::FmA, mod::labels[mod::FmA]);
    routeChoice({388, 650, 310, 29}, mod::FmB, mod::labels[mod::FmB]);
    for (int j = mod::Saturation; j < mod::Rate1; ++j)
        routeChoice({723, 87.f + (j - mod::Saturation) * 30, 185, 30}, j, mod::labels[j]);
    for (int n = 0; n < mod::routes; ++n)
        routeChoice({932, 87.f + n * 30, 193, 30}, mod::RouteDepth + n,
                    mod::labels[mod::RouteDepth + n]);
}
