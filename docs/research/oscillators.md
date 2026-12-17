# Local oscillator and workflow research

## Supersaw web DAW

### Overview and terms 🟢

The browser DAW contains two relevant experiments. `Supersaw` is a note-per-voice
stack of saw oscillators. Its user-facing controls are Voices, Detune, Cutoff,
Drive, Reverb, Reverb time, and amplitude ADSR
([engine](../../../supersaw/src/instruments/supersaw.ts#L15),
[panel](../../../supersaw/src/lib/daw/MixerPanel.svelte#L99)). The standalone
wavetable panel names `spread` separately from `detune`, a useful distinction:
spread can describe placement or timbral variation while detune remains pitch in
cents ([panel implementation](../../../supersaw/src/lib/daw/instruments/Wavetable.svelte#L190)).

### Structure and signal path 🟢

`Supersaw` creates `N` saws at a common fundamental with a centred, linearly
spaced detune series. It applies one gain envelope per played MIDI note and
normalizes the envelope peak by `1 / sqrt(N)`
([oscillator creation](../../../supersaw/src/instruments/supersaw.ts#L71),
[envelope](../../../supersaw/src/instruments/supersaw.ts#L147)). Its intended
path is:

```text
N detuned saws → note amp envelope → parallel branches → output
                                   ├→ compressor → drive → low-pass
                                   └→ low-pass → 800 Hz high-pass → reverb → wet gain
```

([routing](../../../supersaw/src/instruments/supersaw.ts#L48),
[parallel-chain behavior](../../../supersaw/src/core/effects/parallelChain.ts#L12)).

The wavetable experiment also normalizes by `sqrt(N)`, exposes cutoff and
resonance, and creates a different periodic wave for each oscillator. It gives
each oscillator a detune based on its centered index
([audio path and gain](../../../supersaw/src/lib/daw/instruments/Wavetable.svelte#L251),
[per-oscillator update](../../../supersaw/src/lib/daw/instruments/Wavetable.svelte#L286)).

### Workflow and useful lessons 🟢

The compact six-control surface plus ADSR makes a broad sound quickly. Controls
are bound to a single reactive settings store which updates live instrument
instances, providing a useful model for Awakth parameter plumbing
([settings subscription](../../../supersaw/src/core/instrument.js#L18)). Each
voice starts oscillators with a tiny deterministic plus random delay, aiming to
avoid a fully phase-aligned attack
([note start](../../../supersaw/src/instruments/supersaw.ts#L89)).

### Tradeoffs and limitations 🟢

- `N=1` in the wavetable panel divides by `N - 1` when calculating spread. That
  needs an explicit single-voice path before copying the technique
  ([spread calculation](../../../supersaw/src/lib/daw/instruments/Wavetable.svelte#L238)).
- The supersaw reuses the same `cutoffFilter` object in both parallel branches.
  Web Audio nodes may fan out, so the displayed layout is valid, though this
  couples wet and dry cutoff. Awakth should expose routing intentionally and
  give each branch independent processing state when that independence is
  promised.
- The hand-built convolver impulse uses fresh random noise whenever the reverb
  time changes. It is suitable for exploration, though it makes repeatable
  preset renders difficult ([reverb](../../../supersaw/src/core/effects/reverb.ts#L10)).
- Web Audio oscillator output and a browser scheduler are useful for prototypes.
  They do not provide the VST's required per-sample deterministic DSP or an
  explicit anti-aliasing strategy. This is an inference from the browser-node
  implementation. 🟡

### Awakth recommendations 🟡

1. Put `Voices`, `Width` in cents, `Stereo`, `Phase`, and `Drift` in the first
   oscillator panel. Keep a zero-width center voice and present the unison gain
   compensation as automatic.
2. Make voice count reallocation click-free and test `1`, odd, and even counts.
   Use deterministic per-voice phase seeds stored with the note/voice when
   repeatable offline bounces matter.
3. Keep the easy tracer path `oscillator mix → filter → amp → effects`, then
   show a separate send amount for space effects. The local parallel path is a
   good sonic sketch but is too implicit for a production editor.
4. Preserve the separation of pitch detune from spread. For Awakth,
   `Stereo` should pan or decorrelate, while `Width` should control frequency
   offsets. Avoid deriving either from a visual opacity model.

## Supersaw's Virus-style prototype

### Overview and structure 🟢

The same repository includes a more ambitious prototype with three oscillators,
two filters, amplitude and filter envelopes, a panner and serial, parallel or
split filter routing ([voice topology](../../../supersaw/src/instruments/virus/voice.js#L5),
[routing cases](../../../supersaw/src/instruments/virus/voice.js#L91)). Its
unison group creates a complete voice for every unison member, with centred
linear detune and pan spread ([unison](../../../supersaw/src/instruments/virus/virus.js#L68)).

### Signal-flow lesson 🟢

The routing menu maps cleanly to three diagrams:

```text
serial    osc 1–3 → F1 → F2 → pan → amp
parallel  osc 1–3 → F1 ┐
                    F2 ├→ filter mix → pan → amp
split     osc 1–2 → F1 ┐
          osc 3   → F2 ├→ filter mix → pan → amp
```

This is a strong mental model for Awakth's expanded routing page because every
mode has a visible assignment. The effect order is fixed as drive, phaser,
chorus/flanger, ring modulation, reverb, then delay
([effect chain](../../../supersaw/src/instruments/virus/virus.js#L37)).

### Limitations 🟢

It is exploratory code rather than a dependable template. `Voice.noteOn` gives
the same detune to all three oscillators in that voice, and the current
modulation calls refer to methods or fields which `Voice` does not define
([voice note-on](../../../supersaw/src/instruments/virus/voice.js#L143),
[modulation call](../../../supersaw/src/instruments/virus/virus.js#L124)).
Do not carry this code into Awakth. Carry forward the explicit routing diagrams,
unison group boundary and panel vocabulary.

## Hypersaw DAW

### Overview 🟢

Hypersaw is a Rust egui DAW for hardware-first MIDI sequencing rather than a
synth engine. It is still valuable as a musical workflow and test-input source.
The project stores serializable tracks, clips, MIDI assets and automation, and
separates its UI thread from playback and recording threads with bounded
channels ([architecture](../../../hypersaw/docs/ARCHITECTURE.md#L9)).

### Workflow and integration findings 🟢

It supports sample-clock MIDI scheduling, a four-second application lookahead,
and sends all-notes-off while clearing queued events on seek or stop
([timing model](../../../hypersaw/docs/ARCHITECTURE.md#L81),
[engine commands](../../../hypersaw/src/core/midi_engine.rs#L231)). Its test
baseline covers scheduling, routing, recording, quantization, loop boundaries,
project persistence and editor gesture math
([verification baseline](../../../hypersaw/docs/ARCHITECTURE.md#L151)).

### Awakth recommendations 🟡

Use Hypersaw's included trance MIDI material as a manual performance regression
corpus where licensing permits. For the plugin itself, prioritize reliable MIDI
note lifecycle and state restoration: note-on/off, sustain, panic, retrigger,
pitch bend and automation changes must be tests before adding a deep modulation
matrix. A host provides the audio clock and callback, so copy the testing goals,
not Hypersaw's 1 ms scheduler or its hardcoded 44.1 kHz limitation
([known limitation](../../../hypersaw/docs/ARCHITECTURE.md#L91)).

## Findings mapped to the research questions

| Question | Local evidence | Awakth decision |
| --- | --- | --- |
| Front-panel stack controls | Supersaw pairs Voices and Detune with one ADSR | Start with Voices, Width, Stereo, Phase, Drift, gain and oscillator mix |
| Traceable routing | Virus prototype has named serial, parallel and split modes | Default to a plainly drawn linear signal path. Add routing only with visible assignments |
| Performance workflow | Supersaw exposes immediate timbre controls. Hypersaw has robust MIDI scheduling workflows | Keep macro controls and panic responsive. Develop against repeatable MIDI clips |
| Clean, responsive polyphony | `1 / sqrt(N)` normalization avoids a simple voice-count gain jump | Normalize unison energy, budget voices, and add deterministic phase and overload tests |
| Framework and tests | Hypersaw demonstrates lifecycle and scheduling tests | Build dedicated DSP tests in Awakth. Do not reuse browser or DAW audio code as plugin DSP |

## Sources

- [Supersaw engine](../../../supersaw/src/instruments/supersaw.ts)
- [Supersaw editor](../../../supersaw/src/lib/daw/MixerPanel.svelte)
- [Supersaw wavetable experiment](../../../supersaw/src/lib/daw/instruments/Wavetable.svelte)
- [Supersaw Virus-style prototype](../../../supersaw/src/instruments/virus/voice.js)
- [Hypersaw architecture](../../../hypersaw/docs/ARCHITECTURE.md)
- [Hypersaw MIDI scheduler](../../../hypersaw/src/core/midi_engine.rs)
