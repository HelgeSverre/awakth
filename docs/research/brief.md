# Awakth research brief

Design an original VST instrument that makes a wide, playable trance supersaw the starting point. Learn from the workflows of three commercial instruments, the user's audio work and published DSP methods. Build the editor first in NineOhNine's framework. Use original code, artwork, sounds and layout throughout.

## Questions

1. Which oscillator, layer and unison controls belong on the front panel for building a wide stack?
2. How should oscillators, filters, envelopes, modulation and effects connect so the patch remains easy to trace?
3. Which performance, arpeggiator and preset operations should be one gesture away?
4. What will keep the instrument in tune, clean and responsive at realistic polyphony?
5. Which framework, host and test conventions are proven locally, and where do we need new tests?

## Scope and entry points

| System | Role |
| --- | --- |
| [Sylenth1](https://www.lennardigital.com/sylenth1/) | Subtractive synthesis reference |
| [Spire](https://reveal-sound.com/) | Unison and routing reference |
| [Nexus 2](https://refx.com/nexus/) | Historical preset workstation reference, check version carefully |
| [NineOhNine](../../../nineohnine/) | Instrument framework and build |
| [Trancewave](../../../vst-host/) | Musical targets and integration |
| [Bassliner](../../../bassliner/) and [Ducker](../../../ducker/) | Instrument and effect engineering |
| [Supersaw](../../../supersaw/), [Hypersaw](../../../hypersaw/), [Delayay](../../../delayay/) and [Reverberb](../../../reverberb/) | Related audio experiments |
| [DAFx](https://www.dafx.de/) and [KTH](https://kth.diva-portal.org/) | Oscillator and unison research |

Prioritize voice and patch structure, terminology and units, workflows, integration constraints, then strengths and limitations. Prefer primary manuals, papers and local sources. For each report cover overview, terms, structure and signal path, workflow, tradeoffs, recommendations, sources. Mark each section 🟢 for direct evidence, 🟡 for inference and 🔴 for unknowns. Distinguish design proposals from evidence. Synthesize a feature matrix and decisions for all five questions.
