# NineOhNine framework report

## Overview 🟢

NineOhNine is a C++17, DPF-based instrument using a native OpenGL/NanoVG editor. Its code is deliberately split between framework-independent sound and model code and the DPF adapter. The project produces VST3, CLAP, LV2 and, on macOS, Audio Unit bundles. The relevant implementation is local source, especially [CMakeLists.txt](../../../nineohnine/CMakeLists.txt), [plugin/NineOhNinePlugin.cpp](../../../nineohnine/plugin/NineOhNinePlugin.cpp) and [plugin/NineOhNineUI.cpp](../../../nineohnine/plugin/NineOhNineUI.cpp).

### Terms 🟢

| NineOhNine term | General meaning | Awakth use |
| --- | --- | --- |
| `ParameterId` / `ParameterSpec` | Stable host-visible parameter contract | Stable control IDs and metadata for every automatable synthesizer control |
| Program | Host preset list | Factory sound preset |
| State | Persistent non-parameter session data | UI scale, preset browser state only if host parameters do not suit it |
| `SharedState` | Lock-free data shown by the editor | Voice meters, current MIDI note, oscillator visual samples and CPU-safe status |
| UI model | Pure geometry, text and hit testing | Awakth panel geometry and control mapping |
| Canvas | DPF `UI` wrapper that draws NanoVG primitives | Reusable original Awakth editor drawing base |

## Architecture and data flow 🟢

```text
Host automation / MIDI / time
          |
          v
NineOhNinePlugin.cpp
  atomic parameter store -> per-block snapshot -> NineOhNineDSP.hpp -> audio outputs
          |                                           |
          |                                           +-> atomics in SharedState
          v                                                       |
Host state / programs <-> NineOhNineUI.cpp <-> NanoVG Canvas <----+
```

The plug-in owns atomics for parameters and copies them once per audio block into the DSP parameter array. The editor brackets a user gesture with `editParameter`, sends parameter values with `setParameterValue`, and uses DPF callbacks to receive host changes. The audio code does no allocation or locking in this path. See [plugin/NineOhNinePlugin.cpp](../../../nineohnine/plugin/NineOhNinePlugin.cpp) and [plugin/NineOhNineUI.cpp](../../../nineohnine/plugin/NineOhNineUI.cpp).

For editor-only live feedback, the processor exposes atomics through a custom base class and DPF direct access. The UI has a safe fallback when a host places UI and DSP in separate processes. It draws without a playhead in that case. See [plugin/NineOhNineShared.hpp](../../../nineohnine/plugin/NineOhNineShared.hpp) and [plugin/DistrhoPluginInfo.h](../../../nineohnine/plugin/DistrhoPluginInfo.h).

## Editor workflow and design patterns 🟢

The editor is immediate-mode original drawing, with no image skin. It loads three bundled fonts generated into C++ by DPF's `res2c.py`, uses a fixed logical canvas, then scales drawing and pointer coordinates together. Shared primitive drawing, font loading, capture and coordinate scaling are in [plugin/ui/UIComponents.hpp](../../../nineohnine/plugin/ui/UIComponents.hpp). The specific visual language, control geometry and hit testing live in [plugin/NineOhNineUI.cpp](../../../nineohnine/plugin/NineOhNineUI.cpp) and [plugin/NineOhNineUIModel.hpp](../../../nineohnine/plugin/NineOhNineUIModel.hpp).

One interaction model supports mouse, trackpad, scroll and keyboard. Knobs use a combined vertical/horizontal drag with gesture bracketing and controls are nudged at 1 percent, or 10 percent with Shift. `ScrollAccumulator` preserves fractional trackpad deltas for integer controls. See [plugin/ui/UIInteraction.hpp](../../../nineohnine/plugin/ui/UIInteraction.hpp).

The existing editor persists a discrete 75/100/125/150 percent size choice and makes sure a new editor size fits the active display. Awakth can retain this proven behaviour. It should use an Awakth-specific base canvas and assets, not copy NineOhNine layout, colours or artwork.

## Build, formats and verification 🟢

