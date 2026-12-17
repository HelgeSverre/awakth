// Only compiled into the developer capture executable.
int ticks = 0, scene = 0;
bool captured = false;
const bool cover = std::getenv("AWAKTH_CAPTURE_COVER") != nullptr;
static constexpr const char *files[] = {"synth",     "matrix",  "fx",           "linked", "programs",
                                        "entry",     "sources", "destinations", "arp",    "gate",
                                        "fx-active", "fx-dry",  "fx-max",       "delay",  "divisions",
                                        "patterns",  "filters", "serial",       "split"};
static constexpr int scenes = sizeof(files) / sizeof(*files);
std::array<bool, Count> reachable{};
// Freeze a chord from the actual engine for the README, without playing it
// through the audio device. The normal Synth capture stays on First Light.
void prepareCover() {
    if (notes)
        return;
    const auto patch = std::find_if(programs.begin(), programs.end(), [](const auto &program) {
        return std::string(program.name) == "Glass Shimmer";
    });
    require(patch != programs.end(), "README preset");
    program = int(patch - programs.begin());
    p = patch->patch;
    Engine engine;
    engine.prepare(48000);
    engine.reset(p);
    for (int key : {50, 57, 60, 65, 76})
        engine.midi(0x90, key, 102);
    for (int i = 0; i < 24000; ++i) {
        const Stereo s = engine.sample();
        if (i >= 24000 - 1024) {
            meter[0] = std::max(meter[0], std::abs(s.l));
            meter[1] = std::max(meter[1], std::abs(s.r));
        }
    }
    notes = engine.keyboard(typing.firstNote());
    playing = engine.voiceCount();
    require(playing == 5 && notes && meter[0] > 0 && meter[1] > 0, "README chord");
}
void prepareScene() {
    mx = my = -1;
    if (cover)
        return prepareCover();
    held = previous = menu = -1;
    entry = {};
    linked = scene == 3;

    program = linked ? 7 : 0;
    p = programs[program].patch;
    if (scene == 8 || scene == 9) {
        const char *name = scene == 8 ? "Climbing Arp" : "Gated Supersaw";
        for (const auto &patch : programs)
            if (std::string(patch.name) == name)
                p = patch.patch;
    }
    if (scene == 10) {
        p[Distortion] = .42f;
        p[Phaser] = .68f;
        p[Bass] = 4;
        p[Treble] = -2;
        p[Echo] = .36f;
        p[Division] = 3;
        p[Feedback] = .74f;
        p[Damp] = .07f;
        p[Tail] = .79f;
        p[Comp] = .55f;
    }
    if (scene == 11 || scene == 12) {
        for (int id = Distortion; id <= Comp; ++id)
            p[id] = scene == 12 ? specs[id].hi : 0;
    }
    if (scene >= 13 && scene <= 15) {
        p[Echo] = .52f;
        p[DelayPattern] = 3;
        p[Division] = 5;
        p[DelayShift] = -1;
        p[DelaySwing] = .36f;
        p[Feedback] = .58f;
        if (scene == 14 || scene == 15) {
            menu = scene == 14 ? Division : DelayPattern;
            anchor = scene == 14 ? Rect{133, 383, 58, 30} : Rect{339, 263, 136, 22};
        }
    }
    if (scene == 16 || scene == 17) {
        program = 1;
        p = programs[program].patch;
        p[FilterRouting] = scene == 16 ? 1 : 2;
        p[layer(0) + Type] = 0;
        p[layer(1) + Type] = 3;
        p[layer(0) + Cutoff] = std::log2(1850.f / 20) / 9.965784f;
        p[layer(1) + Cutoff] = std::log2(550.f / 20) / 9.965784f;
        p[layer(0) + Resonance] = .49f;
        p[layer(1) + Resonance] = .34f;
        p[layer(0) + Env] = .22f;
        p[layer(1) + Env] = .12f;
        p[osc(2) + Tune] = -12;
    }
    if (scene == 4) {
        menu = bank;
        anchor = programBrowser;
    }
    if (scene == 6 || scene == 7) {
        menu = route(15) + (scene - 6);
        anchor = {531, 392, 128, 26};
    }
    if (scene == 5) {
        entry.id = layer(0) + Attack;
        entry.text = "1.57";
    }
}
static void require(bool ok, const char *message) {
    if (!ok) {
        std::fprintf(stderr, "Editor check failed: %s\n", message);
        std::exit(1);
    }
}
void exerciseControls() {
    // Use the same event handlers as the host, with coordinates from the drawn controls.
    auto gesture = [&](Kind kind, int id, int option = 0, float dx = 0, float dy = 0) {
        auto found = std::find_if(hits.begin(), hits.end(), [&](const Hit &hit) {
            return hit.kind == kind && hit.id == id && hit.option == option;
        });
        require(found != hits.end(), "missing control");
        MouseEvent mouse;
        mouse.button = DGL_NAMESPACE::kMouseButtonLeft;
        mouse.press = true;
        mouse.pos.setPos(found->box.cx() * getWidth() / W, found->box.cy() * getHeight() / H);
        require(onMouse(mouse), "mouse down");
        if (dx || dy) {
            MotionEvent motion;
            motion.pos.setPos((found->box.cx() + dx) * getWidth() / W,
                              (found->box.cy() + dy) * getHeight() / H);
            require(onMotion(motion), "mouse move");
            mouse.pos = motion.pos;
        }
        mouse.press = false;
        require(onMouse(mouse) && held < 0 && paired < 0, "mouse release");
    };
    if (scene == 8 || scene == 9) {
        require(scene == 8 ? p[Arp] > 0 : p[Trance] > 0, "rhythm preset");
        return;
    }
    if (menu == bank) {
        // The last entry sits in the last column of the program menu.
        const int last = int(programs.size()) - 1;
        gesture(Kind::Item, last);
        require(menu < 0 && program == last && p == programs[last].patch, "program menu choice");
        return;
    }
    if (scene == 6 || scene == 7) {
        const int id = menu;
        const int count = scene == 6 ? int(mod::SourceCount) : int(mod::TargetCount);
        require(int(hits.size()) == count, "matrix menu size");
        for (int j = 0; j < count; ++j) {
            menu = id;
            auto old = p;
            gesture(Kind::Item, j);
            old[id] = float(j);
            require(menu == -1 && p == old, "matrix item selection");
        }
        return;
    }
    if (scene == 14 || scene == 15) {
        const int id = menu;
        const int count = id == Division ? 21 : int(std::size(delay::patterns));
        require(int(hits.size()) == count, "delay menu size");
        for (int j = 0; j < count; ++j) {
            menu = id;
            gesture(Kind::Item, j);
            require(menu == -1, "delay menu closes");
            if (id == Division)
                require(delayClock().row * 3 + delayClock().column == j, "delay clock selection");
            else
                require(p[id] == j, "delay pattern selection");
        }
        return;
    }
    if (page == EffectsPage) {
        if (scene == 13) {
            gesture(Kind::Nudge, DelayShift, 1);
            require(delayClock().label() == "1/8 D", "double delay");
            gesture(Kind::Nudge, DelayShift, -1);
            require(delayClock().label() == "1/16 D", "halve delay");
            gesture(Kind::Knob, DelaySwing, 0, 0, -20);
            require(p[DelaySwing] > .36f, "swing drag");
            for (int id : {Division, DelayPattern}) {
                gesture(Kind::Choice, id);
                require(menu == id, "open delay menu");
                menu = -1;
            }
        }
        for (int id : {Bass, Treble}) {
            const float v = p[id], d = v > 6 ? -1 : 1;
            gesture(Kind::EqHandle, id, 0, 0, -d * eqTravel * .25f);
            require(std::abs(p[id] - v - d * 6) < .01f, "EQ display drag");
            change(id, v);
        }
        if (scene >= 10)
            return;
    }
    if (entry.id < 0) {
        for (int n = 0; n < 4; ++n) {
            int id = Macro + n;
            const float value = p[id];
            previous = -1;
            gesture(Kind::Knob, id, 0, 0, value < .5f ? -31.f : 31.f);
            require(std::abs(std::abs(p[id] - value) - .2f) < .0001f, "macro on every page");
            change(id, value);
        }
        previous = -1;
    }
    if (page == MatrixPage) {
        for (int n = 0; n < mod::routes; ++n) {
            int id = route(n) + 2;
            gesture(Kind::Slider, id);
            require(std::abs(p[id]) < .0001f, "matrix depth center");
            previous = -1; // Separate drags, not a double-click reset.
            gesture(Kind::Slider, id, 0, -37);
            require(p[id] < -.99f, "matrix negative depth");
        }
        gesture(Kind::Knob, Macro + 3, 0, 0, -77.5f);
        require(std::abs(p[Macro + 3] - .5f) < .0001f, "macro movement");
    }
    if (scene == 0) {
        for (int target : {FiltersPage, MatrixPage, EffectsPage, SynthPage}) {
            gesture(Kind::Tab, target);
            require(page == target && p == programs[0].patch, "navigation preserves the patch");
        }
        gesture(Kind::Prev, -1);
        require(p == programs.back().patch, "previous preset wraps to the last patch");
        gesture(Kind::Next, -1);
        require(p == programs.front().patch, "next preset wraps to the first patch");
    }
    if (page == SynthPage || page == FiltersPage) {
        const float dx = page == SynthPage ? 60.f : 134.f;
        gesture(Kind::Slider, FilterBalance, 0, dx);
        require(p[FilterBalance] > .99f, "balance B");
        previous = -1;
        gesture(Kind::Slider, FilterBalance, 0, -dx);
        require(p[FilterBalance] < -.99f, "balance A");
        gesture(Kind::Slider, FilterBalance);
        require(p[FilterBalance] == 0, "balance center");
    }
    if (page == FiltersPage) {
        for (int mode : {2, 0, 1}) {
            gesture(Kind::Value, FilterRouting, mode);
            require(p[FilterRouting] == mode, "filter routing");
        }
        const int a = layer(0) + Cutoff, b = layer(1) + Cutoff;
        gesture(Kind::FilterLink, -1);
        const Patch before = p;
        gesture(Kind::FilterHandle, b, 0, -36, -7.6f);
        for (int id : {a, b}) {
            require(std::abs(p[id] - before[id] + .1f) < .0001f, "linked plot cutoff");
            require(std::abs(p[id + 1] - before[id + 1] - .1f) < .0001f, "linked plot resonance");
        }
        gesture(Kind::FilterLink, -1);
        for (int i : {0, 1}) {
            const int id = layer(i) + FAttack;
            const float v = p[id];
            gesture(Kind::TimeHandle, id, 0, 16);
            require(std::abs(p[id] - v - .1f) < .0001f, "compact envelope handle");
            gesture(Kind::EnvelopeValue, id, 0, 0, 32);
            require(std::abs(p[id] - v) < .0001f, "compact envelope value");
        }
        return;
    }
    if (page == SynthPage) {
        gesture(Kind::Wheel, Bend, 0, 0, -30);
        require(p[Bend] == 0, "pitch returns to center");
        gesture(Kind::Wheel, Wheel, 0, 0, -20);
        require(p[Wheel] > .7f && p[Wheel] < .9f, "modulation holds its position");
        previous = -1;
        gesture(Kind::Wheel, Wheel, 0, 0, 52);
        require(p[Wheel] == 0, "modulation bottom stop");
        const int active = layer(scene == 3 ? 1 : 0), other = layer(scene == 3 ? 0 : 1);
        auto before = p;
        if (!linked)
            gesture(Kind::FilterLink, -1);
        require(linked && p == before, "linking changed the patch");
        gesture(Kind::Knob, active + Cutoff, 0, 0, 15.5f);
        for (int i : {active, other})
            require(std::abs(before[i + Cutoff] - .1f - p[i + Cutoff]) < .0001f, "linked cutoff");
        adjust(active + Type, 2);
        require(p[other + Type] == 2, "linked filter type");
        load(1);
        require(p == programs[1].patch, "link affected preset recall");
        gesture(Kind::FilterLink, -1);
        gesture(Kind::Knob, active + Cutoff, 0, 0, 15.5f);
        require(!linked && p[other + Cutoff] == programs[1].patch[other + Cutoff],
                "independent cutoff");
        p = before;
        for (int n : {0, 1}) {
            for (int first : {layer(n) + Attack, layer(n) + FAttack}) {
                for (int j = 0; j < 4; ++j) {
                    int id = first + j;
                    before = p;
                    if (j == 2)
                        gesture(Kind::LevelHandle, id, 0, 0, EnvelopePlot::rise * .1f);
                    else
                        gesture(Kind::TimeHandle, id, 0, EnvelopePlot::timeDrag * .1f);
                    before[id] += j == 2 ? -.1f : .1f;
                    require(std::abs(before[id] - p[id]) < .0001f, "handle direction or distance");
                    before[id] = p[id];
                    require(p == before, "envelope edited another control");
                }
            }
        }
        auto startEntry = [&](int id) {
            gesture(Kind::EnvelopeValue, id);
            gesture(Kind::EnvelopeValue, id);
            require(entry.id == id, "open numeric entry");
        };
        auto key = [&](unsigned code) {
            KeyboardEvent e{};
            e.press = true;
            e.key = code;
            require(onKeyboard(e), "edit key");
        };
        const int attack = active + Attack, sustain = other + FSustain;
        startEntry(attack);
        before = p;
        key('1');
        key(',');
        key('7');
        require(p == before, "uncommitted value");
        key(DGL_NAMESPACE::kKeyEnter);
        require(entry.id < 0 && std::abs(seconds(p[attack]) - .0017f) < 1.e-7f, "attack entry");
        key(DGL_NAMESPACE::kKeyUp);
        require(std::abs(seconds(p[attack]) - .0018f) < 1.e-7f, "attack nudge");
        gesture(Kind::TimeHandle, attack);
        gesture(Kind::TimeHandle, attack);
        require(p[attack] == specs[attack].def, "handle reset");
        startEntry(sustain);
        before = p;
        key('1');
        key('0');
        key('1');
        key(DGL_NAMESPACE::kKeyEnter);
        require(entry.invalid && p == before, "reject invalid percentage");
        key(DGL_NAMESPACE::kKeyBackspace);
        key(DGL_NAMESPACE::kKeyPadEnter);
        require(entry.id < 0 && std::abs(p[sustain] - .1f) < .0001f, "filter sustain entry");
        startEntry(sustain);
        before = p;
        key('0');
        key(DGL_NAMESPACE::kKeyEscape);
        require(entry.id < 0 && p == before, "cancel entry");
        for (int n = 0; n < 4; ++n) {
            const int id = osc(n) + Wave;
            for (int wave : {4, 2, 1, 0, 3}) {
                auto expected = p;
                expected[id] = wave;
                gesture(Kind::Value, id, wave);
                require(p == expected, "direct waveform selection");
            }
        }
        gesture(Kind::Nudge, osc(0) + Unison, 1);
        require(p[osc(0) + Unison] == 8, "voice increment");
    }
    gesture(Kind::Value, Arp, 3);
    require(p[Arp] == 3, "arpeggiator direction");
    gesture(Kind::Value, Length, 8);
    require(p[Length] == 8, "step number sets loop end");
    gesture(Kind::Bar, Step, 0, 28 * 15);
    for (int n = 0; n < 16; ++n)
        require(std::abs(p[Step + n] - .5f) < .0001f, "fast step painting");
    gesture(Kind::Knob, Trance, 0, 0, -25);
    require(p[Trance] > 0, "gate mix");
    const float mix = p[Trance];
    gesture(Kind::GateOnly, Trance);
    require(!p[Arp] && p[Trance] == mix, "switch to gate only and retain mix");
    gesture(Kind::Value, Arp, 0);
    require(!p[Trance], "stop gate");
    gesture(Kind::GateOnly, Trance);
    require(!p[Arp] && p[Trance] == 1, "start gate from off");
    gesture(Kind::Value, Arp, 2);
    require(p[Arp] == 2 && p[Trance] == 1, "arp plus gate");
    gesture(Kind::Value, Arp, 0);
    require(!p[Arp] && !p[Trance] && p[Length] == 8, "sequencer off");
}

