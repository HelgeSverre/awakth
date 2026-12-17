# Sylenth1 research report

## Overview 🟢

Sylenth1 is a polyphonic subtractive VST instrument. Its published manual documents an intentionally compact architecture: two selectable parts, each with two oscillators, a filter and an amplitude envelope. Its UI dedicates separate areas to shared filter and mix controls, modulation and master effects. [Manual, overview](https://www.lennardigital.com/files/Sylenth1Manual.pdf#page=9)

The manual available from LennarDigital is version 2.5, so it is useful evidence for the core architecture and interaction model, with lower confidence for features introduced since then. The current product page records v3.077 and reports a recent oscillator-quality update that reduced aliasing. [Manual cover](https://www.lennardigital.com/files/Sylenth1Manual.pdf#page=1) [v3.077 release note](https://lennardigital.com/home/)

## Glossary 🟢

| Term | General concept | Relevance to Awakth |
| --- | --- | --- |
| Part | Complete two-oscillator voice layer | A readable way to create layered patches |
| Voices | Unison copies created by an oscillator | The primary supersaw density control |
| Detune / Stereo | Pitch spread / left-right spread within unison | Core wide-saw controls |
| Input Select | Routing oscillator part(s) into a filter | A powerful but secondary routing option |
| Warm Drive | Higher-quality saturation in the filter stages | A quality/performance choice worth exposing deliberately |
| Mod Env / LFO / Misc | Fixed modulation sources and routable sources | A small, direct modulation system |

The oscillator supports 0–8 unison voices, eight analog-emulating waveforms, pitch, volume, phase, detune, stereo spread, pan, inversion and retrigger. Its manual explicitly identifies detune as useful for supersaw and widening effects. [Oscillator controls](https://www.lennardigital.com/files/Sylenth1Manual.pdf#page=15)

## Structure and signal path 🟢

```text
MIDI note
  ├─ Part A: oscillator A1 + oscillator A2 → filter A → amp envelope A ┐
  └─ Part B: oscillator B1 + oscillator B2 → filter B → amp envelope B ├→ mixer
                                                                        ↓
             arpeggiator control → distortion → phaser → chorus → EQ → reverb → delay → compressor → host
```

Sylenth1 permits either part’s oscillators to be fed to either filter through per-filter input selection. The shared filter-control section applies cutoff, resonance, keytracking and Warm Drive to both filters. [Audio-path diagram](https://www.lennardigital.com/files/Sylenth1Manual.pdf#page=9) [Filter routing and types](https://www.lennardigital.com/files/Sylenth1Manual.pdf#page=15) [Shared filter control](https://www.lennardigital.com/files/Sylenth1Manual.pdf#page=9)

Each filter offers bypass, low-pass, band-pass or high-pass modes at 12 or 24 dB/octave. The documented filter has four saturated stages and can self-oscillate at high resonance. [Filter details](https://www.lennardigital.com/files/Sylenth1Manual.pdf#page=9)

## Modulation and musical workflow 🟢

Two ADSR modulation envelopes and two LFOs provide two destinations per source. Four further miscellaneous panels each expose two routes from sources including velocity, aftertouch, keytrack, modwheel, amplitude/modulation envelopes and LFOs. The LFOs provide ten waveforms, rate, gain, offset, and a Free mode that disables per-note retrigger and tempo sync. [Modulation architecture](https://www.lennardigital.com/files/Sylenth1Manual.pdf#page=20)

The master arpeggiator offers Up, Down, Up/Down, Random, Ordered, Step Seq and Step Chord modes, with time, gate, wrap and octave controls. The step sequence specifies transpose, velocity and hold per step, and the step velocity/hold signal is available as a modulation source. [Arpeggiator](https://www.lennardigital.com/files/Sylenth1Manual.pdf#page=20)

Useful sound-design interactions include an explicit part selector and solo, copy/paste per oscillator and effect, double-click reset for centred controls, on-screen parameter value feedback, MIDI learn, host tempo synchronization, and presets accessible through host, UI and MIDI program change. [Part and control workflow](https://www.lennardigital.com/files/Sylenth1Manual.pdf#page=10) [Preset, polyphony and sync workflow](https://www.lennardigital.com/files/Sylenth1Manual.pdf#page=15)

## Performance and quality 🟢

The published model sets polyphony from 0–16 notes. It makes total oscillator-voice count visible and states that each additional polyphonic note repeats almost the whole voice path, apart from master effects. It specifically calls out pitch/phase modulation, Warm Drive, long envelope releases, filters and enabled effects as cost factors. [Polyphony model](https://www.lennardigital.com/files/Sylenth1Manual.pdf#page=15) [CPU guidance](https://www.lennardigital.com/files/Sylenth1Manual.pdf#page=9)

## Strengths and limitations 🟡

Strengths inferred from the documented design include a short route from unison to audible width, a highly legible two-layer model, shared macro-like filter control, direct host sync, and a complete trance-oriented effects and arpeggiator chain. The phase, retrigger and inversion controls permit more deliberate attack and composite wave shapes. [Oscillator phase and inversion](https://www.lennardigital.com/files/Sylenth1Manual.pdf#page=15)

The same UI has tradeoffs. A user can only inspect one part at a time, filter cross-routing adds conceptual load, and the fixed serial effects order limits creative routing. The manual does not document oversampling strategy, voice-stealing policy, automation smoothing, modulation-rate guarantees, or the exact oscillator/filter algorithms. Those details remain unknown 🔴.

## Implications for Awakth 🟡

1. Put one **Supersaw** strip in the first visual row with waveform, unison count, detune, stereo width, phase/retrigger and a level display. This retains the fast supersaw workflow while keeping its implementation and presentation original.
2. Use two visibly simultaneous layers, rather than hiding a second layer behind a selector. Give each layer a dedicated on/off and solo, then a clear `Layer A + Layer B → filter → amp` flow view.
3. Keep the default voice path simple. Add layer-to-filter routing only in an advanced panel, with an always-visible route diagram when enabled.
4. Provide a small first version of a destination-centric modulation matrix. Use bipolar depths, source-to-destination readability and direct per-note versus free-running LFO state.
5. Make arpeggiator rate, gate, octave, direction and step velocity immediately accessible. Treat the optional step sequencer as a performance modulation source.
6. Build in voice budgeting from the start. Show estimated active oscillator voices, cap per-layer unison sensibly, bypass inactive DSP, use click-safe envelope minimums and add a quality switch for expensive saturation or oversampling.

## Sources

- [LennarDigital Sylenth1 User Manual v2.5](https://www.lennardigital.com/files/Sylenth1Manual.pdf)
- [LennarDigital product updates](https://lennardigital.com/home/)
