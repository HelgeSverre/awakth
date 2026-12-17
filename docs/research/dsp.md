# DSP research for Awakth

## Overview

Awakth should treat a supersaw as a deliberately managed bank of band-limited saw oscillators per voice. The reference implementation should be audibly stable at high notes, preserve predictable loudness as the stack grows, and provide enough independent variation to make sustained chords move in stereo. It should not attempt a circuit-faithful JP-8000 clone.

## Evidence and terminology

### Supersaw structure 🟢

- A supersaw is the effect of several closely detuned oscillators in unison. Timoney and Valimäki describe it as an oscillator enhancement effect and derive it with additive and frequency-modulation methods. [DAFx-14 paper](https://www.dafx.de/paper-archive/2014/dafx14_joseph_timoney_examining_the_oscillator_.pdf)
- Szabo's measurement study of the original JP Super Saw found seven saws, a non-linear detune curve, changing center-versus-side amplitude balance, free-running random phases on note trigger, and a pitch-tracked high-pass stage. This is useful evidence for timbre, but it is not a requirement for a new instrument. [How to Emulate the Super Saw](https://adamszabo.com/internet/adam_szabo_how_to_emulate_the_super_saw.pdf)
- The canonical terms should be **voices**, **unison lanes**, **detune spread**, **stereo spread**, **phase mode**, and **normalization**. Avoid presenting a single "magic" detune parameter whose loudness and stereo behavior are undefined.

### Alias control 🟢

- Ideal saw, square and triangle waveforms have discontinuities and therefore unlimited harmonic content. Sampling their naïve forms folds energy above Nyquist into audible aliases, especially at high fundamentals. [Nam et al., IEEE](https://mac.kaist.ac.kr/pubs/jnam-taslp2010.pdf)
- The literature identifies band-limited impulse train (BLIT), band-limited step (BLEP), discrete summation formulas, differentiated parabolic waveforms and oversampling plus low-pass filtering as viable families. BLEP adds a correction around each discontinuity. [Nam et al., IEEE](https://mac.kaist.ac.kr/pubs/jnam-taslp2010.pdf) [Nam et al., DAFx-09](https://dafx.de/paper-archive/2009/papers/paper_72.pdf)
- A biquad is useful for conventional tone shaping and support filters, but is not by itself a substitute for an anti-aliased oscillator. The standard bilinear-transform recipe needs sample-rate-aware coefficients. [W3C Audio EQ Cookbook](https://www.w3.org/TR/audio-eq-cookbook/)

## Proposed voice signal path 🟡

```text
MIDI note + voice modulation
  -> per-lane pitch, drift and phase state
  -> band-limited saw oscillator bank
  -> equal-power lane pan and level compensation
  -> oscillator blend / noise / sub
  -> per-voice filter with key tracking and filter envelope
  -> amplifier envelope and velocity
  -> voice sum, soft safety stage
  -> global chorus -> tempo delay -> reverb -> output limiter/meter
```

Each unison lane needs an independent phase accumulator and oscillator state. Do not share one generated saw across panned lanes. A shared source will collapse the stereo field and removes the moving interference pattern that makes a stack feel alive. Start lanes in a deterministic pseudo-random phase derived from note event, voice index and lane index. That permits reproducible renders while avoiding fixed-onset combing. This phase choice is an engineering recommendation informed by the measured free-running JP behavior. 🟡 [Szabo](https://adamszabo.com/internet/adam_szabo_how_to_emulate_the_super_saw.pdf)

## Decisions for the first engine 🟡

| Area | First implementation | Reason |
| --- | --- | --- |
| Saw source | PolyBLEP or a band-limited wavetable selected by pitch | Practical CPU quality trade-off for many simultaneous lanes. Verify against a spectral test. |
| Unison count | 1, 3, 5, 7, 9, 11, 13, 16 selectable lanes | Gives musical steps and a broad top end without exposing unbounded CPU cost. |
| Detune | Symmetric, curved lane offsets in cents, with a fixed center lane | Musical low settings stay focused. A curve avoids a sparse or exaggerated mid range. |
| Pan | Equal-power, symmetric fixed locations with a small per-note jitter option | Center stays stable while side lanes give width. |
| Gain | Normalize by measured RMS or a fitted gain curve per active-lane count and detune amount, then retain 6 dB internal headroom | Plain division by lane count becomes too quiet. Plain summation clips. Calibration makes the macro control dependable. |
| High notes | Reduce permitted spread as fundamental approaches Nyquist and choose a lower-bandwidth oscillator representation | A detuned upper lane otherwise creates conspicuous foldback. |
| Phase | Free, random, or reset modes | Free is suited to pads. Reset produces repeatable plucks. Random balances repeatability and animated starts. |

The papers establish the aliasing risk and available methods. Exact lane count, detune range and gain curve are product choices that require listening tests, so their confidence is 🟡.

## Performance safeguards 🟡

- Budget against the worst patch. Sixteen host voices times sixteen lanes is 256 oscillator evaluations before filter, effects and oversampling.
- Perform modulation and parameter smoothing at an appropriate control rate, but keep oscillator phase and envelope processing sample-accurate. Hard jumps in frequency or gain create clicks.
- Keep filter and nonlinear stages oversampled only when measurement demonstrates a need. Oversampling every voice and global effect indiscriminately risks polyphony loss.
- Apply a gentle per-voice safety stage before the global effects and leave final peak protection for the output stage. This prevents a loud chord from driving delay and reverb into uncontrolled clipping.

## Verification plan 🟢 for method, 🟡 for thresholds

1. Render isolated saws at several MIDI notes, sample rates and pitch-modulation rates. Inspect FFTs for aliases and compare the high-note result with a higher-rate reference resampled down.
2. Render one held chord for every unison count, detune amount and phase mode. Measure peak, RMS and short-term loudness. Adjust the normalization table until lane-count changes do not cause surprising level jumps.
3. Correlate left and right output over held chords. The center-compatible modes should remain safely mono-compatible. Stereo modes should show decorrelation without a large mono level loss.
4. Run 100 note-on/off bursts, sustain-pedal transitions and fast retriggers. Assert finite samples, absence of DC buildup, no parameter discontinuity clicks, and no voice-state leakage after note release.
5. Run automated renders at 44.1, 48, 88.2 and 96 kHz. Changes in sound are expected, but pitch, envelope timing and controls must remain stable.

## Limits and follow-up 🟢

The cited JP analysis studies one historical oscillator from recorded samples, so Awakth should borrow the observed principles rather than reproduce its fitted coefficients. The DAFx papers provide credible algorithm classes, but they do not select a codebase-specific CPU budget or subjective sound target. Before locking the engine, A/B PolyBLEP, band-limited wavetable and an oversampled reference on the same patch and publish the measurements with the audio regression fixtures.
