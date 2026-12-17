# Modulation

Open **Modulation** to see all 16 routes. Each row connects one [source](screenshots/sources.png) to one [destination](screenshots/destinations.png). Drag the slider right to add modulation or left to subtract it. Drag the percentage for finer changes and hold Shift for still smaller movements. Selecting **Off** bypasses a row and keeps its destination and amount.

![The modulation matrix and performance controls](screenshots/matrix.png)

## Try it on First Light

Start with the factory sound. It assigns M1 to cutoff, M2 to detune, M3 to amp release and M4 to delay mix. The factory macros occupy rows 13–16. You can add these routes alongside them.

| Row | Source | Destination | Amount | What to listen for |
| --- | --- | --- | ---: | --- |
| 3 | LFO 2 | A1 Pan | 0% | Sets up a pan movement. Row 4 controls how much you hear. |
| 4 | Macro 2 | Mod 3 Depth | +65% | Turn M2 to add panning as the saws detune. Set LFO 2 to 1 bar for a slow sweep. |
| 5 | Step Value | A Cutoff | −30% | Paint a pattern and hold a chord. Taller steps darken the sound. |
| 6 | Velocity | A Amp Release | −20% | Play hard for tighter note endings. |
| 7 | Macro 4 | Reverb Mix | +20% | Turn M4 to add reverb as the repeats come forward. |

M1–M4 stay above the keyboard on every page. Hover a knob to see its assignment and precise value in the preset display. **Macro Routing** shows the MIDI CC and destination for each macro, or its route count if it has several. Each macro ranges from 0 to 1. Assign the same macro to several rows to move more than one control.

### Hardware control

The four performance macros also accept **CC16, CC17, CC18 and CC19** in order. On First Light, leave M1 at zero and turn a hardware knob that sends CC16 to sweep the cutoff. Each MIDI channel can raise its own macro value above the value set by the patch or host. Returning the knob to zero leaves the programmed value intact. CC1 works the same way for the mod wheel. CC121 resets these live offsets.

The matrix also accepts breath (CC2), foot (CC4), volume (CC7), pan (CC10), expression (CC11), sustain (CC64), timbre (CC74), pitch bend, channel pressure and poly pressure. Sustain and pitch bend also perform their normal playing functions. For direct control of a named VST3 parameter, use your host's MIDI mapping and the [automation list](parameters.csv).

## Picking a destination

![The scope buttons in the destination menu](screenshots/destinations.png)

Under **Voice**, click **All** for both layers or **A** or **B** for just one. Under **Oscillator**, click **A1**, **A2**, **B1** or **B2**. The scope button selects the target and closes the menu in one click. Other columns use the destination name directly.

- **Voice** covers pitch, fine tuning, level, pan, unison, vibrato, pulse width, filter controls and both ADSRs. The envelope time controls keep their logarithmic scale. **Vibrato** varies the pitch using LFO 1.
- **Oscillator** adjusts each generator independently. **Pulse Width** is audible on the pulse waveform. With no modulation the duty cycle is 50%. Detune, width and blend need more than one unison voice.
- **LFO / Performance** includes free and synced LFO rates, LFO depths, glide, velocity sensitivity, gate duration and gate mix. Changes to synced rates multiply the speed of the selected division. Glide applies in Mono and Legato.
- **Filter Balance** is in the LFO / Performance column. Try **Velocity → Filter Balance** at +80% with Parallel routing and the slider a little toward A. Harder notes lean toward B. For this destination each note has one balance. Its generic envelope sources follow A when A is active and otherwise B. Choose an explicit envelope source to override that choice.
- **Effects / Out** covers the effects rack and master level. Delay Time stretches or shrinks the selected division and all its taps together, from a quarter to four times the base step. The step is limited to three seconds, for a maximum four-step phrase of twelve seconds. Moving it while audio is in the delay also changes the pitch of the repeats.
- **Route Depth** varies another row's amount. A zero base amount is useful when a macro or wheel should introduce an effect gradually. Depth assignments use their own base amounts. They do not recursively modulate other depth assignments.

The 142 destinations count each scope separately. Waveform and filter type, oscillator power, voice counts and sequencer modes remain direct switches. Control positions show the saved patch values. Modulation leaves those values intact.

## Choosing the source

![Available modulation sources](screenshots/sources.png)

- **Amp Env** and **Filter Env** follow the destination layer. Use an explicit **A** or **B** envelope for cross-layer modulation. For example, **Filter Env A → B1 Pitch** works even with Filter A bypassed.
- **LFO 1** and **LFO 2** swing either side of zero. Their **+** variants move from zero up to the oscillator's depth. LFO rate and depth modulation takes effect on the following eight-sample control tick.
- **Key** is centered on MIDI note 60. **Key 0-1** spans the whole keyboard. **Note Random** stays fixed per trigger, **Alternate** changes sign between triggers and **Note Age** rises for one second. **Note Gate** stays high until release. **Release Vel** needs note-off velocity from the controller or host.
- **Step Value** reads the current sequencer bar. **Step Gate** reads that bar for the gate duration and then drops to zero. **Step Ramp** rises over each step. **Step Position** rises across the pattern. The step clock runs while you hold a note, so these sources work with the arp switched off.
- **Pressure** follows the MIDI channel. **Poly Pressure** follows the individual key. The numbered MIDI choices use their displayed CC numbers. **Constant** supplies a fixed 1 for offsets.

Voice destinations use each note's own expression and envelopes. Shared controls such as delay mix use the newest held voice, then the newest releasing voice when all keys are up. For these controls, the generic envelope sources use layer A if enabled and otherwise layer B. Use an explicit envelope source to choose the layer yourself.

## Existing projects

The original 145 parameter IDs, source and destination indices, and amount ranges are preserved. The additional rows and macros are appended. VST3 patch state stores the selector values by parameter symbol. If your DAW saves automation as fractions of the selector range, check existing **Mod Source** and **Mod Target** automation lanes because those ranges have expanded. The amount lanes keep their previous scale.

Saved patches keep their macro routes. When you load a fresh copy of a factory program, use **M2** for the gate on Hyperion Uplifter and Psychedelic Morph and **M4** for the feedback on Gravity Downlifter. Those three routes previously used M1.

Filter Balance follows Mod 16 Depth in the destination list. All 139 earlier destinations retain their indices. If you recorded automation on a Mod Target selector, check it after updating. The maximum selector index changed from 138 to 139, so a host storing normalized fractions can select a different destination. Saved patch values and the modulation amounts retain their original meaning.
