# Awakth envelope audit

17 December 2026 · 39 patches · 55 enabled layers · 110 envelopes

**The default sound and the 1 ms to 8.192 s range are unchanged.** The updated engine reached sustain on all 110 envelopes at each of five sample rates. In the sixteenth-note test, Rolling 16ths now frees a voice 15.7 ms after key-up. Previously it took 332 ms.

The initial audit covered 30 patches. The bank had grown to 36 by the time the fixes were applied. All 36 program names, categories, parameter values and indices were verified against the pre-change bank. The three variations occupy the last three slots.

## How the patches play

The comparison uses a sixteenth note at 138 BPM with a 68% gate. Each step lasts 108.70 ms, with 73.91 ms held and a 34.78 ms gap. The last column shows the previous note's amp envelope just before the next note, as a percentage of full scale. Unison, filter response, velocity and effects all affect the level heard in the mix.

| Layer A | Attack | Decay | Sustain | Release | Level at next step |
| --- | ---: | ---: | ---: | ---: | ---: |
| First Light | 5.1 ms | 267 ms | 85% | 292 ms | 34.4% |
| Northern Line | 5.1 ms | 267 ms | 100% | 292 ms | 38.6% |
| Afterimage | 5.1 ms | 267 ms | 12% | 99 ms | 2.2% |
| Rolling 16ths | 1.6 ms | 223 ms | 30% | 15 ms | 0% |
| Offbeat 8ths | 1.7 ms | 383 ms | 55% | 31 ms | 0% |
| Supersaw Bass | 2.5 ms | 549 ms | 100% | 91 ms | 4.6% |
| Polar Drift | 942 ms | 267 ms | 85% | 2.12 s | 6.9% |

Polar Drift only reaches 7.8% before this short note ends. Its low residual level comes from the slow attack. Judge it on held chords. The short-note experiment also excludes mono voice replacement, legato, arp retriggers, the trance gate and the effects rack.

### Three new variations

The local [listening comparison](../../output/ADSR.html) has three synchronized A/B pairs. Use Space for transport and A or B to switch takes. The factory patches stay intact. Both versions use the same MIDI, effect settings and output gain within each pair. A shorter note can sound quieter. The takes preserve that difference.

- **First Light Tight** shortens the amp release to 120 ms. For a busy melody, the previous envelope falls to 8.8% by the next sixteenth. The delay stays the same.
- **Afterimage Short** trims the amp decay from 267 ms to 160 ms. The filter keeps its 130 ms decay and 4% sustain.
- **Polar Drift Fast** uses a 380 ms amp attack on both layers for one-bar chords. The notes then reach full level in the first beat while the 1.77 s filter attack keeps opening.

## What the numbers mean

