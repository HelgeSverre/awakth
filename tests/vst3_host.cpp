// Minimal offline VST3 host. No DAW, GUI or audio device required.
#include "Parameters.hpp"
#include "travesty/audio_processor.h"
#include "travesty/component.h"
#include "travesty/edit_controller.h"
#include "travesty/factory.h"
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iostream>
#include <vector>
#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#else
#include <dlfcn.h>
#endif

namespace {
using namespace awakth;
void check(bool ok, const std::string &reason) {
    if (!ok) {
        std::cerr << "VST3 check failed at " << reason << '\n';
        std::exit(1);
    }
}
std::string ascii(const int16_t *str) {
    std::string result;
    while (*str)
        result += char(*str++);
    return result;
}

// The first field of these host objects is a pointer to a Travesty vtable.
struct Queue {
    v3_param_value_queue_cpp *table = &methods;
    v3_param_id id{};
    double value{};
    bool dip = false;
    static v3_param_id V3_API param(void *p) { return static_cast<Queue *>(p)->id; }
    static int32_t V3_API count(void *p) { return static_cast<Queue *>(p)->dip ? 3 : 1; }
    static v3_result V3_API get(void *p, int32_t index, int32_t *frame, double *value) {
        if (index < 0 || index >= count(p))
            return V3_INVALID_ARG;
        *frame = index * 64;
        *value = index == 1 ? 0.0 : static_cast<Queue *>(p)->value;
        return V3_OK;
    }
    inline static v3_param_value_queue_cpp methods{{}, {param, count, get, nullptr}};
};
struct Changes {
    v3_param_changes_cpp *table = &methods;
    std::array<Queue, Count> queues{};
    int used = Count;
    static int32_t V3_API count(void *p) { return static_cast<Changes *>(p)->used; }
    static v3_param_value_queue **V3_API get(void *p, int32_t i) {
        return reinterpret_cast<v3_param_value_queue **>(&static_cast<Changes *>(p)->queues.at(i));
    }
    inline static v3_param_changes_cpp methods{{}, {count, get, nullptr}};
};
struct Notes {
    v3_event_list_cpp *table = &methods;
    static uint32_t V3_API count(void *) { return 1; }
    static v3_result V3_API get(void *, int32_t index, v3_event *event) {
        if (index != 0)
            return V3_INVALID_ARG;
        *event = {};
        event->type = V3_EVENT_NOTE_ON;
        event->sample_offset = 64;
        event->note_on.pitch = 65;
        event->note_on.velocity = .8f;
        return V3_OK;
    }
    inline static v3_event_list_cpp methods{{}, {count, get, nullptr}};
};
struct State {
    v3_bstream_cpp *table = &methods;
    std::vector<char> bytes;
    int32_t pos = 0;
    static v3_result V3_API read(void *p, void *buf, int32_t n, int32_t *read) {
        auto &s = *static_cast<State *>(p);
        *read = std::min(n, int32_t(s.bytes.size()) - s.pos);
        std::memcpy(buf, s.bytes.data() + s.pos, *read);
        s.pos += *read;
        return V3_OK;
    }
    static v3_result V3_API write(void *p, void *buf, int32_t n, int32_t *written) {
        auto &s = *static_cast<State *>(p);
        auto *data = static_cast<char *>(buf);
        s.bytes.insert(s.bytes.end(), data, data + n);
        *written = n;
        return V3_OK;
    }
    inline static v3_bstream_cpp methods{{}, {read, write, nullptr, nullptr}};
};
void run(v3_component **component, const char *csv) {
    auto *c = v3_cpp_obj(component);
    v3_edit_controller **ctrl = nullptr;
    v3_audio_processor **audio = nullptr;
    v3_midi_mapping **midi = nullptr;
    check(v3_cpp_obj_query_interface(component, v3_edit_controller_iid, &ctrl) == V3_OK,
          "controller");
    check(v3_cpp_obj_query_interface(component, v3_audio_processor_iid, &audio) == V3_OK,
          "processor");
    check(v3_cpp_obj_query_interface(ctrl, v3_midi_mapping_iid, &midi) == V3_OK, "MIDI mapping");
    auto *ed = v3_cpp_obj(ctrl);
    auto *proc = v3_cpp_obj(audio);
    std::ofstream map;
    if (csv) {
        map.open(csv);
        check(map.good(), "CSV file");
        map << "VST3 ID,Parameter,State key,Unit,Steps,Min,Max,Default\n";
    }
    Changes changes;
    int total = 0;
    constexpr int base = 2081; // Program plus 130 MIDI slots on each of 16 channels.
    for (int i = 0; i < ed->get_parameter_count(ctrl); ++i) {
        v3_param_info info{};
        check(ed->get_parameter_info(ctrl, i, &info) == V3_OK, "parameter info");
        if (info.flags & V3_PARAM_IS_HIDDEN)
            continue;
        check(total < Count, "unexpected parameter");
        const int id = total++;
        const auto &s = specs[id];
        const auto pid = info.param_id;
        check(pid == v3_param_id(base + id) && ascii(info.title) == s.name, s.name + " identity");
        check((info.flags & V3_PARAM_CAN_AUTOMATE) && !(info.flags & V3_PARAM_READ_ONLY),
              s.name + " automation");
        check(info.step_count == (s.integer() ? int(s.hi - s.lo) : 0), s.name + " step count");
        check(bool(info.flags & V3_PARAM_IS_LIST) == bool(s.options), s.name + " choices");
        check(std::abs(info.default_normalised_value - s.norm(s.def)) < 1e-6, s.name + " default");
        auto pretty = [&](double value) {
            v3_str_128 text{};
            check(ed->get_parameter_string_for_value(ctrl, pid, value, text) == V3_OK,
                  s.name + " format");
            return ascii(text);
        };
        if (csv)
            map << pid << ',' << s.name << ',' << s.symbol << ',' << ascii(info.units) << ','
                << info.step_count << ',' << pretty(0) << ',' << pretty(1) << ','
                << pretty(info.default_normalised_value) << '\n';
        for (int j = 0, steps = info.step_count ? info.step_count : 8; j <= steps; ++j) {
            double t = double(j) / steps;
            const auto plain = ed->normalised_parameter_to_plain(ctrl, pid, t);
            check(std::isfinite(plain) &&
                      (s.integer() ? plain == s.value(float(t)) : !ascii(info.units).empty()) &&
                      std::abs(ed->plain_parameter_to_normalised(ctrl, pid, plain) - t) < 1e-6,
                  s.name + " range");
            v3_str_128 text{};
            check(ed->get_parameter_string_for_value(ctrl, pid, t, text) == V3_OK,
                  s.name + " format");
            if (s.options)
                check(ascii(text) == s.options[j], s.name + " label");
            double value = -1;
            check(ed->get_parameter_value_for_string(ctrl, pid, text, &value) == V3_OK &&
                      std::abs(value - t) < 1e-4,
                  s.name + " parsing " + ascii(text));
        }
        auto &q = changes.queues[id];
        q.id = pid;
        q.value = s.norm(s.value(s.norm(s.def) > .5f ? .19f : .83f));
    }
    check(total == Count, "parameter count");
    std::cout << total << " visible automatable parameters, IDs " << base << "-" << base + Count - 1
              << std::endl;
    for (int ch = 0; ch < 16; ++ch) {
        for (int cc = 0; cc < 130; ++cc) {
            v3_param_id id{};
            check(v3_cpp_obj(midi)->get_midi_controller_assignment(midi, 0, ch, cc, &id) == V3_OK &&
                      id == v3_param_id(1 + 130 * ch + cc),
                  "MIDI CC");
        }
    }
    auto typed = [&](int id, const char *input, double expected) {
        v3_str_128 text{};
        for (int i = 0; input[i]; ++i)
            text[i] = input[i];
        double result = -1;
        const auto rc = ed->get_parameter_value_for_string(ctrl, base + id, text, &result);
        check(expected < 0 ? rc != V3_OK : rc == V3_OK && std::abs(result - expected) < 1e-5,
              specs[id].name + " entry " + input);
    };
    typed(layer(0) + Attack, "0,25 s", timeFromMs(250));
    typed(layer(1) + Cutoff, "2 kHz", 2. / 3);
    typed(osc(1) + Detune, "18 ct", .5);
    typed(lfo(0) + 1, "1.6 Hz", 5. / 9);
    typed(route(15) + 2, "-50%", .25);
    typed(Macro + 3, "garbage", -1);
    typed(Arp, "unknown", -1);
    typed(Master, "18 Hz", -1);
    check(ed->set_parameter_normalised(ctrl, base + Macro + 3, .54) == V3_OK &&
              std::abs(ed->get_parameter_normalised(ctrl, base + Macro + 3) - .54) < 1e-6,
          "inactive controller edit");
    v3_process_setup setup{V3_REALTIME, V3_SAMPLE_32, 256, 48000};
    check(proc->setup_processing(audio, &setup) == V3_OK, "setup");
    check(c->activate_bus(component, V3_AUDIO, V3_OUTPUT, 0, true) == V3_OK &&
              c->activate_bus(component, V3_EVENT, V3_INPUT, 0, true) == V3_OK,
          "buses");
    check(c->set_active(component, true) == V3_OK && proc->set_processing(audio, true) == V3_OK,
          "activation");
    v3_process_data data{};
    std::array<float, 256> l{}, r{};
    float *buffers[] = {l.data(), r.data()};
    v3_audio_bus_buffers bus{};
    bus.num_channels = 2;
    bus.channel_buffers_32 = buffers;
    data.num_output_buses = 1;
    data.outputs = &bus;
    data.nframes = 256;
    // Match a delayed note to a point on a curve that returns to its start
    // within this block. Looking at just the final value misses the dip.
    Notes notes;
    data.input_events = reinterpret_cast<v3_event_list **>(&notes);
    auto render = [&](bool dip, bool bend) {
        Changes lanes;
        lanes.used = 2;
        lanes.queues[0].id = base + Master;
        lanes.queues[0].value = specs[Master].norm(specs[Master].def);
        lanes.queues[0].dip = dip;
        lanes.queues[1].id = 130; // Channel 1 pitch bend
        lanes.queues[1].value = bend ? 1. : .5;
        data.input_params = reinterpret_cast<v3_param_changes **>(&lanes);
        check(proc->process(audio, &data) == V3_OK, "timed render");
        check(proc->set_processing(audio, false) == V3_OK &&
                  proc->set_processing(audio, true) == V3_OK,
              "restart");
        return l;
    };
    const auto ref = render(false, false), dip = render(true, false), bent = render(false, true);
    check(std::all_of(dip.begin(), dip.begin() + 64, [](float sample) { return sample == 0; }),
          "note offset");
    check(std::any_of(ref.begin() + 64, ref.begin() + 80,
                      [](float sample) { return std::abs(sample) > 1e-6f; }),
          "note onset");
    check(ref != dip, "mid-buffer automation point");
    check(ref != bent, "pitch bend at full scale");
    data.input_params = reinterpret_cast<v3_param_changes **>(&changes);
    data.input_events = nullptr;
    auto verify = [&](const char *phase) {
        for (int id = 0; id < Count; ++id) {
            const auto &q = changes.queues[id];
            const double value = ed->get_parameter_normalised(ctrl, q.id);
            check(std::abs(value - q.value) < 1e-5, specs[id].name + " " + phase + " expected " +
                                                        std::to_string(q.value) + " got " +
                                                        std::to_string(value));
        }
    };
    check(proc->process(audio, &data) == V3_OK, "process");
    verify("automation");
    State s;
    auto **stream = reinterpret_cast<v3_bstream **>(&s);
    check(c->get_state(component, stream) == V3_OK && !s.bytes.empty(), "save");
    const auto saved = changes.queues;
    for (auto &q : changes.queues)
        q.value = q.value < .5 ? 1. : 0.;
    data.nframes = 0;
    data.num_output_buses = 0;
    data.outputs = nullptr;
    check(proc->process(audio, &data) == V3_OK, "flush");
    verify("zero-sample flush");
    check(proc->set_processing(audio, false) == V3_OK && c->set_active(component, false) == V3_OK,
          "deactivation");
    check(c->set_state(component, stream) == V3_OK, "load");
    changes.queues = saved;
    verify("session recall");
    v3_cpp_obj_unref(midi);
    v3_cpp_obj_unref(audio);
    v3_cpp_obj_unref(ctrl);
}
} // namespace
int main(int argc, char **argv) {
    check(argc >= 2, "missing plugin path");
#ifdef _WIN32
    auto handle = LoadLibraryA(argv[1]);
    auto symbol = [&](const char *name) { return GetProcAddress(handle, name); };
    check(handle && reinterpret_cast<bool (*)()>(symbol("InitDll"))(), "InitDll");
    const char *finish = "ExitDll";
#else
    auto handle = dlopen(argv[1], RTLD_NOW | RTLD_LOCAL);
    if (!handle) {
        std::cerr << dlerror() << '\n';
        return 1;
    }
    auto symbol = [&](const char *name) { return dlsym(handle, name); };
#ifdef __APPLE__
    const char *start = "bundleEntry", *finish = "bundleExit";
#else
    const char *start = "ModuleEntry", *finish = "ModuleExit";
#endif
    check(symbol(start) && reinterpret_cast<bool (*)(void *)>(symbol(start))(handle), start);
#endif
    auto factory = reinterpret_cast<v3_plugin_factory **(*)()>(symbol("GetPluginFactory"))();
    auto *api = v3_cpp_obj(factory);
    v3_class_info info{};
    check(api->get_class_info(factory, 0, &info) == V3_OK, "class info");
    v3_component **component = nullptr;
    check(api->create_instance(factory, info.class_id, v3_component_iid,
                               reinterpret_cast<void **>(&component)) == V3_OK,
          "create");
    check(v3_cpp_obj_initialize(component, nullptr) == V3_OK, "initialize");
    run(component, argc > 2 ? argv[2] : nullptr);
    v3_cpp_obj_terminate(component);
    v3_cpp_obj_unref(component);
    v3_cpp_obj_unref(factory);
    check(reinterpret_cast<bool (*)()>(symbol(finish))(), finish);
#ifdef _WIN32
    FreeLibrary(handle);
#else
    dlclose(handle);
#endif
    std::cout << "MIDI mapping, automation, stopped transport and session recall passed\n";
}
