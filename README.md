# Awakth

[![build](https://github.com/HelgeSverre/awakth/actions/workflows/build.yml/badge.svg)](https://github.com/HelgeSverre/awakth/actions/workflows/build.yml)
![version 0.1.0](https://img.shields.io/badge/version-0.1.0-informational)
![VST3](https://img.shields.io/badge/VST3-supported-success)
![macOS | Linux | Windows](https://img.shields.io/badge/platform-macOS%20%7C%20Linux%20%7C%20Windows-lightgrey)

**A polyphonic VST3 synthesizer for supersaw leads, plucks, pads and basses.**

Awakth comes with 47 factory programs. It opens on **First Light**, a lead with seven saws in unison. The screenshot shows **Glass Shimmer** in Split mode, with pulse and sine through a low-pass filter and triangle and noise through a high-pass filter.

![Awakth playing Glass Shimmer with all four oscillators and both filters active](docs/screenshots/awakth-glass-shimmer.png)

| Filters | Modulation | Effects |
| :---: | :---: | :---: |
| [![Parallel filters and their response curves](docs/screenshots/filters.png)](docs/screenshots/filters.png) | [![The 16 modulation routes and macro assignments](docs/screenshots/matrix.png)](docs/screenshots/matrix.png) | [![The effects rack with active response displays](docs/screenshots/fx-active.png)](docs/screenshots/fx-active.png) |

## What it does

- **Two layers.** A1 and A2 form layer A. B1 and B2 form layer B. Each pair has its own amp envelope.
- **Four oscillators.** Choose saw, pulse, triangle, sine, white noise or pink noise. Stack 1–9 voices per oscillator, adjust tuning, level, pan, detune, blend and stereo width, and modulate A1/B1 phase from A2/B2 with per-layer FM depth.
- **Two filters.** Choose Split, Parallel or Serial routing and adjust the balance. Each filter has its own ADSR, drive and key tracking, with live modulated response curves while playing. Select LP 24, LP 12, BP 12, HP 12, HP 24, Notch 12 or Bypass.
- **Arpeggiator and trance gate.** One pattern of 1–16 steps controls note velocity, volume or both.
- **[Modulation](docs/modulation.md).** 16 routes with bipolar amounts, 39 sources including two LFOs (Free or Retrig) and four macros, and 142 destinations counting each layer and oscillator scope separately. Right-click a modulatable control to quick-assign a source.
- **Effects.** Saturation, phaser, two-band EQ, chorus, stereo delay with 13 patterns, reverb with pre-delay, and compression.
- **Voicing.** Poly plays up to 16 notes. With overlapping notes, Mono glides and retriggers the envelopes, while Legato glides without retriggering.

## Install

The [build workflow](.github/workflows/build.yml) builds and tests the VST3 on all three systems below. The standalone is available from source with `just ui`.

Download the archive for your system from a successful [Actions run](https://github.com/HelgeSverre/awakth/actions/workflows/build.yml) or a [release](https://github.com/HelgeSverre/awakth/releases). Branch and pull request builds keep artifacts for seven days. Extract the archive and copy the entire `Awakth.vst3` bundle to your user VST3 folder.

| System | User VST3 folder |
| --- | --- |
| macOS (Apple silicon and Intel) | `~/Library/Audio/Plug-Ins/VST3` |
| Linux x86-64 | `~/.vst3` |
| Windows x86-64 | `%LOCALAPPDATA%\Programs\Common\VST3` |

The macOS workflow signs the bundle ad hoc and skips notarization. To build and install a local copy from source, run `just install` after installing the [build dependencies](#build).

## Play it

From the source directory, `just ui` builds and opens the standalone. With the window focused and the menus closed, hold A, D and G for a C major chord. The starting octave puts A on middle C (MIDI note 60).

| Keys | Action |
| --- | --- |
| A S D F G H J K L ; | White keys from C4 to E5. Ø also plays E5 on a Norwegian keyboard. |
| W E T Y U O P | Black keys from C♯4 to D♯5 |
| Z / X | One octave down or up. Held notes keep their pitch until released. |
| Esc | Cancel numeric entry, or close the open menu and release the computer keys. |

Switching windows releases the computer keys. In the VST3, play notes via MIDI or click and drag across the on-screen keys. Computer-keyboard note input is exclusive to the standalone.

### Programs

Click the program name to open the [program menu](docs/screenshots/programs.png). It groups the programs under Leads, Plucks, Keys / Stabs, Pads, Arps / Gates, Basses, Arp / Gate Basses and Utility / FX. The arrows step through the programs in bank order, and `*` marks an edited program. The bottom bar offers **Init**, **Save User** (writes a `.awakth` file to your user presets folder and lists it under **USER**), **Copy Patch** and **Paste Patch**. The host also saves the edited sound with its session.

Try these starting points when exploring the bank.

| Program | How to play it |
| --- | --- |
| Arp Roller, Octave Roller, Triplet Roller, Arp Offbeat | Hold one note. The arpeggiator plays the line and skips the downbeat for the kick. |
| Acid Sequence | Hold a chord for an accented acid line. |
| Acid Slide | Overlap notes to slide between them. |
| Gated Reese | Hold a note for a sixteenth-note gate with a rest on each beat. |
| Pumping Supersaw | Hold a note. A 1/32 pattern ducks the sound on each beat and brings it back up. |
| Night Ferry | Hold a chord. The gate pulses it without restarting the envelopes. |
| Mid Layer | Layer it with a second instance playing Clean Sub. |
| Climbing Arp | Hold a chord to hear it at the played pitch, then one and two octaves up. |
| Noise Riser | Hold one note for a rise of about 6.96 seconds, four bars of 4/4 at 138 BPM. Its duration stays fixed when the tempo changes. |
| Hyperion Uplifter | Hold one note for a four-bar serial-filter buildup with accelerating LFO flutter and Rush delay. Raise M2 for a 16th-note stutter gate. |
| Gravity Downlifter | Strike and hold for a post-drop pitch dive through parallel LP 24 and BP 12 filters with Crosswind delay. Raise M4 for longer repeats. |
| Psychedelic Morph | Hold a note for a 12-step psy-trance texture with Scatter delay. Raise M1 for more FM bite or M2 for a stronger gate. |
| Glide Square | Overlap notes in Legato mode for portamento. Channel pressure adds vibrato. |
| Init Saw | One dry saw, to start a sound from scratch. |

In **Basses** and **Arp / Gate Basses**, A1 is tuned an octave below the key except in **Acid Slide** and **Acid Sequence**. Some patches add an oscillator at the played pitch.

Three variations change a specific amp envelope stage. **First Light Tight** sets release to 120 ms, **Afterimage Short** sets decay to 160 ms and **Polar Drift Fast** sets attack to 380 ms on both layers. The [original envelope audit](docs/research/adsr.md) covers the first 39 programs. Run `just adsr` to measure the current bank.

Every factory program uses the mod wheel. On **First Light** it adds vibrato and detune. On **Glass Shimmer** it increases detune, and on **Acid Slide** it raises resonance and cutoff. Open **Modulation** to see the wheel assignments for the current program.

### Controls

Switch between [**Synth**](docs/screenshots/synth.png), **Filters**, **Modulation** and **Effects** at the top. The four macro knobs stay above the keyboard on every page. Hover a control to see its value or an editing hint in the preset display.

Every factory program has four macros ready to play. They start at zero, and hovering a macro tells you what it moves in the current patch.

| Macro | Role | Try it on |
| --- | --- | --- |
| **M1 / Tone** | Change the filter, harmonic edge or oscillator mix. | Add FM bite to **Ice Bell** or bring up the noise in **Glass Shimmer**. |
| **M2 / Motion** | Change detune, glide, an LFO sweep or the strength of a rhythm. | Speed up **Filter Sweep** or ease off the chopping in **Gated Reese**. |
| **M3 / Shape** | Change the attack, decay, release or length of each step. | Shorten the swell on **Polar Drift** or lengthen the steps in **Climbing Arp**. |
| **M4 / Space** | Adjust the delay or reverb. | Bring up the repeats on **First Light** or add a light room sound to **Clean Sub**. |

| Control | What it does |
| --- | --- |
| **A1, A2, B1, B2** | Turn the oscillator on or off. |
| **Detune, Blend, Width** | Detune sets the outer pair's pitch offset in cents. Width spreads pairs across the stereo field. Blend sets the level of the outer voices relative to the center voice or innermost pair. It takes effect from three voices up. |
| **Drift / Reset** | Drift randomizes oscillator phases on each trigger. Reset starts the pitched waveforms at fixed phases. Overlapping Legato notes keep the oscillators running. |
| **Filter A / B** | Synth shows both cutoffs, both types, routing and balance. Open **Filters** for resonance, drive, envelope depth and key tracking. |
| [**Link**](docs/screenshots/linked.png) | Cutoff, resonance, drive, envelope depth and key tracking move together until one control reaches its limit. Linked cutoffs preserve their frequency ratio. Choosing a filter type sets both. The two filter ADSRs stay independent. |
| **Envelopes** | Drag the attack, decay and release handles sideways and sustain up or down. The time controls use a logarithmic scale. The graph uses straight lines. The audio uses a linear attack and exponential decay and release. |
| **LFO 1, LFO 2** | Edit shape, rate, depth and Free/Retrig mode on Synth or [Modulation](docs/screenshots/matrix.png). Choose Free for Hz or sync to a division from 1/16 to 2 bars. Retrig restarts the LFO phase on each non-legato note. The Vibrato destination uses LFO 1. |

| Action | Result |
| --- | --- |
| Drag a knob or value up or right | Increases it. Hold Shift for fine steps. |
| Scroll over a control | Adjust the value under the pointer. |
| Press the arrow keys | Nudge the focused control after clicking or scrolling. Up and right increase it. |
| Double-click a knob or envelope handle | Restore its parameter default, which can differ from the loaded program. |
| [Double-click an envelope value](docs/screenshots/entry.png) | Type a time in ms (1–8192) or a sustain in % (0–100). A point or a comma works as the decimal separator. Enter applies, Esc cancels. |
| Right-click a knob or slider | Quick-assign Mod Wheel, LFO 1/2, Filter Env, Velocity or Macro 1–4 to the next free modulation slot, or clear existing routes on that target. |

### Dual filters

On **Synth**, use the menu above the cutoffs to choose a signal path. The **BAL** slider moves toward filter A on the left and B on the right. Double-click to center it. On [**Filters**](docs/screenshots/filters.png) the same controls sit between the response graphs.

| Routing | At the center | At the ends |
| --- | --- | --- |
| [**Split**](docs/screenshots/split.png) | A1/A2 go through A and B1/B2 through B. Both keep their original level. This is the factory default. | Isolates one layer. An empty side is silent. |
| [**Parallel**](docs/screenshots/filters.png) | Both layers feed both filters, with a 50/50 blend of their outputs. | Both layers go through just A or just B. |
| [**Serial**](docs/screenshots/serial.png) | Both layers pass through A and then B. | Fades from A alone through the full chain to B alone. |

Try **Northern Line** in Serial. Turn Link off, set A to LP 24 at 1.85 kHz and B to HP 12 at 550 Hz. Hold a chord and sweep Balance. In the middle, B removes the lows from the softened sound of A. Switch to Parallel to hear the two filters side by side.

- Drag an active graph horizontally for cutoff and vertically for resonance. Hold Shift for finer control. Double-click to reset both values. **Link** applies the gesture to both filters.
- The curves show the base cutoff and resonance at the current sample rate, with a live overlay curve and moving dot showing the modulated position while a note is playing. **Bypass** skips the filter stages but leaves **Drive** active. Set Drive to zero for a clean pass through that path.
- Filter envelopes follow their filter, and amp envelopes follow their oscillator pair. In Parallel and Serial the B filter and its envelope work even if both B oscillators are off.
- **Filter Routing** and **Filter Balance** have VST3 automation lanes. Filter Balance is also a [per-note modulation destination](docs/modulation.md). The routing selector fades between paths over 8 ms.

### Arp & Gate

The notes you hold supply the pitches. The same step pattern controls arp velocity and gate level on every page.

| Control | What it does |
| --- | --- |
| **Off** | Sets the arp and Gate Mix to zero. The pattern stays available to the modulation matrix. |
| [**Gate**](docs/screenshots/gate.png) | Pulses held notes without retriggering the envelopes. Keeps an existing Gate Mix or starts at 100% if it was off. |
| [**Up, Down, Up/Down, Rand, Chord**](docs/screenshots/arp.png) | Play the held notes in pitch order, at random or together. Use Poly for chords. Leave Gate Mix above zero to combine the arp and gate. |
| **Octaves / Rate** | Spread the arp over 1–4 octaves. Rate sets the step duration for both arp and gate. |
| **Step bars** | Drag across the bars to draw up to 16 steps. An empty step skips the arp trigger and sets the gate level to zero. |
| **Steps / step numbers** | Set the pattern length or click the number of the last step. The pitch sequence cycles independently. |
| **Gate Time** | Sets the fraction of a step before the arp releases the notes and the gate closes. |
| **Gate Mix** | Blends in the volume pattern. At 100%, a closed gate fades the signal feeding the effects to silence. Lower values let some sound through. |
| **BPM** | The tempo when the host sends none. With a host tempo the field shows **Host BPM**. |

The first held note starts the clock at step one, wherever the DAW playhead is. The clock follows the host tempo. The [step modulation sources](docs/modulation.md#choosing-the-source) keep running while you hold notes, even with **Off** selected.

### Effects

On the [Effects](docs/screenshots/fx.png) page, Chorus appears to the left of Equalizer. The audio passes through the **two-band EQ before Chorus**.

`Saturation → Phaser → EQ → Chorus → Delay → Reverb → Bass narrowing → Compressor → Master → Soft clip`

For a dry rack, set Saturation Drive, the four Mix knobs and Compressor Amount to zero, then set Bass and Treble to 0 dB. The output still narrows the stereo image in the bass and rounds off peaks. Delay and reverb can ring out after the gate closes.

[The response displays](docs/screenshots/fx-active.png) follow the base patch settings. A green lamp means the effect has a nonzero amount or EQ gain. Drag the two square EQ points vertically to adjust Bass and Treble. Hold Shift for finer changes. Double-clicking a point restores its default of 0 dB for Bass or +1 dB for Treble.

- **Saturation** shows a rising signal through the drive and tone stages. **Phaser** shows the full notch pattern in grey and the mix in green. **Chorus** shows the two moving delay times.
- **[Delay](docs/screenshots/delay.png)** shows the left echoes above the line and the right echoes below it. Height estimates the level at 2 kHz, including damping. The view zooms to keep very short and very long rhythms readable.
- **Reverb** previews the first 1.2 seconds of the stereo impulse response. The editor computes it at 12 kHz when Decay or Air changes. **Compressor** shows the gain curve before makeup gain, with a moving dot for the detector level.

#### Delay patterns

Try **Afterimage** with **Gallop**, a dotted sixteenth (**1/16 D**) and **Swing** around 35%. Play a short note. Turn Feedback down to zero to hear one pass of the pattern.

- **[Division](docs/screenshots/divisions.png)** sets the length of a step independently of Arp & Gate. Pick a straight, triplet or dotted value from 1/64 to 1/1. Use − and + to halve or double it. The readout shows the step in milliseconds at the current tempo. MAX marks the three-second limit per step.
- **[Pattern](docs/screenshots/patterns.png)** selects Ping Pong or one of 12 stereo rhythms. Scroll over the selector to audition them. Ping Pong alternates left and right, applying Feedback on every echo. The other patterns use two to six taps across eight half-step positions. Feedback repeats the whole four-step phrase.
- **Swing** delays the odd steps by up to half a step and keeps each pair the same length. Hover over Division to see when the first echo lands. In Ping Pong, the longer interval is capped at three seconds.

The DAW's **Delay Time** lane keeps its original eight values. **Delay Scale** multiplies that time by 1/8 through 8. The editor sets both lanes as needed, so record both to automate the full grid. **Delay Pattern** and **Delay Swing** have their own lanes. Default settings use Ping Pong with 1× scale and zero swing.

### DAW automation and MIDI

All 189 sound parameters have named VST3 automation lanes (IDs 2081–2269). The [parameter map](docs/parameters.csv) lists their IDs, state keys, units, step counts, ranges and defaults. Run `just parameters` to read the map from a local build. The default build accepts automation while stopped and applies points at their supplied sample offsets during playback. Continuous controls still use the synth's smoothing.

- **Filter sweeps** use **Cutoff** for A and **B Cutoff** for B. In hosts with text entry, try `2 kHz` for cutoff or `250 ms` for attack. The original A1 names **Waveform**, **Detune** and **Mix** refer to waveform, detune and blend.
- **Arp & Gate** uses **Arpeggiator** for direction, **Note Gate** for Gate Time and **Trance Gate** for Gate Mix. Automate both Arpeggiator and Trance Gate to zero for the panel's Off action. **Internal Tempo** applies when there is no host tempo.
- **Macros 1–4** respond to CC16–19 respectively. Assign a macro to one or more destinations in [Modulation](docs/modulation.md). The higher of the knob value and the incoming CC wins on each MIDI channel. Leave the knob at zero for the full hardware range. The mod wheel works the same way with CC1.
- **Pitch bend** uses a range of 1–24 semitones, initially 2. **Sustain** responds to CC64. All 16 MIDI channels share one patch, with separate controller values per channel. Use your DAW's controller mapping to bind hardware directly to an automation lane.
- **Link**, page selection and the computer keyboard octave are editor controls. A linked filter drag sends both parameter gestures to the DAW. Host automation and program changes can still move either filter independently.

## Build

You need CMake 3.20 or later, Ninja, C and C++17 compilers, Python 3, Git and [`just`](https://github.com/casey/just). The first configure downloads a pinned revision of [DPF](https://github.com/DISTRHO/DPF/tree/4238e1c7f0351bbe488d79f0899c540543ac7583) and applies the VST3 patches in `tools/`. macOS builds also apply the pugl and RtAudio patches.

On Windows the recipes run in PowerShell and use MinGW-w64. Put `gcc`, `g++` and `ninja` on the `PATH`, for example from MSYS2.

On Debian and Ubuntu, install `pkg-config libx11-dev libxext-dev libxrandr-dev libxcursor-dev libgl1-mesa-dev libdbus-1-dev` for the editor. The standalone also needs an audio backend such as ALSA (`libasound2-dev`) or PulseAudio (`libpulse-dev`).

| Command | Purpose |
| --- | --- |
| `just build` | Build the VST3, standalone and tests by default. The bundle goes to `output/Awakth.vst3`, signed ad hoc on macOS. |
| `just test` | Build and run the engine and editor logic tests. The default native build also loads the VST3 in an offline host to check MIDI mapping, automation and session recall. |
| `just parameters` | Verify the VST3 automation interface and export `output/parameters.csv` from the default native build. |
| `just warnings` | Check `tests/*_test.cpp`, `tools/*.cpp` and the headers they include with `-Wall -Wextra -Wpedantic -Wshadow -Werror`. |
| `just install` | Copy the bundle to the VST3 folder of the current user (table in [Install](#install)). |
| `just ui` | Build and open the standalone. |
| `just clean` | Delete `build/` and `output/`. |

| Additional commands for macOS and Linux | Purpose |
| --- | --- |
| `just screenshots` | Check access to all parameters and exercise editor gestures. Capture the README cover, pages and menus in `docs/screenshots/`. Requires FFmpeg and a graphical session. |
| `just adsr` | Measure the envelopes and write one row per enabled layer to `output/adsr.csv`. |
| `just demo` | Render a sixteen-bar pluck-to-lead, breakdown and drop showcase to `output/Awakth.wav`. |
| `just validate 10` | Run pluginval at strictness 10. `PLUGINVAL` selects another executable. |
| `just host-test` | Render the [trance timeline example](https://github.com/HelgeSverre/rust-vst3-host/blob/main/vst3-host/examples/trance_timeline_demo.rs) through the VST3. Pass `anthem` (default), `nu-nrg` or `moon`. Requires Cargo and a checkout at `../vst-host` or `AWAKTH_HOST_DIR`. |
| `just format` | Run clang-format over the C++ sources. |

On macOS, `just sign "<identity>"` signs the built bundle with a Developer ID identity. Then `just notarize <profile>` submits it to Apple and staples the notarization ticket. The [release workflow](.github/workflows/build.yml) uses ad hoc signing and publishes archives for version tags such as `v0.1.0` that match the CMake project version.

The environment variables `AWAKTH_BUILD_DIR`, `AWAKTH_OUTPUT_DIR` and `AWAKTH_BUILD_TYPE` override `build`, `output` and `Release`. Use `AWAKTH_CMAKE_FLAGS` for extra CMake arguments.

- `-DAWAKTH_BUILD_STANDALONE=OFF` skips the standalone on machines without an audio backend. Set it back to `ON` in the same build directory before using `just ui`.
- `-DAWAKTH_DPF_DIR=/absolute/path/to/DPF` uses an existing DPF checkout as-is. This skips the bundled patches, the offline VST3 test and the parameter export target.

The [Rust host test](tools/host-test.sh) uses the default `build/` and `output/` paths and writes `output/Awakth-<riff>.wav`. The example's separate channel level controls belong to its own test synth. Awakth plays both parts with one patch.

## How it works

```text
MIDI notes → held keys / arp → up to 16 notes
                               ├ A1 + A2 → filter routing → amp A ┐
                               └ B1 + B2 → filter routing → amp B ┘
All notes summed → step gate → effects and output stages → stereo
```

A note drives up to 36 oscillator voices. Saw and pulse edges use PolyBLEP. Detune pairs have mirrored offsets and alternate their stereo sides. The engine smooths continuous controls every eight samples, handles MIDI at the event's sample and prepares the delay lines outside the audio callback. The filters are trapezoidal state-variable filters.

| File | Content |
| --- | --- |
| [`dsp/Parameters.hpp`](dsp/Parameters.hpp) | Internal parameter indices, units and ranges. The VST3 IDs include an offset for the program and MIDI controls. Append new parameters to preserve existing IDs. |
| [`dsp/Modulation.hpp`](dsp/Modulation.hpp), [`dsp/Matrix.hpp`](dsp/Matrix.hpp) | Modulation sources, destinations and route depths for individual voices and shared controls. |
| [`dsp/Programs.hpp`](dsp/Programs.hpp) | The factory programs. |
| [`dsp/Voice.hpp`](dsp/Voice.hpp), [`dsp/Engine.hpp`](dsp/Engine.hpp), [`dsp/Effects.hpp`](dsp/Effects.hpp), [`dsp/Delay.hpp`](dsp/Delay.hpp), [`dsp/Tail.hpp`](dsp/Tail.hpp) | The voice, MIDI and clock, the effects, and the tail estimate. None of `dsp/` needs DPF. |
| [`plugin/Processor.cpp`](plugin/Processor.cpp), [`plugin/Editor.cpp`](plugin/Editor.cpp) | The DPF plugin and editor. [`plugin/Surface.hpp`](plugin/Surface.hpp) draws the panel with NanoVG. |
| [`plugin/ProgramMenu.hpp`](plugin/ProgramMenu.hpp) | The groups of the program menu. |

[`docs/research/`](docs/research/README.md) compares commercial instruments and related projects, with sources and the decisions taken. [`docs/concepts/`](docs/concepts/) holds the design studies for the editor.

### Verification

On Apple silicon the plugin passes pluginval at strictness 10, and the [engine tests](tests/instrument_test.cpp) pass under AddressSanitizer and UndefinedBehaviorSanitizer. The tests render every factory program at 44.1, 48 and 96 kHz. Separate checks cover tuning, unison balance, aliasing, mono compatibility, filter routing, modulation, delay patterns, note lifetime, release tails, block boundaries and parameter extremes.

pluginval and the Rust host can log DPF shutdown warnings about processor and controller references. The pinned DPF frees those components when the module unloads.

## Credits

- [DPF](https://github.com/DISTRHO/DPF) by Filipe Coelho ([licence](tools/DPF-LICENSE)), with the pugl, NanoVG and, in the standalone, RtAudio libraries that it includes.
- The pugl and RtAudio patches for macOS come from NineOhNine ([licence](tools/NineOhNine-LICENSE)).
- The [Audiowide](assets/Audiowide-OFL.txt) font of the wordmark is by Astigmatic, the [Chakra Petch](assets/ChakraPetch-OFL.txt) font of the panel by the Chakra Petch Project Authors. Both use the SIL Open Font License 1.1.
