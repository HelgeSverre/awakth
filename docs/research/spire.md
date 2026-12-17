# Spire research report

## Overview 🟢

[Spire](https://reveal-sound.com/downloads/manuals/Spire_Manual_ENG.pdf) is a polyphonic virtual synthesizer organised as four identical oscillator lanes, a shared two-filter stage, flexible modulation, a performance arpeggiator and an integrated FX chain. The current public manual is the source for this report.

## Terms and structure 🟢

| Spire term | Generic concept | Awakth implication |
| --- | --- | --- |
| `detune` | pitch distance across a unison group | Keep a dedicated, bipolar-width control in cents. |
| `density` | distribution pattern of those detunings | Implement an original `Shape` curve that selects even through clustered distributions. |
| `wide` | stereo distribution for unison voices | Offer width after mono compatibility has been established. |
| oscillator `ANA` | free-running or randomised phase behaviour | Name the user-facing control around attack character rather than copying the term. |
| `filter input` | per-oscillator send balance into two filters | The control makes dual-filter routing audible and explainable. |
| `PAR` / `LINK` | filter topology and coupled cutoff | Reserve parallel/serial routing for a later advanced panel. |

Spire has four independently configured oscillator lanes and lets each oscillator have up to nine unison voices, detune, density and interval/octave distributions. Its manual explicitly gives seven voices with maximum density as a supersaw recipe. [Official manual, oscillator and unison sections](https://reveal-sound.com/downloads/manuals/Spire_Manual_ENG.pdf#page=9)

## Signal path 🟢

```text
MIDI voice
  -> up to four oscillator lanes, each with wave/mode, pitch, phase and unison
  -> oscillator gain and per-lane filter send
  -> Filter 1 / Filter 2 in serial or parallel, with balance
  -> shaper, phaser, chorus, delay and reverb
  -> compressor / EQ / output
```

The manual documents independently selectable filter modes, serial or parallel routing, filter balance, cutoff linking and key tracking. It also documents a five-effect chain, including a pre-shaper phase option, plus a final compressor/EQ section. [Filters](https://reveal-sound.com/downloads/manuals/Spire_Manual_ENG.pdf#page=14) and [FX](https://reveal-sound.com/downloads/manuals/Spire_Manual_ENG.pdf#page=25)

The four oscillator modes disclosed in the manual include Classic, Noise, FM, AMSync and SawPWM, with waveform mixing and phase controls. [Oscillator modes](https://reveal-sound.com/downloads/manuals/Spire_Manual_ENG.pdf#page=10) 🟢

### Awakth recommendation 🟡

Start with two oscillator layers plus a noise layer. Per layer, expose `Voices`, `Spread`, `Shape`, `Stereo`, `Phase`, octave and level. Feed a single 24 dB low-pass filter with a visibly labelled drive stage, then a transparent, fixed-order chorus, tempo delay and reverb chain. This fulfils the wide-stack use case while retaining a signal path that can be read at a glance. Add a dual-filter topology after the core voice and latency behavior are verified.

## Modulation and performance 🟢

Spire provides four envelopes, four LFOs, two steppers, a paged modulation matrix and four macros. Envelope 1 is assigned to oscillator amplitude by default. The matrix shows two source selectors and four destination amount controls per slot, while its direct drag assignment begins from a selected parameter. [Modulators and matrix](https://reveal-sound.com/downloads/manuals/Spire_Manual_ENG.pdf#page=17)

The arpeggiator provides ordered, random, directional, step and chord modes, tempo division, gate, swing, octave range, per-step velocity and a loop endpoint. [Arpeggiator](https://reveal-sound.com/downloads/manuals/Spire_Manual_ENG.pdf#page=29) Poly, mono and legato variants are user-selectable, alongside a polyphony count and MIDI Learn. [Voice modes](https://reveal-sound.com/downloads/manuals/Spire_Manual_ENG.pdf#page=8)

### Awakth recommendation 🟡

Place four named performance macros across the top of the main editor, with targets shown in a small assignment list. Implement amp and filter envelopes, two sync-capable LFOs, velocity, mod wheel and macros first. The initial arp should have directional modes, rate, gate, swing, octaves and a 16-step velocity strip. A general matrix can follow once the visual editor supports clear source-to-target feedback.

## Workflows and UI observations 🟢

The complete Spire editor exposes the oscillator, unison, filter, mixer, FX, modulation, arp and output areas at once. Oscillator and modulator pages use copy/paste controls. The preset manager supports folders, author, tags, favourites, search, history, import/export and stored preset notes. [Preset manager](https://reveal-sound.com/downloads/manuals/Spire_Manual_ENG.pdf#page=3)

The layout gives directly audible supersaw controls a central place. The downside is density. Four oscillator tabs, complex filter types and five matrix pages require instruction and substantial scanning. This is an inference from the documented control surface. 🟡

### Awakth recommendation 🟡

Awakth should use a deliberately different visual system and a single-page hierarchy. Give the first row to patch browsing, macros and voice mode. Put layers on the left, filter and envelopes in the centre, then effects and output at the right. Keep secondary pages for modulation routing and arp editing. Use a browser with tags, favourites and search at launch. Defer bank import/export and metadata editing until preset serialization exists.

## Strengths and limitations

### Strengths 🟢

- Each oscillator can form its own broad unison stack, and can independently choose a filter send and stereo width. [Unison and mix](https://reveal-sound.com/downloads/manuals/Spire_Manual_ENG.pdf#page=12)
- Serial/parallel dual filters turn layering into an explicit routing choice. [Filter routing](https://reveal-sound.com/downloads/manuals/Spire_Manual_ENG.pdf#page=14)
- The arp combines conventional held-note patterns with step-driven patterns and velocity interaction. [Arpeggiator](https://reveal-sound.com/downloads/manuals/Spire_Manual_ENG.pdf#page=29)

### Limitations relevant to Awakth 🟡

- The documented maximum can produce 36 oscillator partials before effects for one played note. At a 16-note polyphony setting, it would imply 576 oscillator partials. That makes explicit voice limits, gain compensation and quality modes important for Awakth.
- The manual documents an 8x oversampling switch for the shaper. Awakth should make quality behavior predictable at the patch or global level and should report any latency to the host.
- The matrix supports depth, though its paged table is less immediate than showing the most important assignments beside their targets. This is a UI design assessment, based on the manual screenshots and described pages.

## Design takeaways for Awakth

1. Make the supersaw voice stack the primary instrument. Start every new patch with one wide, gain-compensated layer that is playable without configuration.
2. Keep `Voices`, detune, distribution shape, phase behavior and stereo width adjacent. These controls jointly determine the stack character.
3. Expose one obvious route through oscillator, filter, amp and effects. Add advanced routing in a separate panel once the sound engine is stable.
4. Preserve musical control at the surface through macros, performance wheels, a short arp panel and predictable velocity response.
5. Copy the principles of immediate feedback, selectable quality and strong preset browsing. Do not copy names, layout, artwork or graphics.

## Sources

- [Reveal Sound Spire user manual, current English edition](https://reveal-sound.com/downloads/manuals/Spire_Manual_ENG.pdf)
- [Reveal Sound product page](https://www.reveal-sound.com/)
