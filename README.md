# Awakth

A stereo VST3 synthesizer for trance leads, plucks and pads. The default **First Light** program starts with seven saws and a dotted-eighth echo.

![Awakth's main editor](docs/screenshots/synth.png)

## Play it

Run `just ui` and play with the computer keyboard while the standalone window has focus. Hold **A D G** together for a C major chord. The piano lights up as you play.

| Keys | Action |
| --- | --- |
| A S D F G H J K L ; | White keys from C4 to E5. Ø also plays the last note on a Norwegian keyboard. |
| W E T Y U O P | Black keys from C♯4 to D♯5 |
| Z / X | Shift down or up one octave. Held notes keep their original pitch until released. |
| Esc | Release the computer keys and close the open menu |

Switching windows releases the computer keys. The VST3 leaves typing shortcuts to the DAW. Both versions accept MIDI and let you click or drag across the on-screen keyboard.

Click the program name for the 44 factory patches. The first column holds leads, plucks, pads and keys. The second holds playable basses. The third holds arpeggiated and gated basses followed by three shorter variations. The fourth holds **Glide Square**, a portamento lead with aftertouch vibrato, **Chord Stab**, **Climbing Arp**, which climbs three octaves from a held chord, **Gated Supersaw** and **Noise Riser**. Hold one note on Noise Riser for a four-bar rise at 138 BPM.

Try **Afterimage** for a short pluck, **Northern Line** for layered octaves, **Overcurrent** for a gliding lead and **Night Ferry** for a rhythmic gate. The pads range from **Polar Drift** and **Breakdown Supersaw** to **Vowel Choir** and **Sidechain Pump**, which pumps on quarter notes.

The trance basses are named for the line they suit. **Rolling 16ths**, **Resonant 16ths** and **Pitch Drop Pluck** suit rolling lines. **Offbeat 8ths** and **Resonant Offbeat** suit offbeat eighths. **Mid Layer** has no sub of its own, so play it over **Clean Sub**. **Resonant Mid** keeps its resonant peak on the same harmonic across the keyboard. **Supersaw Bass** and **Detuned Reese** suit sustained notes. **Acid Slide** slides between overlapping notes.

Hold a note on **Arp Roller**, **Octave Roller**, **Triplet Roller** or **Arp Offbeat** and the arpeggiator plays the line, leaving the downbeat free for the kick. Hold a chord on **Acid Sequence** for an accented acid line. **Gated Reese** chops a held note in sixteenths and **Pumping Supersaw** ducks it on every beat, both through the trance gate. Every bass except the two acid patches sounds an octave below the played key.

**Init Saw** isolates one dry saw. The arrows step through patches and an asterisk marks a change. The host saves the edited sound in its session. There is no separate user patch librarian.

For faster phrases, try **First Light Tight** with a 120 ms release, **Afterimage Short** with a 160 ms decay and **Polar Drift Fast** with a 380 ms attack on both layers. [Compare them with the originals](output/ADSR.html) or read the [envelope measurements](docs/research/adsr.md).

### Shape the stack

Click **A1**, **A2**, **B1** or **B2** to turn that oscillator on or off. Each row has its own waveform buttons, voice count, tuning, pan and four knobs. **Drift** varies the starting phases. Click it to switch to **Reset** for repeatable attacks.

**Detune** sets the outer pair’s offset in cents. **Blend** balances the outer voices against the center. **Width** pans the pairs across the stereo field. With even voice counts the innermost pair forms the center.

- **Filter A** processes A1 and A2. **Filter B** processes B1 and B2. Switch filters using A and B in the filter panel. **Env** sets the filter envelope depth and **Track** sets key tracking.
- [**Link**](docs/screenshots/linked.png) moves both filters from their current settings. Dragging a knob preserves the difference in control positions until a parameter reaches its limit. Selecting a filter type applies it to both. The header shows both values as you edit. Link is local to the open editor. Host automation, preset recall and the four envelopes stay independent.
- **Envelopes** show the four stages as straight lines. Drag attack, decay and release horizontally and sustain vertically. Drag the values below for finer edits. Time is logarithmic, with a minimum gap between handles. The synth uses exponential decay and release even though the diagram uses straight lines.
- **LFO 1** and **LFO 2** sit below the filter. Pick a waveform and use Free for a rate in Hz or select a tempo division. The Rate knob adjusts the active setting. Assign destinations in [Modulation](docs/screenshots/matrix.png).

Drag knobs and values up or right to increase them. Hold Shift for finer movement, scroll to adjust or use the arrow keys on the last selected control. Double-click a knob or an envelope handle to reset it.

**[Double-click an envelope value](docs/screenshots/entry.png)** to type an exact time in milliseconds (1–8192) or a sustain percentage (0–100). Either a point or a comma works as the decimal separator. Enter applies the value. Esc or clicking away cancels it. While typing, you can release notes already playing on the computer keyboard. Hover or drag for a more precise readout in the header.

### Sequence a pattern

The sequencer stays above the keyboard on every page. Hold a chord and click **Up**, **Down**, **Up + Down**, **Rand** or **Chord**. Paint the 16 bars to set step velocities. An empty bar skips a note. Click a step number to set the last step in the loop.

**Gate Time** sets the sounding fraction of each step. **Gate Mix** applies the same pattern to volume. Click **Off** to stop both the arp and the gate while retaining the step pattern. Raise Gate Mix with the arp off to pulse a held chord without restarting the envelopes. Try **Night Ferry** to hear this.

The clock starts with the first held note and follows host tempo when available. **Host BPM** shows the incoming tempo. The editable **BPM** field controls the internal clock when the host provides no tempo. The clock does not chase a DAW playhead.

### Motion and space

- [Modulation](docs/modulation.md) has 16 bipolar routes, 39 sources, 139 destinations and four performance macros. Choose one layer or oscillator directly in the [destination menu](docs/screenshots/destinations.png). Every factory patch gives the mod wheel a job. It adds vibrato on the leads, keys and choir, opens the filter on plucks, pads and basses, and widens the detune on stacks and the reese. On the sweep and acid patches it raises resonance. Wheel vibrato runs through LFO 1. The generic envelope sources follow their respective layers. Select an A or B envelope to control the other layer. Glide applies in Mono and Legato.
- [Effects](docs/screenshots/fx.png) runs saturation, phaser, chorus, two-band EQ, stereo ping-pong delay, reverb and compression in that order. For a dry patch set the amounts to zero and both EQ gains to 0 dB. The last stage rounds off output peaks.

## Build

The project uses C++17, CMake 3.20 or newer, Ninja, Git, just, uv and the native OpenGL build of [DPF](https://github.com/DISTRHO/DPF/tree/4238e1c7f0351bbe488d79f0899c540543ac7583). The first plugin build downloads DPF and its submodule. The build uses uv to run DPF's font embedding utility. The standalone and capture targets also need an audio backend. The tested platform is Apple Silicon macOS.

| Command | Result |
| --- | --- |
| `just build` | Builds the locally signed macOS bundle at `output/Awakth.vst3` |
| `just ui` | Starts the instrument from `build/bin/Awakth` |
| `just install` | Copies the bundle to the current user's macOS VST3 directory |
| `just test` | Runs the portable C++ tests with no plugin SDK or audio device |
| `just adsr` | Runs the [envelope timing audit](docs/research/adsr.md) and writes per-layer measurements to `output/adsr.csv` |
| `just demo` | Renders an original eight-bar pluck-to-lead passage and pad to `output/Awakth.wav` |
| `just screenshots` | Checks access to all 179 parameters and tests filter linking, envelope dragging, numeric entry, waveform selection, modulation menus and step painting. Captures the three pages, modulation menus, linked filters and an active edit using the native renderer and FFmpeg |
| `just validate 10` | Runs pluginval against the local VST3. Set `PLUGINVAL` for a custom executable |
| `just host-test` | Builds the sibling Rust host example and renders its Helgewave anthem through the VST3 |
| `just host-test nu-nrg` | Exercises the host's pluck-to-lead automation. The moon fixture also works |
| `just format` | Runs clang-format over the sources |

The host tests require Cargo and the [trance timeline example](../vst-host/vst3-host/examples/trance_timeline_demo.rs). Set `AWAKTH_HOST_DIR` if the host is elsewhere. Their WAV files include the host's processing. The standalone demo uses only Awakth. The host's channel-2 program and level controls are specific to its TestSynth. Awakth accepts all MIDI channels into one shared patch.

For an existing DPF checkout use `AWAKTH_CMAKE_FLAGS="-DAWAKTH_DPF_DIR=/absolute/path/to/DPF" just build`. That checkout stays untouched. The default fetched build applies the project's Pugl, RtAudio, MIDI mapping and tail reporting patches. Use the default build for those fixes.

## Engineering

```text
MIDI notes → held keys / arp → up to 16 voices
                               ├ A1 + A2 → filter A → amp A ┐
                               └ B1 + B2 → filter B → amp B ┘
                   → step gate → FX → low-band stereo control → compressor → master → stereo
```

Each note can drive up to 36 oscillator lanes. Saw and pulse edges use PolyBLEP correction. Detune pairs have mirrored offsets and alternate their stereo orientation. The engine smooths continuous controls at eight-sample intervals, dispatches MIDI at the event frame and prepares delay lines outside the render callback. The stereo filters use trapezoidal state-variable stages.

- [Parameter contract](dsp/Parameters.hpp) defines 179 automatable IDs, units and ranges. Keep the published order stable. Cutoff, envelope times, detune and LFO rates have nonlinear mappings from host values to editor units.
- [Factory sounds](dsp/Programs.hpp), [voice](dsp/Voice.hpp), [MIDI and clock](dsp/Engine.hpp), [rack](dsp/Effects.hpp) and [tail estimate](dsp/Tail.hpp) compile independently of DPF.
- [Processor](plugin/Processor.cpp) and [editor](plugin/Editor.cpp) adapt those controls to DPF. [Surface](plugin/Surface.hpp) draws the panel in NanoVG. The [concepts](docs/concepts/) are design studies. The plugin ships no generated interface bitmaps.
- [Research notes](docs/research/README.md) compare the commercial instruments and the local projects. They include source links, implementation decisions and open questions.

### Verification

The Apple Silicon build passed pluginval at strictness 10 and the [engine tests](tests/instrument_test.cpp) under AddressSanitizer and UndefinedBehaviorSanitizer. The tests exercise every preset at 44.1, 48 and 96 kHz, tuning, unison balance, high-note alias energy, mono compatibility, tempo delay, note lifetime, release tails, block boundaries and parameter extremes. The endpoint tests check finite output and bounded peaks. They do not grade the sound of a preset.

Both pluginval and the Rust host can log DPF shutdown warnings about processor and controller references. The pinned wrapper queues those components for cleanup at module unload. Validation and offline rendering complete successfully. The bundle is ad-hoc signed for local development. No distribution signing or notarization has been done.

### Credits

[DPF](tools/DPF-LICENSE) by Filipe Coelho. The standalone uses RtAudio by Gary P. Scavone. The macOS display and shutdown patches derive from Helge Sverre's [NineOhNine tooling](tools/NineOhNine-LICENSE). The [Audiowide](assets/Audiowide-OFL.txt) wordmark and [Chakra Petch](assets/ChakraPetch-OFL.txt) interface fonts are embedded under the SIL Open Font License.
