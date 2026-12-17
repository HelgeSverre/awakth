#include "Programs.hpp"
#include "Shared.hpp"
#ifndef AWAKTH_CAPTURE
#include "Engine.hpp"
#endif
START_NAMESPACE_DISTRHO
using namespace awakth;

class Processor final : public Instrument {
    std::array<std::atomic<float>, Count> values{};
#ifndef AWAKTH_CAPTURE
    Engine synth;
    int preview = -1;
#endif
  public:
    Processor() : Instrument(Count, programs.size(), 0) {
        loadProgram(0);
        sampleRateChanged(getSampleRate());
    }
    const char *getLabel() const override { return "awakth"; }
    const char *getMaker() const override { return DISTRHO_PLUGIN_BRAND; }
    const char *getLicense() const override { return "All rights reserved"; }
    const char *getDescription() const override {
        return "Dual-layer polyphonic supersaw synthesizer";
    }
    uint32_t getVersion() const override { return d_version(0, 1, 0); }
    void initAudioPort(bool input, uint32_t index, AudioPort &port) override {
        port.groupId = kPortGroupStereo;
        Plugin::initAudioPort(input, index, port);
    }
    void initParameter(uint32_t id, Parameter &param) override {
        const auto &s = specs[id];
        param.name = s.name.c_str();
        param.symbol = s.symbol.c_str();
        param.hints = kParameterIsAutomatable;
        param.ranges.min = s.lo;
        param.ranges.max = s.hi;
        param.ranges.def = s.def;
        if (s.integer())
            param.hints |= kParameterIsInteger;
        if (s.options) {
            int n = int(s.hi - s.lo) + 1;
            if (n == 2)
                param.hints |= kParameterIsBoolean;
            param.enumValues.count = n;
            param.enumValues.restrictedMode = true;
            param.enumValues.values = new ParameterEnumerationValue[n];
            for (int j = 0; j < n; ++j) {
                param.enumValues.values[j].value = s.lo + j;
                param.enumValues.values[j].label = s.options[j];
            }
        }
        if (s.unit == Unit::Db)
            param.unit = "dB";
        if (s.unit == Unit::Cents)
            param.unit = "ct";
        if (s.unit == Unit::BPM)
            param.unit = "BPM";
    }
    void initProgramName(uint32_t id, String &name) override {
        if (id < programs.size())
            name = programs[id].name;
    }
    void loadProgram(uint32_t id) override {
        if (id < programs.size())
            for (int i = 0; i < Count; ++i)
                values[i].store(programs[id].patch[i], std::memory_order_relaxed);
    }
    float getParameterValue(uint32_t id) const override {
        return id < Count ? values[id].load(std::memory_order_relaxed) : 0;
    }
    void setParameterValue(uint32_t id, float value) override {
        if (id < Count)
            values[id].store(specs[id].clamp(value), std::memory_order_relaxed);
    }
    Patch snapshot() const {
        Patch result;
        for (int i = 0; i < Count; ++i)
            result[i] = getParameterValue(i);
        return result;
    }
    void sampleRateChanged(double rate) override {
#ifndef AWAKTH_CAPTURE
        synth.prepare(rate);
        activate();
#endif
    }
    void activate() override {
#ifndef AWAKTH_CAPTURE
        synth.reset(snapshot());
        preview = -1;
#endif
    }
    void run(const float **, float **out, uint32_t frames, const MidiEvent *events,
             uint32_t count) override {
        if (!out || !out[0] || !out[1])
            return;
#ifdef AWAKTH_CAPTURE
        for (int c = 0; c < 2; ++c)
            std::fill_n(out[c], frames, 0.f);
#else
        const auto &time = getTimePosition();
        const auto patch = snapshot();
        const float tempo = time.bbt.valid ? float(time.bbt.beatsPerMinute) : patch[Tempo];
        bpm.store(tempo, std::memory_order_relaxed);
        hostTiming.store(time.bbt.valid && std::isfinite(tempo) && tempo > 0,
                         std::memory_order_relaxed);
        synth.update(patch, tempo);
        int key = audition.load();
        if (key != preview) {
            if (preview >= 0)
                synth.midi(0x8f, preview, 0);
            if (key >= 0)
                synth.midi(0x9f, key, 106);
            preview = key;
        }
        uint32_t e = 0;
        float l = 0, r = 0;
        for (uint32_t frame = 0; frame < frames; ++frame) {
            while (e < count && events[e].frame <= frame) {
                const auto &msg = events[e++];
                if (msg.size >= 2 && msg.size <= 4)
                    synth.midi(msg.data[0], msg.data[1], msg.size >= 3 ? msg.data[2] : 0);
            }
            auto s = synth.sample();
            out[0][frame] = s.l;
            out[1][frame] = s.r;
            l = std::max(l, std::abs(s.l));
            r = std::max(r, std::abs(s.r));
        }
        const auto motion = synth.effectMotion();
        sweep.store(motion.sweep, std::memory_order_relaxed);
        spin.store(motion.spin, std::memory_order_relaxed);
        detector.store(motion.detector, std::memory_order_relaxed);
        const auto live = synth.filterState();
        modActive.store(live.active, std::memory_order_relaxed);
        if (live.active) {
            for (int n = 0; n < 2; ++n) {
                modCutoff[n].store(live.cutoff[n], std::memory_order_relaxed);
                modRes[n].store(live.resonance[n], std::memory_order_relaxed);
            }
            modBalance.store(live.balance, std::memory_order_relaxed);
        }
        left.store(l);
        right.store(r);
        playing.store(synth.voiceCount());
        keys.store(synth.keyboard(displayStart.load()));
        step.store(synth.currentStep());
#endif
    }
};
Plugin *createPlugin() {
    return new Processor;
}
END_NAMESPACE_DISTRHO
