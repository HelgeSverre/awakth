# Local effects report

## Ducker 🟢

### Overview and structure

[Ducker](../../../ducker/README.md) is a DPF dynamics effect with a documented signal law, timing model and hosted formats. It models its signal path in a processor comment before implementation [DuckerDSP.hpp](../../../ducker/plugin/DuckerDSP.hpp). Relevant ideas for Awakth are tempo synchronization, keeping changes click-free, and surfacing the signal state needed by the editor.

The processor explicitly separates preparation from real-time work. Sample-rate setup allocates linear-phase buffers, while the audio path allocates and locks nothing [DuckerDSP.hpp](../../../ducker/plugin/DuckerDSP.hpp). It smooths control changes and reports latency when a linear-phase split is active. This is a useful contract for Awakth's quality modes and effects rack.

### Workflows and lessons

- The minimum-phase split uses a complementary mid/side filter. It keeps a coherent sum while allowing mono low frequencies [width_filter.h](../../../ducker/dsp/width_filter.h). Adopt that concept for Awakth's global width control, post-filter and pre-delay/reverb.
- The optional linear-phase split demonstrates that any latency-producing mode needs a predictable reset path and host latency reporting [linear_phase.h](../../../ducker/dsp/linear_phase.h). Awakth should launch without latency, and expose any future linear-phase/high-quality modes as deliberate global settings.
- Custom curves are converted into a fixed lookup table off the audio thread. The audio thread reads atomics, and smoothing hides the brief intermediate states [DuckerDSP.hpp](../../../ducker/plugin/DuckerDSP.hpp). This fits Awakth's future editable modulation curves or wavetable imports.
- Tests measure timing, gain, spectrum behavior, bounded output, triggers and latency instead of only testing helpers [dsp_test.cpp](../../../ducker/tests/dsp_test.cpp).

### Recommendation 🟢

Use Ducker's real-time boundary and test style. Keep Awakth's initial stereo logic lightweight and zero-latency. If a future spectral or high-quality option adds latency, make it host-visible and test mode transitions.

## Delayay 🟢

### Overview

[Delayay](../../../delayay/README.md) currently contains a minimal pure-C CLAP effect skeleton. Its processing callback only copies stereo input to output and supports both 32-bit and 64-bit host buffers [mini_delay.c](../../../delayay/src/mini_delay.c). It contains no implemented delay DSP, parameter protocol, event handling or tests. 🟢

### Recommendation 🟢

Treat it as a small CLAP ABI reference only. Awakth should take its actual tempo delay behavior from Bassliner, its plugin framework from NineOhNine, and should provide instrument-note/event handling from that framework.

## Reverberb 🟢

### Overview and structure

[Reverberb](../../../reverberb/README.md) is a Rust NIh-plug plate reverb. It implements a Dattorro/Griesinger two-branch tank with input diffusion, fractional delays, a wet low cut and wet-only mid/side width [dsp.rs](../../../reverberb/reverberb/src/dsp.rs). It allocates all maximum delay capacity at construction and uses fractional read taps for continuous parameters.

### Workflows and lessons

- Reverb parameters are clamped at DSP boundaries, even when parameter UI already constrains them [dsp.rs](../../../reverberb/reverberb/src/dsp.rs). Awakth should do the same for every host-controlled value.
- Morph targets are calculated in bounded blocks and independently smoothed sample by sample. The code avoids restarting a smoother unless its target changed, which prevents an asymptotic ramp from persistent retargeting [lib.rs](../../../reverberb/reverberb/src/lib.rs).
- The DSP tests cover fractional-delay indexing, decay, extreme parameter combinations, freeze stability, buffer capacity across 44.1–192 kHz and reset tail clearing [dsp.rs](../../../reverberb/reverberb/src/dsp.rs). This is an excellent model for Awakth's unison and FX tests.
- Its modulated tap interpolation produces a musical pitch movement. That is explicitly documented as behavior [README](../../../reverberb/README.md). Awakth should document equivalent intentional character in time-varying delay/chorus controls.

### Recommendation 🟢

Use a send-style global plate/reverb after the voice mix. Preallocate all effect memory on activation, smooth time/size changes per sample, low-cut the wet signal to preserve kick and bass, and create robustness tests before shipping the effect.

## Cross-project conclusion 🟢

These projects converge on four rules. Document routing in the source, represent meaningful quantities in parameters, allocate before the audio callback, and test audible invariants under hostile settings. Awakth should carry these engineering practices forward while using a wholly new UI and its own synthesis algorithms.

## Sources

- [Ducker README](../../../ducker/README.md)
- [Ducker processor](../../../ducker/plugin/DuckerDSP.hpp)
- [Ducker frequency split](../../../ducker/dsp/width_filter.h)
- [Ducker linear phase implementation](../../../ducker/dsp/linear_phase.h)
- [Ducker DSP tests](../../../ducker/tests/dsp_test.cpp)
- [Delayay processor](../../../delayay/src/mini_delay.c)
- [Reverberb README](../../../reverberb/README.md)
- [Reverberb DSP](../../../reverberb/reverberb/src/dsp.rs)
- [Reverberb plugin integration](../../../reverberb/reverberb/src/lib.rs)
