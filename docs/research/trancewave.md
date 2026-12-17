# VST host trance reference

## Scope

🟢 The checkout does not contain a source directory or crate named `trancewave`. The closest, and evidently intended, reference is the `vst3-host` trance workbench: the offline [`trance_timeline_demo`](../../../vst-host/vst3-host/examples/trance_timeline_demo.rs), live [`trance_timeline_gui`](../../../vst-host/vst3-host/examples/trance_timeline_gui.rs), six embedded MIDI riffs, and the deterministic TestSynth. This report uses those local sources only.

## Musical target

🟢 The workbench treats the central sound as a playable supersaw that can move between four patch families: a short, filter-enveloped pluck, a sustained open-filter lead, a harder resonant lead, and a slow-blooming pad. The GUI’s factory values make the intended contrast concrete: the pluck uses low amp sustain, high filter-envelope amount, moderate detune and dotted-eighth delay; the lead uses full sustain, a more open filter, lower filter-envelope amount, moderate-wide detune, ping-pong delay, and plate reverb. See [`PATCHES`](../../../vst-host/vst3-host/examples/trance_timeline_gui.rs) and the demo’s pluck-to-lead automation in [`trance_timeline_demo.rs`](../../../vst-host/vst3-host/examples/trance_timeline_demo.rs).

🟢 The musical material is tempo-led trance at roughly 138 BPM, with melodic riffs, a distinct sustained anthem treatment, and non-drum MIDI channels retained. The offline demo skips MIDI channel 10, identifies named embedded riffs, then drives their notes on a beat grid. [`load_midi`](../../../vst-host/vst3-host/examples/trance_timeline_demo.rs) and [`RIFFS`](../../../vst-host/vst3-host/examples/trance_timeline_gui.rs) are the evidence.

🟢 The reference arrangement signal path is:

```text
MIDI riff → supersaw voice → low-pass / filter envelope → synth output
     → 3-band EQ → tempo-synced ping-pong delay → plate reverb
     → optional sidechain duck → optional four-on-the-floor kick → WAV / output
```

For anthem material, lead and pad are rendered as separate buses so time effects remain on the lead before the dry pad is summed. The source specifies a 120 Hz low-shelf cut, 2.5 kHz presence lift, 8 kHz high-shelf lift, a dotted eighth as the default delay division, and plate reverb. These are useful audition targets rather than Awakth feature requirements. See the processing section in [`trance_timeline_demo.rs`](../../../vst-host/vst3-host/examples/trance_timeline_demo.rs).

## Interface and performance lessons

🟢 The reference front panel groups a compact set of sound-shaping controls: oscillator detune and blend, cutoff/resonance/filter depth, dedicated filter and amp ADSRs, plus delay and reverb. It has patch selection, riff selection and a piano-roll display. The host-owned kick and sidechain controls do not belong in an instrument plug-in’s initial editor. Evidence: [`ControlDef` and `SECTIONS`](../../../vst-host/vst3-host/examples/trance_timeline_gui.rs).

🟢 Awakth should therefore place the supersaw controls first, beside the filter and two envelopes, with a clear pluck-to-lead route. Keep effect sends and performance controls visible but secondary. Offer curated starting patches in these four families, while keeping the UI and naming original.

🟡 The classic-riff file names help audition genre fit, but they should remain development fixtures only. Ship original MIDI and patches with Awakth.

## Offline integration and test plan

🟢 `vst3-host` can load a VST3, configure the sample rate and maximum block size, render without an audio device, and write WAV. Its `Timeline` converts a constant BPM beat grid to frames, schedules MIDI and parameter changes at sample offsets, updates transport position and invokes the plug-in once per actual buffer length. [`transport.rs`](../../../vst-host/vst3-host/src/transport.rs), [`README render guide`](../../../vst-host/README.md), and [`audio processing`](../../../vst-host/docs/explanation/audio-processing.md) document this behavior.

Recommended acceptance harness for Awakth:

1. Build and bundle Awakth VST3, then use the existing demo’s explicit plug-in argument instead of a system install.
2. Render each original four- or eight-bar MIDI fixture at 44.1, 48 and 96 kHz with at least two block sizes. Include pluck, lead, pad, high-polyphony chord, rapid retrigger, and long release-tail fixtures.
3. Assert finite samples, no silent note-on render, a bounded peak before limiting, expected tail decay, and deterministic output for the same seed. Compare RMS/peak and a tolerant waveform or spectral snapshot, not a bit-identical render once any intentional random drift is added.
4. Add sample-offset tests for note-on/note-off and cutoff/shape automation. The host already has an end-to-end example asserting held energy, release decay, final automation value and exact timeline clock in [`timeline_tests.rs`](../../../vst-host/vst3-host/tests/timeline_tests.rs).
5. Run the same renders in the host’s offline path during continuous integration. It does not open an audio device. The existing commands and hardware-test boundary are documented in [`justfile`](../../../vst-host/justfile) and [`testing.md`](../../../vst-host/docs/reference/testing.md).

## Fit with the bundled test synth

🟢 The host’s TestSynth already models the minimum trance-oriented test surface: stereo seven-saw supersaw, detune and center/side mix, polyBLEP band limiting, a low-pass filter, amp and filter ADSRs, velocity response, parameter state, programs, and sample-accurate events. Its source is a valuable behavior checklist, though Awakth must provide its own DSP implementation, parameter structure, presets and UI. See [`test-plugin/src/lib.rs`](../../../vst-host/test-plugin/src/lib.rs).

## Limits and recommendation

🟢 `Timeline` currently assumes a constant tempo. Use it for deterministic fixtures. Validate tempo maps and host-sync behavior inside a DAW separately when Awakth reaches audio implementation. The live GUI also states that its event collection allocates, so it is an audition tool rather than a real-time design to copy.

**Recommendation.** Build Awakth’s first functional audio slice around a wide supersaw, filter, dual envelopes, velocity, polyphony and fixed routing. Use the existing offline timeline rig as its first musical acceptance environment. Defer host-owned drums, ducking and arrangement effects until the core voice is stable, while retaining enough delay and reverb to audition the intended lead and pluck sound immediately.
