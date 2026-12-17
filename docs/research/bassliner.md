# Bassliner local report

## Overview 🟢

[Bassliner](../../../bassliner/README.md) is a monophonic trance-bass instrument built with DPF. Its value for Awakth is its explicit, testable voice architecture and its insistence that musical units are shown in the editor and preserved in host state. It is not a source for Awakth's visual design.

## Terminology and structure 🟢

The source documents the complete routing in both the [README](../../../bassliner/README.md) and the [DSP class](../../../bassliner/plugin/BasslinerDSP.hpp):

```text
note/sequence → two oscillators → filter → amp → drive/tone → width → tempo delay → output
                              ↘ sub through amp, then joins after tone
```

Each patch parameter has a stable numeric host ID, display unit, range, default and automation flag in [Parameters.hpp](../../../bassliner/plugin/Parameters.hpp). The source makes intentionally discontinuous choices unautomatable, such as wavetable selection, while allowing continuous position. This is a strong pattern for Awakth's oscillator modes and quality switches.

The oscillator uses PolyBLEP for discontinuous saw and square shapes, with an alias-regression test at an intentional foldback frequency in [oscillator_test.cpp](../../../bassliner/tests/oscillator_test.cpp). Its tables have mipmapped harmonic content, as described in the [wavetable section](../../../bassliner/README.md).

## Relevant workflows 🟢

- `setSampleRate()` allocates delay/width storage before processing, then `reset()`, `beginBlock()`, and sample processing are allocation-free [BasslinerDSP.hpp](../../../bassliner/plugin/BasslinerDSP.hpp).
- Musical changes are in semitones, cents, Hz, milliseconds, decibels and tempo fractions rather than normalized values [Parameters.hpp](../../../bassliner/plugin/Parameters.hpp).
- The processor updates slow modulation every eight samples and smooths relevant level controls, trading negligible control-rate error for predictable CPU use [BasslinerDSP.hpp](../../../bassliner/plugin/BasslinerDSP.hpp).
- The test harness renders 64-sample blocks under transport and asserts pitch, stereo, silence, finite output, and level behavior [dsp_test.cpp](../../../bassliner/tests/dsp_test.cpp).

## Strengths and limitations 🟢

The high-pass protected width stage keeps sub energy centered, and its L/R side construction retains the mono sum [width.h](../../../bassliner/dsp/width.h). The tempo-synced ping-pong delay filters recirculated material and smooths read-time changes [delay.h](../../../bassliner/dsp/delay.h). Both are useful foundations for Awakth's supersaw effects.

The voice is intentionally single-note, and no per-voice allocation scheme exists. Awakth needs independent voice state, deterministic stealing, and a carefully bounded unison budget. Its nine-on-nine inherited framework will determine the actual integration point. 🟡

## Recommendations for Awakth 🟢

1. Start with a named signal path in source and editor. Use `Oscillator layer → per-voice filter → amp → voice mix → global FX → output`, with a protected mono low band before stereo width and delay/reverb sends.
2. Copy the parameter-contract discipline. Stable IDs and true units should precede the editor, with mode changes unautomatable where they would click or restructure voices.
3. Use band-limited or mipmapped oscillators from the first DSP milestone. A supersaw multiplies aliasing with every unison lane.
4. Build DSP tests alongside components. Minimum checks are voice silence after release, finite/bounded output at all parameter endpoints, exact tuning, stereo/mono behavior, and a high-note alias threshold.

## Sources

- [Bassliner README](../../../bassliner/README.md)
- [Voice processor](../../../bassliner/plugin/BasslinerDSP.hpp)
- [Parameters](../../../bassliner/plugin/Parameters.hpp)
- [Oscillator regression tests](../../../bassliner/tests/oscillator_test.cpp)
- [DSP integration tests](../../../bassliner/tests/dsp_test.cpp)
