#pragma once
#include "Parameters.hpp"
#include "src/travesty/audio_processor.h"

namespace awakth::vst {
// Merge VST3's per-parameter queues in place. Only keep the next point of
// each lane. The host owns the queue storage for the duration of process().
class Automation {
    struct Lane {
        v3_param_value_queue **queue;
        int id, count, pos, frame;
        double value;
        bool next() {
            return pos < count && v3_cpp_obj(queue)->get_point(queue, pos++, &frame, &value) == V3_OK;
        }
    };
    Lane lanes[Count];
    int size = 0;

  public:
    void add(v3_param_value_queue **q, int id, bool flush = false) {
        if (size >= Count || id < 0 || id >= Count)
            return;
        const int count = v3_cpp_obj(q)->get_point_count(q);
        if (count <= 0)
            return;
        auto &lane = lanes[size];
        lane = {q, id, count, flush ? count - 1 : 0, 0, 0};
        if (lane.next())
            ++size;
    }
    template <class Set> int apply(int frame, int end, Set set) {
        int next = end;
        for (int i = 0; i < size;) {
            auto &lane = lanes[i];
            if (lane.frame > frame) {
                next = std::min(next, lane.frame);
                ++i;
                continue;
            }
            if (std::isfinite(lane.value))
                set(lane.id, std::clamp(lane.value, 0., 1.));
            if (!lane.next())
                lane = lanes[--size];
        }
        return next;
    }
};
} // namespace awakth::vst