void captureIdle() {
    if (++ticks < 15)
        return;
    if (captured) {
        if (cover)
            return getApp().quit();
        ++scene;
        captured = false;
        ticks = 0;
    }
    if (scene >= scenes) {
        for (int id = 0; id < Count; ++id)
            require(reachable[id], specs[id].name.c_str());
        getApp().quit();
        return;
    }
    page = scene >= 16                              ? FiltersPage
           : scene >= 10 || scene == 2              ? EffectsPage
           : scene == 1 || scene == 6 || scene == 7 ? MatrixPage
                                                    : SynthPage;
    repaint();
}
void onDisplay() override {
    int w = getWidth(), h = getHeight();
    NanoVG::beginFrame(w, h);
    onNanoDisplay();
    NanoVG::endFrame();
    if (ticks < 16 || captured || scene >= scenes)
        return;
    for (auto &hit : hits) {
        if (hit.id >= 0 && hit.kind != Kind::Tab && hit.kind != Kind::Item)
            reachable[hit.id] = true;
        auto r = hit.box;
        mx = r.cx();
        my = r.cy();
        auto found = target();
        if (r.x < 0 || r.y < 0 || r.x + r.w > W || r.y + r.h > H || hit.id != found.id ||
            hit.kind != found.kind || hit.option != found.option) {
            std::fprintf(stderr, "Invalid or obscured control %d on page %d at %.1f, %.1f\n", hit.id,
                         scene, mx, my);
            std::exit(1);
        }
    }
    std::vector<unsigned char> pixels(3 * w * h);
    glPixelStorei(GL_PACK_ALIGNMENT, 1);
    glReadPixels(0, 0, w, h, GL_RGB, GL_UNSIGNED_BYTE, pixels.data());
    std::string path = std::string(cover ? "awakth-glass-shimmer" : files[scene]) + ".ppm";
    if (auto *out = std::fopen(path.c_str(), "wb")) {
        std::fprintf(out, "P6\n%d %d\n255\n", w, h);
        for (int row = h - 1; row >= 0; --row)
            std::fwrite(pixels.data() + row * w * 3, 1, w * 3, out);
        std::fclose(out);
    } else
        std::exit(1);
    if (!cover)
        exerciseControls();
    captured = true;
}