[Parameters](../../dsp/Parameters.hpp) maps normalized time to milliseconds as `2^(13x)`. The center is 90.5 ms. Across enabled layers, amp attack ranges from 1.57 to 942 ms and release from 14.93 ms to 2.54 s. Filter attack reaches 2.78 s and decay reaches 3.33 s. The bank fits comfortably. Keeping the mapping also protects saved automation. The [Sylenth1 manual](https://www.lennardigital.com/files/Sylenth1Manual.pdf#page=18) flags the click risk of instantaneous amplitude transitions. I would keep the short ramp at minimum.

[Voice](../../dsp/Voice.hpp) ramps up linearly, then closes the remaining gap to sustain exponentially. After one displayed decay time it has covered about 99.33% of the gap. During release, one displayed interval reduces the note-off level by about 69.5 dB. The voice has an absolute silence threshold of 0.0001. Releasing a quiet note can therefore finish sooner. The straight-line display is schematic.

Envelope controls use different conventions across synths. [EarLevel](https://www.earlevel.com/main/2013/06/02/envelope-generators-adsr-part-2/) explains fixed-rate and fixed-duration alternatives. [Ableton Analog](https://www.ableton.com/en/manual/live-instrument-reference/) offers linear and exponential shapes. To compare our [trance host patches](../../../vst-host/vst3-host/examples/trance_timeline_gui.rs) with Awakth, use the same endpoints in the [host’s envelope code](../../../vst-host/test-plugin/src/lib.rs).

| Comparison | Awakth | Trance host |
| --- | ---: | ---: |
| First Light vs Supersaw Lead, release to −60 dB relative to key-up | 252 ms | 256 ms |
| Afterimage vs Trance Pluck, release to −60 dB | 86 ms | 103 ms |
| Same plucks, amp decay through 95% of the gap | 160 ms | 95 ms |
| Same plucks, filter decay through 95% of the gap | 78 ms | 82 ms |

These are theoretical times before the silence threshold. Multiply nominal release by `ln(1000)/8` for Awakth and `ln(1000)/3` for the host. Multiply nominal decay by `ln(20)/5` and `ln(20)/3` respectively. At 100% sustain, decay has no gap to cover. This applies to 20 of the 55 amp envelopes.

## Engineering findings

### 1. Sustain automation now tracks consistently

When a floating-point increment becomes too small to change the stored level, the decay can remain just outside its transition threshold. It then keeps applying the slower decay coefficient to later sustain edits. Note-off still works. The level difference is small at rest and can be substantial during automation.

The first two measurement columns describe the original 86 envelopes. The stall count includes envelopes still in decay with an unchanged value after the attack plus two decay times. The last columns use a separate test. Hold the default amp envelope for one second, change sustain from 85% to 40%, then read the level 20 ms later with the engine's control smoothing.

| Sample rate | Stalled before | Max attack before | Level before | Level now |
| ---: | ---: | ---: | ---: | ---: |
| 44.1 kHz | 14 | 8.227 s | 40.29% | 40.29% |
| 48 kHz | 14 | 8.167 s | 40.30% | 40.30% |
| 96 kHz | 25 | 8.244 s | 73.40% | 40.30% |
| 192 kHz | 53 | 8.094 s | 73.43% | 40.30% |
| 384 kHz | 54 | 8.416 s | 73.45% | 40.30% |

An independent audio check used the engine with a dry reset sine at A4, filter bypass and the same sustain edit. RMS over the 50 ms after the edit relative to the preceding 50 ms fell 5.65 dB at 48 kHz and 1.47 dB at 96 kHz. With double-precision state and coefficients computed with `expm1`, the drops are 5.65 and 5.64 dB. The maximum attack was within one sample of 8.192 s at all five rates. The engine caches coefficients until a time control or the sample rate changes.

The 16-note, 36-lane stress test took 97–134 ms per audio second before the change and 98–140 ms afterward. These ranges cover three runs on the same machine. The timings vary too much to claim a speed difference.

### 2. Disabled layers no longer delay voice reuse

Previously both amp envelopes had to finish. In 12 of the original 30 patches the inactive layer extended voice allocation by more than 10 ms in the sixteenth-note test. Rolling 16ths reached silence 15.7 ms after key-up but the voice stayed allocated for 332.0 ms. Afterimage took 101.5 ms and stayed allocated for 332.0 ms. Voices are still stealable. Effects can ring independently.

The engine now retires a released voice when all enabled amp envelopes and the short voice-stealing fade have ended. Rolling 16ths and Afterimage release their voices at 15.7 and 101.5 ms respectively. While a voice is alive, both layers keep advancing so that enabling one mid-note preserves its timing. The [host tail estimate](../../dsp/Tail.hpp) uses the longest enabled release and still allows time for smoothing and effects.

### 3. Finer controls and exact entry

- At the default size, moving a [time handle](../../plugin/Layout.hpp) one pixel right adds 5.8% to the time, down from 25.3%. Dragging the readout adds 2.9% per pixel. Shift reduces each movement to a tenth.
- Rolling 16ths, Offbeat 8ths and Clean Sub now show 1.6, 1.7 and 2.5 ms. The header provides hundredths of a millisecond. [Double-click a readout](../screenshots/entry.png) for numeric entry. Double-click a handle to reset.
- Hover hints explain flat decay at 100% sustain, filter bypass and zero filter depth. The modulation matrix can still use the filter envelope.

## Reproduce

Run `just adsr` from the project directory. The [offline probe](../../tools/adsr.cpp) measures the current bank, prints the timing checks and writes [one CSV row per enabled layer](../../output/adsr.csv). The probe drives the actual voice and envelope classes with a C4 note at full velocity, 48 kHz, no wheel or LFO modulation. The two amp level columns are fractions of full scale. The final two columns measure elapsed time from key-up. Counts include both envelopes on each enabled layer, even with a bypassed filter.

Run `just test` for envelope timing, early key-up, layer switching, voice stealing, tail estimates and variation checks. Run `just screenshots` for native editor gestures and numeric entry. The listening page contains the six takes rendered with the updated engine. The audit command only refreshes the measurements.
