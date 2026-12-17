# Awakth

[![build](https://github.com/HelgeSverre/awakth/actions/workflows/build.yml/badge.svg)](https://github.com/HelgeSverre/awakth/actions/workflows/build.yml)
![version 0.1.0](https://img.shields.io/badge/version-0.1.0-informational)
![VST3](https://img.shields.io/badge/VST3-supported-success)
![macOS | Linux | Windows](https://img.shields.io/badge/platform-macOS%20%7C%20Linux%20%7C%20Windows-lightgrey)

**A VST3 synthesizer for trance leads, plucks, pads and basses.**

Four oscillators in two layers, each oscillator a stack of up to nine detuned voices. Two filters, four envelopes, two LFOs, an arpeggiator with a trance gate, a modulation matrix and an effects rack. 44 factory programs.

![Awakth playing Glass Shimmer with all four oscillators and both filters active](docs/screenshots/awakth-glass-shimmer.png)

| Filters | Modulation | Effects |
| :---: | :---: | :---: |
| [![Parallel filters and their response curves](docs/screenshots/filters.png)](docs/screenshots/filters.png) | [![The 16 modulation routes and macro assignments](docs/screenshots/matrix.png)](docs/screenshots/matrix.png) | [![The effects rack with active response displays](docs/screenshots/fx-active.png)](docs/screenshots/fx-active.png) |

## What it does

- **Two layers.** A1 and A2 form layer A, B1 and B2 form layer B. Each layer has its own amp envelope. Use Split, Parallel or Serial to route the layers through the two filters.
- **Stacked oscillators.** Saw, pulse, triangle, sine or noise, with 1 to 9 voices, tuning, pan, detune, blend and stereo width.
- **Filters.** LP 24, LP 12, BP 12, HP 12, HP 24 or bypass, with drive, envelope depth and key tracking. **Link** edits both filters at once.
- **Arpeggiator and trance gate.** 16 steps with a velocity each. The gate applies the same steps to the volume.
- **Modulation.** 16 bipolar routes, 39 sources, 140 destinations and four macros. See [docs/modulation.md](docs/modulation.md).
- **Effects.** Saturation, phaser, chorus, two-band EQ, stereo delay, reverb and compressor, in that order.
- **Voicing.** Poly with up to 16 notes, Mono or Legato, with glide in Mono and Legato.

## Formats and systems

| Format | Bundle |
| --- | --- |
| VST3 | `Awakth.vst3` |

CI builds and tests the plugin on macOS (one binary for Apple silicon and Intel), Linux and Windows on every push. It has been played in hosts on Apple silicon only.

## Install

Every CI run keeps an archive for each system on its page under [Actions](https://github.com/HelgeSverre/awakth/actions/workflows/build.yml). A tag `vX.Y.Z` also publishes them as a [release](https://github.com/HelgeSverre/awakth/releases). Copy `Awakth.vst3` to the VST3 folder:

| System | Folder |
| --- | --- |
| macOS | `~/Library/Audio/Plug-Ins/VST3` |
| Linux | `~/.vst3` |
| Windows | `%LOCALAPPDATA%\Programs\Common\VST3` |

The macOS bundle is ad-hoc signed and not notarized. If a host refuses to load a downloaded copy, run `xattr -dr com.apple.quarantine Awakth.vst3`.

## Play it

`just ui` opens the standalone. While its window has focus, the computer keyboard plays notes. Hold A, D and G for a C major chord.

| Keys | Action |
| --- | --- |
| A S D F G H J K L ; | White keys from C4 to E5. Ø also plays E5 on a Norwegian keyboard. |
| W E T Y U O P | Black keys from C♯4 to D♯5 |
| Z / X | One octave down or up. Held notes keep their pitch until released. |
| Esc | Release the computer keys and close the open menu |

Switching windows releases the computer keys. In the VST3 the keyboard stays with the DAW; play it with MIDI or by clicking the on-screen keys.

### Programs

Click the program name to open the [program menu](docs/screenshots/programs.png). It groups the programs under Leads, Plucks, Keys / Stabs, Pads, Arps / Gates, Basses, Arp / Gate Basses and Utility / FX. The arrows step through the programs in bank order, and `*` marks an edited program. The host saves the edited sound with its session. There is no user preset library.

Some programs need a particular way of playing:

| Program | How to play it |
| --- | --- |
| Arp Roller, Octave Roller, Triplet Roller, Arp Offbeat | Hold one note. The arpeggiator plays the line and skips the downbeat for the kick. |
| Acid Sequence | Hold a chord for an accented acid line. |
| Acid Slide | Overlap notes to slide between them. |
| Gated Reese, Pumping Supersaw | Hold a note. The trance gate chops it in sixteenths or ducks it on every beat. |
| Night Ferry | Hold a chord. The gate pulses it without restarting the envelopes. |
| Mid Layer | It has no sub. Play it over Clean Sub. |
| Climbing Arp | Hold a chord. The arpeggiator climbs three octaves. |
| Noise Riser | Hold one note for a four-bar rise at 138 BPM. |
| Glide Square | A mono lead with portamento. Aftertouch adds vibrato. |
| Init Saw | One dry saw, to start a sound from scratch. |

The bass programs play an octave below the key, except Acid Slide and Acid Sequence. First Light Tight, Afterimage Short and Polar Drift Fast are shorter versions of their originals; [docs/research/adsr.md](docs/research/adsr.md) has the envelope measurements.

The mod wheel does something in every program: vibrato on leads, keys and the choir, filter on plucks, pads and basses, detune on the stacks and the reese, resonance on the sweep and acid programs.

### Controls

Switch between [**Synth**](docs/screenshots/synth.png), **Filters**, **Modulation** and **Effects** at the top. The four macro knobs stay above the keyboard on every page. Hover a control to see its name and value in the preset display.

| Control | What it does |
| --- | --- |
| **A1, A2, B1, B2** | Turn the oscillator on or off. |
| **Detune, Blend, Width** | The offset of the outer pair in cents, the level of the outer voices against the center, and the stereo spread of the pairs. With an even voice count, the innermost pair is the center. |
| **Drift / Reset** | Drift gives each note random start phases. Reset starts every note at the same phases, for repeatable attacks. |
| **Filter A / B** | Synth shows both cutoffs, both types, routing and balance. Open **Filters** for resonance, drive, envelope depth and key tracking. |
| [**Link**](docs/screenshots/linked.png) | Knob moves apply to both filters and keep the offset between them until one reaches its limit. A filter type applies to both. Link belongs to the open editor; automation, program recall and the envelopes stay separate. |
| **Envelopes** | Drag attack, decay and release sideways and sustain up or down. Time is logarithmic. The drawing uses straight lines; the sound uses exponential decay and release. |
| **LFO 1, LFO 2** | A waveform and a rate, free in Hz or a tempo division. Route them on the [Modulation](docs/screenshots/matrix.png) page. Wheel vibrato runs through LFO 1. |

| Action | Result |
| --- | --- |
| Drag a knob or value up or right | Increases it. Hold Shift for fine steps. |
| Scroll, or the arrow keys | Change the control under the pointer, or the one you clicked last. |
| Double-click a knob or envelope handle | Resets it. |
| [Double-click an envelope value](docs/screenshots/entry.png) | Type a time in ms (1–8192) or a sustain in % (0–100). A point or a comma works as the decimal separator. Enter applies, Esc cancels. |

### Dual filters

On **Synth**, use the menu above the cutoffs to choose a signal path. The **BAL** slider moves toward filter A on the left and B on the right. Double-click to center it. On [**Filters**](docs/screenshots/filters.png) the same controls sit between the response graphs.

| Routing | At the center | At the ends |
| --- | --- | --- |
| [**Split**](docs/screenshots/split.png) | A1/A2 go through A and B1/B2 through B. Both keep their original level. This is the factory default. | Isolates one layer. An empty side is silent. |
| [**Parallel**](docs/screenshots/filters.png) | Both layers feed both filters, with a 50/50 blend of their outputs. | Both layers go through just A or just B. |
| [**Serial**](docs/screenshots/serial.png) | Both layers pass through A and then B. | Fades from A alone through the full chain to B alone. |

Try **Northern Line** in Serial with A set to LP 24 at 1.85 kHz and B to HP 12 at 550 Hz. Hold a chord and sweep Balance. In the middle, B removes the lows from the softened sound of A. Switch to Parallel to hear the two filters side by side.

- Drag either graph horizontally for cutoff and vertically for resonance. Hold Shift for finer control. Double-click to reset both values. **Link** applies the gesture to both filters.
- The curves show the base response at the current sample rate. Drive, envelope motion and matrix offsets affect the sound independently. Drag the envelope handles or double-click a value to type it, just as on Synth.
- Filter envelopes follow their filter, and amp envelopes follow their oscillator pair. In Parallel and Serial the B filter and its envelope work even if both B oscillators are off.
- **Filter Routing** and **Filter Balance** have VST3 automation lanes. Filter Balance is also a [per-note modulation destination](docs/modulation.md). The routing selector fades between paths over 8 ms.

### Arp & Gate

The notes you hold supply the pitches. The steps above the keyboard control velocity and volume on every page.

| Control | What it does |
| --- | --- |
| **Off** | Stops the arp and gate, keeping the step values. |
| [**Gate**](docs/screenshots/gate.png) | Pulses held notes without retriggering the envelopes. Keeps an existing Gate Mix or starts at 100% if it was off. |
| [**Up, Down, Up/Down, Rand, Chord**](docs/screenshots/arp.png) | Plays the held notes in order, at random or as a chord. Leave Gate Mix above zero to use both effects. |
| **Step bars** | Drag across the bars to draw up to 16 steps. An empty bar skips an arp note and closes the gate. |
| **Step numbers** | Click to set the last step of the loop. |
| **Gate Time** | How much of each step sounds. |
| **Gate Mix** | How much the step pattern shapes the volume. With the arpeggiator off, it gates held notes. |
| **BPM** | The tempo when the host sends none. With a host tempo the field shows **Host BPM**. |

The clock starts with the first held note. It follows the host tempo but not the host's playhead position.

### Effects

The [Effects](docs/screenshots/fx.png) page runs saturation, phaser, chorus, two-band EQ, stereo delay, reverb and compressor in that order. For a dry program, set the amounts to zero and both EQ gains to 0 dB. The output stage rounds off peaks.

[The response displays](docs/screenshots/fx-active.png) follow the base patch settings. A green lamp means the effect has a nonzero amount or EQ gain. You can drag the two square EQ points vertically to adjust Bass and Treble. Hold Shift for finer changes or double-click to reset.

- **Saturation** shows a rising signal through the drive and tone stages. **Phaser** shows the full notch pattern in grey and the mix in green. **Chorus** shows the two moving delay times.
- **[Delay](docs/screenshots/delay.png)** shows the left echoes above the line and the right echoes below it. Height estimates the level at 2 kHz, including damping. The view zooms to keep very short and very long rhythms readable.
- **Reverb** previews the first 1.2 seconds of the stereo impulse response. The editor computes it at 12 kHz when Decay or Air changes. **Compressor** shows the gain curve before makeup gain, with a moving dot for the detector level.

#### Delay patterns

Try **Afterimage** with **Gallop**, a dotted sixteenth (**1/16 D**) and **Swing** around 35%. Play a short note. Turn Feedback down to zero to hear one pass of the pattern.

- **[Division](docs/screenshots/divisions.png)** sets the length of a step independently of Arp & Gate. Pick a straight, triplet or dotted value from 1/64 to 1/1. Use − and + to halve or double it. The readout shows the step in milliseconds at the current tempo. MAX marks the three-second limit per step.
- **[Pattern](docs/screenshots/patterns.png)** selects Ping Pong or one of 12 stereo rhythms. Scroll over the selector to audition them. Ping Pong alternates left and right, applying Feedback on every echo. Each rhythm places up to eight taps over four steps. Feedback repeats the whole phrase, so a denser rhythm doesn't feed back more often.
- **Swing** delays the odd steps by up to half a step and keeps each pair the same length. Hover over Division to see when the first echo lands. In Ping Pong, the longer interval is capped at three seconds.

The DAW's **Delay Time** lane keeps its original eight values. **Delay Scale** multiplies that time by 1/8 through 8. The editor sets both lanes as needed, so record both to automate the full grid. **Delay Pattern** and **Delay Swing** have their own lanes. Existing patches default to Ping Pong with 1× scale and zero swing.

### DAW automation and MIDI

All 184 sound parameters have named VST3 automation lanes. The [parameter map](docs/parameters.csv) lists their IDs, state keys, units, step counts and defaults. Run `just parameters` to read the map from a local build. The default build accepts automation while stopped and applies points at their supplied offsets during playback. Continuous controls still use the synth's smoothing.

- **Filter sweeps** use **Cutoff** for A and **B Cutoff** for B. In hosts with text entry, try `2 kHz` for cutoff or `250 ms` for attack. The original A1 names **Waveform**, **Detune** and **Mix** refer to waveform, detune and blend.
- **Arp & Gate** uses **Arpeggiator** for direction, **Note Gate** for Gate Time and **Trance Gate** for Gate Mix. Automate both Arpeggiator and Trance Gate to zero for the panel's Off action. **Internal Tempo** applies when there is no host tempo.
- **Macros 1–4** respond to CC16–19 respectively. Assign each macro to one or more destinations in [Modulation](docs/modulation.md). Use the DAW's controller mapping to bind hardware directly to any other lane.
- **Link**, page selection and the computer keyboard octave are editor controls. A linked filter drag records both parameter gestures. Host automation can still move either filter independently.

## Build

You need CMake 3.20 or later, Ninja, a C++17 compiler, Python 3, Git and [`just`](https://github.com/casey/just). The first configure downloads a pinned revision of [DPF](https://github.com/DISTRHO/DPF/tree/4238e1c7f0351bbe488d79f0899c540543ac7583) and applies the patches in `tools/`. The standalone needs an audio backend.

On Windows the recipes run in PowerShell and build with MinGW-w64 (`gcc`, `g++` and `ninja` on the `PATH`, for example from MSYS2), because DPF does not build with Visual Studio. On Linux the editor needs `libx11-dev libxext-dev libxrandr-dev libxcursor-dev libgl1-mesa-dev libdbus-1-dev` on Debian and Ubuntu.

| Command | Purpose |
| --- | --- |
| `just build` | Build everything. The bundle goes to `output/Awakth.vst3`, ad-hoc signed on macOS. |
| `just test` | Build and run the tests: the engine and editor tests, and an offline VST3 host that loads the built bundle and checks automation. |
| `just parameters` | Verify the VST3 automation interface and export `output/parameters.csv` from the default native build. |
| `just warnings` | A strict warning pass (`-Wall -Wextra -Wpedantic -Werror`) over the headers. |
| `just install` | Copy the bundle to the VST3 folder of the current user (table in [Install](#install)). |
| `just ui` | Open the standalone. |
| `just screenshots` | macOS and Linux: drive the editor through its pages and menus, check every parameter and the main gestures, and write the PNGs in `docs/screenshots/`. Needs FFmpeg. |
| `just adsr` | macOS and Linux: measure the envelope timing and write `output/adsr.csv`. |
| `just demo` | macOS and Linux: render an eight-bar pluck-to-lead passage and a pad to `output/Awakth.wav`. |
| `just validate 10` | macOS and Linux: run pluginval at strictness 10. `PLUGINVAL` selects another executable. |
| `just host-test [anthem\|nu-nrg\|moon]` | macOS and Linux: render a riff from the [trance timeline example](https://github.com/HelgeSverre/rust-vst3-host/blob/main/vst3-host/examples/trance_timeline_demo.rs) of rust-vst3-host through the VST3. Needs Cargo and a checkout at `../vst-host` or `AWAKTH_HOST_DIR`. |
| `just format` | macOS and Linux: run clang-format over the sources. |
| `just sign "<identity>"`, `just notarize <profile>` | macOS: sign the bundle with a Developer ID identity, and send it to the Apple notary service. |
| `just clean` | Delete `build/` and `output/`. |

The environment variables `AWAKTH_BUILD_DIR`, `AWAKTH_OUTPUT_DIR` and `AWAKTH_BUILD_TYPE` change the defaults. `AWAKTH_CMAKE_FLAGS` adds CMake arguments, for example `-DAWAKTH_BUILD_STANDALONE=OFF` on a machine without an audio backend, or `-DAWAKTH_DPF_DIR=/absolute/path/to/DPF` to build against an existing DPF checkout. That checkout is not patched, so it lacks the fixes in `tools/*.patch`.

The host's channel-2 program and level controls belong to its own test synth. Awakth plays all MIDI channels with one patch.

## How it works

```text
MIDI notes → held keys / arp → up to 16 voices
                               ├ A1 + A2 → filter routing → amp A ┐
                               └ B1 + B2 → filter routing → amp B ┘
                   → step gate → FX → low-band stereo control → compressor → master → stereo
```

A note drives up to 36 oscillator voices. Saw and pulse edges use PolyBLEP. Detune pairs have mirrored offsets and alternate their stereo sides. The engine smooths continuous controls every eight samples, handles MIDI at the event's sample and prepares the delay lines outside the audio callback. The filters are trapezoidal state-variable filters.

| File | Content |
| --- | --- |
| [`dsp/Parameters.hpp`](dsp/Parameters.hpp) | The 184 automatable parameters with IDs, units and ranges. Hosts store the IDs, so new parameters go at the end. |
| [`dsp/Programs.hpp`](dsp/Programs.hpp) | The factory programs. |
| [`dsp/Voice.hpp`](dsp/Voice.hpp), [`dsp/Engine.hpp`](dsp/Engine.hpp), [`dsp/Effects.hpp`](dsp/Effects.hpp), [`dsp/Delay.hpp`](dsp/Delay.hpp), [`dsp/Tail.hpp`](dsp/Tail.hpp) | The voice, MIDI and clock, the effects, and the tail estimate. None of `dsp/` needs DPF. |
| [`plugin/Processor.cpp`](plugin/Processor.cpp), [`plugin/Editor.cpp`](plugin/Editor.cpp) | The DPF plugin and editor. [`plugin/Surface.hpp`](plugin/Surface.hpp) draws the panel with NanoVG. |
| [`plugin/ProgramMenu.hpp`](plugin/ProgramMenu.hpp) | The groups of the program menu. |

[`docs/research/`](docs/research/README.md) compares commercial instruments and related projects, with sources and the decisions taken. [`docs/concepts/`](docs/concepts/) holds the design studies for the editor.

### Verification

On Apple silicon the plugin passes pluginval at strictness 10, and the [engine tests](tests/instrument_test.cpp) pass under AddressSanitizer and UndefinedBehaviorSanitizer. The tests run every program at 44.1, 48 and 96 kHz and check tuning, unison balance, alias energy of high notes, mono compatibility, tempo delay, note lifetime, release tails, block boundaries and parameter extremes. They check that the output stays finite and bounded, not how a program sounds.

pluginval and the Rust host can log DPF shutdown warnings about processor and controller references. The pinned DPF frees those components when the module unloads.

## Credits

- [DPF](https://github.com/DISTRHO/DPF) by Filipe Coelho ([licence](tools/DPF-LICENSE)), with the pugl, NanoVG and, in the standalone, RtAudio libraries that it includes.
- The pugl and RtAudio patches for macOS come from NineOhNine ([licence](tools/NineOhNine-LICENSE)).
- The [Audiowide](assets/Audiowide-OFL.txt) font of the wordmark is by Astigmatic, the [Chakra Petch](assets/ChakraPetch-OFL.txt) font of the panel by the Chakra Petch Project Authors. Both use the SIL Open Font License 1.1.