DPF is pinned by commit and fetched during CMake configuration, unless `NINEOHNINE_DPF_DIR` supplies a local checkout. The project builds the native OpenGL UI early and applies a local DPF patch. On macOS it gives the DGL Pugl Objective-C classes an instrument-specific namespace, which prevents a class collision when several DPF plug-ins are loaded in a host. See [CMakeLists.txt](../../../nineohnine/CMakeLists.txt) and [tools/patch_dpf.py](../../../nineohnine/tools/patch_dpf.py).

`just build` configures with Ninja and writes release bundles to `output/`. `just test` runs CTest. Standalone preview, deterministic editor screenshot capture, strict header warnings, LV2/AU validation and host validation are provided as recipes. See [justfile](../../../nineohnine/justfile) and the [build guide](../../../nineohnine/README.md#build).

Unit tests compile without DPF. In particular, [tests/ui_model_test.cpp](../../../nineohnine/tests/ui_model_test.cpp) proves that controls fit their window, hit test at their centres, do not overlap, and remain mapped to the expected cursor. DSP tests cover each sound block independently. The editor capture build supplies visual regression inputs, though it does not compare pixels automatically.

## Strengths and limitations

### Strengths 🟢

- Clear boundary between portable DSP, plug-in adapter and editor model.
- Stable parameters, programs and state serializations are explicitly treated as long-lived host-session contracts in [plugin/Parameters.hpp](../../../nineohnine/plugin/Parameters.hpp) and the project README.
- The entire editor is resolution-aware vector drawing and self-contained fonts, which suits a custom Awakth surface.
- Target matrix covers the requested VST3 plus CLAP, LV2 and AU with one implementation. A direct standalone preview shortens UI iteration.
- DPF-free tests permit fast DSP and UI-model checking.

### Constraints and gotchas 🟢

- Do not change, reorder or remove published parameter IDs, state keys or program indices after release. Establish Awakth's parameter taxonomy before a public build and append additions only.
- `DISTRHO_PLUGIN_WANT_DIRECT_ACCESS` is an optimization. Every Awakth UI feature must retain useful behaviour without `SharedState` access.
- The current project uses a `std::array` atomic parameter snapshot every block. Awakth's larger control count needs profiling and may benefit from a dirty-generation snapshot strategy only after measurements show it matters.
- Reuse the framework patterns, then rename every CMake variable, bundle, DPF resource class, Objective-C Pugl namespace, plug-in URI and format ID. macOS class names must remain unique per plug-in.
- Existing screenshot capture writes BMP then converts to PNG. It provides deterministic scenes, though image comparison needs to be added for true visual regression enforcement.
- UI tests presently validate geometry and interactions, while end-to-end VST host and full rendering verification is external through `pluginval`, `clap-validator`, `lv2_validate` and `auval`.

## Recommended Awakth adoption 🟢

1. Start from the project structure and build settings, while creating new `AwakthPlugin`, `AwakthDSP`, `AwakthUI`, `AwakthUIModel` and UI asset namespaces. Keep voice code and modulation data structures independent of DPF.
2. Establish a front-panel parameter registry before rendering the editor. Include meaningful units, ranges, defaults, enum labels and automation flags. Keep modulation matrix assignments as host state only if the host parameter model cannot represent them cleanly.
3. Build the Awakth UI first using the logical canvas, model-driven hit testing, gesture bracketing, keyboard control and screenshot capture. Add a geometry test for each UI page and control, plus a capture scene for each layout state.
4. Implement a minimal polyphonic audio path next, then extend it behind DPF-free tests. Keep the processor's editor telemetry as tiny atomics or bounded lock-free buffers and make the editor resilient when unavailable.
5. During release verification, run `just test`, warnings, capture, and the available plug-in validators. Test VST3 in the local Trancewave host once the first playable voice exists.

## Confidence and gaps 🔴

This report is based on the local NineOhNine source and documentation. No clean build or host validation was run because this research task did not authorize changing its build artifacts and the surrounding worktree already contains unrelated edits. There is no evidence yet that Awakth can inherit the exact DPF pin unchanged until its initial configure succeeds.

