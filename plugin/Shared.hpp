#pragma once
#include "DistrhoPlugin.hpp"
#include <atomic>

namespace awakth {
struct Instrument : DISTRHO_NAMESPACE::Plugin {
    using Plugin::Plugin;
    std::atomic<float> left{0}, right{0}, bpm{0};
    std::atomic<float> sweep{0}, spin{0}, detector{0};
    std::atomic<bool> hostTiming{false};
    std::atomic<int> playing{0}, step{-1};
    std::atomic<uint64_t> keys{0};
    std::atomic<int> displayStart{48};
    // The on-screen keyboard is monophonic. Overwrite a pending drag with the
    // latest key so a late frame or closed editor can never leave a key down.
    std::atomic<int> audition{-1};
};
} // namespace awakth
