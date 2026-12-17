# NEXUS2 research report

## Overview 🟢

NEXUS2 is a hybrid virtual-analogue instrument and sample player. Its original design goal was a large production-ready library with fast, relative adjustment of presets, rather than a blank-canvas synthesizer. The official manual describes generated alias-free waveforms alongside multisamples, filters, modulators and effects. It lists eight classic waveforms, 13 GB of multisamples and more than 2,250 factory sounds. [reFX NEXUS2 manual](https://refx.com/nexus/manual/2)

NEXUS2 is a useful reference for workflow and arrangement-ready sound, not an oscillator-design template for Awakth. Awakth should use its own procedural oscillators and own assets.

## Terms and structure 🟢

- **Oscillator**. Generated waveform or multisample. NEXUS2 supports up to 64 oscillators per sound. [Manual, signal path](https://refx.com/nexus/manual/2)
- **Layer**. A parallel processing path containing one or more oscillators, a filter, envelope and layer modules. One oscillator may feed several layers, and a sound may use up to 16 layers. [Manual, signal path and layers](https://refx.com/nexus/manual/2)
- **Modifier**. A front-panel control that applies a relative adjustment across all layer filters or amplifiers, preserving the programming underneath. [Manual, front panel](https://refx.com/nexus/manual/2)
- **Trance Gate**. A sequenced audio-volume gate. It does not generate MIDI notes, unlike the arpeggiator. [Manual, Trance Gate](https://refx.com/nexus/manual/2)

Its documented signal path is `oscillators -> parallel layers -> insert FX 1 -> insert FX 2 -> EQ -> convolution reverb -> master FX 1 -> master FX 2 -> front-panel master filter -> delay -> reverb -> limiter -> output`. [Manual, signal path and mixer](https://refx.com/nexus/manual/2)

## Key workflows 🟢

**Find, play, shape.** The default Library view uses categories and a preset list. Presets load by double-click, keyboard navigation or previous/next controls. Search supports name, prefix and rating, while Favorites stores links to presets instead of duplicate copies. [Manual, library](https://refx.com/nexus/manual/2)

**Quick edit.** The front panel exposes global filter and amp modifiers, master filter, delay, reverb and output. The manual explicitly frames these as quick controls that make relative changes to a sound. Delay and reverb may be locked or globally disabled while browsing. [Manual, front panel](https://refx.com/nexus/manual/2)

**Go deep only when needed.** Eight display views separate library, modulation, arpeggiator, trance gate, analyzers, mixer and system settings. The mixer can enable or disable individual layers, modules and oscillators, then alter oscillator level, pan, semitone transpose and cents detune. [Manual, display and layers](https://refx.com/nexus/manual/2)

**Write rhythmic motion.** The host-synced arpeggiator offers 32 steps, note transpose, velocity and adjustable loop start. The Trance Gate supports 2–32 steps, stereo lanes, gate contour, width, delayed entry and fade-in. They are different controls with clear musical outcomes. [Manual, arpeggiator](https://refx.com/nexus/manual/2) and [Trance Gate](https://refx.com/nexus/manual/2)

## Performance and implementation evidence 🟢

NEXUS2 exposes modulation wheel and aftertouch as vibrato sources, velocity-to-volume adjustment, pitch bend with smoothing, polyphonic and monophonic glide, two assignable LFOs, and a modulation matrix with MIDI, host automation and LFO sources. [Manual, modulation](https://refx.com/nexus/manual/2)

The System panel makes its polyphony budget visible. Its 32-voice default can be raised to 128, with an explicit CPU warning. It also exposes an interpolation-quality setting and final limiter look-ahead, whose accuracy/latency trade-off is documented. [Manual, system and limiter](https://refx.com/nexus/manual/2)

## Strengths and limitations 🟡

The front/deep-panel split is excellent for a player who wants immediate musical changes while retaining a readable route to detail. Separate pattern libraries and clear audio-versus-MIDI rhythm tools make performance experimentation quick.

The abstraction is deliberate. Its front panel does not teach a user how a sound is synthesized and its layered engine can become substantial. That fits a sampled workstation. It would obscure the central supersaw voice in Awakth if copied literally.

## Recommendations for Awakth

1. **Adopt the quick-edit principle.** Keep four macro controls, filter contour, amp contour, stereo width, delay and reverb immediately visible. Make every quick control a true parameter with clear units and host automation, rather than an opaque preset offset. 🟡
2. **Use a visibly ordered signal flow.** Present two oscillator groups feeding a selectable serial or parallel filter topology, then a clearly labelled effects strip and output safety stage. This retains NEXUS2's traceability while fitting a true synth. 🟡
3. **Ship both rhythm tools.** Add an editable note arpeggiator and an independent audio gate. Start with 16 steps and provide an expandable 32-step editor with per-step probability/velocity as a later scope item. The source establishes the distinction and usability of separate tools. 🟢
4. **Keep voice cost legible.** Display current/max voice count and a `draft / high` quality mode. Place any look-ahead limiting off the instrument's live monitoring route or default it to zero look-ahead, because low-latency playability is a core Awakth goal. The final placement is a proposal. 🟡
5. **Build an original preset browser.** Include category, text search, favourites and previous/next. Use original terminology and visual hierarchy. The workflow is validated, while copying NEXUS2's appearance would not be appropriate. 🟢

## Sources

- [Official reFX NEXUS2 reference manual](https://refx.com/nexus/manual/2), primary source, accessed 2026-12-16.
- [MusicRadar NEXUS2 review](https://www.musicradar.com/reviews/tech/refx-nexus2-173279), secondary confirmation of pattern workflow, accessed 2026-12-16.
