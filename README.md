# Awakth

[![Build](https://github.com/HelgeSverre/awakth/actions/workflows/build.yml/badge.svg)](https://github.com/HelgeSverre/awakth/actions/workflows/build.yml)
![VST3](https://img.shields.io/badge/VST3-supported-success)

**A two-layer synth for supersaw leads, plucks, pads and basses.**

Start with a wide lead, then play a chord through the trance gate. Both
layers can follow the same rhythm while their filters move independently.

[Install](#install) · [Quick start](#quick-start) · [Controls](#controls) · [Build](#build) · [References](#references)

[![Synth page playing the Glass Shimmer pad in Split mode](docs/screenshots/awakth-glass-shimmer.png)](docs/screenshots/awakth-glass-shimmer.png)

| Filters | Modulation | Effects |
| :---: | :---: | :---: |
| [![Two parallel filters and their response curves](docs/screenshots/filters.png)](docs/screenshots/filters.png) | [![Modulation matrix with sources, amounts and destinations](docs/screenshots/matrix.png)](docs/screenshots/matrix.png) | [![Effects rack with active response displays](docs/screenshots/fx-active.png)](docs/screenshots/fx-active.png) |

## What it does

- **Layer two sounds.** Stack up to nine voices on each of four oscillators. Each pair has its own volume envelope.
- **Shape both layers.** Run the filters in Split, Parallel or Serial mode and watch their response curves as you play.
- **Turn a chord into a pattern.** Use the 16-step arpeggiator and trance gate to vary the notes, the volume or both.
- **Perform with four macros.** Start with one of 47 factory programs and change its tone, motion, shape or space.

**Voicing.** Play up to 16 notes in Poly mode. Overlap notes in Mono to glide and retrigger the envelopes. In Legato, overlapping notes glide without retriggering.

## Formats and systems

Awakth is a VST3 instrument with MIDI input and stereo output. The build
workflow targets macOS on Apple silicon and Intel, Linux x86-64 and Windows
x86-64. You can also run a standalone version from source.

## Install

Open a successful [build run](https://github.com/HelgeSverre/awakth/actions/workflows/build.yml)
and download the archive for your system if it is still available. Branch and
pull request artifacts expire after seven days. You can also [build from source](#build).

Extract the archive, copy the entire `Awakth.vst3` bundle into your VST3
folder and rescan instruments in your DAW.

| System | User VST3 folder |
| --- | --- |
| macOS | `~/Library/Audio/Plug-Ins/VST3` |
| Linux | `~/.vst3` |
| Windows | `%LOCALAPPDATA%\Programs\Common\VST3` |

The macOS workflow signs the bundle ad hoc and skips notarisation.

## Quick start

1. Load **Awakth** on an instrument track. Leave the opening program, **First Light**, selected.
2. Hold a C major chord on a MIDI keyboard. You should hear a lead with seven saws in unison.
3. Turn **M4** clockwise and release the keys. Listen for the delay repeats. Turn it back down and compare.

In the standalone app, focus the window, close any menus and hold **A**, **D**
and **G** together for the same chord. In the plugin you can also play the
on-screen keyboard.

<details>
<summary>Standalone keyboard shortcuts</summary>

| Keys | Action |
| --- | --- |
| A S D F G H J K L ; | White keys from C4 to E5. Ø also plays E5 on a Norwegian keyboard. |
| W E T Y U O P | Black keys from C♯4 to D♯5 |
| Z / X | One octave down or up. Held notes keep their pitch until released. |
| Esc | Cancel numeric entry, or close the open menu and release the computer keys. |

Switching windows releases the computer keys. In the VST3, play notes via MIDI or click and drag across the on-screen keys. Computer-keyboard note input is exclusive to the standalone.

</details>

## Controls

### Editor pages

| Page | Try this |
| --- | --- |
| **Synth** | Choose **Glass Shimmer** from the program menu to match the large screenshot. Check the waveforms for A1, A2, B1 and B2. |
| **Filters** | Drag **Cutoff A** and watch the response change. Enable **Link** to move both cutoffs together. |
| **Modulation** | Find the Mod Wheel assignments. On **Glass Shimmer**, move the wheel to increase detune. |
| **Effects** | Open the delay and change the pattern to hear how the repeats move between channels. |

Right-click a knob to assign a modulation source. Hover a macro to see what
it changes in the current program. See the [modulation example](#dsp) for a patch to try.

### Playing and editing a sound

<details>
<summary>Macros, oscillators, envelopes and gestures</summary>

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

</details>

<details>
<summary>Dual filters and routing</summary>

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

</details>

<details>
<summary>Arpeggiator and trance gate</summary>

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

</details>

<details>
<summary>Effects and delay patterns</summary>

On the [Effects](docs/screenshots/fx.png) page, Chorus appears to the left of Equalizer. The audio passes through the **two-band EQ before Chorus**.

`Saturation → Phaser → EQ → Chorus → Delay → Reverb → Bass narrowing → Compressor → Master → Soft clip`

For a dry rack, set Saturation Drive, the four Mix knobs and Compressor Amount to zero, then set Bass and Treble to 0 dB. The output still narrows the stereo image in the bass and rounds off peaks. Delay and reverb can ring out after the gate closes.

[The response displays](docs/screenshots/fx-active.png) follow the base patch settings. A green lamp means the effect has a nonzero amount or EQ gain. Drag the two square EQ points vertically to adjust Bass and Treble. Hold Shift for finer changes. Double-clicking a point restores its default of 0 dB for Bass or +1 dB for Treble.

- **Saturation** shows a rising signal through the drive and tone stages. **Phaser** shows the full notch pattern in grey and the mix in green. **Chorus** shows the two moving delay times.
- **[Delay](docs/screenshots/delay.png)** shows the left echoes above the line and the right echoes below it. Height estimates the level at 2 kHz, including damping. The view zooms to keep very short and very long rhythms readable.
- **Reverb** previews the first 1.2 seconds of the stereo impulse response. The editor computes it at 12 kHz when Decay or Air changes. **Compressor** shows the gain curve before makeup gain, with a moving dot for the detector level.

**Delay patterns**

Try **Afterimage** with **Gallop**, a dotted sixteenth (**1/16 D**) and **Swing** around 35%. Play a short note. Turn Feedback down to zero to hear one pass of the pattern.

- **[Division](docs/screenshots/divisions.png)** sets the length of a step independently of Arp & Gate. Pick a straight, triplet or dotted value from 1/64 to 1/1. Use − and + to halve or double it. The readout shows the step in milliseconds at the current tempo. MAX marks the three-second limit per step.
- **[Pattern](docs/screenshots/patterns.png)** selects Ping Pong or one of 12 stereo rhythms. Scroll over the selector to audition them. Ping Pong alternates left and right, applying Feedback on every echo. The other patterns use two to six taps across eight half-step positions. Feedback repeats the whole four-step phrase.
- **Swing** delays the odd steps by up to half a step and keeps each pair the same length. Hover over Division to see when the first echo lands. In Ping Pong, the longer interval is capped at three seconds.

The DAW's **Delay Time** lane keeps its original eight values. **Delay Scale** multiplies that time by 1/8 through 8. The editor sets both lanes as needed, so record both to automate the full grid. **Delay Pattern** and **Delay Swing** have their own lanes. Default settings use Ping Pong with 1× scale and zero swing.

</details>

### MIDI and automation

CC16–19 control the four macros. Leave a macro at zero to use the full range of
its incoming controller. CC1 controls the mod wheel and CC64 controls sustain.
See the [full parameter map](#parameters-and-automation), [MIDI messages](#midi) and [factory programs](#presets-and-state).

## How it works

```text
MIDI → held notes or arpeggiator → two layers per voice → filters and amps
     → summed voices → trance gate → effects → stereo output
```

Each note can use up to 36 oscillator voices. In Split mode each layer has its
own filter. The gate works on the combined sound before it reaches the effects.

### Repository layout

<details>
<summary>Source files and design notes</summary>

| File | Content |
| --- | --- |
| [`dsp/Parameters.hpp`](dsp/Parameters.hpp) | Internal parameter indices, units and ranges. The VST3 IDs include an offset for the program and MIDI controls. Append new parameters to preserve existing IDs. |
| [`dsp/Modulation.hpp`](dsp/Modulation.hpp), [`dsp/Matrix.hpp`](dsp/Matrix.hpp) | Modulation sources, destinations and route depths for individual voices and shared controls. |
| [`dsp/Programs.hpp`](dsp/Programs.hpp) | The factory programs. |
| [`dsp/Voice.hpp`](dsp/Voice.hpp), [`dsp/Engine.hpp`](dsp/Engine.hpp), [`dsp/Effects.hpp`](dsp/Effects.hpp), [`dsp/Delay.hpp`](dsp/Delay.hpp), [`dsp/Tail.hpp`](dsp/Tail.hpp) | The voice, MIDI and clock, the effects, and the tail estimate. None of `dsp/` needs DPF. |
| [`plugin/Processor.cpp`](plugin/Processor.cpp), [`plugin/Editor.cpp`](plugin/Editor.cpp) | The DPF plugin and editor. [`plugin/Surface.hpp`](plugin/Surface.hpp) draws the panel with NanoVG. |
| [`plugin/ProgramMenu.hpp`](plugin/ProgramMenu.hpp) | The groups of the program menu. |

[`docs/research/`](docs/research/README.md) compares commercial instruments and related projects, with sources and the decisions taken. [`docs/concepts/`](docs/concepts/) holds the design studies for the editor.

</details>

[`dsp/`](dsp) contains the voice,
modulation and effects code. [`plugin/`](plugin)
connects the engine to the host and draws the editor.

## Build

Install CMake 3.20 or newer, Ninja, C and C++17 compilers, Python 3, Git and
[`just`](https://github.com/casey/just). Windows builds use MinGW-w64 and PowerShell.
On Debian and Ubuntu, install `pkg-config libx11-dev libxext-dev libxrandr-dev libxcursor-dev libgl1-mesa-dev libdbus-1-dev` for the editor. The standalone also needs an audio backend such as ALSA (`libasound2-dev`) or PulseAudio (`libpulse-dev`).

From the [source checkout](https://github.com/HelgeSverre/awakth), run

```sh
just build
just test
```

The first build downloads [DPF](https://github.com/DISTRHO/DPF/tree/4238e1c7f0351bbe488d79f0899c540543ac7583) and applies the VST3 patches in `tools/`. macOS builds also patch pugl and RtAudio. The VST3 goes to
`output/Awakth.vst3`. Run `just install` to install it or `just ui` to open the
standalone synth.

### Verification

Run `just parameters` to check the automation interface and export the map.
On macOS and Linux, `just validate 10` runs pluginval at strictness 10.

<details>
<summary>All commands, release builds and CMake options</summary>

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

</details>

<details>
<summary>Test coverage and host diagnostics</summary>

On Apple silicon the plugin passes pluginval at strictness 10, and the [engine tests](tests/instrument_test.cpp) pass under AddressSanitizer and UndefinedBehaviorSanitizer. The tests render every factory program at 44.1, 48 and 96 kHz. Separate checks cover tuning, unison balance, aliasing, mono compatibility, filter routing, modulation, delay patterns, note lifetime, release tails, block boundaries and parameter extremes.

pluginval and the Rust host can log DPF shutdown warnings about processor and controller references. The pinned DPF frees those components when the module unloads.

</details>

## References

[Parameters and automation](#parameters-and-automation) · [MIDI](#midi) · [Presets and state](#presets-and-state) · [DSP](#dsp) · [Sources](#sources)

### Parameters and automation

Awakth exposes 189 sound parameters to VST3 hosts. **Waveform**, **Detune**
and **Mix** control A1’s waveform, detune and blend. **Cutoff** and **B Cutoff**
control the two filters independently. Linking the knobs in the editor sends
both gestures to the host. The link, page selection and keyboard octave are
editor settings.

Continuous controls are smoothed during playback. Automation points are applied at the supplied sample offsets. The default build also accepts changes while stopped.

<details>
<summary>Filter, arpeggiator and gate automation</summary>

- **Filter sweeps** use **Cutoff** for A and **B Cutoff** for B. In hosts with text entry, try `2 kHz` for cutoff or `250 ms` for attack. The original A1 names **Waveform**, **Detune** and **Mix** refer to waveform, detune and blend.
- **Arp & Gate** uses **Arpeggiator** for direction, **Note Gate** for Gate Time and **Trance Gate** for Gate Mix. Automate both Arpeggiator and Trance Gate to zero for the panel's Off action. **Internal Tempo** applies when there is no host tempo.

</details>

<details>
<summary>All 189 VST3 parameters</summary>

IDs follow the host automation list. Ranges for selectors show the first and last options and the number of choices. Defaults are the parameter defaults, which can differ from a loaded program.

| ID | Parameter | Key | Range or values | Default | Automation |
| ---: | --- | --- | --- | --- | --- |
| 2081 | A1 Power | `a1_power` | Off to On (2 values) | On | Yes |
| 2082 | Waveform | `waveform` | Sine to Pink (6 values) | Saw | Yes |
| 2083 | A1 Voices | `a1_voices` | 1 to 9 (9 values) | 7 | Yes |
| 2084 | A1 Semitones | `a1_semitones` | -36 to 36 (73 values) | 0 | Yes |
| 2085 | A1 Fine | `a1_fine` | -50 to 50 ct | 0 ct | Yes |
| 2086 | Detune | `detune` | 0 to 72 ct | 18.7272 ct | Yes |
| 2087 | Mix | `mix` | 0 to 100% | 69% | Yes |
| 2088 | A1 Width | `a1_width` | 0 to 100% | 89% | Yes |
| 2089 | A1 Pan | `a1_pan` | -100 to 100% | 0% | Yes |
| 2090 | A1 Level | `a1_level` | 0 to 100% | 84% | Yes |
| 2091 | A1 Phase | `a1_phase` | Drift to Reset (2 values) | Drift | Yes |
| 2092 | A2 Power | `a2_power` | Off to On (2 values) | Off | Yes |
| 2093 | A2 Waveform | `a2_waveform` | Sine to Pink (6 values) | Saw | Yes |
| 2094 | A2 Voices | `a2_voices` | 1 to 9 (9 values) | 5 | Yes |
| 2095 | A2 Semitones | `a2_semitones` | -36 to 36 (73 values) | 12 | Yes |
| 2096 | A2 Fine | `a2_fine` | -50 to 50 ct | 0 ct | Yes |
| 2097 | A2 Detune | `a2_detune` | 0 to 72 ct | 18.7272 ct | Yes |
| 2098 | A2 Blend | `a2_blend` | 0 to 100% | 69% | Yes |
| 2099 | A2 Width | `a2_width` | 0 to 100% | 89% | Yes |
| 2100 | A2 Pan | `a2_pan` | -100 to 100% | 0% | Yes |
| 2101 | A2 Level | `a2_level` | 0 to 100% | 39% | Yes |
| 2102 | A2 Phase | `a2_phase` | Drift to Reset (2 values) | Drift | Yes |
| 2103 | B1 Power | `b1_power` | Off to On (2 values) | Off | Yes |
| 2104 | B1 Waveform | `b1_waveform` | Sine to Pink (6 values) | Saw | Yes |
| 2105 | B1 Voices | `b1_voices` | 1 to 9 (9 values) | 5 | Yes |
| 2106 | B1 Semitones | `b1_semitones` | -36 to 36 (73 values) | -12 | Yes |
| 2107 | B1 Fine | `b1_fine` | -50 to 50 ct | 0 ct | Yes |
| 2108 | B1 Detune | `b1_detune` | 0 to 72 ct | 18.7272 ct | Yes |
| 2109 | B1 Blend | `b1_blend` | 0 to 100% | 69% | Yes |
| 2110 | B1 Width | `b1_width` | 0 to 100% | 89% | Yes |
| 2111 | B1 Pan | `b1_pan` | -100 to 100% | 0% | Yes |
| 2112 | B1 Level | `b1_level` | 0 to 100% | 39% | Yes |
| 2113 | B1 Phase | `b1_phase` | Drift to Reset (2 values) | Drift | Yes |
| 2114 | B2 Power | `b2_power` | Off to On (2 values) | Off | Yes |
| 2115 | B2 Waveform | `b2_waveform` | Sine to Pink (6 values) | Saw | Yes |
| 2116 | B2 Voices | `b2_voices` | 1 to 9 (9 values) | 5 | Yes |
| 2117 | B2 Semitones | `b2_semitones` | -36 to 36 (73 values) | 0 | Yes |
| 2118 | B2 Fine | `b2_fine` | -50 to 50 ct | 0 ct | Yes |
| 2119 | B2 Detune | `b2_detune` | 0 to 72 ct | 18.7272 ct | Yes |
| 2120 | B2 Blend | `b2_blend` | 0 to 100% | 69% | Yes |
| 2121 | B2 Width | `b2_width` | 0 to 100% | 89% | Yes |
| 2122 | B2 Pan | `b2_pan` | -100 to 100% | 0% | Yes |
| 2123 | B2 Level | `b2_level` | 0 to 100% | 39% | Yes |
| 2124 | B2 Phase | `b2_phase` | Drift to Reset (2 values) | Drift | Yes |
| 2125 | Filter Type | `filter_type` | LP 24 to Notch 12 (7 values) | LP 24 | Yes |
| 2126 | Cutoff | `cutoff` | 20 to 20000 Hz | 5023.772 Hz | Yes |
| 2127 | Resonance | `resonance` | 0 to 100% | 19% | Yes |
| 2128 | Drive | `drive` | 0 to 100% | 14% | Yes |
| 2129 | Filter Env Amount | `filter_env_amount` | 0 to 100% | 21% | Yes |
| 2130 | Key Track | `key_track` | 0 to 100% | 28% | Yes |
| 2131 | Amp Attack | `amp_attack` | 1 to 8192 ms | 5.063 ms | Yes |
| 2132 | Amp Decay | `amp_decay` | 1 to 8192 ms | 266.8713 ms | Yes |
| 2133 | Amp Sustain | `amp_sustain` | 0 to 100% | 85% | Yes |
| 2134 | Amp Release | `amp_release` | 1 to 8192 ms | 292.0354 ms | Yes |
| 2135 | Filter Attack | `filter_attack` | 1 to 8192 ms | 2.9485 ms | Yes |
| 2136 | Filter Decay | `filter_decay` | 1 to 8192 ms | 266.8713 ms | Yes |
| 2137 | Filter Sustain | `filter_sustain` | 0 to 100% | 28% | Yes |
| 2138 | Filter Release | `filter_release` | 1 to 8192 ms | 266.8713 ms | Yes |
| 2139 | B Filter Type | `b_filter_type` | LP 24 to Notch 12 (7 values) | LP 24 | Yes |
| 2140 | B Cutoff | `b_cutoff` | 20 to 20000 Hz | 1663.5273 Hz | Yes |
| 2141 | B Resonance | `b_resonance` | 0 to 100% | 19% | Yes |
| 2142 | B Drive | `b_drive` | 0 to 100% | 14% | Yes |
| 2143 | B Filter Env Amount | `b_filter_env_amount` | 0 to 100% | 21% | Yes |
| 2144 | B Key Track | `b_key_track` | 0 to 100% | 28% | Yes |
| 2145 | B Amp Attack | `b_amp_attack` | 1 to 8192 ms | 5.063 ms | Yes |
| 2146 | B Amp Decay | `b_amp_decay` | 1 to 8192 ms | 266.8713 ms | Yes |
| 2147 | B Amp Sustain | `b_amp_sustain` | 0 to 100% | 85% | Yes |
| 2148 | B Amp Release | `b_amp_release` | 1 to 8192 ms | 292.0354 ms | Yes |
| 2149 | B Filter Attack | `b_filter_attack` | 1 to 8192 ms | 2.9485 ms | Yes |
| 2150 | B Filter Decay | `b_filter_decay` | 1 to 8192 ms | 266.8713 ms | Yes |
| 2151 | B Filter Sustain | `b_filter_sustain` | 0 to 100% | 28% | Yes |
| 2152 | B Filter Release | `b_filter_release` | 1 to 8192 ms | 266.8713 ms | Yes |
| 2153 | LFO 1 Shape | `lfo_1_shape` | Sine to Random (5 values) | Sine | Yes |
| 2154 | LFO 1 Rate | `lfo_1_rate` | 0.05 to 25.6 Hz | 5.0563 Hz | Yes |
| 2155 | LFO 1 Depth | `lfo_1_depth` | 0 to 100% | 75% | Yes |
| 2156 | LFO 1 Sync | `lfo_1_sync` | Free to 2 bars (7 values) | Free | Yes |
| 2157 | LFO 2 Shape | `lfo_2_shape` | Sine to Random (5 values) | Sine | Yes |
| 2158 | LFO 2 Rate | `lfo_2_rate` | 0.05 to 25.6 Hz | 0.5028 Hz | Yes |
| 2159 | LFO 2 Depth | `lfo_2_depth` | 0 to 100% | 75% | Yes |
| 2160 | LFO 2 Sync | `lfo_2_sync` | Free to 2 bars (7 values) | Free | Yes |
| 2161 | Mod 1 Source | `mod_1_source` | Off to Volume CC7 (40 values) | Wheel | Yes |
| 2162 | Mod 1 Target | `mod_1_target` | Cutoff to B FM Depth (142 values) | Vibrato | Yes |
| 2163 | Mod 1 Depth | `mod_1_depth` | -100 to 100% | 52% | Yes |
| 2164 | Mod 2 Source | `mod_2_source` | Off to Volume CC7 (40 values) | Off | Yes |
| 2165 | Mod 2 Target | `mod_2_target` | Cutoff to B FM Depth (142 values) | Cutoff | Yes |
| 2166 | Mod 2 Depth | `mod_2_depth` | -100 to 100% | 0% | Yes |
| 2167 | Mod 3 Source | `mod_3_source` | Off to Volume CC7 (40 values) | Off | Yes |
| 2168 | Mod 3 Target | `mod_3_target` | Cutoff to B FM Depth (142 values) | Cutoff | Yes |
| 2169 | Mod 3 Depth | `mod_3_depth` | -100 to 100% | 0% | Yes |
| 2170 | Mod 4 Source | `mod_4_source` | Off to Volume CC7 (40 values) | Off | Yes |
| 2171 | Mod 4 Target | `mod_4_target` | Cutoff to B FM Depth (142 values) | Cutoff | Yes |
| 2172 | Mod 4 Depth | `mod_4_depth` | -100 to 100% | 0% | Yes |
| 2173 | Mod 5 Source | `mod_5_source` | Off to Volume CC7 (40 values) | Off | Yes |
| 2174 | Mod 5 Target | `mod_5_target` | Cutoff to B FM Depth (142 values) | Cutoff | Yes |
| 2175 | Mod 5 Depth | `mod_5_depth` | -100 to 100% | 0% | Yes |
| 2176 | Mod 6 Source | `mod_6_source` | Off to Volume CC7 (40 values) | Off | Yes |
| 2177 | Mod 6 Target | `mod_6_target` | Cutoff to B FM Depth (142 values) | Cutoff | Yes |
| 2178 | Mod 6 Depth | `mod_6_depth` | -100 to 100% | 0% | Yes |
| 2179 | Master | `master` | -48 to 6 dB | -5 dB | Yes |
| 2180 | Voice Mode | `voice_mode` | Poly to Legato (3 values) | Poly | Yes |
| 2181 | Glide | `glide` | 1 to 8192 ms | 30.6965 ms | Yes |
| 2182 | Pitch Wheel | `pitch_wheel` | -100 to 100% | 0% | Yes |
| 2183 | Mod Wheel | `mod_wheel` | 0 to 100% | 0% | Yes |
| 2184 | Pitch Bend Range | `pitch_bend_range` | 1 to 24 (24 values) | 2 | Yes |
| 2185 | Velocity Sensitivity | `velocity_sensitivity` | 0 to 100% | 55% | Yes |
| 2186 | Polyphony | `polyphony` | 1 to 16 (16 values) | 16 | Yes |
| 2187 | Arpeggiator | `arpeggiator` | Off to Chord (6 values) | Off | Yes |
| 2188 | Arp Rate | `arp_rate` | 1/32 to 1/2 (8 values) | 1/16 | Yes |
| 2189 | Note Gate | `note_gate` | 0 to 100% | 68% | Yes |
| 2190 | Octaves | `octaves` | 1 to 4 (4 values) | 1 | Yes |
| 2191 | Pattern Length | `pattern_length` | 1 to 16 (16 values) | 16 | Yes |
| 2192 | Trance Gate | `trance_gate` | 0 to 100% | 0% | Yes |
| 2193 | Internal Tempo | `internal_tempo` | 40 to 240 BPM | 138 BPM | Yes |
| 2194 | Saturation | `saturation` | 0 to 100% | 0% | Yes |
| 2195 | Distortion Tone | `distortion_tone` | 0 to 100% | 62% | Yes |
| 2196 | Phaser | `phaser` | 0 to 100% | 0% | Yes |
| 2197 | Phaser Rate | `phaser_rate` | 0.05 to 25.6 Hz | 0.3918 Hz | Yes |
| 2198 | Chorus | `chorus` | 0 to 100% | 13% | Yes |
| 2199 | Chorus Rate | `chorus_rate` | 0.05 to 25.6 Hz | 0.3458 Hz | Yes |
| 2200 | Bass | `bass` | -12 to 12 dB | 0 dB | Yes |
| 2201 | Treble | `treble` | -12 to 12 dB | 1 dB | Yes |
| 2202 | Delay | `delay` | 0 to 100% | 19% | Yes |
| 2203 | Delay Time | `delay_time` | 1/32 to 1/2 (8 values) | 1/8 D | Yes |
| 2204 | Feedback | `feedback` | 0 to 92% | 39% | Yes |
| 2205 | Delay Damping | `delay_damping` | 0 to 100% | 33% | Yes |
| 2206 | Reverb | `reverb` | 0 to 100% | 21% | Yes |
| 2207 | Reverb Decay | `reverb_decay` | 0 to 100% | 62% | Yes |
| 2208 | Reverb Brightness | `reverb_brightness` | 0 to 100% | 63% | Yes |
| 2209 | Compression | `compression` | 0 to 100% | 12% | Yes |
| 2210 | Step 1 | `step_1` | 0 to 100% | 100% | Yes |
| 2211 | Step 2 | `step_2` | 0 to 100% | 55% | Yes |
| 2212 | Step 3 | `step_3` | 0 to 100% | 81% | Yes |
| 2213 | Step 4 | `step_4` | 0 to 100% | 55% | Yes |
| 2214 | Step 5 | `step_5` | 0 to 100% | 100% | Yes |
| 2215 | Step 6 | `step_6` | 0 to 100% | 55% | Yes |
| 2216 | Step 7 | `step_7` | 0 to 100% | 81% | Yes |
| 2217 | Step 8 | `step_8` | 0 to 100% | 55% | Yes |
| 2218 | Step 9 | `step_9` | 0 to 100% | 100% | Yes |
| 2219 | Step 10 | `step_10` | 0 to 100% | 55% | Yes |
| 2220 | Step 11 | `step_11` | 0 to 100% | 81% | Yes |
| 2221 | Step 12 | `step_12` | 0 to 100% | 55% | Yes |
| 2222 | Step 13 | `step_13` | 0 to 100% | 100% | Yes |
| 2223 | Step 14 | `step_14` | 0 to 100% | 55% | Yes |
| 2224 | Step 15 | `step_15` | 0 to 100% | 81% | Yes |
| 2225 | Step 16 | `step_16` | 0 to 100% | 55% | Yes |
| 2226 | Mod 7 Source | `mod_7_source` | Off to Volume CC7 (40 values) | Off | Yes |
| 2227 | Mod 7 Target | `mod_7_target` | Cutoff to B FM Depth (142 values) | Cutoff | Yes |
| 2228 | Mod 7 Depth | `mod_7_depth` | -100 to 100% | 0% | Yes |
| 2229 | Mod 8 Source | `mod_8_source` | Off to Volume CC7 (40 values) | Off | Yes |
| 2230 | Mod 8 Target | `mod_8_target` | Cutoff to B FM Depth (142 values) | Cutoff | Yes |
| 2231 | Mod 8 Depth | `mod_8_depth` | -100 to 100% | 0% | Yes |
| 2232 | Mod 9 Source | `mod_9_source` | Off to Volume CC7 (40 values) | Off | Yes |
| 2233 | Mod 9 Target | `mod_9_target` | Cutoff to B FM Depth (142 values) | Cutoff | Yes |
| 2234 | Mod 9 Depth | `mod_9_depth` | -100 to 100% | 0% | Yes |
| 2235 | Mod 10 Source | `mod_10_source` | Off to Volume CC7 (40 values) | Off | Yes |
| 2236 | Mod 10 Target | `mod_10_target` | Cutoff to B FM Depth (142 values) | Cutoff | Yes |
| 2237 | Mod 10 Depth | `mod_10_depth` | -100 to 100% | 0% | Yes |
| 2238 | Mod 11 Source | `mod_11_source` | Off to Volume CC7 (40 values) | Off | Yes |
| 2239 | Mod 11 Target | `mod_11_target` | Cutoff to B FM Depth (142 values) | Cutoff | Yes |
| 2240 | Mod 11 Depth | `mod_11_depth` | -100 to 100% | 0% | Yes |
| 2241 | Mod 12 Source | `mod_12_source` | Off to Volume CC7 (40 values) | Off | Yes |
| 2242 | Mod 12 Target | `mod_12_target` | Cutoff to B FM Depth (142 values) | Cutoff | Yes |
| 2243 | Mod 12 Depth | `mod_12_depth` | -100 to 100% | 0% | Yes |
| 2244 | Mod 13 Source | `mod_13_source` | Off to Volume CC7 (40 values) | Off | Yes |
| 2245 | Mod 13 Target | `mod_13_target` | Cutoff to B FM Depth (142 values) | Cutoff | Yes |
| 2246 | Mod 13 Depth | `mod_13_depth` | -100 to 100% | 0% | Yes |
| 2247 | Mod 14 Source | `mod_14_source` | Off to Volume CC7 (40 values) | Off | Yes |
| 2248 | Mod 14 Target | `mod_14_target` | Cutoff to B FM Depth (142 values) | Cutoff | Yes |
| 2249 | Mod 14 Depth | `mod_14_depth` | -100 to 100% | 0% | Yes |
| 2250 | Mod 15 Source | `mod_15_source` | Off to Volume CC7 (40 values) | Off | Yes |
| 2251 | Mod 15 Target | `mod_15_target` | Cutoff to B FM Depth (142 values) | Cutoff | Yes |
| 2252 | Mod 15 Depth | `mod_15_depth` | -100 to 100% | 0% | Yes |
| 2253 | Mod 16 Source | `mod_16_source` | Off to Volume CC7 (40 values) | Off | Yes |
| 2254 | Mod 16 Target | `mod_16_target` | Cutoff to B FM Depth (142 values) | Cutoff | Yes |
| 2255 | Mod 16 Depth | `mod_16_depth` | -100 to 100% | 0% | Yes |
| 2256 | Macro 1 | `macro_1` | 0 to 100% | 0% | Yes |
| 2257 | Macro 2 | `macro_2` | 0 to 100% | 0% | Yes |
| 2258 | Macro 3 | `macro_3` | 0 to 100% | 0% | Yes |
| 2259 | Macro 4 | `macro_4` | 0 to 100% | 0% | Yes |
| 2260 | Delay Scale | `delay_scale` | 1/8x to 8x (7 values) | 1x | Yes |
| 2261 | Delay Pattern | `delay_pattern` | Ping Pong to Rush (13 values) | Ping Pong | Yes |
| 2262 | Delay Swing | `delay_swing` | 0 to 100% | 0% | Yes |
| 2263 | Filter Routing | `filter_routing` | Split to Serial (3 values) | Split | Yes |
| 2264 | Filter Balance | `filter_balance` | -100 to 100% | 0% | Yes |
| 2265 | Reverb Pre-Delay | `reverb_pre-delay` | 0 to 120 ms | 0 ms | Yes |
| 2266 | LFO 1 Mode | `lfo_1_mode` | Free to Retrig (2 values) | Free | Yes |
| 2267 | LFO 2 Mode | `lfo_2_mode` | Free to Retrig (2 values) | Free | Yes |
| 2268 | A FM Depth | `a_fm_depth` | 0 to 100% | 0% | Yes |
| 2269 | B FM Depth | `b_fm_depth` | 0 to 100% | 0% | Yes |

</details>

### MIDI

All 16 channels share the patch. Each channel has independent controller values.

| Message | Channel | Behaviour |
| --- | --- | --- |
| Note on and off | 1–16 | Play and release voices or drive the arpeggiator. |
| CC1 | 1–16 | Mod wheel. On **First Light** it adds vibrato and detune. |
| CC2, 4, 7, 10, 11, 74 | 1–16 | Breath, foot, volume, pan, expression and timbre are modulation sources. |
| CC16–19 | 1–16 | Control M1–M4 respectively. The higher of the patch and incoming values wins, as for CC1. |
| CC64 | 1–16 | Sustain pedal. Also available as a modulation source. |
| CC121 | 1–16 | Reset live controller offsets. |
| Pitch bend | 1–16 | Bend up or down by 2 semitones by default. The range is adjustable from 1 to 24. |
| Channel and poly pressure | 1–16 | Modulate the whole channel or individual keys. |

### Presets and state

Click the program name to browse by category. The arrows follow bank order. The [program menu](docs/screenshots/programs.png) groups related sounds.
An asterisk marks an edited patch. **Init** resets the patch. Use **Copy Patch** and **Paste Patch** to move sounds between instances. **Save User** writes an `.awakth` file
to the user preset folder. The host also saves the edited sound with the
session. Existing patches keep their macro assignments.

<details>
<summary>All 47 factory programs</summary>

The index is the zero-based bank position. The menu groups programs by type.

| Index | Program | Type |
| ---: | --- | --- |
| 0 | First Light | Lead |
| 1 | Northern Line | Lead |
| 2 | Overcurrent | Hard lead |
| 3 | Afterimage | Pluck |
| 4 | Ice Bell | Pluck |
| 5 | Slipstream | Arp |
| 6 | Polar Drift | Pad |
| 7 | Night Ferry | Gate |
| 8 | Breakdown Supersaw | Pad |
| 9 | Glass Shimmer | Pad |
| 10 | Filter Sweep | Pad |
| 11 | Dark Saws | Pad |
| 12 | Vowel Choir | Pad |
| 13 | Sidechain Pump | Pad |
| 14 | Vesper | Keys |
| 15 | Wide Awake | Dry stack |
| 16 | Init Saw | Utility |
| 17 | Square Pluck | Bass |
| 18 | Rolling 16ths | Bass |
| 19 | Resonant 16ths | Bass |
| 20 | Pitch Drop Pluck | Bass |
| 21 | Offbeat 8ths | Bass |
| 22 | Resonant Offbeat | Bass |
| 23 | Mid Layer | Bass |
| 24 | Resonant Mid | Bass |
| 25 | Supersaw Bass | Bass |
| 26 | Detuned Reese | Bass |
| 27 | Clean Sub | Bass |
| 28 | Acid Slide | Bass |
| 29 | Arp Roller | Arp bass |
| 30 | Octave Roller | Arp bass |
| 31 | Triplet Roller | Arp bass |
| 32 | Arp Offbeat | Arp bass |
| 33 | Acid Sequence | Arp bass |
| 34 | Gated Reese | Gate bass |
| 35 | Pumping Supersaw | Gate bass |
| 36 | First Light Tight | Lead |
| 37 | Afterimage Short | Pluck |
| 38 | Polar Drift Fast | Pad |
| 39 | Glide Square | Lead |
| 40 | Chord Stab | Stab |
| 41 | Climbing Arp | Arp |
| 42 | Gated Supersaw | Gate |
| 43 | Noise Riser | FX |
| 44 | Hyperion Uplifter | FX |
| 45 | Gravity Downlifter | FX |
| 46 | Psychedelic Morph | FX |

</details>

<details>
<summary>Programs to try and how to play them</summary>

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

</details>

### DSP

Each of the four oscillators supports up to nine unison voices. Detuned pairs
spread to opposite sides. Saw and pulse waves use PolyBLEP at their edges.
Continuous controls are smoothed every eight samples and MIDI events take
effect at their sample positions.

| Routing | What reaches the output with Balance centred |
| --- | --- |
| Split | Layer A passes through filter A and layer B passes through filter B. |
| Parallel | Both layers feed both filters. The two outputs mix equally. |
| Serial | Both layers pass through filter A and then filter B. |

**Modulation example.** On **First Light**, assign **LFO 2** to **A1 Pan**
in row 3 with an amount of 0%. In row 4, assign **Macro 2** to **Mod 3 Depth**
at +65%. Sync LFO 2 to one bar. Hold a chord and turn M2 to add a slow pan
movement alongside the existing detune. The matrix has 16 routes, 39 sources
and 142 destinations counting each scope separately.

For more examples, see the [modulation guide](docs/modulation.md).

### Sources

| Source | What it documents |
| --- | --- |
| [Adam Szabo, *How to Emulate the Super Saw* (2010)](https://adamszabo.com/internet/adam_szabo_how_to_emulate_the_super_saw.pdf) | Measurements of the Roland Super Saw, including detuning and the balance of the centre and side voices. |
| [Timoney, Lazzarini, Kleimola and Välimäki, *Examining the Oscillator Waveform Animation Effect* (2014)](https://www.dafx.de/paper-archive/2014/dafx14_joseph_timoney_examining_the_oscillator_.pdf) | Analysis of closely detuned oscillators and the resulting unison sound. |
| [Awakth design research](docs/research/README.md) | Comparisons with Sylenth1, Spire and Nexus 2 that informed the layers, filters and gate. |
| [Awakth parameter export](docs/parameters.csv) and [factory bank](dsp/Programs.hpp) | The automation IDs, ranges, defaults and program order reproduced above. |
| [Modulation guide](docs/modulation.md) | Controller behaviour, routing examples and compatibility with earlier patches. |

## Credits

- [DPF](https://github.com/DISTRHO/DPF) by Filipe Coelho, including pugl, NanoVG and RtAudio. See the [DPF licence](tools/DPF-LICENSE).
- The macOS patches for pugl and RtAudio come from [NineOhNine](tools/NineOhNine-LICENSE).
- [Audiowide](assets/Audiowide-OFL.txt) and [Chakra Petch](assets/ChakraPetch-OFL.txt) use the SIL Open Font License 1.1.
