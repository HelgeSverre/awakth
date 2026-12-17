# Designing Awakth

The first sound should already be a playable trance stack. Give the player a tuned center, independently moving side voices and direct control over pitch spread, level balance and stereo position. Keep the whole oscillator mix visible while editing a single stack. Split the keyboard's note pattern from the audio gate so a held pad can pump without retriggering its envelopes.

See the [brief](brief.md) for scope. 🟢 marks source or manual evidence. 🟡 marks recommendations and interpretations. 🔴 marks gaps. Each linked report gives the evidence for its row.

## Feature matrix 🟢

| System | Voices and pitch | Routing and movement | Lesson |
| --- | --- | --- | --- |
| [Sylenth1](sylenth1.md) | Two pairs of oscillators, up to eight lanes each | Per-part filters and amps, modulation, arp, serial FX | Keep both layers quickly accessible |
| [Spire](spire.md) | Four oscillators, up to nine lanes each | Flexible filter pair, two steppers, FX | Make spread and stereo independent |
| [Nexus 2](nexus2.md) | Preset layers | Quick modifiers, arp, separate trance gate | Make a preset immediately playable and editable |
| [NineOhNine](nineohnine.md) | Drum voices | MIDI and clocked sequence | DPF, separate DSP and vector editor, offline capture |
| [Trance timeline](trancewave.md) | Polyphonic TestSynth, seven-saw stack | Filter sweep, pluck to lead automation, dotted echoes | Match useful parameter names and try the actual host |
| [Bassliner](bassliner.md) | Mono, two oscillators plus sub | Filter, width, delay | Test aliasing and keep bass centered |
| [Ducker](effects.md#ducker-) | Stereo effect | Time-varying gain | Prepare buffers off the audio thread |
| [Reverberb](effects.md#reverberb-) | Stereo effect | Fractional delays, diffusion | Smooth taps and test extreme feedback |
| [Delayay](effects.md#delayay-) | Pass-through effect | No delay engine | ABI reference only |
| [Supersaw and routing prototype](oscillators.md) | Centered detune and gain scaling | Envelopes, filter and wet path | Test both mono sum and stereo energy |
| [Hypersaw](oscillators.md) | Host | MIDI scheduling | Exercise note endings and repeated notes |
| [Published DSP](dsp.md) | Measured seven-saw behavior | Phase, level and alias control | Use original curves and compare against a naive oscillator |

## Five decisions 🟡

1. **Unison.** Present four oscillator rows and a focused editor. Use an odd default of seven, detune in cents, a center/side blend and stereo width. [Spire](spire.md) and the [JP measurements](dsp.md) agree on the value of independent controls. A single width macro makes it difficult to widen a chord without detuning it. Test the even-count case explicitly.
2. **Routing.** Group the four oscillators as A1/A2 and B1/B2. Give each pair a filter and amp, with a simple common route to stereo FX. [Sylenth1](sylenth1.md) supports a more general cross-feed. Keep that out of the initial editor until there is a way to show which part is sounding. Show the selected layer next to the envelopes. Route musical sources in a bipolar matrix.
3. **Playing.** Start with previous/next, direct program selection, performance wheels, a clickable keyboard and host-synced rhythm tools. [Nexus 2](nexus2.md) separates the note arp from the gate. [The timeline](trancewave.md) suggests a lead, hard lead, pluck and pad as the first listening tests. Check whether tweaking a preset and reopening the editor preserves the sound.
4. **Quality.** Start with phase-continuous PolyBLEP saws, symmetric pitch offsets, compensated levels and preallocated voices. [DSP evidence](dsp.md) motivates alias checks and measuring note cost. [Ducker and Reverberb](effects.md) motivate smooth controls, bounded feedback and zero look-ahead. Revisit oversampling after measuring the oscillator and drive separately.
5. **Host.** Use [NineOhNine's DPF pin](nineohnine.md), an independent C++17 engine, and one parameter registry for gestures, presets and automation. Use [DPF's editor gestures](https://distrho.github.io/DPF/classUI.html) and [processor events](https://distrho.github.io/DPF/classPlugin.html). Validate the bundle in the local host and exercise the engine independently. Test moving between screens on a multi-monitor workstation before distribution.

## Evidence boundaries 🔴

These are design decisions, not descriptions of proprietary algorithms. Commercial manuals do not specify their exact oscillator code, smoothing or voice stealing. The local checkout calls its examples trance_timeline_demo and trance_timeline_gui, with a Helgewave anthem fixture. No separate project named Trancewave was found. Original renders and preset values should be judged by ear as well as by tests.
